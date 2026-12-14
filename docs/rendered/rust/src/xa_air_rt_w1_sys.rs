// [Alien pure view (rust) | 27 fns, 0 structs | 0 effectful]

/// Classifies an ASCII byte as S-expression whitespace (2), delimiter (1), or atom byte (0).
pub fn xa_air_rt_w1s_delim_code(b: Val) -> Val {
    if ((b == 32) || (b == 9) || (b == 10) || (b == 13)) {
        2
    } else if ((b == 40) || (b == 41) || (b == 59) || (b == 34) || (b == 39) || (b == 44) || (b == 96)) {
        1
    } else {
        0
    }
}

/// Builds the 256-byte parse-lisp delimiter classification LUT (rt_d_w1s_pl_delim) from 255 down to 0.
pub fn xa_air_rt_w1s_delim_bytes_rev(b: Val, acc: Val) -> Val {
    if (b < 0) {
        acc
    } else {
        xa_air_rt_w1s_delim_bytes_rev((b - 1), cons(xa_air_rt_w1s_delim_code(b), acc))
    }
}

/// Public export returning Wave 1 System static (data ...) forms: reader delimiter table,
/// parser/formatter keyword strings, and arena/apply/OS/exec error messages.
pub fn xa_air_rt_w1s_data() -> Val {
    cons(
        vec![sym("data"), "rt_d_w1s_pl_delim", "raw", xa_air_rt_w1s_delim_bytes_rev(255, None)],
        vec![
            vec![sym("data"), "rt_d_w1s_arena_depth", "string", "with-arena nesting depth exceeded"],
            vec![sym("data"), "rt_d_w1s_ap_pre", "string", "Arity mismatch: apply of "],
            vec![
                sym("data"),
                "rt_d_w1s_ap_post",
                "string",
                " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n"
            ],
            vec![sym("data"), "rt_d_w1s_io", "string", "File I/O error\n"],
            vec![sym("data"), "rt_d_w1s_sb_mmap", "string", "mmap-file not allowed in sandbox"],
            vec![sym("data"), "rt_d_w1s_mmf_notreg", "string", "mmap-file: not a regular file\n"],
            vec![sym("data"), "rt_d_w1s_rf_toolarge", "string", "read-file: input exceeds 67108864-byte limit"],
            vec![sym("data"), "rt_d_w1s_sb_mem", "string", "Sandbox memory limit exceeded"],
            vec![sym("data"), "rt_d_w1s_sexec_pre", "string", "sys-exec: cannot execute '"],
            vec![sym("data"), "rt_d_w1s_pspawn_pre", "string", "proc-spawn: cannot execute '"],
            vec![sym("data"), "rt_d_w1s_rl_toolarge", "string", "read-line exceeded 16 MiB limit\n"],
            vec![sym("data"), "rt_d_w1s_proc_handle", "string", "proc: invalid or closed handle\n"],
            vec![sym("data"), "rt_d_w1s_proc_full", "string", "proc-spawn: process table full\n"],
            vec![
                sym("data"),
                "rt_d_w1s_argv_big",
                "string",
                "sys-exec/proc-spawn: argv exceeds 1048576 entries\n"
            ],
            vec![
                sym("data"),
                "rt_d_w1s_argv_bytes",
                "string",
                "sys-exec/proc-spawn: argv exceeds 16777216 bytes\n"
            ],
            vec![
                sym("data"),
                "rt_d_w1s_sexec_post",
                "string",
                "' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)"
            ],
            vec![sym("data"), "rt_d_w1s_sexec_post2", "string", "'"],
            vec![sym("data"), "rt_d_w1s_usrbin", "string", "/usr/bin/"],
            vec![sym("data"), "rt_d_w1s_bin", "string", "/bin/"],
            vec![sym("data"), "rt_d_w1s_usrlocbin", "string", "/usr/local/bin/"],
            vec![sym("data"), "rt_d_w1s_quote", "string", "quote"],
            vec![sym("data"), "rt_d_w1s_qq", "string", "quasiquote"],
            vec![sym("data"), "rt_d_w1s_unq", "string", "unquote"],
            vec![sym("data"), "rt_d_w1s_unqs", "string", "unquote-splicing"],
            vec![sym("data"), "rt_d_w1s_dot", "string", "."],
            vec![sym("data"), "rt_d_w1s_veclit", "string", "__xa_vec_lit"],
            vec![sym("data"), "rt_d_w1s_pl_ubar", "string", "Unterminated |symbol|"],
            vec![sym("data"), "rt_d_w1s_pl_ustr", "string", "Unterminated string literal"],
            vec![sym("data"), "rt_d_w1s_pl_unexp", "string", "Unexpected ')'"],
            vec![sym("data"), "rt_d_w1s_pl_dang", "string", "Dangling quote before ')'"],
            vec![sym("data"), "rt_d_w1s_pl_uncl", "string", "Unclosed '(' or '#(' or dangling quote"],
            vec![
                sym("data"),
                "rt_d_w1s_pl_vdot",
                "string",
                "Dotted pair syntax not allowed inside vector literal"
            ],
            vec![sym("data"), "rt_d_w1s_cli_args", "string", "invalid --args: expected exactly one proper list"],
            vec![sym("data"), "rt_d_w1s_fp_sp8", "string", "        "],
            vec![sym("data"), "rt_d_w1s_fp_nl", "string", "\n"],
            vec![sym("data"), "rt_d_w1s_fp_nl2", "string", "\n\n"],
            vec![sym("data"), "rt_d_w1s_fp_defun_p", "string", "defun "],
            vec![sym("data"), "rt_d_w1s_fp_let_p", "string", "let ("],
            vec![sym("data"), "rt_d_w1s_fp_if_p", "string", "if "],
            vec![sym("data"), "rt_d_w1s_fp_while_p", "string", "while "],
            vec![sym("data"), "rt_d_w1s_fp_empty_p", "string", "()"],
            vec![sym("data"), "rt_d_w1s_defun_k", "string", "defun"],
            vec![sym("data"), "rt_d_w1s_let_k", "string", "let"],
            vec![sym("data"), "rt_d_w1s_if_k", "string", "if"],
            vec![sym("data"), "rt_d_w1s_list_k", "string", "list"],
            vec![sym("data"), "rt_d_w1s_catch_k", "string", "catch-return"],
            vec![sym("data"), "rt_d_w1s_while_k", "string", "while"],
            vec![sym("data"), "rt_d_w1s_progn_k", "string", "progn"],
            vec![sym("data"), "rt_d_w1s_and_k", "string", "and"],
            vec![sym("data"), "rt_d_w1s_or_k", "string", "or"],
            vec![sym("data"), "rt_d_w1s_turn_h1", "string", "===TURN "],
            vec![sym("data"), "rt_d_w1s_turn_h2", "string", "===\n"],
            vec![sym("data"), "rt_d_w1s_turn_e1", "string", "\n===END_TURN "],
            vec![sym("data"), "rt_d_w1s_ok_pfx", "string", "OK "],
            vec![sym("data"), "rt_d_w1s_bad_call", "string", "Unknown exported function"],
            vec![sym("data"), "rt_d_w1s_dmn_pfx", "string", "xa-daemon-prefix"],
            vec![sym("data"), "rt_d_w1s_dmn_comp", "string", "xa-daemon-compile"],
            vec![sym("data"), "rt_d_w1s_vcf_err", "string", "error: "],
            vec![sym("data"), "rt_d_w1s_vcf_unk", "string", "unknown option '"],
            vec![
                sym("data"),
                "rt_d_w1s_vcf_unk2",
                "string",
                "'\nusage: <program> [--call <fn>] [--args '(<arg> ...)'] [--gc-size <bytes>] [--bench <n>] [--gc-stats] [--profile] [-- <user args>]\n"
            ],
            vec![sym("data"), "rt_d_w1s_vcf_miss", "string", "missing value for '"],
            vec![sym("data"), "rt_d_w1s_vcf_miss2", "string", "'\n"],
            vec![sym("data"), "rt_d_w1s_vcf_inv", "string", "invalid value '"],
            vec![sym("data"), "rt_d_w1s_vcf_inv2", "string", "' for '"],
            vec![
                sym("data"),
                "rt_d_w1s_vcf_invgc",
                "string",
                "': expected a decimal integer from 0 to 4294967296 (sizes below 65536 use the 65536-byte minimum)\n"
            ],
            vec![
                sym("data"),
                "rt_d_w1s_vcf_invb",
                "string",
                "': expected a decimal integer from 0 to 4294967295\n"
            ],
            vec![
                sym("data"),
                "rt_d_w1s_vcf_invs",
                "string",
                "': expected a decimal integer from 0 to 1099511627776 (sizes below 65536 use the 65536-byte minimum)\n"
            ],
            vec![
                sym("data"),
                "rt_d_w1s_vcf_invint",
                "string",
                "': expected an optional sign followed by decimal digits (e.g. -42)\n"
            ],
            vec![sym("data"), "rt_d_w1s_fl_dd", "string", "--"],
            vec![sym("data"), "rt_d_w1s_fl_gcsz", "string", "--gc-size"],
            vec![sym("data"), "rt_d_w1s_fl_gcth", "string", "--gc-thresh"],
            vec![sym("data"), "rt_d_w1s_fl_s", "string", "-s"],
            vec![sym("data"), "rt_d_w1s_fl_bench", "string", "--bench"],
            vec![sym("data"), "rt_d_w1s_fl_intarg", "string", "--int-arg"],
            vec![sym("data"), "rt_d_w1s_fl_outelf", "string", "--out-elf"],
            vec![sym("data"), "rt_d_w1s_fl_outhex", "string", "--out-elf-hex"],
            vec![sym("data"), "rt_d_w1s_fl_call", "string", "--call"],
            vec![
                sym("data"),
                "rt_d_w1s_val_flags",
                "string",
                "--call --arg --args --file-arg --file-arg2 --aln-file-arg --aln-manifest --out --out-elf --out-elf-hex --jit-aln --repl-init --repl-step --repl-reply --turn-sep --script-file"
            ],
            vec![
                sym("data"),
                "rt_d_w1s_bool_flags",
                "string",
                "--raw --format-program --gc-stats --profile --profile-json --sandbox-worker --compile-daemon --no-typecheck --strict-types"
            ],
            vec![sym("data"), "rt_d_w1s_env_syncexit", "string", "ALIEN_SYNC_EXIT="],
            vec![sym("data"), "rt_d_w1s_env_noprefault", "string", "ALIEN_NO_PREFAULT="]
        ]
    )
}

