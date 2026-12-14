// [Alien pure view (rust) | 33 fns, 0 structs | 0 effectful]

/// Tail-recursively flattens reversed routine-group lists while preserving routine order.
pub fn xa_air_rt_w2s_concat_rev(rev_lists: Val, acc: Val) -> Val {
    if rev_lists.is_none() {
        acc
    } else {
        xa_air_rt_w2s_concat_rev(tail(rev_lists), xa_obj_wasm_bs(reverse(head(rev_lists)), acc))
    }
}

/// Concatenates a list of routine-form lists in order; each shard-local part aggregator uses it to splice
/// per-part `def-` helpers back into one bundle `equal` to the original single quoted list.
pub fn xa_air_rt_w2s_concat(parts: Val) -> Val {
    xa_air_rt_w2s_concat_rev(reverse(parts), None)
}

/// Public export returning Wave 2 Sandbox static (data ...) forms: fuel/mem/stack/capability traps,
/// isolated-sandbox diagnostics, worker exec flags, and ok/err result tags.
pub fn xa_air_rt_w2s_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_vdso_clock_clo",
            "raw",
            vec![
                32,
                32,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                2,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0
            ]
        ],
        vec![sym("data"), "rt_d_vdso_clock_x64", "raw", "__vdso_clock_gettime"],
        vec![sym("data"), "rt_d_vdso_clock_a64", "raw", "__kernel_clock_gettime"],
        vec![sym("data"), "rt_d_w2s_ok", "string", "ok"],
        vec![sym("data"), "rt_d_w2s_err", "string", "err"],
        vec![sym("data"), "rt_d_w2s_jit_comp", "string", "xa-jit-compile"],
        vec![sym("data"), "rt_d_w2s_jit_dem", "string", "xa-jit-compile-demand"],
        vec![sym("data"), "rt_d_w2s_jit_sb", "string", "xa-jit-compile-sandbox"],
        vec![sym("data"), "rt_d_w2s_msg_sb_fuel", "string", "Sandbox fuel limit exceeded"],
        vec![sym("data"), "rt_d_w2s_msg_sb_mem", "string", "Sandbox memory limit exceeded"],
        vec![sym("data"), "rt_d_w2s_msg_sb_stack", "string", "Sandbox stack limit exceeded"],
        vec![sym("data"), "rt_d_w2s_msg_sb_cap", "string", "Capability violation"],
        vec![sym("data"), "rt_d_w2s_msg_sb_lim", "string", "Sandbox invalid limits"],
        vec![sym("data"), "rt_d_w2s_msg_sb_arity", "string", "xa-jit-sandbox expects 6 arguments"],
        vec![sym("data"), "rt_d_w2s_msg_sb_err", "string", "Sandbox runtime error"],
        vec![
            sym("data"),
            "rt_d_w2s_msg_sb_jitcall",
            "string",
            "xa-jit-call is not allowed inside a sandbox"
        ],
        vec![
            sym("data"),
            "rt_d_w2s_msg_sb_nested",
            "string",
            "xa-jit-sandbox cannot be nested inside a sandbox or xa-try"
        ],
        vec![sym("data"), "rt_d_w2s_msg_sb_try", "string", "xa-try is not available inside a sandbox"],
        vec![sym("data"), "rt_d_w2s_msg_jit_oom", "string", "JIT compilation or mmap failed"],
        vec![sym("data"), "rt_d_w2s_msg_notfound", "string", "Function not found"],
        vec![
            sym("data"),
            "rt_d_w2s_msg_nojit",
            "string",
            "JIT compiler is not available in this binary (JIT needs the embedded compiler)"
        ],
        vec![sym("data"), "rt_d_w2s_msg_clo_jit", "string", "JIT function cannot return closure"],
        vec![sym("data"), "rt_d_w2s_msg_depth", "string", "Maximum recursion depth exceeded\n"],
        vec![sym("data"), "rt_d_w2s_iso_self_exe", "string", "/proc/self/exe"],
        vec![sym("data"), "rt_d_w2s_iso_worker_flag", "string", "--sandbox-worker"],
        vec![sym("data"), "rt_d_w2s_iso_notc_flag", "string", "--no-typecheck"],
        vec![sym("data"), "rt_d_w2s_iso_strict_flag", "string", "--strict-types"],
        vec![sym("data"), "rt_d_w2s_iso_dashdash", "string", "--"],
        vec![sym("data"), "rt_d_w2s_iso_f_call", "string", "--call"],
        vec![sym("data"), "rt_d_w2s_iso_f_args", "string", "--args"],
        vec![sym("data"), "rt_d_w2s_iso_f_arg", "string", "--arg"],
        vec![sym("data"), "rt_d_w2s_iso_f_intarg", "string", "--int-arg"],
        vec![sym("data"), "rt_d_w2s_iso_f_farg", "string", "--file-arg"],
        vec![sym("data"), "rt_d_w2s_iso_f_farg2", "string", "--file-arg2"],
        vec![sym("data"), "rt_d_w2s_iso_f_larg", "string", "--aln-file-arg"],
        vec![sym("data"), "rt_d_w2s_iso_f_lman", "string", "--aln-manifest"],
        vec![sym("data"), "rt_d_w2s_iso_f_out", "string", "--out"],
        vec![sym("data"), "rt_d_w2s_iso_f_oelf", "string", "--out-elf"],
        vec![sym("data"), "rt_d_w2s_iso_f_ohex", "string", "--out-elf-hex"],
        vec![sym("data"), "rt_d_w2s_iso_f_jit", "string", "--jit-aln"],
        vec![sym("data"), "rt_d_w2s_iso_f_gcsz", "string", "--gc-size"],
        vec![sym("data"), "rt_d_w2s_iso_f_gcth", "string", "--gc-thresh"],
        vec![sym("data"), "rt_d_w2s_iso_f_bench", "string", "--bench"],
        vec![sym("data"), "rt_d_w2s_iso_f_rinit", "string", "--repl-init"],
        vec![sym("data"), "rt_d_w2s_iso_f_rstep", "string", "--repl-step"],
        vec![sym("data"), "rt_d_w2s_iso_f_rrep", "string", "--repl-reply"],
        vec![sym("data"), "rt_d_w2s_iso_f_tsep", "string", "--turn-sep"],
        vec![sym("data"), "rt_d_w2s_iso_f_sfile", "string", "--script-file"],
        vec![sym("data"), "rt_d_w2s_iso_f_s", "string", "-s"],
        vec![sym("data"), "rt_d_w2s_iso_none", "string", "none"],
        vec![
            sym("data"),
            "rt_d_w2s_iso_arity",
            "string",
            "xa-jit-sandbox-isolated expects 6 or 7 arguments"
        ],
        vec![sym("data"), "rt_d_w2s_iso_fn", "string", "Isolated sandbox invalid fn-name"],
        vec![sym("data"), "rt_d_w2s_iso_args", "string", "Isolated sandbox invalid args"],
        vec![sym("data"), "rt_d_w2s_iso_caps", "string", "Isolated sandbox requires caps=none"],
        vec![sym("data"), "rt_d_w2s_iso_limits", "string", "Isolated sandbox invalid limits"],
        vec![sym("data"), "rt_d_w2s_iso_enc", "string", "Isolated sandbox request encode failed"],
        vec![sym("data"), "rt_d_w2s_iso_pipe", "string", "Isolated sandbox pipe failed"],
        vec![sym("data"), "rt_d_w2s_iso_fork", "string", "Isolated sandbox fork failed"],
        vec![sym("data"), "rt_d_w2s_iso_timeout", "string", "Isolated sandbox timeout"],
        vec![sym("data"), "rt_d_w2s_iso_seccomp", "string", "Isolated sandbox seccomp violation"],
        vec![sym("data"), "rt_d_w2s_iso_xcpu", "string", "Isolated sandbox CPU limit exceeded"],
        vec![sym("data"), "rt_d_w2s_iso_segv", "string", "Isolated sandbox memory/stack fault"],
        vec![sym("data"), "rt_d_w2s_iso_term", "string", "Isolated sandbox terminated"],
        vec![sym("data"), "rt_d_w2s_iso_inv_rep", "string", "Isolated sandbox invalid reply"],
        vec![sym("data"), "rt_d_w2s_iso_mal_rep", "string", "Isolated sandbox malformed reply"],
        vec![sym("data"), "rt_d_w2s_iso_rep_big", "string", "Isolated sandbox reply too large"],
        vec![sym("data"), "rt_d_w2s_iso_forms", "string", "Isolated sandbox invalid forms"],
        vec![
            sym("data"),
            "rt_d_w2s_jit_cache",
            "bytes",
            vec![
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0
            ]
        ]
    ]
}

