# [Alien pure view (python) | 27 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)

# Classifies an ASCII byte as S-expression whitespace (2), delimiter (1), or atom byte (0).
def xa_air_rt_w1s_delim_code(b):
    if (al_num_eq(b, 32) or al_num_eq(b, 9) or al_num_eq(b, 10) or al_num_eq(b, 13)):
        return 2
    elif (al_num_eq(b, 40) or
        al_num_eq(b, 41) or
        al_num_eq(b, 59) or
        al_num_eq(b, 34) or
        al_num_eq(b, 39) or
        al_num_eq(b, 44) or
        al_num_eq(b, 96)):
        return 1
    else:
        return 0

# Builds the 256-byte parse-lisp delimiter classification LUT (rt_d_w1s_pl_delim) from 255 down to 0.
def xa_air_rt_w1s_delim_bytes_rev(b, acc):
    if (b < 0):
        return acc
    else:
        return xa_air_rt_w1s_delim_bytes_rev((b - 1), cons(xa_air_rt_w1s_delim_code(b), acc))

# Public export returning Wave 1 System static (data ...) forms: reader delimiter table,
# parser/formatter keyword strings, and arena/apply/OS/exec error messages.
def xa_air_rt_w1s_data():
    return cons(
        [sym("data"), "rt_d_w1s_pl_delim", "raw", xa_air_rt_w1s_delim_bytes_rev(255, None)],
        [
            [sym("data"), "rt_d_w1s_arena_depth", "string", "with-arena nesting depth exceeded"],
            [sym("data"), "rt_d_w1s_ap_pre", "string", "Arity mismatch: apply of "],
            [
                sym("data"),
                "rt_d_w1s_ap_post",
                "string",
                " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n"
            ],
            [sym("data"), "rt_d_w1s_io", "string", "File I/O error\n"],
            [sym("data"), "rt_d_w1s_sb_mmap", "string", "mmap-file not allowed in sandbox"],
            [sym("data"), "rt_d_w1s_mmf_notreg", "string", "mmap-file: not a regular file\n"],
            [sym("data"), "rt_d_w1s_rf_toolarge", "string", "read-file: input exceeds 67108864-byte limit"],
            [sym("data"), "rt_d_w1s_sb_mem", "string", "Sandbox memory limit exceeded"],
            [sym("data"), "rt_d_w1s_sexec_pre", "string", "sys-exec: cannot execute '"],
            [sym("data"), "rt_d_w1s_pspawn_pre", "string", "proc-spawn: cannot execute '"],
            [sym("data"), "rt_d_w1s_rl_toolarge", "string", "read-line exceeded 16 MiB limit\n"],
            [sym("data"), "rt_d_w1s_proc_handle", "string", "proc: invalid or closed handle\n"],
            [sym("data"), "rt_d_w1s_proc_full", "string", "proc-spawn: process table full\n"],
            [sym("data"), "rt_d_w1s_argv_big", "string", "sys-exec/proc-spawn: argv exceeds 1048576 entries\n"],
            [sym("data"), "rt_d_w1s_argv_bytes", "string", "sys-exec/proc-spawn: argv exceeds 16777216 bytes\n"],
            [
                sym("data"),
                "rt_d_w1s_sexec_post",
                "string",
                "' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)"
            ],
            [sym("data"), "rt_d_w1s_sexec_post2", "string", "'"],
            [sym("data"), "rt_d_w1s_usrbin", "string", "/usr/bin/"],
            [sym("data"), "rt_d_w1s_bin", "string", "/bin/"],
            [sym("data"), "rt_d_w1s_usrlocbin", "string", "/usr/local/bin/"],
            [sym("data"), "rt_d_w1s_quote", "string", "quote"],
            [sym("data"), "rt_d_w1s_qq", "string", "quasiquote"],
            [sym("data"), "rt_d_w1s_unq", "string", "unquote"],
            [sym("data"), "rt_d_w1s_unqs", "string", "unquote-splicing"],
            [sym("data"), "rt_d_w1s_dot", "string", "."],
            [sym("data"), "rt_d_w1s_veclit", "string", "__xa_vec_lit"],
            [sym("data"), "rt_d_w1s_pl_ubar", "string", "Unterminated |symbol|"],
            [sym("data"), "rt_d_w1s_pl_ustr", "string", "Unterminated string literal"],
            [sym("data"), "rt_d_w1s_pl_unexp", "string", "Unexpected ')'"],
            [sym("data"), "rt_d_w1s_pl_dang", "string", "Dangling quote before ')'"],
            [sym("data"), "rt_d_w1s_pl_uncl", "string", "Unclosed '(' or '#(' or dangling quote"],
            [sym("data"), "rt_d_w1s_pl_vdot", "string", "Dotted pair syntax not allowed inside vector literal"],
            [sym("data"), "rt_d_w1s_cli_args", "string", "invalid --args: expected exactly one proper list"],
            [sym("data"), "rt_d_w1s_fp_sp8", "string", "        "],
            [sym("data"), "rt_d_w1s_fp_nl", "string", "\n"],
            [sym("data"), "rt_d_w1s_fp_nl2", "string", "\n\n"],
            [sym("data"), "rt_d_w1s_fp_defun_p", "string", "defun "],
            [sym("data"), "rt_d_w1s_fp_let_p", "string", "let ("],
            [sym("data"), "rt_d_w1s_fp_if_p", "string", "if "],
            [sym("data"), "rt_d_w1s_fp_while_p", "string", "while "],
            [sym("data"), "rt_d_w1s_fp_empty_p", "string", "()"],
            [sym("data"), "rt_d_w1s_defun_k", "string", "defun"],
            [sym("data"), "rt_d_w1s_let_k", "string", "let"],
            [sym("data"), "rt_d_w1s_if_k", "string", "if"],
            [sym("data"), "rt_d_w1s_list_k", "string", "list"],
            [sym("data"), "rt_d_w1s_catch_k", "string", "catch-return"],
            [sym("data"), "rt_d_w1s_while_k", "string", "while"],
            [sym("data"), "rt_d_w1s_progn_k", "string", "progn"],
            [sym("data"), "rt_d_w1s_and_k", "string", "and"],
            [sym("data"), "rt_d_w1s_or_k", "string", "or"],
            [sym("data"), "rt_d_w1s_turn_h1", "string", "===TURN "],
            [sym("data"), "rt_d_w1s_turn_h2", "string", "===\n"],
            [sym("data"), "rt_d_w1s_turn_e1", "string", "\n===END_TURN "],
            [sym("data"), "rt_d_w1s_ok_pfx", "string", "OK "],
            [sym("data"), "rt_d_w1s_bad_call", "string", "Unknown exported function"],
            [sym("data"), "rt_d_w1s_dmn_pfx", "string", "xa-daemon-prefix"],
            [sym("data"), "rt_d_w1s_dmn_comp", "string", "xa-daemon-compile"],
            [sym("data"), "rt_d_w1s_vcf_err", "string", "error: "],
            [sym("data"), "rt_d_w1s_vcf_unk", "string", "unknown option '"],
            [
                sym("data"),
                "rt_d_w1s_vcf_unk2",
                "string",
                "'\nusage: <program> [--call <fn>] [--args '(<arg> ...)'] [--gc-size <bytes>] [--bench <n>] [--gc-stats] [--profile] [-- <user args>]\n"
            ],
            [sym("data"), "rt_d_w1s_vcf_miss", "string", "missing value for '"],
            [sym("data"), "rt_d_w1s_vcf_miss2", "string", "'\n"],
            [sym("data"), "rt_d_w1s_vcf_inv", "string", "invalid value '"],
            [sym("data"), "rt_d_w1s_vcf_inv2", "string", "' for '"],
            [
                sym("data"),
                "rt_d_w1s_vcf_invgc",
                "string",
                "': expected a decimal integer from 0 to 4294967296 (sizes below 65536 use the 65536-byte minimum)\n"
            ],
            [sym("data"), "rt_d_w1s_vcf_invb", "string", "': expected a decimal integer from 0 to 4294967295\n"],
            [
                sym("data"),
                "rt_d_w1s_vcf_invs",
                "string",
                "': expected a decimal integer from 0 to 1099511627776 (sizes below 65536 use the 65536-byte minimum)\n"
            ],
            [
                sym("data"),
                "rt_d_w1s_vcf_invint",
                "string",
                "': expected an optional sign followed by decimal digits (e.g. -42)\n"
            ],
            [sym("data"), "rt_d_w1s_fl_dd", "string", "--"],
            [sym("data"), "rt_d_w1s_fl_gcsz", "string", "--gc-size"],
            [sym("data"), "rt_d_w1s_fl_gcth", "string", "--gc-thresh"],
            [sym("data"), "rt_d_w1s_fl_s", "string", "-s"],
            [sym("data"), "rt_d_w1s_fl_bench", "string", "--bench"],
            [sym("data"), "rt_d_w1s_fl_intarg", "string", "--int-arg"],
            [sym("data"), "rt_d_w1s_fl_outelf", "string", "--out-elf"],
            [sym("data"), "rt_d_w1s_fl_outhex", "string", "--out-elf-hex"],
            [sym("data"), "rt_d_w1s_fl_call", "string", "--call"],
            [
                sym("data"),
                "rt_d_w1s_val_flags",
                "string",
                "--call --arg --args --file-arg --file-arg2 --aln-file-arg --aln-manifest --out --out-elf --out-elf-hex --jit-aln --repl-init --repl-step --repl-reply --turn-sep --script-file"
            ],
            [
                sym("data"),
                "rt_d_w1s_bool_flags",
                "string",
                "--raw --format-program --gc-stats --profile --profile-json --sandbox-worker --compile-daemon --no-typecheck --strict-types"
            ],
            [sym("data"), "rt_d_w1s_env_syncexit", "string", "ALIEN_SYNC_EXIT="],
            [sym("data"), "rt_d_w1s_env_noprefault", "string", "ALIEN_NO_PREFAULT="]
        ]
    )