/// Part 1 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 6 routines.
// local
fn xa_air_rt_w1s_hof_routines_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_alloc_clo",
            vec![
                vec![sym("fn_ptr"), sym("i64")],
                vec![sym("arity"), sym("i64")],
                vec![sym("nenv"), sym("i64")],
                vec![sym("self_val"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("nenv"), 67108859],
                vec![
                    sym("tailcall"),
                    "rt_w1s_alloc_clo_slow",
                    sym("fn_ptr"),
                    sym("arity"),
                    sym("nenv"),
                    sym("self_val")
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 40, vec![sym("shl"), sym("nenv"), 3]]],
                    vec![sym("p"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("p"), sym("totb")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("nxt"), sym("p")],
                        vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1s_alloc_clo_slow",
                        sym("fn_ptr"),
                        sym("arity"),
                        sym("nenv"),
                        sym("self_val")
                    ]
                ],
                vec![sym("hp-set"), sym("nxt")],
                vec![
                    sym("let"),
                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 32]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("fn_ptr")],
                    vec![sym("store"), sym("i64"), sym("pp"), 16, sym("arity")],
                    vec![sym("store"), sym("i64"), sym("pp"), 24, sym("nenv")],
                    vec![sym("store"), sym("val"), sym("pp"), 32, sym("self_val")],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("nenv")],
                            vec![sym("storex"), sym("val"), sym("pp"), sym("i"), 8, 40, vec![None]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 4]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_alloc_clo_slow",
            vec![
                vec![sym("fn_ptr"), sym("i64")],
                vec![sym("arity"), sym("i64")],
                vec![sym("nenv"), sym("i64")],
                vec![sym("self_val"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("nenv"), 0], vec![sym(">"), sym("nenv"), 67108864]],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 40, vec![sym("*"), sym("nenv"), 8]]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 32]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("fn_ptr")],
                vec![sym("store"), sym("i64"), sym("pp"), 16, sym("arity")],
                vec![sym("store"), sym("i64"), sym("pp"), 24, sym("nenv")],
                vec![sym("store"), sym("val"), sym("pp"), 32, sym("self_val")],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("nenv")],
                        vec![sym("storex"), sym("val"), sym("pp"), sym("i"), 8, 40, vec![None]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 4]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_err_arity_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_arity"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_b_funcall",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("argc"), 1], vec![sym("tailcall"), "rt_w1s_err_arity_val"]],
            vec![
                sym("let"),
                vec![vec![sym("clo"), sym("val"), vec![sym("load"), sym("val"), sym("argv"), 0]]],
                vec![
                    sym("tailcall"),
                    "rt_call_clo",
                    sym("clo"),
                    vec![sym("-"), sym("argc"), 1],
                    vec![sym("+"), vec![sym("ptr->i64"), sym("argv")], 8]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_apply",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("argc"), 2], vec![sym("tailcall"), "rt_w1s_err_arity_val"]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                    vec![sym("clo"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0]],
                    vec![
                        sym("tail"),
                        sym("val"),
                        vec![
                            sym("loadx"),
                            sym("val"),
                            vec![sym("i64->ptr"), sym("av")],
                            vec![sym("-"), sym("argc"), 1],
                            8,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1s_apply",
                    sym("clo"),
                    sym("tail"),
                    vec![sym("-"), sym("argc"), 2],
                    vec![sym("+"), sym("av"), 8],
                    1
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_large_apply_kind",
            vec![vec![sym("clo"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("clo")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("cw"), 7], 4],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("entry"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 4]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("entry"), vec![sym("sym-addr"), "rt_b_add"]],
                        vec![sym("ret"), 1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("entry"), vec![sym("sym-addr"), "rt_b_mul"]],
                        vec![sym("ret"), 2]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("entry"), vec![sym("sym-addr"), "rt_b_list"]],
                        vec![sym("ret"), 3]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("entry"), vec![sym("sym-addr"), "rt_b_vec"]],
                        vec![sym("ret"), 4]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("entry"), vec![sym("sym-addr"), "rt_b_append"]],
                        vec![sym("ret"), 5]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("entry"), vec![sym("sym-addr"), "rt_b_string_append"]],
                        vec![sym("ret"), 6]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nm"), sym("val"), vec![sym("call"), "rt_clo_name", sym("clo")]],
                            vec![
                                sym("m1"),
                                sym("val"),
                                vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_w1s_ap_pre"], sym("nm")]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_fatal_str",
                            vec![sym("call"), "rt_str_append2", sym("m1"), vec![sym("data"), "rt_d_w1s_ap_post"]]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_apply",
            vec![
                vec![sym("clo"), sym("val")],
                vec![sym("tail"), sym("val")],
                vec![sym("npfx"), sym("i64")],
                vec![sym("prefix"), sym("i64")],
                vec![sym("tick_p"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("clo")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("=="), vec![sym("and"), sym("cw"), 7], 4],
                        vec![sym("u<="), sym("npfx"), 16]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("arity"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 4]], 16]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("arity"), 0],
                                vec![sym("<="), sym("arity"), 16],
                                vec![sym("<="), sym("npfx"), sym("arity")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("buf_i"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69800]],
                                    vec![sym("buf"), sym("ptr"), vec![sym("i64->ptr"), sym("buf_i")]],
                                    vec![sym("i"), sym("i64"), 0],
                                    vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("tail")]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("npfx")],
                                    vec![
                                        sym("storex"),
                                        sym("val"),
                                        sym("buf"),
                                        sym("i"),
                                        8,
                                        0,
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                                        vec![sym("<"), sym("i"), sym("arity")]
                                    ],
                                    vec![
                                        sym("storex"),
                                        sym("i64"),
                                        sym("buf"),
                                        sym("i"),
                                        8,
                                        0,
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 7]
                                    ],
                                    vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 15]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("cur"), 7], vec![sym("=="), sym("i"), sym("arity")]],
                                    vec![sym("tailcall"), "rt_call_clo", sym("clo"), sym("arity"), sym("buf_i")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_w1s_apply_slow",
                sym("clo"),
                sym("tail"),
                sym("npfx"),
                sym("prefix"),
                sym("tick_p")
            ]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 5 routines.
// local
fn xa_air_rt_w1s_hof_routines_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_apply_slow",
            vec![
                vec![sym("clo"), sym("val")],
                vec![sym("tail"), sym("val")],
                vec![sym("npfx"), sym("i64")],
                vec![sym("prefix"), sym("i64")],
                vec![sym("tick_p"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cnt"), sym("i64"), sym("npfx")],
                    vec![sym("cur"), sym("val"), sym("tail")],
                    vec![sym("kind"), sym("i64"), 0],
                    vec![
                        sym("do_tick"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("tick_p"), 0],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("cnt"), 1030],
                    vec![sym("set!"), sym("kind"), vec![sym("call"), "rt_w1s_large_apply_kind", sym("clo")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("not"), sym("do_tick")], vec![sym("u<="), sym("cnt"), 1030]],
                    vec![
                        sym("let"),
                        vec![vec![sym("c"), sym("i64"), vec![sym("val->i64"), sym("cur")]]],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("c"), 7], 1],
                                vec![sym("<"), sym("cnt"), 1030]
                            ],
                            vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                            vec![sym("set!"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 15]]
                        ],
                        vec![sym("set!"), sym("cur"), vec![sym("i64->val"), sym("c")]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("if"), sym("do_tick"), vec![sym("call-void"), "rt_w1s_sb_tick"]],
                    vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cnt"), 1031],
                        vec![sym("set!"), sym("kind"), vec![sym("call"), "rt_w1s_large_apply_kind", sym("clo")]]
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
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_err_expects",
                            vec![sym("data"), "rt_d_ef_aplist"],
                            vec![sym("val->i64"), sym("cur")]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("cnt"), 33554432],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("clo")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("and"), sym("cw"), 7], 4],
                            vec![sym("<="), sym("cnt"), 16]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("arity"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 4]], 16]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("arity"), 0], vec![sym("=="), sym("arity"), sym("cnt")]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("buf_i"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69800]],
                                        vec![sym("buf"), sym("ptr"), vec![sym("i64->ptr"), sym("buf_i")]],
                                        vec![sym("i"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("i"), sym("npfx")],
                                        vec![
                                            sym("storex"),
                                            sym("val"),
                                            sym("buf"),
                                            sym("i"),
                                            8,
                                            0,
                                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("tail")],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("i"), sym("cnt")],
                                        vec![
                                            sym("storex"),
                                            sym("val"),
                                            sym("buf"),
                                            sym("i"),
                                            8,
                                            0,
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
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ],
                                    vec![sym("tailcall"), "rt_call_clo", sym("clo"), sym("cnt"), sym("buf_i")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("cnt"), 8]]],
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                        vec![sym("vec"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]],
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                            vec![sym("u<"), vec![sym("-"), sym("p"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]],
                                vec![sym("c"), sym("i64"), vec![sym("val->i64"), sym("tail")]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("npfx")],
                                vec![
                                    sym("storex"),
                                    sym("val"),
                                    sym("dst"),
                                    sym("i"),
                                    8,
                                    0,
                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("cnt")],
                                vec![
                                    sym("storex"),
                                    sym("i64"),
                                    sym("dst"),
                                    sym("i"),
                                    8,
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 7]
                                ],
                                vec![sym("set!"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 15]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("npfx")],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("+"), sym("p"), 16], vec![sym("*"), sym("i"), 8]],
                                    vec![
                                        sym("val->i64"),
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("set!"), sym("cur"), sym("tail")],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("cnt")],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("+"), sym("p"), 16], vec![sym("*"), sym("i"), 8]],
                                    vec![
                                        sym("val->i64"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                            8
                                        ]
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
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kind"), 1],
                        vec![sym("tailcall"), "rt_variadic_add", sym("vec"), sym("cnt"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kind"), 2],
                        vec![sym("tailcall"), "rt_variadic_mul", sym("vec"), sym("cnt"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kind"), 3],
                        vec![sym("tailcall"), "rt_variadic_list", sym("vec"), sym("cnt"), 0]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("kind"), 4], vec![sym("ret"), sym("vec")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kind"), 5],
                        vec![sym("tailcall"), "rt_variadic_append", sym("vec"), sym("cnt"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kind"), 6],
                        vec![sym("tailcall"), "rt_variadic_string_append", sym("vec"), sym("cnt"), 0]
                    ],
                    vec![sym("tailcall"), "rt_call_clo_vec", sym("clo"), sym("vec")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_apply_tp",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_b_apply", sym("argc"), sym("argv")]
        ],
        vec![
            sym("routine"),
            "rt_b_caar",
            vec![vec![sym("p"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("p")]]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 1],
                    vec![sym("tailcall"), "rt_b_car", sym("p")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("inner"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 8]
                        ],
                        vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("inner")]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("w2"), 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w2"), 7], 1],
                        vec![sym("tailcall"), "rt_b_car", sym("inner")]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w2"), 1]], 8]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_cadr",
            vec![vec![sym("p"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("p")]]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 1],
                    vec![sym("tailcall"), "rt_b_cdr", sym("p")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("inner"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 16]
                        ],
                        vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("inner")]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("w2"), 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w2"), 7], 1],
                        vec![sym("tailcall"), "rt_b_car", sym("inner")]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w2"), 1]], 8]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_cdar",
            vec![vec![sym("p"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("p")]]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 1],
                    vec![sym("tailcall"), "rt_b_car", sym("p")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("inner"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 8]
                        ],
                        vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("inner")]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("w2"), 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w2"), 7], 1],
                        vec![sym("tailcall"), "rt_b_cdr", sym("inner")]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w2"), 1]], 16]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 3 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 7 routines.
// local
fn xa_air_rt_w1s_hof_routines_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_cddr",
            vec![vec![sym("p"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("p")]]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 1],
                    vec![sym("tailcall"), "rt_b_cdr", sym("p")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("inner"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 16]
                        ],
                        vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("inner")]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("w2"), 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("w2"), 7], 1],
                        vec![sym("tailcall"), "rt_b_cdr", sym("inner")]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w2"), 1]], 16]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_member_slow",
            vec![vec![sym("x"), sym("val")], vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("lst")],
                    vec![sym("is_sb"), sym("b1"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("if"), sym("is_sb"), vec![sym("call-void"), "rt_w1s_sb_tick"]],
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
                            vec![sym("!="), vec![sym("call"), "rt_w1d_key_eq", sym("x"), sym("hd")], 0],
                            vec![sym("ret"), sym("cur")]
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
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_member",
            vec![vec![sym("x"), sym("val")], vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("xw"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("xw"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("tg"), 3],
                            vec![sym("and"), vec![sym("!="), sym("tg"), 0], vec![sym("!="), sym("tg"), 7]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1s_member_slow", sym("x"), sym("lst")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("lst")]]],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 7]],
                                sym("xw")
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), sym("cur")]]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_assoc_slow",
            vec![vec![sym("key"), sym("val")], vec![sym("alist"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("alist")],
                    vec![sym("is_sb"), sym("b1"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("if"), sym("is_sb"), vec![sym("call-void"), "rt_w1s_sb_tick"]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("entry"),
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
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("entry")], 7], 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ek"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("entry")], 1]],
                                            8
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("call"), "rt_w1d_key_eq", sym("key"), sym("ek")], 0],
                                    vec![sym("ret"), sym("entry")]
                                ]
                            ]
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
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_assoc",
            vec![vec![sym("key"), sym("val")], vec![sym("alist"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("kw"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("tg"), 3],
                            vec![sym("and"), vec![sym("!="), sym("tg"), 0], vec![sym("!="), sym("tg"), 7]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1s_assoc_slow", sym("key"), sym("alist")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("alist")]]],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ew"),
                                    sym("i64"),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 7]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("ew"), 1], 7], 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                        sym("kw")
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), sym("ew")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_rev_copy_slow",
            vec![vec![sym("lst"), sym("val")], vec![sym("acc_in"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("lst")],
                    vec![sym("acc"), sym("val"), sym("acc_in")],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_sandbox_tick"],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                            vec![sym("call-void"), "rt_sandbox_tick"],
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
                                    ],
                                    vec![
                                        sym("tl"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                            16
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("hd"), sym("acc")]],
                                vec![sym("set!"), sym("cur"), sym("tl")]
                            ]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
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
                            ],
                            vec![
                                sym("tl"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    16
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("hd"), sym("acc")]],
                        vec![sym("tailcall"), "rt_w1s_rev_copy", sym("tl"), sym("acc")]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_rev_copy",
            vec![vec![sym("lst"), sym("val")], vec![sym("acc_in"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_w1s_rev_copy_slow", sym("lst"), sym("acc_in")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("lst")]],
                    vec![sym("acc"), sym("i64"), vec![sym("val->i64"), sym("acc_in")]],
                    vec![sym("wp"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("lim"), sym("i64"), vec![sym("hl-get")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("lim"), 24],
                    vec![sym("tailcall"), "rt_w1s_rev_copy_slow", sym("lst"), sym("acc_in")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("slim"), sym("i64"), vec![sym("-"), sym("lim"), 24]]],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("wp"), sym("slim")],
                            vec![
                                sym("progn"),
                                vec![sym("hp-set"), sym("wp")],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1s_rev_copy_slow",
                                    vec![sym("i64->val"), sym("cur")],
                                    vec![sym("i64->val"), sym("acc")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 7]],
                                vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 15]],
                                vec![sym("wpp"), sym("ptr"), vec![sym("i64->ptr"), sym("wp")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                            vec![sym("store"), sym("i64"), sym("wpp"), 8, sym("hd")],
                            vec![sym("store"), sym("i64"), sym("wpp"), 16, sym("acc")],
                            vec![sym("set!"), sym("acc"), vec![sym("or"), sym("wp"), 1]],
                            vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 24]],
                            vec![sym("set!"), sym("cur"), sym("tl")]
                        ]
                    ],
                    vec![sym("hp-set"), sym("wp")],
                    vec![sym("ret"), vec![sym("i64->val"), sym("acc")]]
                ]
            ]
        ]
    ]
}