/// Part 01 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_u8/u32/i64/bytes, count_hnode, enc_hnode.
// local
fn xa_air_rt_w2s_iso_codec_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_enc_u8",
            vec![vec![sym("cur_ptr"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![sym("if"), vec![sym("u>="), sym("p"), sym("e")], vec![sym("ret"), -1]],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), sym("p")],
                    0,
                    vec![sym("trunc"), sym("i8"), sym("b")]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), 1]],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_enc_u32",
            vec![vec![sym("cur_ptr"), sym("i64")], vec![sym("v"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("p"), 4], sym("e")], vec![sym("ret"), -1]],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("p")],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("v")]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), 4]],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_enc_i64",
            vec![vec![sym("cur_ptr"), sym("i64")], vec![sym("v"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("p"), 8], sym("e")], vec![sym("ret"), -1]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, sym("v")],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), 8]],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_enc_bytes",
            vec![vec![sym("cur_ptr"), sym("i64")], vec![sym("src"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![sym("if"), vec![sym("u>"), sym("n"), vec![sym("-"), sym("e"), sym("p")]], vec![sym("ret"), -1]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("p")], vec![sym("i64->ptr"), sym("src")], sym("n")]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), sym("n")]],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_count_hnode",
            vec![vec![sym("hn"), sym("val")], vec![sym("d"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym(">"), sym("d"), 64], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("op"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                    ],
                    vec![sym("totb"), sym("i64"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("op"), 0], 8]],
                    vec![sym("nslots"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("totb"), 16], 3]],
                    vec![sym("cnt"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nslots")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("op"), sym("i"), 8, 16]],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ew"), 7], 1],
                            vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("ew"), 7], 5],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("sub"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w2s_iso_count_hnode", sym("el"), vec![sym("+"), sym("d"), 1]]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("<"), sym("sub"), 0], vec![sym("ret"), -1]],
                                    vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), sym("sub")]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("cnt")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_enc_hnode",
            vec![vec![sym("cur_ptr"), sym("i64")], vec![sym("hn"), sym("val")], vec![sym("d"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym(">"), sym("d"), 64], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("op"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                    ],
                    vec![sym("totb"), sym("i64"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("op"), 0], 8]],
                    vec![sym("nslots"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("totb"), 16], 3]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nslots")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("op"), sym("i"), 8, 16]],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ew"), 7], 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]]],
                                    vec![sym("k"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 8]],
                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 16]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<"),
                                        vec![sym("call"), "rt_w2s_iso_enc_val", sym("cur_ptr"), sym("k"), vec![sym("+"), sym("d"), 1]],
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<"),
                                        vec![sym("call"), "rt_w2s_iso_enc_val", sym("cur_ptr"), sym("v"), vec![sym("+"), sym("d"), 1]],
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("ew"), 7], 5],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<"),
                                        vec![sym("call"), "rt_w2s_iso_enc_hnode", sym("cur_ptr"), sym("el"), vec![sym("+"), sym("d"), 1]],
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 02 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_val, iso_encode_into.
// local
fn xa_air_rt_w2s_iso_codec_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_enc_val",
            vec![vec![sym("cur_ptr"), sym("i64")], vec![sym("v"), sym("val")], vec![sym("d"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym(">"), sym("d"), 256], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("w"), 7],
                    vec![sym("tailcall"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 1], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![sym("tailcall"), "rt_w2s_iso_enc_i64", sym("cur_ptr"), vec![sym("sar"), sym("w"), 3]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("so"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("slen"), 0], vec![sym("u>"), sym("slen"), 4194304]],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 3], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("slen")], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w2s_iso_enc_bytes",
                            sym("cur_ptr"),
                            vec![sym("+"), sym("so"), 16],
                            sym("slen")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 3],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("sv"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 3]], 8]
                            ],
                            vec![sym("so"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("sv")], 2]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("slen"), 0], vec![sym("u>"), sym("slen"), 4096]],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 4], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("slen")], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w2s_iso_enc_bytes",
                            sym("cur_ptr"),
                            vec![sym("+"), sym("so"), 16],
                            sym("slen")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bo"), sym("i64"), vec![sym("-"), sym("w"), 6]],
                            vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bo")], 8]],
                            vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bo")], 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nl"), 0], vec![sym("u>"), sym("nl"), 65536]],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 2], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_i64", sym("cur_ptr"), sym("sign")], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("nl")], 0],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w2s_iso_enc_bytes",
                            sym("cur_ptr"),
                            vec![sym("+"), sym("bo"), 24],
                            vec![sym("shl"), sym("nl"), 2]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("val"), sym("v")], vec![sym("n_el"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                            vec![sym("set!"), sym("n_el"), vec![sym("+"), sym("n_el"), 1]],
                            vec![sym("if"), vec![sym(">"), sym("n_el"), 65536], vec![sym("ret"), -1]],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 5], 0],
                                vec![sym("ret"), -1]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("hd"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                            8
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<"),
                                        vec![sym("call"), "rt_w2s_iso_enc_val", sym("cur_ptr"), sym("hd"), vec![sym("+"), sym("d"), 1]],
                                        0
                                    ],
                                    vec![sym("ret"), -1]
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
                        vec![sym("tailcall"), "rt_w2s_iso_enc_val", sym("cur_ptr"), sym("cur"), vec![sym("+"), sym("d"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 216],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 11], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w2s_iso_enc_i64",
                                    sym("cur_ptr"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                    vec![sym("nf"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("totb"), 16], 3]],
                                    vec![sym("tcode"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("sub"), 120], 13, 14]],
                                    vec![sym("tval"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("nf"), 0], vec![sym("u>"), sym("nf"), 65536]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), sym("tcode")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("nf")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<"),
                                        vec![sym("call"), "rt_w2s_iso_enc_val", sym("cur_ptr"), sym("tval"), vec![sym("+"), sym("d"), 1]],
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w2s_iso_enc_bytes",
                                    sym("cur_ptr"),
                                    vec![sym("+"), sym("obj"), 16],
                                    vec![sym("shl"), sym("nf"), 3]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 65536]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 6], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("n")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("el"),
                                                sym("val"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("obj")], sym("i"), 8, 16]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("<"),
                                                vec![sym("call"), "rt_w2s_iso_enc_val", sym("cur_ptr"), sym("el"), vec![sym("+"), sym("d"), 1]],
                                                0
                                            ],
                                            vec![sym("ret"), -1]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 168],
                            vec![
                                sym("let"),
                                vec![vec![sym("root"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 16]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 7], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                                    vec![sym("tailcall"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), 0]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cnt"), sym("i64"), vec![sym("call"), "rt_w2s_iso_count_hnode", sym("root"), 0]]],
                                    vec![sym("if"), vec![sym("<"), sym("cnt"), 0], vec![sym("ret"), -1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("cnt")], 0],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![sym("tailcall"), "rt_w2s_iso_enc_hnode", sym("cur_ptr"), sym("root"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 136], vec![sym("=="), sym("sub"), 56]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                                    vec![sym("tcode"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("sub"), 136], 12, 21]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 524288]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), sym("tcode")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("n")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w2s_iso_enc_bytes",
                                    sym("cur_ptr"),
                                    vec![sym("+"), sym("obj"), 16],
                                    vec![sym("shl"), sym("n"), 3]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 88], vec![sym("=="), sym("sub"), 184]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                                    vec![sym("tcode"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("sub"), 88], 16, 17]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 1048576]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), sym("tcode")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("n")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w2s_iso_enc_bytes",
                                    sym("cur_ptr"),
                                    vec![sym("+"), sym("obj"), 16],
                                    vec![sym("shl"), sym("n"), 2]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 248],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("n"), 0], vec![sym("u>"), sym("n"), 4194304]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 18], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("n")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w2s_iso_enc_bytes",
                                    sym("cur_ptr"),
                                    vec![sym("+"), sym("obj"), 16],
                                    sym("n")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("bk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]],
                                vec![sym("if"), vec![sym("=="), sym("bk"), 7], vec![sym("ret"), -1]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]],
                                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 24]],
                                        vec![sym("bko"), sym("i64"), vec![sym("-"), sym("bk"), 2]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("slen"), 0], vec![sym("u>"), sym("slen"), 4194304]],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 22], 0],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("slen")], 0],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w2s_iso_enc_bytes",
                                        sym("cur_ptr"),
                                        vec![sym("+"), sym("bko"), 16, sym("off")],
                                        sym("slen")
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 200],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("bk"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 8]],
                                    vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]],
                                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 24]],
                                    vec![sym("bko"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bk")], 2]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("slen"), 0], vec![sym("u>"), sym("slen"), 4194304]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u8", sym("cur_ptr"), 3], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_enc_u32", sym("cur_ptr"), sym("slen")], 0],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w2s_iso_enc_bytes",
                                    sym("cur_ptr"),
                                    vec![sym("+"), sym("bko"), 16, sym("off")],
                                    sym("slen")
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), -1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_encode_into",
            vec![vec![sym("v"), sym("val")], vec![sym("buf"), sym("i64")], vec![sym("max_len"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cp"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![sym("store"), sym("i64"), sym("cp"), 0, sym("buf")],
                vec![sym("store"), sym("i64"), sym("cp"), 8, vec![sym("+"), sym("buf"), sym("max_len")]],
                vec![
                    sym("if"),
                    vec![
                        sym("<"),
                        vec![sym("call"), "rt_w2s_iso_enc_val", vec![sym("ptr->i64"), sym("cp")], sym("v"), 0],
                        0
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![sym("ret"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("cp"), 0], sym("buf")]]
            ]
        ]
    ]
}

/// Part 03 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_u8/u32/i64.
// local
fn xa_air_rt_w2s_iso_codec_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_dec_u8",
            vec![vec![sym("cur_ptr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("p"), sym("e")],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("b"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), 1]],
                    vec![sym("ret"), sym("b")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_dec_u32",
            vec![vec![sym("cur_ptr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("p"), 4], sym("e")],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("v"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 0]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), 4]],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_dec_i64",
            vec![vec![sym("cur_ptr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("p"), 8], sym("e")],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]]],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), 8]],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ]
    ]
}

/// First half of iso_dec_val's inner tag-dispatch body (tags 0, 1, 11, 13/14, 3, 4, 2);
/// returned as a quoted list of body expressions spliced via append so part-04 stays composable.
// local
fn xa_air_rt_w2s_iso_dec_val_tags_a() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
            vec![sym("ret"), vec![None]]
        ],
        vec![sym("if"), vec![sym("=="), sym("tag"), 0], vec![sym("ret"), vec![None]]],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 1],
            vec![
                sym("let"),
                vec![vec![sym("x"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_i64", sym("cur_ptr")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("sar"), vec![sym("shl"), sym("x"), 3], 3], sym("x")],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16, 0],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("x"), 3]]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 11],
            vec![
                sym("let"),
                vec![vec![sym("bits"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_i64", sym("cur_ptr")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 16]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, 4312],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("bits")],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("tag"), 13], vec![sym("=="), sym("tag"), 14]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nf"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]],
                    vec![sym("sub"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("tag"), 13], 120, 152]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                        vec![sym("u>"), sym("nf"), 65536]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16, 0],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tval"),
                            sym("val"),
                            vec![sym("call"), "rt_w2s_iso_dec_val", sym("cur_ptr"), vec![sym("+"), sym("d"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("tval")], 7], 3]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16, 0],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                            vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                            vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                            vec![sym("dbytes"), sym("i64"), vec![sym("shl"), sym("nf"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("dbytes"), vec![sym("-"), sym("e"), sym("p")]],
                                vec![sym("u>"), sym("dbytes"), 4194304]
                            ],
                            vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), sym("dbytes")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("totb"), sym("i64"), vec![sym("+"), 16, sym("dbytes")]],
                                vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("vp")],
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("vp")], 8, sym("tval")],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("dbytes"), 0],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("vp"), 16]],
                                    vec![sym("i64->ptr"), sym("p")],
                                    sym("dbytes")
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 22],
            vec![
                sym("let*"),
                vec![
                    vec![sym("slen"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]],
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 16], 0],
                        vec![sym("u>"), sym("slen"), vec![sym("-"), sym("e"), sym("p")]],
                        vec![sym("u>"), sym("slen"), 4194304]
                    ],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), sym("slen")]],
                vec![
                    sym("let"),
                    vec![vec![sym("sv"), sym("val"), vec![sym("call"), "rt_w2s_str_from_buf", sym("p"), sym("slen")]]],
                    vec![sym("ret"), vec![sym("call"), "rt_ext_bytes_from_str", sym("sv")]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 3],
            vec![
                sym("let*"),
                vec![
                    vec![sym("slen"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]],
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 16], 0],
                        vec![sym("u>"), sym("slen"), vec![sym("-"), sym("e"), sym("p")]],
                        vec![sym("u>"), sym("slen"), 4194304]
                    ],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), sym("slen")]],
                vec![sym("ret"), vec![sym("call"), "rt_w2s_str_from_buf", sym("p"), sym("slen")]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 4],
            vec![
                sym("let*"),
                vec![
                    vec![sym("slen"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]],
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 16], 0],
                        vec![sym("u>"), sym("slen"), vec![sym("-"), sym("e"), sym("p")]],
                        vec![sym("u>"), sym("slen"), 4096]
                    ],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("k"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("slen")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("k")]
                                ],
                                0
                            ],
                            vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), sym("slen")]],
                vec![sym("ret"), vec![sym("call"), "rt_intern_buf", sym("p"), sym("slen")]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 2],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sign"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_i64", sym("cur_ptr")]],
                    vec![sym("nl"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]],
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                    vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("nl"), 2]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 16], 0],
                        vec![sym("and"), vec![sym("!="), sym("sign"), 1], vec![sym("!="), sym("sign"), -1]],
                        vec![sym("<="), sym("nl"), 0],
                        vec![sym("u>"), sym("nl"), 65536],
                        vec![sym("u>"), sym("nbytes"), vec![sym("-"), sym("e"), sym("p")]]
                    ],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("p")],
                                vec![sym("*"), vec![sym("-"), sym("nl"), 1], 4]
                            ]
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), sym("nbytes")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), 24, sym("nbytes"), 7], -8]],
                        vec![sym("bp"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("bpp"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("bpp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 48]],
                    vec![sym("store"), sym("i64"), sym("bpp"), 8, sym("sign")],
                    vec![sym("store"), sym("i64"), sym("bpp"), 16, sym("nl")],
                    vec![sym("store"), sym("i64"), sym("bpp"), vec![sym("-"), sym("totb"), 8], 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 24]],
                        vec![sym("i64->ptr"), sym("p")],
                        sym("nbytes")
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("call"), "rt_big_norm", vec![sym("i64->val"), vec![sym("or"), sym("bp"), 6]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Second half of iso_dec_val's inner tag-dispatch body (tags 5, 6, 7, 12/21/16/17/18 plus
/// the terminal fallthrough that marks the cursor invalid and returns nil).
// local
fn xa_air_rt_w2s_iso_dec_val_tags_b() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 5],
            vec![
                sym("let"),
                vec![vec![sym("rev"), sym("val"), vec![None]], vec![sym("cnt"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("cnt"), 65536],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16, 0],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("hd"),
                                sym("val"),
                                vec![sym("call"), "rt_w2s_iso_dec_val", sym("cur_ptr"), vec![sym("+"), sym("d"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![sym("set!"), sym("rev"), vec![sym("call"), "rt_b_cons", sym("hd"), sym("rev")]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                            vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                            vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("p"), sym("e")],
                            vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]],
                                5
                            ],
                            vec![sym("break")]
                        ],
                        vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("acc"),
                            sym("val"),
                            vec![sym("call"), "rt_w2s_iso_dec_val", sym("cur_ptr"), vec![sym("+"), sym("d"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("rev")], 7], 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hd"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rev")], 1]],
                                        8
                                    ]
                                ],
                                vec![
                                    sym("tl"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rev")], 1]],
                                        16
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("rev"), sym("tl")],
                            vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("hd"), sym("acc")]]
                        ]
                    ],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 6],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                        vec![sym("u>"), sym("n"), 65536]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16, 0],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rev"), sym("val"), vec![None]], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("el"),
                                    sym("val"),
                                    vec![sym("call"), "rt_w2s_iso_dec_val", sym("cur_ptr"), vec![sym("+"), sym("d"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                                vec![sym("ret"), vec![None]]
                            ],
                            vec![sym("set!"), sym("rev"), vec![sym("call"), "rt_b_cons", sym("el"), sym("rev")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
                            vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("vpp"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]],
                            vec![sym("k"), sym("i64"), vec![sym("-"), sym("n"), 1]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("vpp"),
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]
                        ],
                        vec![sym("store"), sym("i64"), sym("vpp"), 8, sym("n")],
                        vec![
                            sym("while"),
                            vec![sym(">="), sym("k"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("hd"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rev")], 1]],
                                            8
                                        ]
                                    ],
                                    vec![
                                        sym("tl"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rev")], 1]],
                                            16
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("rev"), sym("tl")],
                                vec![sym("storex"), sym("val"), sym("vpp"), sym("k"), 8, 16, sym("hd")]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tag"), 7],
            vec![
                sym("let"),
                vec![vec![sym("cnt"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                        vec![sym("u>"), sym("cnt"), 65536]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16, 0],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("m"), sym("val"), vec![sym("call-rt"), "rt_b_make_map"]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cnt")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("k"),
                                    sym("val"),
                                    vec![sym("call"), "rt_w2s_iso_dec_val", sym("cur_ptr"), vec![sym("+"), sym("d"), 1]]
                                ],
                                vec![
                                    sym("v"),
                                    sym("val"),
                                    vec![sym("call"), "rt_w2s_iso_dec_val", sym("cur_ptr"), vec![sym("+"), sym("d"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16], 0],
                                vec![sym("ret"), vec![None]]
                            ],
                            vec![sym("set!"), sym("m"), vec![sym("call-rt"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret"), sym("m")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("=="), sym("tag"), 12],
                vec![sym("=="), sym("tag"), 21],
                vec![sym("=="), sym("tag"), 16],
                vec![sym("=="), sym("tag"), 17],
                vec![sym("=="), sym("tag"), 18]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u32", sym("cur_ptr")]],
                    vec![
                        sym("shift"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("tag"), 12], vec![sym("=="), sym("tag"), 21]],
                            3,
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("tag"), 16], vec![sym("=="), sym("tag"), 17]],
                                2,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("sub"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tag"), 12],
                            136,
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tag"), 21],
                                56,
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tag"), 16],
                                    88,
                                    vec![sym("if"), vec![sym("=="), sym("tag"), 17], 184, 248]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("n"), sym("shift")]],
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]],
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                    vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 16], 0],
                        vec![sym("u>"), sym("nbytes"), vec![sym("-"), sym("e"), sym("p")]],
                        vec![sym("u>"), sym("nbytes"), 4194304]
                    ],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp"), 16, 0], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p"), sym("nbytes")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), 16, sym("nbytes"), 7], -8]],
                        vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("vpp"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("vpp"),
                        0,
                        vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                    ],
                    vec![sym("store"), sym("i64"), sym("vpp"), 8, sym("n")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("totb"), 16],
                        vec![sym("store"), sym("i64"), sym("vpp"), vec![sym("-"), sym("totb"), 8], 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("nbytes"), 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("vp"), 16]],
                            vec![sym("i64->ptr"), sym("p")],
                            sym("nbytes")
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]]
                ]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_ptr")], 16, 0],
        vec![sym("ret"), vec![None]]
    ]
}