# Part 1 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 6 routines.
# local
def xa_air_rt_w1s_hof_routines_part_01():
    return [
        [
            sym("routine"),
            "rt_alloc_clo",
            [
                [sym("fn_ptr"), sym("i64")],
                [sym("arity"), sym("i64")],
                [sym("nenv"), sym("i64")],
                [sym("self_val"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>"), sym("nenv"), 67108859],
                [
                    sym("tailcall"),
                    "rt_w1s_alloc_clo_slow",
                    sym("fn_ptr"),
                    sym("arity"),
                    sym("nenv"),
                    sym("self_val")
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("+"), 40, [sym("shl"), sym("nenv"), 3]]],
                    [sym("p"), sym("i64"), [sym("hp-get")]],
                    [sym("nxt"), sym("i64"), [sym("+"), sym("p"), sym("totb")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("u<"), sym("nxt"), sym("p")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                    [
                        sym("tailcall"),
                        "rt_w1s_alloc_clo_slow",
                        sym("fn_ptr"),
                        sym("arity"),
                        sym("nenv"),
                        sym("self_val")
                    ]
                ],
                [sym("hp-set"), sym("nxt")],
                [
                    sym("let"),
                    [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 32]],
                    [sym("store"), sym("i64"), sym("pp"), 8, sym("fn_ptr")],
                    [sym("store"), sym("i64"), sym("pp"), 16, sym("arity")],
                    [sym("store"), sym("i64"), sym("pp"), 24, sym("nenv")],
                    [sym("store"), sym("val"), sym("pp"), 32, sym("self_val")],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("nenv")],
                            [sym("storex"), sym("val"), sym("pp"), sym("i"), 8, 40, [None]],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 4]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_alloc_clo_slow",
            [
                [sym("fn_ptr"), sym("i64")],
                [sym("arity"), sym("i64")],
                [sym("nenv"), sym("i64")],
                [sym("self_val"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("nenv"), 0], [sym(">"), sym("nenv"), 67108864]],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("+"), 40, [sym("*"), sym("nenv"), 8]]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 32]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("fn_ptr")],
                [sym("store"), sym("i64"), sym("pp"), 16, sym("arity")],
                [sym("store"), sym("i64"), sym("pp"), 24, sym("nenv")],
                [sym("store"), sym("val"), sym("pp"), 32, sym("self_val")],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nenv")],
                        [sym("storex"), sym("val"), sym("pp"), sym("i"), 8, 40, [None]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 4]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_err_arity_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_arity"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_b_funcall",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("argc"), 1], [sym("tailcall"), "rt_w1s_err_arity_val"]],
            [
                sym("let"),
                [[sym("clo"), sym("val"), [sym("load"), sym("val"), sym("argv"), 0]]],
                [
                    sym("tailcall"),
                    "rt_call_clo",
                    sym("clo"),
                    [sym("-"), sym("argc"), 1],
                    [sym("+"), [sym("ptr->i64"), sym("argv")], 8]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_apply",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("argc"), 2], [sym("tailcall"), "rt_w1s_err_arity_val"]],
            [
                sym("let*"),
                [
                    [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
                    [sym("clo"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("av")], 0]],
                    [
                        sym("tail"),
                        sym("val"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], [sym("-"), sym("argc"), 1], 8, 0]
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_w1s_apply",
                    sym("clo"),
                    sym("tail"),
                    [sym("-"), sym("argc"), 2],
                    [sym("+"), sym("av"), 8],
                    1
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_large_apply_kind",
            [[sym("clo"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("cw"), 7], 4],
                    [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("entry"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4]], 8]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_add"]], [sym("ret"), 1]],
                    [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_mul"]], [sym("ret"), 2]],
                    [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_list"]], [sym("ret"), 3]],
                    [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_vec"]], [sym("ret"), 4]],
                    [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_append"]], [sym("ret"), 5]],
                    [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_string_append"]], [sym("ret"), 6]],
                    [
                        sym("let*"),
                        [
                            [sym("nm"), sym("val"), [sym("call"), "rt_clo_name", sym("clo")]],
                            [
                                sym("m1"),
                                sym("val"),
                                [sym("call"), "rt_str_append2", [sym("data"), "rt_d_w1s_ap_pre"], sym("nm")]
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_fatal_str",
                            [sym("call"), "rt_str_append2", sym("m1"), [sym("data"), "rt_d_w1s_ap_post"]]
                        ]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_apply",
            [
                [sym("clo"), sym("val")],
                [sym("tail"), sym("val")],
                [sym("npfx"), sym("i64")],
                [sym("prefix"), sym("i64")],
                [sym("tick_p"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("=="), [sym("and"), sym("cw"), 7], 4],
                        [sym("u<="), sym("npfx"), 16]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("arity"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4]], 16]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">="), sym("arity"), 0],
                                [sym("<="), sym("arity"), 16],
                                [sym("<="), sym("npfx"), sym("arity")]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("buf_i"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 69800]],
                                    [sym("buf"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]],
                                    [sym("i"), sym("i64"), 0],
                                    [sym("cur"), sym("i64"), [sym("val->i64"), sym("tail")]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("npfx")],
                                    [
                                        sym("storex"),
                                        sym("val"),
                                        sym("buf"),
                                        sym("i"),
                                        8,
                                        0,
                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [
                                    sym("while"),
                                    [sym("and"), [sym("=="), [sym("and"), sym("cur"), 7], 1], [sym("<"), sym("i"), sym("arity")]],
                                    [
                                        sym("storex"),
                                        sym("i64"),
                                        sym("buf"),
                                        sym("i"),
                                        8,
                                        0,
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7]
                                    ],
                                    [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("cur"), 7], [sym("=="), sym("i"), sym("arity")]],
                                    [sym("tailcall"), "rt_call_clo", sym("clo"), sym("arity"), sym("buf_i")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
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

# Part 2 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 5 routines.
# local
def xa_air_rt_w1s_hof_routines_part_02():
    return [
        [
            sym("routine"),
            "rt_w1s_apply_slow",
            [
                [sym("clo"), sym("val")],
                [sym("tail"), sym("val")],
                [sym("npfx"), sym("i64")],
                [sym("prefix"), sym("i64")],
                [sym("tick_p"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("cnt"), sym("i64"), sym("npfx")],
                    [sym("cur"), sym("val"), sym("tail")],
                    [sym("kind"), sym("i64"), 0],
                    [
                        sym("do_tick"),
                        sym("b1"),
                        [sym("and"), [sym("!="), sym("tick_p"), 0], [sym("=="), [sym("tc-load"), sym("sandbox")], 2]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("cnt"), 1030],
                    [sym("set!"), sym("kind"), [sym("call"), "rt_w1s_large_apply_kind", sym("clo")]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("not"), sym("do_tick")], [sym("u<="), sym("cnt"), 1030]],
                    [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("val->i64"), sym("cur")]]],
                        [
                            sym("while"),
                            [sym("and"), [sym("=="), [sym("and"), sym("c"), 7], 1], [sym("<"), sym("cnt"), 1030]],
                            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                            [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15]]
                        ],
                        [sym("set!"), sym("cur"), [sym("i64->val"), sym("c")]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [sym("if"), sym("do_tick"), [sym("call-void"), "rt_w1s_sb_tick"]],
                    [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                    [
                        sym("if"),
                        [sym("=="), sym("cnt"), 1031],
                        [sym("set!"), sym("kind"), [sym("call"), "rt_w1s_large_apply_kind", sym("clo")]]
                    ],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("val->i64"), sym("cur")], 7],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_aplist"], [sym("val->i64"), sym("cur")]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("cnt"), 33554432],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), [sym("and"), sym("cw"), 7], 4], [sym("<="), sym("cnt"), 16]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("arity"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4]], 16]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("arity"), 0], [sym("=="), sym("arity"), sym("cnt")]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("buf_i"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 69800]],
                                        [sym("buf"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]],
                                        [sym("i"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("npfx")],
                                        [
                                            sym("storex"),
                                            sym("val"),
                                            sym("buf"),
                                            sym("i"),
                                            8,
                                            0,
                                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ],
                                    [sym("set!"), sym("cur"), sym("tail")],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("cnt")],
                                        [
                                            sym("storex"),
                                            sym("val"),
                                            sym("buf"),
                                            sym("i"),
                                            8,
                                            0,
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("cur"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ],
                                    [sym("tailcall"), "rt_call_clo", sym("clo"), sym("cnt"), sym("buf_i")]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("totb"), sym("i64"), [sym("+"), 16, [sym("*"), sym("cnt"), 8]]],
                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                        [sym("vec"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5]]],
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                    [sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                            [sym("u<"), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]],
                                [sym("c"), sym("i64"), [sym("val->i64"), sym("tail")]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("npfx")],
                                [
                                    sym("storex"),
                                    sym("val"),
                                    sym("dst"),
                                    sym("i"),
                                    8,
                                    0,
                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("cnt")],
                                [
                                    sym("storex"),
                                    sym("i64"),
                                    sym("dst"),
                                    sym("i"),
                                    8,
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 7]
                                ],
                                [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("npfx")],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("+"), sym("p"), 16], [sym("*"), sym("i"), 8]],
                                    [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8, 0]]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("set!"), sym("cur"), sym("tail")],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("cnt")],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("+"), sym("p"), 16], [sym("*"), sym("i"), 8]],
                                    [
                                        sym("val->i64"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("cur"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("kind"), 1],
                        [sym("tailcall"), "rt_variadic_add", sym("vec"), sym("cnt"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("kind"), 2],
                        [sym("tailcall"), "rt_variadic_mul", sym("vec"), sym("cnt"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("kind"), 3],
                        [sym("tailcall"), "rt_variadic_list", sym("vec"), sym("cnt"), 0]
                    ],
                    [sym("if"), [sym("=="), sym("kind"), 4], [sym("ret"), sym("vec")]],
                    [
                        sym("if"),
                        [sym("=="), sym("kind"), 5],
                        [sym("tailcall"), "rt_variadic_append", sym("vec"), sym("cnt"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("kind"), 6],
                        [sym("tailcall"), "rt_variadic_string_append", sym("vec"), sym("cnt"), 0]
                    ],
                    [sym("tailcall"), "rt_call_clo_vec", sym("clo"), sym("vec")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_apply_tp",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_b_apply", sym("argc"), sym("argv")]
        ],
        [
            sym("routine"),
            "rt_b_caar",
            [[sym("p"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("p")]]],
                [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), [None]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 1], [sym("tailcall"), "rt_b_car", sym("p")]],
                [
                    sym("let*"),
                    [
                        [sym("inner"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1]], 8]],
                        [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
                    ],
                    [sym("if"), [sym("=="), sym("w2"), 7], [sym("ret"), [None]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("w2"), 7], 1], [sym("tailcall"), "rt_b_car", sym("inner")]],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1]], 8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_cadr",
            [[sym("p"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("p")]]],
                [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), [None]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 1], [sym("tailcall"), "rt_b_cdr", sym("p")]],
                [
                    sym("let*"),
                    [
                        [
                            sym("inner"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1]], 16]
                        ],
                        [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
                    ],
                    [sym("if"), [sym("=="), sym("w2"), 7], [sym("ret"), [None]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("w2"), 7], 1], [sym("tailcall"), "rt_b_car", sym("inner")]],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1]], 8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_cdar",
            [[sym("p"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("p")]]],
                [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), [None]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 1], [sym("tailcall"), "rt_b_car", sym("p")]],
                [
                    sym("let*"),
                    [
                        [sym("inner"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1]], 8]],
                        [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
                    ],
                    [sym("if"), [sym("=="), sym("w2"), 7], [sym("ret"), [None]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("w2"), 7], 1], [sym("tailcall"), "rt_b_cdr", sym("inner")]],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1]], 16]]
                ]
            ]
        ]
    ]

# Part 3 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 7 routines.
# local
def xa_air_rt_w1s_hof_routines_part_03():
    return [
        [
            sym("routine"),
            "rt_b_cddr",
            [[sym("p"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("p")]]],
                [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), [None]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 1], [sym("tailcall"), "rt_b_cdr", sym("p")]],
                [
                    sym("let*"),
                    [
                        [
                            sym("inner"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1]], 16]
                        ],
                        [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
                    ],
                    [sym("if"), [sym("=="), sym("w2"), 7], [sym("ret"), [None]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("w2"), 7], 1], [sym("tailcall"), "rt_b_cdr", sym("inner")]],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1]], 16]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_member_slow",
            [[sym("x"), sym("val")], [sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("cur"), sym("val"), sym("lst")],
                    [sym("is_sb"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2]]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [sym("if"), sym("is_sb"), [sym("call-void"), "rt_w1s_sb_tick"]],
                    [
                        sym("let"),
                        [
                            [
                                sym("hd"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_key_eq", sym("x"), sym("hd")], 0],
                            [sym("ret"), sym("cur")]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                    ]
                ],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_member",
            [[sym("x"), sym("val")], [sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("xw"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("xw"), 7]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("and"),
                            [sym("!="), sym("tg"), 3],
                            [sym("and"), [sym("!="), sym("tg"), 0], [sym("!="), sym("tg"), 7]]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1s_member_slow", sym("x"), sym("lst")]
                ],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]]],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7]],
                                sym("xw")
                            ],
                            [sym("ret"), [sym("i64->val"), sym("cur")]]
                        ],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ]
                    ],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_assoc_slow",
            [[sym("key"), sym("val")], [sym("alist"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("cur"), sym("val"), sym("alist")],
                    [sym("is_sb"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2]]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [sym("if"), sym("is_sb"), [sym("call-void"), "rt_w1s_sb_tick"]],
                    [
                        sym("let"),
                        [
                            [
                                sym("entry"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), [sym("val->i64"), sym("entry")], 7], 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ek"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("entry")], 1]], 8]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("call"), "rt_w1d_key_eq", sym("key"), sym("ek")], 0],
                                    [sym("ret"), sym("entry")]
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
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_assoc",
            [[sym("key"), sym("val")], [sym("alist"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("and"),
                            [sym("!="), sym("tg"), 3],
                            [sym("and"), [sym("!="), sym("tg"), 0], [sym("!="), sym("tg"), 7]]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1s_assoc_slow", sym("key"), sym("alist")]
                ],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), [sym("val->i64"), sym("alist")]]],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ew"),
                                    sym("i64"),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), [sym("-"), sym("ew"), 1], 7], 0],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                        sym("kw")
                                    ],
                                    [sym("ret"), [sym("i64->val"), sym("ew")]]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ]
                    ],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_rev_copy_slow",
            [[sym("lst"), sym("val")], [sym("acc_in"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("cur"), sym("val"), sym("lst")],
                    [sym("acc"), sym("val"), sym("acc_in")],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_sandbox_tick"],
                        [
                            sym("while"),
                            [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                            [sym("call-void"), "rt_sandbox_tick"],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("hd"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                    ],
                                    [
                                        sym("tl"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                    ]
                                ],
                                [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("hd"), sym("acc")]],
                                [sym("set!"), sym("cur"), sym("tl")]
                            ]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("hd"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                            ],
                            [
                                sym("tl"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                            ]
                        ],
                        [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("hd"), sym("acc")]],
                        [sym("tailcall"), "rt_w1s_rev_copy", sym("tl"), sym("acc")]
                    ]
                ],
                [sym("ret"), sym("acc")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_rev_copy",
            [[sym("lst"), sym("val")], [sym("acc_in"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_w1s_rev_copy_slow", sym("lst"), sym("acc_in")]
            ],
            [
                sym("let"),
                [
                    [sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]],
                    [sym("acc"), sym("i64"), [sym("val->i64"), sym("acc_in")]],
                    [sym("wp"), sym("i64"), [sym("hp-get")]],
                    [sym("lim"), sym("i64"), [sym("hl-get")]]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("lim"), 24],
                    [sym("tailcall"), "rt_w1s_rev_copy_slow", sym("lst"), sym("acc_in")]
                ],
                [
                    sym("let"),
                    [[sym("slim"), sym("i64"), [sym("-"), sym("lim"), 24]]],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), sym("cur"), 7], 1],
                        [
                            sym("if"),
                            [sym("u>"), sym("wp"), sym("slim")],
                            [
                                sym("progn"),
                                [sym("hp-set"), sym("wp")],
                                [
                                    sym("tailcall"),
                                    "rt_w1s_rev_copy_slow",
                                    [sym("i64->val"), sym("cur")],
                                    [sym("i64->val"), sym("acc")]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7]],
                                [sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15]],
                                [sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("wp")]]
                            ],
                            [sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                            [sym("store"), sym("i64"), sym("wpp"), 8, sym("hd")],
                            [sym("store"), sym("i64"), sym("wpp"), 16, sym("acc")],
                            [sym("set!"), sym("acc"), [sym("or"), sym("wp"), 1]],
                            [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 24]],
                            [sym("set!"), sym("cur"), sym("tl")]
                        ]
                    ],
                    [sym("hp-set"), sym("wp")],
                    [sym("ret"), [sym("i64->val"), sym("acc")]]
                ]
            ]
        ]
    ]