/// Part 4 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_hof_routines_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_fbip_reverse",
            vec![vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("c0"), sym("i64"), vec![sym("val->i64"), sym("lst")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("c0"), 1], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_b_reverse", sym("lst")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c1"),
                            sym("i64"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c0")], 15]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("c1"), 7], vec![sym("ret"), sym("lst")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                            vec![
                                sym("lo"),
                                sym("i64"),
                                vec![sym("select"), vec![sym("u<="), sym("ab"), sym("ns")], sym("ns"), sym("ab")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("lo"), sym("ne")],
                            vec![sym("tailcall"), "rt_w1s_rev_copy", sym("lst"), vec![None]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("lo1"), sym("i64"), vec![sym("+"), sym("lo"), 1]],
                                vec![sym("span"), sym("i64"), vec![sym("-"), sym("ne"), sym("lo")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), vec![sym("-"), sym("c0"), sym("lo1")], sym("span")],
                                vec![sym("tailcall"), "rt_w1s_rev_copy", sym("lst"), vec![None]]
                            ],
                            vec![sym("store"), sym("ptr"), vec![sym("i64->ptr"), sym("c0")], 15, vec![sym("i64->ptr"), 7]],
                            vec![
                                sym("let"),
                                vec![vec![sym("d1"), sym("i64"), vec![sym("-"), sym("c1"), sym("lo1")]]],
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("d1"), 7], 0], vec![sym("ret"), sym("lst")]],
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("d1"), sym("span")],
                                    vec![sym("tailcall"), "rt_w1s_rev_copy", vec![sym("i64->val"), sym("c1")], sym("lst")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c2"),
                                            sym("i64"),
                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c1")], 15]]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), sym("c1")],
                                        15,
                                        vec![sym("i64->ptr"), sym("c0")]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("c2"), 7], vec![sym("ret"), vec![sym("i64->val"), sym("c1")]]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("d2"), sym("i64"), vec![sym("-"), sym("c2"), sym("lo1")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("d2"), 7], 0],
                                            vec![sym("ret"), vec![sym("i64->val"), sym("c1")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>="), sym("d2"), sym("span")],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1s_rev_copy",
                                                vec![sym("i64->val"), sym("c2")],
                                                vec![sym("i64->val"), sym("c1")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("c3"), sym("ptr"), vec![sym("load"), sym("ptr"), vec![sym("i64->ptr"), sym("c2")], 15]]],
                                            vec![
                                                sym("store"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), sym("c2")],
                                                15,
                                                vec![sym("i64->ptr"), sym("c1")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("ptr->i64"), sym("c3")], 7],
                                                vec![sym("ret"), vec![sym("i64->val"), sym("c2")]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("cur"), sym("ptr"), sym("c3")],
                                                    vec![sym("acc"), sym("ptr"), vec![sym("i64->ptr"), sym("c2")]]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("=="), 1, 1],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("da"), sym("i64"), vec![sym("-"), vec![sym("ptr->i64"), sym("cur")], sym("lo1")]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), vec![sym("and"), sym("da"), 7], 0],
                                                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("ptr->i64"), sym("acc")]]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("u>="), sym("da"), sym("span")],
                                                            vec![
                                                                sym("tailcall"),
                                                                "rt_w1s_rev_copy",
                                                                vec![sym("i64->val"), vec![sym("ptr->i64"), sym("cur")]],
                                                                vec![sym("i64->val"), vec![sym("ptr->i64"), sym("acc")]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("ca"), sym("ptr"), vec![sym("load"), sym("ptr"), sym("cur"), 15]]],
                                                            vec![sym("store"), sym("ptr"), sym("cur"), 15, sym("acc")],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("db"), sym("i64"), vec![sym("-"), vec![sym("ptr->i64"), sym("ca")], sym("lo1")]]],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), vec![sym("and"), sym("db"), 7], 0],
                                                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("ptr->i64"), sym("cur")]]]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("u>="), sym("db"), sym("span")],
                                                                    vec![
                                                                        sym("tailcall"),
                                                                        "rt_w1s_rev_copy",
                                                                        vec![sym("i64->val"), vec![sym("ptr->i64"), sym("ca")]],
                                                                        vec![sym("i64->val"), vec![sym("ptr->i64"), sym("cur")]]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![vec![sym("cb"), sym("ptr"), vec![sym("load"), sym("ptr"), sym("ca"), 15]]],
                                                                    vec![sym("store"), sym("ptr"), sym("ca"), 15, sym("cur")],
                                                                    vec![sym("set!"), sym("acc"), sym("ca")],
                                                                    vec![sym("set!"), sym("cur"), sym("cb")]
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
        ],
        vec![
            sym("routine"),
            "rt_fbip_vec_set",
            vec![vec![sym("v"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                    vec![sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("wv"), 5]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0], 248],
                            104
                        ],
                        vec![sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                            vec![
                                sym("lo"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u>"), sym("ab"), sym("ns")], sym("ab"), sym("ns")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>="), sym("lo"), sym("ne")],
                                vec![sym("u>="), vec![sym("-"), sym("obj"), sym("lo")], vec![sym("-"), sym("ne"), sym("lo")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("ab"), 0],
                                        vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 0],
                                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3]
                                        ],
                                        vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                                        vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                                    ],
                                    vec![sym("tailcall"), "rt_w1s_fbip_vec_set_old", sym("v"), sym("idx"), sym("val_v")]
                                ],
                                vec![sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                                vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("i"), 0],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("obj")], sym("i"), 8, 16, sym("val_v")],
                            vec![sym("ret"), sym("v")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fbip_vec_set_old",
            vec![vec![sym("v"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("i"), 0],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("slot"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), sym("obj"), 16], vec![sym("shl"), sym("i"), 3]]
                            ],
                            vec![sym("ow"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]],
                            vec![sym("otg"), sym("i64"), vec![sym("and"), sym("ow"), 7]],
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<"), vec![sym("-"), sym("otg"), 1], 6],
                                vec![
                                    sym("u<"),
                                    vec![sym("-"), vec![sym("-"), sym("ow"), sym("otg")], sym("ns")],
                                    vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("slot")], 0, sym("val_v")],
                                vec![sym("ret"), sym("v")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_rem_slot", sym("slot"), vec![sym("val->i64"), sym("val_v")]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 5 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: compact `rt_apply_list_plain`.
// local
fn xa_air_rt_w1s_hof_routines_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_apply_list_plain",
            vec![vec![sym("clo"), sym("val")], vec![sym("args"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("clo")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("cw"), 7], 4],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cnt"), sym("i64"), 0], vec![sym("cur"), sym("val"), sym("args")]],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("cnt"), 1031],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("nm"), sym("val"), vec![sym("call"), "rt_clo_name", sym("clo")]],
                                    vec![
                                        sym("m1"),
                                        sym("val"),
                                        vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_w1s_ap_pre"], sym("nm")]
                                    ]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_fatal_str",
                                    vec![sym("call"), "rt_str_append2", sym("m1"), vec![sym("data"), "rt_d_w1s_ap_post"]]
                                ],
                                vec![sym("ret"), vec![None]]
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
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_err_expects",
                                vec![sym("data"), "rt_d_ef_aplist"],
                                vec![sym("val->i64"), sym("cur")]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("cnt"), 16],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("arity"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 4]], 16]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("arity"), 0], vec![sym("=="), sym("arity"), sym("cnt")]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("buf_i"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69800]],
                                        vec![sym("buf"), sym("ptr"), vec![sym("i64->ptr"), sym("buf_i")]],
                                        vec![sym("i"), sym("i64"), 0]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("args")],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("i"), sym("cnt")],
                                        vec![
                                            sym("storex"),
                                            sym("val"),
                                            sym("buf"),
                                            sym("i"),
                                            8,
                                            0,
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
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ],
                                    vec![sym("tailcall"), "rt_call_clo", sym("clo"), sym("cnt"), sym("buf_i")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("cnt"), 8]]],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                            vec![sym("vec"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]],
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![sym("u<"), vec![sym("-"), sym("p"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]],
                                    vec![sym("c"), sym("i64"), vec![sym("val->i64"), sym("args")]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("cnt")],
                                    vec![
                                        sym("storex"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("i"),
                                        8,
                                        0,
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 7]
                                    ],
                                    vec![sym("set!"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 15]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("cur"), sym("args")],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("cnt")],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("+"), sym("p"), 16], vec![sym("*"), sym("i"), 8]],
                                        vec![
                                            sym("val->i64"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                                8
                                            ]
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
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_call_clo_vec", sym("clo"), sym("vec")]
                    ]
                ]
            ]
        ]
    ]
}

/// Assembles the hof-routines Alien-S v2 routine bundle by appending its 5 decomposed parts.
pub fn xa_air_rt_w1s_hof_routines() -> Val {
    append(
        xa_air_rt_w1s_hof_routines_part_01(),
        xa_air_rt_w1s_hof_routines_part_02(),
        xa_air_rt_w1s_hof_routines_part_03(),
        xa_air_rt_w1s_hof_routines_part_04(),
        xa_air_rt_w1s_hof_routines_part_05()
    )
}