/// Part 04 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_val.
/// Assembled via list/append so the inner tag-dispatch body splits across two helpers while the
/// emitted (routine ...) s-expression stays byte-identical to the pre-split form.
// local
fn xa_air_rt_w2s_iso_codec_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_dec_val",
            vec![vec![sym("cur_ptr"), sym("i64")], vec![sym("d"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("cp0"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_ptr")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp0"), 16], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("d"), 256],
                    vec![sym("progn"), vec![sym("store"), sym("i64"), sym("cp0"), 16, 0], vec![sym("ret"), vec![None]]]
                ],
                append(
                    vec![
                        sym("let"),
                        vec![vec![sym("tag"), sym("i64"), vec![sym("call"), "rt_w2s_iso_dec_u8", sym("cur_ptr")]]]
                    ],
                    xa_air_rt_w2s_iso_dec_val_tags_a(),
                    xa_air_rt_w2s_iso_dec_val_tags_b()
                )
            ]
        ]
    ]
}

/// Part 05 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_decode_from.
// local
fn xa_air_rt_w2s_iso_codec_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_decode_from",
            vec![vec![sym("buf"), sym("i64")], vec![sym("nbytes"), sym("i64")], vec![sym("ok_out"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("alloca"), 24]],
                    vec![sym("cp_i"), sym("i64"), vec![sym("ptr->i64"), sym("cp")]]
                ],
                vec![sym("store"), sym("i64"), sym("cp"), 0, sym("buf")],
                vec![sym("store"), sym("i64"), sym("cp"), 8, vec![sym("+"), sym("buf"), sym("nbytes")]],
                vec![sym("store"), sym("i64"), sym("cp"), 16, 1],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("v"), sym("val"), vec![sym("call"), "rt_w2s_iso_dec_val", sym("cp_i"), 0]],
                        vec![sym("ok"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp_i")], 16]],
                        vec![sym("endp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp_i")], 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("ok"), 0],
                            vec![sym("!="), sym("endp"), vec![sym("+"), sym("buf"), sym("nbytes")]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ok_out")], 0, 0],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ok_out")], 0, 1],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ]
    ]
}

/// Returns Wave 2 Sandbox self-contained bounded wire codec: encoders and decoders for
/// the isolated-sandbox IPC request/reply protocol.
pub fn xa_air_rt_w2s_iso_codec_routines() -> Val {
    xa_air_rt_w2s_concat(vec![
        xa_air_rt_w2s_iso_codec_part_01(),
        xa_air_rt_w2s_iso_codec_part_02(),
        xa_air_rt_w2s_iso_codec_part_03(),
        xa_air_rt_w2s_iso_codec_part_04(),
        xa_air_rt_w2s_iso_codec_part_05()
    ])
}

/// Part 01 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: emit_bpf_ins, build_seccomp_bpf.
// local
fn xa_air_rt_w2s_iso_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_emit_bpf_ins",
            vec![
                vec![sym("buf_i64"), sym("i64")],
                vec![sym("idx"), sym("i64")],
                vec![sym("code"), sym("i64")],
                vec![sym("jt"), sym("i64")],
                vec![sym("jf"), sym("i64")],
                vec![sym("k"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("buf_i64"), vec![sym("*"), sym("idx"), 8]]]
                    ]
                ],
                vec![sym("store"), sym("i16"), sym("p"), 0, vec![sym("trunc"), sym("i16"), sym("code")]],
                vec![sym("store"), sym("i8"), sym("p"), 2, vec![sym("trunc"), sym("i8"), sym("jt")]],
                vec![sym("store"), sym("i8"), sym("p"), 3, vec![sym("trunc"), sym("i8"), sym("jf")]],
                vec![sym("store"), sym("i32"), sym("p"), 4, vec![sym("trunc"), sym("i32"), sym("k")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_build_seccomp_bpf",
            vec![vec![sym("buf"), sym("ptr")], vec![sym("is_a64"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bi"), sym("i64"), vec![sym("ptr->i64"), sym("buf")]],
                    vec![sym("a64"), sym("b1"), vec![sym("!="), sym("is_a64"), 0]],
                    vec![sym("arch_c"), sym("i64"), vec![sym("if"), sym("a64"), 3221225655, 3221225534]],
                    vec![sym("nr_rd"), sym("i64"), vec![sym("if"), sym("a64"), 63, 0]],
                    vec![sym("nr_wr"), sym("i64"), vec![sym("if"), sym("a64"), 64, 1]],
                    vec![sym("nr_mp"), sym("i64"), vec![sym("if"), sym("a64"), 222, 9]],
                    vec![sym("nr_pr"), sym("i64"), vec![sym("if"), sym("a64"), 226, 10]],
                    vec![sym("nr_mu"), sym("i64"), vec![sym("if"), sym("a64"), 215, 11]],
                    vec![sym("nr_ex"), sym("i64"), vec![sym("if"), sym("a64"), 93, 60]],
                    vec![sym("nr_eg"), sym("i64"), vec![sym("if"), sym("a64"), 94, 231]]
                ],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 0, 32, 0, 0, 4],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 1, 21, 0, 32, sym("arch_c")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 2, 32, 0, 0, 0],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 3, 21, 6, 0, sym("nr_rd")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 4, 21, 9, 0, sym("nr_wr")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 5, 21, 12, 0, sym("nr_mp")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 6, 21, 21, 0, sym("nr_pr")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 7, 21, 25, 0, sym("nr_mu")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 8, 21, 24, 0, sym("nr_ex")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 9, 21, 23, 24, sym("nr_eg")],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 10, 32, 0, 0, 20],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 11, 21, 0, 22, 0],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 12, 32, 0, 0, 16],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 13, 21, 19, 20, 0],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 14, 32, 0, 0, 20],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 15, 21, 0, 18, 0],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 16, 32, 0, 0, 16],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 17, 21, 15, 16, 1],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 18, 32, 0, 0, 36],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 19, 21, 0, 14, 0],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 20, 32, 0, 0, 32],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 21, 69, 12, 0, 4],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 22, 32, 0, 0, 40],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 23, 69, 0, 10, 32],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 24, 32, 0, 0, 52],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 25, 21, 0, 8, 4294967295],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 26, 32, 0, 0, 48],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 27, 21, 5, 6, 4294967295],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 28, 32, 0, 0, 36],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 29, 21, 0, 4, 0],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 30, 32, 0, 0, 32],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 31, 69, 0, 1, 2],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 32, 69, 1, 0, 4],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 33, 6, 0, 0, 2147418112],
                vec![sym("call-void"), "rt_w2s_emit_bpf_ins", sym("bi"), 34, 6, 0, 0, 2147483648],
                vec![sym("ret"), 35]
            ]
        ]
    ]
}

/// Part 02 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_mk_pair/mk_err/now_ms, iso_write_timed, iso_read_timed.
// local
fn xa_air_rt_w2s_iso_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_mk_pair",
            vec![vec![sym("tag"), sym("val")], vec![sym("payload"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 8296],
                vec![sym("store"), sym("i64"), sym("pp"), 8, 2],
                vec![sym("store"), sym("val"), sym("pp"), 16, sym("tag")],
                vec![sym("store"), sym("val"), sym("pp"), 24, sym("payload")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_mk_err",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("esym"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_intern_buf",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_err"]], 2], 16],
                            3
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w2s_iso_mk_pair", sym("esym"), sym("msg")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_now_ms",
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
                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("ret"),
                    vec![
                        sym("+"),
                        vec![sym("*"), vec![sym("load"), sym("i64"), sym("ts"), 0], 1000],
                        vec![sym("sdiv"), vec![sym("load"), sym("i64"), sym("ts"), 8], 1000000]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_write_timed",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf_in"), sym("i64")],
                vec![sym("n_in"), sym("i64")],
                vec![sym("deadline_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("buf"), sym("i64"), sym("buf_in")],
                    vec![sym("rem"), sym("i64"), sym("n_in")],
                    vec![sym("pfd"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("left_ms"),
                                sym("i64"),
                                vec![sym("-"), sym("deadline_ms"), vec![sym("call"), "rt_w2s_iso_now_ms"]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("left_ms"), 0], vec![sym("ret"), -2]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("pfd")],
                            0,
                            vec![sym("trunc"), sym("i32"), sym("fd")]
                        ],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("pfd")],
                            4,
                            vec![sym("trunc"), sym("i16"), 4]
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
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("ts")],
                            0,
                            vec![sym("sdiv"), sym("left_ms"), 1000]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("ts")],
                            8,
                            vec![sym("*"), vec![sym("srem"), sym("left_ms"), 1000], 1000000]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("ts"), 0, 8]]],
                            vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                            vec![sym("if"), vec![sym("=="), sym("prc"), 0], vec![sym("ret"), -2]],
                            vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("ret"), -1]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rev"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("pfd")], 6]],
                                            65535
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 56], 0], vec![sym("ret"), -1]],
                                vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("rev"), 4], 0], vec![sym("continue")]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("chunk"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("rem"), 4096], 4096, sym("rem")]],
                                    vec![sym("wrc"), sym("i64"), vec![sym("sys"), sym("write"), sym("fd"), sym("buf"), sym("chunk")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("wrc"), -4], vec![sym("=="), sym("wrc"), -11]],
                                    vec![sym("continue")]
                                ],
                                vec![sym("if"), vec![sym("<="), sym("wrc"), 0], vec![sym("ret"), -1]],
                                vec![sym("set!"), sym("buf"), vec![sym("+"), sym("buf"), sym("wrc")]],
                                vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), sym("wrc")]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_read_timed",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf_in"), sym("i64")],
                vec![sym("n_in"), sym("i64")],
                vec![sym("deadline_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("buf"), sym("i64"), sym("buf_in")],
                    vec![sym("rem"), sym("i64"), sym("n_in")],
                    vec![sym("pfd"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("left_ms"),
                                sym("i64"),
                                vec![sym("-"), sym("deadline_ms"), vec![sym("call"), "rt_w2s_iso_now_ms"]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("left_ms"), 0], vec![sym("ret"), -2]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("pfd")],
                            0,
                            vec![sym("trunc"), sym("i32"), sym("fd")]
                        ],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("pfd")],
                            4,
                            vec![sym("trunc"), sym("i16"), 1]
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
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("ts")],
                            0,
                            vec![sym("sdiv"), sym("left_ms"), 1000]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("ts")],
                            8,
                            vec![sym("*"), vec![sym("srem"), sym("left_ms"), 1000], 1000000]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("ts"), 0, 8]]],
                            vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                            vec![sym("if"), vec![sym("=="), sym("prc"), 0], vec![sym("ret"), -2]],
                            vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("ret"), -1]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rev"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("pfd")], 6]],
                                            65535
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("rev"), 1], 0], vec![sym("ret"), -1]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rrc"), sym("i64"), vec![sym("sys"), sym("read"), sym("fd"), sym("buf"), sym("rem")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("rrc"), -4], vec![sym("=="), sym("rrc"), -11]],
                                    vec![sym("continue")]
                                ],
                                vec![sym("if"), vec![sym("<="), sym("rrc"), 0], vec![sym("ret"), -1]],
                                vec![sym("set!"), sym("buf"), vec![sym("+"), sym("buf"), sym("rrc")]],
                                vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), sym("rrc")]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 03 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_read_exact .. iso_dup3_retry.