# Part 4 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 3 routines.
# local
def xa_air_rt_w1s_hof_routines_part_04():
    return [
        [
            sym("routine"),
            "rt_fbip_reverse",
            [[sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("c0"), sym("i64"), [sym("val->i64"), sym("lst")]]],
                [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("c0"), 1], 7], 0], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_b_reverse", sym("lst")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("c1"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c0")], 15]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("c1"), 7], [sym("ret"), sym("lst")]],
                    [
                        sym("let*"),
                        [
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                            [sym("lo"), sym("i64"), [sym("select"), [sym("u<="), sym("ab"), sym("ns")], sym("ns"), sym("ab")]]
                        ],
                        [
                            sym("if"),
                            [sym("u>="), sym("lo"), sym("ne")],
                            [sym("tailcall"), "rt_w1s_rev_copy", sym("lst"), [None]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("lo1"), sym("i64"), [sym("+"), sym("lo"), 1]],
                                [sym("span"), sym("i64"), [sym("-"), sym("ne"), sym("lo")]]
                            ],
                            [
                                sym("if"),
                                [sym("u>="), [sym("-"), sym("c0"), sym("lo1")], sym("span")],
                                [sym("tailcall"), "rt_w1s_rev_copy", sym("lst"), [None]]
                            ],
                            [sym("store"), sym("ptr"), [sym("i64->ptr"), sym("c0")], 15, [sym("i64->ptr"), 7]],
                            [
                                sym("let"),
                                [[sym("d1"), sym("i64"), [sym("-"), sym("c1"), sym("lo1")]]],
                                [sym("if"), [sym("!="), [sym("and"), sym("d1"), 7], 0], [sym("ret"), sym("lst")]],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("d1"), sym("span")],
                                    [sym("tailcall"), "rt_w1s_rev_copy", [sym("i64->val"), sym("c1")], sym("lst")]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("c2"),
                                            sym("i64"),
                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 15]]
                                        ]
                                    ],
                                    [sym("store"), sym("ptr"), [sym("i64->ptr"), sym("c1")], 15, [sym("i64->ptr"), sym("c0")]],
                                    [sym("if"), [sym("=="), sym("c2"), 7], [sym("ret"), [sym("i64->val"), sym("c1")]]],
                                    [
                                        sym("let"),
                                        [[sym("d2"), sym("i64"), [sym("-"), sym("c2"), sym("lo1")]]],
                                        [sym("if"), [sym("!="), [sym("and"), sym("d2"), 7], 0], [sym("ret"), [sym("i64->val"), sym("c1")]]],
                                        [
                                            sym("if"),
                                            [sym("u>="), sym("d2"), sym("span")],
                                            [sym("tailcall"), "rt_w1s_rev_copy", [sym("i64->val"), sym("c2")], [sym("i64->val"), sym("c1")]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("c3"), sym("ptr"), [sym("load"), sym("ptr"), [sym("i64->ptr"), sym("c2")], 15]]],
                                            [sym("store"), sym("ptr"), [sym("i64->ptr"), sym("c2")], 15, [sym("i64->ptr"), sym("c1")]],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("ptr->i64"), sym("c3")], 7],
                                                [sym("ret"), [sym("i64->val"), sym("c2")]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("cur"), sym("ptr"), sym("c3")], [sym("acc"), sym("ptr"), [sym("i64->ptr"), sym("c2")]]],
                                                [
                                                    sym("while"),
                                                    [sym("=="), 1, 1],
                                                    [
                                                        sym("let"),
                                                        [[sym("da"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur")], sym("lo1")]]],
                                                        [
                                                            sym("if"),
                                                            [sym("!="), [sym("and"), sym("da"), 7], 0],
                                                            [sym("ret"), [sym("i64->val"), [sym("ptr->i64"), sym("acc")]]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("u>="), sym("da"), sym("span")],
                                                            [
                                                                sym("tailcall"),
                                                                "rt_w1s_rev_copy",
                                                                [sym("i64->val"), [sym("ptr->i64"), sym("cur")]],
                                                                [sym("i64->val"), [sym("ptr->i64"), sym("acc")]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("let"),
                                                            [[sym("ca"), sym("ptr"), [sym("load"), sym("ptr"), sym("cur"), 15]]],
                                                            [sym("store"), sym("ptr"), sym("cur"), 15, sym("acc")],
                                                            [
                                                                sym("let"),
                                                                [[sym("db"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("ca")], sym("lo1")]]],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), [sym("and"), sym("db"), 7], 0],
                                                                    [sym("ret"), [sym("i64->val"), [sym("ptr->i64"), sym("cur")]]]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("u>="), sym("db"), sym("span")],
                                                                    [
                                                                        sym("tailcall"),
                                                                        "rt_w1s_rev_copy",
                                                                        [sym("i64->val"), [sym("ptr->i64"), sym("ca")]],
                                                                        [sym("i64->val"), [sym("ptr->i64"), sym("cur")]]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("let"),
                                                                    [[sym("cb"), sym("ptr"), [sym("load"), sym("ptr"), sym("ca"), 15]]],
                                                                    [sym("store"), sym("ptr"), sym("ca"), 15, sym("cur")],
                                                                    [sym("set!"), sym("acc"), sym("ca")],
                                                                    [sym("set!"), sym("cur"), sym("cb")]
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
        [
            sym("routine"),
            "rt_fbip_vec_set",
            [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
            ],
            [
                sym("let"),
                [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wv"), 7], 5],
                    [sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
                ],
                [
                    sym("let"),
                    [[sym("obj"), sym("i64"), [sym("-"), sym("wv"), 5]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 248], 104],
                        [sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                            [sym("lo"), sym("i64"), [sym("if"), [sym("u>"), sym("ab"), sym("ns")], sym("ab"), sym("ns")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>="), sym("lo"), sym("ne")],
                                [sym("u>="), [sym("-"), sym("obj"), sym("lo")], [sym("-"), sym("ne"), sym("lo")]]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("ab"), 0],
                                        [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                        [
                                            sym("or"),
                                            [sym("=="), [sym("tc-load"), sym("sandbox")], 0],
                                            [sym("=="), [sym("tc-load"), sym("sandbox")], 3]
                                        ],
                                        [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                                        [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                                    ],
                                    [sym("tailcall"), "rt_w1s_fbip_vec_set_old", sym("v"), sym("idx"), sym("val_v")]
                                ],
                                [sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
                            ]
                        ],
                        [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                        [
                            sym("let*"),
                            [
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]]
                            ],
                            [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("i"), 0], [sym(">="), sym("i"), sym("n")]],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("obj")], sym("i"), 8, 16, sym("val_v")],
                            [sym("ret"), sym("v")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_fbip_vec_set_old",
            [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                        [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]]
                    ],
                    [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("i"), 0], [sym(">="), sym("i"), sym("n")]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("slot"), sym("i64"), [sym("+"), [sym("+"), sym("obj"), 16], [sym("shl"), sym("i"), 3]]],
                            [sym("ow"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]],
                            [sym("otg"), sym("i64"), [sym("and"), sym("ow"), 7]],
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<"), [sym("-"), sym("otg"), 1], 6],
                                [
                                    sym("u<"),
                                    [sym("-"), [sym("-"), sym("ow"), sym("otg")], sym("ns")],
                                    [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("val"), [sym("i64->ptr"), sym("slot")], 0, sym("val_v")],
                                [sym("ret"), sym("v")]
                            ]
                        ],
                        [sym("call-void"), "rt_rem_slot", sym("slot"), [sym("val->i64"), sym("val_v")]],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ]
    ]

# Part 5 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: compact `rt_apply_list_plain`.
# local
def xa_air_rt_w1s_hof_routines_part_05():
    return [
        [
            sym("routine"),
            "rt_apply_list_plain",
            [[sym("clo"), sym("val")], [sym("args"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("cw"), 7], 4],
                    [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("cnt"), sym("i64"), 0], [sym("cur"), sym("val"), sym("args")]],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                        [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                        [
                            sym("if"),
                            [sym("=="), sym("cnt"), 1031],
                            [
                                sym("let*"),
                                [
                                    [sym("nm"), sym("val"), [sym("call"), "rt_clo_name", sym("clo")]],
                                    [
                                        sym("m1"),
                                        sym("val"),
                                        [sym("call"), "rt_str_append2", [sym("data"), "rt_d_w1s_ap_pre"], sym("nm")]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_fatal_str",
                                    [sym("call"), "rt_str_append2", sym("m1"), [sym("data"), "rt_d_w1s_ap_post"]]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("val->i64"), sym("cur")], 7],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_aplist"], [sym("val->i64"), sym("cur")]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<="), sym("cnt"), 16],
                        [
                            sym("let"),
                            [
                                [
                                    sym("arity"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4]], 16]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("arity"), 0], [sym("=="), sym("arity"), sym("cnt")]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("buf_i"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 69800]],
                                        [sym("buf"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]],
                                        [sym("i"), sym("i64"), 0]
                                    ],
                                    [sym("set!"), sym("cur"), sym("args")],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("cnt")],
                                        [
                                            sym("storex"),
                                            sym("val"),
                                            sym("buf"),
                                            sym("i"),
                                            8,
                                            0,
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("cur"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ],
                                    [sym("tailcall"), "rt_call_clo", sym("clo"), sym("cnt"), sym("buf_i")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("+"), 16, [sym("*"), sym("cnt"), 8]]],
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("vec"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5]]],
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                        [sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                [sym("u<"), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]],
                                    [sym("c"), sym("i64"), [sym("val->i64"), sym("args")]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("cnt")],
                                    [
                                        sym("storex"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("i"),
                                        8,
                                        0,
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 7]
                                    ],
                                    [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("set!"), sym("cur"), sym("args")],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("cnt")],
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("+"), sym("p"), 16], [sym("*"), sym("i"), 8]],
                                        [
                                            sym("val->i64"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("cur"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_call_clo_vec", sym("clo"), sym("vec")]
                    ]
                ]
            ]
        ]
    ]

# Assembles the hof-routines Alien-S v2 routine bundle by appending its 5 decomposed parts.
def xa_air_rt_w1s_hof_routines():
    return append(
        xa_air_rt_w1s_hof_routines_part_01(),
        xa_air_rt_w1s_hof_routines_part_02(),
        xa_air_rt_w1s_hof_routines_part_03(),
        xa_air_rt_w1s_hof_routines_part_04(),
        xa_air_rt_w1s_hof_routines_part_05()
    )

# Part 1 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
# local
def xa_air_rt_w1s_proc_routines_part_01():
    return [
        [
            sym("routine"),
            "rt_w1s_proc_lock",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_lock"]]]],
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
        ],
        [
            sym("routine"),
            "rt_w1s_proc_unlock",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_lock"]], 0, 0]
        ]
    ]