/// Part 1 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_proc_routines_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_proc_lock",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_proc_lock"]]]],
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
        ],
        vec![
            sym("routine"),
            "rt_w1s_proc_unlock",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_proc_lock"]],
                0,
                0
            ]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_proc_routines_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_proc_spawn",
            vec![vec![sym("argv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 16],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("argv")], 7], 1],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("av_stk"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 2064]]],
                    vec![sym("av_buf"), sym("i64"), vec![sym("call"), "rt_w1s_argv_build", sym("argv"), sym("av_stk")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("slot_idx"), sym("i64"), -1],
                        vec![sym("handle_i"), sym("i64"), 0],
                        vec![sym("tab"), sym("i64"), vec![sym("sym-addr"), "rt_proc_tab"]]
                    ],
                    vec![sym("call-void"), "rt_w1s_proc_lock"],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 64],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 5]]],
                                        0
                                    ],
                                    0
                                ],
                                vec![sym("progn"), vec![sym("set!"), sym("slot_idx"), sym("i")], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("slot_idx"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1s_proc_unlock"],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_full"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("gp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_proc_generation"]]],
                            vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), sym("gp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("gen"), 281474976710655],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_full"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![sym("set!"), sym("gen"), vec![sym("+"), sym("gen"), 1]],
                        vec![sym("store"), sym("i64"), sym("gp"), 0, sym("gen")],
                        vec![
                            sym("set!"),
                            sym("handle_i"),
                            vec![sym("or"), vec![sym("shl"), sym("gen"), 6], sym("slot_idx")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("slot_idx"), 5]]]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("sp"), 0, -1],
                            vec![sym("store"), sym("i64"), sym("sp"), 8, 0],
                            vec![sym("store"), sym("i64"), sym("sp"), 16, -1],
                            vec![sym("store"), sym("i64"), sym("sp"), 24, -1]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1s_proc_unlock"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p_in"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("p_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("r1"), sym("i64"), vec![sym("sys"), sym("pipe2"), sym("p_in"), 524288]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("r1"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_proc_lock"],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("slot_idx"), 5]]],
                                    0,
                                    0
                                ],
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![sym("call-void"), "rt_w1s_io_err"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("r2"), sym("i64"), vec![sym("sys"), sym("pipe2"), sym("p_out"), 524288]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("r2"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("sys-void"),
                                        sym("close"),
                                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p_in")], 0]]
                                    ],
                                    vec![
                                        sym("sys-void"),
                                        sym("close"),
                                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p_in")], 4]]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_proc_lock"],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("slot_idx"), 5]]],
                                        0,
                                        0
                                    ],
                                    vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("in_rd"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p_in")], 0]]
                                ],
                                vec![
                                    sym("in_wr"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p_in")], 4]]
                                ],
                                vec![
                                    sym("out_rd"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p_out")], 0]]
                                ],
                                vec![
                                    sym("out_wr"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p_out")], 4]]
                                ],
                                vec![sym("pid"), sym("i64"), vec![sym("sys"), sym("clone"), 17, 0, 0, 0, 0]]
                            ],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("darwin"),
                                    vec![
                                        sym("set!"),
                                        sym("pid"),
                                        vec![
                                            sym("call"),
                                            "rt_pal_spawn_exec_search",
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("av_buf")], 0],
                                            sym("av_buf"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0],
                                            sym("in_rd"),
                                            sym("out_wr"),
                                            -1
                                        ]
                                    ]
                                ],
                                vec![sym("portable")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("pid"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("close"), sym("in_rd")],
                                    vec![sym("sys-void"), sym("close"), sym("in_wr")],
                                    vec![sym("sys-void"), sym("close"), sym("out_rd")],
                                    vec![sym("sys-void"), sym("close"), sym("out_wr")],
                                    vec![sym("call-void"), "rt_w1s_proc_lock"],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("slot_idx"), 5]]],
                                        0,
                                        0
                                    ],
                                    vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("pid"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("cmd0"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("av_buf")], 0]
                                        ],
                                        vec![
                                            sym("envp"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                                        ],
                                        vec![sym("pbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_sig_dfl_child"],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("in_rd"), 0],
                                        vec![sym("sys-void"), sym("fcntl"), 0, 2, 0],
                                        vec![sym("sys-void"), sym("dup3"), sym("in_rd"), 0, 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("out_wr"), 1],
                                        vec![sym("sys-void"), sym("fcntl"), 1, 2, 0],
                                        vec![sym("sys-void"), sym("dup3"), sym("out_wr"), 1, 0]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
                                    vec![sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
                                    vec![sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
                                    vec![sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("has_slash"), sym("i64"), 0], vec![sym("clen"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![
                                                sym("and"),
                                                vec![sym("<"), sym("clen"), 480],
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cmd0")], sym("clen")]
                                                    ],
                                                    0
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cmd0")], sym("clen")]
                                                    ],
                                                    47
                                                ],
                                                vec![sym("set!"), sym("has_slash"), 1]
                                            ],
                                            vec![sym("set!"), sym("clen"), vec![sym("+"), sym("clen"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("has_slash"), 0],
                                            vec![sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("clen"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_w1s_exec_try_pfx",
                                                        vec![sym("data"), "rt_d_w1s_usrbin"],
                                                        sym("cmd0"),
                                                        sym("pbuf"),
                                                        sym("av_buf"),
                                                        sym("envp")
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_w1s_exec_try_pfx",
                                                        vec![sym("data"), "rt_d_w1s_bin"],
                                                        sym("cmd0"),
                                                        sym("pbuf"),
                                                        sym("av_buf"),
                                                        sym("envp")
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_w1s_exec_try_pfx",
                                                        vec![sym("data"), "rt_d_w1s_usrlocbin"],
                                                        sym("cmd0"),
                                                        sym("pbuf"),
                                                        sym("av_buf"),
                                                        sym("envp")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_pspawn_pre"]],
                                        vec![sym("call-void"), "rt_write_all", 2, sym("cmd0"), sym("clen")],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("has_slash"), 0],
                                            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_sexec_post2"]],
                                            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_sexec_post"]]
                                        ],
                                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
                                        vec![sym("sys-void"), sym("exit_group"), 127]
                                    ]
                                ]
                            ],
                            vec![sym("sys-void"), sym("close"), sym("in_rd")],
                            vec![sym("sys-void"), sym("close"), sym("out_wr")],
                            vec![sym("call-void"), "rt_w1s_proc_lock"],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("slot_idx"), 5]]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("sp"), 8, sym("pid")],
                                vec![sym("store"), sym("i64"), sym("sp"), 16, sym("in_wr")],
                                vec![sym("store"), sym("i64"), sym("sp"), 24, sym("out_rd")],
                                vec![sym("store"), sym("i64"), sym("sp"), 0, sym("handle_i")]
                            ],
                            vec![sym("call-void"), "rt_w1s_proc_unlock"],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("handle_i"), 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 3 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_proc_routines_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_proc_write",
            vec![vec![sym("h"), sym("val")], vec![sym("data"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 16],
            vec![
                sym("let"),
                vec![
                    vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]],
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("data")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("hw"), 3]]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("hi"), 64],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("sym-addr"), "rt_proc_tab"],
                                        vec![sym("shl"), vec![sym("and"), sym("hi"), 63], 5]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("dw"), 7],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_proc_lock"],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("old_fd"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]]],
                                    vec![sym("store"), sym("i64"), sym("sp"), 16, -1],
                                    vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("old_fd"), 0],
                                        vec![sym("sys-void"), sym("close"), sym("old_fd")]
                                    ],
                                    vec![sym("ret"), vec![sym("true")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("dw"), 7], 2],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("call-void"), "rt_w1s_proc_lock"],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("fd"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("dupfd"), sym("i64"), vec![sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("dupfd"), 0],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("so"), sym("i64"), vec![sym("-"), sym("dw"), 2]],
                                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]],
                                        vec![
                                            sym("rc"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w1s_write_all_chk", sym("dupfd"), vec![sym("+"), sym("so"), 16], sym("slen")]
                                        ]
                                    ],
                                    vec![sym("sys-void"), sym("close"), sym("dupfd")],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("rc"), 0],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![sym("ret"), vec![sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_proc_read_line",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 16],
            vec![
                sym("let"),
                vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("hw"), 3]]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("hi"), 64],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("sym-addr"), "rt_proc_tab"],
                                        vec![sym("shl"), vec![sym("and"), sym("hi"), 63], 5]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1s_proc_lock"],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("fd"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("fd"), 32], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_rl_toolarge"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("dupfd"), sym("i64"), vec![sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("dupfd"), 0],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
                                        0,
                                        vec![sym("+"), sym("dupfd"), 1]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("line"), sym("val"), vec![sym("call"), "rt_w1s_fd_read_line", sym("dupfd"), sym("hi")]]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                        vec![sym("sys-void"), sym("close"), sym("dupfd")],
                                        vec![sym("ret"), sym("line")]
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