// local
fn xa_air_rt_w2s_iso_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_read_exact",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf_in"), sym("i64")], vec![sym("n_in"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("buf"), sym("i64"), sym("buf_in")], vec![sym("rem"), sym("i64"), sym("n_in")]],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("read"), sym("fd"), sym("buf"), sym("rem")]]],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("buf"), vec![sym("+"), sym("buf"), sym("rc")]],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), sym("rc")]]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_write_all_chk",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf_in"), sym("i64")], vec![sym("n_in"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("buf"), sym("i64"), sym("buf_in")], vec![sym("rem"), sym("i64"), sym("n_in")]],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("write"), sym("fd"), sym("buf"), sym("rem")]]],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), -1]],
                        vec![sym("set!"), sym("buf"), vec![sym("+"), sym("buf"), sym("rc")]],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), sym("rc")]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_wait_reap",
            vec![vec![sym("pid"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wst"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wst")], 0, 0],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0], -4],
                    vec![sym("set!"), sym("pid"), sym("pid")]
                ],
                vec![
                    sym("ret"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wst")], 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_reap_err",
            vec![vec![sym("pid"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wst"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("tries"), sym("i64"), 10],
                    vec![sym("status"), sym("i64"), 0],
                    vec![sym("got"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("tries"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wst")], 0, 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("wrc"), sym("i64"), vec![sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 1, 0]]],
                        vec![sym("if"), vec![sym("=="), sym("wrc"), -4], vec![sym("continue")]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("wrc"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("status"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wst")], 0]]
                                ],
                                vec![sym("set!"), sym("got"), 1],
                                vec![sym("break")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("wrc"), 0],
                            vec![sym("progn"), vec![sym("set!"), sym("got"), 1], vec![sym("break")]]
                        ]
                    ],
                    vec![sym("set!"), sym("tries"), vec![sym("-"), sym("tries"), 1]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tries"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 5000000],
                            vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("got"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("sys-void"), sym("kill"), sym("pid"), 9],
                        vec![sym("set!"), sym("status"), vec![sym("call"), "rt_w2s_iso_wait_reap", sym("pid")]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sig"), sym("i64"), vec![sym("and"), sym("status"), 127]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sig"), 31],
                        vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_seccomp"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sig"), 24],
                        vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_xcpu"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sig"), 11],
                        vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_segv"]]
                    ],
                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_term"]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_move_fd_ge2",
            vec![vec![sym("fd_in"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym(">="), sym("fd_in"), 2], vec![sym("ret"), sym("fd_in")]],
            vec![
                sym("let"),
                vec![vec![sym("nfd"), sym("i64"), vec![sym("sys"), sym("fcntl"), sym("fd_in"), 0, 3]]],
                vec![sym("ret"), sym("nfd")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_dup3_retry",
            vec![vec![sym("oldfd"), sym("i64")], vec![sym("newfd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("oldfd"), sym("newfd")], vec![sym("ret"), 0]],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("dup3"), sym("oldfd"), sym("newfd"), 0]]],
                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                    vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), -1]],
                    vec![sym("ret"), 0]
                ]
            ],
            vec![sym("ret"), -1]
        ]
    ]
}

/// Dead indexer anchor so sync-doc-links can resolve the `xa-jit-sandbox-isolated` builtin
/// (`rt_b_xa_jit_sandbox_isolated`) back to this split routine assembled by xa-air-rt-w2s-iso-part-04 below.
// local
fn xa_air_rt_w2s_iso_jit_sb_anchor() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_xa_jit_sandbox_isolated",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")]
        ]
    ]
}

/// Child-process branch of rt_b_xa_jit_sandbox_isolated as a single quoted (if (== pid 0) ...)
/// sexp spliced into part-04. Keeps the exec argv/env setup logic in one place.
// local
fn xa_air_rt_w2s_iso_jit_sb_child() -> Val {
    vec![
        sym("if"),
        vec![sym("=="), sym("pid"), 0],
        vec![
            sym("let"),
            vec![
                vec![sym("fd_in"), sym("i64"), vec![sym("call"), "rt_w2s_iso_move_fd_ge2", sym("p0_rd")]],
                vec![sym("fd_out"), sym("i64"), vec![sym("call"), "rt_w2s_iso_move_fd_ge2", sym("p1_wr")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<"), sym("fd_in"), 0],
                    vec![sym("<"), sym("fd_out"), 0],
                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_dup3_retry", sym("fd_in"), 0], 0],
                    vec![sym("<"), vec![sym("call"), "rt_w2s_iso_dup3_retry", sym("fd_out"), 1], 0]
                ],
                vec![sym("sys-void"), sym("exit_group"), 127]
            ],
            vec![sym("sys-void"), sym("close"), 2],
            vec![sym("if"), vec![sym(">"), sym("fd_in"), 2], vec![sym("sys-void"), sym("close"), sym("fd_in")]],
            vec![
                sym("if"),
                vec![sym(">"), sym("fd_out"), 2],
                vec![sym("sys-void"), sym("close"), sym("fd_out")]
            ],
            vec![
                sym("if"),
                vec![sym("<"), vec![sym("sys"), sym("close_range"), 3, 4294967295, 0], 0],
                vec![
                    sym("let"),
                    vec![vec![sym("cfd"), sym("i64"), 3]],
                    vec![
                        sym("while"),
                        vec![sym("<="), sym("cfd"), 1024],
                        vec![sym("sys-void"), sym("close"), sym("cfd")],
                        vec![sym("set!"), sym("cfd"), vec![sym("+"), sym("cfd"), 1]]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("av_exec"), sym("ptr"), vec![sym("alloca"), 40]],
                    vec![sym("ev_exec"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("notc"), sym("i64"), 0],
                    vec![
                        sym("argc"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argc"]], 0]
                    ],
                    vec![
                        sym("argv_base"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0]
                    ],
                    vec![sym("ai"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("ai"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ap"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("argv_base"), vec![sym("shl"), sym("ai"), 3]]],
                                    0
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("ap"), 0], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_w2s_cstr_eq",
                                    sym("ap"),
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_dashdash"]], 2],
                                        16
                                    ]
                                ],
                                0
                            ],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_w2s_cstr_eq",
                                    sym("ap"),
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_notc_flag"]], 2],
                                        16
                                    ]
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("notc"), vec![sym("or"), sym("notc"), 1]],
                                vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_w2s_cstr_eq",
                                    sym("ap"),
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_strict_flag"]], 2],
                                        16
                                    ]
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("notc"), vec![sym("or"), sym("notc"), 2]],
                                vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_call"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_args"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_arg"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_intarg"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_farg"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_farg2"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_larg"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_lman"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_out"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_oelf"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_ohex"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_jit"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_gcsz"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_gcth"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_bench"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_rinit"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_rstep"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_rrep"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_tsep"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_sfile"]], 2],
                                            16
                                        ]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_cstr_eq",
                                        sym("ap"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_f_s"]], 2], 16]
                                    ],
                                    0
                                ]
                            ],
                            vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 2]],
                            vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("av_exec"),
                    0,
                    vec![
                        sym("+"),
                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_self_exe"]], 2],
                        16
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("av_exec"),
                    8,
                    vec![
                        sym("+"),
                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_worker_flag"]], 2],
                        16
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("notc"), 3],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("av_exec"),
                            16,
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_notc_flag"]], 2],
                                16
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("av_exec"),
                            24,
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_strict_flag"]], 2],
                                16
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("av_exec"), 32, 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("notc"), 1],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("av_exec"),
                                16,
                                vec![
                                    sym("+"),
                                    vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_notc_flag"]], 2],
                                    16
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("av_exec"), 24, 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("notc"), 2],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("av_exec"),
                                    16,
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_iso_strict_flag"]], 2],
                                        16
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("av_exec"), 24, 0]
                            ],
                            vec![sym("store"), sym("i64"), sym("av_exec"), 16, 0]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("ev_exec"), 0, 0],
                vec![
                    sym("sys-void"),
                    sym("execve"),
                    vec![sym("load"), sym("i64"), sym("av_exec"), 0],
                    vec![sym("ptr->i64"), sym("av_exec")],
                    vec![sym("ptr->i64"), sym("ev_exec")]
                ],
                vec![sym("sys-void"), sym("exit_group"), 127]
            ]
        ]
    ]
}

/// First three body expressions of the parent coordinator's (let ((deadline ...)) ...) block:
/// write encoded request length + payload, then read the 4-byte reply length prefix.
// local
fn xa_air_rt_w2s_iso_jit_sb_parent_io() -> Val {
    vec![
        vec![
            sym("store"),
            sym("i32"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("ipc_buf"), 20]],
            0,
            vec![sym("trunc"), sym("i32"), sym("enc_len")]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("wrc"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w2s_iso_write_timed",
                        sym("p0_wr"),
                        vec![sym("+"), sym("ipc_buf"), 20],
                        vec![sym("+"), sym("enc_len"), 4],
                        sym("deadline")
                    ]
                ]
            ],
            vec![sym("sys-void"), sym("close"), sym("p0_wr")],
            vec![
                sym("if"),
                vec![sym("=="), sym("wrc"), -2],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("close"), sym("p1_rd")],
                    vec![sym("sys-void"), sym("kill"), sym("pid"), 9],
                    vec![sym("call-void"), "rt_w2s_iso_wait_reap", sym("pid")],
                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_timeout"]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("wrc"), 0],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("close"), sym("p1_rd")],
                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                    vec![sym("tailcall"), "rt_w2s_iso_reap_err", sym("pid")]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("rrc"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w2s_iso_read_timed",
                        sym("p1_rd"),
                        vec![sym("+"), sym("ipc_buf"), 20],
                        4,
                        sym("deadline")
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("rrc"), -2],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("close"), sym("p1_rd")],
                    vec![sym("sys-void"), sym("kill"), sym("pid"), 9],
                    vec![sym("call-void"), "rt_w2s_iso_wait_reap", sym("pid")],
                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_timeout"]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("rrc"), 0],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("close"), sym("p1_rd")],
                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                    vec![sym("tailcall"), "rt_w2s_iso_reap_err", sym("pid")]
                ]
            ]
        ]
    ]
}

