// [Alien pure view (rust) | 34 fns, 0 structs | 0 effectful]

/// Enforce the foreign-memory capability gate and marshal scalar values.
// local
fn xa_air_rt_pal_ffi_scalars() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_sb_cap_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_sb_cap_err"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_ffi_sb_cap_i64",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_sb_cap_err"],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_ffi_trap_msg",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_fatal_str", sym("msg")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_i64_to_val",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_i64_to_val", sym("x")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_u64_to_val",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_u64_to_val", sym("x")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_i64",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_val_to_raw_i64", sym("v")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_u64",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("sar"), sym("w"), 3]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("n"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("ret"), sym("n")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tg"), 6],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 6]],
                        vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("sign"), 0], vec![sym("u>"), sym("nl"), 2]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("u"), sym("i64"), 0]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("nl"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 24]]]],
                                vec![
                                    sym("set!"),
                                    sym("u"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("nl"), 2],
                                    vec![
                                        sym("set!"),
                                        sym("u"),
                                        vec![
                                            sym("or"),
                                            sym("u"),
                                            vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 4]], 32]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("u")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_i32",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("x"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("x"), -2147483648], vec![sym(">"), sym("x"), 2147483647]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("ret"), sym("x")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_u32",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("x"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("x"), 4294967295],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("ret"), sym("x")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_f64",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_f64_unbox", sym("v")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_f32",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("f32")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("d"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("v")]]],
                vec![sym("ret"), vec![sym("f64->f32"), sym("d")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_bool",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("v")], 7],
                vec![sym("ret"), 0],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_box_f64",
            vec![vec![sym("x"), sym("f64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_f64_box", sym("x")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_bool_to_val",
            vec![vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("b"), 0],
                vec![sym("ret"), vec![None]],
                vec![
                    sym("ret"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                ]
            ]
        ]
    ]
}

/// Marshal C strings and unwind temporary allocations.
// local
fn xa_air_rt_pal_ffi_strings_and_cleanup() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_cstr_to_val",
            vec![vec![sym("p"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("p"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), 0], vec![sym("found"), sym("i64"), 0]],
                vec![
                    sym("impl"),
                    vec![
                        sym("wasm32"),
                        vec![
                            sym("let"),
                            vec![vec![sym("top"), sym("i64"), vec![sym("shl"), vec![sym("call"), "rt_wasm_memory_size"], 16]]],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("p"), sym("top")],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("n"), 16777216],
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("n"), vec![sym("-"), sym("top"), sym("p")]],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("n")]], 0]
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("set!"), sym("found"), 1], vec![sym("break")]]
                                ],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("n"), 16777216],
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("+"), sym("p"), sym("n")], sym("p")],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_ptr_ovf"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("n")]], 0]
                                    ],
                                    0
                                ],
                                vec![sym("progn"), vec![sym("set!"), sym("found"), 1], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("found"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_cstr_term"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                        vec![sym("dst"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dst")], vec![sym("i64->ptr"), sym("p")], sym("n")]
                    ],
                    vec![sym("ret"), sym("s")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_cbytes_to_val",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym(">"), sym("n"), 1073741824]],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("tailcall"), "rt_str_alloc", 0]],
            vec![
                sym("if"),
                vec![sym("=="), sym("p"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                    vec![sym("dst"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                ],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dst")], vec![sym("i64->ptr"), sym("p")], sym("n")],
                vec![sym("ret"), sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_val_to_cstr_buf",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_i64"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("src"), sym("i64"), vec![sym("+"), sym("obj"), 16]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("slen"), 268435456],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<="), vec![sym("+"), sym("i"), 8], sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("x"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("src"), sym("i")]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![sym("and"), vec![sym("-"), sym("x"), 72340172838076673], vec![sym("xor"), sym("x"), -1]],
                                        -9187201950435737472
                                    ],
                                    0
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_cstr_nul"]],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ]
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
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("src"), sym("i")]], 0]
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_cstr_nul"]],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("slen"), 1024],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                vec![
                                    sym("top"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70080]], 0]
                                ],
                                vec![sym("need"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("slen"), 32], -16]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("top"), 0],
                                    vec![sym("u<="), vec![sym("+"), sym("top"), sym("need")], 2048]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("node"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("tc"), 70144], sym("top")]]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("node")],
                                        0,
                                        vec![sym("tc-load"), sym("ffi-cleanup-top")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("node")], 8, 0],
                                    vec![sym("tc-store"), sym("ffi-cleanup-top"), sym("node")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70080]],
                                        0,
                                        vec![sym("+"), sym("top"), sym("need")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("slen"), 0],
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 16]],
                                            vec![sym("i64->ptr"), sym("src")],
                                            sym("slen")
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("node"), 16], sym("slen")]],
                                        0,
                                        vec![sym("trunc"), sym("i8"), 0]
                                    ],
                                    vec![sym("ret"), vec![sym("+"), sym("node"), 16]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("tot"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("slen"), 17], 4095], -4096]
                            ],
                            vec![sym("m"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon", sym("tot")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("prev"), sym("i64"), vec![sym("tc-load"), sym("ffi-cleanup-top")]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0, sym("prev")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, sym("tot")],
                            vec![sym("tc-store"), sym("ffi-cleanup-top"), sym("m")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("slen"), 0],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 16]],
                                vec![sym("i64->ptr"), sym("src")],
                                sym("slen")
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 16], sym("slen")]],
                            0,
                            vec![sym("trunc"), sym("i8"), 0]
                        ],
                        vec![sym("ret"), vec![sym("+"), sym("m"), 16]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_cleanup_free_node",
            vec![vec![sym("node"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("sz"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70080]],
                        0,
                        vec![sym("-"), sym("node"), vec![sym("+"), sym("tc"), 70144]]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sz"), 1],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("node")]],
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("np"), 16, 0],
                    vec![sym("store"), sym("i64"), sym("np"), 24, 0],
                    vec![sym("store"), sym("i64"), sym("np"), 32, 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 74224]],
                        0,
                        vec![sym("load"), sym("i64"), sym("np"), 40]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![sym("call-void"), "rt_pal_munmap_raw", sym("node"), sym("sz")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_cleanup_pop_one",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("tc-load"), sym("ffi-cleanup-top")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("prev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        vec![sym("tc-store"), sym("ffi-cleanup-top"), sym("prev")],
                        vec![sym("call-void"), "rt_ffi_cleanup_free_node", sym("cur"), sym("sz")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_cleanup_unwind",
            vec![vec![sym("target_top"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("tc-load"), sym("ffi-cleanup-top")]]],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("!="), sym("cur"), sym("target_top")]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("prev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        vec![sym("tc-store"), sym("ffi-cleanup-top"), sym("prev")],
                        vec![sym("call-void"), "rt_ffi_cleanup_free_node", sym("cur"), sym("sz")],
                        vec![sym("set!"), sym("cur"), sym("prev")]
                    ]
                ],
                vec![sym("tc-store"), sym("ffi-cleanup-top"), sym("target_top")]
            ]
        ]
    ]
}

/// Track FFI errors and implement checked pointer arithmetic.
// local
fn xa_air_rt_pal_ffi_errors_and_pointers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_err_active_add",
            vec![vec![sym("delta"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_err_active"]],
                        0,
                        sym("delta")
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_set_last_err",
            vec![vec![sym("msg_ptr"), sym("i64")], vec![sym("msg_len"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("dst"), sym("i64"), vec![sym("+"), sym("tc"), 65536]],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("msg_len"), 0],
                            0,
                            vec![sym("if"), vec![sym(">"), sym("msg_len"), 1023], 1023, sym("msg_len")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("msg_ptr"), 0], vec![sym(">"), sym("n"), 0]],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("dst")],
                        vec![sym("i64->ptr"), sym("msg_ptr")],
                        sym("n")
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("n")]],
                    0,
                    vec![sym("trunc"), sym("i8"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("ffi-last-err")], 0],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("ffi-last-err"), 1],
                        vec![sym("call-void"), "rt_lib_err_active_add", 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_clear_last_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("tc-load"), sym("ffi-last-err")], 0],
                vec![
                    sym("progn"),
                    vec![sym("tc-store"), sym("ffi-last-err"), 0],
                    vec![sym("call-void"), "rt_lib_err_active_add", -1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_set_last_err_val",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_ffi_handle_poison_busy"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]
                        ],
                        vec![sym("call-void"), "rt_ffi_set_last_err", vec![sym("+"), sym("obj"), 16], sym("slen")],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("fb"),
                            sym("i64"),
                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ffi_generic_err"]], 2]
                        ],
                        vec![sym("fblen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fb")], 8]]
                    ],
                    vec![sym("call-void"), "rt_ffi_set_last_err", vec![sym("+"), sym("fb"), 16], sym("fblen")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_ptr_add_raw",
            vec![vec![sym("p"), sym("i64")], vec![sym("off"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("p"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                    vec![sym("ret"), 0]
                ]
            ],
            vec![
                sym("impl"),
                vec![
                    sym("wasm32"),
                    vec![
                        sym("let"),
                        vec![vec![sym("top"), sym("i64"), vec![sym("shl"), vec![sym("call"), "rt_wasm_memory_size"], 16]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("p"), sym("top")],
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("off"), 0],
                                    vec![sym("u>"), sym("off"), vec![sym("-"), sym("top"), sym("p")]]
                                ],
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("off"), 0],
                                    vec![sym("u>"), vec![sym("-"), 0, sym("off")], sym("p")]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("progn")]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("res"), sym("i64"), vec![sym("+"), sym("p"), sym("off")]]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">="), sym("off"), 0], vec![sym("u<"), sym("res"), sym("p")]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_ptr_ovf"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("<"), sym("off"), 0], vec![sym("u>"), sym("res"), sym("p")]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_ptr_ovf"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("ret"), sym("res")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_ptr_add",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("progn")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                            vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                                vec![sym(">"), sym("wp"), 0]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">="), sym("sum"), 0],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("wo"), 0],
                                            vec![sym(">="), sym("sum"), sym("wp")],
                                            vec![sym("<="), sym("sum"), sym("wp")]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), sym("sum")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("res"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![sym("tailcall"), "rt_ffi_u64_to_val", sym("res")]
            ]
        ]
    ]
}

/// Read and write foreign byte buffers and decode foreign strings.
// local
fn xa_air_rt_pal_ffi_bytes_and_strings() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_bytes",
            vec![vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("n")], 7], -8]],
                        vec![sym("raw"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("raw")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 248]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("aarch64"),
                                    vec![sym("call"), "rt_ffi_memcpy_raw", vec![sym("+"), sym("raw"), 16], sym("p"), sym("n")]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("raw"), 16]],
                                        vec![sym("i64->ptr"), sym("p")],
                                        sym("n")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("raw"), 5]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_bytes",
            vec![vec![sym("pv"), sym("val")], vec![sym("capv"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("impl"),
                vec![
                    sym("wasm32"),
                    vec![sym("tailcall"), "rt_ffi_write_bytes_slow", sym("pv"), sym("capv"), sym("b")]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                            vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("capv")]],
                            vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wc")], 7], 0],
                                vec![sym(">"), sym("wp"), 0],
                                vec![sym("u<="), sym("wc"), 2147483648]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("wb"), 7]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tg"), 2],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("obj"), sym("i64"), vec![sym("-"), sym("wb"), 2]],
                                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<="), sym("n"), vec![sym("shr"), sym("wc"), 3]],
                                            vec![
                                                sym("tailcall"),
                                                "rt_ffi_memcpy_raw",
                                                vec![sym("shr"), sym("wp"), 3],
                                                vec![sym("+"), sym("obj"), 16],
                                                sym("n")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("tg"), 5],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("obj"), sym("i64"), vec![sym("-"), sym("wb"), 5]],
                                                vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 248],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("u<="), sym("n"), vec![sym("shr"), sym("wc"), 3]],
                                                        vec![
                                                            sym("tailcall"),
                                                            "rt_ffi_memcpy_raw",
                                                            vec![sym("shr"), sym("wp"), 3],
                                                            vec![sym("+"), sym("obj"), 16],
                                                            sym("n")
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
            ],
            vec![sym("tailcall"), "rt_ffi_write_bytes_slow", sym("pv"), sym("capv"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_bytes_slow",
            vec![vec![sym("pv"), sym("val")], vec![sym("capv"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), 5],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                                vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 248],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_not_u8v_or_str"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("cap"), 0], vec![sym("u>"), sym("n"), sym("cap")]],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("n"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("i64->ptr"), sym("p")],
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 16]],
                                            sym("n")
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tg"), 2],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_not_u8v_or_str"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("cap"), 0], vec![sym("u>"), sym("n"), sym("cap")]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("n"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("p")],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 16]],
                                    sym("n")
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_str",
            vec![vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                        vec![sym("dst"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("impl"),
                            vec![sym("aarch64"), vec![sym("call"), "rt_ffi_memcpy_raw", sym("dst"), sym("p"), sym("n")]],
                            vec![
                                sym("portable"),
                                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dst")], vec![sym("i64->ptr"), sym("p")], sym("n")]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("s")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_cstr",
            vec![vec![sym("pv"), sym("val")], vec![sym("maxv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("max_n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("maxv")]]
                ],
                vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("max_n"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("lim"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("max_n"), 16777216], 16777216, sym("max_n")]
                        ],
                        vec![sym("top"), sym("i64"), 0],
                        vec![sym("n"), sym("i64"), 0],
                        vec![sym("found"), sym("i64"), 0]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("wasm32"),
                            vec![sym("set!"), sym("top"), vec![sym("shl"), vec![sym("call"), "rt_wasm_memory_size"], 16]],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("p"), sym("top")],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ]
                        ],
                        vec![sym("portable"), vec![sym("progn")]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("n"), sym("lim")],
                        vec![
                            sym("let"),
                            vec![vec![sym("addr"), sym("i64"), vec![sym("+"), sym("p"), sym("n")]]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("n"), 0], vec![sym("u<"), sym("addr"), sym("p")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_ptr_ovf"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("wasm32"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("addr"), sym("top")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ]
                                ],
                                vec![sym("portable"), vec![sym("progn")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("addr")], 0]],
                                    0
                                ],
                                vec![sym("progn"), vec![sym("set!"), sym("found"), 1], vec![sym("break")]]
                            ]
                        ],
                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("found"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_cstr_term"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                            vec![sym("dst"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("n"), 0],
                            vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dst")], vec![sym("i64->ptr"), sym("p")], sym("n")]
                        ],
                        vec![sym("ret"), sym("s")]
                    ]
                ]
            ]
        ]
    ]
}

/// Read and write foreign i64 and f64 values.
/// Non-allocating (nogc) fixed-width scalar FFI reads/writes (`ffi-read-i64-fx`, `ffi-read-i32`, `ffi-read-u32`, `ffi-write-i32`).
/// Unlike `rt_ffi_read_i64`, `rt_ffi_read_i64_fx` traps on 61-bit fixnum overflow instead of allocating a BigInt,
/// preserving `nogc` and `no-heap-regs` across FFI callers.
// local
fn xa_air_rt_pal_ffi_i32_and_fx_scalars() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_i64_fx",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                    ],
                                    vec![sym("s"), sym("i64"), vec![sym("shl"), sym("x"), 3]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("sar"), sym("s"), 3], sym("x")],
                                    vec![sym("ret"), vec![sym("i64->val"), sym("s")]]
                                ],
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("addr")], 0]],
                        vec![sym("s"), sym("i64"), vec![sym("shl"), sym("x"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("sar"), sym("s"), 3], sym("x")],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), sym("s")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_i32",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("w"),
                                        sym("i32"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("i64->val"), vec![sym("shl"), vec![sym("sext"), sym("i64"), sym("w")], 3]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i32"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("addr")], 0]]],
                    vec![
                        sym("ret"),
                        vec![sym("i64->val"), vec![sym("shl"), vec![sym("sext"), sym("i64"), sym("w")], 3]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_u32",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("w"),
                                        sym("i32"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("i64->val"), vec![sym("shl"), vec![sym("zext"), sym("i64"), sym("w")], 3]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i32"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("addr")], 0]]],
                    vec![
                        sym("ret"),
                        vec![sym("i64->val"), vec![sym("shl"), vec![sym("zext"), sym("i64"), sym("w")], 3]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_i32",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wp"), sym("wo")], sym("wv")], 7],
                            0
                        ],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]],
                            vec![sym("iv"), sym("i64"), vec![sym("sar"), sym("wv"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ],
                                vec![sym("u<="), vec![sym("+"), sym("iv"), 2147483648], 6442450943]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]],
                                    0,
                                    vec![sym("trunc"), sym("i32"), sym("iv")]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    vec![sym("x"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("x"), -2147483648], vec![sym(">"), sym("x"), 4294967295]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("addr")],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("x")]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ]
    ]
}

/// Builtin (ffi-read-i64 p off): signed 64-bit load.
// local
fn xa_air_rt_pal_ffi_wide_scalars() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_i64",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                    ],
                                    vec![sym("s"), sym("i64"), vec![sym("shl"), sym("x"), 3]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("sar"), sym("s"), 3], sym("x")],
                                    vec![sym("ret"), vec![sym("i64->val"), sym("s")]]
                                ],
                                vec![sym("tailcall"), "rt_i64_to_val", sym("x")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                vec![
                    sym("let"),
                    vec![vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("addr")], 0]]],
                    vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("x")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_i64",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wp"), sym("wo")], sym("wv")], 7],
                            0
                        ],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]],
                                    0,
                                    vec![sym("sar"), sym("wv"), 3]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                vec![
                    sym("let"),
                    vec![vec![sym("x"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("v")]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("addr")], 0, sym("x")],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_f64",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_f64_box",
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                vec![
                    sym("let"),
                    vec![vec![sym("x"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("addr")], 0]]],
                    vec![sym("tailcall"), "rt_f64_box", sym("x")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_f64",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("x"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("v")]]],
                                vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0, sym("x")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                vec![
                    sym("let"),
                    vec![vec![sym("x"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("v")]]],
                    vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("addr")], 0, sym("x")],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ]
    ]
}