/// Part 4 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_proc_routines_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_proc_wait",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 16],
            vec![
                sym("let"),
                vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("hw"), 3]]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("hi"), 64],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("sym-addr"), "rt_proc_tab"],
                                        vec![sym("shl"), vec![sym("and"), sym("hi"), 63], 5]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1s_proc_lock"],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_proc_handle"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("pid"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                vec![sym("in_w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                vec![sym("out_raw"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]],
                                vec![
                                    sym("out_r"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("<"), sym("out_raw"), 0], -1, vec![sym("and"), sym("out_raw"), 2147483647]]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("sp"), 0, -1],
                            vec![sym("store"), sym("i64"), sym("sp"), 8, 0],
                            vec![sym("store"), sym("i64"), sym("sp"), 16, -1],
                            vec![sym("store"), sym("i64"), sym("sp"), 24, -1],
                            vec![sym("call-void"), "rt_w1s_proc_unlock"],
                            vec![sym("if"), vec![sym(">="), sym("in_w"), 0], vec![sym("sys-void"), sym("close"), sym("in_w")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("wst"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                    vec![sym("wrc"), sym("i64"), 0],
                                    vec![sym("reaped"), sym("i64"), 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wst")], 0, 0],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("out_r"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("dbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 2048]]],
                                            vec![sym("pfd"), sym("ptr"), vec![sym("alloca"), 8]],
                                            vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                                            vec![sym("poll_ms"), sym("i64"), 5]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("=="), 1, 1],
                                            vec![sym("set!"), sym("wrc"), vec![sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 1, 0]],
                                            vec![sym("if"), vec![sym("=="), sym("wrc"), -4], vec![sym("continue")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("wrc"), 0],
                                                vec![sym("progn"), vec![sym("set!"), sym("reaped"), 1], vec![sym("break")]]
                                            ],
                                            vec![sym("store"), sym("i32"), sym("pfd"), 0, vec![sym("trunc"), sym("i32"), sym("out_r")]],
                                            vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), 1]],
                                            vec![sym("store"), sym("i16"), sym("pfd"), 6, vec![sym("trunc"), sym("i16"), 0]],
                                            vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                                            vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("*"), sym("poll_ms"), 1000000]],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("prc"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("sys"),
                                                            sym("ppoll"),
                                                            vec![sym("ptr->i64"), sym("pfd")],
                                                            1,
                                                            vec![sym("ptr->i64"), sym("ts")],
                                                            0,
                                                            8
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                                                vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("break")]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("prc"), 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<"), sym("poll_ms"), 50],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("set!"), sym("poll_ms"), vec![sym("+"), sym("poll_ms"), sym("poll_ms")]],
                                                                vec![sym("if"), vec![sym(">"), sym("poll_ms"), 50], vec![sym("set!"), sym("poll_ms"), 50]]
                                                            ]
                                                        ],
                                                        vec![sym("continue")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("rev"),
                                                            sym("i64"),
                                                            vec![sym("and"), vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                                                        ]
                                                    ],
                                                    vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("rev"), 1], 0], vec![sym("break")]],
                                                    vec![sym("set!"), sym("poll_ms"), 5],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("read"), sym("out_r"), sym("dbuf"), 2048]]],
                                                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                                        vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("break")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("sys-void"), sym("close"), sym("out_r")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("reaped"), 0],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), 1, 1],
                                        vec![sym("set!"), sym("wrc"), vec![sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0]],
                                        vec![sym("if"), vec![sym("!="), sym("wrc"), -4], vec![sym("break")]]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_w1s_proc_lock"],
                                vec![sym("store"), sym("i64"), sym("sp"), 0, 0],
                                vec![sym("call-void"), "rt_w1s_proc_unlock"],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("wrc"), 0],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("status"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wst")], 0]],
                                                65535
                                            ]
                                        ],
                                        vec![sym("sig"), sym("i64"), vec![sym("and"), sym("status"), 127]],
                                        vec![
                                            sym("code"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sig"), 0],
                                                vec![sym("and"), vec![sym("shr"), sym("status"), 8], 255],
                                                vec![sym("+"), 128, sym("sig")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("code"), 3]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Assembles the proc-routines Alien-S v2 routine bundle by appending its 4 decomposed parts.
pub fn xa_air_rt_w1s_proc_routines() -> Val {
    append(
        xa_air_rt_w1s_proc_routines_part_01(),
        xa_air_rt_w1s_proc_routines_part_02(),
        xa_air_rt_w1s_proc_routines_part_03(),
        xa_air_rt_w1s_proc_routines_part_04()
    )
}

/// Part 1 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 10 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cli_file_arg",
            vec![vec![sym("path_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("path_cstr")]]],
                vec![sym("tailcall"), "rt_b_read_file", sym("p")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_aln_file_arg",
            vec![vec![sym("path_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("path_cstr")]],
                    vec![sym("src"), sym("val"), vec![sym("call"), "rt_b_read_file", sym("p")]]
                ],
                vec![sym("tailcall"), "rt_parse_lisp", sym("src")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_aln_manifest_val",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("content"), sym("val"), vec![sym("call"), "rt_b_read_file", sym("path")]],
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("content")], 2]],
                            8
                        ]
                    ],
                    vec![sym("pos"), sym("i64"), 0],
                    vec![sym("acc"), sym("val"), vec![None]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("slen")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("base"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("content")], 2], 16]
                            ],
                            vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("base")]],
                            vec![sym("eol"), sym("i64"), sym("pos")]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("eol"), sym("slen")],
                                vec![
                                    sym("!="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("bp"), sym("eol")]],
                                    10
                                ]
                            ],
                            vec![sym("set!"), sym("eol"), vec![sym("+"), sym("eol"), 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ls"), sym("i64"), sym("pos")], vec![sym("le"), sym("i64"), sym("eol")]],
                            vec![
                                sym("set!"),
                                sym("pos"),
                                vec![sym("if"), vec![sym("<"), sym("eol"), sym("slen")], vec![sym("+"), sym("eol"), 1], sym("eol")]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("ls"), sym("le")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("bp"), sym("ls")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("c"), 32],
                                            vec![sym("=="), sym("c"), 9],
                                            vec![sym("=="), sym("c"), 13]
                                        ],
                                        vec![sym("set!"), sym("ls"), vec![sym("+"), sym("ls"), 1]],
                                        vec![sym("break")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("le"), sym("ls")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("bp"), vec![sym("-"), sym("le"), 1]]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("c"), 32],
                                            vec![sym("=="), sym("c"), 9],
                                            vec![sym("=="), sym("c"), 13]
                                        ],
                                        vec![sym("set!"), sym("le"), vec![sym("-"), sym("le"), 1]],
                                        vec![sym("break")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("ls"), sym("le")],
                                    vec![
                                        sym("!="),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("bp"), sym("ls")]],
                                        35
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("fname"),
                                            sym("val"),
                                            vec![
                                                sym("call"),
                                                "rt_b_substring",
                                                sym("content"),
                                                vec![sym("fix-word"), vec![sym("shl"), sym("ls"), 3]],
                                                vec![sym("fix-word"), vec![sym("shl"), sym("le"), 3]]
                                            ]
                                        ],
                                        vec![sym("fsrc"), sym("val"), vec![sym("call"), "rt_b_read_file", sym("fname")]],
                                        vec![sym("forms"), sym("val"), vec![sym("call"), "rt_parse_lisp", sym("fsrc")]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("forms")], 7], 1],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("pobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("forms")], 1]],
                                                vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pobj")], 8]],
                                                vec![sym("tl"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pobj")], 16]]
                                            ],
                                            vec![sym("set!"), sym("forms"), sym("tl")],
                                            vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("hd"), sym("acc")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_b_reverse", sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_aln_manifest",
            vec![vec![sym("path_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("path_cstr")]]],
                vec![sym("tailcall"), "rt_cli_aln_manifest_val", sym("p")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_cstr_eq_str",
            vec![vec![sym("cstr"), sym("i64")], vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("cstr"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sobj")], 8]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sobj"), 16]]],
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cstr")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cc"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("cp"), sym("i")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                sym("cc"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("cp"), sym("slen")]],
                        0
                    ],
                    vec![sym("ret"), 1],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_validate_u64",
            vec![vec![sym("val_cstr"), sym("i64")], vec![sym("max_v"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("val_cstr"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("val_cstr")]],
                    vec![sym("acc"), sym("i64"), 0],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("n")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("c"), 48], vec![sym(">"), sym("c"), 57]],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
                        vec![sym("if"), vec![sym(">"), sym("n"), 18], vec![sym("ret"), 0]],
                        vec![
                            sym("set!"),
                            sym("acc"),
                            vec![sym("+"), vec![sym("*"), sym("acc"), 10], vec![sym("-"), sym("c"), 48]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("n"), 0], vec![sym("u>"), sym("acc"), sym("max_v")]],
                    vec![sym("ret"), 0],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_validate_int",
            vec![vec![sym("val_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("val_cstr"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("val_cstr")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c0"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("c0"), 45], vec![sym("=="), sym("c0"), 43]],
                        vec![sym("set!"), sym("i"), 1]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("start"), sym("i64"), sym("i")]],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("break")]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("c"), 48], vec![sym(">"), sym("c"), 57]],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("if"), vec![sym(">"), sym("i"), sym("start")], vec![sym("ret"), 1], vec![sym("ret"), 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_vcf_die_missing",
            vec![vec![sym("flag_cstr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_err"]],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_miss"]],
            vec![sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("flag_cstr")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_miss2"]],
            vec![sym("sys-void"), sym("exit_group"), 2],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_cli_vcf_die_invalid",
            vec![
                vec![sym("flag_cstr"), sym("i64")],
                vec![sym("val_cstr"), sym("i64")],
                vec![sym("detail"), sym("val")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_err"]],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_inv"]],
            vec![sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("val_cstr")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_inv2"]],
            vec![sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("flag_cstr")],
            vec![sym("call-void"), "rt_write_cstr", 2, sym("detail")],
            vec![sym("sys-void"), sym("exit_group"), 2],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_cli_vcf_die_unknown",
            vec![vec![sym("flag_cstr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_err"]],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_unk"]],
            vec![sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("flag_cstr")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_vcf_unk2"]],
            vec![sym("sys-void"), sym("exit_group"), 2],
            vec![sym("ret")]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cli_cstr_in_words",
            vec![vec![sym("cstr"), sym("i64")], vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("cstr"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sobj")], 8]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sobj"), 16]]],
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cstr")]],
                    vec![sym("pos"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![vec![sym("start"), sym("i64"), sym("pos")]],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("pos"), sym("slen")],
                                vec![
                                    sym("!="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                    32
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("tlen"), sym("i64"), vec![sym("-"), sym("pos"), sym("start")]],
                                vec![sym("j"), sym("i64"), 0],
                                vec![sym("ok"), sym("i64"), 1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("tlen"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("j"), sym("tlen")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("cp"), sym("j")]],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("start"), sym("j")]]
                                                ]
                                            ],
                                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("ok"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("cp"), sym("tlen")]],
                                                0
                                            ]
                                        ],
                                        vec![sym("ret"), 1]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_is_val_flag",
            vec![vec![sym("arg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_cli_cstr_in_words", sym("arg"), vec![sym("data"), "rt_d_w1s_val_flags"]]
        ],
        vec![
            sym("routine"),
            "rt_cli_is_bool_flag",
            vec![vec![sym("arg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_cli_cstr_in_words", sym("arg"), vec![sym("data"), "rt_d_w1s_bool_flags"]]
        ],
        vec![
            sym("routine"),
            "rt_cli_validate_flags",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("argc"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argc"]], 0]
                    ],
                    vec![
                        sym("argv"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0]
                    ],
                    vec![sym("i"), sym("i64"), 1]
                ],
                vec![sym("if"), vec![sym("=="), sym("argv"), 0], vec![sym("ret")]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("arg"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("arg"), 0], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_cli_cstr_eq_str", sym("arg"), vec![sym("data"), "rt_d_w1s_fl_dd"]],
                                0
                            ],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_cli_cstr_eq_str", sym("arg"), vec![sym("data"), "rt_d_w1s_fl_gcsz"]],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_cli_cstr_eq_str", sym("arg"), vec![sym("data"), "rt_d_w1s_fl_gcth"]],
                                    0
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("i"), sym("argc")],
                                    vec![sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_cli_validate_u64", sym("v"), 4294967296], 0],
                                        vec![
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            vec![sym("data"), "rt_d_w1s_vcf_invgc"]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_cli_cstr_eq_str", sym("arg"), vec![sym("data"), "rt_d_w1s_fl_s"]],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("i"), sym("argc")],
                                    vec![sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_cli_validate_u64", sym("v"), 1099511627776], 0],
                                        vec![
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            vec![sym("data"), "rt_d_w1s_vcf_invs"]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_cli_cstr_eq_str", sym("arg"), vec![sym("data"), "rt_d_w1s_fl_bench"]],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("i"), sym("argc")],
                                    vec![sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_cli_validate_u64", sym("v"), 4294967295], 0],
                                        vec![
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            vec![sym("data"), "rt_d_w1s_vcf_invb"]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_cli_cstr_eq_str", sym("arg"), vec![sym("data"), "rt_d_w1s_fl_intarg"]],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("i"), sym("argc")],
                                    vec![sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_cli_validate_int", sym("v")], 0],
                                        vec![
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            vec![sym("data"), "rt_d_w1s_vcf_invint"]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_cli_is_val_flag", sym("arg")], 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("i"), sym("argc")],
                                    vec![sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_cli_is_bool_flag", sym("arg")], 0],
                            vec![sym("progn"), vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]], vec![sym("continue")]]
                        ],
                        vec![sym("call-void"), "rt_cli_vcf_die_unknown", sym("arg")],
                        vec![sym("break")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_repl_cstr_eq",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("a")]],
                    vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("b")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ca"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("pa"), sym("i")]]
                            ],
                            vec![
                                sym("cb"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("pb"), sym("i")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("ca"), sym("cb")], vec![sym("ret"), 0]],
                        vec![sym("if"), vec![sym("=="), sym("ca"), 0], vec![sym("ret"), 1]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 3 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cli_repl_readline",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("line_buf"), sym("i64")],
                vec![sym("in_buf"), sym("i64")],
                vec![sym("st_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), sym("line_buf")]],
                    vec![sym("ip"), sym("ptr"), vec![sym("i64->ptr"), sym("in_buf")]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("st_ptr")]],
                    vec![sym("n"), sym("i64"), 0],
                    vec![sym("got"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pos"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 0]],
                            vec![sym("end_i"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                            vec![sym("ch"), sym("i64"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), sym("end_i")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("ch"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ip"), sym("pos")]]
                                ],
                                vec![sym("store"), sym("i64"), sym("sp"), 0, vec![sym("+"), sym("pos"), 1]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("read"), sym("fd"), sym("in_buf"), 65536]]],
                                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                    vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("break")]],
                                    vec![sym("store"), sym("i64"), sym("sp"), 8, sym("rc")],
                                    vec![
                                        sym("set!"),
                                        sym("ch"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ip"), 0]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("sp"), 0, 1],
                                    vec![sym("break")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("ch"), 0],
                            vec![sym("if"), vec![sym("=="), sym("got"), 0], vec![sym("ret"), -1], vec![sym("break")]]
                        ],
                        vec![sym("set!"), sym("got"), 1],
                        vec![sym("if"), vec![sym("=="), sym("ch"), 10], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("n"), 65534],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i8"), sym("lp"), sym("n"), vec![sym("trunc"), sym("i8"), sym("ch")]],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("=="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lp"), vec![sym("-"), sym("n"), 1]]],
                            13
                        ]
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("-"), sym("n"), 1]]
                ],
                vec![sym("store"), sym("i8"), sym("lp"), sym("n"), vec![sym("trunc"), sym("i8"), 0]],
                vec![sym("ret"), sym("n")]
            ]
        ]
    ]
}