/// Fourth (final) body expression of the parent coordinator's (let ((deadline ...)) ...) block:
/// read reply payload, validate the wire packet, decode, and classify ok/err tag.
// local
fn xa_air_rt_w2s_iso_jit_sb_parent_decode() -> Val {
    vec![
        sym("let"),
        vec![
            vec![
                sym("rep_len"),
                sym("i64"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ipc_buf"), 20]], 0]
                ]
            ],
            vec![
                sym("rep_cap"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("<"), sym("mb"), 4096],
                    4096,
                    vec![sym("if"), vec![sym(">"), sym("mb"), 4194304], 4194304, sym("mb")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("<"), sym("rep_len"), 1], vec![sym("u>"), sym("rep_len"), sym("rep_cap")]],
            vec![
                sym("progn"),
                vec![sym("sys-void"), sym("close"), sym("p1_rd")],
                vec![sym("sys-void"), sym("kill"), sym("pid"), 9],
                vec![sym("call-void"), "rt_w2s_iso_wait_reap", sym("pid")],
                vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_inv_rep"]]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("rrc2"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w2s_iso_read_timed",
                        sym("p1_rd"),
                        vec![sym("+"), sym("ipc_buf"), 24],
                        sym("rep_len"),
                        sym("deadline")
                    ]
                ]
            ],
            vec![sym("sys-void"), sym("close"), sym("p1_rd")],
            vec![
                sym("if"),
                vec![sym("=="), sym("rrc2"), -2],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("kill"), sym("pid"), 9],
                    vec![sym("call-void"), "rt_w2s_iso_wait_reap", sym("pid")],
                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_timeout"]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("rrc2"), 0],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                    vec![sym("tailcall"), "rt_w2s_iso_reap_err", sym("pid")]
                ]
            ]
        ],
        vec![sym("sys-void"), sym("kill"), sym("pid"), 9],
        vec![sym("call-void"), "rt_w2s_iso_wait_reap", sym("pid")],
        vec![
            sym("let*"),
            vec![
                vec![sym("bgt"), sym("ptr"), vec![sym("alloca"), 24]],
                vec![sym("nb0"), sym("i64"), vec![sym("shr"), sym("mb"), 3]],
                vec![
                    sym("nb1"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("nb0"), 512],
                        512,
                        vec![sym("if"), vec![sym(">"), sym("nb0"), 262144], 262144, sym("nb0")]
                    ]
                ],
                vec![sym("mb0"), sym("i64"), vec![sym("shr"), sym("mb"), 8]],
                vec![
                    sym("mb1"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("mb0"), 64],
                        64,
                        vec![sym("if"), vec![sym(">"), sym("mb0"), 65536], 65536, sym("mb0")]
                    ]
                ],
                vec![sym("rbuf"), sym("i64"), vec![sym("+"), sym("ipc_buf"), 24]],
                vec![sym("rend"), sym("i64"), vec![sym("+"), sym("rbuf"), sym("rep_len")]]
            ],
            vec![sym("store"), sym("i64"), sym("bgt"), 0, 1024],
            vec![sym("store"), sym("i64"), sym("bgt"), 8, sym("nb1")],
            vec![sym("store"), sym("i64"), sym("bgt"), 16, sym("mb1")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("call"),
                        "rt_w2p_validate_wire",
                        sym("rbuf"),
                        sym("rend"),
                        0,
                        vec![sym("ptr->i64"), sym("bgt")]
                    ],
                    sym("rend")
                ],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_inv_rep"]]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                vec![sym("ok_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]],
                0,
                sym("ipc_buf")
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 4198400],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rep"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_w2s_iso_decode_from",
                            vec![sym("+"), sym("ipc_buf"), 24],
                            sym("rep_len"),
                            sym("ok_i")
                        ]
                    ],
                    vec![sym("ok"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ok_i")], 0]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ok"), 0],
                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_inv_rep"]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("rep")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                        vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_mal_rep"]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("rw"), 5]]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("rp"), 0], 248], 104],
                                vec![sym("!="), vec![sym("load"), sym("i64"), sym("rp"), 8], 2]
                            ],
                            vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_mal_rep"]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tag_v"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 16]],
                                vec![
                                    sym("ok_sym"),
                                    sym("val"),
                                    vec![
                                        sym("call"),
                                        "rt_intern_buf",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_ok"]], 2], 16],
                                        2
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("val->i64"), sym("tag_v")], vec![sym("val->i64"), sym("ok_sym")]],
                                vec![sym("ret"), sym("rep")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("rp2"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rep")], 5]]
                                    ],
                                    vec![sym("tag2"), sym("val"), vec![sym("load"), sym("val"), sym("rp2"), 16]],
                                    vec![
                                        sym("err_sym"),
                                        sym("val"),
                                        vec![
                                            sym("call"),
                                            "rt_intern_buf",
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_err"]], 2], 16],
                                            3
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("val->i64"), sym("tag2")], vec![sym("val->i64"), sym("err_sym")]],
                                    vec![sym("ret"), sym("rep")]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_mal_rep"]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Parent coordinator block (let ((deadline ...)) ...) assembled from the I/O prelude and
/// the reply decode tail. Byte-identical to the pre-split single-let form.
// local
fn xa_air_rt_w2s_iso_jit_sb_parent() -> Val {
    append(
        vec![
            sym("let"),
            vec![
                vec![
                    sym("deadline"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("call"), "rt_w2s_iso_now_ms"], sym("tmo_ms")]
                ]
            ]
        ],
        xa_air_rt_w2s_iso_jit_sb_parent_io(),
        vec![xa_air_rt_w2s_iso_jit_sb_parent_decode()]
    )
}

/// Part 04 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_b_xa_jit_sandbox_isolated.
/// Assembled via list/cons/append over 4 same-shard helpers (child branch, parent I/O prelude, parent
/// decode tail, and the parent (let ((deadline ...)) ...) wrapper); the emitted (routine ...) s-expression
/// is byte-identical to the pre-split form so wire/seccomp semantics and syscall numbers are preserved.
// local
fn xa_air_rt_w2s_iso_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_xa_jit_sandbox_isolated",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("sb"), 2], vec![sym("=="), sym("sb"), 1]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_sb_cap_err"], vec![sym("ret"), vec![None]]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("argc"), 6], vec![sym("!="), sym("argc"), 7]],
                vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_arity"]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                    vec![
                        sym("forms"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0, 8, 0]
                    ],
                    vec![
                        sym("fn_name"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 1, 8, 0]
                    ],
                    vec![
                        sym("fn_args"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 2, 8, 0]
                    ],
                    vec![
                        sym("caps"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 3, 8, 0]
                    ],
                    vec![
                        sym("mem_v"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 4, 8, 0]
                    ],
                    vec![
                        sym("steps_v"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 5, 8, 0]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("forms")]],
                        vec![sym("ftg"), sym("i64"), vec![sym("and"), sym("fw"), 7]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("fw"), 7], vec![sym("!="), sym("ftg"), 1]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("ftg"), 2],
                                vec![
                                    sym("u>"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("fw"), 2]], 8],
                                    1048576
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_forms"]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("fnw"), sym("i64"), vec![sym("val->i64"), sym("fn_name")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("fnw"), 7], 2],
                        vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_fn"]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("fno"), sym("i64"), vec![sym("-"), sym("fnw"), 2]],
                            vec![sym("fnlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fno")], 8]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("fnlen"), 1], vec![sym(">"), sym("fnlen"), 255]],
                            vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_fn"]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("fnlen")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("fno"), 16]], sym("i")]
                                    ],
                                    0
                                ],
                                vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_fn"]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("aw"), sym("i64"), vec![sym("val->i64"), sym("fn_args")]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("aw"), 7], vec![sym("!="), vec![sym("and"), sym("aw"), 7], 1]],
                        vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_args"]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("caps")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cw"), 7],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("cw"), 7], 2],
                                vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_caps"]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("co"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 2]]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("load"), sym("i64"), sym("co"), 8], 4],
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("co"), 16]],
                                            1701736302
                                        ]
                                    ],
                                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_caps"]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("mem_v")]],
                        vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("steps_v")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
                            vec![sym("!="), vec![sym("and"), sym("sw"), 7], 0]
                        ],
                        vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_limits"]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("mb"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
                            vec![sym("ms"), sym("i64"), vec![sym("sar"), sym("sw"), 3]],
                            vec![sym("tmo_ms"), sym("i64"), 5000]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("mb"), 1],
                                vec![sym(">"), sym("mb"), 67108864],
                                vec![sym("<"), sym("ms"), 1],
                                vec![sym(">"), sym("ms"), 1000000000]
                            ],
                            vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_limits"]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("argc"), 7],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("tw"),
                                        sym("i64"),
                                        vec![sym("val->i64"), vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 6, 8, 0]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0],
                                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_limits"]]
                                ],
                                vec![sym("set!"), sym("tmo_ms"), vec![sym("sar"), sym("tw"), 3]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("tmo_ms"), 1], vec![sym(">"), sym("tmo_ms"), 60000]],
                                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_limits"]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("req_p"), sym("i64"), vec![sym("call"), "rt_alloc", 56]],
                                vec![sym("req_pp"), sym("ptr"), vec![sym("i64->ptr"), sym("req_p")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("req_pp"), 0, 14440],
                            vec![sym("store"), sym("i64"), sym("req_pp"), 8, 5],
                            vec![sym("storex"), sym("val"), sym("req_pp"), 0, 8, 16, sym("forms")],
                            vec![sym("storex"), sym("val"), sym("req_pp"), 1, 8, 16, sym("fn_name")],
                            vec![sym("storex"), sym("val"), sym("req_pp"), 2, 8, 16, sym("fn_args")],
                            vec![sym("storex"), sym("val"), sym("req_pp"), 3, 8, 16, sym("mem_v")],
                            vec![sym("storex"), sym("val"), sym("req_pp"), 4, 8, 16, sym("steps_v")],
                            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("fn_args")]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("req"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("req_p"), 5]]],
                                    vec![sym("ipc_buf"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4198400, 3, 34, -1, 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("ipc_buf"), 0], vec![sym("u>"), sym("ipc_buf"), -4096]],
                                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_enc"]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("enc_len"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w2s_iso_encode_into", sym("req"), vec![sym("+"), sym("ipc_buf"), 24], 4194304]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("enc_len"), 0], vec![sym("u>"), sym("enc_len"), 4194304]],
                                        vec![
                                            sym("progn"),
                                            vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                                            vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_enc"]]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("p0"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                            vec![sym("p1"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), vec![sym("sys"), sym("pipe2"), sym("p0"), 524288], 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                                                vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_pipe"]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), vec![sym("sys"), sym("pipe2"), sym("p1"), 524288], 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("sys-void"),
                                                    sym("close"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p0")], 0]]
                                                ],
                                                vec![
                                                    sym("sys-void"),
                                                    sym("close"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p0")], 4]]
                                                ],
                                                vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                                                vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_pipe"]]
                                            ]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("p0_rd"),
                                                    sym("i64"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p0")], 0]]
                                                ],
                                                vec![
                                                    sym("p0_wr"),
                                                    sym("i64"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p0")], 4]]
                                                ],
                                                vec![
                                                    sym("p1_rd"),
                                                    sym("i64"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 0]]
                                                ],
                                                vec![
                                                    sym("p1_wr"),
                                                    sym("i64"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 4]]
                                                ],
                                                vec![sym("pid"), sym("i64"), vec![sym("sys"), sym("clone"), 17, 0, 0, 0, 0]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("pid"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("sys-void"), sym("close"), sym("p0_rd")],
                                                    vec![sym("sys-void"), sym("close"), sym("p0_wr")],
                                                    vec![sym("sys-void"), sym("close"), sym("p1_rd")],
                                                    vec![sym("sys-void"), sym("close"), sym("p1_wr")],
                                                    vec![sym("sys-void"), sym("munmap"), sym("ipc_buf"), 4198400],
                                                    vec![sym("tailcall"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_fork"]]
                                                ]
                                            ],
                                            xa_air_rt_w2s_iso_jit_sb_child(),
                                            vec![sym("sys-void"), sym("close"), sym("p0_rd")],
                                            vec![sym("sys-void"), sym("close"), sym("p1_wr")],
                                            xa_air_rt_w2s_iso_jit_sb_parent()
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

/// Part 05 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_set_rlimit, iso_prctl.
// local
fn xa_air_rt_w2s_iso_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_iso_set_rlimit",
            vec![vec![sym("res"), sym("i64")], vec![sym("lim_in"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rl"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("rl_i"), sym("i64"), vec![sym("ptr->i64"), sym("rl")]],
                    vec![sym("lim"), sym("i64"), sym("lim_in")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("sys"), sym("prlimit64"), 0, sym("res"), 0, sym("rl_i")], 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("hmax"), sym("i64"), vec![sym("load"), sym("i64"), sym("rl"), 8]]],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("hmax"), sym("lim")],
                            vec![sym("set!"), sym("lim"), sym("hmax")]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("rl"), 0, sym("lim")],
                vec![sym("store"), sym("i64"), sym("rl"), 8, sym("lim")],
                vec![
                    sym("if"),
                    vec![sym("<"), vec![sym("sys"), sym("prlimit64"), 0, sym("res"), sym("rl_i"), 0], 0],
                    vec![sym("sys-void"), sym("exit_group"), 125]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_iso_prctl",
            vec![vec![sym("opt"), sym("i64")], vec![sym("a2"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("<"), vec![sym("sys"), sym("prctl"), sym("opt"), sym("a2"), 0, 0, 0], 0],
                vec![sym("sys-void"), sym("exit_group"), 124]
            ]
        ]
    ]
}