/// Secret key storage outside the moving GC heap: a page-aligned anonymous mapping excluded from core dumps and
/// dropped from fork children, plus a wipe that the optimizer can never merge, sink or delete.
// local
fn xa_air_rt_pal_ffi_secret_memory() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_secret_alloc",
            vec![vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]],
                    vec![sym("lk"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("n"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("n"), vec![sym("-"), 0, sym("n")]],
                        vec![sym("set!"), sym("lk"), 1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("n"), 4095], -4096]],
                        vec![sym("m"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon", sym("sz")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("call"), "rt_pal_madvise", sym("m"), sym("sz"), 16],
                    vec![sym("call"), "rt_pal_madvise", sym("m"), sym("sz"), 18],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("lk"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("m")],
                            0,
                            vec![sym("call"), "rt_pal_mlock", sym("m"), sym("sz")]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_u64_to_val", sym("m")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_zeroize",
            vec![vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("d"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("d"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![sym("!="), vec![sym("and"), vec![sym("+"), sym("d"), sym("i")], 7], 0]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("i")]],
                                    0,
                                    vec![sym("trunc"), sym("i8"), 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("n")],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("i")]], 0, 0],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("n")],
                                vec![
                                    sym("store-rel"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("i")]],
                                    0,
                                    vec![sym("trunc"), sym("i8"), 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![sym("fence")]
                    ]
                ],
                vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
            ]
        ]
    ]
}

/// Read and write foreign u8 values and provide byte copy and fill.
// local
fn xa_air_rt_pal_ffi_byte_memory() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_u8",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("b"),
                                        sym("i8"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("i64->val"), vec![sym("shl"), vec![sym("zext"), sym("i64"), sym("b")], 3]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("b"), sym("i8"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("addr")], 0]]],
                    vec![
                        sym("ret"),
                        vec![sym("i64->val"), vec![sym("shl"), vec![sym("zext"), sym("i64"), sym("b")], 3]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_u8",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("bv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("bv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wp"), sym("wo")], sym("wb")], 7],
                            0
                        ],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]],
                            vec![sym("bi"), sym("i64"), vec![sym("sar"), sym("wb"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("sum"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("wo"), 0],
                                        vec![sym(">="), sym("sum"), sym("wp")],
                                        vec![sym("<="), sym("sum"), sym("wp")]
                                    ]
                                ],
                                vec![sym("and"), vec![sym(">="), sym("bi"), 0], vec![sym("<="), sym("bi"), 255]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]],
                                    0,
                                    vec![sym("trunc"), sym("i8"), sym("bi")]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    vec![sym("bi"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("bv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("bi"), 0], vec![sym(">"), sym("bi"), 255]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), sym("addr")],
                    0,
                    vec![sym("trunc"), sym("i8"), sym("bi")]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_memcpy",
            vec![vec![sym("dstv"), sym("val")], vec![sym("srcv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dstv")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("srcv")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wd"), sym("ws")], sym("wn")], 7],
                            0
                        ],
                        vec![sym("<="), sym("wd"), 0],
                        vec![sym("<="), sym("ws"), 0],
                        vec![sym("u>"), sym("wn"), 2147483648]
                    ],
                    vec![sym("tailcall"), "rt_ffi_memcpy_slow", sym("dstv"), sym("srcv"), sym("nv")]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_memcpy_raw",
                    vec![sym("shr"), sym("wd"), 3],
                    vec![sym("shr"), sym("ws"), 3],
                    vec![sym("shr"), sym("wn"), 3]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_memset",
            vec![vec![sym("dstv"), sym("val")], vec![sym("bv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("d"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("dstv")]],
                    vec![sym("bi"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("bv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("d"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("bi"), 0], vec![sym(">"), sym("bi"), 255]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_int_ovf"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("i"), sym("i64"), 0],
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("d")]],
                                vec![sym("bb"), sym("i8"), vec![sym("trunc"), sym("i8"), sym("bi")]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("n")],
                                vec![sym("store"), sym("i8"), sym("dp"), sym("i"), sym("bb")],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
            ]
        ]
    ]
}

/// Copy foreign f64 arrays to and from runtime vectors.
// local
fn xa_air_rt_pal_ffi_f64_vectors() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_f64_vec",
            vec![vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 33554432]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), vec![sym("shl"), sym("n"), 3]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                        vec![sym("raw"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("raw")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("impl"),
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("call"),
                                    "rt_ffi_memcpy_raw",
                                    vec![sym("+"), sym("raw"), 16],
                                    sym("p"),
                                    vec![sym("shl"), sym("n"), 3]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("raw"), 16]],
                                    vec![sym("i64->ptr"), sym("p")],
                                    vec![sym("shl"), sym("n"), 3]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("raw"), 5]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_f64_vec_into",
            vec![vec![sym("dstv"), sym("val")], vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dstv")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wd"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ov"), sym("i64"), vec![sym("-"), sym("wd"), 5]],
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 56],
                        vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nchk"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]],
                            vec![sym("dlen0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("nchk"), 0], vec![sym("!="), sym("nchk"), sym("dlen0")]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_read_f64_vec", sym("pv"), sym("nv")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_ffi_read_f64_vec_into",
            vec![vec![sym("dstv"), sym("val")], vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dstv")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wd"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ov"), sym("i64"), vec![sym("-"), sym("wd"), 5]],
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 56],
                        vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nchk"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]],
                            vec![
                                sym("dlen0"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wd"), 5]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("nchk"), 0], vec![sym("!="), sym("nchk"), sym("dlen0")]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![
                                sym("lo"),
                                sym("i64"),
                                vec![sym("select"), vec![sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("u<"), sym("ov"), sym("lo")], vec![sym("u>="), sym("ov"), sym("ne")]],
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("ab"), 0],
                                    vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 0],
                                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 3]
                                    ],
                                    vec![sym("u<"), sym("ov"), vec![sym("tc-load"), sym("old-start")]],
                                    vec![sym("u>="), sym("ov"), vec![sym("tc-load"), sym("old-bump")]]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_ffi_read_f64_vec", sym("pv"), sym("nv")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                            vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]],
                            vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("p"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("!="), sym("n"), sym("dlen")]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("n"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), vec![sym("shl"), sym("n"), 3]],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("aarch64"),
                                        vec![
                                            sym("call"),
                                            "rt_ffi_memcpy_raw",
                                            vec![sym("+"), sym("ov"), 16],
                                            sym("p"),
                                            vec![sym("shl"), sym("n"), 3]
                                        ]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("ov"), 16]],
                                            vec![sym("i64->ptr"), sym("p")],
                                            vec![sym("shl"), sym("n"), 3]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("dstv")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_f64_vec",
            vec![vec![sym("pv"), sym("val")], vec![sym("capv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ov"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 56],
                            vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 8]]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("cap"), 0], vec![sym("u>"), sym("n"), sym("cap")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("n"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), vec![sym("shl"), sym("n"), 3]],
                                    vec![
                                        sym("impl"),
                                        vec![
                                            sym("aarch64"),
                                            vec![
                                                sym("call"),
                                                "rt_ffi_memcpy_raw",
                                                sym("p"),
                                                vec![sym("+"), sym("ov"), 16],
                                                vec![sym("shl"), sym("n"), 3]
                                            ]
                                        ],
                                        vec![
                                            sym("portable"),
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), sym("p")],
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("ov"), 16]],
                                                vec![sym("shl"), sym("n"), 3]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Copy foreign i64 arrays to and from runtime vectors.
// local
fn xa_air_rt_pal_ffi_i64_vectors() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_i64_vec",
            vec![vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 33554432]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), vec![sym("shl"), sym("n"), 3]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                        vec![sym("raw"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("raw")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 136]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("impl"),
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("call"),
                                    "rt_ffi_memcpy_raw",
                                    vec![sym("+"), sym("raw"), 16],
                                    sym("p"),
                                    vec![sym("shl"), sym("n"), 3]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("raw"), 16]],
                                    vec![sym("i64->ptr"), sym("p")],
                                    vec![sym("shl"), sym("n"), 3]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("raw"), 5]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_i64_vec",
            vec![vec![sym("pv"), sym("val")], vec![sym("capv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ov"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 136],
                            vec![sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 8]]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("cap"), 0], vec![sym("u>"), sym("n"), sym("cap")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("n"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), vec![sym("shl"), sym("n"), 3]],
                                    vec![
                                        sym("impl"),
                                        vec![
                                            sym("aarch64"),
                                            vec![
                                                sym("call"),
                                                "rt_ffi_memcpy_raw",
                                                sym("p"),
                                                vec![sym("+"), sym("ov"), 16],
                                                vec![sym("shl"), sym("n"), 3]
                                            ]
                                        ],
                                        vec![
                                            sym("portable"),
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), sym("p")],
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("ov"), 16]],
                                                vec![sym("shl"), sym("n"), 3]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Supply the AVX2 and NEON variants of the foreign f64 dot kernel.