# Part 2 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
# local
def xa_air_rt_w1s_proc_routines_part_02():
    return [
        [
            sym("routine"),
            "rt_b_proc_spawn",
            [[sym("argv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("argv")], 7], 1],
                [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("av_stk"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2064]]],
                    [sym("av_buf"), sym("i64"), [sym("call"), "rt_w1s_argv_build", sym("argv"), sym("av_stk")]]
                ],
                [
                    sym("let"),
                    [
                        [sym("slot_idx"), sym("i64"), -1],
                        [sym("handle_i"), sym("i64"), 0],
                        [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_proc_tab"]]
                    ],
                    [sym("call-void"), "rt_w1s_proc_lock"],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 64],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 5]]], 0],
                                    0
                                ],
                                [sym("progn"), [sym("set!"), sym("slot_idx"), sym("i")], [sym("break")]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("slot_idx"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1s_proc_unlock"],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_full"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_generation"]]],
                            [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("u>="), sym("gen"), 281474976710655],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_full"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1]],
                        [sym("store"), sym("i64"), sym("gp"), 0, sym("gen")],
                        [sym("set!"), sym("handle_i"), [sym("or"), [sym("shl"), sym("gen"), 6], sym("slot_idx")]],
                        [
                            sym("let"),
                            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]]]],
                            [sym("store"), sym("i64"), sym("sp"), 0, -1],
                            [sym("store"), sym("i64"), sym("sp"), 8, 0],
                            [sym("store"), sym("i64"), sym("sp"), 16, -1],
                            [sym("store"), sym("i64"), sym("sp"), 24, -1]
                        ]
                    ],
                    [sym("call-void"), "rt_w1s_proc_unlock"],
                    [
                        sym("let*"),
                        [
                            [sym("p_in"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("p_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_in"), 524288]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("r1"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_lock"],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]],
                                    0,
                                    0
                                ],
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_out"), 524288]]],
                            [
                                sym("if"),
                                [sym("<"), sym("r2"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("sys-void"),
                                        sym("close"),
                                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0]]
                                    ],
                                    [
                                        sym("sys-void"),
                                        sym("close"),
                                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4]]
                                    ],
                                    [sym("call-void"), "rt_w1s_proc_lock"],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]],
                                        0,
                                        0
                                    ],
                                    [sym("call-void"), "rt_w1s_proc_unlock"],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("in_rd"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0]]
                                ],
                                [
                                    sym("in_wr"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4]]
                                ],
                                [
                                    sym("out_rd"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 0]]
                                ],
                                [
                                    sym("out_wr"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 4]]
                                ],
                                [sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 17, 0, 0, 0, 0]]
                            ],
                            [
                                sym("impl"),
                                [
                                    sym("darwin"),
                                    [
                                        sym("set!"),
                                        sym("pid"),
                                        [
                                            sym("call"),
                                            "rt_pal_spawn_exec_search",
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0],
                                            sym("av_buf"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0],
                                            sym("in_rd"),
                                            sym("out_wr"),
                                            -1
                                        ]
                                    ]
                                ],
                                [sym("portable")]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("pid"), 0],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("close"), sym("in_rd")],
                                    [sym("sys-void"), sym("close"), sym("in_wr")],
                                    [sym("sys-void"), sym("close"), sym("out_rd")],
                                    [sym("sys-void"), sym("close"), sym("out_wr")],
                                    [sym("call-void"), "rt_w1s_proc_lock"],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]],
                                        0,
                                        0
                                    ],
                                    [sym("call-void"), "rt_w1s_proc_unlock"],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("pid"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0]],
                                        [
                                            sym("envp"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                                        ],
                                        [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]]
                                    ],
                                    [sym("call-void"), "rt_w1s_sig_dfl_child"],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("in_rd"), 0],
                                        [sym("sys-void"), sym("fcntl"), 0, 2, 0],
                                        [sym("sys-void"), sym("dup3"), sym("in_rd"), 0, 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("out_wr"), 1],
                                        [sym("sys-void"), sym("fcntl"), 1, 2, 0],
                                        [sym("sys-void"), sym("dup3"), sym("out_wr"), 1, 0]
                                    ],
                                    [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
                                    [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
                                    [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
                                    [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
                                    [
                                        sym("let"),
                                        [[sym("has_slash"), sym("i64"), 0], [sym("clen"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [
                                                sym("and"),
                                                [sym("<"), sym("clen"), 480],
                                                [
                                                    sym("!="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                                                    0
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                                                    47
                                                ],
                                                [sym("set!"), sym("has_slash"), 1]
                                            ],
                                            [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("has_slash"), 0],
                                            [sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("clen"), 0],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("call-void"),
                                                        "rt_w1s_exec_try_pfx",
                                                        [sym("data"), "rt_d_w1s_usrbin"],
                                                        sym("cmd0"),
                                                        sym("pbuf"),
                                                        sym("av_buf"),
                                                        sym("envp")
                                                    ],
                                                    [
                                                        sym("call-void"),
                                                        "rt_w1s_exec_try_pfx",
                                                        [sym("data"), "rt_d_w1s_bin"],
                                                        sym("cmd0"),
                                                        sym("pbuf"),
                                                        sym("av_buf"),
                                                        sym("envp")
                                                    ],
                                                    [
                                                        sym("call-void"),
                                                        "rt_w1s_exec_try_pfx",
                                                        [sym("data"), "rt_d_w1s_usrlocbin"],
                                                        sym("cmd0"),
                                                        sym("pbuf"),
                                                        sym("av_buf"),
                                                        sym("envp")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_pspawn_pre"]],
                                        [sym("call-void"), "rt_write_all", 2, sym("cmd0"), sym("clen")],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("has_slash"), 0],
                                            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_sexec_post2"]],
                                            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_sexec_post"]]
                                        ],
                                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_nl"]],
                                        [sym("sys-void"), sym("exit_group"), 127]
                                    ]
                                ]
                            ],
                            [sym("sys-void"), sym("close"), sym("in_rd")],
                            [sym("sys-void"), sym("close"), sym("out_wr")],
                            [sym("call-void"), "rt_w1s_proc_lock"],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]]]],
                                [sym("store"), sym("i64"), sym("sp"), 8, sym("pid")],
                                [sym("store"), sym("i64"), sym("sp"), 16, sym("in_wr")],
                                [sym("store"), sym("i64"), sym("sp"), 24, sym("out_rd")],
                                [sym("store"), sym("i64"), sym("sp"), 0, sym("handle_i")]
                            ],
                            [sym("call-void"), "rt_w1s_proc_unlock"],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("handle_i"), 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 3 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