/// Part 4 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cli_run_repl",
            vec![
                vec![sym("init_cstr"), sym("i64")],
                vec![sym("step_cstr"), sym("i64")],
                vec![sym("reply_cstr"), sym("i64")],
                vec![sym("tsep_cstr"), sym("i64")],
                vec![sym("sfile_cstr"), sym("i64")],
                vec![sym("raw_flag"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![
                sym("let"),
                vec![vec![sym("etab"), sym("i64"), vec![sym("sym-addr"), "xa_exports_table"]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("init_cstr"), 0], vec![sym("=="), sym("step_cstr"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_bad_call"]],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("init_clo"),
                            sym("val"),
                            vec![sym("call"), "rt_find_export", sym("etab"), sym("init_cstr")]
                        ],
                        vec![
                            sym("step_clo"),
                            sym("val"),
                            vec![sym("call"), "rt_find_export", sym("etab"), sym("step_cstr")]
                        ],
                        vec![
                            sym("reply_clo"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("reply_cstr"), 0],
                                vec![sym("call"), "rt_find_export", sym("etab"), sym("reply_cstr")],
                                vec![None]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("val->i64"), sym("init_clo")], 0],
                            vec![sym("=="), vec![sym("val->i64"), sym("step_clo")], 0],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("reply_cstr"), 0],
                                vec![sym("=="), vec![sym("val->i64"), sym("reply_clo")], 0]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_bad_call"]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("state"), sym("val"), vec![sym("call"), "rt_apply_list", sym("init_clo"), vec![None]]],
                            vec![sym("fd"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("sfile_cstr"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("fd"), vec![sym("sys"), sym("openat"), -100, sym("sfile_cstr"), 524288, 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("fd"), 0],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("line_buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
                                vec![sym("turn_buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", 1048576, 0]],
                                vec![sym("in_buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
                                vec![sym("rb_st_addr"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                                vec![sym("turn_num"), sym("i64"), 0],
                                vec![sym("eof_flag"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<="), sym("line_buf"), 0],
                                    vec![sym("<="), sym("turn_buf"), 0],
                                    vec![sym("<="), sym("in_buf"), 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("line_buf"), 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("line_buf"), 65536]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("turn_buf"), 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("turn_buf"), 1048576]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("in_buf"), 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("in_buf"), 65536]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("sfile_cstr"), 0], vec![sym(">="), sym("fd"), 0]],
                                        vec![sym("sys-void"), sym("close"), sym("fd")]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret")]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rb_st_addr")], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rb_st_addr")], 8, 0],
                            vec![
                                sym("while"),
                                vec![sym("=="), sym("eof_flag"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("tlen"), sym("i64"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("tsep_cstr"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("=="), 1, 1],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("rlen"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_cli_repl_readline",
                                                            sym("fd"),
                                                            sym("line_buf"),
                                                            sym("in_buf"),
                                                            sym("rb_st_addr")
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<"), sym("rlen"), 0],
                                                    vec![sym("progn"), vec![sym("set!"), sym("eof_flag"), 1], vec![sym("break")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("call"), "rt_cli_repl_cstr_eq", sym("line_buf"), sym("tsep_cstr")], 0],
                                                    vec![sym("break")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">"), sym("tlen"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("<"), sym("tlen"), 1048570],
                                                        vec![
                                                            sym("progn"),
                                                            vec![
                                                                sym("store"),
                                                                sym("i8"),
                                                                vec![sym("i64->ptr"), sym("turn_buf")],
                                                                sym("tlen"),
                                                                vec![sym("trunc"), sym("i8"), 10]
                                                            ],
                                                            vec![sym("set!"), sym("tlen"), vec![sym("+"), sym("tlen"), 1]]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym(">"), sym("rlen"), 0],
                                                        vec![sym("<"), vec![sym("+"), sym("tlen"), sym("rlen")], 1048570]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("memcpy"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("turn_buf"), sym("tlen")]],
                                                            vec![sym("i64->ptr"), sym("line_buf")],
                                                            sym("rlen")
                                                        ],
                                                        vec![sym("set!"), sym("tlen"), vec![sym("+"), sym("tlen"), sym("rlen")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("rlen"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_cli_repl_readline",
                                                        sym("fd"),
                                                        sym("line_buf"),
                                                        sym("in_buf"),
                                                        sym("rb_st_addr")
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("<"), sym("rlen"), 0], vec![sym("break")]],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("rlen"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("memcpy"),
                                                        vec![sym("i64->ptr"), sym("turn_buf")],
                                                        vec![sym("i64->ptr"), sym("line_buf")],
                                                        sym("rlen")
                                                    ],
                                                    vec![sym("set!"), sym("tlen"), sym("rlen")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("eof_flag"), 0], vec![sym("=="), sym("tlen"), 0]],
                                        vec![sym("break")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("turn_buf")]],
                                            vec![sym("s"), sym("i64"), 0],
                                            vec![sym("e"), sym("i64"), sym("tlen")]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("s"), sym("e")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("c"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("tp"), sym("s")]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("c"), 32],
                                                        vec![sym("=="), sym("c"), 9],
                                                        vec![sym("=="), sym("c"), 10],
                                                        vec![sym("=="), sym("c"), 13]
                                                    ],
                                                    vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 1]],
                                                    vec![sym("break")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym(">"), sym("e"), sym("s")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("c"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("tp"), vec![sym("-"), sym("e"), 1]]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("c"), 32],
                                                        vec![sym("=="), sym("c"), 9],
                                                        vec![sym("=="), sym("c"), 10],
                                                        vec![sym("=="), sym("c"), 13]
                                                    ],
                                                    vec![sym("set!"), sym("e"), vec![sym("-"), sym("e"), 1]],
                                                    vec![sym("break")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">="), sym("s"), sym("e")], vec![sym("continue")]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("tsep_cstr"), 0],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("tp"), sym("s")]],
                                                    35
                                                ]
                                            ],
                                            vec![sym("continue")]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("-"), sym("e"), sym("s")], 4],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("c0"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("tp"), sym("s")]],
                                                            32
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("c1"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("tp"), vec![sym("+"), sym("s"), 1]]],
                                                            32
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("c2"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("tp"), vec![sym("+"), sym("s"), 2]]],
                                                            32
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("c3"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("tp"), vec![sym("+"), sym("s"), 3]]],
                                                            32
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), sym("c2"), 105],
                                                        vec![sym("=="), sym("c3"), 116],
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("and"), vec![sym("=="), sym("c0"), 113], vec![sym("=="), sym("c1"), 117]],
                                                            vec![sym("and"), vec![sym("=="), sym("c0"), 101], vec![sym("=="), sym("c1"), 120]]
                                                        ]
                                                    ],
                                                    vec![sym("break")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("tstr"),
                                                    sym("val"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1s_str_from_buf",
                                                        vec![sym("+"), sym("turn_buf"), sym("s")],
                                                        vec![sym("-"), sym("e"), sym("s")]
                                                    ]
                                                ],
                                                vec![sym("a1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("state"), vec![None]]],
                                                vec![sym("a2"), sym("val"), vec![sym("call"), "rt_b_cons", sym("tstr"), sym("a1")]]
                                            ],
                                            vec![sym("set!"), sym("state"), vec![sym("call"), "rt_apply_list", sym("step_clo"), sym("a2")]],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("outv"),
                                                        sym("val"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("reply_cstr"), 0],
                                                            vec![
                                                                sym("call"),
                                                                "rt_apply_list",
                                                                sym("reply_clo"),
                                                                vec![sym("call"), "rt_b_cons", sym("state"), vec![None]]
                                                            ],
                                                            sym("state")
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("outs"),
                                                        sym("val"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("outv")], 7], 2],
                                                            sym("outv"),
                                                            vec![sym("call"), "rt_b_format_sexp", sym("outv")]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("turn_num"), vec![sym("+"), sym("turn_num"), 1]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("raw_flag"), 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("call-void"), "rt_write_cstr", 1, sym("outs")],
                                                        vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_nl"]]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_w1s_turn_h1"]],
                                                        vec![sym("call-void"), "rt_prof_write_u64", 1, sym("turn_num")],
                                                        vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_w1s_turn_h2"]],
                                                        vec![sym("call-void"), "rt_write_cstr", 1, sym("outs")],
                                                        vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_w1s_turn_e1"]],
                                                        vec![sym("call-void"), "rt_prof_write_u64", 1, sym("turn_num")],
                                                        vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_w1s_turn_h2"]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("sys-void"), sym("munmap"), sym("line_buf"), 65536],
                            vec![sym("sys-void"), sym("munmap"), sym("turn_buf"), 1048576],
                            vec![sym("sys-void"), sym("munmap"), sym("in_buf"), 65536],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("sfile_cstr"), 0], vec![sym(">="), sym("fd"), 0]],
                                vec![sym("sys-void"), sym("close"), sym("fd")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 5 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cli_no_comp_daemon",
            None,
            sym("->"),
            None,
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_bad_call"]],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_cli_run_comp_daemon",
            None,
            sym("->"),
            None,
            vec![
                sym("let*"),
                vec![
                    vec![sym("etab"), sym("i64"), vec![sym("sym-addr"), "xa_exports_table"]],
                    vec![
                        sym("pfx_clo"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_find_export",
                            sym("etab"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1s_dmn_pfx"]], 2], 16]
                        ]
                    ],
                    vec![
                        sym("comp_clo"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_find_export",
                            sym("etab"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1s_dmn_comp"]], 2], 16]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("val->i64"), sym("pfx_clo")], 0],
                        vec![sym("=="), vec![sym("val->i64"), sym("comp_clo")], 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_bad_call"]],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("pfx"), sym("val"), vec![sym("call"), "rt_apply_list", sym("pfx_clo"), vec![None]]]],
                    vec![sym("call-void"), "rt_w1s_helper_reap", 100],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("line"), sym("val"), vec![sym("call"), "rt_b_read_line"]]],
                            vec![sym("call-void"), "rt_w1s_helper_reap", 0],
                            vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("line")], 7], vec![sym("break")]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("lobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("line")], 2]],
                                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lobj")], 8]]
                                ],
                                vec![sym("if"), vec![sym("<="), sym("slen"), 0], vec![sym("continue")]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("lobj"), 16]]],
                                        vec![
                                            sym("b0"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lp"), 0]]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("b0"), 113], vec![sym("break")]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("is_man"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("b0"), 109], 1, 0]],
                                            vec![sym("p1"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("p1"), sym("slen")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("c"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lp"), sym("p1")]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("or"), vec![sym("=="), sym("c"), 9], vec![sym("=="), sym("c"), 32]],
                                                    vec![sym("break")]
                                                ],
                                                vec![sym("set!"), sym("p1"), vec![sym("+"), sym("p1"), 1]]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym(">="), sym("p1"), sym("slen")], vec![sym("continue")]],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("p2"), sym("i64"), vec![sym("+"), sym("p1"), 1]]],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("p2"), sym("slen")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("c"),
                                                            sym("i64"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lp"), sym("p2")]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("or"), vec![sym("=="), sym("c"), 9], vec![sym("=="), sym("c"), 32]],
                                                        vec![sym("break")]
                                                    ],
                                                    vec![sym("set!"), sym("p2"), vec![sym("+"), sym("p2"), 1]]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym(">="), sym("p2"), sym("slen")], vec![sym("continue")]],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("src_path"),
                                                        sym("val"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_b_substring",
                                                            sym("line"),
                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p1"), 1], 3]],
                                                            vec![sym("fix-word"), vec![sym("shl"), sym("p2"), 3]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("out_path"),
                                                        sym("val"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_b_substring",
                                                            sym("line"),
                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p2"), 1], 3]],
                                                            vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("forms"),
                                                        sym("val"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("is_man"), 0],
                                                            vec![sym("call"), "rt_cli_aln_manifest_val", sym("src_path")],
                                                            vec![sym("call"), "rt_parse_lisp", vec![sym("call"), "rt_b_read_file", sym("src_path")]]
                                                        ]
                                                    ],
                                                    vec![sym("a1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("pfx"), vec![None]]],
                                                    vec![sym("a2"), sym("val"), vec![sym("call"), "rt_b_cons", sym("forms"), sym("a1")]],
                                                    vec![sym("packed"), sym("val"), vec![sym("call"), "rt_apply_list", sym("comp_clo"), sym("a2")]],
                                                    vec![sym("_w"), sym("val"), vec![sym("call"), "rt_b_write_elf_raw", sym("out_path"), sym("packed")]]
                                                ],
                                                vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_w1s_ok_pfx"]],
                                                vec![sym("call-void"), "rt_write_cstr", 1, sym("out_path")],
                                                vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_nl"]]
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
        vec![
            sym("routine"),
            "rt_w1s_hex_decode_chunk",
            vec![vec![sym("hp"), sym("ptr")], vec![sym("nbytes"), sym("i64")], vec![sym("dp"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nbytes")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("j"), sym("i64"), vec![sym("shl"), sym("i"), 1]],
                            vec![
                                sym("c0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("hp"), sym("j")]]
                            ],
                            vec![
                                sym("c1"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("hp"), vec![sym("+"), sym("j"), 1]]]
                            ],
                            vec![sym("l0"), sym("i64"), vec![sym("or"), sym("c0"), 32]],
                            vec![sym("l1"), sym("i64"), vec![sym("or"), sym("c1"), 32]],
                            vec![
                                sym("h0"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("c0"), 48], vec![sym("<="), sym("c0"), 57]],
                                    vec![sym("-"), sym("c0"), 48],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("l0"), 97], vec![sym("<="), sym("l0"), 102]],
                                        vec![sym("-"), sym("l0"), 87],
                                        -1
                                    ]
                                ]
                            ],
                            vec![
                                sym("h1"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("c1"), 48], vec![sym("<="), sym("c1"), 57]],
                                    vec![sym("-"), sym("c1"), 48],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("l1"), 97], vec![sym("<="), sym("l1"), 102]],
                                        vec![sym("-"), sym("l1"), 87],
                                        -1
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("h0"), 0], vec![sym("<"), sym("h1"), 0]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("dp"),
                            sym("i"),
                            vec![sym("trunc"), sym("i8"), vec![sym("or"), vec![sym("shl"), sym("h0"), 4], sym("h1")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_write_elf_hex",
            vec![vec![sym("path"), sym("val")], vec![sym("hex_str"), sym("val")]],
            sym("->"),
            None,
            vec![
                sym("let"),
                vec![vec![sym("tag"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("hex_str")], 7]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ho0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hex_str")], 2]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho0")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("slen"), 1], 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nbytes"), sym("i64"), vec![sym("shr"), sym("slen"), 1]],
                                vec![sym("raw"), sym("val"), vec![sym("call"), "rt_w1s_str_alloc_large", sym("nbytes"), 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nbytes"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ok"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_w1s_hex_decode_chunk",
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("hex_str")], 2], 16]],
                                                sym("nbytes"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("raw")], 2], 16]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("ok"), 0],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("_wr"),
                                        sym("val"),
                                        vec![
                                            sym("call"),
                                            "rt_b_bytes_write_file",
                                            sym("raw"),
                                            sym("path"),
                                            vec![sym("fix-word"), vec![sym("shl"), 493, 3]]
                                        ]
                                    ]
                                ],
                                vec![sym("ret")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tag"), 1],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("hex_str")]],
                                vec![sym("tot"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("el"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 7]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("el"), 7], 2],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret")]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("slen"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("el"), 2]], 8]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("slen"), 1], 0],
                                            vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret")]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("nb"), sym("i64"), vec![sym("shr"), sym("slen"), 1]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("nb"), vec![sym("-"), 67108864, sym("tot")]],
                                                vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret")]]
                                            ],
                                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), sym("nb")]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 15]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("cur"), 7],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret")]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("raw"), sym("val"), vec![sym("call"), "rt_w1s_str_alloc_large", sym("tot"), 0]],
                                    vec![
                                        sym("dp0"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("raw")], 2], 16]
                                    ],
                                    vec![sym("off"), sym("i64"), 0],
                                    vec![sym("p"), sym("i64"), vec![sym("val->i64"), sym("hex_str")]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), vec![sym("and"), sym("p"), 7], 1],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("el"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 7]],
                                            vec![sym("sobj"), sym("i64"), vec![sym("-"), sym("el"), 2]],
                                            vec![
                                                sym("nb"),
                                                sym("i64"),
                                                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sobj")], 8], 1]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("nb"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("ok"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_w1s_hex_decode_chunk",
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("sobj"), 16]],
                                                            sym("nb"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("dp0"), sym("off")]]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("ok"), 0],
                                                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret")]]
                                                ],
                                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("nb")]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 15]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("_wr"),
                                            sym("val"),
                                            vec![
                                                sym("call"),
                                                "rt_b_bytes_write_file",
                                                sym("raw"),
                                                sym("path"),
                                                vec![sym("fix-word"), vec![sym("shl"), 493, 3]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_env_flag1",
            vec![vec![sym("pfx"), sym("val")], vec![sym("plen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("envp"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                    ],
                    vec![sym("idx"), sym("i64"), 0]
                ],
                vec![sym("if"), vec![sym("=="), sym("envp"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ent"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("envp")], sym("idx"), 8, 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("ent"), 0], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), sym("pfx"), sym("plen")], 0],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 6 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_helper_spawn",
            vec![vec![sym("kind"), sym("i64")], vec![sym("start"), sym("i64")], vec![sym("end"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("kind"), 1], vec![sym("u>="), sym("start"), sym("end")]],
                        vec![sym("ret"), -1]
                    ],
                    vec![sym("call-void"), "rt_w1s_helper_reap", 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 131072, 3, 34, -1, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("stk"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("m"), 65535], -65536]],
                                vec![
                                    sym("tail"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("+"), sym("m"), 131072], vec![sym("+"), sym("stk"), 65536]]
                                ],
                                vec![sym("sp"), sym("i64"), vec![sym("+"), sym("stk"), 65464]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("stk"), sym("m")],
                                vec![sym("sys-void"), sym("munmap"), sym("m"), vec![sym("-"), sym("stk"), sym("m")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("tail"), 0],
                                vec![sym("sys-void"), sym("munmap"), vec![sym("+"), sym("stk"), 65536], sym("tail")]
                            ],
                            vec![
                                sym("impl"),
                                vec![sym("aarch64"), vec![sym("set!"), sym("sp"), vec![sym("+"), sym("stk"), 65472]]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, vec![sym("sys"), sym("getpid")]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8, sym("kind")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16, sym("start")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24, sym("end")],
                            vec![
                                sym("let"),
                                vec![vec![sym("pid"), sym("i64"), vec![sym("call"), "rt_w1s_helper_fork", sym("sp")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("pid"), 0],
                                    vec![sym("sys-void"), sym("munmap"), sym("stk"), 65536]
                                ],
                                vec![sym("ret"), sym("pid")]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_helper_fork",
            vec![vec![sym("sp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("let"),
                        vec![vec![sym("pid"), sym("i64"), vec![sym("sys"), sym("clone"), 256, sym("sp"), 0, 0, 0]]],
                        vec![sym("if"), vec![sym("=="), sym("pid"), 0], vec![sym("tailcall"), "rt_w1s_helper_main"]],
                        vec![sym("ret"), sym("pid")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_helper_reap",
            vec![vec![sym("wait_ms"), sym("i64")]],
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
                            vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                            vec![sym("n"), sym("i64"), 0],
                            vec![sym("waited"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("ts"), 8, 1000000],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("n"), 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("wait4"), -1, 0, 2147483649, 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("rc"), 0],
                                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("!="), sym("rc"), 0], vec![sym(">="), sym("waited"), sym("wait_ms")]],
                                            vec![sym("break")]
                                        ],
                                        vec![sym("sys-void"), sym("nanosleep"), vec![sym("ptr->i64"), sym("ts")], 0],
                                        vec![sym("set!"), sym("waited"), vec![sym("+"), sym("waited"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_helper_exit",
            vec![vec![sym("stk"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![sym("sys-void"), sym("munmap"), sym("stk"), 65536],
                    vec![sym("sys-void"), sym("exit"), 0],
                    vec![sym("ret"), 0]
                ],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_helper_fault",
            vec![vec![sym("sig"), sym("i64")], vec![sym("info"), sym("i64")], vec![sym("uc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("let"),
                        vec![vec![sym("pad"), sym("ptr"), vec![sym("alloca"), 16]]],
                        vec![sym("store"), sym("i64"), sym("pad"), 0, sym("sig")],
                        vec![sym("tailcall"), "rt_w1s_helper_exit", vec![sym("and"), vec![sym("fp-get")], -65536]]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ]
    ]
}

/// Part 7 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_helper_main",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("impl"),
                vec![
                    sym("static"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                            vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 32]],
                            vec![sym("mb"), sym("i64"), vec![sym("+"), vec![sym("fp-get")], 8]],
                            vec![sym("sig"), sym("i64"), 1]
                        ],
                        vec![
                            sym("impl"),
                            vec![sym("aarch64"), vec![sym("set!"), sym("mb"), vec![sym("+"), vec![sym("fp-get")], 16]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("sys"), sym("close_range"), 0, 4294967295, 0], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("fd"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), sym("fd"), 1024],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("set!"), sym("fd"), vec![sym("+"), sym("fd"), 1]]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("sa"), 0, 1],
                        vec![sym("store"), sym("i64"), sym("sa"), 8, 0],
                        vec![sym("store"), sym("i64"), sym("sa"), 16, 0],
                        vec![sym("store"), sym("i64"), sym("sa"), 24, 0],
                        vec![
                            sym("while"),
                            vec![sym("<="), sym("sig"), 31],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("sig"), 7],
                                    vec![sym("!="), sym("sig"), 9],
                                    vec![sym("!="), sym("sig"), 11],
                                    vec![sym("!="), sym("sig"), 19]
                                ],
                                vec![sym("sys-void"), sym("rt_sigaction"), sym("sig"), vec![sym("ptr->i64"), sym("sa")], 0, 8]
                            ],
                            vec![sym("set!"), sym("sig"), vec![sym("+"), sym("sig"), 1]]
                        ],
                        vec![sym("store"), sym("i64"), sym("sa"), 0, vec![sym("sym-addr"), "rt_w1s_helper_fault"]],
                        vec![sym("store"), sym("i64"), sym("sa"), 8, 67108864],
                        vec![sym("store"), sym("i64"), sym("sa"), 16, vec![sym("sym-addr"), "rt_w1s_helper_fault"]],
                        vec![sym("sys-void"), sym("rt_sigaction"), 11, vec![sym("ptr->i64"), sym("sa")], 0, 8],
                        vec![sym("sys-void"), sym("rt_sigaction"), 7, vec![sym("ptr->i64"), sym("sa")], 0, 8],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("ppid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mb")], 0]],
                                vec![sym("kind"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mb")], 8]],
                                vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mb")], 16]],
                                vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mb")], 24]],
                                vec![sym("n"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 1],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old0"), sym("i64")], vec![sym("ok0"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, 0, 0],
                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), vec![sym("and"), sym("p"), -4096], 4096]],
                                    vec![
                                        sym("while"),
                                        vec![sym("u<"), sym("p"), sym("end")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("load-acq"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]],
                                                    0
                                                ],
                                                0
                                            ],
                                            vec![sym("break")]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), vec![sym("and"), sym("p"), 1048575], 0],
                                                vec![sym("!="), vec![sym("sys"), sym("getppid")], sym("ppid")]
                                            ],
                                            vec![sym("break")]
                                        ],
                                        vec![
                                            sym("let-mv"),
                                            vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                            vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, 0, 0],
                                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 4096]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("kind"), 2],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                                    vec![sym("store"), sym("i64"), sym("ts"), 8, 100000],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("and"),
                                            vec![sym("<"), sym("n"), 20000],
                                            vec![sym("=="), vec![sym("sys"), sym("getppid")], sym("ppid")]
                                        ],
                                        vec![sym("sys-void"), sym("nanosleep"), vec![sym("ptr->i64"), sym("ts")], 0],
                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("ts"), 8, 2000000],
                                    vec![sym("sys-void"), sym("nanosleep"), vec![sym("ptr->i64"), sym("ts")], 0]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1s_helper_exit", vec![sym("and"), sym("mb"), -65536]]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_init_code_span",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("span"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![sym("sym-addr"), "rt_static_roots_start"],
                            vec![sym("sym-addr"), "xa_init_program"]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("u>="), sym("span"), 2097152], vec![sym("u<"), sym("span"), 268435456]],
                        sym("span"),
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_prefault_init",
            vec![vec![sym("base"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("span"), sym("i64"), vec![sym("call"), "rt_w1s_init_code_span"]],
                    vec![
                        sym("re"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_end"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("span"), 0],
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_nur_rsv_base"]],
                                0
                            ],
                            sym("base")
                        ],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                            0
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("call"), "rt_w1s_env_flag1", vec![sym("data"), "rt_d_w1s_env_noprefault"], 18],
                        0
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
                        vec![sym("start"), sym("i64"), vec![sym("+"), sym("base"), 524288]],
                        vec![
                            sym("end0"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                sym("base"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), sym("span"), vec![sym("shr"), sym("span"), 1]],
                                    vec![sym("call"), "rt_w1s_nursery_soft0", sym("sz")]
                                ]
                            ]
                        ],
                        vec![
                            sym("end1"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u<"), sym("end0"), sym("re")], sym("end0"), sym("re")]
                        ],
                        vec![
                            sym("end"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("+"), sym("start"), 67108864], sym("end1")],
                                vec![sym("+"), sym("start"), 67108864],
                                sym("end1")
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("u>="), sym("start"), sym("end")], vec![sym("ret")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("_pid"), sym("i64"), vec![sym("call"), "rt_w1s_helper_spawn", 1, sym("start"), sym("end")]]],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_prefault_nursery",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<"), vec![sym("tc-load"), sym("gc-bytes-alloc")], 4194304],
                    vec![sym("!="), vec![sym("call"), "rt_w1s_init_code_span"], 0],
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                        0
                    ],
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("call"), "rt_w1s_env_flag1", vec![sym("data"), "rt_d_w1s_env_noprefault"], 18],
                    0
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
                    vec![sym("start"), sym("i64"), vec![sym("+"), vec![sym("tc-load"), sym("nursery-start")], 262144]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![
                        sym("end"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("+"), sym("start"), 67108864], sym("ne")],
                            vec![sym("+"), sym("start"), 67108864],
                            sym("ne")
                        ]
                    ],
                    vec![sym("_pid"), sym("i64"), vec![sym("call"), "rt_w1s_helper_spawn", 1, sym("start"), sym("end")]]
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Part 8 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_cli_routines_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_compile_run_p",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("argc"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argc"]], 0]
                    ],
                    vec![
                        sym("argv"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0]
                    ],
                    vec![sym("i"), sym("i64"), 1]
                ],
                vec![sym("if"), vec![sym("=="), sym("argv"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("argv"), vec![sym("shl"), sym("i"), 3]]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_cli_cstr_eq_str", sym("a"), vec![sym("data"), "rt_d_w1s_fl_outelf"]],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_cli_cstr_eq_str", sym("a"), vec![sym("data"), "rt_d_w1s_fl_outhex"]],
                                    0
                                ]
                            ],
                            vec![sym("ret"), 1]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_exit_detach",
            None,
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
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 0]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![
                        sym("used"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("tc-load"), sym("gc-bytes-alloc")],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("cur"), sym("ns")]],
                                vec![sym("-"), sym("cur"), sym("ns")],
                                0
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u<"), sym("used"), 4194304],
                        vec![
                            sym("=="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                0
                            ],
                            0
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("call"), "rt_w1s_env_flag1", vec![sym("data"), "rt_d_w1s_env_syncexit"], 16],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("_pid"), sym("i64"), vec![sym("call"), "rt_w1s_helper_spawn", 2, 0, 0]]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_emit_result",
            vec![
                vec![sym("res"), sym("val")],
                vec![sym("raw_flag"), sym("i64")],
                vec![sym("out_cstr"), sym("i64")],
                vec![sym("outelf_cstr"), sym("i64")],
                vec![sym("outelfhex_cstr"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![
                sym("if"),
                vec![sym("!="), sym("outelf_cstr"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("path"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("outelf_cstr")]],
                        vec![sym("tg"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("res")], 7]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("_w"), sym("val"), vec![sym("call"), "rt_b_write_elf_raw", sym("path"), sym("res")]]],
                            vec![sym("call-void"), "rt_w1s_exit_detach"],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tg"), 2],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("_w"),
                                        sym("val"),
                                        vec![
                                            sym("call"),
                                            "rt_b_bytes_write_file",
                                            sym("res"),
                                            sym("path"),
                                            vec![sym("fix-word"), vec![sym("shl"), 493, 3]]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_w1s_exit_detach"],
                                vec![sym("ret")]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret")]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("outelfhex_cstr"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("path"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("outelfhex_cstr")]]],
                    vec![sym("call-void"), "rt_cli_write_elf_hex", sym("path"), sym("res")],
                    vec![sym("call-void"), "rt_w1s_exit_detach"],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("out_cstr"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("path"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("out_cstr")]],
                        vec![
                            sym("s"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("raw_flag"), 2],
                                vec![sym("call"), "rt_b_format_program", sym("res")],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("raw_flag"), 0],
                                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("res")], 7], 2]
                                    ],
                                    sym("res"),
                                    vec![sym("call"), "rt_b_format_sexp", sym("res")]
                                ]
                            ]
                        ],
                        vec![
                            sym("_w"),
                            sym("val"),
                            vec![
                                sym("call"),
                                "rt_b_bytes_write_file",
                                sym("s"),
                                sym("path"),
                                vec![sym("fix-word"), vec![sym("shl"), 420, 3]]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("raw_flag"), 2],
                vec![
                    sym("let"),
                    vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_b_format_program", sym("res")]]],
                    vec![sym("call-void"), "rt_write_cstr", 1, sym("s")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("raw_flag"), 0],
                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("res")], 7], 2]
                    ],
                    vec![sym("call-void"), "rt_write_cstr", 1, sym("res")],
                    vec![
                        sym("let"),
                        vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("res")]]],
                        vec![sym("call-void"), "rt_write_cstr", 1, sym("s")],
                        vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_nl"]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 9 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: zero-arity CLI `--args` parsers.