// local
fn xa_air_rt_pal_ffi_dot_avx() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_f64_dot_avx",
            vec![vec![sym("pa"), sym("ptr")], vec![sym("pb"), sym("ptr")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("y0"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("y1"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("y2"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("y3"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("m"), -16]],
                            vec![sym("lim32"), sym("i64"), vec![sym("and"), sym("m"), -32]],
                            vec![sym("res"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim32")],
                            vec![
                                sym("set!"),
                                sym("y0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                    sym("y0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("y1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 32],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 32],
                                    sym("y1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("y2"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 64],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 64],
                                    sym("y2")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("y3"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 96],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 96],
                                    sym("y3")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("y0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 128],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 128],
                                    sym("y0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("y1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 160],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 160],
                                    sym("y1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("y2"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 192],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 192],
                                    sym("y2")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("y3"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 224],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 224],
                                    sym("y3")
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 256]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 256]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 32]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("k"), sym("lim16")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("y0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                        sym("y0")
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("y1"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 32],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 32],
                                        sym("y1")
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("y2"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 64],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 64],
                                        sym("y2")
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("y3"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 96],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 96],
                                        sym("y3")
                                    ]
                                ],
                                vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 128]],
                                vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 128]],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                            ]
                        ],
                        vec![sym("set!"), sym("y0"), vec![sym("vadd"), sym("y0"), sym("y1")]],
                        vec![sym("set!"), sym("y2"), vec![sym("vadd"), sym("y2"), sym("y3")]],
                        vec![sym("set!"), sym("y0"), vec![sym("vadd"), sym("y0"), sym("y2")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("m")],
                            vec![
                                sym("set!"),
                                sym("y0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                    sym("y0")
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 32]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("hi"),
                                    vec![sym("vec"), sym("f64"), 2],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("y0"), 1]
                                ],
                                vec![
                                    sym("lo"),
                                    vec![sym("vec"), sym("f64"), 2],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("y0"), 0]
                                ]
                            ],
                            vec![sym("vzeroupper")],
                            vec![
                                sym("let"),
                                vec![vec![sym("x"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("lo"), sym("hi")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("x"),
                                            vec![
                                                sym("vadd"),
                                                sym("x"),
                                                vec![
                                                    sym("vmul"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                                        vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("res"),
                                    vec![
                                        sym("fadd"),
                                        vec![sym("vget"), sym("f64"), sym("x"), 0],
                                        vec![sym("vget"), sym("f64"), sym("x"), 1]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("k"), sym("m")],
                                    vec![
                                        sym("set!"),
                                        sym("res"),
                                        vec![
                                            sym("fadd"),
                                            sym("res"),
                                            vec![
                                                sym("fmul"),
                                                vec![sym("load"), sym("f64"), sym("ca"), 0],
                                                vec![sym("load"), sym("f64"), sym("cb"), 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("a0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("a1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("a2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("a3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("m"), -16]],
                            vec![sym("res"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim16")],
                            vec![
                                sym("set!"),
                                sym("a0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 32],
                                    sym("a1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 48],
                                    sym("b1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a2"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 64],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 64],
                                    sym("a2")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b2"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 80],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 80],
                                    sym("b2")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a3"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 96],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 96],
                                    sym("a3")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b3"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 112],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 112],
                                    sym("b3")
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 128]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 128]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                        ],
                        vec![sym("set!"), sym("a0"), vec![sym("vadd"), sym("a0"), sym("a1")]],
                        vec![sym("set!"), sym("b0"), vec![sym("vadd"), sym("b0"), sym("b1")]],
                        vec![sym("set!"), sym("a2"), vec![sym("vadd"), sym("a2"), sym("a3")]],
                        vec![sym("set!"), sym("b2"), vec![sym("vadd"), sym("b2"), sym("b3")]],
                        vec![sym("set!"), sym("a0"), vec![sym("vadd"), sym("a0"), sym("a2")]],
                        vec![sym("set!"), sym("b0"), vec![sym("vadd"), sym("b0"), sym("b2")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("m")],
                            vec![
                                sym("set!"),
                                sym("a0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 32]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("x"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("a0"), sym("b0")]]],
                            vec![
                                sym("if"),
                                vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("x"),
                                        vec![
                                            sym("vadd"),
                                            sym("x"),
                                            vec![
                                                sym("vmul"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                                    vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("res"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("vget"), sym("f64"), sym("x"), 0],
                                    vec![sym("vget"), sym("f64"), sym("x"), 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("k"), sym("m")],
                                vec![
                                    sym("set!"),
                                    sym("res"),
                                    vec![
                                        sym("fadd"),
                                        sym("res"),
                                        vec![
                                            sym("fmul"),
                                            vec![sym("load"), sym("f64"), sym("ca"), 0],
                                            vec![sym("load"), sym("f64"), sym("cb"), 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("res"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("set!"),
                                sym("res"),
                                vec![
                                    sym("fadd"),
                                    sym("res"),
                                    vec![
                                        sym("fmul"),
                                        vec![sym("load"), sym("f64"), sym("ca"), 0],
                                        vec![sym("load"), sym("f64"), sym("cb"), 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 8]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 8]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]
}

/// Supply the SSE and portable variants of the foreign f64 dot kernel.
// local
fn xa_air_rt_pal_ffi_dot_sse() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_f64_dot_sse",
            vec![vec![sym("pa"), sym("ptr")], vec![sym("pb"), sym("ptr")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("x0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("x1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("x2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("x3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim8"), sym("i64"), vec![sym("and"), sym("m"), -8]],
                            vec![sym("res"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim8")],
                            vec![
                                sym("set!"),
                                sym("x0"),
                                vec![
                                    sym("vadd"),
                                    sym("x0"),
                                    vec![
                                        sym("vmul"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("x1"),
                                vec![
                                    sym("vadd"),
                                    sym("x1"),
                                    vec![
                                        sym("vmul"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("x2"),
                                vec![
                                    sym("vadd"),
                                    sym("x2"),
                                    vec![
                                        sym("vmul"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 32]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("x3"),
                                vec![
                                    sym("vadd"),
                                    sym("x3"),
                                    vec![
                                        sym("vmul"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 48]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 64]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 64]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ],
                        vec![sym("set!"), sym("x0"), vec![sym("vadd"), sym("x0"), sym("x1")]],
                        vec![sym("set!"), sym("x2"), vec![sym("vadd"), sym("x2"), sym("x3")]],
                        vec![sym("set!"), sym("x0"), vec![sym("vadd"), sym("x0"), sym("x2")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                            vec![
                                sym("set!"),
                                sym("x0"),
                                vec![
                                    sym("vadd"),
                                    sym("x0"),
                                    vec![
                                        sym("vmul"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                        ],
                        vec![
                            sym("set!"),
                            sym("res"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("x0"), 0],
                                vec![sym("vget"), sym("f64"), sym("x0"), 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("set!"),
                                sym("res"),
                                vec![
                                    sym("fadd"),
                                    sym("res"),
                                    vec![
                                        sym("fmul"),
                                        vec![sym("load"), sym("f64"), sym("ca"), 0],
                                        vec![sym("load"), sym("f64"), sym("cb"), 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("a0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("a1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("a2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("a3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("b3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("m"), -16]],
                            vec![sym("res"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim16")],
                            vec![
                                sym("set!"),
                                sym("a0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 32],
                                    sym("a1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 48],
                                    sym("b1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a2"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 64],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 64],
                                    sym("a2")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b2"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 80],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 80],
                                    sym("b2")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a3"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 96],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 96],
                                    sym("a3")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b3"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 112],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 112],
                                    sym("b3")
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 128]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 128]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                        ],
                        vec![sym("set!"), sym("a0"), vec![sym("vadd"), sym("a0"), sym("a1")]],
                        vec![sym("set!"), sym("b0"), vec![sym("vadd"), sym("b0"), sym("b1")]],
                        vec![sym("set!"), sym("a2"), vec![sym("vadd"), sym("a2"), sym("a3")]],
                        vec![sym("set!"), sym("b2"), vec![sym("vadd"), sym("b2"), sym("b3")]],
                        vec![sym("set!"), sym("a0"), vec![sym("vadd"), sym("a0"), sym("a2")]],
                        vec![sym("set!"), sym("b0"), vec![sym("vadd"), sym("b0"), sym("b2")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("m")],
                            vec![
                                sym("set!"),
                                sym("a0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 32]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("x"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("a0"), sym("b0")]]],
                            vec![
                                sym("if"),
                                vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("x"),
                                        vec![
                                            sym("vadd"),
                                            sym("x"),
                                            vec![
                                                sym("vmul"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                                    vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("res"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("vget"), sym("f64"), sym("x"), 0],
                                    vec![sym("vget"), sym("f64"), sym("x"), 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("k"), sym("m")],
                                vec![
                                    sym("set!"),
                                    sym("res"),
                                    vec![
                                        sym("fadd"),
                                        sym("res"),
                                        vec![
                                            sym("fmul"),
                                            vec![sym("load"), sym("f64"), sym("ca"), 0],
                                            vec![sym("load"), sym("f64"), sym("cb"), 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("res"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("set!"),
                                sym("res"),
                                vec![
                                    sym("fadd"),
                                    sym("res"),
                                    vec![
                                        sym("fmul"),
                                        vec![sym("load"), sym("f64"), sym("ca"), 0],
                                        vec![sym("load"), sym("f64"), sym("cb"), 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 8]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 8]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]
}

/// Single-pass AVX2+FMA3 (x86-64) / NEON (AArch64) fused dot(a,b) and norm2(b) kernel (m >= 4).
/// Loads b[i] once into vector registers and drives 4 independent FMA chains for dot and 4 for norm2.
/// Win64 allocates only xmm0..xmm5, too few for those eight live 256-bit accumulators, so it runs the 4-chain
/// rt_pal_f64_dot_avx twice (dot(a,b), then dot(b,b)): same lane split and summation order, bit-identical results.
// local
fn xa_air_rt_pal_ffi_dot_norm_avx() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_f64_dot_norm_avx",
            vec![vec![sym("pa"), sym("ptr")], vec![sym("pb"), sym("ptr")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("f64"), sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64-pc-windows-msvc"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("dres"),
                                sym("f64"),
                                vec![sym("call"), "rt_pal_f64_dot_avx", sym("pa"), sym("pb"), sym("m")]
                            ],
                            vec![
                                sym("nres"),
                                sym("f64"),
                                vec![sym("call"), "rt_pal_f64_dot_avx", sym("pb"), sym("pb"), sym("m")]
                            ]
                        ],
                        vec![sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d0"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("d1"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("d2"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("d3"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("n0"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("n1"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("n2"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![
                                sym("n3"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("m"), -16]],
                            vec![sym("dres"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("nres"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim16")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb0"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                        sym("vb0"),
                                        sym("d0")
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("vb0"), sym("vb0"), sym("n0")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb1"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 32]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d1"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 32],
                                        sym("vb1"),
                                        sym("d1")
                                    ]
                                ],
                                vec![sym("set!"), sym("n1"), vec![sym("vfma"), sym("vb1"), sym("vb1"), sym("n1")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb2"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 64]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d2"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 64],
                                        sym("vb2"),
                                        sym("d2")
                                    ]
                                ],
                                vec![sym("set!"), sym("n2"), vec![sym("vfma"), sym("vb2"), sym("vb2"), sym("n2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb3"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 96]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d3"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 96],
                                        sym("vb3"),
                                        sym("d3")
                                    ]
                                ],
                                vec![sym("set!"), sym("n3"), vec![sym("vfma"), sym("vb3"), sym("vb3"), sym("n3")]]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 128]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 128]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                        ],
                        vec![sym("set!"), sym("d0"), vec![sym("vadd"), sym("d0"), sym("d1")]],
                        vec![sym("set!"), sym("d2"), vec![sym("vadd"), sym("d2"), sym("d3")]],
                        vec![sym("set!"), sym("d0"), vec![sym("vadd"), sym("d0"), sym("d2")]],
                        vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), sym("n1")]],
                        vec![sym("set!"), sym("n2"), vec![sym("vadd"), sym("n2"), sym("n3")]],
                        vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), sym("n2")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("m")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                        sym("vb"),
                                        sym("d0")
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("vb"), sym("vb"), sym("n0")]]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 32]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("dhi"),
                                    vec![sym("vec"), sym("f64"), 2],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("d0"), 1]
                                ],
                                vec![
                                    sym("dlo"),
                                    vec![sym("vec"), sym("f64"), 2],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("d0"), 0]
                                ],
                                vec![
                                    sym("nhi"),
                                    vec![sym("vec"), sym("f64"), 2],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("n0"), 1]
                                ],
                                vec![
                                    sym("nlo"),
                                    vec![sym("vec"), sym("f64"), 2],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("n0"), 0]
                                ]
                            ],
                            vec![sym("vzeroupper")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dx"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("dlo"), sym("dhi")]],
                                    vec![sym("nx"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("nlo"), sym("nhi")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("vb"),
                                                vec![sym("vec"), sym("f64"), 2],
                                                vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("dx"),
                                            vec![
                                                sym("vadd"),
                                                sym("dx"),
                                                vec![sym("vmul"), vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("nx"), vec![sym("vadd"), sym("nx"), vec![sym("vmul"), sym("vb"), sym("vb")]]],
                                        vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                                        vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("dres"),
                                    vec![
                                        sym("fadd"),
                                        vec![sym("vget"), sym("f64"), sym("dx"), 0],
                                        vec![sym("vget"), sym("f64"), sym("dx"), 1]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("nres"),
                                    vec![
                                        sym("fadd"),
                                        vec![sym("vget"), sym("f64"), sym("nx"), 0],
                                        vec![sym("vget"), sym("f64"), sym("nx"), 1]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("k"), sym("m")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sb"), sym("f64"), vec![sym("load"), sym("f64"), sym("cb"), 0]]],
                                        vec![
                                            sym("set!"),
                                            sym("dres"),
                                            vec![
                                                sym("fadd"),
                                                sym("dres"),
                                                vec![sym("fmul"), vec![sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("nres"),
                                            vec![sym("fadd"), sym("nres"), vec![sym("fmul"), sym("sb"), sym("sb")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("d1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("d2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("d3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim8"), sym("i64"), vec![sym("and"), sym("m"), -8]],
                            vec![sym("dres"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("nres"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim8")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb0"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        sym("vb0"),
                                        sym("d0")
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("vb0"), sym("vb0"), sym("n0")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb1"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d1"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                        sym("vb1"),
                                        sym("d1")
                                    ]
                                ],
                                vec![sym("set!"), sym("n1"), vec![sym("vfma"), sym("vb1"), sym("vb1"), sym("n1")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb2"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 32]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d2"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                        sym("vb2"),
                                        sym("d2")
                                    ]
                                ],
                                vec![sym("set!"), sym("n2"), vec![sym("vfma"), sym("vb2"), sym("vb2"), sym("n2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb3"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 48]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d3"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                        sym("vb3"),
                                        sym("d3")
                                    ]
                                ],
                                vec![sym("set!"), sym("n3"), vec![sym("vfma"), sym("vb3"), sym("vb3"), sym("n3")]]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 64]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 64]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ],
                        vec![sym("set!"), sym("d0"), vec![sym("vadd"), sym("d0"), sym("d1")]],
                        vec![sym("set!"), sym("d2"), vec![sym("vadd"), sym("d2"), sym("d3")]],
                        vec![sym("set!"), sym("d0"), vec![sym("vadd"), sym("d0"), sym("d2")]],
                        vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), sym("n1")]],
                        vec![sym("set!"), sym("n2"), vec![sym("vadd"), sym("n2"), sym("n3")]],
                        vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), sym("n2")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        sym("vb"),
                                        sym("d0")
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("vb"), sym("vb"), sym("n0")]]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                        ],
                        vec![
                            sym("set!"),
                            sym("dres"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("d0"), 0],
                                vec![sym("vget"), sym("f64"), sym("d0"), 1]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("nres"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("n0"), 0],
                                vec![sym("vget"), sym("f64"), sym("n0"), 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("let"),
                                vec![vec![sym("sb"), sym("f64"), vec![sym("load"), sym("f64"), sym("cb"), 0]]],
                                vec![
                                    sym("set!"),
                                    sym("dres"),
                                    vec![
                                        sym("fadd"),
                                        sym("dres"),
                                        vec![sym("fmul"), vec![sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("nres"),
                                    vec![sym("fadd"), sym("nres"), vec![sym("fmul"), sym("sb"), sym("sb")]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("dres"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("nres"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("let"),
                                vec![vec![sym("sb"), sym("f64"), vec![sym("load"), sym("f64"), sym("cb"), 0]]],
                                vec![
                                    sym("set!"),
                                    sym("dres"),
                                    vec![
                                        sym("fadd"),
                                        sym("dres"),
                                        vec![sym("fmul"), vec![sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("nres"),
                                    vec![sym("fadd"), sym("nres"), vec![sym("fmul"), sym("sb"), sym("sb")]]
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 8]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 8]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("dres"), sym("nres")]
                    ]
                ]
            ]
        ]
    ]
}

/// Supply the SSE and portable fused dot and norm kernel and its result boxing.
// local
fn xa_air_rt_pal_ffi_dot_norm_sse() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_f64_dot_norm_sse",
            vec![vec![sym("pa"), sym("ptr")], vec![sym("pb"), sym("ptr")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("f64"), sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("d1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim4"), sym("i64"), vec![sym("and"), sym("m"), -4]],
                            vec![sym("dres"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("nres"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim4")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb0"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vadd"),
                                        sym("d0"),
                                        vec![sym("vmul"), vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb0")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("n0"),
                                    vec![sym("vadd"), sym("n0"), vec![sym("vmul"), sym("vb0"), sym("vb0")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb1"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d1"),
                                    vec![
                                        sym("vadd"),
                                        sym("d1"),
                                        vec![sym("vmul"), vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16], sym("vb1")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("n1"),
                                    vec![sym("vadd"), sym("n1"), vec![sym("vmul"), sym("vb1"), sym("vb1")]]
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 32]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                        ],
                        vec![sym("set!"), sym("d0"), vec![sym("vadd"), sym("d0"), sym("d1")]],
                        vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), sym("n1")]],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vadd"),
                                        sym("d0"),
                                        vec![sym("vmul"), vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb")]
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), vec![sym("vmul"), sym("vb"), sym("vb")]]],
                                vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                                vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("dres"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("d0"), 0],
                                vec![sym("vget"), sym("f64"), sym("d0"), 1]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("nres"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("n0"), 0],
                                vec![sym("vget"), sym("f64"), sym("n0"), 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("let"),
                                vec![vec![sym("sb"), sym("f64"), vec![sym("load"), sym("f64"), sym("cb"), 0]]],
                                vec![
                                    sym("set!"),
                                    sym("dres"),
                                    vec![
                                        sym("fadd"),
                                        sym("dres"),
                                        vec![sym("fmul"), vec![sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("nres"),
                                    vec![sym("fadd"), sym("nres"), vec![sym("fmul"), sym("sb"), sym("sb")]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("d1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("d2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("d3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n0"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n1"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n2"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![
                                sym("n3"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                            ],
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("lim8"), sym("i64"), vec![sym("and"), sym("m"), -8]],
                            vec![sym("dres"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("nres"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim8")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb0"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        sym("vb0"),
                                        sym("d0")
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("vb0"), sym("vb0"), sym("n0")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb1"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d1"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                        sym("vb1"),
                                        sym("d1")
                                    ]
                                ],
                                vec![sym("set!"), sym("n1"), vec![sym("vfma"), sym("vb1"), sym("vb1"), sym("n1")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb2"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 32]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d2"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                        sym("vb2"),
                                        sym("d2")
                                    ]
                                ],
                                vec![sym("set!"), sym("n2"), vec![sym("vfma"), sym("vb2"), sym("vb2"), sym("n2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb3"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 48]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d3"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                        sym("vb3"),
                                        sym("d3")
                                    ]
                                ],
                                vec![sym("set!"), sym("n3"), vec![sym("vfma"), sym("vb3"), sym("vb3"), sym("n3")]]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 64]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 64]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ],
                        vec![sym("set!"), sym("d0"), vec![sym("vadd"), sym("d0"), sym("d1")]],
                        vec![sym("set!"), sym("d2"), vec![sym("vadd"), sym("d2"), sym("d3")]],
                        vec![sym("set!"), sym("d0"), vec![sym("vadd"), sym("d0"), sym("d2")]],
                        vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), sym("n1")]],
                        vec![sym("set!"), sym("n2"), vec![sym("vadd"), sym("n2"), sym("n3")]],
                        vec![sym("set!"), sym("n0"), vec![sym("vadd"), sym("n0"), sym("n2")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 2], sym("m")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vb"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("d0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        sym("vb"),
                                        sym("d0")
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("vb"), sym("vb"), sym("n0")]]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 16]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 16]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 2]]
                        ],
                        vec![
                            sym("set!"),
                            sym("dres"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("d0"), 0],
                                vec![sym("vget"), sym("f64"), sym("d0"), 1]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("nres"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("n0"), 0],
                                vec![sym("vget"), sym("f64"), sym("n0"), 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("let"),
                                vec![vec![sym("sb"), sym("f64"), vec![sym("load"), sym("f64"), sym("cb"), 0]]],
                                vec![
                                    sym("set!"),
                                    sym("dres"),
                                    vec![
                                        sym("fadd"),
                                        sym("dres"),
                                        vec![sym("fmul"), vec![sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("nres"),
                                    vec![sym("fadd"), sym("nres"), vec![sym("fmul"), sym("sb"), sym("sb")]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ca"), sym("ptr"), sym("pa")],
                            vec![sym("cb"), sym("ptr"), sym("pb")],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("dres"), sym("f64"), vec![sym("f"), 0.0]],
                            vec![sym("nres"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("m")],
                            vec![
                                sym("let"),
                                vec![vec![sym("sb"), sym("f64"), vec![sym("load"), sym("f64"), sym("cb"), 0]]],
                                vec![
                                    sym("set!"),
                                    sym("dres"),
                                    vec![
                                        sym("fadd"),
                                        sym("dres"),
                                        vec![sym("fmul"), vec![sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("nres"),
                                    vec![sym("fadd"), sym("nres"), vec![sym("fmul"), sym("sb"), sym("sb")]]
                                ]
                            ],
                            vec![sym("set!"), sym("ca"), vec![sym("ptr+"), sym("ca"), 8]],
                            vec![sym("set!"), sym("cb"), vec![sym("ptr+"), sym("cb"), 8]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("dres"), sym("nres")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_f64_box2",
            vec![vec![sym("x"), sym("f64")], vec![sym("y"), sym("f64")]],
            sym("->"),
            vec![sym("val"), sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 32]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                    vec![
                        sym("progn"),
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 4312],
                            vec![sym("store"), sym("f64"), sym("pp"), 8, sym("x")],
                            vec![sym("store"), sym("i64"), sym("pp"), 16, 4312],
                            vec![sym("store"), sym("f64"), sym("pp"), 24, sym("y")],
                            vec![
                                sym("ret"),
                                vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]],
                                vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 16], 5]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("xb"), sym("i64"), vec![sym("f64->bits"), sym("x")]],
                            vec![sym("yb"), sym("i64"), vec![sym("f64->bits"), sym("y")]],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, 4312],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("xb")],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, 4312],
                        vec![sym("store"), sym("i64"), sym("pp"), 24, sym("yb")],
                        vec![
                            sym("ret"),
                            vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]],
                            vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("p"), 16], 5]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Expose pointer-based dot operations and foreign buffer allocation.
// local
fn xa_air_rt_pal_ffi_dot_and_allocation() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_f64_dot_ptr_u",
            vec![vec![sym("ap"), sym("val")], vec![sym("bp"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 0],
                vec![sym("call-void"), "rt_w1s_chk_cap", 512]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("ap")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("bp")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), sym("wa"), vec![sym("or"), sym("wb"), sym("wn")]], 7],
                            0
                        ],
                        vec![sym(">="), vec![sym("or"), sym("wa"), sym("wb")], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("sar"), sym("wn"), 3]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), vec![sym("f"), 0.0]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("f"), 0.0]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("a"), sym("i64"), vec![sym("sar"), sym("wa"), 3]],
                                vec![sym("b"), sym("i64"), vec![sym("sar"), sym("wb"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("a"), 0], vec![sym("=="), sym("b"), 0]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                                    vec![sym("ret"), vec![sym("f"), 0.0]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("n"), 4],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_pal_f64_dot_avx",
                                    vec![sym("i64->ptr"), sym("a")],
                                    vec![sym("i64->ptr"), sym("b")],
                                    sym("n")
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_pal_f64_dot_sse",
                                    vec![sym("i64->ptr"), sym("a")],
                                    vec![sym("i64->ptr"), sym("b")],
                                    sym("n")
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("a"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ap")]],
                    vec![sym("b"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("bp")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![sym("f"), 0.0]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("f"), 0.0]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("a"), 0], vec![sym("=="), sym("b"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![sym("f"), 0.0]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("a"), vec![sym("shl"), sym("n"), 3]],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("b"), vec![sym("shl"), sym("n"), 3]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">="), sym("n"), 4],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                            0
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_pal_f64_dot_avx",
                        vec![sym("i64->ptr"), sym("a")],
                        vec![sym("i64->ptr"), sym("b")],
                        sym("n")
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_pal_f64_dot_sse",
                        vec![sym("i64->ptr"), sym("a")],
                        vec![sym("i64->ptr"), sym("b")],
                        sym("n")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_f64_dot_ptr",
            vec![vec![sym("ap"), sym("val")], vec![sym("bp"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_f64_box",
                vec![sym("call"), "rt_ffi_f64_dot_ptr_u", sym("ap"), sym("bp"), sym("nv")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_f64_dot_norm_ptr",
            vec![vec![sym("ap"), sym("val")], vec![sym("bp"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val"), sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 0],
                vec![sym("call-void"), "rt_w1s_chk_cap", 512]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("ap")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("bp")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), sym("wa"), vec![sym("or"), sym("wb"), sym("wn")]], 7],
                            0
                        ],
                        vec![sym(">="), vec![sym("or"), sym("wa"), sym("wb")], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("sar"), sym("wn"), 3]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), vec![None], vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), 0],
                            vec![sym("tailcall"), "rt_pal_f64_box2", vec![sym("f"), 0.0], vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("a"), sym("i64"), vec![sym("sar"), sym("wa"), 3]],
                                vec![sym("b"), sym("i64"), vec![sym("sar"), sym("wb"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("a"), 0], vec![sym("=="), sym("b"), 0]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                                    vec![sym("ret"), vec![None], vec![None]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("n"), 4],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("d"), sym("f64")], vec![sym("n2"), sym("f64")]],
                                    vec![
                                        sym("call"),
                                        "rt_pal_f64_dot_norm_avx",
                                        vec![sym("i64->ptr"), sym("a")],
                                        vec![sym("i64->ptr"), sym("b")],
                                        sym("n")
                                    ],
                                    vec![sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("d"), sym("f64")], vec![sym("n2"), sym("f64")]],
                                    vec![
                                        sym("call"),
                                        "rt_pal_f64_dot_norm_sse",
                                        vec![sym("i64->ptr"), sym("a")],
                                        vec![sym("i64->ptr"), sym("b")],
                                        sym("n")
                                    ],
                                    vec![sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("a"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ap")]],
                    vec![sym("b"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("bp")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None], vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("tailcall"), "rt_pal_f64_box2", vec![sym("f"), 0.0], vec![sym("f"), 0.0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("a"), 0], vec![sym("=="), sym("b"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None], vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("a"), vec![sym("shl"), sym("n"), 3]],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("b"), vec![sym("shl"), sym("n"), 3]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">="), sym("n"), 4],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                            0
                        ]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("d"), sym("f64")], vec![sym("n2"), sym("f64")]],
                        vec![
                            sym("call"),
                            "rt_pal_f64_dot_norm_avx",
                            vec![sym("i64->ptr"), sym("a")],
                            vec![sym("i64->ptr"), sym("b")],
                            sym("n")
                        ],
                        vec![sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("d"), sym("f64")], vec![sym("n2"), sym("f64")]],
                        vec![
                            sym("call"),
                            "rt_pal_f64_dot_norm_sse",
                            vec![sym("i64->ptr"), sym("a")],
                            vec![sym("i64->ptr"), sym("b")],
                            sym("n")
                        ],
                        vec![sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_alloc_buf",
            vec![vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("n"), 4095], -4096]],
                        vec![sym("m"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon", sym("sz")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("tailcall"), "rt_ffi_u64_to_val", sym("m")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_free_buf",
            vec![vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("n"), 4095], -4096]]],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("sz")],
                    vec![sym("call"), "rt_pal_munmap", sym("p"), sym("sz")],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ]
    ]
}

/// Read and write file descriptors directly into foreign memory.
// local
fn xa_air_rt_pal_ffi_fd_buffers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_sys_fd_read_ptr",
            vec![vec![sym("fdv"), sym("val")], vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("fdv")]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">"), sym("fd"), 2147483647]],
                    vec![sym("tailcall"), "rt_ffi_i64_to_val", -9]
                ],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("tailcall"), "rt_ffi_i64_to_val", 0]],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                vec![
                    sym("let"),
                    vec![vec![sym("r"), sym("i64"), -4]],
                    vec![
                        sym("while"),
                        vec![sym("=="), sym("r"), -4],
                        vec![sym("set!"), sym("r"), vec![sym("call"), "rt_pal_read", sym("fd"), sym("p"), sym("n")]]
                    ],
                    vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("r")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_fd_read_exact_ptr",
            vec![vec![sym("fdv"), sym("val")], vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("fdv")]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">"), sym("fd"), 2147483647]],
                    vec![sym("tailcall"), "rt_ffi_i64_to_val", -9]
                ],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("tailcall"), "rt_ffi_i64_to_val", 0]],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                vec![
                    sym("let"),
                    vec![vec![sym("got"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("got"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("r"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_pal_read",
                                        sym("fd"),
                                        vec![sym("+"), sym("p"), sym("got")],
                                        vec![sym("-"), sym("n"), sym("got")]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("r"), -4], vec![sym("continue")]],
                            vec![sym("if"), vec![sym("<"), sym("r"), 0], vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("r")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("r"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("got"), 0],
                                    vec![sym("tailcall"), "rt_ffi_i64_to_val", 0],
                                    vec![sym("tailcall"), "rt_ffi_i64_to_val", -1]
                                ]
                            ],
                            vec![sym("set!"), sym("got"), vec![sym("+"), sym("got"), sym("r")]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("got")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_fd_write_ptr",
            vec![vec![sym("fdv"), sym("val")], vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("fdv")]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">"), sym("fd"), 2147483647]],
                    vec![sym("tailcall"), "rt_ffi_i64_to_val", -9]
                ],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("tailcall"), "rt_ffi_i64_to_val", 0]],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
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
                                    sym("w"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_pal_write",
                                        sym("fd"),
                                        vec![sym("+"), sym("p"), sym("sent")],
                                        vec![sym("-"), sym("n"), sym("sent")]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("w"), -4], vec![sym("continue")]],
                            vec![sym("if"), vec![sym("<"), sym("w"), 0], vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("w")]],
                            vec![sym("if"), vec![sym("=="), sym("w"), 0], vec![sym("tailcall"), "rt_ffi_i64_to_val", -5]],
                            vec![sym("set!"), sym("sent"), vec![sym("+"), sym("sent"), sym("w")]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_i64_to_val", sym("sent")]
                ]
            ]
        ]
    ]
}

/// GC-rooted single-instance FFI state cell (rt_ffi_state_root in rt_static_roots_start..end).
// local
fn xa_air_rt_pal_ffi_state() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_state_get",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_state_thread"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("ret"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ffi_state_root"]], 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_state_set",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_state_thread"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("depth"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("arr"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 63424]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("depth")],
                            vec![
                                sym("let"),
                                vec![vec![sym("ent"), sym("i64"), vec![sym("+"), sym("arr"), vec![sym("shl"), sym("i"), 5]]]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ent")],
                                    16,
                                    vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16], 1]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("store"),
                sym("val"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ffi_state_root"]],
                0,
                sym("v")
            ],
            vec![sym("ret"), sym("v")]
        ]
    ]
}

/// Return FFI value marshaling, cleanup unwind, error buffer, and foreign-memory builtins (§3.2). Every builtin that
/// reads, writes, copies, allocates or frees foreign memory (and the raw-pointer sys-fd-*-ptr ones) starts with the
/// Tier-1 gate (sandbox == 2 tail-calls rt_ffi_sb_cap_val): a host closure handed to a sandbox reaches these entries
/// past every static check. So do the c-str marshalers (rt_ffi_val_to_cstr_buf, rt_ffi_cstr_to_val), behind the gate
/// air-lower emits ahead of every extern-c call and ffi-callback address. ffi-ptr-add, ffi-null-ptr, ffi-ptr-null?
/// and the scalar marshalers only compute, compare or convert integers and floats.
pub fn xa_air_rt_pal_ffi_routines() -> Val {
    let __th_1 = xa_air_rt_pal_ffi_fd_buffers();
    let __th_2 = xa_append_fast(xa_air_rt_pal_ffi_state(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_pal_ffi_dot_and_allocation(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_sse(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_avx(), __th_4);
    let __th_6 = xa_append_fast(xa_air_rt_pal_ffi_dot_sse(), __th_5);
    let __th_7 = xa_append_fast(xa_air_rt_pal_ffi_dot_avx(), __th_6);
    let __th_8 = xa_append_fast(xa_air_rt_pal_ffi_i64_vectors(), __th_7);
    let __th_9 = xa_append_fast(xa_air_rt_pal_ffi_f64_vectors(), __th_8);
    let __th_10 = xa_append_fast(xa_air_rt_pal_ffi_byte_memory(), __th_9);
    let __th_11 = xa_append_fast(xa_air_rt_pal_ffi_secret_memory(), __th_10);
    let __th_12 = xa_append_fast(xa_air_rt_pal_ffi_i32_and_fx_scalars(), __th_11);
    let __th_13 = xa_append_fast(xa_air_rt_pal_ffi_wide_scalars(), __th_12);
    let __th_14 = xa_append_fast(xa_air_rt_pal_ffi_bytes_and_strings(), __th_13);
    let __th_15 = xa_append_fast(xa_air_rt_pal_ffi_errors_and_pointers(), __th_14);
    let __th_16 = xa_append_fast(xa_air_rt_pal_ffi_strings_and_cleanup(), __th_15);
    xa_append_fast(xa_air_rt_pal_ffi_scalars(), __th_16)
}

/// Scan the remaining JSON string with bounded word loads, then copy only after validation.
// local
fn xa_air_rt_pal_ffi_json_long() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_scan_copy_json_str_long",
            vec![
                vec![sym("d"), sym("i64")],
                vec![sym("room"), sym("i64")],
                vec![sym("s"), sym("i64")],
                vec![sym("start"), sym("i64")],
                vec![sym("end"), sym("i64")],
                vec![sym("j"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("s")]]],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("j"), 16], sym("end")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v32"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                    ],
                                    vec![
                                        sym("q"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                    ],
                                    vec![
                                        sym("b"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("j"), 16], sym("end")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("w"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("j")]
                                            ],
                                            vec![
                                                sym("hit"),
                                                sym("i64"),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("vor"),
                                                        vec![sym("vgt"), sym("v32"), sym("w")],
                                                        vec![sym("vor"), vec![sym("veq"), sym("w"), sym("q")], vec![sym("veq"), sym("w"), sym("b")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hit"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), vec![sym("ctz"), sym("hit")]]],
                                                vec![sym("break")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 16]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("j"), 8], sym("end")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), sym("j")]],
                                    vec![sym("q"), sym("i64"), vec![sym("xor"), sym("w"), 2459565876494606882]],
                                    vec![sym("b"), sym("i64"), vec![sym("xor"), sym("w"), 6655295901103053916]],
                                    vec![
                                        sym("low"),
                                        sym("i64"),
                                        vec![sym("or"), sym("w"), vec![sym("-"), sym("w"), 2314885530818453536]]
                                    ],
                                    vec![
                                        sym("m"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            sym("low"),
                                            vec![
                                                sym("or"),
                                                vec![sym("and"), vec![sym("-"), sym("q"), 72340172838076673], vec![sym("xor"), sym("q"), -1]],
                                                vec![sym("and"), vec![sym("-"), sym("b"), 72340172838076673], vec![sym("xor"), sym("b"), -1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("hit"), sym("i64"), vec![sym("and"), sym("m"), -9187201950435737472]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("hit"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("j"),
                                            vec![sym("+"), sym("j"), vec![sym("shr"), vec![sym("ctz"), sym("hit")], 3]]
                                        ],
                                        vec![sym("break")]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("end")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("j")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("b"), 32],
                                vec![sym(">="), sym("b"), 128],
                                vec![sym("=="), sym("b"), 34],
                                vec![sym("=="), sym("b"), 92]
                            ],
                            vec![sym("break")]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![sym("if"), vec![sym("=="), sym("j"), sym("end")], vec![sym("ret"), vec![sym("fix-word"), -16]]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("j")]],
                        34
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), -8]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("n"), sym("i64"), vec![sym("-"), sym("j"), sym("start")]]],
                    vec![sym("if"), vec![sym(">"), sym("n"), sym("room")], vec![sym("ret"), vec![sym("fix-word"), -32]]],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_json_copy_span",
                        sym("d"),
                        vec![sym("+"), sym("s"), sym("start")],
                        sym("n"),
                        vec![sym("+"), sym("j"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_json_copy_span",
            vec![
                vec![sym("d"), sym("i64")],
                vec![sym("s"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("next"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("n"), 0], vec![sym("=="), sym("d"), sym("s")]],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("next"), 3]]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("d")]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("s")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<="), vec![sym("+"), sym("s"), sym("n")], sym("d")],
                        vec![sym("u<="), vec![sym("+"), sym("d"), sym("n")], sym("s")]
                    ],
                    vec![sym("memcpy"), sym("dp"), sym("sp"), sym("n")],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("d"), sym("s")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("while"),
                                vec![sym(">="), sym("n"), 8],
                                vec![sym("set!"), sym("n"), vec![sym("-"), sym("n"), 8]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    sym("n"),
                                    vec![sym("load"), sym("i64"), sym("sp"), sym("n")]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("n"), 0],
                                vec![sym("set!"), sym("n"), vec![sym("-"), sym("n"), 1]],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("dp"),
                                    sym("n"),
                                    vec![sym("load"), sym("i8"), sym("sp"), sym("n")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("n")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    sym("i"),
                                    vec![sym("load"), sym("i64"), sym("sp"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("n")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("dp"),
                                    sym("i"),
                                    vec![sym("load"), sym("i8"), sym("sp"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("next"), 3]]]
        ]
    ]
}

/// Emit the gated JSON scan-copy entry and its cold checked BigInt path.
// local
fn xa_air_rt_pal_ffi_json_entry() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_scan_copy_json_str",
            vec![
                vec![sym("dpv"), sym("val")],
                vec![sym("dov"), sym("val")],
                vec![sym("dcv"), sym("val")],
                vec![sym("spv"), sym("val")],
                vec![sym("sov"), sym("val")],
                vec![sym("sev"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dpv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("dov")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("dcv")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("spv")]],
                    vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("sov")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("sev")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), vec![sym("or"), sym("wd"), sym("wo")], sym("wc")],
                                    vec![sym("or"), vec![sym("or"), sym("ws"), sym("wl")], sym("we")]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![
                            sym("<"),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("-"), sym("wd"), 8], sym("wd")],
                                vec![sym("or"), vec![sym("-"), sym("ws"), 8], sym("ws")]
                            ],
                            0
                        ],
                        vec![sym("u>"), sym("wo"), sym("wc")],
                        vec![sym("u>="), vec![sym("or"), sym("wc"), sym("we")], 2147483648],
                        vec![sym("u>"), sym("wl"), sym("we")]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_scan_copy_json_str_slow",
                        sym("dpv"),
                        sym("dov"),
                        sym("dcv"),
                        sym("spv"),
                        sym("sov"),
                        sym("sev")
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("wl"), sym("we")], vec![sym("ret"), vec![sym("fix-word"), -16]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("s_cur"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("ws"), sym("wl")], 3]],
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("s_cur")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), 0]], 34],
                        vec![sym("ret"), vec![sym("fix-word"), -16]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("d"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("wd"), sym("wo")], 3]],
                            vec![sym("room"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("wc"), sym("wo")], 3]]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), vec![sym("-"), sym("we"), sym("wl")], 136],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("w"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 1]
                                            ],
                                            vec![
                                                sym("v32"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                            ],
                                            vec![
                                                sym("q"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                            ],
                                            vec![
                                                sym("b"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                            ],
                                            vec![
                                                sym("hit"),
                                                sym("i64"),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("vor"),
                                                        vec![sym("vgt"), sym("v32"), sym("w")],
                                                        vec![sym("vor"), vec![sym("veq"), sym("w"), sym("q")], vec![sym("veq"), sym("w"), sym("b")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("hit"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("s"), sym("i64"), vec![sym("shr"), sym("ws"), 3]],
                                                    vec![sym("start"), sym("i64"), vec![sym("+"), vec![sym("shr"), sym("wl"), 3], 1]]
                                                ],
                                                vec![
                                                    sym("tailcall"),
                                                    "rt_ffi_scan_copy_json_str_long",
                                                    sym("d"),
                                                    sym("room"),
                                                    sym("s"),
                                                    sym("start"),
                                                    vec![sym("shr"), sym("we"), 3],
                                                    vec![sym("+"), sym("start"), 16]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("n"), sym("i64"), vec![sym("ctz"), sym("hit")]]],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("n"), 1]]],
                                                    34
                                                ],
                                                vec![sym("ret"), vec![sym("fix-word"), -8]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("n"), sym("room")],
                                                vec![sym("ret"), vec![sym("fix-word"), -32]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("n"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("d")]],
                                                        vec![sym("p"), sym("ptr"), vec![sym("ptr+"), sym("sp"), 1]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("n"), 1],
                                                        vec![sym("store"), sym("i8"), sym("dp"), 0, vec![sym("load"), sym("i8"), sym("p"), 0]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<"), sym("n"), 4],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![sym("a"), sym("i16"), vec![sym("load"), sym("i16"), sym("p"), 0]],
                                                                    vec![sym("z"), sym("i16"), vec![sym("load"), sym("i16"), sym("p"), vec![sym("-"), sym("n"), 2]]]
                                                                ],
                                                                vec![sym("store"), sym("i16"), sym("dp"), 0, sym("a")],
                                                                vec![sym("store"), sym("i16"), sym("dp"), vec![sym("-"), sym("n"), 2], sym("z")]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("<"), sym("n"), 8],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![
                                                                        vec![sym("a"), sym("i32"), vec![sym("load"), sym("i32"), sym("p"), 0]],
                                                                        vec![sym("z"), sym("i32"), vec![sym("load"), sym("i32"), sym("p"), vec![sym("-"), sym("n"), 4]]]
                                                                    ],
                                                                    vec![sym("store"), sym("i32"), sym("dp"), 0, sym("a")],
                                                                    vec![sym("store"), sym("i32"), sym("dp"), vec![sym("-"), sym("n"), 4], sym("z")]
                                                                ],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![
                                                                        vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 0]],
                                                                        vec![sym("z"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("-"), sym("n"), 8]]]
                                                                    ],
                                                                    vec![sym("store"), sym("i64"), sym("dp"), 0, sym("a")],
                                                                    vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 8], sym("z")]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("ret"),
                                                vec![sym("fix-word"), vec![sym("+"), sym("wl"), vec![sym("shl"), vec![sym("+"), sym("n"), 2], 3]]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("s"), sym("i64"), vec![sym("shr"), sym("ws"), 3]],
                                        vec![sym("start"), sym("i64"), vec![sym("+"), vec![sym("shr"), sym("wl"), 3], 1]]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_ffi_scan_copy_json_str_long",
                                        sym("d"),
                                        sym("room"),
                                        sym("s"),
                                        sym("start"),
                                        vec![sym("shr"), sym("we"), 3],
                                        sym("start")
                                    ]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("s"), sym("i64"), vec![sym("shr"), sym("ws"), 3]],
                                        vec![sym("start"), sym("i64"), vec![sym("+"), vec![sym("shr"), sym("wl"), 3], 1]]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_ffi_scan_copy_json_str_long",
                                        sym("d"),
                                        sym("room"),
                                        sym("s"),
                                        sym("start"),
                                        vec![sym("shr"), sym("we"), 3],
                                        sym("start")
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_scan_copy_json_str_slow",
            vec![
                vec![sym("dpv"), sym("val")],
                vec![sym("dov"), sym("val")],
                vec![sym("dcv"), sym("val")],
                vec![sym("spv"), sym("val")],
                vec![sym("sov"), sym("val")],
                vec![sym("sev"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("d"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("dpv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("dov")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("dcv")]],
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("spv")]],
                    vec![sym("lo"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("sov")]],
                    vec![sym("end"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("sev")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("d"), 0], vec![sym("=="), sym("s"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u>"), sym("off"), sym("cap")],
                        vec![sym("u>"), sym("cap"), 268435456],
                        vec![sym("u>"), sym("lo"), sym("end")],
                        vec![sym("u>"), sym("end"), 268435456]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("cap")],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("lo"), sym("end")],
                        vec![
                            sym("!="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("lo")]
                            ],
                            34
                        ]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), -16]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_scan_copy_json_str_long",
                    vec![sym("+"), sym("d"), sym("off")],
                    vec![sym("-"), sym("cap"), sym("off")],
                    sym("s"),
                    vec![sym("+"), sym("lo"), 1],
                    sym("end"),
                    vec![sym("+"), sym("lo"), 1]
                ]
            ]
        ]
    ]
}