# local
def xa_air_rt_w1s_proc_routines_part_03():
    return [
        [
            sym("routine"),
            "rt_b_proc_write",
            [[sym("h"), sym("val")], [sym("data"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("let"),
                [
                    [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("data")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]]],
                    [
                        sym("if"),
                        [sym("<"), sym("hi"), 64],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("hi"), 63], 5]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("dw"), 7],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_lock"],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w1s_proc_unlock"],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("old_fd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]]],
                                    [sym("store"), sym("i64"), sym("sp"), 16, -1],
                                    [sym("call-void"), "rt_w1s_proc_unlock"],
                                    [sym("if"), [sym(">="), sym("old_fd"), 0], [sym("sys-void"), sym("close"), sym("old_fd")]],
                                    [sym("ret"), [sym("true")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("dw"), 7], 2],
                            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                        ],
                        [sym("call-void"), "rt_w1s_proc_lock"],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("fd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]]],
                            [
                                sym("if"),
                                [sym("<"), sym("fd"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1s_proc_unlock"],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [
                                    sym("if"),
                                    [sym("<"), sym("dupfd"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("so"), sym("i64"), [sym("-"), sym("dw"), 2]],
                                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                                        [
                                            sym("rc"),
                                            sym("i64"),
                                            [sym("call"), "rt_w1s_write_all_chk", sym("dupfd"), [sym("+"), sym("so"), 16], sym("slen")]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("close"), sym("dupfd")],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("rc"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                    ],
                                    [sym("ret"), [sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_proc_read_line",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]]],
                    [
                        sym("if"),
                        [sym("<"), sym("hi"), 64],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("hi"), 63], 5]]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w1s_proc_lock"],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("fd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]]],
                            [
                                sym("if"),
                                [sym("<"), sym("fd"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1s_proc_unlock"],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("shr"), sym("fd"), 32], 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1s_proc_unlock"],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rl_toolarge"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [
                                    sym("if"),
                                    [sym("<"), sym("dupfd"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
                                        0,
                                        [sym("+"), sym("dupfd"), 1]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("line"), sym("val"), [sym("call"), "rt_w1s_fd_read_line", sym("dupfd"), sym("hi")]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                        [sym("sys-void"), sym("close"), sym("dupfd")],
                                        [sym("ret"), sym("line")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 4 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
# local
def xa_air_rt_w1s_proc_routines_part_04():
    return [
        [
            sym("routine"),
            "rt_b_proc_wait",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]]],
                    [
                        sym("if"),
                        [sym("<"), sym("hi"), 64],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("hi"), 63], 5]]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w1s_proc_lock"],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("pid"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                                [sym("in_w"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                [sym("out_raw"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]],
                                [
                                    sym("out_r"),
                                    sym("i64"),
                                    [sym("if"), [sym("<"), sym("out_raw"), 0], -1, [sym("and"), sym("out_raw"), 2147483647]]
                                ]
                            ],
                            [sym("store"), sym("i64"), sym("sp"), 0, -1],
                            [sym("store"), sym("i64"), sym("sp"), 8, 0],
                            [sym("store"), sym("i64"), sym("sp"), 16, -1],
                            [sym("store"), sym("i64"), sym("sp"), 24, -1],
                            [sym("call-void"), "rt_w1s_proc_unlock"],
                            [sym("if"), [sym(">="), sym("in_w"), 0], [sym("sys-void"), sym("close"), sym("in_w")]],
                            [
                                sym("let"),
                                [
                                    [sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                    [sym("wrc"), sym("i64"), 0],
                                    [sym("reaped"), sym("i64"), 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0, 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("out_r"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("dbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048]]],
                                            [sym("pfd"), sym("ptr"), [sym("alloca"), 8]],
                                            [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                                            [sym("poll_ms"), sym("i64"), 5]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("=="), 1, 1],
                                            [sym("set!"), sym("wrc"), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 1, 0]],
                                            [sym("if"), [sym("=="), sym("wrc"), -4], [sym("continue")]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("wrc"), 0],
                                                [sym("progn"), [sym("set!"), sym("reaped"), 1], [sym("break")]]
                                            ],
                                            [sym("store"), sym("i32"), sym("pfd"), 0, [sym("trunc"), sym("i32"), sym("out_r")]],
                                            [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), 1]],
                                            [sym("store"), sym("i16"), sym("pfd"), 6, [sym("trunc"), sym("i16"), 0]],
                                            [sym("store"), sym("i64"), sym("ts"), 0, 0],
                                            [sym("store"), sym("i64"), sym("ts"), 8, [sym("*"), sym("poll_ms"), 1000000]],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("prc"),
                                                        sym("i64"),
                                                        [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1, [sym("ptr->i64"), sym("ts")], 0, 8]
                                                    ]
                                                ],
                                                [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
                                                [sym("if"), [sym("<"), sym("prc"), 0], [sym("break")]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("prc"), 0],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym("<"), sym("poll_ms"), 50],
                                                            [
                                                                sym("progn"),
                                                                [sym("set!"), sym("poll_ms"), [sym("+"), sym("poll_ms"), sym("poll_ms")]],
                                                                [sym("if"), [sym(">"), sym("poll_ms"), 50], [sym("set!"), sym("poll_ms"), 50]]
                                                            ]
                                                        ],
                                                        [sym("continue")]
                                                    ]
                                                ],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("rev"),
                                                            sym("i64"),
                                                            [sym("and"), [sym("sext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym("=="), [sym("and"), sym("rev"), 1], 0], [sym("break")]],
                                                    [sym("set!"), sym("poll_ms"), 5],
                                                    [
                                                        sym("let"),
                                                        [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("out_r"), sym("dbuf"), 2048]]],
                                                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("break")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("sys-void"), sym("close"), sym("out_r")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("reaped"), 0],
                                    [
                                        sym("while"),
                                        [sym("=="), 1, 1],
                                        [sym("set!"), sym("wrc"), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0]],
                                        [sym("if"), [sym("!="), sym("wrc"), -4], [sym("break")]]
                                    ]
                                ],
                                [sym("call-void"), "rt_w1s_proc_lock"],
                                [sym("store"), sym("i64"), sym("sp"), 0, 0],
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [
                                    sym("if"),
                                    [sym("<"), sym("wrc"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("status"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wst")], 0]],
                                                65535
                                            ]
                                        ],
                                        [sym("sig"), sym("i64"), [sym("and"), sym("status"), 127]],
                                        [
                                            sym("code"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("sig"), 0],
                                                [sym("and"), [sym("shr"), sym("status"), 8], 255],
                                                [sym("+"), 128, sym("sig")]
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("code"), 3]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Assembles the proc-routines Alien-S v2 routine bundle by appending its 4 decomposed parts.
def xa_air_rt_w1s_proc_routines():
    return append(
        xa_air_rt_w1s_proc_routines_part_01(),
        xa_air_rt_w1s_proc_routines_part_02(),
        xa_air_rt_w1s_proc_routines_part_03(),
        xa_air_rt_w1s_proc_routines_part_04()
    )

# Part 1 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 10 routines.
# local
def xa_air_rt_w1s_cli_routines_part_01():
    return [
        [
            sym("routine"),
            "rt_cli_file_arg",
            [[sym("path_cstr"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("p"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("path_cstr")]]],
                [sym("tailcall"), "rt_b_read_file", sym("p")]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_aln_file_arg",
            [[sym("path_cstr"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("path_cstr")]],
                    [sym("src"), sym("val"), [sym("call"), "rt_b_read_file", sym("p")]]
                ],
                [sym("tailcall"), "rt_parse_lisp", sym("src")]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_aln_manifest_val",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("content"), sym("val"), [sym("call"), "rt_b_read_file", sym("path")]],
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("content")], 2]], 8]
                    ],
                    [sym("pos"), sym("i64"), 0],
                    [sym("acc"), sym("val"), [None]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("slen")],
                    [
                        sym("let*"),
                        [
                            [sym("base"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("content")], 2], 16]],
                            [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
                            [sym("eol"), sym("i64"), sym("pos")]
                        ],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("<"), sym("eol"), sym("slen")],
                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), sym("eol")]], 10]
                            ],
                            [sym("set!"), sym("eol"), [sym("+"), sym("eol"), 1]]
                        ],
                        [
                            sym("let"),
                            [[sym("ls"), sym("i64"), sym("pos")], [sym("le"), sym("i64"), sym("eol")]],
                            [
                                sym("set!"),
                                sym("pos"),
                                [sym("if"), [sym("<"), sym("eol"), sym("slen")], [sym("+"), sym("eol"), 1], sym("eol")]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("ls"), sym("le")],
                                [
                                    sym("let"),
                                    [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), sym("ls")]]]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("c"), 32], [sym("=="), sym("c"), 9], [sym("=="), sym("c"), 13]],
                                        [sym("set!"), sym("ls"), [sym("+"), sym("ls"), 1]],
                                        [sym("break")]
                                    ]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym(">"), sym("le"), sym("ls")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("c"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), [sym("-"), sym("le"), 1]]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("c"), 32], [sym("=="), sym("c"), 9], [sym("=="), sym("c"), 13]],
                                        [sym("set!"), sym("le"), [sym("-"), sym("le"), 1]],
                                        [sym("break")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("<"), sym("ls"), sym("le")],
                                    [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), sym("ls")]], 35]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("fname"),
                                            sym("val"),
                                            [
                                                sym("call"),
                                                "rt_b_substring",
                                                sym("content"),
                                                [sym("fix-word"), [sym("shl"), sym("ls"), 3]],
                                                [sym("fix-word"), [sym("shl"), sym("le"), 3]]
                                            ]
                                        ],
                                        [sym("fsrc"), sym("val"), [sym("call"), "rt_b_read_file", sym("fname")]],
                                        [sym("forms"), sym("val"), [sym("call"), "rt_parse_lisp", sym("fsrc")]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("=="), [sym("and"), [sym("val->i64"), sym("forms")], 7], 1],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("pobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("forms")], 1]],
                                                [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pobj")], 8]],
                                                [sym("tl"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pobj")], 16]]
                                            ],
                                            [sym("set!"), sym("forms"), sym("tl")],
                                            [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("hd"), sym("acc")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_b_reverse", sym("acc")]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_aln_manifest",
            [[sym("path_cstr"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("p"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("path_cstr")]]],
                [sym("tailcall"), "rt_cli_aln_manifest_val", sym("p")]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_cstr_eq_str",
            [[sym("cstr"), sym("i64")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("cstr"), 0], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("sobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sobj"), 16]]],
                    [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cstr")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("cc"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cp"), sym("i")]]]],
                        [
                            sym("if"),
                            [sym("!="), sym("cc"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]],
                            [sym("ret"), 0]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cp"), sym("slen")]], 0],
                    [sym("ret"), 1],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_validate_u64",
            [[sym("val_cstr"), sym("i64")], [sym("max_v"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("val_cstr"), 0], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("val_cstr")]],
                    [sym("acc"), sym("i64"), 0],
                    [sym("n"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("n")]]]],
                        [sym("if"), [sym("=="), sym("c"), 0], [sym("break")]],
                        [sym("if"), [sym("or"), [sym("<"), sym("c"), 48], [sym(">"), sym("c"), 57]], [sym("ret"), 0]],
                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]],
                        [sym("if"), [sym(">"), sym("n"), 18], [sym("ret"), 0]],
                        [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10], [sym("-"), sym("c"), 48]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("n"), 0], [sym("u>"), sym("acc"), sym("max_v")]],
                    [sym("ret"), 0],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_validate_int",
            [[sym("val_cstr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("val_cstr"), 0], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("val_cstr")]], [sym("i"), sym("i64"), 0]],
                [
                    sym("let"),
                    [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("c0"), 45], [sym("=="), sym("c0"), 43]],
                        [sym("set!"), sym("i"), 1]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("start"), sym("i64"), sym("i")]],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]]]],
                            [sym("if"), [sym("=="), sym("c"), 0], [sym("break")]],
                            [sym("if"), [sym("or"), [sym("<"), sym("c"), 48], [sym(">"), sym("c"), 57]], [sym("ret"), 0]],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [sym("if"), [sym(">"), sym("i"), sym("start")], [sym("ret"), 1], [sym("ret"), 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_vcf_die_missing",
            [[sym("flag_cstr"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_err"]],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_miss"]],
            [sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("flag_cstr")],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_miss2"]],
            [sym("sys-void"), sym("exit_group"), 2],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_cli_vcf_die_invalid",
            [[sym("flag_cstr"), sym("i64")], [sym("val_cstr"), sym("i64")], [sym("detail"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_err"]],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_inv"]],
            [sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("val_cstr")],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_inv2"]],
            [sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("flag_cstr")],
            [sym("call-void"), "rt_write_cstr", 2, sym("detail")],
            [sym("sys-void"), sym("exit_group"), 2],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_cli_vcf_die_unknown",
            [[sym("flag_cstr"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_err"]],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_unk"]],
            [sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("flag_cstr")],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_vcf_unk2"]],
            [sym("sys-void"), sym("exit_group"), 2],
            [sym("ret")]
        ]
    ]

# Part 2 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
# local
def xa_air_rt_w1s_cli_routines_part_02():
    return [
        [
            sym("routine"),
            "rt_cli_cstr_in_words",
            [[sym("cstr"), sym("i64")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("cstr"), 0], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("sobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sobj"), 16]]],
                    [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cstr")]],
                    [sym("pos"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("start"), sym("i64"), sym("pos")]],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]], 32]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("tlen"), sym("i64"), [sym("-"), sym("pos"), sym("start")]],
                                [sym("j"), sym("i64"), 0],
                                [sym("ok"), sym("i64"), 1]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("tlen"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("while"),
                                        [sym("<"), sym("j"), sym("tlen")],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cp"), sym("j")]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("start"), sym("j")]]]
                                            ],
                                            [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                        ],
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("ok"), 0],
                                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cp"), sym("tlen")]], 0]
                                        ],
                                        [sym("ret"), 1]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_is_val_flag",
            [[sym("arg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_cli_cstr_in_words", sym("arg"), [sym("data"), "rt_d_w1s_val_flags"]]
        ],
        [
            sym("routine"),
            "rt_cli_is_bool_flag",
            [[sym("arg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_cli_cstr_in_words", sym("arg"), [sym("data"), "rt_d_w1s_bool_flags"]]
        ],
        [
            sym("routine"),
            "rt_cli_validate_flags",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("argc"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0]
                    ],
                    [
                        sym("argv"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0]
                    ],
                    [sym("i"), sym("i64"), 1]
                ],
                [sym("if"), [sym("=="), sym("argv"), 0], [sym("ret")]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("argc")],
                    [
                        sym("let"),
                        [[sym("arg"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]]],
                        [sym("if"), [sym("=="), sym("arg"), 0], [sym("break")]],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_dd"]], 0],
                            [sym("ret")]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_gcsz"]], 0],
                                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_gcth"]], 0]
                            ],
                            [
                                sym("progn"),
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("i"), sym("argc")],
                                    [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                [
                                    sym("let"),
                                    [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_cli_validate_u64", sym("v"), 4294967296], 0],
                                        [
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            [sym("data"), "rt_d_w1s_vcf_invgc"]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_s"]], 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("i"), sym("argc")],
                                    [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                [
                                    sym("let"),
                                    [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_cli_validate_u64", sym("v"), 1099511627776], 0],
                                        [
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            [sym("data"), "rt_d_w1s_vcf_invs"]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_bench"]], 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("i"), sym("argc")],
                                    [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                [
                                    sym("let"),
                                    [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_cli_validate_u64", sym("v"), 4294967295], 0],
                                        [
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            [sym("data"), "rt_d_w1s_vcf_invb"]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_intarg"]], 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("i"), sym("argc")],
                                    [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                [
                                    sym("let"),
                                    [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_cli_validate_int", sym("v")], 0],
                                        [
                                            sym("call-void"),
                                            "rt_cli_vcf_die_invalid",
                                            sym("arg"),
                                            sym("v"),
                                            [sym("data"), "rt_d_w1s_vcf_invint"]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_cli_is_val_flag", sym("arg")], 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("i"), sym("argc")],
                                    [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_cli_is_bool_flag", sym("arg")], 0],
                            [sym("progn"), [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]], [sym("continue")]]
                        ],
                        [sym("call-void"), "rt_cli_vcf_die_unknown", sym("arg")],
                        [sym("break")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_repl_cstr_eq",
            [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("a")]],
                    [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("b")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [sym("ca"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("pa"), sym("i")]]],
                            [sym("cb"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("pb"), sym("i")]]]
                        ],
                        [sym("if"), [sym("!="), sym("ca"), sym("cb")], [sym("ret"), 0]],
                        [sym("if"), [sym("=="), sym("ca"), 0], [sym("ret"), 1]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Part 3 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
# local
def xa_air_rt_w1s_cli_routines_part_03():
    return [
        [
            sym("routine"),
            "rt_cli_repl_readline",
            [
                [sym("fd"), sym("i64")],
                [sym("line_buf"), sym("i64")],
                [sym("in_buf"), sym("i64")],
                [sym("st_ptr"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("line_buf")]],
                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("in_buf")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("st_ptr")]],
                    [sym("n"), sym("i64"), 0],
                    [sym("got"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [sym("pos"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                            [sym("end_i"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                            [sym("ch"), sym("i64"), -1]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("end_i")],
                            [
                                sym("progn"),
                                [sym("set!"), sym("ch"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ip"), sym("pos")]]],
                                [sym("store"), sym("i64"), sym("sp"), 0, [sym("+"), sym("pos"), 1]]
                            ],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [
                                    sym("let"),
                                    [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), sym("in_buf"), 65536]]],
                                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                    [sym("if"), [sym("<="), sym("rc"), 0], [sym("break")]],
                                    [sym("store"), sym("i64"), sym("sp"), 8, sym("rc")],
                                    [sym("set!"), sym("ch"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ip"), 0]]],
                                    [sym("store"), sym("i64"), sym("sp"), 0, 1],
                                    [sym("break")]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("ch"), 0],
                            [sym("if"), [sym("=="), sym("got"), 0], [sym("ret"), -1], [sym("break")]]
                        ],
                        [sym("set!"), sym("got"), 1],
                        [sym("if"), [sym("=="), sym("ch"), 10], [sym("break")]],
                        [
                            sym("if"),
                            [sym("<"), sym("n"), 65534],
                            [
                                sym("progn"),
                                [sym("store"), sym("i8"), sym("lp"), sym("n"), [sym("trunc"), sym("i8"), sym("ch")]],
                                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), [sym("-"), sym("n"), 1]]],
                            13
                        ]
                    ],
                    [sym("set!"), sym("n"), [sym("-"), sym("n"), 1]]
                ],
                [sym("store"), sym("i8"), sym("lp"), sym("n"), [sym("trunc"), sym("i8"), 0]],
                [sym("ret"), sym("n")]
            ]
        ]
    ]

# Part 4 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
# local
def xa_air_rt_w1s_cli_routines_part_04():
    return [
        [
            sym("routine"),
            "rt_cli_run_repl",
            [
                [sym("init_cstr"), sym("i64")],
                [sym("step_cstr"), sym("i64")],
                [sym("reply_cstr"), sym("i64")],
                [sym("tsep_cstr"), sym("i64")],
                [sym("sfile_cstr"), sym("i64")],
                [sym("raw_flag"), sym("i64")]
            ],
            sym("->"),
            None,
            [
                sym("let"),
                [[sym("etab"), sym("i64"), [sym("sym-addr"), "xa_exports_table"]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("init_cstr"), 0], [sym("=="), sym("step_cstr"), 0]],
                    [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_bad_call"]], [sym("ret")]]
                ],
                [
                    sym("let"),
                    [
                        [sym("init_clo"), sym("val"), [sym("call"), "rt_find_export", sym("etab"), sym("init_cstr")]],
                        [sym("step_clo"), sym("val"), [sym("call"), "rt_find_export", sym("etab"), sym("step_cstr")]],
                        [
                            sym("reply_clo"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("reply_cstr"), 0],
                                [sym("call"), "rt_find_export", sym("etab"), sym("reply_cstr")],
                                [None]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("val->i64"), sym("init_clo")], 0],
                            [sym("=="), [sym("val->i64"), sym("step_clo")], 0],
                            [sym("and"), [sym("!="), sym("reply_cstr"), 0], [sym("=="), [sym("val->i64"), sym("reply_clo")], 0]]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_bad_call"]], [sym("ret")]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("state"), sym("val"), [sym("call"), "rt_apply_list", sym("init_clo"), [None]]],
                            [sym("fd"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("sfile_cstr"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100, sym("sfile_cstr"), 524288, 0]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("fd"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret")]]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("line_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
                                [sym("turn_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 1048576, 0]],
                                [sym("in_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
                                [sym("rb_st_addr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                                [sym("turn_num"), sym("i64"), 0],
                                [sym("eof_flag"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<="), sym("line_buf"), 0],
                                    [sym("<="), sym("turn_buf"), 0],
                                    [sym("<="), sym("in_buf"), 0]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("line_buf"), 0],
                                        [sym("sys-void"), sym("munmap"), sym("line_buf"), 65536]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("turn_buf"), 0],
                                        [sym("sys-void"), sym("munmap"), sym("turn_buf"), 1048576]
                                    ],
                                    [sym("if"), [sym(">"), sym("in_buf"), 0], [sym("sys-void"), sym("munmap"), sym("in_buf"), 65536]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("sfile_cstr"), 0], [sym(">="), sym("fd"), 0]],
                                        [sym("sys-void"), sym("close"), sym("fd")]
                                    ],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rb_st_addr")], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rb_st_addr")], 8, 0],
                            [
                                sym("while"),
                                [sym("=="), sym("eof_flag"), 0],
                                [
                                    sym("let"),
                                    [[sym("tlen"), sym("i64"), 0]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("tsep_cstr"), 0],
                                        [
                                            sym("while"),
                                            [sym("=="), 1, 1],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("rlen"),
                                                        sym("i64"),
                                                        [sym("call"), "rt_cli_repl_readline", sym("fd"), sym("line_buf"), sym("in_buf"), sym("rb_st_addr")]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("<"), sym("rlen"), 0],
                                                    [sym("progn"), [sym("set!"), sym("eof_flag"), 1], [sym("break")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("call"), "rt_cli_repl_cstr_eq", sym("line_buf"), sym("tsep_cstr")], 0],
                                                    [sym("break")]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">"), sym("tlen"), 0],
                                                    [
                                                        sym("if"),
                                                        [sym("<"), sym("tlen"), 1048570],
                                                        [
                                                            sym("progn"),
                                                            [
                                                                sym("store"),
                                                                sym("i8"),
                                                                [sym("i64->ptr"), sym("turn_buf")],
                                                                sym("tlen"),
                                                                [sym("trunc"), sym("i8"), 10]
                                                            ],
                                                            [sym("set!"), sym("tlen"), [sym("+"), sym("tlen"), 1]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">"), sym("rlen"), 0], [sym("<"), [sym("+"), sym("tlen"), sym("rlen")], 1048570]],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("memcpy"),
                                                            [sym("i64->ptr"), [sym("+"), sym("turn_buf"), sym("tlen")]],
                                                            [sym("i64->ptr"), sym("line_buf")],
                                                            sym("rlen")
                                                        ],
                                                        [sym("set!"), sym("tlen"), [sym("+"), sym("tlen"), sym("rlen")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("rlen"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_cli_repl_readline", sym("fd"), sym("line_buf"), sym("in_buf"), sym("rb_st_addr")]
                                                ]
                                            ],
                                            [sym("if"), [sym("<"), sym("rlen"), 0], [sym("break")]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("rlen"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("memcpy"), [sym("i64->ptr"), sym("turn_buf")], [sym("i64->ptr"), sym("line_buf")], sym("rlen")],
                                                    [sym("set!"), sym("tlen"), sym("rlen")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("eof_flag"), 0], [sym("=="), sym("tlen"), 0]],
                                        [sym("break")]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("turn_buf")]],
                                            [sym("s"), sym("i64"), 0],
                                            [sym("e"), sym("i64"), sym("tlen")]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("s"), sym("e")],
                                            [
                                                sym("let"),
                                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), sym("s")]]]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("c"), 32],
                                                        [sym("=="), sym("c"), 9],
                                                        [sym("=="), sym("c"), 10],
                                                        [sym("=="), sym("c"), 13]
                                                    ],
                                                    [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]],
                                                    [sym("break")]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("while"),
                                            [sym(">"), sym("e"), sym("s")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("c"),
                                                        sym("i64"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("-"), sym("e"), 1]]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("c"), 32],
                                                        [sym("=="), sym("c"), 9],
                                                        [sym("=="), sym("c"), 10],
                                                        [sym("=="), sym("c"), 13]
                                                    ],
                                                    [sym("set!"), sym("e"), [sym("-"), sym("e"), 1]],
                                                    [sym("break")]
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym(">="), sym("s"), sym("e")], [sym("continue")]],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), sym("tsep_cstr"), 0],
                                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), sym("s")]], 35]
                                            ],
                                            [sym("continue")]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("-"), sym("e"), sym("s")], 4],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("c0"),
                                                        sym("i64"),
                                                        [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), sym("s")]], 32]
                                                    ],
                                                    [
                                                        sym("c1"),
                                                        sym("i64"),
                                                        [
                                                            sym("or"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("+"), sym("s"), 1]]],
                                                            32
                                                        ]
                                                    ],
                                                    [
                                                        sym("c2"),
                                                        sym("i64"),
                                                        [
                                                            sym("or"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("+"), sym("s"), 2]]],
                                                            32
                                                        ]
                                                    ],
                                                    [
                                                        sym("c3"),
                                                        sym("i64"),
                                                        [
                                                            sym("or"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("+"), sym("s"), 3]]],
                                                            32
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), sym("c2"), 105],
                                                        [sym("=="), sym("c3"), 116],
                                                        [
                                                            sym("or"),
                                                            [sym("and"), [sym("=="), sym("c0"), 113], [sym("=="), sym("c1"), 117]],
                                                            [sym("and"), [sym("=="), sym("c0"), 101], [sym("=="), sym("c1"), 120]]
                                                        ]
                                                    ],
                                                    [sym("break")]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("tstr"),
                                                    sym("val"),
                                                    [
                                                        sym("call"),
                                                        "rt_w1s_str_from_buf",
                                                        [sym("+"), sym("turn_buf"), sym("s")],
                                                        [sym("-"), sym("e"), sym("s")]
                                                    ]
                                                ],
                                                [sym("a1"), sym("val"), [sym("call"), "rt_b_cons", sym("state"), [None]]],
                                                [sym("a2"), sym("val"), [sym("call"), "rt_b_cons", sym("tstr"), sym("a1")]]
                                            ],
                                            [sym("set!"), sym("state"), [sym("call"), "rt_apply_list", sym("step_clo"), sym("a2")]],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("outv"),
                                                        sym("val"),
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("reply_cstr"), 0],
                                                            [sym("call"), "rt_apply_list", sym("reply_clo"), [sym("call"), "rt_b_cons", sym("state"), [None]]],
                                                            sym("state")
                                                        ]
                                                    ],
                                                    [
                                                        sym("outs"),
                                                        sym("val"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("and"), [sym("val->i64"), sym("outv")], 7], 2],
                                                            sym("outv"),
                                                            [sym("call"), "rt_b_format_sexp", sym("outv")]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("turn_num"), [sym("+"), sym("turn_num"), 1]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("raw_flag"), 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("call-void"), "rt_write_cstr", 1, sym("outs")],
                                                        [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_nl"]]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_w1s_turn_h1"]],
                                                        [sym("call-void"), "rt_prof_write_u64", 1, sym("turn_num")],
                                                        [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_w1s_turn_h2"]],
                                                        [sym("call-void"), "rt_write_cstr", 1, sym("outs")],
                                                        [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_w1s_turn_e1"]],
                                                        [sym("call-void"), "rt_prof_write_u64", 1, sym("turn_num")],
                                                        [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_w1s_turn_h2"]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("sys-void"), sym("munmap"), sym("line_buf"), 65536],
                            [sym("sys-void"), sym("munmap"), sym("turn_buf"), 1048576],
                            [sym("sys-void"), sym("munmap"), sym("in_buf"), 65536],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("sfile_cstr"), 0], [sym(">="), sym("fd"), 0]],
                                [sym("sys-void"), sym("close"), sym("fd")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 5 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
# local
def xa_air_rt_w1s_cli_routines_part_05():
    return [
        [
            sym("routine"),
            "rt_cli_no_comp_daemon",
            None,
            sym("->"),
            None,
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_bad_call"]],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_cli_run_comp_daemon",
            None,
            sym("->"),
            None,
            [
                sym("let*"),
                [
                    [sym("etab"), sym("i64"), [sym("sym-addr"), "xa_exports_table"]],
                    [
                        sym("pfx_clo"),
                        sym("val"),
                        [
                            sym("call"),
                            "rt_find_export",
                            sym("etab"),
                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w1s_dmn_pfx"]], 2], 16]
                        ]
                    ],
                    [
                        sym("comp_clo"),
                        sym("val"),
                        [
                            sym("call"),
                            "rt_find_export",
                            sym("etab"),
                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w1s_dmn_comp"]], 2], 16]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("val->i64"), sym("pfx_clo")], 0],
                        [sym("=="), [sym("val->i64"), sym("comp_clo")], 0]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_bad_call"]], [sym("ret")]]
                ],
                [
                    sym("let"),
                    [[sym("pfx"), sym("val"), [sym("call"), "rt_apply_list", sym("pfx_clo"), [None]]]],
                    [sym("call-void"), "rt_w1s_helper_reap", 100],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [[sym("line"), sym("val"), [sym("call"), "rt_b_read_line"]]],
                            [sym("call-void"), "rt_w1s_helper_reap", 0],
                            [sym("if"), [sym("=="), [sym("val->i64"), sym("line")], 7], [sym("break")]],
                            [
                                sym("let*"),
                                [
                                    [sym("lobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("line")], 2]],
                                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lobj")], 8]]
                                ],
                                [sym("if"), [sym("<="), sym("slen"), 0], [sym("continue")]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("lobj"), 16]]],
                                        [sym("b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), 0]]]
                                    ],
                                    [sym("if"), [sym("=="), sym("b0"), 113], [sym("break")]],
                                    [
                                        sym("let"),
                                        [
                                            [sym("is_man"), sym("i64"), [sym("if"), [sym("=="), sym("b0"), 109], 1, 0]],
                                            [sym("p1"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("p1"), sym("slen")],
                                            [
                                                sym("let"),
                                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), sym("p1")]]]],
                                                [sym("if"), [sym("or"), [sym("=="), sym("c"), 9], [sym("=="), sym("c"), 32]], [sym("break")]],
                                                [sym("set!"), sym("p1"), [sym("+"), sym("p1"), 1]]
                                            ]
                                        ],
                                        [sym("if"), [sym(">="), sym("p1"), sym("slen")], [sym("continue")]],
                                        [
                                            sym("let"),
                                            [[sym("p2"), sym("i64"), [sym("+"), sym("p1"), 1]]],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("p2"), sym("slen")],
                                                [
                                                    sym("let"),
                                                    [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), sym("p2")]]]],
                                                    [sym("if"), [sym("or"), [sym("=="), sym("c"), 9], [sym("=="), sym("c"), 32]], [sym("break")]],
                                                    [sym("set!"), sym("p2"), [sym("+"), sym("p2"), 1]]
                                                ]
                                            ],
                                            [sym("if"), [sym(">="), sym("p2"), sym("slen")], [sym("continue")]],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("src_path"),
                                                        sym("val"),
                                                        [
                                                            sym("call"),
                                                            "rt_b_substring",
                                                            sym("line"),
                                                            [sym("fix-word"), [sym("shl"), [sym("+"), sym("p1"), 1], 3]],
                                                            [sym("fix-word"), [sym("shl"), sym("p2"), 3]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("out_path"),
                                                        sym("val"),
                                                        [
                                                            sym("call"),
                                                            "rt_b_substring",
                                                            sym("line"),
                                                            [sym("fix-word"), [sym("shl"), [sym("+"), sym("p2"), 1], 3]],
                                                            [sym("fix-word"), [sym("shl"), sym("slen"), 3]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("forms"),
                                                        sym("val"),
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("is_man"), 0],
                                                            [sym("call"), "rt_cli_aln_manifest_val", sym("src_path")],
                                                            [sym("call"), "rt_parse_lisp", [sym("call"), "rt_b_read_file", sym("src_path")]]
                                                        ]
                                                    ],
                                                    [sym("a1"), sym("val"), [sym("call"), "rt_b_cons", sym("pfx"), [None]]],
                                                    [sym("a2"), sym("val"), [sym("call"), "rt_b_cons", sym("forms"), sym("a1")]],
                                                    [sym("packed"), sym("val"), [sym("call"), "rt_apply_list", sym("comp_clo"), sym("a2")]],
                                                    [sym("_w"), sym("val"), [sym("call"), "rt_b_write_elf_raw", sym("out_path"), sym("packed")]]
                                                ],
                                                [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_w1s_ok_pfx"]],
                                                [sym("call-void"), "rt_write_cstr", 1, sym("out_path")],
                                                [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_nl"]]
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
            "rt_w1s_hex_decode_chunk",
            [[sym("hp"), sym("ptr")], [sym("nbytes"), sym("i64")], [sym("dp"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nbytes")],
                    [
                        sym("let*"),
                        [
                            [sym("j"), sym("i64"), [sym("shl"), sym("i"), 1]],
                            [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("j")]]],
                            [
                                sym("c1"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("j"), 1]]]
                            ],
                            [sym("l0"), sym("i64"), [sym("or"), sym("c0"), 32]],
                            [sym("l1"), sym("i64"), [sym("or"), sym("c1"), 32]],
                            [
                                sym("h0"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("c0"), 48], [sym("<="), sym("c0"), 57]],
                                    [sym("-"), sym("c0"), 48],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("l0"), 97], [sym("<="), sym("l0"), 102]],
                                        [sym("-"), sym("l0"), 87],
                                        -1
                                    ]
                                ]
                            ],
                            [
                                sym("h1"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("c1"), 48], [sym("<="), sym("c1"), 57]],
                                    [sym("-"), sym("c1"), 48],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("l1"), 97], [sym("<="), sym("l1"), 102]],
                                        [sym("-"), sym("l1"), 87],
                                        -1
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("or"), [sym("<"), sym("h0"), 0], [sym("<"), sym("h1"), 0]], [sym("ret"), 0]],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("dp"),
                            sym("i"),
                            [sym("trunc"), sym("i8"), [sym("or"), [sym("shl"), sym("h0"), 4], sym("h1")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_write_elf_hex",
            [[sym("path"), sym("val")], [sym("hex_str"), sym("val")]],
            sym("->"),
            None,
            [
                sym("let"),
                [[sym("tag"), sym("i64"), [sym("and"), [sym("val->i64"), sym("hex_str")], 7]]],
                [
                    sym("if"),
                    [sym("=="), sym("tag"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("ho0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hex_str")], 2]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho0")], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("slen"), 1], 0],
                            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("nbytes"), sym("i64"), [sym("shr"), sym("slen"), 1]],
                                [sym("raw"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("nbytes"), 0]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("nbytes"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("ok"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_w1s_hex_decode_chunk",
                                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("hex_str")], 2], 16]],
                                                sym("nbytes"),
                                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("raw")], 2], 16]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("ok"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("_wr"),
                                        sym("val"),
                                        [
                                            sym("call"),
                                            "rt_b_bytes_write_file",
                                            sym("raw"),
                                            sym("path"),
                                            [sym("fix-word"), [sym("shl"), 493, 3]]
                                        ]
                                    ]
                                ],
                                [sym("ret")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("tag"), 1],
                        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret")]],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("val->i64"), sym("hex_str")]], [sym("tot"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("=="), [sym("and"), sym("cur"), 7], 1],
                                [
                                    sym("let"),
                                    [[sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("el"), 7], 2],
                                        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret")]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("el"), 2]], 8]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("slen"), 1], 0],
                                            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("nb"), sym("i64"), [sym("shr"), sym("slen"), 1]]],
                                            [
                                                sym("if"),
                                                [sym("u>"), sym("nb"), [sym("-"), 67108864, sym("tot")]],
                                                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                                            ],
                                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("nb")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("cur"), 7],
                                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("raw"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("tot"), 0]],
                                    [sym("dp0"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("raw")], 2], 16]],
                                    [sym("off"), sym("i64"), 0],
                                    [sym("p"), sym("i64"), [sym("val->i64"), sym("hex_str")]]
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), [sym("and"), sym("p"), 7], 1],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 7]],
                                            [sym("sobj"), sym("i64"), [sym("-"), sym("el"), 2]],
                                            [
                                                sym("nb"),
                                                sym("i64"),
                                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8], 1]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("nb"), 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("ok"),
                                                        sym("i64"),
                                                        [
                                                            sym("call"),
                                                            "rt_w1s_hex_decode_chunk",
                                                            [sym("i64->ptr"), [sym("+"), sym("sobj"), 16]],
                                                            sym("nb"),
                                                            [sym("i64->ptr"), [sym("+"), sym("dp0"), sym("off")]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("ok"), 0],
                                                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                                                ],
                                                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("nb")]]
                                            ]
                                        ],
                                        [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 15]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("_wr"),
                                            sym("val"),
                                            [
                                                sym("call"),
                                                "rt_b_bytes_write_file",
                                                sym("raw"),
                                                sym("path"),
                                                [sym("fix-word"), [sym("shl"), 493, 3]]
                                            ]
                                        ]
                                    ],
                                    [sym("ret")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_env_flag1",
            [[sym("pfx"), sym("val")], [sym("plen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("envp"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                    ],
                    [sym("idx"), sym("i64"), 0]
                ],
                [sym("if"), [sym("=="), sym("envp"), 0], [sym("ret"), 0]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("ent"),
                                sym("i64"),
                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("envp")], sym("idx"), 8, 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("ent"), 0], [sym("break")]],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), sym("pfx"), sym("plen")], 0],
                            [sym("ret"), 1]
                        ],
                        [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Part 6 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
# local
def xa_air_rt_w1s_cli_routines_part_06():
    return [
        [
            sym("routine"),
            "rt_w1s_helper_spawn",
            [[sym("kind"), sym("i64")], [sym("start"), sym("i64")], [sym("end"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("kind"), 1], [sym("u>="), sym("start"), sym("end")]],
                        [sym("ret"), -1]
                    ],
                    [sym("call-void"), "rt_w1s_helper_reap", 0],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 131072, 3, 34, -1, 0]]],
                        [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), -1]],
                        [
                            sym("let*"),
                            [
                                [sym("stk"), sym("i64"), [sym("and"), [sym("+"), sym("m"), 65535], -65536]],
                                [sym("tail"), sym("i64"), [sym("-"), [sym("+"), sym("m"), 131072], [sym("+"), sym("stk"), 65536]]],
                                [sym("sp"), sym("i64"), [sym("+"), sym("stk"), 65464]]
                            ],
                            [
                                sym("if"),
                                [sym("u>"), sym("stk"), sym("m")],
                                [sym("sys-void"), sym("munmap"), sym("m"), [sym("-"), sym("stk"), sym("m")]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("tail"), 0],
                                [sym("sys-void"), sym("munmap"), [sym("+"), sym("stk"), 65536], sym("tail")]
                            ],
                            [sym("impl"), [sym("aarch64"), [sym("set!"), sym("sp"), [sym("+"), sym("stk"), 65472]]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, [sym("sys"), sym("getpid")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8, sym("kind")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16, sym("start")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24, sym("end")],
                            [
                                sym("let"),
                                [[sym("pid"), sym("i64"), [sym("call"), "rt_w1s_helper_fork", sym("sp")]]],
                                [sym("if"), [sym("<"), sym("pid"), 0], [sym("sys-void"), sym("munmap"), sym("stk"), 65536]],
                                [sym("ret"), sym("pid")]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), -1]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_helper_fork",
            [[sym("sp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("let"),
                        [[sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 256, sym("sp"), 0, 0, 0]]],
                        [sym("if"), [sym("=="), sym("pid"), 0], [sym("tailcall"), "rt_w1s_helper_main"]],
                        [sym("ret"), sym("pid")]
                    ]
                ],
                [sym("portable"), [sym("ret"), -1]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_helper_reap",
            [[sym("wait_ms"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("let"),
                        [
                            [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                            [sym("n"), sym("i64"), 0],
                            [sym("waited"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i64"), sym("ts"), 0, 0],
                        [sym("store"), sym("i64"), sym("ts"), 8, 1000000],
                        [
                            sym("while"),
                            [sym("<"), sym("n"), 64],
                            [
                                sym("let"),
                                [[sym("rc"), sym("i64"), [sym("sys"), sym("wait4"), -1, 0, 2147483649, 0]]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("rc"), 0],
                                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("!="), sym("rc"), 0], [sym(">="), sym("waited"), sym("wait_ms")]],
                                            [sym("break")]
                                        ],
                                        [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0],
                                        [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_helper_exit",
            [[sym("stk"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [sym("sys-void"), sym("munmap"), sym("stk"), 65536],
                    [sym("sys-void"), sym("exit"), 0],
                    [sym("ret"), 0]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_helper_fault",
            [[sym("sig"), sym("i64")], [sym("info"), sym("i64")], [sym("uc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("let"),
                        [[sym("pad"), sym("ptr"), [sym("alloca"), 16]]],
                        [sym("store"), sym("i64"), sym("pad"), 0, sym("sig")],
                        [sym("tailcall"), "rt_w1s_helper_exit", [sym("and"), [sym("fp-get")], -65536]]
                    ]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ]
    ]

# Part 7 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
# local
def xa_air_rt_w1s_cli_routines_part_07():
    return [
        [
            sym("routine"),
            "rt_w1s_helper_main",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("let"),
                        [
                            [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                            [sym("sa"), sym("ptr"), [sym("alloca"), 32]],
                            [sym("mb"), sym("i64"), [sym("+"), [sym("fp-get")], 8]],
                            [sym("sig"), sym("i64"), 1]
                        ],
                        [sym("impl"), [sym("aarch64"), [sym("set!"), sym("mb"), [sym("+"), [sym("fp-get")], 16]]]],
                        [
                            sym("if"),
                            [sym("<"), [sym("sys"), sym("close_range"), 0, 4294967295, 0], 0],
                            [
                                sym("let"),
                                [[sym("fd"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<="), sym("fd"), 1024],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("set!"), sym("fd"), [sym("+"), sym("fd"), 1]]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("sa"), 0, 1],
                        [sym("store"), sym("i64"), sym("sa"), 8, 0],
                        [sym("store"), sym("i64"), sym("sa"), 16, 0],
                        [sym("store"), sym("i64"), sym("sa"), 24, 0],
                        [
                            sym("while"),
                            [sym("<="), sym("sig"), 31],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("sig"), 7],
                                    [sym("!="), sym("sig"), 9],
                                    [sym("!="), sym("sig"), 11],
                                    [sym("!="), sym("sig"), 19]
                                ],
                                [sym("sys-void"), sym("rt_sigaction"), sym("sig"), [sym("ptr->i64"), sym("sa")], 0, 8]
                            ],
                            [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1]]
                        ],
                        [sym("store"), sym("i64"), sym("sa"), 0, [sym("sym-addr"), "rt_w1s_helper_fault"]],
                        [sym("store"), sym("i64"), sym("sa"), 8, 67108864],
                        [sym("store"), sym("i64"), sym("sa"), 16, [sym("sym-addr"), "rt_w1s_helper_fault"]],
                        [sym("sys-void"), sym("rt_sigaction"), 11, [sym("ptr->i64"), sym("sa")], 0, 8],
                        [sym("sys-void"), sym("rt_sigaction"), 7, [sym("ptr->i64"), sym("sa")], 0, 8],
                        [
                            sym("let"),
                            [
                                [sym("ppid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 0]],
                                [sym("kind"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 8]],
                                [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 16]],
                                [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 24]],
                                [sym("n"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("kind"), 1],
                                [
                                    sym("progn"),
                                    [
                                        sym("let-mv"),
                                        [[sym("old0"), sym("i64")], [sym("ok0"), sym("b1")]],
                                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 0, 0],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                    ],
                                    [sym("set!"), sym("p"), [sym("+"), [sym("and"), sym("p"), -4096], 4096]],
                                    [
                                        sym("while"),
                                        [sym("u<"), sym("p"), sym("end")],
                                        [
                                            sym("if"),
                                            [
                                                sym("=="),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0],
                                                0
                                            ],
                                            [sym("break")]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), [sym("and"), sym("p"), 1048575], 0],
                                                [sym("!="), [sym("sys"), sym("getppid")], sym("ppid")]
                                            ],
                                            [sym("break")]
                                        ],
                                        [
                                            sym("let-mv"),
                                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 0, 0],
                                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                        ],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 4096]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("kind"), 2],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("ts"), 0, 0],
                                    [sym("store"), sym("i64"), sym("ts"), 8, 100000],
                                    [
                                        sym("while"),
                                        [sym("and"), [sym("<"), sym("n"), 20000], [sym("=="), [sym("sys"), sym("getppid")], sym("ppid")]],
                                        [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                    ],
                                    [sym("store"), sym("i64"), sym("ts"), 8, 2000000],
                                    [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0]
                                ]
                            ],
                            [sym("tailcall"), "rt_w1s_helper_exit", [sym("and"), sym("mb"), -65536]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_init_code_span",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("span"),
                        sym("i64"),
                        [sym("-"), [sym("sym-addr"), "rt_static_roots_start"], [sym("sym-addr"), "xa_init_program"]]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("span"), 2097152], [sym("u<"), sym("span"), 268435456]],
                        sym("span"),
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_prefault_init",
            [[sym("base"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("span"), sym("i64"), [sym("call"), "rt_w1s_init_code_span"]],
                    [
                        sym("re"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_end"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("span"), 0],
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0],
                            sym("base")
                        ],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0],
                            0
                        ]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_noprefault"], 18], 0],
                    [sym("ret")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 176]], 0, 1],
                [
                    sym("let*"),
                    [
                        [sym("start"), sym("i64"), [sym("+"), sym("base"), 524288]],
                        [
                            sym("end0"),
                            sym("i64"),
                            [
                                sym("+"),
                                sym("base"),
                                [
                                    sym("+"),
                                    [sym("+"), sym("span"), [sym("shr"), sym("span"), 1]],
                                    [sym("call"), "rt_w1s_nursery_soft0", sym("sz")]
                                ]
                            ]
                        ],
                        [sym("end1"), sym("i64"), [sym("if"), [sym("u<"), sym("end0"), sym("re")], sym("end0"), sym("re")]],
                        [
                            sym("end"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("u<"), [sym("+"), sym("start"), 67108864], sym("end1")],
                                [sym("+"), sym("start"), 67108864],
                                sym("end1")
                            ]
                        ]
                    ],
                    [sym("if"), [sym("u>="), sym("start"), sym("end")], [sym("ret")]],
                    [
                        sym("let"),
                        [[sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 1, sym("start"), sym("end")]]],
                        [sym("ret")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_prefault_nursery",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("u<"), [sym("tc-load"), sym("gc-bytes-alloc")], 4194304],
                    [sym("!="), [sym("call"), "rt_w1s_init_code_span"], 0],
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0],
                        0
                    ],
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("!="), [sym("tc-load"), sym("non-main")], 0]
                ],
                [sym("ret")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_noprefault"], 18], 0],
                [sym("ret")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 176]], 0, 1],
            [
                sym("let*"),
                [
                    [sym("start"), sym("i64"), [sym("+"), [sym("tc-load"), sym("nursery-start")], 262144]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                    [
                        sym("end"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("u<"), [sym("+"), sym("start"), 67108864], sym("ne")],
                            [sym("+"), sym("start"), 67108864],
                            sym("ne")
                        ]
                    ],
                    [sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 1, sym("start"), sym("end")]]
                ],
                [sym("ret")]
            ]
        ]
    ]

# Part 8 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 3 routines.
# local
def xa_air_rt_w1s_cli_routines_part_08():
    return [
        [
            sym("routine"),
            "rt_w1s_compile_run_p",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("argc"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0]
                    ],
                    [
                        sym("argv"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0]
                    ],
                    [sym("i"), sym("i64"), 1]
                ],
                [sym("if"), [sym("=="), sym("argv"), 0], [sym("ret"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("argc")],
                    [
                        sym("let"),
                        [
                            [
                                sym("a"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("argv"), [sym("shl"), sym("i"), 3]]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("a"), [sym("data"), "rt_d_w1s_fl_outelf"]], 0],
                                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("a"), [sym("data"), "rt_d_w1s_fl_outhex"]], 0]
                            ],
                            [sym("ret"), 1]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_exit_detach",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0],
                        0
                    ],
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("!="), [sym("tc-load"), sym("non-main")], 0]
                ],
                [sym("ret")]
            ],
            [
                sym("let*"),
                [
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("cur"), sym("i64"), [sym("hp-get")]],
                    [
                        sym("used"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("tc-load"), sym("gc-bytes-alloc")],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("cur"), sym("ns")]],
                                [sym("-"), sym("cur"), sym("ns")],
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u<"), sym("used"), 4194304],
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                            0
                        ]
                    ],
                    [sym("ret")]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_syncexit"], 16], 0],
                [sym("ret")]
            ],
            [
                sym("let"),
                [[sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 2, 0, 0]]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_emit_result",
            [
                [sym("res"), sym("val")],
                [sym("raw_flag"), sym("i64")],
                [sym("out_cstr"), sym("i64")],
                [sym("outelf_cstr"), sym("i64")],
                [sym("outelfhex_cstr"), sym("i64")]
            ],
            sym("->"),
            None,
            [
                sym("if"),
                [sym("!="), sym("outelf_cstr"), 0],
                [
                    sym("let*"),
                    [
                        [sym("path"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("outelf_cstr")]],
                        [sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("res")], 7]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), 1],
                        [
                            sym("let"),
                            [[sym("_w"), sym("val"), [sym("call"), "rt_b_write_elf_raw", sym("path"), sym("res")]]],
                            [sym("call-void"), "rt_w1s_exit_detach"],
                            [sym("ret")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tg"), 2],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("_w"),
                                        sym("val"),
                                        [
                                            sym("call"),
                                            "rt_b_bytes_write_file",
                                            sym("res"),
                                            sym("path"),
                                            [sym("fix-word"), [sym("shl"), 493, 3]]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_w1s_exit_detach"],
                                [sym("ret")]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("outelfhex_cstr"), 0],
                [
                    sym("let"),
                    [[sym("path"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("outelfhex_cstr")]]],
                    [sym("call-void"), "rt_cli_write_elf_hex", sym("path"), sym("res")],
                    [sym("call-void"), "rt_w1s_exit_detach"],
                    [sym("ret")]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("out_cstr"), 0],
                [
                    sym("let*"),
                    [
                        [sym("path"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("out_cstr")]],
                        [
                            sym("s"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), sym("raw_flag"), 2],
                                [sym("call"), "rt_b_format_program", sym("res")],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("raw_flag"), 0],
                                        [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7], 2]
                                    ],
                                    sym("res"),
                                    [sym("call"), "rt_b_format_sexp", sym("res")]
                                ]
                            ]
                        ],
                        [
                            sym("_w"),
                            sym("val"),
                            [
                                sym("call"),
                                "rt_b_bytes_write_file",
                                sym("s"),
                                sym("path"),
                                [sym("fix-word"), [sym("shl"), 420, 3]]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("raw_flag"), 2],
                [
                    sym("let"),
                    [[sym("s"), sym("val"), [sym("call"), "rt_b_format_program", sym("res")]]],
                    [sym("call-void"), "rt_write_cstr", 1, sym("s")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("raw_flag"), 0],
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7], 2]
                    ],
                    [sym("call-void"), "rt_write_cstr", 1, sym("res")],
                    [
                        sym("let"),
                        [[sym("s"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("res")]]],
                        [sym("call-void"), "rt_write_cstr", 1, sym("s")],
                        [sym("call-void"), "rt_write_cstr", 1, [sym("data"), "rt_d_nl"]]
                    ]
                ]
            ]
        ]
    ]