/// Part 06 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_sandbox_worker_main.
// local
fn xa_air_rt_w2s_iso_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_sandbox_worker_main",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noreturn")],
            vec![sym("call-void"), "rt_w2s_iso_set_rlimit", 4, 0],
            vec![sym("call-void"), "rt_w2s_iso_set_rlimit", 1, 0],
            vec![sym("call-void"), "rt_w2s_iso_set_rlimit", 6, 0],
            vec![sym("call-void"), "rt_w2s_iso_set_rlimit", 7, 4],
            vec![sym("call-void"), "rt_w2s_iso_set_rlimit", 0, 60],
            vec![sym("call-void"), "rt_w2s_iso_set_rlimit", 9, 536870912],
            vec![sym("call-void"), "rt_w2s_iso_prctl", 1, 9],
            vec![sym("call-void"), "rt_w2s_iso_prctl", 4, 0],
            vec![sym("call-void"), "rt_w2s_iso_prctl", 38, 1],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bpf_buf"), sym("ptr"), vec![sym("alloca"), 512]],
                    vec![
                        sym("n_insns"),
                        sym("i64"),
                        vec![sym("call"), "rt_build_seccomp_bpf", sym("bpf_buf"), vec![sym("arch-id")]]
                    ],
                    vec![sym("prog"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![sym("store"), sym("i16"), sym("prog"), 0, vec![sym("trunc"), sym("i16"), sym("n_insns")]],
                vec![sym("store"), sym("i64"), sym("prog"), 8, vec![sym("ptr->i64"), sym("bpf_buf")]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("sys"), sym("seccomp"), 1, 0, vec![sym("ptr->i64"), sym("prog")]], 0],
                    vec![sym("sys-void"), sym("exit_group"), 123]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("ipc_buf"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4198400, 3, 34, -1, 0]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("ipc_buf"), 0], vec![sym("u>"), sym("ipc_buf"), -4096]],
                    vec![sym("sys-void"), sym("exit_group"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("call"), "rt_w2s_iso_read_exact", 0, vec![sym("+"), sym("ipc_buf"), 20], 4],
                        0
                    ],
                    vec![sym("sys-void"), sym("exit_group"), 1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("req_len"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ipc_buf"), 20]], 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("req_len"), 1], vec![sym("u>"), sym("req_len"), 4194304]],
                        vec![sym("sys-void"), sym("exit_group"), 1]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("call"), "rt_w2s_iso_read_exact", 0, vec![sym("+"), sym("ipc_buf"), 24], sym("req_len")],
                            0
                        ],
                        vec![sym("sys-void"), sym("exit_group"), 1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ok_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![
                                sym("req"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_w2s_iso_decode_from",
                                    vec![sym("+"), sym("ipc_buf"), 24],
                                    sym("req_len"),
                                    sym("ok_i")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ok_i")], 0], 0],
                            vec![sym("sys-void"), sym("exit_group"), 1]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("req")]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("rw"), 7], 5],
                                vec![sym("sys-void"), sym("exit_group"), 1]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("rw"), 5]]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("rp"), 0], 248], 104],
                                        vec![sym("!="), vec![sym("load"), sym("i64"), sym("rp"), 8], 5]
                                    ],
                                    vec![sym("sys-void"), sym("exit_group"), 1]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("forms"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 16]],
                                        vec![sym("fn_name"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 24]],
                                        vec![sym("fn_args"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 32]],
                                        vec![sym("mem_v"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 40]],
                                        vec![sym("mem_v_orig"), sym("val"), sym("mem_v")],
                                        vec![sym("steps_v"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 48]],
                                        vec![sym("rep"), sym("val"), vec![None]],
                                        vec![sym("parse_err"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("forms")], 7], 2],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("fo"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("forms")], 2]]
                                                ],
                                                vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("mem_v")]],
                                                vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("steps_v")]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("u>"), vec![sym("load"), sym("i64"), sym("fo"), 8], 1048576],
                                                    vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
                                                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 0]
                                                ],
                                                vec![sym("sys-void"), sym("exit_group"), 1]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("mb"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
                                                    vec![sym("ms"), sym("i64"), vec![sym("sar"), sym("sw"), 3]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("<"), sym("mb"), 1],
                                                        vec![sym(">"), sym("mb"), 67108864],
                                                        vec![sym("<"), sym("ms"), 1],
                                                        vec![sym(">"), sym("ms"), 1000000000]
                                                    ],
                                                    vec![sym("sys-void"), sym("exit_group"), 1]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("pav"), sym("ptr"), vec![sym("alloca"), 8]],
                                                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                                        vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                                                        vec![sym("cur_hl"), sym("i64"), vec![sym("hl-get")]]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                                                        0,
                                                        sym("cur_hp")
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]],
                                                        0,
                                                        sym("cur_hl")
                                                    ],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0, 0],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 424]], 0, 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("end_mb"), sym("i64"), vec![sym("+"), sym("cur_hp"), sym("mb")]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("u>="), sym("end_mb"), sym("cur_hp")],
                                                                vec![sym("u<"), sym("end_mb"), sym("cur_hl")]
                                                            ],
                                                            vec![sym("hl-set"), sym("end_mb")]
                                                        ]
                                                    ],
                                                    vec![sym("store"), sym("val"), sym("pav"), 0, sym("forms")],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("pres"),
                                                                sym("val"),
                                                                vec![
                                                                    sym("call-rt"),
                                                                    "rt_jit_invoke_tramp",
                                                                    vec![sym("sym-addr"), "rt_parse_lisp"],
                                                                    1,
                                                                    vec![sym("ptr->i64"), sym("pav")],
                                                                    2,
                                                                    sym("ms"),
                                                                    sym("mb"),
                                                                    0
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("orig_hl"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0]
                                                            ]
                                                        ],
                                                        vec![sym("if"), vec![sym("!="), sym("orig_hl"), 0], vec![sym("hl-set"), sym("orig_hl")]],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![
                                                                    sym("prp"),
                                                                    sym("ptr"),
                                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pres")], 5]]
                                                                ],
                                                                vec![sym("ptag"), sym("val"), vec![sym("load"), sym("val"), sym("prp"), 16]],
                                                                vec![sym("pval"), sym("val"), vec![sym("load"), sym("val"), sym("prp"), 24]],
                                                                vec![
                                                                    sym("ok_sym"),
                                                                    sym("val"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_intern_buf",
                                                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_ok"]], 2], 16],
                                                                        2
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), vec![sym("val->i64"), sym("ptag")], vec![sym("val->i64"), sym("ok_sym")]],
                                                                vec![
                                                                    sym("let*"),
                                                                    vec![
                                                                        vec![
                                                                            sym("rem_ms"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                                                                        ],
                                                                        vec![
                                                                            sym("rem_m"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                                                        ],
                                                                        vec![
                                                                            sym("sbhp"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                                                        ],
                                                                        vec![
                                                                            sym("oom_f"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 424]], 0]
                                                                        ],
                                                                        vec![sym("cur_hp2"), sym("i64"), vec![sym("hp-get")]],
                                                                        vec![
                                                                            sym("cur_used"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![sym("u>"), sym("cur_hp2"), sym("sbhp")],
                                                                                vec![sym("-"), sym("cur_hp2"), sym("sbhp")],
                                                                                0
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("rem_mb"),
                                                                            sym("i64"),
                                                                            vec![sym("if"), vec![sym("!="), sym("oom_f"), 0], 0, vec![sym("-"), sym("rem_m"), sym("cur_used")]]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("<="), sym("rem_mb"), 0],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![
                                                                                sym("set!"),
                                                                                sym("rep"),
                                                                                vec![sym("call"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_msg_sb_mem"]]
                                                                            ],
                                                                            vec![sym("set!"), sym("parse_err"), 1]
                                                                        ],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("<="), sym("rem_ms"), 0],
                                                                            vec![
                                                                                sym("progn"),
                                                                                vec![
                                                                                    sym("set!"),
                                                                                    sym("rep"),
                                                                                    vec![sym("call"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_msg_sb_fuel"]]
                                                                                ],
                                                                                vec![sym("set!"), sym("parse_err"), 1]
                                                                            ],
                                                                            vec![
                                                                                sym("progn"),
                                                                                vec![sym("set!"), sym("mem_v"), vec![sym("fix-word"), vec![sym("shl"), sym("rem_mb"), 3]]],
                                                                                vec![sym("set!"), sym("steps_v"), vec![sym("fix-word"), vec![sym("shl"), sym("rem_ms"), 3]]],
                                                                                vec![sym("set!"), sym("forms"), sym("pval")]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("set!"), sym("rep"), sym("pres")],
                                                                    vec![sym("set!"), sym("parse_err"), 1]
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
                                        vec![sym("=="), sym("parse_err"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("sba"), sym("ptr"), vec![sym("alloca"), 48]]],
                                            vec![sym("storex"), sym("val"), sym("sba"), 0, 8, 0, sym("forms")],
                                            vec![sym("storex"), sym("val"), sym("sba"), 1, 8, 0, sym("fn_name")],
                                            vec![sym("storex"), sym("val"), sym("sba"), 2, 8, 0, sym("fn_args")],
                                            vec![sym("storex"), sym("val"), sym("sba"), 3, 8, 0, vec![sym("data"), "rt_d_w2s_iso_none"]],
                                            vec![sym("storex"), sym("val"), sym("sba"), 4, 8, 0, sym("mem_v")],
                                            vec![sym("storex"), sym("val"), sym("sba"), 5, 8, 0, sym("steps_v")],
                                            vec![sym("set!"), sym("rep"), vec![sym("call"), "rt_w2s_sb_common", 6, sym("sba"), 0]]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("mw_o"), sym("i64"), vec![sym("val->i64"), sym("mem_v_orig")]],
                                            vec![
                                                sym("mb_o"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("and"), sym("mw_o"), 7], 0],
                                                    vec![sym("sar"), sym("mw_o"), 3],
                                                    4194304
                                                ]
                                            ],
                                            vec![
                                                sym("rep_cap"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<"), sym("mb_o"), 4096],
                                                    4096,
                                                    vec![sym("if"), vec![sym(">"), sym("mb_o"), 4194304], 4194304, sym("mb_o")]
                                                ]
                                            ],
                                            vec![
                                                sym("rep_len"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w2s_iso_encode_into",
                                                    sym("rep"),
                                                    vec![sym("+"), sym("ipc_buf"), 24],
                                                    sym("rep_cap")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("<="), sym("rep_len"), 0], vec![sym("u>"), sym("rep_len"), sym("rep_cap")]],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("er"),
                                                        sym("val"),
                                                        vec![sym("call"), "rt_w2s_iso_mk_err", vec![sym("data"), "rt_d_w2s_iso_rep_big"]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("set!"),
                                                    sym("rep_len"),
                                                    vec![sym("call"), "rt_w2s_iso_encode_into", sym("er"), vec![sym("+"), sym("ipc_buf"), 24], 4096]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("or"), vec![sym("<="), sym("rep_len"), 0], vec![sym("u>"), sym("rep_len"), 4096]],
                                                    vec![sym("sys-void"), sym("exit_group"), 1]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("ipc_buf"), 20]],
                                            0,
                                            vec![sym("trunc"), sym("i32"), sym("rep_len")]
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_w2s_iso_write_all_chk",
                                            1,
                                            vec![sym("+"), sym("ipc_buf"), 20],
                                            vec![sym("+"), sym("rep_len"), 4]
                                        ],
                                        vec![sym("sys-void"), sym("exit_group"), 0],
                                        vec![sym("ret")]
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

/// Returns Wave 2 Sandbox arch-aware seccomp-BPF filter builder, timed pipe IPC,
/// fork/exec xa-jit-sandbox-isolated, rlimit/prctl lockdown, and the worker main.
pub fn xa_air_rt_w2s_iso_routines() -> Val {
    xa_air_rt_w2s_concat(vec![
        xa_air_rt_w2s_iso_part_01(),
        xa_air_rt_w2s_iso_part_02(),
        xa_air_rt_w2s_iso_part_03(),
        xa_air_rt_w2s_iso_part_04(),
        xa_air_rt_w2s_iso_part_05(),
        xa_air_rt_w2s_iso_part_06()
    ])
}