/// Share the unchecked decimal loop after both fast and cold paths have validated the spans.
// local
fn xa_air_rt_pal_ffi_parse_i64_body() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("pos"), sym("end")],
            vec![sym("ret"), vec![sym("fix-word"), -16]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("s")]],
                vec![
                    sym("b"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                ],
                vec![sym("neg"), sym("i64"), 0],
                vec![sym("acc"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("b"), 45],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("neg"), 1],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("pos"), sym("end")],
                        vec![sym("ret"), vec![sym("fix-word"), -16]]
                    ],
                    vec![
                        sym("set!"),
                        sym("b"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                    ]
                ]
            ],
            vec![sym("set!"), sym("b"), vec![sym("-"), sym("b"), 48]],
            vec![sym("if"), vec![sym("u>"), sym("b"), 9], vec![sym("ret"), vec![sym("fix-word"), -16]]],
            vec![
                sym("while"),
                vec![sym("u<="), sym("b"), 9],
                vec![sym("set!"), sym("acc"), vec![sym("+"), vec![sym("*"), sym("acc"), 10], sym("b")]],
                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                vec![sym("if"), vec![sym("=="), sym("pos"), sym("end")], vec![sym("break")]],
                vec![
                    sym("set!"),
                    sym("b"),
                    vec![
                        sym("-"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                        48
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("neg"), 0],
                vec![sym("set!"), sym("acc"), vec![sym("-"), 0, sym("acc")]]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out")], 0, sym("acc")],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
        ]
    ]
}