# Part 9 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: zero-arity CLI `--args` parsers.
# local
def xa_air_rt_w1s_cli_routines_part_09():
    return [
        [
            sym("routine"),
            "rt_cli_parse_zero_buf",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("i"), sym("i64"), 0],
                    [sym("st"), sym("i64"), 0],
                    [sym("depth"), sym("i64"), 0],
                    [sym("ne"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("and"), [sym("<"), sym("i"), sym("n")], [sym("!="), sym("st"), 3]],
                    [
                        sym("let"),
                        [
                            [
                                sym("c"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("i")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("c"), 59],
                            [
                                sym("progn"),
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [
                                    sym("while"),
                                    [
                                        sym("and"),
                                        [sym("<"), sym("i"), sym("n")],
                                        [
                                            sym("!="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("i")]],
                                            10
                                        ]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("if"), [sym("<"), sym("i"), sym("n")], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("c"), 32],
                                    [sym("=="), sym("c"), 9],
                                    [sym("=="), sym("c"), 10],
                                    [sym("=="), sym("c"), 13]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("st"), 2],
                                    [sym("set!"), sym("st"), 3],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("st"), 1],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("c"), 41],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("depth"), [sym("-"), sym("depth"), 1]],
                                                    [sym("if"), [sym("=="), sym("depth"), 0], [sym("set!"), sym("st"), 2]]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("ne"), 1],
                                                    [sym("if"), [sym("=="), sym("c"), 40], [sym("set!"), sym("depth"), [sym("+"), sym("depth"), 1]]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("c"), 40],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("st"), 1],
                                                [sym("set!"), sym("depth"), 1],
                                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("<="), [sym("+"), sym("i"), 3], sym("n")],
                                                    [sym("=="), [sym("or"), sym("c"), 32], 110],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("or"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], [sym("+"), sym("i"), 1]]
                                                            ],
                                                            32
                                                        ],
                                                        105
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("or"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], [sym("+"), sym("i"), 2]]
                                                            ],
                                                            32
                                                        ],
                                                        108
                                                    ]
                                                ],
                                                [sym("progn"), [sym("set!"), sym("st"), 2], [sym("set!"), sym("i"), [sym("+"), sym("i"), 3]]],
                                                [sym("set!"), sym("st"), 3]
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
                    [sym("and"), [sym("!="), sym("st"), 0], [sym("!="), sym("st"), 2]],
                    [sym("call-void"), "rt_err_arity"],
                    [
                        sym("if"),
                        [sym("!="), sym("ne"), 0],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("argc"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0]
                                ],
                                [
                                    sym("argv"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0]
                                ],
                                [sym("k"), sym("i64"), 1]
                            ],
                            [
                                sym("while"),
                                [sym("and"), [sym("!="), sym("argv"), 0], [sym("<"), sym("k"), sym("argc")]],
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [
                                            sym("call"),
                                            "rt_cli_cstr_eq_str",
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("argv"), [sym("shl"), sym("k"), 3]]], 0],
                                            [sym("data"), "rt_d_w1s_fl_call"]
                                        ],
                                        0
                                    ],
                                    [sym("call-void"), "rt_err_arity"]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_parse_zero_args",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2], 16]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]]
                ],
                [sym("tailcall"), "rt_cli_parse_zero_buf", sym("p"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_parse_zero_args_cstr",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("i64"), [sym("val->i64"), sym("x")]], [sym("n"), sym("i64"), 0]],
                [
                    sym("while"),
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("n")]],
                        0
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                ],
                [sym("tailcall"), "rt_cli_parse_zero_buf", sym("p"), sym("n")]
            ]
        ]
    ]