/// Part 01 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_cstr_len .. rt_jit_lookup_sym.
// local
fn xa_air_rt_w2s_jit_helpers_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_cstr_len",
            vec![vec![sym("p"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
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
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_cstr_eq",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ca"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("a")], sym("i")]
                                ]
                            ],
                            vec![
                                sym("cb"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("b")], sym("i")]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("ca"), sym("cb")], vec![sym("ret"), 0]],
                        vec![sym("if"), vec![sym("=="), sym("ca"), 0], vec![sym("ret"), 1]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_str_has_nul",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                    vec![sym("i"), sym("i64"), 0]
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
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 16]], sym("i")]
                            ],
                            0
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_check_no_nul",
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
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_w2s_str_has_nul", sym("s")], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_str_from_buf",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
            vec![
                sym("let"),
                vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]]],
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
            "rt_w2s_str_from_cstr",
            vec![vec![sym("p"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_w2s_cstr_len", sym("p")]]],
                vec![sym("tailcall"), "rt_w2s_str_from_buf", sym("p"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_find_export",
            vec![vec![sym("tbl"), sym("i64")], vec![sym("name_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("ptr"), vec![sym("i64->ptr"), sym("tbl")]],
                    vec![sym("name_p"), sym("ptr"), vec![sym("i64->ptr"), sym("name_cstr")]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cur"), 0], 0],
                    vec![sym("ret"), vec![sym("i64->val"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("first"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("name_p"), 0]]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("nm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cur"), 0]]],
                            vec![sym("if"), vec![sym("=="), sym("nm"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                            vec![
                                sym("let"),
                                vec![vec![sym("nm_p"), sym("ptr"), vec![sym("i64->ptr"), sym("nm")]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        sym("first"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("nm_p"), 0]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("i"), sym("i64"), 1]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("first"), 0],
                                            vec![
                                                sym("ret"),
                                                vec![sym("i64->val"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("cur"), 8], 4]]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("=="), 1, 1],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("ch"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("nm_p"), sym("i")]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("!="),
                                                        sym("ch"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("name_p"), sym("i")]]
                                                    ],
                                                    vec![sym("break")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("ch"), 0],
                                                    vec![
                                                        sym("ret"),
                                                        vec![sym("i64->val"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("cur"), 8], 4]]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("cur"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("cur")], 24]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jit_cache_cells",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("+"),
                    vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_jit_cache"]], 2],
                    16
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_host_export_cached",
            vec![vec![sym("cell"), sym("i64")], vec![sym("name_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("call"), "rt_w2s_jit_cache_cells"], sym("cell")]
                    ],
                    vec![sym("c"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("c"), 0], vec![sym("ret"), vec![sym("i64->val"), sym("c")]]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("clo"),
                            sym("val"),
                            vec![sym("call"), "rt_find_export", vec![sym("sym-addr"), "xa_exports_table"], sym("name_cstr")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("val->i64"), sym("clo")], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("slot")],
                            0,
                            vec![sym("val->i64"), sym("clo")]
                        ]
                    ],
                    vec![sym("ret"), sym("clo")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_jit_lookup_sym",
            vec![vec![sym("symtab"), sym("i64")], vec![sym("name_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), sym("symtab")]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                        vec![sym("if"), vec![sym("=="), sym("nm"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_w2s_cstr_eq", sym("nm"), sym("name_cstr")], 0],
                            vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 16]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 02 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_build_jit_symalist .. rt_w2s_unpack_chunks.
// local
fn xa_air_rt_w2s_jit_helpers_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_build_jit_symalist",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_w2s_jit_cache_cells"]],
                            vec![sym("c"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("c"), 0], vec![sym("ret"), vec![sym("i64->val"), sym("c")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("tailcall"), "rt_w2s_symalist_heap"]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("p"), sym("i64"), vec![sym("call"), "rt_w2s_symalist_perm"]]],
                            vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("tailcall"), "rt_w2s_symalist_heap"]],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, 0, sym("p")],
                                vec![sym("if"), sym("ok"), vec![sym("ret"), vec![sym("i64->val"), sym("p")]]],
                                vec![sym("ret"), vec![sym("i64->val"), sym("old")]]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("tailcall"), "rt_w2s_symalist_heap"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_symalist_perm",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("sym-addr"), "rt_jit_symtab"]],
                    vec![sym("total"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w2s_cstr_len",
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u>"), vec![sym("-"), sym("n"), 1], 67108863], vec![sym("ret"), 0]],
                        vec![
                            sym("set!"),
                            sym("total"),
                            vec![sym("+"), sym("total"), vec![sym("+"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8], 48]]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 16]]
                ],
                vec![sym("if"), vec![sym("=="), sym("total"), 0], vec![sym("ret"), 7]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_perm_alloc_try", sym("total")]],
                        vec![sym("acc"), sym("i64"), 7]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), 0]],
                    vec![sym("set!"), sym("cur"), vec![sym("sym-addr"), "rt_jit_symtab"]],
                    vec![
                        sym("while"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![sym("n"), sym("i64"), vec![sym("call"), "rt_w2s_cstr_len", sym("nm")]],
                                vec![sym("sbytes"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8]],
                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                                vec![sym("pair"), sym("i64"), vec![sym("+"), sym("p"), sym("sbytes")]],
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("pair")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("sp"),
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("sbytes"), 8], 16]
                            ],
                            vec![sym("store"), sym("i64"), sym("sp"), 8, sym("n")],
                            vec![sym("store"), sym("i64"), sym("sp"), vec![sym("-"), sym("sbytes"), 8], 0],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                                vec![sym("i64->ptr"), sym("nm")],
                                sym("n")
                            ],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, vec![sym("or"), sym("p"), 2]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("pp"),
                                16,
                                vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8], 3]
                            ],
                            vec![sym("store"), sym("i64"), sym("pp"), 24, 6152],
                            vec![sym("store"), sym("i64"), sym("pp"), 32, vec![sym("or"), sym("pair"), 1]],
                            vec![sym("store"), sym("i64"), sym("pp"), 40, sym("acc")],
                            vec![sym("set!"), sym("acc"), vec![sym("or"), vec![sym("+"), sym("pair"), 24], 1]],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("pair"), 48]]
                        ],
                        vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 16]]
                    ],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_symalist_heap",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("acc"), sym("val"), vec![None]],
                    vec![sym("cur"), sym("i64"), vec![sym("sym-addr"), "rt_jit_symtab"]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("nm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                        vec![sym("if"), vec![sym("=="), sym("nm"), 0], vec![sym("ret"), sym("acc")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("addr"),
                                    sym("val"),
                                    vec![
                                        sym("fix-word"),
                                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8], 3]
                                    ]
                                ],
                                vec![sym("n"), sym("i64"), vec![sym("call"), "rt_w2s_cstr_len", sym("nm")]],
                                vec![sym("sbytes"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8]],
                                vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("next"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("hp"), sym("sbytes")], 48]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<="), vec![sym("-"), sym("n"), 1], 67108863],
                                    vec![sym("u<="), sym("next"), vec![sym("hl-get")]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]],
                                        vec![sym("pair"), sym("i64"), vec![sym("+"), sym("hp"), sym("sbytes")]],
                                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("pair")]]
                                    ],
                                    vec![sym("hp-set"), sym("next")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("sp"),
                                        0,
                                        vec![sym("or"), vec![sym("shl"), sym("sbytes"), 8], 16]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("sp"), 8, sym("n")],
                                    vec![sym("store"), sym("i64"), sym("sp"), vec![sym("-"), sym("sbytes"), 8], 0],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("hp"), 16]],
                                        vec![sym("i64->ptr"), sym("nm")],
                                        sym("n")
                                    ],
                                    vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                                    vec![sym("store"), sym("val"), sym("pp"), 8, vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]],
                                    vec![sym("store"), sym("val"), sym("pp"), 16, sym("addr")],
                                    vec![sym("store"), sym("i64"), sym("pp"), 24, 6152],
                                    vec![
                                        sym("store"),
                                        sym("val"),
                                        sym("pp"),
                                        32,
                                        vec![sym("i64->val"), vec![sym("or"), sym("pair"), 1]]
                                    ],
                                    vec![sym("store"), sym("val"), sym("pp"), 40, sym("acc")],
                                    vec![
                                        sym("set!"),
                                        sym("acc"),
                                        vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("pair"), 24], 1]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("s"), sym("val"), vec![sym("call"), "rt_w2s_str_from_buf", sym("nm"), sym("n")]],
                                        vec![sym("entry"), sym("val"), vec![sym("call"), "rt_b_cons", sym("s"), sym("addr")]]
                                    ],
                                    vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("entry"), sym("acc")]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 16]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_apply_list",
            vec![vec![sym("clo"), sym("val")], vec![sym("args"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("clo")], 7], 4],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("tailcall"), "rt_w1s_apply", sym("clo"), sym("args"), 0, 0, 0]
        ],
        vec![
            sym("routine"),
            "rt_w2s_unpack_chunks",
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
                        vec![
                            vec![
                                sym("el"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                        ],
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
                                            sym("let*"),
                                            vec![
                                                vec![sym("wide"), sym("i64"), vec![sym("and"), sym("cnt"), 4]],
                                                vec![sym("mid"), sym("i64"), vec![sym("and"), sym("cnt"), 2]],
                                                vec![sym("tail"), sym("i64"), vec![sym("+"), sym("wide"), sym("mid")]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("wide"), 0],
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("p")],
                                                    0,
                                                    vec![sym("trunc"), sym("i32"), sym("v")]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("mid"), 0],
                                                vec![
                                                    sym("store"),
                                                    sym("i16"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("wide")]],
                                                    0,
                                                    vec![sym("trunc"), sym("i16"), vec![sym("shr"), sym("v"), vec![sym("shl"), sym("wide"), 3]]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("cnt"), 1], 0],
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("tail")]],
                                                    0,
                                                    vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("v"), vec![sym("shl"), sym("tail"), 3]]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("cnt")]]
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
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("!="), sym("cur"), 7], vec![sym("!="), sym("p"), sym("dst_end")]],
                    vec![sym("ret"), -1]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 03 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_install_jit, rt_w2s_jit_mmap, rt_w2s_now_ns.
// local
fn xa_air_rt_w2s_jit_helpers_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_install_jit",
            vec![vec![sym("base"), sym("i64")], vec![sym("pkg"), sym("val")]],
            sym("->"),
            vec![sym("i64"), sym("i64"), sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("pkg")]],
                    vec![sym("fields"), sym("ptr"), vec![sym("alloca"), 48]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 6],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("cur"), 7], 1], vec![sym("ret"), 0, 0, 0, 0]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cell"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]]],
                            vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("cell"), 8]]
                        ],
                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("w"), 7], 0], vec![sym("ret"), 0, 0, 0, 0]],
                        vec![sym("storex"), sym("i64"), sym("fields"), sym("i"), 8, 0, vec![sym("sar"), sym("w"), 3]],
                        vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), sym("cell"), 16]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("cur"), 7], 1],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16],
                            7
                        ]
                    ],
                    vec![sym("ret"), 0, 0, 0, 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("total"), sym("i64"), vec![sym("load"), sym("i64"), sym("fields"), 0]],
                        vec![sym("code"), sym("i64"), vec![sym("load"), sym("i64"), sym("fields"), 8]],
                        vec![sym("entry"), sym("i64"), vec![sym("load"), sym("i64"), sym("fields"), 16]],
                        vec![sym("exports"), sym("i64"), vec![sym("load"), sym("i64"), sym("fields"), 24]],
                        vec![sym("roots_lo"), sym("i64"), vec![sym("load"), sym("i64"), sym("fields"), 32]],
                        vec![sym("roots_hi"), sym("i64"), vec![sym("load"), sym("i64"), sym("fields"), 40]],
                        vec![
                            sym("align_mask"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 65535, 4095]
                        ],
                        vec![sym("data_lo"), sym("i64"), vec![sym("+"), sym("base"), sym("code")]],
                        vec![sym("end"), sym("i64"), vec![sym("+"), sym("base"), sym("total")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<="), sym("code"), 0],
                            vec![sym("u>"), sym("code"), 33488896],
                            vec![sym("u>"), sym("total"), 33554344],
                            vec![sym("u>"), sym("code"), sym("total")],
                            vec![sym("!="), vec![sym("and"), sym("code"), sym("align_mask")], 0],
                            vec![sym("u>="), vec![sym("-"), sym("entry"), sym("base")], sym("code")],
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("arch-id")], 1],
                                vec![sym("!="), vec![sym("and"), sym("entry"), 3], 0]
                            ],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("exports"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym("u<"), sym("exports"), sym("data_lo")],
                                    vec![sym("u>"), sym("exports"), sym("end")],
                                    vec![sym("u<"), vec![sym("-"), sym("end"), sym("exports")], 24],
                                    vec![sym("!="), vec![sym("and"), sym("exports"), 7], 0]
                                ]
                            ],
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("!="), sym("roots_lo"), 0], vec![sym("!="), sym("roots_hi"), 0]],
                                vec![
                                    sym("or"),
                                    vec![sym("u<"), sym("roots_lo"), sym("data_lo")],
                                    vec![sym("u>"), sym("roots_lo"), sym("roots_hi")],
                                    vec![sym("u>"), sym("roots_hi"), sym("end")],
                                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("roots_lo"), sym("roots_hi")], 7], 0]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0, 0, 0, 0]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("darwin"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("mj"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("base")], 33554344]
                                    ],
                                    vec![
                                        sym("chunks"),
                                        sym("val"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("mj"), 0], vec![sym("u<"), sym("code"), 33488896]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("sys"),
                                                sym("mmap"),
                                                vec![sym("+"), sym("base"), sym("code")],
                                                vec![sym("-"), 33488896, sym("code")],
                                                3,
                                                50,
                                                -1,
                                                0
                                            ],
                                            vec![sym("+"), sym("base"), sym("code")]
                                        ],
                                        vec![sym("ret"), 0, 0, 0, 0]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_pal_jit_write_protect", 1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("urc"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w2s_unpack_chunks", sym("base"), sym("chunks"), sym("end")]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_pal_jit_write_protect", 0],
                                    vec![sym("if"), vec![sym("!="), sym("urc"), 0], vec![sym("ret"), 0, 0, 0, 0]]
                                ],
                                vec![sym("call-void"), "rt_pal_jit_icache_invalidate", sym("base"), sym("code")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mj"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), vec![sym("sys"), sym("mprotect"), sym("base"), sym("code"), 5], 0],
                                        vec![sym("ret"), 0, 0, 0, 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("base")], 33554344, sym("total")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("chunks"),
                                        sym("val"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("call"), "rt_w2s_unpack_chunks", sym("base"), sym("chunks"), sym("end")],
                                        0
                                    ],
                                    vec![sym("ret"), 0, 0, 0, 0]
                                ]
                            ],
                            vec![sym("icache-flush"), sym("base"), sym("code")],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("mprotect"), sym("base"), sym("code"), 5], 0],
                                vec![sym("ret"), 0, 0, 0, 0]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("base")], 33554408, sym("roots_lo")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("base")], 33554416, sym("roots_hi")],
                    vec![sym("ret"), sym("entry"), sym("exports"), sym("roots_lo"), sym("roots_hi")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jit_mmap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let"),
                        vec![vec![sym("mj"), sym("i64"), vec![sym("call"), "rt_pal_jit_alloc", 33554432]]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("mj"), 0], vec![sym("u<="), sym("mj"), -4096]],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("sys"), sym("mmap"), vec![sym("+"), sym("mj"), 33488896], 65536, 3, 50, -1, 0],
                                        vec![sym("+"), sym("mj"), 33488896]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mj")], 33554344, 1],
                                        vec![sym("ret"), sym("mj")]
                                    ]
                                ],
                                vec![sym("sys-void"), sym("munmap"), sym("mj"), 33554432]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("arch-id")], 0],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 33554432, 3, 98, -1, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">"), sym("m"), 0], vec![sym("u<="), sym("m"), -4096]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<="), sym("m"), 1515870975],
                                vec![sym("u>"), vec![sym("+"), sym("m"), 33554432], 1515870720]
                            ],
                            vec![sym("sys-void"), sym("munmap"), sym("m"), 33554432],
                            vec![sym("ret"), sym("m")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("m2"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 33554432, 3, 34, -1, 0]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m2"), 0], vec![sym("u>"), sym("m2"), -4096]],
                    vec![sym("ret"), -1]
                ],
                vec![sym("ret"), sym("m2")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_now_ns",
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
                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 0]],
                        vec![sym("nsec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 8]]
                    ],
                    vec![sym("ret"), vec![sym("+"), vec![sym("*"), sym("sec"), 1000000000], sym("nsec")]]
                ]
            ]
        ]
    ]
}