/// Emit the gated decimal parser with no calls on the fixnum path and checked pointer math otherwise.
// local
fn xa_air_rt_pal_ffi_parse_i64_routines() -> Val {
    vec![
        xa_append_fast(
            vec![
                sym("routine"),
                "rt_ffi_parse_i64_to",
                vec![
                    vec![sym("sv"), sym("val")],
                    vec![sym("pv"), sym("val")],
                    vec![sym("ev"), sym("val")],
                    vec![sym("ov"), sym("val")],
                    vec![sym("ofv"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
                ]
            ],
            vec![
                xa_append_fast(
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                            vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                            vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("ev")]],
                            vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                            vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("ofv")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("or"),
                                            vec![sym("or"), sym("ws"), sym("wp")],
                                            vec![sym("or"), sym("we"), vec![sym("or"), sym("wo"), sym("wf")]]
                                        ],
                                        7
                                    ],
                                    0
                                ],
                                vec![
                                    sym("<"),
                                    vec![
                                        sym("or"),
                                        vec![sym("or"), vec![sym("-"), sym("ws"), 8], sym("ws")],
                                        vec![sym("or"), vec![sym("-"), sym("wo"), 8], sym("wo")]
                                    ],
                                    0
                                ],
                                vec![sym("u>"), sym("wp"), sym("we")],
                                vec![sym("u>"), sym("we"), 2147483648],
                                vec![sym("<="), sym("wf"), vec![sym("-"), 0, sym("wo")]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_ffi_parse_i64_to_slow",
                                sym("sv"),
                                sym("pv"),
                                sym("ev"),
                                sym("ov"),
                                sym("ofv")
                            ]
                        ]
                    ],
                    vec![
                        xa_append_fast(
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("s"), sym("i64"), vec![sym("shr"), sym("ws"), 3]],
                                    vec![sym("pos"), sym("i64"), vec![sym("shr"), sym("wp"), 3]],
                                    vec![sym("end"), sym("i64"), vec![sym("shr"), sym("we"), 3]],
                                    vec![
                                        sym("out"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("shr"), sym("wo"), 3], vec![sym("sar"), sym("wf"), 3]]
                                    ]
                                ]
                            ],
                            xa_air_rt_pal_ffi_parse_i64_body()
                        )
                    ]
                )
            ]
        ),
        xa_append_fast(
            vec![
                sym("routine"),
                "rt_ffi_parse_i64_to_slow",
                vec![
                    vec![sym("sv"), sym("val")],
                    vec![sym("pv"), sym("val")],
                    vec![sym("ev"), sym("val")],
                    vec![sym("ov"), sym("val")],
                    vec![sym("ofv"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")]
            ],
            vec![
                xa_append_fast(
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                            vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                            vec![sym("end"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                            vec![sym("base"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                            vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ofv")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("s"), 0], vec![sym("=="), sym("base"), 0]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("u>"), sym("pos"), sym("end")], vec![sym("u>"), sym("end"), 268435456]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")]
                    ],
                    vec![
                        xa_append_fast(
                            vec![
                                sym("let"),
                                vec![vec![sym("out"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("base"), sym("off")]]],
                                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("out"), 8]
                            ],
                            xa_air_rt_pal_ffi_parse_i64_body()
                        )
                    ]
                )
            ]
        )
    ]
}

/// Shared JSON float parser kernel reached via `tailcall` from both the fast and cold entrypoints.
/// Validates `[-]DIGITS[.DIGITS][(e|E)[+|-]DIGITS]`, accumulates up to 18 significant digits into
/// an unboxed i64 mantissa, scales by 10^|e10| computed inline via IEEE-754 square-and-multiply with
/// saturating short-circuit to +/-Inf or +/-0.0, and stores raw 8 bytes at `out`. Returns `(fix-word -16)`
/// (user-visible `-2`) on any syntax error without writing to `out`, else `(fix-word (shl pos 3))`.
/// Kept in an out-of-line helper so the fast/slow entrypoints compile 100% frameless.
// local
fn xa_air_rt_pal_ffi_parse_f64_core_body() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("pos"), sym("end")],
            vec![sym("ret"), vec![sym("fix-word"), -16]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("s")]],
                vec![
                    sym("b"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                ],
                vec![sym("neg"), sym("i64"), 0],
                vec![sym("m"), sym("i64"), 0],
                vec![sym("ndig"), sym("i64"), 0],
                vec![sym("e10"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("b"), 45],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("neg"), 1],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("pos"), sym("end")],
                        vec![sym("ret"), vec![sym("fix-word"), -16]]
                    ],
                    vec![
                        sym("set!"),
                        sym("b"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), vec![sym("-"), sym("b"), 48], 9],
                vec![sym("ret"), vec![sym("fix-word"), -16]]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("pos"), sym("end")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("d"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                48
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("ndig"), 18],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("!="), sym("m"), 0], vec![sym("!="), sym("d"), 0]],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("m"), vec![sym("+"), vec![sym("*"), sym("m"), 10], sym("d")]],
                                vec![sym("set!"), sym("ndig"), vec![sym("+"), sym("ndig"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("e10"), vec![sym("+"), sym("e10"), 1]]
                    ],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("pos"), sym("end")],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                        46
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                        vec![
                            sym("let"),
                            vec![vec![sym("frac_start"), sym("i64"), sym("pos")]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("end")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
                                            vec![
                                                sym("-"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                                48
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("ndig"), 18],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("!="), sym("m"), 0], vec![sym("!="), sym("d"), 0]],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("m"), vec![sym("+"), vec![sym("*"), sym("m"), 10], sym("d")]],
                                                    vec![sym("set!"), sym("ndig"), vec![sym("+"), sym("ndig"), 1]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("e10"), vec![sym("-"), sym("e10"), 1]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("pos"), sym("frac_start")],
                                vec![sym("ret"), vec![sym("fix-word"), -16]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("pos"), sym("end")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ec"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("ec"), 101], vec![sym("=="), sym("ec"), 69]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("es"), sym("i64"), 0],
                                vec![sym("ev"), sym("i64"), 0],
                                vec![sym("esaw"), sym("i64"), 0]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("pos"), sym("end")],
                                vec![sym("ret"), vec![sym("fix-word"), -16]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eb"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("eb"), 45],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("es"), 1],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("eb"), 43],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("pos"), sym("end")],
                                vec![sym("ret"), vec![sym("fix-word"), -16]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("end")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
                                            vec![
                                                sym("-"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                                48
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                                    vec![sym("set!"), sym("esaw"), 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("ev"), 1000000000],
                                        vec![sym("set!"), sym("ev"), vec![sym("+"), vec![sym("*"), sym("ev"), 10], sym("d")]]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("esaw"), 0], vec![sym("ret"), vec![sym("fix-word"), -16]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("es"), 0],
                                vec![sym("set!"), sym("ev"), vec![sym("-"), 0, sym("ev")]]
                            ],
                            vec![sym("set!"), sym("e10"), vec![sym("+"), sym("e10"), sym("ev")]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("m"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("f64"),
                        vec![sym("i64->ptr"), sym("out")],
                        0,
                        vec![sym("bits->f64"), vec![sym("if"), vec![sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("val"), sym("f64"), vec![sym("i64->f64"), sym("m")]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("e10"), 309],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("f64"),
                            vec![sym("i64->ptr"), sym("out")],
                            0,
                            vec![
                                sym("bits->f64"),
                                vec![sym("if"), vec![sym("!="), sym("neg"), 0], -4503599627370496, 9218868437227405312]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("e10"), -342],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("f64"),
                            vec![sym("i64->ptr"), sym("out")],
                            0,
                            vec![sym("bits->f64"), vec![sym("if"), vec![sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("e10"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ae"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("e10"), 0], vec![sym("-"), 0, sym("e10")], sym("e10")]
                            ],
                            vec![sym("pow"), sym("f64"), vec![sym("bits->f64"), 4607182418800017408]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("e10"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("ae"), 256],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("val"),
                                            vec![sym("fdiv"), sym("val"), vec![sym("bits->f64"), 8436737289693151036]]
                                        ],
                                        vec![sym("set!"), sym("ae"), vec![sym("-"), sym("ae"), 256]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 1], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4621819117588971520]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 2], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4636737291354636288]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 4], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4666723172467343360]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 8], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4726483295884279808]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 16], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4846369599423283200]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 32], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 5085611494797045271]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 64], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 5564284217833028085]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 128], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 6521906365687930162]]
                                    ]
                                ],
                                vec![sym("set!"), sym("val"), vec![sym("fdiv"), sym("val"), sym("pow")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("big256"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("ae"), 256], 1, 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("big256"), 0],
                                    vec![sym("set!"), sym("ae"), vec![sym("-"), sym("ae"), 256]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 1], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4621819117588971520]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 2], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4636737291354636288]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 4], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4666723172467343360]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 8], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4726483295884279808]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 16], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 4846369599423283200]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 32], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 5085611494797045271]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 64], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 5564284217833028085]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 128], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 6521906365687930162]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("ae"), 256], 0],
                                    vec![
                                        sym("set!"),
                                        sym("pow"),
                                        vec![sym("fmul"), sym("pow"), vec![sym("bits->f64"), 8436737289693151036]]
                                    ]
                                ],
                                vec![sym("set!"), sym("val"), vec![sym("fmul"), sym("val"), sym("pow")]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("big256"), 0],
                                    vec![
                                        sym("set!"),
                                        sym("val"),
                                        vec![sym("fmul"), sym("val"), vec![sym("bits->f64"), 8436737289693151036]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("neg"), 0],
                    vec![
                        sym("set!"),
                        sym("val"),
                        vec![sym("bits->f64"), vec![sym("xor"), vec![sym("f64->bits"), sym("val")], -9223372036854775808]]
                    ]
                ],
                vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("out")], 0, sym("val")],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
            ]
        ]
    ]
}

/// Emit the gated f64 decimal parser: a frameless common-case inline fast path (1..15 digits,
/// optional fraction, no exponent, 1-load `rt_d_pow10_16` scaling), a cold slow path, and the
/// full-range out-of-line parse kernel (`rt_ffi_parse_f64_core`).
// local
fn xa_air_rt_pal_ffi_parse_f64_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_parse_f64_to",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("ofv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("ev")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("ofv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("ws"), sym("wp")],
                                    vec![sym("or"), sym("we"), vec![sym("or"), sym("wo"), sym("wf")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![
                            sym("<"),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("-"), sym("ws"), 8], sym("ws")],
                                vec![sym("or"), vec![sym("-"), sym("wo"), 8], sym("wo")]
                            ],
                            0
                        ],
                        vec![sym("u>"), sym("wp"), sym("we")],
                        vec![sym("u>"), sym("we"), 2147483648],
                        vec![sym("<="), sym("wf"), vec![sym("-"), 0, sym("wo")]]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_parse_f64_to_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("ov"),
                        sym("ofv")
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("s"), sym("i64"), vec![sym("shr"), sym("ws"), 3]],
                        vec![sym("pos0"), sym("i64"), vec![sym("shr"), sym("wp"), 3]],
                        vec![sym("end"), sym("i64"), vec![sym("shr"), sym("we"), 3]],
                        vec![
                            sym("out"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("shr"), sym("wo"), 3], vec![sym("sar"), sym("wf"), 3]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("pos0"), sym("end")],
                        vec![sym("ret"), vec![sym("fix-word"), -16]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cur"), sym("i64"), sym("pos0")],
                            vec![sym("m"), sym("i64"), 0],
                            vec![sym("nf"), sym("i64"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("cur")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("b"), 45],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("nf"), 1],
                                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("cur"), sym("end")],
                                        vec![sym("ret"), vec![sym("fix-word"), -16]]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("b"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("cur")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), vec![sym("-"), sym("b"), 48], 9],
                                vec![sym("ret"), vec![sym("fix-word"), -16]]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("cur"), sym("end")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("cur")]
                                            ],
                                            48
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                                vec![sym("set!"), sym("m"), vec![sym("+"), vec![sym("*"), sym("m"), 10], sym("d")]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("m"), 1000000000000000],
                                    vec![sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos0"), sym("end"), sym("out")]
                                ],
                                vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("cur"), sym("end")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("cur")]
                                    ],
                                    46
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 1]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("cur"), sym("end")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("d"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("-"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("cur")]
                                                        ],
                                                        48
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                                            vec![sym("set!"), sym("m"), vec![sym("+"), vec![sym("*"), sym("m"), 10], sym("d")]],
                                            vec![sym("set!"), sym("nf"), vec![sym("+"), sym("nf"), 2]],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym(">="), sym("m"), 1000000000000000], vec![sym(">="), sym("nf"), 32]],
                                                vec![sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos0"), sym("end"), sym("out")]
                                            ],
                                            vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 1]]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("<"), sym("nf"), 2], vec![sym("ret"), vec![sym("fix-word"), -16]]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("cur"), sym("end")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ec"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("cur")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("ec"), 101], vec![sym("=="), sym("ec"), 69]],
                                    vec![sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos0"), sym("end"), sym("out")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("val"), sym("f64"), vec![sym("i64->f64"), sym("m")]],
                                vec![sym("fdig"), sym("i64"), vec![sym("shr"), sym("nf"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("fdig"), 0],
                                vec![
                                    sym("set!"),
                                    sym("val"),
                                    vec![
                                        sym("fdiv"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("f64"),
                                            vec![
                                                sym("i64->ptr"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("val->i64"), vec![sym("data"), "rt_d_pow10_16"]],
                                                    vec![sym("shl"), sym("fdig"), 3]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("nf"), 1], 0],
                                vec![
                                    sym("set!"),
                                    sym("val"),
                                    vec![sym("bits->f64"), vec![sym("xor"), vec![sym("f64->bits"), sym("val")], -9223372036854775808]]
                                ]
                            ],
                            vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("out")], 0, sym("val")],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cur"), 3]]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_parse_f64_to_slow",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("ofv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    vec![sym("end"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                    vec![sym("base"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ofv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("s"), 0], vec![sym("=="), sym("base"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("u>"), sym("pos"), sym("end")], vec![sym("u>"), sym("end"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                vec![
                    sym("let"),
                    vec![vec![sym("out"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("base"), sym("off")]]],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("out"), 8],
                    vec![sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos"), sym("end"), sym("out")]
                ]
            ]
        ],
        xa_append_fast(
            vec![
                sym("routine"),
                "rt_ffi_parse_f64_core",
                vec![
                    vec![sym("s"), sym("i64")],
                    vec![sym("pos"), sym("i64")],
                    vec![sym("end"), sym("i64")],
                    vec![sym("out"), sym("i64")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")]
            ],
            xa_air_rt_pal_ffi_parse_f64_core_body()
        )
    ]
}

/// Cold slow paths for the zero-copy FFI scan, span-eq, copy-at, and memcpy entrypoints.
/// Kept out-of-line so the hot entrypoints contain zero calls and compile 100% frameless.
// local
fn xa_air_rt_pal_ffi_scan_slow_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_scan_slow",
            vec![
                vec![sym("pv"), sym("val")],
                vec![sym("sv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("lo"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("sv")]],
                    vec![sym("hi"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ev")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("or"), vec![sym("<"), sym("lo"), 0], vec![sym("<"), sym("hi"), sym("lo")]],
                        vec![sym("u>"), sym("hi"), 268435456]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("hi"), 0],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("hi")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 0],
                    vec![sym("tailcall"), "rt_w1d_json_special", sym("p"), sym("lo"), sym("hi")],
                    vec![sym("tailcall"), "rt_w1d_skip_ws_rest", sym("p"), sym("lo"), sym("hi")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_span_eq_slow",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("litv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("litv")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wl"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wl"), 2]], 8]
                        ],
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                        vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("p"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("off"), 0], vec![sym("u>"), sym("n"), 268435456]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("n"), 0],
                            vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), sym("n")]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_eq_bytes_val",
                            sym("addr"),
                            sym("n"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("litv")], 2], 16],
                            sym("n")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_copy_at_slow",
            vec![
                vec![sym("dpv"), sym("val")],
                vec![sym("dov"), sym("val")],
                vec![sym("spv"), sym("val")],
                vec![sym("sov"), sym("val")],
                vec![sym("nv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("dp"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("dpv")]],
                    vec![sym("doff"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("dov")]],
                    vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("spv")]],
                    vec![sym("soff"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("sov")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("dp"), 0], vec![sym("=="), sym("sp"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("d"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("dp"), sym("doff")]],
                        vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("sp"), sym("soff")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("d"), 0], vec![sym("=="), sym("s"), 0]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                            vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("n")]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_memcpy_raw", sym("d"), sym("s"), sym("n")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_memcpy_slow",
            vec![vec![sym("dstv"), sym("val")], vec![sym("srcv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("d"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("dstv")]],
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("srcv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("d"), 0], vec![sym("=="), sym("s"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                        vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("n")]
                    ]
                ],
                vec![sym("tailcall"), "rt_ffi_memcpy_raw", sym("d"), sym("s"), sym("n")]
            ]
        ]
    ]
}