# Part 10 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: compact scalar CLI result emitters.
# local
def xa_air_rt_w1s_cli_routines_part_10():
    return [
        [
            sym("routine"),
            "rt_cli_emit_qstr",
            [[sym("fd"), sym("i64")], [sym("s"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2], 16]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]],
                    [sym("i"), sym("i64"), 0],
                    [sym("b"), sym("ptr"), [sym("alloca"), 2]]
                ],
                [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_quote"]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [
                            [
                                sym("c"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("i")]]
                            ],
                            [sym("k"), sym("i64"), 1]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("c"), 34],
                                [sym("=="), sym("c"), 92],
                                [sym("=="), sym("c"), 10],
                                [sym("=="), sym("c"), 9],
                                [sym("=="), sym("c"), 13]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("i8"), sym("b"), 0, [sym("trunc"), sym("i8"), 92]],
                                [
                                    sym("set!"),
                                    sym("c"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("c"), 10],
                                        110,
                                        [sym("if"), [sym("=="), sym("c"), 9], 116, [sym("if"), [sym("=="), sym("c"), 13], 114, sym("c")]]
                                    ]
                                ],
                                [sym("set!"), sym("k"), 2]
                            ]
                        ],
                        [sym("store"), sym("i8"), sym("b"), [sym("-"), sym("k"), 1], [sym("trunc"), sym("i8"), sym("c")]],
                        [sym("call-void"), "rt_write_all", sym("fd"), [sym("ptr->i64"), sym("b")], sym("k")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_quote"]]
            ]
        ],
        [
            sym("routine"),
            "rt_cli_emit_result_scalar",
            [
                [sym("res"), sym("val")],
                [sym("raw_flag"), sym("i64")],
                [sym("out_cstr"), sym("i64")],
                [sym("outelf_cstr"), sym("i64")],
                [sym("outelfhex_cstr"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("res")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]],
                    [
                        sym("is_elf"),
                        sym("b1"),
                        [sym("or"), [sym("!="), sym("outelf_cstr"), 0], [sym("!="), sym("outelfhex_cstr"), 0]]
                    ],
                    [
                        sym("path"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("outelf_cstr"), 0],
                            sym("outelf_cstr"),
                            [sym("if"), [sym("!="), sym("outelfhex_cstr"), 0], sym("outelfhex_cstr"), sym("out_cstr")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    sym("is_elf"),
                    [
                        sym("progn"),
                        [sym("if"), [sym("!="), sym("tg"), 2], [sym("call-void"), "rt_err_type"]],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("outelf_cstr"), 0], [sym("!="), sym("outelfhex_cstr"), 0]],
                            [
                                sym("let*"),
                                [
                                    [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2], 16]],
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]],
                                    [sym("vi"), sym("i64"), 0],
                                    [sym("bad"), sym("i64"), [sym("and"), sym("n"), 1]]
                                ],
                                [
                                    sym("while"),
                                    [sym("and"), [sym("=="), sym("bad"), 0], [sym("<"), sym("vi"), sym("n")]],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("c"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("vi")]]
                                            ],
                                            [sym("lc"), sym("i64"), [sym("or"), sym("c"), 32]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("u>"), [sym("-"), sym("c"), 48], 9], [sym("u>"), [sym("-"), sym("lc"), 97], 5]],
                                            [sym("set!"), sym("bad"), 1]
                                        ]
                                    ],
                                    [sym("set!"), sym("vi"), [sym("+"), sym("vi"), 1]]
                                ],
                                [sym("if"), [sym("!="), sym("bad"), 0], [sym("call-void"), "rt_err_type"]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("fd"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("path"), 0],
                                [sym("sys"), sym("openat"), -100, sym("path"), 524865, [sym("if"), sym("is_elf"), 493, 420]],
                                1
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("fd"), 0],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_io"]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("outelf_cstr"), 0],
                        [sym("call-void"), "rt_write_cstr", sym("fd"), sym("res")],
                        [
                            sym("if"),
                            [sym("!="), sym("outelfhex_cstr"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2], 16]],
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]],
                                    [sym("b"), sym("ptr"), [sym("alloca"), 1]],
                                    [sym("i"), sym("i64"), 0],
                                    [sym("hi"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("n")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("c"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("i")]]
                                            ],
                                            [
                                                sym("v"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("<="), sym("c"), 57],
                                                    [sym("-"), sym("c"), 48],
                                                    [sym("-"), [sym("or"), sym("c"), 32], 87]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("i"), 1], 0],
                                            [sym("set!"), sym("hi"), [sym("shl"), sym("v"), 4]],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i8"), sym("b"), 0, [sym("trunc"), sym("i8"), [sym("or"), sym("hi"), sym("v")]]],
                                                [sym("call-void"), "rt_write_all", sym("fd"), [sym("ptr->i64"), sym("b")], 1]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("nl"), sym("b1"), [sym("=="), sym("out_cstr"), 0]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("raw_flag"), 2],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("!="), sym("w"), 7], [sym("call-void"), "rt_err_type"]],
                                        [sym("set!"), sym("nl"), [sym("=="), 0, 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tg"), 0],
                                        [
                                            sym("let"),
                                            [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                                            [
                                                sym("if"),
                                                [sym("<"), sym("v"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("mb"), sym("ptr"), [sym("alloca"), 1]]],
                                                    [sym("store"), sym("i8"), sym("mb"), 0, [sym("trunc"), sym("i8"), 45]],
                                                    [sym("call-void"), "rt_write_all", sym("fd"), [sym("ptr->i64"), sym("mb")], 1],
                                                    [sym("set!"), sym("v"), [sym("-"), 0, sym("v")]]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_prof_write_u64", sym("fd"), sym("v")]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("w"), 7],
                                            [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_nil"]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("tg"), 3],
                                                [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_t"]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("tg"), 2],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("raw_flag"), 0],
                                                        [
                                                            sym("progn"),
                                                            [sym("call-void"), "rt_write_cstr", sym("fd"), sym("res")],
                                                            [sym("set!"), sym("nl"), [sym("=="), 0, 1]]
                                                        ],
                                                        [sym("call-void"), "rt_cli_emit_qstr", sym("fd"), sym("res")]
                                                    ],
                                                    [sym("call-void"), "rt_err_type"]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("if"), sym("nl"), [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_nl"]]]
                            ]
                        ]
                    ],
                    [sym("if"), sym("is_elf"), [sym("sys-void"), sym("fchmod"), sym("fd"), 493]],
                    [sym("if"), [sym("!="), sym("path"), 0], [sym("sys-void"), sym("close"), sym("fd")]]
                ]
            ]
        ]
    ]

# Assembles the cli-routines Alien-S v2 routine bundle by appending its 10 decomposed parts.
def xa_air_rt_w1s_cli_routines():
    return append(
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

# Expose the OS CSPRNG to scripts without relying on a device path or a subprocess.
def xa_air_rt_w1s_entropy_routines():
    return [
        [
            sym("routine"),
            "rt_b_sys_random_bytes",
            [[sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("nv")]]],
                [
                    sym("if"),
                    [sym("u>"), sym("n"), 256],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [
                    sym("let"),
                    [[sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256]]], [sym("off"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("off"), sym("n")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("got"),
                                    sym("i64"),
                                    [
                                        sym("sys"),
                                        sym("getrandom"),
                                        [sym("+"), sym("buf"), sym("off")],
                                        [sym("-"), sym("n"), sym("off")],
                                        0
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("got"), -4], [sym("continue")]],
                            [
                                sym("if"),
                                [sym("<="), sym("got"), 0],
                                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                            ],
                            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("got")]]
                        ]
                    ],
                    [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]
                ]
            ]
        ]
    ]

# Public export concatenating all Wave 1 System Alien-S v2 routine groups for AIR runtime assembly.
def xa_air_rt_w1s_routines():
    return append(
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