/// Returns Wave 2 Sandbox JIT export/symbol-table lookup, NUL-safe string builders,
/// code-chunk unpacking, W^X mmap helpers, and monotonic timestamp utilities.
pub fn xa_air_rt_w2s_jit_helpers() -> Val {
    xa_air_rt_w2s_concat(vec![
        xa_air_rt_w2s_jit_helpers_part_01(),
        xa_air_rt_w2s_jit_helpers_part_02(),
        xa_air_rt_w2s_jit_helpers_part_03()
    ])
}

/// Part 01 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_acquire, jit_release, freeze_chain_roots/gc, cli_freeze.
// local
fn xa_air_rt_w2s_pool_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_jit_acquire",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cells"), sym("i64"), vec![sym("call"), "rt_w2s_jit_cache_cells"]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("sp"),
                                        sym("i64"),
                                        vec![sym("+"), sym("cells"), vec![sym("+"), 24, vec![sym("shl"), sym("i"), 3]]]
                                    ],
                                    vec![sym("r"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("r"), 0],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, sym("r"), 0],
                                        vec![sym("if"), sym("ok"), vec![sym("ret"), sym("r")]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("tailcall"), "rt_w2s_jit_mmap"]
                    ]
                ],
                vec![sym("portable"), vec![sym("tailcall"), "rt_w2s_jit_mmap"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jit_release",
            vec![vec![sym("base"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ext"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("base")], 33554344]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("ext"), 1048576],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("ext"), 0],
                                    vec![sym("<"), vec![sym("sys"), sym("mprotect"), sym("base"), sym("ext"), 3], 0]
                                ]
                            ],
                            vec![sym("progn"), vec![sym("sys-void"), sym("munmap"), sym("base"), 33554432], vec![sym("ret")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("ext"), 0],
                            vec![sym("memset"), vec![sym("i64->ptr"), sym("base")], 0, sym("ext")]
                        ],
                        vec![sym("memset"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), 33554344]], 0, 88],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cells"), sym("i64"), vec![sym("call"), "rt_w2s_jit_cache_cells"]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), 2],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![
                                        sym("cas"),
                                        sym("i64"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), sym("cells"), vec![sym("+"), 24, vec![sym("shl"), sym("i"), 3]]]
                                        ],
                                        0,
                                        0,
                                        sym("base")
                                    ],
                                    vec![sym("if"), sym("ok"), vec![sym("ret")]]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![sym("sys-void"), sym("munmap"), sym("base"), 33554432]
                    ]
                ],
                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("base"), 33554432]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_freeze_chain_roots",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("node"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 400]],
                            0
                        ]
                    ],
                    vec![sym("changed"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("node"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554408]], 0]
                            ],
                            vec![
                                sym("hi"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554416]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("cur"), sym("hi")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                        vec![sym("fv"), sym("i64"), vec![sym("call"), "rt_w1s_freeze_val", sym("v")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("fv"), sym("v")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("fv")],
                                            vec![sym("set!"), sym("changed"), 1]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 8]]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("node"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554424]], 0]
                    ]
                ],
                vec![sym("ret"), sym("changed")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_freeze_chain_gc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_w2s_freeze_enter"]],
                    vec![sym("gc"), sym("i64"), vec![sym("call"), "rt_w2s_freeze_chain_roots"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("gc"), 0],
                    vec![sym("progn"), vec![sym("tc-store"), sym("is-major"), 1], vec![sym("call-void"), "rt_gc_entry"]]
                ],
                vec![sym("call-void"), "rt_w2s_freeze_leave", sym("sb"), sym("gc")],
                vec![sym("ret"), sym("gc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_cli_freeze",
            vec![vec![sym("late"), sym("i64")]],
            sym("->"),
            None,
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("node"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 400]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("node"), 0], vec![sym("ret")]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554352]], 0],
                        2
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_w2s_freeze_enter"]],
                        vec![sym("moved"), sym("i64"), vec![sym("call"), "rt_w2s_freeze_chain_roots"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("moved"), 0], vec![sym("!="), sym("late"), 0]],
                        vec![sym("progn"), vec![sym("tc-store"), sym("is-major"), 1], vec![sym("call-void"), "rt_gc_entry"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("moved"), 0], vec![sym("=="), sym("late"), 0]],
                        vec![sym("call-void"), "rt_w1s_fwd_all_roots"]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w2s_freeze_leave",
                        sym("sb"),
                        vec![sym("if"), vec![sym("=="), sym("late"), 0], 0, sym("moved")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 02 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_init_freeze, freeze_enter, freeze_leave.
// local
fn xa_air_rt_w2s_pool_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_jit_init_freeze",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w2s_cli_freeze", 0]
        ],
        vec![
            sym("routine"),
            "rt_w2s_freeze_enter",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]],
                vec![sym("if"), vec![sym("=="), sym("sb"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("slim"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("slim"), 0],
                            vec![sym("u<="), vec![sym("-"), vec![sym("fp-get")], 16384], sym("slim")]
                        ],
                        vec![sym("call-void"), "rt_sb_stack_err"]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tc_p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]]],
                            vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("sbhp"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 408]],
                            vec![
                                sym("used"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                                    vec![sym("-"), sym("cur_hp"), sym("sbhp")],
                                    0
                                ]
                            ],
                            vec![sym("mlft"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 336]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("tc_p"),
                            336,
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("used"), sym("mlft")],
                                0,
                                vec![sym("-"), sym("mlft"), sym("used")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("tc_p"), 408, sym("cur_hp")],
                        vec![sym("store"), sym("i64"), sym("tc_p"), 416, sym("cur_hp")]
                    ]
                ],
                vec![sym("tc-store"), sym("sandbox"), 0],
                vec![sym("ret"), sym("sb")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_freeze_leave",
            vec![vec![sym("sb"), sym("i64")], vec![sym("gc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("sb"), 0], vec![sym("ret")]],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("=="), sym("sb"), 2], vec![sym("!="), sym("gc"), 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc_p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]]],
                        vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("cur_hl"), sym("i64"), vec![sym("hl-get")]],
                        vec![sym("mlft"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 336]]
                    ],
                    vec![sym("store"), sym("i64"), sym("tc_p"), 368, sym("cur_hl")],
                    vec![sym("store"), sym("i64"), sym("tc_p"), 408, sym("cur_hp")],
                    vec![sym("store"), sym("i64"), sym("tc_p"), 416, sym("cur_hp")],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("mlft"), vec![sym("-"), sym("cur_hl"), sym("cur_hp")]],
                        vec![sym("hl-set"), vec![sym("+"), sym("cur_hp"), sym("mlft")]]
                    ]
                ]
            ],
            vec![sym("tc-store"), sym("sandbox"), sym("sb")]
        ]
    ]
}

/// Returns the Wave 2 Sandbox region cache (rt_w2s_jit_acquire / rt_w2s_jit_release) and the
/// JIT-unit constant freeze hooks (rt_w2s_freeze_chain_roots, rt_w2s_freeze_chain_gc, rt_w2s_cli_freeze, rt_w2s_jit_init_freeze).
pub fn xa_air_rt_w2s_pool_routines() -> Val {
    xa_air_rt_w2s_concat(vec![xa_air_rt_w2s_pool_part_01(), xa_air_rt_w2s_pool_part_02()])
}

/// Returns the soft main-nursery huge-page routines: the soft young space of a program that stays small keeps 4 KiB
/// pages instead of faulting a partly used 2 MiB page past the hinted boundary of the main nursery reservation.
pub fn xa_air_rt_w2s_nursery_thp_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_nursery_soft_init",
            vec![vec![sym("base"), sym("i64")], vec![sym("nb"), sym("i64")], vec![sym("nsz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("e"),
                        sym("i64"),
                        vec![sym("+"), sym("nb"), vec![sym("call"), "rt_w1s_nursery_soft0", sym("nsz")]]
                    ],
                    vec![sym("thp"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("base"), 4194303], -2097152]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<="), sym("e"), sym("thp")],
                        vec![sym("u>="), sym("e"), vec![sym("+"), sym("nb"), sym("nsz")]]
                    ],
                    vec![sym("ret"), sym("e")]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("thp"), vec![sym("+"), sym("nb"), 65536]],
                    vec![sym("ret"), sym("thp")]
                ],
                vec![
                    sym("call-void"),
                    "rt_w2s_thp_advise",
                    vec![sym("and"), vec![sym("+"), sym("nb"), 2097151], -2097152],
                    vec![sym("and"), vec![sym("+"), sym("e"), 2097151], -2097152],
                    15
                ],
                vec![sym("ret"), sym("e")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_thp_advise",
            vec![vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")], vec![sym("advice"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("let"),
                        vec![vec![sym("tcb"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<"), sym("lo"), sym("hi")],
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 122888]], 0],
                                    0
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcb"), 123000]], 0],
                                    0
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("sys-void"),
                                sym("madvise"),
                                sym("lo"),
                                vec![sym("-"), sym("hi"), sym("lo")],
                                sym("advice")
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Returns the static quote image prefault routines that a program's `xa-qs-prefault-ir` / `xa_qs_chk` stubs call.
pub fn xa_air_rt_w2s_qs_prefault_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_qs_prefault",
            vec![vec![sym("pf"), sym("i64")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                        0
                    ],
                    vec![
                        sym("!="),
                        vec![sym("call"), "rt_w1s_env_flag1", vec![sym("data"), "rt_d_w1s_env_noprefault"], 18],
                        0
                    ]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 176]],
                0,
                1
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("rb"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]],
                            0
                        ]
                    ],
                    vec![
                        sym("re"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_end"]], 0]
                    ],
                    vec![sym("start"), sym("i64"), vec![sym("+"), sym("rb"), 524288]],
                    vec![
                        sym("e0"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![
                                sym("+"),
                                sym("rb"),
                                vec![sym("call"), "rt_w1s_nursery_soft0", vec![sym("tc-load"), sym("nursery-size")]]
                            ],
                            1048576
                        ]
                    ],
                    vec![
                        sym("e1"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("u<"), sym("e0"), sym("re")], sym("e0"), sym("re")]
                    ],
                    vec![
                        sym("end"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("+"), sym("start"), 67108864], sym("e1")],
                            vec![sym("+"), sym("start"), 67108864],
                            sym("e1")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("rb"), 0],
                        vec![sym("u<"), sym("start"), sym("end")],
                        vec![sym("=="), vec![sym("call"), "rt_w1s_init_code_span"], 0]
                    ],
                    vec![sym("call-void"), "rt_w1s_helper_spawn", 1, sym("start"), sym("end")]
                ]
            ],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("pf")], 0, 1],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_w1s_compile_run_p"], 0],
                vec![sym("call-void"), "rt_w2s_qs_pf_kick", sym("pf"), sym("lo"), sym("hi")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_qs_pf_kick",
            vec![vec![sym("pf"), sym("i64")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("pf")], 0], 1],
                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                    vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("pf")], 0, 1, 2],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("old"), 1],
                        vec![sym("call-void"), "rt_w1s_helper_spawn", 1, sym("lo"), sym("hi")]
                    ]
                ]
            ],
            vec![sym("ret")]
        ]
    ]
}

/// Public export concatenating all Wave 2 Sandbox Alien-S v2 routine groups for AIR runtime assembly.
/// Groups guard, jev, and sb live in xa_air_rt_w2_sb_iso.aln; the rest live here.
pub fn xa_air_rt_w2s_routines() -> Val {
    xa_air_rt_w2s_concat_rev(reverse(
        vec![
            xa_air_rt_w2s_guard_routines(),
            xa_air_rt_w2s_jit_helpers(),
            xa_air_rt_w2s_jev_routines(),
            xa_air_rt_w2s_sb_routines(),
            xa_air_rt_w2s_iso_codec_routines(),
            xa_air_rt_w2s_iso_routines(),
            xa_air_rt_w2s_pool_routines(),
            xa_air_rt_w2s_nursery_thp_routines(),
            xa_air_rt_w2s_qs_prefault_routines()
        ]
    ), None)
}