/// Zero-copy FFI scan, span-eq & short-span memcpy routines (tier-1 sandbox=2 gated, bounds/wrap checked).
/// Frameless foreign-buffer byte-equality comparison (`ffi-memeq p1 o1 p2 o2 n`) delegating to SIMD `rt_w1d_eq_bytes_val`.
// local
fn xa_air_rt_pal_ffi_memeq_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_memeq_slow",
            vec![
                vec![sym("p1v"), sym("val")],
                vec![sym("o1v"), sym("val")],
                vec![sym("p2v"), sym("val")],
                vec![sym("o2v"), sym("val")],
                vec![sym("nv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p1"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("p1v")]],
                    vec![sym("o1"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("o1v")]],
                    vec![sym("p2"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("p2v")]],
                    vec![sym("o2"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("o2v")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("p1"), 0], vec![sym("=="), sym("p2"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 268435456]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("a1"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p1"), sym("o1")]],
                        vec![sym("a2"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p2"), sym("o2")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("a1"), 0], vec![sym("=="), sym("a2"), 0]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call"), "rt_ffi_ptr_add_raw", sym("a1"), sym("n")],
                            vec![sym("call"), "rt_ffi_ptr_add_raw", sym("a2"), sym("n")]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("true")]]],
                    vec![sym("tailcall"), "rt_w1d_eq_bytes_val", sym("a1"), sym("n"), sym("a2"), sym("n")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_memeq",
            vec![
                vec![sym("p1v"), sym("val")],
                vec![sym("o1v"), sym("val")],
                vec![sym("p2v"), sym("val")],
                vec![sym("o2v"), sym("val")],
                vec![sym("nv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp1"), sym("i64"), vec![sym("val->i64"), sym("p1v")]],
                    vec![sym("wo1"), sym("i64"), vec![sym("val->i64"), sym("o1v")]],
                    vec![sym("wp2"), sym("i64"), vec![sym("val->i64"), sym("p2v")]],
                    vec![sym("wo2"), sym("i64"), vec![sym("val->i64"), sym("o2v")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("wp1"), sym("wo1")],
                                    vec![sym("or"), sym("wp2"), vec![sym("or"), sym("wo2"), sym("wn")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("wp1"), 0],
                        vec![sym("<="), sym("wp2"), 0],
                        vec![sym("<="), sym("wo1"), vec![sym("-"), 0, sym("wp1")]],
                        vec![sym("<="), sym("wo2"), vec![sym("-"), 0, sym("wp2")]],
                        vec![sym("u>"), sym("wn"), 2147483648]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_memeq_slow",
                        sym("p1v"),
                        sym("o1v"),
                        sym("p2v"),
                        sym("o2v"),
                        sym("nv")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("shr"), sym("wn"), 3]],
                        vec![
                            sym("a1"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("shr"), sym("wp1"), 3], vec![sym("sar"), sym("wo1"), 3]]
                        ],
                        vec![
                            sym("a2"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("shr"), sym("wp2"), 3], vec![sym("sar"), sym("wo2"), 3]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("true")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("n"), 4],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("a1")], 0]],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("a2")], 0]]
                                ],
                                vec![sym("true")],
                                vec![None]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("n"), 8],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("n"), 4],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("a1")], 0]],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("a2")], 0]]
                                            ],
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("a1")], vec![sym("-"), sym("n"), 4]]
                                                ],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("a2")], vec![sym("-"), sym("n"), 4]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("true")],
                                        vec![None]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("n"), 2],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("a1")], 0]],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("a2")], 0]]
                                            ],
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("a1")], vec![sym("-"), sym("n"), 2]]
                                                ],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("a2")], vec![sym("-"), sym("n"), 2]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("true")],
                                        vec![None]
                                    ]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("a1")], 0]],
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("a2")], 0]]
                                    ],
                                    vec![sym("true")],
                                    vec![None]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("n"), 32],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("p1"), sym("ptr"), vec![sym("i64->ptr"), sym("a1")]],
                                vec![sym("p2"), sym("ptr"), vec![sym("i64->ptr"), sym("a2")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("n"), 16],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("load"), sym("i64"), sym("p1"), 0],
                                                    vec![sym("load"), sym("i64"), sym("p2"), 0]
                                                ],
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("load"), sym("i64"), sym("p1"), vec![sym("-"), sym("n"), 8]],
                                                    vec![sym("load"), sym("i64"), sym("p2"), vec![sym("-"), sym("n"), 8]]
                                                ]
                                            ],
                                            0
                                        ],
                                        vec![sym("true")],
                                        vec![None]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("or"),
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("load"), sym("i64"), sym("p1"), 0],
                                                        vec![sym("load"), sym("i64"), sym("p2"), 0]
                                                    ],
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("load"), sym("i64"), sym("p1"), 8],
                                                        vec![sym("load"), sym("i64"), sym("p2"), 8]
                                                    ]
                                                ],
                                                vec![
                                                    sym("or"),
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("load"), sym("i64"), sym("p1"), vec![sym("-"), sym("n"), 16]],
                                                        vec![sym("load"), sym("i64"), sym("p2"), vec![sym("-"), sym("n"), 16]]
                                                    ],
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("load"), sym("i64"), sym("p1"), vec![sym("-"), sym("n"), 8]],
                                                        vec![sym("load"), sym("i64"), sym("p2"), vec![sym("-"), sym("n"), 8]]
                                                    ]
                                                ]
                                            ],
                                            0
                                        ],
                                        vec![sym("true")],
                                        vec![None]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_eq_bytes_val", sym("a1"), sym("n"), sym("a2"), sym("n")]
                ]
            ]
        ]
    ]
}