// local
fn xa_air_rt_w1s_cli_routines_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cli_parse_zero_buf",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("st"), sym("i64"), 0],
                    vec![sym("depth"), sym("i64"), 0],
                    vec![sym("ne"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("<"), sym("i"), sym("n")], vec![sym("!="), sym("st"), 3]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("i")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("c"), 59],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<"), sym("i"), sym("n")],
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("i")]
                                            ],
                                            10
                                        ]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("c"), 32],
                                    vec![sym("=="), sym("c"), 9],
                                    vec![sym("=="), sym("c"), 10],
                                    vec![sym("=="), sym("c"), 13]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("st"), 2],
                                    vec![sym("set!"), sym("st"), 3],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("st"), 1],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("c"), 41],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("depth"), vec![sym("-"), sym("depth"), 1]],
                                                    vec![sym("if"), vec![sym("=="), sym("depth"), 0], vec![sym("set!"), sym("st"), 2]]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("ne"), 1],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("c"), 40],
                                                        vec![sym("set!"), sym("depth"), vec![sym("+"), sym("depth"), 1]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("c"), 40],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("st"), 1],
                                                vec![sym("set!"), sym("depth"), 1],
                                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("<="), vec![sym("+"), sym("i"), 3], sym("n")],
                                                    vec![sym("=="), vec![sym("or"), sym("c"), 32], 110],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("or"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], vec![sym("+"), sym("i"), 1]]
                                                            ],
                                                            32
                                                        ],
                                                        105
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("or"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], vec![sym("+"), sym("i"), 2]]
                                                            ],
                                                            32
                                                        ],
                                                        108
                                                    ]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("st"), 2],
                                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 3]]
                                                ],
                                                vec![sym("set!"), sym("st"), 3]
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
                    vec![sym("and"), vec![sym("!="), sym("st"), 0], vec![sym("!="), sym("st"), 2]],
                    vec![sym("call-void"), "rt_err_arity"],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ne"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("argc"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argc"]], 0]
                                ],
                                vec![
                                    sym("argv"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]], 0]
                                ],
                                vec![sym("k"), sym("i64"), 1]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("and"), vec![sym("!="), sym("argv"), 0], vec![sym("<"), sym("k"), sym("argc")]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("call"),
                                            "rt_cli_cstr_eq_str",
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("argv"), vec![sym("shl"), sym("k"), 3]]],
                                                0
                                            ],
                                            vec![sym("data"), "rt_d_w1s_fl_call"]
                                        ],
                                        0
                                    ],
                                    vec![sym("call-void"), "rt_err_arity"]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_parse_zero_args",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("p"), sym("i64"), vec![sym("+"), vec![sym("-"), sym("w"), 2], 16]],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                    ]
                ],
                vec![sym("tailcall"), "rt_cli_parse_zero_buf", sym("p"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_parse_zero_args_cstr",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), vec![sym("val->i64"), sym("x")]], vec![sym("n"), sym("i64"), 0]],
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
                vec![sym("tailcall"), "rt_cli_parse_zero_buf", sym("p"), sym("n")]
            ]
        ]
    ]
}