/// Portable stubs for the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaves on non-x86-64-SysV targets.
pub fn xa_air_rt_pal_ffi_bmi2_nonx64_stubs() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_bmi2_probe",
            vec![vec![sym("dummy"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 2]
        ],
        vec![
            sym("routine"),
            "rt_ffi_leb128_dec_bmi2",
            vec![
                vec![sym("s"), sym("i64")],
                vec![sym("pos"), sym("i64")],
                vec![sym("end"), sym("i64")],
                vec![sym("dst"), sym("i64")],
                vec![sym("mc"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("fix-word"), -8]]
        ],
        vec![
            sym("routine"),
            "rt_ffi_leb128_enc_bmi2",
            vec![
                vec![sym("src"), sym("i64")],
                vec![sym("mc"), sym("i64")],
                vec![sym("out"), sym("i64")],
                vec![sym("pos"), sym("i64")],
                vec![sym("cap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("fix-word"), -8]]
        ]
    ]
}

/// Frameless LEB128 and ZigZag varint decoders writing full 64-bit words directly to foreign memory. Every
/// `(data "rt_d_ffi_bmi2_flags")` site lowers to its own 8-byte cell, so only the `_core` routines read the BMI2 flag
/// (each probes once and keeps its own copy); the builtins tail-call them instead of testing a cell nothing writes.
// local
fn xa_air_rt_pal_ffi_leb128_read_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_leb128_core",
            vec![
                vec![sym("s"), sym("i64")],
                vec![sym("pos"), sym("i64")],
                vec![sym("end"), sym("i64")],
                vec![sym("out"), sym("i64")],
                vec![sym("zz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("fp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ffi_bmi2_flags"]]]
                            ],
                            vec![sym("bf"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("bf"), vec![sym("call"), "rt_ffi_bmi2_probe", 0]],
                                vec![sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 1],
                            vec![
                                sym("tailcall"),
                                "rt_ffi_leb128_dec_bmi2",
                                sym("s"),
                                sym("pos"),
                                sym("end"),
                                sym("out"),
                                vec![sym("if"), vec![sym("=="), sym("zz"), 0], -1, -2]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("progn")]]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("pos"), sym("end")],
                vec![sym("ret"), vec![sym("fix-word"), -8]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("b0"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("pos")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("b0"), 128],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("v0"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("zz"), 0],
                                    sym("b0"),
                                    vec![sym("xor"), vec![sym("shr"), sym("b0"), 1], vec![sym("-"), 0, vec![sym("and"), sym("b0"), 1]]]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out")], 0, sym("v0")],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 1], 3]]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("acc"), sym("i64"), vec![sym("and"), sym("b0"), 127]],
                        vec![sym("p"), sym("i64"), vec![sym("+"), sym("pos"), 1]],
                        vec![sym("sh"), sym("i64"), 7]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), vec![sym("-"), sym("end"), sym("pos")], 10],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("w"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s")], sym("pos")], 8]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("sh"), 56],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("b"), sym("i64"), vec![sym("and"), sym("w"), 255]]],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                    vec![
                                        sym("set!"),
                                        sym("acc"),
                                        vec![sym("or"), sym("acc"), vec![sym("shl"), vec![sym("and"), sym("b"), 127], sym("sh")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("b"), 128],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("zz"), 0],
                                                vec![
                                                    sym("set!"),
                                                    sym("acc"),
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("shr"), sym("acc"), 1],
                                                        vec![sym("-"), 0, vec![sym("and"), sym("acc"), 1]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out")], 0, sym("acc")],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p"), 3]]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("w"), vec![sym("shr"), sym("w"), 8]],
                                    vec![sym("set!"), sym("sh"), vec![sym("+"), sym("sh"), 7]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("sh"), 63],
                        vec![sym("if"), vec![sym(">="), sym("p"), sym("end")], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("p")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![sym("or"), sym("acc"), vec![sym("shl"), vec![sym("and"), sym("b"), 127], sym("sh")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("b"), 128], 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("zz"), 0],
                                        vec![
                                            sym("set!"),
                                            sym("acc"),
                                            vec![
                                                sym("xor"),
                                                vec![sym("shr"), sym("acc"), 1],
                                                vec![sym("-"), 0, vec![sym("and"), sym("acc"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out")], 0, sym("acc")],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p"), 3]]]
                                ]
                            ],
                            vec![sym("set!"), sym("sh"), vec![sym("+"), sym("sh"), 7]]
                        ]
                    ],
                    vec![sym("if"), vec![sym(">="), sym("p"), sym("end")], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b9"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("p")]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u>"), sym("b9"), 1], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                        vec![sym("set!"), sym("acc"), vec![sym("or"), sym("acc"), vec![sym("shl"), sym("b9"), 63]]],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("zz"), 0],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![
                                    sym("xor"),
                                    vec![sym("shr"), sym("acc"), 1],
                                    vec![sym("-"), 0, vec![sym("and"), sym("acc"), 1]]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out")], 0, sym("acc")],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_leb128_slow",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("ofv"), sym("val")],
                vec![sym("zz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    vec![sym("end"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                    vec![sym("base"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ofv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("s"), 0], vec![sym("=="), sym("base"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("pos"), 0],
                        vec![sym("u>"), sym("pos"), sym("end")],
                        vec![sym("u>"), sym("end"), 268435456]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                vec![
                    sym("let"),
                    vec![vec![sym("out"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("base"), sym("off")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("out"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("out"), 8],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_read_leb128_core",
                        sym("s"),
                        sym("pos"),
                        sym("end"),
                        sym("out"),
                        sym("zz")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_leb128_to",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("ofv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("ev")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("ofv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("ws"), sym("wp")],
                                    vec![sym("or"), sym("we"), vec![sym("or"), sym("wo"), sym("wf")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("ws"), 0],
                        vec![sym("<="), sym("wo"), 0],
                        vec![sym("<="), sym("wf"), vec![sym("-"), 0, sym("wo")]],
                        vec![sym("u>"), sym("wp"), sym("we")],
                        vec![sym("u>"), sym("we"), 2147483648]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_read_leb128_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("ov"),
                        sym("ofv"),
                        0
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_read_leb128_core",
                    vec![sym("shr"), sym("ws"), 3],
                    vec![sym("shr"), sym("wp"), 3],
                    vec![sym("shr"), sym("we"), 3],
                    vec![sym("+"), vec![sym("shr"), sym("wo"), 3], vec![sym("sar"), sym("wf"), 3]],
                    0
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_zigzag_to",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("ofv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("ev")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("ofv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("ws"), sym("wp")],
                                    vec![sym("or"), sym("we"), vec![sym("or"), sym("wo"), sym("wf")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("ws"), 0],
                        vec![sym("<="), sym("wo"), 0],
                        vec![sym("<="), sym("wf"), vec![sym("-"), 0, sym("wo")]],
                        vec![sym("u>"), sym("wp"), sym("we")],
                        vec![sym("u>"), sym("we"), 2147483648]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_read_leb128_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("ov"),
                        sym("ofv"),
                        1
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_read_leb128_core",
                    vec![sym("shr"), sym("ws"), 3],
                    vec![sym("shr"), sym("wp"), 3],
                    vec![sym("shr"), sym("we"), 3],
                    vec![sym("+"), vec![sym("shr"), sym("wo"), 3], vec![sym("sar"), sym("wf"), 3]],
                    1
                ]
            ]
        ]
    ]
}

/// Frameless LEB128 and ZigZag varint encoders writing directly to foreign buffers (atomic on buffer full).
// local
fn xa_air_rt_pal_ffi_leb128_write_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_write_leb128_core",
            vec![
                vec![sym("out"), sym("i64")],
                vec![sym("pos"), sym("i64")],
                vec![sym("cap"), sym("i64")],
                vec![sym("u"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("fp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ffi_bmi2_flags"]]]
                            ],
                            vec![sym("bf"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("bf"), vec![sym("call"), "rt_ffi_bmi2_probe", 0]],
                                vec![sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 1],
                            vec![sym("tailcall"), "rt_ffi_leb128_enc_bmi2", sym("u"), -1, sym("out"), sym("pos"), sym("cap")]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("progn")]]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("pos"), sym("cap")],
                vec![sym("ret"), vec![sym("fix-word"), -8]]
            ],
            vec![
                sym("if"),
                vec![sym("u<"), sym("u"), 128],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("out")],
                        sym("pos"),
                        vec![sym("trunc"), sym("i8"), sym("u")]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 1], 3]]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), vec![sym("-"), sym("cap"), sym("pos")], 10],
                vec![
                    sym("let"),
                    vec![vec![sym("p"), sym("i64"), sym("pos")], vec![sym("v"), sym("i64"), sym("u")]],
                    vec![
                        sym("while"),
                        vec![sym("u>="), sym("v"), 128],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("out")],
                            sym("p"),
                            vec![sym("trunc"), sym("i8"), vec![sym("or"), vec![sym("and"), sym("v"), 127], 128]]
                        ],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                        vec![sym("set!"), sym("v"), vec![sym("shr"), sym("v"), 7]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("out")],
                        sym("p"),
                        vec![sym("trunc"), sym("i8"), sym("v")]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), 1], 3]]]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![true, sym("i64"), sym("u")], vec![sym("need"), sym("i64"), 1]],
                vec![
                    sym("while"),
                    vec![sym("u>="), true, 128],
                    vec![sym("set!"), true, vec![sym("shr"), true, 7]],
                    vec![sym("set!"), sym("need"), vec![sym("+"), sym("need"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), vec![sym("+"), sym("pos"), sym("need")], sym("cap")],
                    vec![sym("ret"), vec![sym("fix-word"), -8]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("p"), sym("i64"), sym("pos")], vec![sym("v"), sym("i64"), sym("u")]],
                    vec![
                        sym("while"),
                        vec![sym("u>="), sym("v"), 128],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("out")],
                            sym("p"),
                            vec![sym("trunc"), sym("i8"), vec![sym("or"), vec![sym("and"), sym("v"), 127], 128]]
                        ],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                        vec![sym("set!"), sym("v"), vec![sym("shr"), sym("v"), 7]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("out")],
                        sym("p"),
                        vec![sym("trunc"), sym("i8"), sym("v")]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), 1], 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_leb128_slow",
            vec![
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("cv"), sym("val")],
                vec![sym("vv"), sym("val")],
                vec![sym("zz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("out"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("pos"), 0],
                        vec![sym("u>"), sym("pos"), sym("cap")],
                        vec![sym("u>"), sym("cap"), 268435456]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("zz"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("u"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("vv")]]],
                        vec![sym("tailcall"), "rt_ffi_write_leb128_core", sym("out"), sym("pos"), sym("cap"), sym("u")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("v"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("vv")]]],
                        vec![
                            sym("tailcall"),
                            "rt_ffi_write_leb128_core",
                            sym("out"),
                            sym("pos"),
                            sym("cap"),
                            vec![sym("xor"), vec![sym("shl"), sym("v"), 1], vec![sym("sar"), sym("v"), 63]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_leb128",
            vec![
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("cv"), sym("val")],
                vec![sym("vv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cv")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("vv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("or"), sym("wo"), sym("wp")], vec![sym("or"), sym("wc"), sym("wv")]],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("wo"), 0],
                        vec![sym("<"), sym("wv"), 0],
                        vec![sym("u>"), sym("wp"), sym("wc")],
                        vec![sym("u>"), sym("wc"), 2147483648]
                    ],
                    vec![sym("tailcall"), "rt_ffi_write_leb128_slow", sym("ov"), sym("pv"), sym("cv"), sym("vv"), 0]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_write_leb128_core",
                    vec![sym("shr"), sym("wo"), 3],
                    vec![sym("shr"), sym("wp"), 3],
                    vec![sym("shr"), sym("wc"), 3],
                    vec![sym("shr"), sym("wv"), 3]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_zigzag",
            vec![
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("cv"), sym("val")],
                vec![sym("vv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cv")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("vv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("or"), sym("wo"), sym("wp")], vec![sym("or"), sym("wc"), sym("wv")]],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("wo"), 0],
                        vec![sym("u>"), sym("wp"), sym("wc")],
                        vec![sym("u>"), sym("wc"), 2147483648]
                    ],
                    vec![sym("tailcall"), "rt_ffi_write_leb128_slow", sym("ov"), sym("pv"), sym("cv"), sym("vv"), 1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("sar"), sym("wv"), 3]]],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_write_leb128_core",
                        vec![sym("shr"), sym("wo"), 3],
                        vec![sym("shr"), sym("wp"), 3],
                        vec![sym("shr"), sym("wc"), 3],
                        vec![sym("xor"), vec![sym("shl"), sym("v"), 1], vec![sym("sar"), sym("v"), 63]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_zigzag_from_slow",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("sfv"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("cv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    vec![sym("sf"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("sfv")]],
                    vec![sym("out"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("s"), 0], vec![sym("=="), sym("out"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("pos"), 0],
                        vec![sym("u>"), sym("pos"), sym("cap")],
                        vec![sym("u>"), sym("cap"), 268435456]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                vec![
                    sym("let"),
                    vec![vec![sym("saddr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("sf")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("saddr"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("saddr"), 8],
                    vec![
                        sym("let"),
                        vec![vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("saddr")], 0]]],
                        vec![
                            sym("tailcall"),
                            "rt_ffi_write_leb128_core",
                            sym("out"),
                            sym("pos"),
                            sym("cap"),
                            vec![sym("xor"), vec![sym("shl"), sym("v"), 1], vec![sym("sar"), sym("v"), 63]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_zigzag_from",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("sfv"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("cv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wsf"), sym("i64"), vec![sym("val->i64"), sym("sfv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("ws"), sym("wsf")],
                                    vec![sym("or"), sym("wo"), vec![sym("or"), sym("wp"), sym("wc")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("ws"), 0],
                        vec![sym("<="), sym("wo"), 0],
                        vec![sym("<="), sym("wsf"), vec![sym("-"), 0, sym("ws")]],
                        vec![sym("u>"), sym("wp"), sym("wc")],
                        vec![sym("u>"), sym("wc"), 2147483648]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_write_zigzag_from_slow",
                        sym("sv"),
                        sym("sfv"),
                        sym("ov"),
                        sym("pv"),
                        sym("cv")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("v"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), vec![sym("shr"), sym("ws"), 3], vec![sym("sar"), sym("wsf"), 3]]
                                ],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_write_leb128_core",
                        vec![sym("shr"), sym("wo"), 3],
                        vec![sym("shr"), sym("wp"), 3],
                        vec![sym("shr"), sym("wc"), 3],
                        vec![sym("xor"), vec![sym("shl"), sym("v"), 1], vec![sym("sar"), sym("v"), 63]]
                    ]
                ]
            ]
        ]
    ]
}

/// Bulk frameless non-overlapping ZigZag LEB128 array decoder (`ffi-read-zigzag-array`).
/// Source and destination buffers must not overlap (same contract as `ffi-memcpy` / `ffi-copy-at`).
// local
fn xa_air_rt_pal_ffi_leb128_read_array_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_zigzag_arr_core",
            vec![
                vec![sym("s"), sym("i64")],
                vec![sym("pos"), sym("i64")],
                vec![sym("end"), sym("i64")],
                vec![sym("dst"), sym("i64")],
                vec![sym("cnt"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("fp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ffi_bmi2_flags"]]]
                            ],
                            vec![sym("bf"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("bf"), vec![sym("call"), "rt_ffi_bmi2_probe", 0]],
                                vec![sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 1],
                            vec![
                                sym("tailcall"),
                                "rt_ffi_leb128_dec_bmi2",
                                sym("s"),
                                sym("pos"),
                                sym("end"),
                                sym("dst"),
                                sym("cnt")
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("progn")]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("i64"), sym("pos")],
                    vec![sym("d"), sym("i64"), sym("dst")],
                    vec![sym("rem"), sym("i64"), sym("cnt")],
                    vec![sym("safe"), sym("i64"), vec![sym("-"), sym("end"), 10]]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym(">"), sym("rem"), 0], vec![sym("<="), sym("p"), sym("safe")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s")], sym("p")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("w"), 128], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("b0"), sym("i64"), vec![sym("and"), sym("w"), 127]]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("d")],
                                    0,
                                    vec![sym("xor"), vec![sym("shr"), sym("b0"), 1], vec![sym("-"), 0, vec![sym("and"), sym("b0"), 1]]]
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("acc"), sym("i64"), vec![sym("and"), sym("w"), 127]],
                                    vec![sym("rw"), sym("i64"), vec![sym("shr"), sym("w"), 8]],
                                    vec![sym("sh"), sym("i64"), 7],
                                    vec![sym("done"), sym("i64"), 0]
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("and"), vec![sym("<"), sym("sh"), 56], vec![sym("=="), sym("done"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("b"), sym("i64"), vec![sym("and"), sym("rw"), 255]]],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                        vec![
                                            sym("set!"),
                                            sym("acc"),
                                            vec![sym("or"), sym("acc"), vec![sym("shl"), vec![sym("and"), sym("b"), 127], sym("sh")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("b"), 128],
                                            vec![sym("set!"), sym("done"), 1],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("rw"), vec![sym("shr"), sym("rw"), 8]],
                                                vec![sym("set!"), sym("sh"), vec![sym("+"), sym("sh"), 7]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("done"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("b8"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("p")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                        vec![
                                            sym("set!"),
                                            sym("acc"),
                                            vec![sym("or"), sym("acc"), vec![sym("shl"), vec![sym("and"), sym("b8"), 127], 56]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("b8"), 128],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("b9"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("p")]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("if"), vec![sym("u>"), sym("b9"), 1], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                                                vec![sym("set!"), sym("acc"), vec![sym("or"), sym("acc"), vec![sym("shl"), sym("b9"), 63]]],
                                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("d")],
                                    0,
                                    vec![
                                        sym("xor"),
                                        vec![sym("shr"), sym("acc"), 1],
                                        vec![sym("-"), 0, vec![sym("and"), sym("acc"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("d"), vec![sym("+"), sym("d"), 8]],
                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![sym("if"), vec![sym(">="), sym("p"), sym("end")], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b0"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("p")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("b0"), 128],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("d")],
                                0,
                                vec![sym("xor"), vec![sym("shr"), sym("b0"), 1], vec![sym("-"), 0, vec![sym("and"), sym("b0"), 1]]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("acc"), sym("i64"), vec![sym("and"), sym("b0"), 127]],
                                    vec![sym("sh"), sym("i64"), 7],
                                    vec![sym("done"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("and"), vec![sym("<"), sym("sh"), 63], vec![sym("=="), sym("done"), 0]],
                                    vec![sym("if"), vec![sym(">="), sym("p"), sym("end")], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("b"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("p")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                        vec![
                                            sym("set!"),
                                            sym("acc"),
                                            vec![sym("or"), sym("acc"), vec![sym("shl"), vec![sym("and"), sym("b"), 127], sym("sh")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("b"), 128], 0],
                                            vec![sym("set!"), sym("done"), 1],
                                            vec![sym("set!"), sym("sh"), vec![sym("+"), sym("sh"), 7]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("done"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("if"), vec![sym(">="), sym("p"), sym("end")], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("b9"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s")], sym("p")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("u>"), sym("b9"), 1], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                                            vec![sym("set!"), sym("acc"), vec![sym("or"), sym("acc"), vec![sym("shl"), sym("b9"), 63]]],
                                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("d")],
                                    0,
                                    vec![
                                        sym("xor"),
                                        vec![sym("shr"), sym("acc"), 1],
                                        vec![sym("-"), 0, vec![sym("and"), sym("acc"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("d"), vec![sym("+"), sym("d"), 8]],
                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_zigzag_arr_slow",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("dv"), sym("val")],
                vec![sym("cv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    vec![sym("end"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                    vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("dv")]],
                    vec![sym("cnt"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("s"), 0], vec![sym("=="), sym("dst"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("pos"), 0],
                        vec![sym("u>"), sym("pos"), sym("end")],
                        vec![sym("u>"), sym("end"), 268435456],
                        vec![sym("<"), sym("cnt"), 0],
                        vec![sym("u>"), sym("cnt"), 33554432]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("cnt"), 0],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("dst"), vec![sym("shl"), sym("cnt"), 3]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_read_zigzag_arr_core",
                    sym("s"),
                    sym("pos"),
                    sym("end"),
                    sym("dst"),
                    sym("cnt")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_zigzag_array",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("ev"), sym("val")],
                vec![sym("dv"), sym("val")],
                vec![sym("cv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("ev")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dv")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("ws"), sym("wp")],
                                    vec![sym("or"), sym("we"), vec![sym("or"), sym("wd"), sym("wc")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("ws"), 0],
                        vec![sym("<="), sym("wd"), 0],
                        vec![sym("u>"), sym("wp"), sym("we")],
                        vec![sym("u>"), sym("we"), 2147483648],
                        vec![sym("u>"), sym("wc"), 268435456]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_read_zigzag_arr_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("dv"),
                        sym("cv")
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_read_zigzag_arr_core",
                    vec![sym("shr"), sym("ws"), 3],
                    vec![sym("shr"), sym("wp"), 3],
                    vec![sym("shr"), sym("we"), 3],
                    vec![sym("shr"), sym("wd"), 3],
                    vec![sym("shr"), sym("wc"), 3]
                ]
            ]
        ]
    ]
}

/// Bulk frameless non-overlapping ZigZag LEB128 array encoder (`ffi-write-zigzag-array`).
// local
fn xa_air_rt_pal_ffi_leb128_write_array_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_write_zigzag_arr_core",
            vec![
                vec![sym("src"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("out"), sym("i64")],
                vec![sym("pos"), sym("i64")],
                vec![sym("cap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("fp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ffi_bmi2_flags"]]]
                            ],
                            vec![sym("bf"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("bf"), vec![sym("call"), "rt_ffi_bmi2_probe", 0]],
                                vec![sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bf"), 1],
                            vec![
                                sym("tailcall"),
                                "rt_ffi_leb128_enc_bmi2",
                                sym("src"),
                                sym("cnt"),
                                sym("out"),
                                sym("pos"),
                                sym("cap")
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("progn")]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("s"), sym("i64"), sym("src")],
                    vec![sym("rem"), sym("i64"), sym("cnt")],
                    vec![sym("p"), sym("i64"), sym("pos")]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s")], 0]],
                            vec![
                                sym("u"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("shl"), sym("sv"), 1], vec![sym("sar"), sym("sv"), 63]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("<"), sym("p"), sym("cap")], vec![sym("u<"), sym("u"), 128]],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("out")],
                                    sym("p"),
                                    vec![sym("trunc"), sym("i8"), sym("u")]
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), vec![sym("-"), sym("cap"), sym("p")], 10],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("while"),
                                        vec![sym("u>="), sym("u"), 128],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("out")],
                                            sym("p"),
                                            vec![sym("trunc"), sym("i8"), vec![sym("or"), vec![sym("and"), sym("u"), 127], 128]]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                        vec![sym("set!"), sym("u"), vec![sym("shr"), sym("u"), 7]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("out")],
                                        sym("p"),
                                        vec![sym("trunc"), sym("i8"), sym("u")]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![true, sym("i64"), sym("u")], vec![sym("need"), sym("i64"), 1]],
                                    vec![
                                        sym("while"),
                                        vec![sym("u>="), true, 128],
                                        vec![sym("set!"), true, vec![sym("shr"), true, 7]],
                                        vec![sym("set!"), sym("need"), vec![sym("+"), sym("need"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), vec![sym("+"), sym("p"), sym("need")], sym("cap")],
                                        vec![sym("ret"), vec![sym("fix-word"), -8]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("u>="), sym("u"), 128],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("out")],
                                            sym("p"),
                                            vec![sym("trunc"), sym("i8"), vec![sym("or"), vec![sym("and"), sym("u"), 127], 128]]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                        vec![sym("set!"), sym("u"), vec![sym("shr"), sym("u"), 7]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("out")],
                                        sym("p"),
                                        vec![sym("trunc"), sym("i8"), sym("u")]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 8]],
                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_zigzag_arr_slow",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("cv"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("capv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    vec![sym("cnt"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("cv")]],
                    vec![sym("out"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("s"), 0], vec![sym("=="), sym("out"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("cnt"), 0],
                        vec![sym("u>"), sym("cnt"), 33554432],
                        vec![sym("<"), sym("pos"), 0],
                        vec![sym("u>"), sym("pos"), sym("cap")],
                        vec![sym("u>"), sym("cap"), 268435456]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("cnt"), 0],
                    vec![sym("call"), "rt_ffi_ptr_add_raw", sym("s"), vec![sym("shl"), sym("cnt"), 3]]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                vec![
                    sym("tailcall"),
                    "rt_ffi_write_zigzag_arr_core",
                    sym("s"),
                    sym("cnt"),
                    sym("out"),
                    sym("pos"),
                    sym("cap")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_zigzag_array",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("cv"), sym("val")],
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("capv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wcap"), sym("i64"), vec![sym("val->i64"), sym("capv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), sym("ws"), sym("wc")],
                                    vec![sym("or"), sym("wo"), vec![sym("or"), sym("wp"), sym("wcap")]]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("ws"), 0],
                        vec![sym("<="), sym("wo"), 0],
                        vec![sym("u>"), sym("wc"), 268435456],
                        vec![sym("u>"), sym("wp"), sym("wcap")],
                        vec![sym("u>"), sym("wcap"), 2147483648]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_ffi_write_zigzag_arr_slow",
                        sym("sv"),
                        sym("cv"),
                        sym("ov"),
                        sym("pv"),
                        sym("capv")
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_write_zigzag_arr_core",
                    vec![sym("shr"), sym("ws"), 3],
                    vec![sym("shr"), sym("wc"), 3],
                    vec![sym("shr"), sym("wo"), 3],
                    vec![sym("shr"), sym("wp"), 3],
                    vec![sym("shr"), sym("wcap"), 3]
                ]
            ]
        ]
    ]
}

/// Zero-division SWAR8 decimal i64 formatter writing signed 64-bit ASCII digits into foreign memory (`ffi-write-i64-dec`).
// local
fn xa_air_rt_pal_ffi_write_i64_dec_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_write_i64_dec_core",
            vec![
                vec![sym("out"), sym("i64")],
                vec![sym("pos"), sym("i64")],
                vec![sym("cap"), sym("i64")],
                vec![sym("v"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("neg"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("v"), 0], 1, 0]],
                    vec![
                        sym("m"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("v"), 0], vec![sym("-"), 0, sym("v")], sym("v")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("m"), 100000000],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("d"), sym("i64"), xa_air_rt_w1n_dlen8(sym("m"))],
                            vec![sym("need"), sym("i64"), vec![sym("+"), sym("d"), sym("neg")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), vec![sym("+"), sym("pos"), sym("need")], sym("cap")],
                            vec![sym("ret"), vec![sym("fix-word"), -8]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("out"), sym("pos")]]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("neg"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i8"), sym("p"), 0, vec![sym("trunc"), sym("i8"), 45]],
                                    vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 1]]
                                ]
                            ],
                            xa_air_rt_w1n_put_d8(sym("p"), sym("m"), sym("d")),
                            vec![
                                sym("ret"),
                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), sym("need")], 3]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("m"), 10000000000000000],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("hi"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("m"), -6067343680855748867], 26]
                                ],
                                vec![sym("lo"), sym("i64"), vec![sym("-"), sym("m"), vec![sym("*"), sym("hi"), 100000000]]],
                                vec![sym("hd"), sym("i64"), xa_air_rt_w1n_dlen8(sym("hi"))],
                                vec![sym("need"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("hd"), 8], sym("neg")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), vec![sym("+"), sym("pos"), sym("need")], sym("cap")],
                                vec![sym("ret"), vec![sym("fix-word"), -8]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("out"), sym("pos")]]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("neg"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i8"), sym("p"), 0, vec![sym("trunc"), sym("i8"), 45]],
                                        vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 1]]
                                    ]
                                ],
                                xa_air_rt_w1n_put_d8(sym("p"), sym("hi"), sym("hd")),
                                vec![
                                    sym("let*"),
                                    xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                    vec![sym("store"), sym("i64"), sym("p"), sym("hd"), sym("dw_lo")]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), sym("need")], 3]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("q1"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("m"), -6067343680855748867], 26]
                                ],
                                vec![sym("lo"), sym("i64"), vec![sym("-"), sym("m"), vec![sym("*"), sym("q1"), 100000000]]],
                                vec![
                                    sym("top"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("q1"), -6067343680855748867], 26]
                                ],
                                vec![sym("mid"), sym("i64"), vec![sym("-"), sym("q1"), vec![sym("*"), sym("top"), 100000000]]],
                                vec![
                                    sym("td"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("top"), 100],
                                        vec![sym("if"), vec![sym("u<"), sym("top"), 10], 1, 2],
                                        vec![sym("if"), vec![sym("u<"), sym("top"), 1000], 3, 4]
                                    ]
                                ],
                                vec![sym("need"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("td"), 16], sym("neg")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), vec![sym("+"), sym("pos"), sym("need")], sym("cap")],
                                vec![sym("ret"), vec![sym("fix-word"), -8]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("out"), sym("pos")]]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("neg"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i8"), sym("p"), 0, vec![sym("trunc"), sym("i8"), 45]],
                                        vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 1]]
                                    ]
                                ],
                                xa_air_rt_w1n_put_d8(sym("p"), sym("top"), sym("td")),
                                vec![
                                    sym("let*"),
                                    xa_air_rt_w1n_swar8_binds(sym("mid"), sym("dw_mid")),
                                    vec![sym("store"), sym("i64"), sym("p"), sym("td"), sym("dw_mid")]
                                ],
                                vec![
                                    sym("let*"),
                                    xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                    vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("td"), 8], sym("dw_lo")]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), sym("need")], 3]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_i64_dec_slow",
            vec![
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("cv"), sym("val")],
                vec![sym("vv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    vec![sym("pos"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("out"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("pos"), 0],
                        vec![sym("u>"), sym("pos"), sym("cap")],
                        vec![sym("u>"), sym("cap"), 268435456]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_oob"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("vv")]]],
                    vec![sym("tailcall"), "rt_ffi_write_i64_dec_core", sym("out"), sym("pos"), sym("cap"), sym("v")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_i64_dec",
            vec![
                vec![sym("ov"), sym("val")],
                vec![sym("pv"), sym("val")],
                vec![sym("cv"), sym("val")],
                vec![sym("vv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("ov")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cv")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("vv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("or"), sym("wo"), sym("wp")], vec![sym("or"), sym("wc"), sym("wv")]],
                                7
                            ],
                            0
                        ],
                        vec![sym("<="), sym("wo"), 0],
                        vec![sym("u>"), sym("wp"), sym("wc")],
                        vec![sym("u>"), sym("wc"), 2147483648]
                    ],
                    vec![sym("tailcall"), "rt_ffi_write_i64_dec_slow", sym("ov"), sym("pv"), sym("cv"), sym("vv")]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ffi_write_i64_dec_core",
                    vec![sym("shr"), sym("wo"), 3],
                    vec![sym("shr"), sym("wp"), 3],
                    vec![sym("shr"), sym("wc"), 3],
                    vec![sym("sar"), sym("wv"), 3]
                ]
            ]
        ]
    ]
}

/// Builtins (ffi-read/write-f32, ffi-read/write-u32-be, ffi-read/write-u64-be): IEEE-754 binary32 & big-endian scalar FFI.
// local
fn xa_air_rt_pal_ffi_be_f32_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_read_f32",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_f64_box",
                                vec![
                                    sym("f32->f64"),
                                    vec![sym("load"), sym("f32"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                vec![
                    sym("tailcall"),
                    "rt_f64_box",
                    vec![sym("f32->f64"), vec![sym("load"), sym("f32"), vec![sym("i64->ptr"), sym("addr")], 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_f32",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("bits"), sym("i32"), vec![sym("call"), "rt_w1d_val_to_f32_bits", sym("v")]]],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]],
                                    0,
                                    sym("bits")
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                vec![
                    sym("let"),
                    vec![vec![sym("bits"), sym("i32"), vec![sym("call"), "rt_w1d_val_to_f32_bits", sym("v")]]],
                    vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("addr")], 0, sym("bits")],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_u32_be",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("i64->val"),
                                    vec![
                                        sym("shl"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("bswap32"),
                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                            ]
                                        ],
                                        3
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                vec![
                    sym("ret"),
                    vec![
                        sym("i64->val"),
                        vec![
                            sym("shl"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("bswap32"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("addr")], 0]]
                            ],
                            3
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_u32_be",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wp"), sym("wo")], sym("wv")], 7],
                            0
                        ],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]],
                            vec![sym("iv"), sym("i64"), vec![sym("sar"), sym("wv"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ],
                                vec![sym("u<="), sym("iv"), 4294967295]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]],
                                    0,
                                    vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("iv")]]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    vec![sym("x"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u32", sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("addr")],
                    0,
                    vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("x")]]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_read_u64_be",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                        vec![sym(">"), sym("wp"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![
                                            sym("bswap64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]], 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("x"), 1152921504606846976],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("x"), 3]]]
                                ],
                                vec![sym("tailcall"), "rt_u64_to_val", sym("x")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                vec![
                    sym("tailcall"),
                    "rt_ffi_u64_to_val",
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("addr")], 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_write_u64_be",
            vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wp"), sym("wo")], sym("wv")], 7],
                            0
                        ],
                        vec![sym(">"), sym("wp"), 0],
                        vec![sym(">="), sym("wv"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sum"), sym("i64"), vec![sym("+"), sym("wp"), sym("wo")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sum"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("wo"), 0],
                                    vec![sym(">="), sym("sum"), sym("wp")],
                                    vec![sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sar"), sym("sum"), 3]],
                                    0,
                                    vec![sym("bswap64"), vec![sym("shr"), sym("wv"), 3]]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    vec![sym("addr"), sym("i64"), vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    vec![sym("x"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("addr")],
                    0,
                    vec![sym("bswap64"), sym("x")]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ]
    ]
}

/// Scan routines for foreign-memory JSON parsing, copy-at, memeq, and LEB128/ZigZag codecs.
pub fn xa_air_rt_pal_ffi_scan_routines() -> Val {
    xa_append_fast(
        vec![
            vec![
                sym("routine"),
                "rt_ffi_memcpy_raw",
                vec![vec![sym("d"), sym("i64")], vec![sym("s"), sym("i64")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("n"), 64],
                    vec![
                        sym("impl"),
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dp"), sym("i64"), sym("d")],
                                    vec![sym("sp"), sym("i64"), sym("s")],
                                    vec![sym("rem"), sym("i64"), sym("n")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("u>="), sym("rem"), 64],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("sv"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]],
                                            vec![sym("dv"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                                            vec![
                                                sym("v0"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 0]
                                            ],
                                            vec![
                                                sym("v1"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 16]
                                            ],
                                            vec![
                                                sym("v2"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 32]
                                            ],
                                            vec![
                                                sym("v3"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 48]
                                            ]
                                        ],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 0, sym("v0")],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 16, sym("v1")],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 32, sym("v2")],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 48, sym("v3")],
                                        vec![sym("set!"), sym("sp"), vec![sym("+"), sym("sp"), 64]],
                                        vec![sym("set!"), sym("dp"), vec![sym("+"), sym("dp"), 64]],
                                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 64]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("rem"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("sv"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("+"), sym("s"), sym("n")], 64]]
                                            ],
                                            vec![
                                                sym("dv"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("+"), sym("d"), sym("n")], 64]]
                                            ],
                                            vec![
                                                sym("v0"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 0]
                                            ],
                                            vec![
                                                sym("v1"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 16]
                                            ],
                                            vec![
                                                sym("v2"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 32]
                                            ],
                                            vec![
                                                sym("v3"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sv"), 48]
                                            ]
                                        ],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 0, sym("v0")],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 16, sym("v1")],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 32, sym("v2")],
                                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dv"), 48, sym("v3")]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![
                                sym("progn"),
                                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("d")], vec![sym("i64->ptr"), sym("s")], sym("n")],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), vec![sym("fix-word"), 0]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("d")]],
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("s")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("n"), 8],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("n"), 4],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("a0"), sym("i32"), vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                    vec![sym("a1"), sym("i32"), vec![sym("load"), sym("i32"), sym("sp"), vec![sym("-"), sym("n"), 4]]]
                                ],
                                vec![sym("store"), sym("i32"), sym("dp"), 0, sym("a0")],
                                vec![sym("store"), sym("i32"), sym("dp"), vec![sym("-"), sym("n"), 4], sym("a1")],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("n"), 2],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("a0"), sym("i16"), vec![sym("load"), sym("i16"), sym("sp"), 0]],
                                        vec![sym("a1"), sym("i16"), vec![sym("load"), sym("i16"), sym("sp"), vec![sym("-"), sym("n"), 2]]]
                                    ],
                                    vec![sym("store"), sym("i16"), sym("dp"), 0, sym("a0")],
                                    vec![sym("store"), sym("i16"), sym("dp"), vec![sym("-"), sym("n"), 2], sym("a1")],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i8"), sym("dp"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                    vec![sym("ret"), vec![sym("fix-word"), 8]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("n"), 16],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("b0"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                vec![sym("b1"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 8]]]
                            ],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("b0")],
                            vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 8], sym("b1")],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("n"), 32],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v0"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                        ],
                                        vec![
                                            sym("v1"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("n"), 16]]
                                        ]
                                    ],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        vec![sym("-"), sym("n"), 16],
                                        sym("v1")
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                                ]
                            ],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v0"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                        ],
                                        vec![
                                            sym("v1"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("n"), 16]]
                                        ]
                                    ],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        vec![sym("-"), sym("n"), 16],
                                        sym("v1")
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("q0"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                        vec![sym("q1"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                        vec![sym("q2"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 16]]],
                                        vec![sym("q3"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 8]]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("dp"), 0, sym("q0")],
                                    vec![sym("store"), sym("i64"), sym("dp"), 8, sym("q1")],
                                    vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 16], sym("q2")],
                                    vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 8], sym("q3")],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("x86-64"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v0"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                    ],
                                    vec![
                                        sym("v1"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 16]
                                    ],
                                    vec![
                                        sym("v2"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("n"), 32]]
                                    ],
                                    vec![
                                        sym("v3"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("n"), 16]]
                                    ]
                                ],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dp"), 16, sym("v1")],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dp"),
                                    vec![sym("-"), sym("n"), 32],
                                    sym("v2")
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dp"),
                                    vec![sym("-"), sym("n"), 16],
                                    sym("v3")
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                            ]
                        ],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v0"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                    ],
                                    vec![
                                        sym("v1"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 16]
                                    ],
                                    vec![
                                        sym("v2"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("n"), 32]]
                                    ],
                                    vec![
                                        sym("v3"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("n"), 16]]
                                    ]
                                ],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("dp"), 16, sym("v1")],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dp"),
                                    vec![sym("-"), sym("n"), 32],
                                    sym("v2")
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dp"),
                                    vec![sym("-"), sym("n"), 16],
                                    sym("v3")
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("q0"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                    vec![sym("q1"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                    vec![sym("q2"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                    vec![sym("q3"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]],
                                    vec![sym("q4"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 32]]],
                                    vec![sym("q5"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 24]]],
                                    vec![sym("q6"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 16]]],
                                    vec![sym("q7"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 8]]]
                                ],
                                vec![sym("store"), sym("i64"), sym("dp"), 0, sym("q0")],
                                vec![sym("store"), sym("i64"), sym("dp"), 8, sym("q1")],
                                vec![sym("store"), sym("i64"), sym("dp"), 16, sym("q2")],
                                vec![sym("store"), sym("i64"), sym("dp"), 24, sym("q3")],
                                vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 32], sym("q4")],
                                vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 24], sym("q5")],
                                vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 16], sym("q6")],
                                vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 8], sym("q7")],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_ffi_find_json_special",
                vec![vec![sym("pv"), sym("val")], vec![sym("sv"), sym("val")], vec![sym("ev"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                        vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("ev")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wp"), sym("ws")], sym("we")], 7],
                                0
                            ],
                            vec![sym("<="), sym("wp"), 0],
                            vec![sym("<"), sym("ws"), 0],
                            vec![sym("<"), sym("we"), sym("ws")],
                            vec![sym("u>"), sym("we"), 2147483648]
                        ],
                        vec![sym("tailcall"), "rt_ffi_scan_slow", sym("pv"), sym("sv"), sym("ev"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("shr"), sym("wp"), 3]],
                            vec![sym("lo"), sym("i64"), vec![sym("shr"), sym("ws"), 3]],
                            vec![sym("hi"), sym("i64"), vec![sym("shr"), sym("we"), 3]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("lo"), sym("hi")], vec![sym("ret"), sym("ev")]],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("hi")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("w"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("p")], sym("lo")]
                                            ],
                                            vec![
                                                sym("v32"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                            ],
                                            vec![
                                                sym("qv"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                            ],
                                            vec![
                                                sym("sv2"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                            ],
                                            vec![
                                                sym("hit"),
                                                sym("i64"),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("vor"),
                                                        vec![sym("vgt"), sym("v32"), sym("w")],
                                                        vec![sym("vor"), vec![sym("veq"), sym("w"), sym("qv")], vec![sym("veq"), sym("w"), sym("sv2")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hit"), 0],
                                            vec![
                                                sym("ret"),
                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("lo"), vec![sym("ctz"), sym("hit")]], 3]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), 16]],
                                        vec![sym("if"), vec![sym("=="), sym("lo"), sym("hi")], vec![sym("ret"), sym("ev")]]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_json_special", sym("p"), sym("lo"), sym("hi")]
                            ],
                            vec![sym("portable"), vec![sym("tailcall"), "rt_w1d_json_special", sym("p"), sym("lo"), sym("hi")]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_ffi_skip_json_ws",
                vec![vec![sym("pv"), sym("val")], vec![sym("sv"), sym("val")], vec![sym("ev"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                        vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("ev")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wp"), sym("ws")], sym("we")], 7],
                                0
                            ],
                            vec![sym("<="), sym("wp"), 0],
                            vec![sym("<"), sym("ws"), 0],
                            vec![sym("<"), sym("we"), sym("ws")],
                            vec![sym("u>"), sym("we"), 2147483648]
                        ],
                        vec![sym("tailcall"), "rt_ffi_scan_slow", sym("pv"), sym("sv"), sym("ev"), 1]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("shr"), sym("wp"), 3]],
                            vec![sym("lo"), sym("i64"), vec![sym("shr"), sym("ws"), 3]],
                            vec![sym("hi"), sym("i64"), vec![sym("shr"), sym("we"), 3]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("lo"), sym("hi")], vec![sym("ret"), sym("sv")]],
                        vec![
                            sym("if"),
                            vec![
                                sym(">"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("lo")]
                                ],
                                32
                            ],
                            vec![sym("ret"), sym("sv")]
                        ],
                        vec![sym("tailcall"), "rt_w1d_skip_ws_rest", sym("p"), sym("lo"), sym("hi")]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_ffi_span_eq",
                vec![vec![sym("pv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("litv"), sym("val")]],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                        vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]],
                        vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("litv")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wl"), 7], 2],
                            vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wp"), sym("wo")], 7], 0],
                            vec![sym("<="), sym("wp"), 0],
                            vec![sym("<"), sym("wo"), 0]
                        ],
                        vec![sym("tailcall"), "rt_ffi_span_eq_slow", sym("pv"), sym("offv"), sym("litv")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("lobj"), sym("i64"), vec![sym("-"), sym("wl"), 2]],
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lobj")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("n"), 268435456],
                            vec![sym("tailcall"), "rt_ffi_span_eq_slow", sym("pv"), sym("offv"), sym("litv")]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_eq_bytes_val",
                            vec![sym("+"), vec![sym("shr"), sym("wp"), 3], vec![sym("shr"), sym("wo"), 3]],
                            sym("n"),
                            vec![sym("+"), sym("lobj"), 16],
                            sym("n")
                        ]
                    ]
                ]
            ],
            vec![
                sym("routine"),
                "rt_ffi_copy_at",
                vec![
                    vec![sym("dpv"), sym("val")],
                    vec![sym("dov"), sym("val")],
                    vec![sym("spv"), sym("val")],
                    vec![sym("sov"), sym("val")],
                    vec![sym("nv"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wdp"), sym("i64"), vec![sym("val->i64"), sym("dpv")]],
                        vec![sym("wdo"), sym("i64"), vec![sym("val->i64"), sym("dov")]],
                        vec![sym("wsp"), sym("i64"), vec![sym("val->i64"), sym("spv")]],
                        vec![sym("wso"), sym("i64"), vec![sym("val->i64"), sym("sov")]],
                        vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nv")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("or"),
                                        vec![sym("or"), vec![sym("or"), sym("wdp"), sym("wdo")], vec![sym("or"), sym("wsp"), sym("wso")]],
                                        sym("wn")
                                    ],
                                    7
                                ],
                                0
                            ],
                            vec![
                                sym("<"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), vec![sym("-"), sym("wdp"), 8], sym("wdp")],
                                    vec![sym("or"), vec![sym("-"), sym("wsp"), 8], sym("wsp")]
                                ],
                                0
                            ],
                            vec![sym("u>"), sym("wn"), 2147483648]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_ffi_copy_at_slow",
                            sym("dpv"),
                            sym("dov"),
                            sym("spv"),
                            sym("sov"),
                            sym("nv")
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shr"), sym("wdp"), 3], vec![sym("sar"), sym("wdo"), 3]]
                            ],
                            vec![
                                sym("s"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shr"), sym("wsp"), 3], vec![sym("sar"), sym("wso"), 3]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("d"), 0], vec![sym("<="), sym("s"), 0]],
                            vec![
                                sym("tailcall"),
                                "rt_ffi_copy_at_slow",
                                sym("dpv"),
                                sym("dov"),
                                sym("spv"),
                                sym("sov"),
                                sym("nv")
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("shr"), sym("wn"), 3]]],
                            vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("fix-word"), 0]]],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("n"), 16],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("d")]],
                                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("s")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<="), sym("n"), 8],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>="), sym("n"), 4],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("a0"), sym("i32"), vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                                    vec![sym("a1"), sym("i32"), vec![sym("load"), sym("i32"), sym("sp"), vec![sym("-"), sym("n"), 4]]]
                                                ],
                                                vec![sym("store"), sym("i32"), sym("dp"), 0, sym("a0")],
                                                vec![sym("store"), sym("i32"), sym("dp"), vec![sym("-"), sym("n"), 4], sym("a1")],
                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>="), sym("n"), 2],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("a0"), sym("i16"), vec![sym("load"), sym("i16"), sym("sp"), 0]],
                                                        vec![sym("a1"), sym("i16"), vec![sym("load"), sym("i16"), sym("sp"), vec![sym("-"), sym("n"), 2]]]
                                                    ],
                                                    vec![sym("store"), sym("i16"), sym("dp"), 0, sym("a0")],
                                                    vec![sym("store"), sym("i16"), sym("dp"), vec![sym("-"), sym("n"), 2], sym("a1")],
                                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i8"), sym("dp"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                                    vec![sym("ret"), vec![sym("fix-word"), 8]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("b0"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![sym("b1"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("n"), 8]]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("dp"), 0, sym("b0")],
                                        vec![sym("store"), sym("i64"), sym("dp"), vec![sym("-"), sym("n"), 8], sym("b1")],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_ffi_memcpy_raw", sym("d"), sym("s"), sym("n")]
                        ]
                    ]
                ]
            ]
        ],
        {
            let __th_1 = xa_air_rt_pal_ffi_be_f32_routines();
            let __th_2 = xa_append_fast(xa_air_rt_pal_ffi_write_i64_dec_routines(), __th_1);
            let __th_3 = xa_append_fast(xa_air_rt_pal_ffi_leb128_write_array_routines(), __th_2);
            let __th_4 = xa_append_fast(xa_air_rt_pal_ffi_leb128_read_array_routines(), __th_3);
            let __th_5 = xa_append_fast(xa_air_rt_pal_ffi_leb128_write_routines(), __th_4);
            let __th_6 = xa_append_fast(xa_air_rt_pal_ffi_leb128_read_routines(), __th_5);
            let __th_7 = xa_append_fast(xa_air_rt_pal_ffi_memeq_routines(), __th_6);
            let __th_8 = xa_append_fast(xa_air_rt_pal_ffi_parse_i64_routines(), __th_7);
            let __th_9 = xa_append_fast(xa_air_rt_pal_ffi_parse_f64_routines(), __th_8);
            let __th_10 = xa_append_fast(xa_air_rt_pal_ffi_json_long(), __th_9);
            let __th_11 = xa_append_fast(xa_air_rt_pal_ffi_json_entry(), __th_10);
            xa_append_fast(xa_air_rt_pal_ffi_scan_slow_routines(), __th_11)
        }
    )
}