/// Part 10 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: compact scalar CLI result emitters.
// local
fn xa_air_rt_w1s_cli_routines_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_cli_emit_qstr",
            vec![vec![sym("fd"), sym("i64")], vec![sym("s"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("p"), sym("i64"), vec![sym("+"), vec![sym("-"), sym("w"), 2], 16]],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("b"), sym("ptr"), vec![sym("alloca"), 2]]
                ],
                vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_quote"]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("i")]
                                ]
                            ],
                            vec![sym("k"), sym("i64"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("c"), 34],
                                vec![sym("=="), sym("c"), 92],
                                vec![sym("=="), sym("c"), 10],
                                vec![sym("=="), sym("c"), 9],
                                vec![sym("=="), sym("c"), 13]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i8"), sym("b"), 0, vec![sym("trunc"), sym("i8"), 92]],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("c"), 10],
                                        110,
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("c"), 9],
                                            116,
                                            vec![sym("if"), vec![sym("=="), sym("c"), 13], 114, sym("c")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("k"), 2]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("b"),
                            vec![sym("-"), sym("k"), 1],
                            vec![sym("trunc"), sym("i8"), sym("c")]
                        ],
                        vec![sym("call-void"), "rt_write_all", sym("fd"), vec![sym("ptr->i64"), sym("b")], sym("k")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_quote"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_emit_result_scalar",
            vec![
                vec![sym("res"), sym("val")],
                vec![sym("raw_flag"), sym("i64")],
                vec![sym("out_cstr"), sym("i64")],
                vec![sym("outelf_cstr"), sym("i64")],
                vec![sym("outelfhex_cstr"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("res")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]],
                    vec![
                        sym("is_elf"),
                        sym("b1"),
                        vec![sym("or"), vec![sym("!="), sym("outelf_cstr"), 0], vec![sym("!="), sym("outelfhex_cstr"), 0]]
                    ],
                    vec![
                        sym("path"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("outelf_cstr"), 0],
                            sym("outelf_cstr"),
                            vec![sym("if"), vec![sym("!="), sym("outelfhex_cstr"), 0], sym("outelfhex_cstr"), sym("out_cstr")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    sym("is_elf"),
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("!="), sym("tg"), 2], vec![sym("call-void"), "rt_err_type"]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("outelf_cstr"), 0], vec![sym("!="), sym("outelfhex_cstr"), 0]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("p"), sym("i64"), vec![sym("+"), vec![sym("-"), sym("w"), 2], 16]],
                                    vec![
                                        sym("n"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                                    ],
                                    vec![sym("vi"), sym("i64"), 0],
                                    vec![sym("bad"), sym("i64"), vec![sym("and"), sym("n"), 1]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("and"), vec![sym("=="), sym("bad"), 0], vec![sym("<"), sym("vi"), sym("n")]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("c"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("vi")]
                                                ]
                                            ],
                                            vec![sym("lc"), sym("i64"), vec![sym("or"), sym("c"), 32]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("u>"), vec![sym("-"), sym("c"), 48], 9],
                                                vec![sym("u>"), vec![sym("-"), sym("lc"), 97], 5]
                                            ],
                                            vec![sym("set!"), sym("bad"), 1]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("vi"), vec![sym("+"), sym("vi"), 1]]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("bad"), 0], vec![sym("call-void"), "rt_err_type"]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("fd"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("path"), 0],
                                vec![sym("sys"), sym("openat"), -100, sym("path"), 524865, vec![sym("if"), sym("is_elf"), 493, 420]],
                                1
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("fd"), 0],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_io"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("outelf_cstr"), 0],
                        vec![sym("call-void"), "rt_write_cstr", sym("fd"), sym("res")],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("outelfhex_cstr"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("p"), sym("i64"), vec![sym("+"), vec![sym("-"), sym("w"), 2], 16]],
                                    vec![
                                        sym("n"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                                    ],
                                    vec![sym("b"), sym("ptr"), vec![sym("alloca"), 1]],
                                    vec![sym("i"), sym("i64"), 0],
                                    vec![sym("hi"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("c"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("i")]
                                                ]
                                            ],
                                            vec![
                                                sym("v"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<="), sym("c"), 57],
                                                    vec![sym("-"), sym("c"), 48],
                                                    vec![sym("-"), vec![sym("or"), sym("c"), 32], 87]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("i"), 1], 0],
                                            vec![sym("set!"), sym("hi"), vec![sym("shl"), sym("v"), 4]],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    sym("b"),
                                                    0,
                                                    vec![sym("trunc"), sym("i8"), vec![sym("or"), sym("hi"), sym("v")]]
                                                ],
                                                vec![sym("call-void"), "rt_write_all", sym("fd"), vec![sym("ptr->i64"), sym("b")], 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("nl"), sym("b1"), vec![sym("=="), sym("out_cstr"), 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("raw_flag"), 2],
                                    vec![
                                        sym("progn"),
                                        vec![sym("if"), vec![sym("!="), sym("w"), 7], vec![sym("call-void"), "rt_err_type"]],
                                        vec![sym("set!"), sym("nl"), vec![sym("=="), 0, 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("tg"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("v"), sym("i64"), vec![sym("sar"), sym("w"), 3]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("v"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("mb"), sym("ptr"), vec![sym("alloca"), 1]]],
                                                    vec![sym("store"), sym("i8"), sym("mb"), 0, vec![sym("trunc"), sym("i8"), 45]],
                                                    vec![sym("call-void"), "rt_write_all", sym("fd"), vec![sym("ptr->i64"), sym("mb")], 1],
                                                    vec![sym("set!"), sym("v"), vec![sym("-"), 0, sym("v")]]
                                                ]
                                            ],
                                            vec![sym("call-void"), "rt_prof_write_u64", sym("fd"), sym("v")]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("w"), 7],
                                            vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_nil"]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("tg"), 3],
                                                vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_t"]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("tg"), 2],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("raw_flag"), 0],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("call-void"), "rt_write_cstr", sym("fd"), sym("res")],
                                                            vec![sym("set!"), sym("nl"), vec![sym("=="), 0, 1]]
                                                        ],
                                                        vec![sym("call-void"), "rt_cli_emit_qstr", sym("fd"), sym("res")]
                                                    ],
                                                    vec![sym("call-void"), "rt_err_type"]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    sym("nl"),
                                    vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_nl"]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), sym("is_elf"), vec![sym("sys-void"), sym("fchmod"), sym("fd"), 493]],
                    vec![sym("if"), vec![sym("!="), sym("path"), 0], vec![sym("sys-void"), sym("close"), sym("fd")]]
                ]
            ]
        ]
    ]
}

/// Assembles the cli-routines Alien-S v2 routine bundle by appending its 10 decomposed parts.
pub fn xa_air_rt_w1s_cli_routines() -> Val {
    append(
        xa_air_rt_w1s_cli_routines_part_01(),
        xa_air_rt_w1s_cli_routines_part_02(),
        xa_air_rt_w1s_cli_routines_part_03(),
        xa_air_rt_w1s_cli_routines_part_04(),
        xa_air_rt_w1s_cli_routines_part_05(),
        xa_air_rt_w1s_cli_routines_part_06(),
        xa_air_rt_w1s_cli_routines_part_07(),
        xa_air_rt_w1s_cli_routines_part_08(),
        xa_air_rt_w1s_cli_routines_part_09(),
        xa_air_rt_w1s_cli_routines_part_10()
    )
}

/// Expose the OS CSPRNG to scripts without relying on a device path or a subprocess.
pub fn xa_air_rt_w1s_entropy_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_sys_random_bytes",
            vec![vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 2],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("nv")]]],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("n"), 256],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 256]]],
                        vec![sym("off"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("off"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("got"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("getrandom"),
                                        vec![sym("+"), sym("buf"), sym("off")],
                                        vec![sym("-"), sym("n"), sym("off")],
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("got"), -4], vec![sym("continue")]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("got"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("got")]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]
                ]
            ]
        ]
    ]
}

/// Public export concatenating all Wave 1 System Alien-S v2 routine groups for AIR runtime assembly.
pub fn xa_air_rt_w1s_routines() -> Val {
    append(
        xa_air_rt_w1s_hof_routines(),
        xa_air_rt_w1s_gc_arena_routines(),
        xa_air_rt_w1s_os_io_routines(),
        xa_air_rt_w1s_entropy_routines(),
        xa_air_rt_w1s_unix_routines(),
        xa_air_rt_w1s_proc_routines(),
        xa_air_rt_w1s_lisp_io_routines(),
        xa_air_rt_w1s_cli_routines(),
        xa_air_rt_w1s_nursery_routines()
    )
}

