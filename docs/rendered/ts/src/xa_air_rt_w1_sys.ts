// [Alien pure view (ts) | 27 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Classifies an ASCII byte as S-expression whitespace (2), delimiter (1), or atom byte (0). */
export function xaAirRtW1sDelimCode(b: unknown): unknown {
  if (((b === 32n) || (b === 9n) || (b === 10n) || (b === 13n))) {
    return 2n;
  } else if (((b === 40n) ||
    (b === 41n) ||
    (b === 59n) ||
    (b === 34n) ||
    (b === 39n) ||
    (b === 44n) ||
    (b === 96n))) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Builds the 256-byte parse-lisp delimiter classification LUT (rt_d_w1s_pl_delim) from 255 down to 0. */
export function xaAirRtW1sDelimBytesRev(b: unknown, acc: unknown): unknown {
  if ((b < 0n)) {
    return acc;
  } else {
    return xaAirRtW1sDelimBytesRev((b - 1n), cons(xaAirRtW1sDelimCode(b), acc));
  }
}

/**
 * Public export returning Wave 1 System static (data ...) forms: reader delimiter table,
 * parser/formatter keyword strings, and arena/apply/OS/exec error messages.
 */
export function xaAirRtW1sData(): unknown {
  return cons(
    [sym("data"), "rt_d_w1s_pl_delim", "raw", xaAirRtW1sDelimBytesRev(255n, null)],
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
  );
}

/** Part 1 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 6 routines. */
// local
function xaAirRtW1sHofRoutinesPart01(): unknown {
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
        [sym("u>"), sym("nenv"), 67108859n],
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
          [sym("totb"), sym("i64"), [sym("+"), 40n, [sym("shl"), sym("nenv"), 3n]]],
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
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 32n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("fn_ptr")],
          [sym("store"), sym("i64"), sym("pp"), 16n, sym("arity")],
          [sym("store"), sym("i64"), sym("pp"), 24n, sym("nenv")],
          [sym("store"), sym("val"), sym("pp"), 32n, sym("self_val")],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("nenv")],
              [sym("storex"), sym("val"), sym("pp"), sym("i"), 8n, 40n, [null]],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 4n]]]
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
        [sym("or"), [sym("<"), sym("nenv"), 0n], [sym(">"), sym("nenv"), 67108864n]],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("+"), 40n, [sym("*"), sym("nenv"), 8n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 32n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("fn_ptr")],
        [sym("store"), sym("i64"), sym("pp"), 16n, sym("arity")],
        [sym("store"), sym("i64"), sym("pp"), 24n, sym("nenv")],
        [sym("store"), sym("val"), sym("pp"), 32n, sym("self_val")],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nenv")],
            [sym("storex"), sym("val"), sym("pp"), sym("i"), 8n, 40n, [null]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 4n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_err_arity_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_err_arity"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_b_funcall",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("argc"), 1n], [sym("tailcall"), "rt_w1s_err_arity_val"]],
      [
        sym("let"),
        [[sym("clo"), sym("val"), [sym("load"), sym("val"), sym("argv"), 0n]]],
        [
          sym("tailcall"),
          "rt_call_clo",
          sym("clo"),
          [sym("-"), sym("argc"), 1n],
          [sym("+"), [sym("ptr->i64"), sym("argv")], 8n]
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
      [sym("if"), [sym("<"), sym("argc"), 2n], [sym("tailcall"), "rt_w1s_err_arity_val"]],
      [
        sym("let*"),
        [
          [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
          [sym("clo"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("av")], 0n]],
          [
            sym("tail"),
            sym("val"),
            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], [sym("-"), sym("argc"), 1n], 8n, 0n]
          ]
        ],
        [
          sym("tailcall"),
          "rt_w1s_apply",
          sym("clo"),
          sym("tail"),
          [sym("-"), sym("argc"), 2n],
          [sym("+"), sym("av"), 8n],
          1n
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
          [sym("!="), [sym("and"), sym("cw"), 7n], 4n],
          [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [
            [
              sym("entry"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4n]], 8n]
            ]
          ],
          [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_add"]], [sym("ret"), 1n]],
          [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_mul"]], [sym("ret"), 2n]],
          [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_list"]], [sym("ret"), 3n]],
          [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_vec"]], [sym("ret"), 4n]],
          [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_append"]], [sym("ret"), 5n]],
          [sym("if"), [sym("=="), sym("entry"), [sym("sym-addr"), "rt_b_string_append"]], [sym("ret"), 6n]],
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
          [sym("ret"), 0n]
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
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("=="), [sym("and"), sym("cw"), 7n], 4n],
            [sym("u<="), sym("npfx"), 16n]
          ],
          [
            sym("let"),
            [
              [
                sym("arity"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4n]], 16n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("arity"), 0n],
                [sym("<="), sym("arity"), 16n],
                [sym("<="), sym("npfx"), sym("arity")]
              ],
              [
                sym("let*"),
                [
                  [sym("buf_i"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 69800n]],
                  [sym("buf"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]],
                  [sym("i"), sym("i64"), 0n],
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
                    8n,
                    0n,
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8n, 0n]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("and"), [sym("=="), [sym("and"), sym("cur"), 7n], 1n], [sym("<"), sym("i"), sym("arity")]],
                  [
                    sym("storex"),
                    sym("i64"),
                    sym("buf"),
                    sym("i"),
                    8n,
                    0n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7n]
                  ],
                  [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("cur"), 7n], [sym("=="), sym("i"), sym("arity")]],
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
  ];
}

/** Part 2 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 5 routines. */
// local
function xaAirRtW1sHofRoutinesPart02(): unknown {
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
          [sym("kind"), sym("i64"), 0n],
          [
            sym("do_tick"),
            sym("b1"),
            [sym("and"), [sym("!="), sym("tick_p"), 0n], [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), sym("cnt"), 1030n],
          [sym("set!"), sym("kind"), [sym("call"), "rt_w1s_large_apply_kind", sym("clo")]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("not"), sym("do_tick")], [sym("u<="), sym("cnt"), 1030n]],
          [
            sym("let"),
            [[sym("c"), sym("i64"), [sym("val->i64"), sym("cur")]]],
            [
              sym("while"),
              [sym("and"), [sym("=="), [sym("and"), sym("c"), 7n], 1n], [sym("<"), sym("cnt"), 1030n]],
              [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
              [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15n]]
            ],
            [sym("set!"), sym("cur"), [sym("i64->val"), sym("c")]]
          ]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("if"), sym("do_tick"), [sym("call-void"), "rt_w1s_sb_tick"]],
          [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
          [
            sym("if"),
            [sym("=="), sym("cnt"), 1031n],
            [sym("set!"), sym("kind"), [sym("call"), "rt_w1s_large_apply_kind", sym("clo")]]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [
            sym("progn"),
            [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_aplist"], [sym("val->i64"), sym("cur")]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), sym("cnt"), 33554432n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]]],
          [
            sym("if"),
            [sym("and"), [sym("=="), [sym("and"), sym("cw"), 7n], 4n], [sym("<="), sym("cnt"), 16n]],
            [
              sym("let"),
              [
                [
                  sym("arity"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4n]], 16n]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("arity"), 0n], [sym("=="), sym("arity"), sym("cnt")]],
                [
                  sym("let*"),
                  [
                    [sym("buf_i"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 69800n]],
                    [sym("buf"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]],
                    [sym("i"), sym("i64"), 0n]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("npfx")],
                    [
                      sym("storex"),
                      sym("val"),
                      sym("buf"),
                      sym("i"),
                      8n,
                      0n,
                      [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8n, 0n]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
                      8n,
                      0n,
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                    ],
                    [
                      sym("set!"),
                      sym("cur"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
            [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("cnt"), 8n]]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [sym("vec"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("cnt")],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
              [sym("u<"), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
            ],
            [
              sym("let"),
              [
                [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]],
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
                  8n,
                  0n,
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8n, 0n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                  sym("storex"),
                  sym("i64"),
                  sym("dst"),
                  sym("i"),
                  8n,
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 7n]
                ],
                [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15n]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
                  [sym("+"), [sym("+"), sym("p"), 16n], [sym("*"), sym("i"), 8n]],
                  [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("prefix")], sym("i"), 8n, 0n]]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("set!"), sym("cur"), sym("tail")],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("+"), sym("p"), 16n], [sym("*"), sym("i"), 8n]],
                  [
                    sym("val->i64"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                  ]
                ],
                [
                  sym("set!"),
                  sym("cur"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("kind"), 1n],
            [sym("tailcall"), "rt_variadic_add", sym("vec"), sym("cnt"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("kind"), 2n],
            [sym("tailcall"), "rt_variadic_mul", sym("vec"), sym("cnt"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("kind"), 3n],
            [sym("tailcall"), "rt_variadic_list", sym("vec"), sym("cnt"), 0n]
          ],
          [sym("if"), [sym("=="), sym("kind"), 4n], [sym("ret"), sym("vec")]],
          [
            sym("if"),
            [sym("=="), sym("kind"), 5n],
            [sym("tailcall"), "rt_variadic_append", sym("vec"), sym("cnt"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("kind"), 6n],
            [sym("tailcall"), "rt_variadic_string_append", sym("vec"), sym("cnt"), 0n]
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
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [null]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 1n], [sym("tailcall"), "rt_b_car", sym("p")]],
        [
          sym("let*"),
          [
            [
              sym("inner"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 8n]
            ],
            [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
          ],
          [sym("if"), [sym("=="), sym("w2"), 7n], [sym("ret"), [null]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("w2"), 7n], 1n],
            [sym("tailcall"), "rt_b_car", sym("inner")]
          ],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1n]], 8n]]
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
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [null]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 1n], [sym("tailcall"), "rt_b_cdr", sym("p")]],
        [
          sym("let*"),
          [
            [
              sym("inner"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 16n]
            ],
            [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
          ],
          [sym("if"), [sym("=="), sym("w2"), 7n], [sym("ret"), [null]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("w2"), 7n], 1n],
            [sym("tailcall"), "rt_b_car", sym("inner")]
          ],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1n]], 8n]]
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
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [null]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 1n], [sym("tailcall"), "rt_b_car", sym("p")]],
        [
          sym("let*"),
          [
            [
              sym("inner"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 8n]
            ],
            [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
          ],
          [sym("if"), [sym("=="), sym("w2"), 7n], [sym("ret"), [null]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("w2"), 7n], 1n],
            [sym("tailcall"), "rt_b_cdr", sym("inner")]
          ],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1n]], 16n]]
        ]
      ]
    ]
  ];
}

/** Part 3 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 7 routines. */
// local
function xaAirRtW1sHofRoutinesPart03(): unknown {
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
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [null]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 1n], [sym("tailcall"), "rt_b_cdr", sym("p")]],
        [
          sym("let*"),
          [
            [
              sym("inner"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 16n]
            ],
            [sym("w2"), sym("i64"), [sym("val->i64"), sym("inner")]]
          ],
          [sym("if"), [sym("=="), sym("w2"), 7n], [sym("ret"), [null]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("w2"), 7n], 1n],
            [sym("tailcall"), "rt_b_cdr", sym("inner")]
          ],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w2"), 1n]], 16n]]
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
          [sym("is_sb"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("if"), sym("is_sb"), [sym("call-void"), "rt_w1s_sb_tick"]],
          [
            sym("let"),
            [
              [
                sym("hd"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_key_eq", sym("x"), sym("hd")], 0n],
              [sym("ret"), sym("cur")]
            ]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [sym("ret"), [null]]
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
          [sym("tg"), sym("i64"), [sym("and"), sym("xw"), 7n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("and"),
              [sym("!="), sym("tg"), 3n],
              [sym("and"), [sym("!="), sym("tg"), 0n], [sym("!="), sym("tg"), 7n]]
            ]
          ],
          [sym("tailcall"), "rt_w1s_member_slow", sym("x"), sym("lst")]
        ],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]]],
          [
            sym("while"),
            [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7n]],
                sym("xw")
              ],
              [sym("ret"), [sym("i64->val"), sym("cur")]]
            ],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ]
          ],
          [sym("ret"), [null]]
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
          [sym("is_sb"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("if"), sym("is_sb"), [sym("call-void"), "rt_w1s_sb_tick"]],
          [
            sym("let"),
            [
              [
                sym("entry"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("entry")], 7n], 1n],
              [
                sym("let"),
                [
                  [
                    sym("ek"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("entry")], 1n]], 8n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("call"), "rt_w1d_key_eq", sym("key"), sym("ek")], 0n],
                  [sym("ret"), sym("entry")]
                ]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [sym("ret"), [null]]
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
          [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("and"),
              [sym("!="), sym("tg"), 3n],
              [sym("and"), [sym("!="), sym("tg"), 0n], [sym("!="), sym("tg"), 7n]]
            ]
          ],
          [sym("tailcall"), "rt_w1s_assoc_slow", sym("key"), sym("alist")]
        ],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), [sym("val->i64"), sym("alist")]]],
          [
            sym("while"),
            [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n],
            [
              sym("let"),
              [
                [
                  sym("ew"),
                  sym("i64"),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7n]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), [sym("-"), sym("ew"), 1n], 7n], 0n],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                    sym("kw")
                  ],
                  [sym("ret"), [sym("i64->val"), sym("ew")]]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ]
          ],
          [sym("ret"), [null]]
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
          [sym("=="), sym("sb"), 2n],
          [
            sym("progn"),
            [sym("call-void"), "rt_sandbox_tick"],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
              [sym("call-void"), "rt_sandbox_tick"],
              [
                sym("let"),
                [
                  [
                    sym("hd"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                  ],
                  [
                    sym("tl"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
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
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let"),
            [
              [
                sym("hd"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
              ],
              [
                sym("tl"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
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
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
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
          [sym("u<"), sym("lim"), 24n],
          [sym("tailcall"), "rt_w1s_rev_copy_slow", sym("lst"), sym("acc_in")]
        ],
        [
          sym("let"),
          [[sym("slim"), sym("i64"), [sym("-"), sym("lim"), 24n]]],
          [
            sym("while"),
            [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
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
                [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7n]],
                [sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15n]],
                [sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("wp")]]
              ],
              [sym("store"), sym("i64"), sym("wpp"), 0n, 6152n],
              [sym("store"), sym("i64"), sym("wpp"), 8n, sym("hd")],
              [sym("store"), sym("i64"), sym("wpp"), 16n, sym("acc")],
              [sym("set!"), sym("acc"), [sym("or"), sym("wp"), 1n]],
              [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 24n]],
              [sym("set!"), sym("cur"), sym("tl")]
            ]
          ],
          [sym("hp-set"), sym("wp")],
          [sym("ret"), [sym("i64->val"), sym("acc")]]
        ]
      ]
    ]
  ];
}

/** Part 4 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sHofRoutinesPart04(): unknown {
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
        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("c0"), 1n], 7n], 0n], [sym("ret"), [null]]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_b_reverse", sym("lst")]
        ],
        [
          sym("let"),
          [
            [
              sym("c1"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c0")], 15n]]
            ]
          ],
          [sym("if"), [sym("=="), sym("c1"), 7n], [sym("ret"), sym("lst")]],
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
              [sym("tailcall"), "rt_w1s_rev_copy", sym("lst"), [null]]
            ],
            [
              sym("let"),
              [
                [sym("lo1"), sym("i64"), [sym("+"), sym("lo"), 1n]],
                [sym("span"), sym("i64"), [sym("-"), sym("ne"), sym("lo")]]
              ],
              [
                sym("if"),
                [sym("u>="), [sym("-"), sym("c0"), sym("lo1")], sym("span")],
                [sym("tailcall"), "rt_w1s_rev_copy", sym("lst"), [null]]
              ],
              [sym("store"), sym("ptr"), [sym("i64->ptr"), sym("c0")], 15n, [sym("i64->ptr"), 7n]],
              [
                sym("let"),
                [[sym("d1"), sym("i64"), [sym("-"), sym("c1"), sym("lo1")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("d1"), 7n], 0n], [sym("ret"), sym("lst")]],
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
                      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 15n]]
                    ]
                  ],
                  [sym("store"), sym("ptr"), [sym("i64->ptr"), sym("c1")], 15n, [sym("i64->ptr"), sym("c0")]],
                  [sym("if"), [sym("=="), sym("c2"), 7n], [sym("ret"), [sym("i64->val"), sym("c1")]]],
                  [
                    sym("let"),
                    [[sym("d2"), sym("i64"), [sym("-"), sym("c2"), sym("lo1")]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("d2"), 7n], 0n],
                      [sym("ret"), [sym("i64->val"), sym("c1")]]
                    ],
                    [
                      sym("if"),
                      [sym("u>="), sym("d2"), sym("span")],
                      [sym("tailcall"), "rt_w1s_rev_copy", [sym("i64->val"), sym("c2")], [sym("i64->val"), sym("c1")]]
                    ],
                    [
                      sym("let"),
                      [[sym("c3"), sym("ptr"), [sym("load"), sym("ptr"), [sym("i64->ptr"), sym("c2")], 15n]]],
                      [sym("store"), sym("ptr"), [sym("i64->ptr"), sym("c2")], 15n, [sym("i64->ptr"), sym("c1")]],
                      [
                        sym("if"),
                        [sym("=="), [sym("ptr->i64"), sym("c3")], 7n],
                        [sym("ret"), [sym("i64->val"), sym("c2")]]
                      ],
                      [
                        sym("let"),
                        [[sym("cur"), sym("ptr"), sym("c3")], [sym("acc"), sym("ptr"), [sym("i64->ptr"), sym("c2")]]],
                        [
                          sym("while"),
                          [sym("=="), 1n, 1n],
                          [
                            sym("let"),
                            [[sym("da"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur")], sym("lo1")]]],
                            [
                              sym("if"),
                              [sym("!="), [sym("and"), sym("da"), 7n], 0n],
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
                              [[sym("ca"), sym("ptr"), [sym("load"), sym("ptr"), sym("cur"), 15n]]],
                              [sym("store"), sym("ptr"), sym("cur"), 15n, sym("acc")],
                              [
                                sym("let"),
                                [[sym("db"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("ca")], sym("lo1")]]],
                                [
                                  sym("if"),
                                  [sym("!="), [sym("and"), sym("db"), 7n], 0n],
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
                                  [[sym("cb"), sym("ptr"), [sym("load"), sym("ptr"), sym("ca"), 15n]]],
                                  [sym("store"), sym("ptr"), sym("ca"), 15n, sym("cur")],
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
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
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
          [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
          [sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
        ],
        [
          sym("let"),
          [[sym("obj"), sym("i64"), [sym("-"), sym("wv"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 248n], 104n],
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
                    [sym("=="), sym("ab"), 0n],
                    [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                    [
                      sym("or"),
                      [sym("=="), [sym("tc-load"), sym("sandbox")], 0n],
                      [sym("=="), [sym("tc-load"), sym("sandbox")], 3n]
                    ],
                    [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                    [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                  ],
                  [sym("tailcall"), "rt_w1s_fbip_vec_set_old", sym("v"), sym("idx"), sym("val_v")]
                ],
                [sym("tailcall"), "rt_b_vec_set", sym("v"), sym("idx"), sym("val_v")]
              ]
            ],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let*"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [sym("storex"), sym("val"), [sym("i64->ptr"), sym("obj")], sym("i"), 8n, 16n, sym("val_v")],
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
        [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
          ],
          [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let*"),
            [
              [sym("slot"), sym("i64"), [sym("+"), [sym("+"), sym("obj"), 16n], [sym("shl"), sym("i"), 3n]]],
              [sym("ow"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]],
              [sym("otg"), sym("i64"), [sym("and"), sym("ow"), 7n]],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<"), [sym("-"), sym("otg"), 1n], 6n],
                [
                  sym("u<"),
                  [sym("-"), [sym("-"), sym("ow"), sym("otg")], sym("ns")],
                  [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                ]
              ],
              [
                sym("progn"),
                [sym("store"), sym("val"), [sym("i64->ptr"), sym("slot")], 0n, sym("val_v")],
                [sym("ret"), sym("v")]
              ]
            ],
            [sym("call-void"), "rt_rem_slot", sym("slot"), [sym("val->i64"), sym("val_v")]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ]
  ];
}

/** Part 5 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: compact `rt_apply_list_plain`. */
// local
function xaAirRtW1sHofRoutinesPart05(): unknown {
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
          [sym("!="), [sym("and"), sym("cw"), 7n], 4n],
          [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("cnt"), sym("i64"), 0n], [sym("cur"), sym("val"), sym("args")]],
          [
            sym("while"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
            [
              sym("if"),
              [sym("=="), sym("cnt"), 1031n],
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
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("set!"),
              sym("cur"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("val->i64"), sym("cur")], 7n],
            [
              sym("progn"),
              [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_aplist"], [sym("val->i64"), sym("cur")]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("<="), sym("cnt"), 16n],
            [
              sym("let"),
              [
                [
                  sym("arity"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 4n]], 16n]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("arity"), 0n], [sym("=="), sym("arity"), sym("cnt")]],
                [
                  sym("let*"),
                  [
                    [sym("buf_i"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 69800n]],
                    [sym("buf"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]],
                    [sym("i"), sym("i64"), 0n]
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
                      8n,
                      0n,
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                    ],
                    [
                      sym("set!"),
                      sym("cur"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ],
                  [sym("tailcall"), "rt_call_clo", sym("clo"), sym("cnt"), sym("buf_i")]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("cnt"), 8n]]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("vec"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("i"), sym("i64"), 0n]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("cnt")],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                [sym("u<"), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
              ],
              [
                sym("let"),
                [
                  [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]],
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
                    8n,
                    0n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 7n]
                  ],
                  [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
                    [sym("+"), [sym("+"), sym("p"), 16n], [sym("*"), sym("i"), 8n]],
                    [
                      sym("val->i64"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("cur"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ],
            [sym("tailcall"), "rt_call_clo_vec", sym("clo"), sym("vec")]
          ]
        ]
      ]
    ]
  ];
}

/** Assembles the hof-routines Alien-S v2 routine bundle by appending its 5 decomposed parts. */
export function xaAirRtW1sHofRoutines(): unknown {
  return append(
    xaAirRtW1sHofRoutinesPart01(),
    xaAirRtW1sHofRoutinesPart02(),
    xaAirRtW1sHofRoutinesPart03(),
    xaAirRtW1sHofRoutinesPart04(),
    xaAirRtW1sHofRoutinesPart05()
  );
}

/** Part 1 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sProcRoutinesPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_proc_lock",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_lock"]]]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let-mv"),
            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), sym("lp"), 0n, 0n, 1n],
            [sym("if"), sym("ok"), [sym("break")]]
          ],
          [sym("spin-hint")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_proc_unlock",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_lock"]], 0n, 0n]
    ]
  ];
}

/** Part 2 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sProcRoutinesPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_proc_spawn",
      [[sym("argv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("argv")], 7n], 1n],
        [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("av_stk"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2064n]]],
          [sym("av_buf"), sym("i64"), [sym("call"), "rt_w1s_argv_build", sym("argv"), sym("av_stk")]]
        ],
        [
          sym("let"),
          [
            [sym("slot_idx"), sym("i64"), -1n],
            [sym("handle_i"), sym("i64"), 0n],
            [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_proc_tab"]]
          ],
          [sym("call-void"), "rt_w1s_proc_lock"],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 64n],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 5n]]], 0n],
                  0n
                ],
                [sym("progn"), [sym("set!"), sym("slot_idx"), sym("i")], [sym("break")]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("slot_idx"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1s_proc_unlock"],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_full"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_generation"]]],
              [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0n]]
            ],
            [
              sym("if"),
              [sym("u>="), sym("gen"), 281474976710655n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_full"]],
                [sym("ret"), [null]]
              ]
            ],
            [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1n]],
            [sym("store"), sym("i64"), sym("gp"), 0n, sym("gen")],
            [sym("set!"), sym("handle_i"), [sym("or"), [sym("shl"), sym("gen"), 6n], sym("slot_idx")]],
            [
              sym("let"),
              [
                [
                  sym("sp"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]]
                ]
              ],
              [sym("store"), sym("i64"), sym("sp"), 0n, -1n],
              [sym("store"), sym("i64"), sym("sp"), 8n, 0n],
              [sym("store"), sym("i64"), sym("sp"), 16n, -1n],
              [sym("store"), sym("i64"), sym("sp"), 24n, -1n]
            ]
          ],
          [sym("call-void"), "rt_w1s_proc_unlock"],
          [
            sym("let*"),
            [
              [sym("p_in"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("p_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_in"), 524288n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("r1"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_lock"],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]],
                  0n,
                  0n
                ],
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_out"), 524288n]]],
              [
                sym("if"),
                [sym("<"), sym("r2"), 0n],
                [
                  sym("progn"),
                  [
                    sym("sys-void"),
                    sym("close"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0n]]
                  ],
                  [
                    sym("sys-void"),
                    sym("close"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4n]]
                  ],
                  [sym("call-void"), "rt_w1s_proc_lock"],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]],
                    0n,
                    0n
                  ],
                  [sym("call-void"), "rt_w1s_proc_unlock"],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("in_rd"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0n]]
                ],
                [
                  sym("in_wr"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4n]]
                ],
                [
                  sym("out_rd"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 0n]]
                ],
                [
                  sym("out_wr"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 4n]]
                ],
                [sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 17n, 0n, 0n, 0n, 0n]]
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
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0n],
                      sym("av_buf"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n],
                      sym("in_rd"),
                      sym("out_wr"),
                      -1n
                    ]
                  ]
                ],
                [sym("portable")]
              ],
              [
                sym("if"),
                [sym("<"), sym("pid"), 0n],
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
                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]],
                    0n,
                    0n
                  ],
                  [sym("call-void"), "rt_w1s_proc_unlock"],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("pid"), 0n],
                [
                  sym("let"),
                  [
                    [sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0n]],
                    [
                      sym("envp"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
                    ],
                    [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]]
                  ],
                  [sym("call-void"), "rt_w1s_sig_dfl_child"],
                  [
                    sym("if"),
                    [sym("=="), sym("in_rd"), 0n],
                    [sym("sys-void"), sym("fcntl"), 0n, 2n, 0n],
                    [sym("sys-void"), sym("dup3"), sym("in_rd"), 0n, 0n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("out_wr"), 1n],
                    [sym("sys-void"), sym("fcntl"), 1n, 2n, 0n],
                    [sym("sys-void"), sym("dup3"), sym("out_wr"), 1n, 0n]
                  ],
                  [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
                  [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
                  [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
                  [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
                  [
                    sym("let"),
                    [[sym("has_slash"), sym("i64"), 0n], [sym("clen"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [
                        sym("and"),
                        [sym("<"), sym("clen"), 480n],
                        [
                          sym("!="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                          0n
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                          47n
                        ],
                        [sym("set!"), sym("has_slash"), 1n]
                      ],
                      [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("has_slash"), 0n],
                      [sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")],
                      [
                        sym("if"),
                        [sym(">"), sym("clen"), 0n],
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
                    [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_pspawn_pre"]],
                    [sym("call-void"), "rt_write_all", 2n, sym("cmd0"), sym("clen")],
                    [
                      sym("if"),
                      [sym("!="), sym("has_slash"), 0n],
                      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_sexec_post2"]],
                      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_sexec_post"]]
                    ],
                    [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
                    [sym("sys-void"), sym("exit_group"), 127n]
                  ]
                ]
              ],
              [sym("sys-void"), sym("close"), sym("in_rd")],
              [sym("sys-void"), sym("close"), sym("out_wr")],
              [sym("call-void"), "rt_w1s_proc_lock"],
              [
                sym("let"),
                [
                  [
                    sym("sp"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]]
                  ]
                ],
                [sym("store"), sym("i64"), sym("sp"), 8n, sym("pid")],
                [sym("store"), sym("i64"), sym("sp"), 16n, sym("in_wr")],
                [sym("store"), sym("i64"), sym("sp"), 24n, sym("out_rd")],
                [sym("store"), sym("i64"), sym("sp"), 0n, sym("handle_i")]
              ],
              [sym("call-void"), "rt_w1s_proc_unlock"],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("handle_i"), 3n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 3 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sProcRoutinesPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_proc_write",
      [[sym("h"), sym("val")], [sym("data"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("data")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]]],
          [
            sym("if"),
            [sym("<"), sym("hi"), 64n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
              [sym("ret"), [null]]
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
                  [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("hi"), 63n], 5n]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("dw"), 7n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_lock"],
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("hi")],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w1s_proc_unlock"],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("old_fd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]]],
                  [sym("store"), sym("i64"), sym("sp"), 16n, -1n],
                  [sym("call-void"), "rt_w1s_proc_unlock"],
                  [sym("if"), [sym(">="), sym("old_fd"), 0n], [sym("sys-void"), sym("close"), sym("old_fd")]],
                  [sym("ret"), [sym("true")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("dw"), 7n], 2n],
              [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
            ],
            [sym("call-void"), "rt_w1s_proc_lock"],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("hi")],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]]],
              [
                sym("if"),
                [sym("<"), sym("fd"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1s_proc_unlock"],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030n, 0n]]],
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [
                  sym("if"),
                  [sym("<"), sym("dupfd"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                ],
                [
                  sym("let*"),
                  [
                    [sym("so"), sym("i64"), [sym("-"), sym("dw"), 2n]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
                    [
                      sym("rc"),
                      sym("i64"),
                      [sym("call"), "rt_w1s_write_all_chk", sym("dupfd"), [sym("+"), sym("so"), 16n], sym("slen")]
                    ]
                  ],
                  [sym("sys-void"), sym("close"), sym("dupfd")],
                  [
                    sym("if"),
                    [sym("<"), sym("rc"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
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
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]]],
          [
            sym("if"),
            [sym("<"), sym("hi"), 64n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
              [sym("ret"), [null]]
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
                  [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("hi"), 63n], 5n]]
                ]
              ]
            ],
            [sym("call-void"), "rt_w1s_proc_lock"],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("hi")],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]]],
              [
                sym("if"),
                [sym("<"), sym("fd"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1s_proc_unlock"],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("shr"), sym("fd"), 32n], 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1s_proc_unlock"],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rl_toolarge"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030n, 0n]]],
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [
                  sym("if"),
                  [sym("<"), sym("dupfd"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                ],
                [
                  sym("let"),
                  [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]],
                    0n,
                    [sym("+"), sym("dupfd"), 1n]
                  ],
                  [
                    sym("let"),
                    [[sym("line"), sym("val"), [sym("call"), "rt_w1s_fd_read_line", sym("dupfd"), sym("hi")]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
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
  ];
}

/** Part 4 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sProcRoutinesPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_proc_wait",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 16n],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]]],
          [
            sym("if"),
            [sym("<"), sym("hi"), 64n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
              [sym("ret"), [null]]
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
                  [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("hi"), 63n], 5n]]
                ]
              ]
            ],
            [sym("call-void"), "rt_w1s_proc_lock"],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("hi")],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_proc_handle"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("pid"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
                [sym("in_w"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                [sym("out_raw"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]],
                [
                  sym("out_r"),
                  sym("i64"),
                  [sym("if"), [sym("<"), sym("out_raw"), 0n], -1n, [sym("and"), sym("out_raw"), 2147483647n]]
                ]
              ],
              [sym("store"), sym("i64"), sym("sp"), 0n, -1n],
              [sym("store"), sym("i64"), sym("sp"), 8n, 0n],
              [sym("store"), sym("i64"), sym("sp"), 16n, -1n],
              [sym("store"), sym("i64"), sym("sp"), 24n, -1n],
              [sym("call-void"), "rt_w1s_proc_unlock"],
              [sym("if"), [sym(">="), sym("in_w"), 0n], [sym("sys-void"), sym("close"), sym("in_w")]],
              [
                sym("let"),
                [
                  [sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                  [sym("wrc"), sym("i64"), 0n],
                  [sym("reaped"), sym("i64"), 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0n, 0n],
                [
                  sym("if"),
                  [sym(">="), sym("out_r"), 0n],
                  [
                    sym("let"),
                    [
                      [sym("dbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048n]]],
                      [sym("pfd"), sym("ptr"), [sym("alloca"), 8n]],
                      [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
                      [sym("poll_ms"), sym("i64"), 5n]
                    ],
                    [
                      sym("while"),
                      [sym("=="), 1n, 1n],
                      [sym("set!"), sym("wrc"), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 1n, 0n]],
                      [sym("if"), [sym("=="), sym("wrc"), -4n], [sym("continue")]],
                      [
                        sym("if"),
                        [sym("!="), sym("wrc"), 0n],
                        [sym("progn"), [sym("set!"), sym("reaped"), 1n], [sym("break")]]
                      ],
                      [sym("store"), sym("i32"), sym("pfd"), 0n, [sym("trunc"), sym("i32"), sym("out_r")]],
                      [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), 1n]],
                      [sym("store"), sym("i16"), sym("pfd"), 6n, [sym("trunc"), sym("i16"), 0n]],
                      [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
                      [sym("store"), sym("i64"), sym("ts"), 8n, [sym("*"), sym("poll_ms"), 1000000n]],
                      [
                        sym("let"),
                        [
                          [
                            sym("prc"),
                            sym("i64"),
                            [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1n, [sym("ptr->i64"), sym("ts")], 0n, 8n]
                          ]
                        ],
                        [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
                        [sym("if"), [sym("<"), sym("prc"), 0n], [sym("break")]],
                        [
                          sym("if"),
                          [sym("=="), sym("prc"), 0n],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("<"), sym("poll_ms"), 50n],
                              [
                                sym("progn"),
                                [sym("set!"), sym("poll_ms"), [sym("+"), sym("poll_ms"), sym("poll_ms")]],
                                [sym("if"), [sym(">"), sym("poll_ms"), 50n], [sym("set!"), sym("poll_ms"), 50n]]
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
                              [sym("and"), [sym("sext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6n]], 65535n]
                            ]
                          ],
                          [sym("if"), [sym("=="), [sym("and"), sym("rev"), 1n], 0n], [sym("break")]],
                          [sym("set!"), sym("poll_ms"), 5n],
                          [
                            sym("let"),
                            [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("out_r"), sym("dbuf"), 2048n]]],
                            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                            [sym("if"), [sym("<="), sym("rc"), 0n], [sym("break")]]
                          ]
                        ]
                      ]
                    ],
                    [sym("sys-void"), sym("close"), sym("out_r")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("reaped"), 0n],
                  [
                    sym("while"),
                    [sym("=="), 1n, 1n],
                    [sym("set!"), sym("wrc"), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0n, 0n]],
                    [sym("if"), [sym("!="), sym("wrc"), -4n], [sym("break")]]
                  ]
                ],
                [sym("call-void"), "rt_w1s_proc_lock"],
                [sym("store"), sym("i64"), sym("sp"), 0n, 0n],
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [
                  sym("if"),
                  [sym("<"), sym("wrc"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("status"),
                      sym("i64"),
                      [
                        sym("and"),
                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wst")], 0n]],
                        65535n
                      ]
                    ],
                    [sym("sig"), sym("i64"), [sym("and"), sym("status"), 127n]],
                    [
                      sym("code"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("=="), sym("sig"), 0n],
                        [sym("and"), [sym("shr"), sym("status"), 8n], 255n],
                        [sym("+"), 128n, sym("sig")]
                      ]
                    ]
                  ],
                  [sym("ret"), [sym("fix-word"), [sym("shl"), sym("code"), 3n]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Assembles the proc-routines Alien-S v2 routine bundle by appending its 4 decomposed parts. */
export function xaAirRtW1sProcRoutines(): unknown {
  return append(
    xaAirRtW1sProcRoutinesPart01(),
    xaAirRtW1sProcRoutinesPart02(),
    xaAirRtW1sProcRoutinesPart03(),
    xaAirRtW1sProcRoutinesPart04()
  );
}

/** Part 1 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 10 routines. */
// local
function xaAirRtW1sCliRoutinesPart01(): unknown {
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
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("content")], 2n]], 8n]
          ],
          [sym("pos"), sym("i64"), 0n],
          [sym("acc"), sym("val"), [null]]
        ],
        [
          sym("while"),
          [sym("<"), sym("pos"), sym("slen")],
          [
            sym("let*"),
            [
              [sym("base"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("content")], 2n], 16n]],
              [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
              [sym("eol"), sym("i64"), sym("pos")]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("<"), sym("eol"), sym("slen")],
                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), sym("eol")]], 10n]
              ],
              [sym("set!"), sym("eol"), [sym("+"), sym("eol"), 1n]]
            ],
            [
              sym("let"),
              [[sym("ls"), sym("i64"), sym("pos")], [sym("le"), sym("i64"), sym("eol")]],
              [
                sym("set!"),
                sym("pos"),
                [sym("if"), [sym("<"), sym("eol"), sym("slen")], [sym("+"), sym("eol"), 1n], sym("eol")]
              ],
              [
                sym("while"),
                [sym("<"), sym("ls"), sym("le")],
                [
                  sym("let"),
                  [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), sym("ls")]]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("c"), 32n], [sym("=="), sym("c"), 9n], [sym("=="), sym("c"), 13n]],
                    [sym("set!"), sym("ls"), [sym("+"), sym("ls"), 1n]],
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
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), [sym("-"), sym("le"), 1n]]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("c"), 32n], [sym("=="), sym("c"), 9n], [sym("=="), sym("c"), 13n]],
                    [sym("set!"), sym("le"), [sym("-"), sym("le"), 1n]],
                    [sym("break")]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("<"), sym("ls"), sym("le")],
                  [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), sym("ls")]], 35n]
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
                        [sym("fix-word"), [sym("shl"), sym("ls"), 3n]],
                        [sym("fix-word"), [sym("shl"), sym("le"), 3n]]
                      ]
                    ],
                    [sym("fsrc"), sym("val"), [sym("call"), "rt_b_read_file", sym("fname")]],
                    [sym("forms"), sym("val"), [sym("call"), "rt_parse_lisp", sym("fsrc")]]
                  ],
                  [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("forms")], 7n], 1n],
                    [
                      sym("let*"),
                      [
                        [sym("pobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("forms")], 1n]],
                        [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pobj")], 8n]],
                        [sym("tl"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pobj")], 16n]]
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
      [sym("if"), [sym("=="), sym("cstr"), 0n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [sym("sobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8n]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sobj"), 16n]]],
          [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cstr")]],
          [sym("i"), sym("i64"), 0n]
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
              [sym("ret"), 0n]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cp"), sym("slen")]], 0n],
          [sym("ret"), 1n],
          [sym("ret"), 0n]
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
      [sym("if"), [sym("=="), sym("val_cstr"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("val_cstr")]],
          [sym("acc"), sym("i64"), 0n],
          [sym("n"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("n")]]]],
            [sym("if"), [sym("=="), sym("c"), 0n], [sym("break")]],
            [sym("if"), [sym("or"), [sym("<"), sym("c"), 48n], [sym(">"), sym("c"), 57n]], [sym("ret"), 0n]],
            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
            [sym("if"), [sym(">"), sym("n"), 18n], [sym("ret"), 0n]],
            [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10n], [sym("-"), sym("c"), 48n]]]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("n"), 0n], [sym("u>"), sym("acc"), sym("max_v")]],
          [sym("ret"), 0n],
          [sym("ret"), 1n]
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
      [sym("if"), [sym("=="), sym("val_cstr"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("val_cstr")]], [sym("i"), sym("i64"), 0n]],
        [
          sym("let"),
          [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]]]],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("c0"), 45n], [sym("=="), sym("c0"), 43n]],
            [sym("set!"), sym("i"), 1n]
          ]
        ],
        [
          sym("let"),
          [[sym("start"), sym("i64"), sym("i")]],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]]]],
              [sym("if"), [sym("=="), sym("c"), 0n], [sym("break")]],
              [sym("if"), [sym("or"), [sym("<"), sym("c"), 48n], [sym(">"), sym("c"), 57n]], [sym("ret"), 0n]],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("if"), [sym(">"), sym("i"), sym("start")], [sym("ret"), 1n], [sym("ret"), 0n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_cli_vcf_die_missing",
      [[sym("flag_cstr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_err"]],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_miss"]],
      [sym("call-void"), "rt_prof_write_cstr_raw", 2n, sym("flag_cstr")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_miss2"]],
      [sym("sys-void"), sym("exit_group"), 2n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_cli_vcf_die_invalid",
      [[sym("flag_cstr"), sym("i64")], [sym("val_cstr"), sym("i64")], [sym("detail"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_err"]],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_inv"]],
      [sym("call-void"), "rt_prof_write_cstr_raw", 2n, sym("val_cstr")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_inv2"]],
      [sym("call-void"), "rt_prof_write_cstr_raw", 2n, sym("flag_cstr")],
      [sym("call-void"), "rt_write_cstr", 2n, sym("detail")],
      [sym("sys-void"), sym("exit_group"), 2n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_cli_vcf_die_unknown",
      [[sym("flag_cstr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_err"]],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_unk"]],
      [sym("call-void"), "rt_prof_write_cstr_raw", 2n, sym("flag_cstr")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_vcf_unk2"]],
      [sym("sys-void"), sym("exit_group"), 2n],
      [sym("ret")]
    ]
  ];
}

/** Part 2 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines. */
// local
function xaAirRtW1sCliRoutinesPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_cli_cstr_in_words",
      [[sym("cstr"), sym("i64")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("cstr"), 0n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [sym("sobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8n]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sobj"), 16n]]],
          [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cstr")]],
          [sym("pos"), sym("i64"), 0n]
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
                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]], 32n]
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
            ],
            [
              sym("let"),
              [
                [sym("tlen"), sym("i64"), [sym("-"), sym("pos"), sym("start")]],
                [sym("j"), sym("i64"), 0n],
                [sym("ok"), sym("i64"), 1n]
              ],
              [
                sym("if"),
                [sym(">"), sym("tlen"), 0n],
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
                      [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("ok"), 0n],
                      [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cp"), sym("tlen")]], 0n]
                    ],
                    [sym("ret"), 1n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("pos"), sym("slen")],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
            ]
          ]
        ],
        [sym("ret"), 0n]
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
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("argc"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0n]
          ],
          [
            sym("argv"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n]
          ],
          [sym("i"), sym("i64"), 1n]
        ],
        [sym("if"), [sym("=="), sym("argv"), 0n], [sym("ret")]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let"),
            [
              [
                sym("arg"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8n, 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("arg"), 0n], [sym("break")]],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_dd"]], 0n],
              [sym("ret")]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_gcsz"]], 0n],
                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_gcth"]], 0n]
              ],
              [
                sym("progn"),
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("if"),
                  [sym(">="), sym("i"), sym("argc")],
                  [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                ],
                [
                  sym("let"),
                  [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8n, 0n]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_cli_validate_u64", sym("v"), 4294967296n], 0n],
                    [
                      sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      sym("arg"),
                      sym("v"),
                      [sym("data"), "rt_d_w1s_vcf_invgc"]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_s"]], 0n],
              [
                sym("progn"),
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("if"),
                  [sym(">="), sym("i"), sym("argc")],
                  [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                ],
                [
                  sym("let"),
                  [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8n, 0n]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_cli_validate_u64", sym("v"), 1099511627776n], 0n],
                    [
                      sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      sym("arg"),
                      sym("v"),
                      [sym("data"), "rt_d_w1s_vcf_invs"]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_bench"]], 0n],
              [
                sym("progn"),
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("if"),
                  [sym(">="), sym("i"), sym("argc")],
                  [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                ],
                [
                  sym("let"),
                  [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8n, 0n]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_cli_validate_u64", sym("v"), 4294967295n], 0n],
                    [
                      sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      sym("arg"),
                      sym("v"),
                      [sym("data"), "rt_d_w1s_vcf_invb"]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("call"), "rt_cli_cstr_eq_str", sym("arg"), [sym("data"), "rt_d_w1s_fl_intarg"]],
                0n
              ],
              [
                sym("progn"),
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("if"),
                  [sym(">="), sym("i"), sym("argc")],
                  [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                ],
                [
                  sym("let"),
                  [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv")], sym("i"), 8n, 0n]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_cli_validate_int", sym("v")], 0n],
                    [
                      sym("call-void"),
                      "rt_cli_vcf_die_invalid",
                      sym("arg"),
                      sym("v"),
                      [sym("data"), "rt_d_w1s_vcf_invint"]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_cli_is_val_flag", sym("arg")], 0n],
              [
                sym("progn"),
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("if"),
                  [sym(">="), sym("i"), sym("argc")],
                  [sym("call-void"), "rt_cli_vcf_die_missing", sym("arg")]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_cli_is_bool_flag", sym("arg")], 0n],
              [sym("progn"), [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]], [sym("continue")]]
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
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [sym("ca"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("pa"), sym("i")]]],
              [sym("cb"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("pb"), sym("i")]]]
            ],
            [sym("if"), [sym("!="), sym("ca"), sym("cb")], [sym("ret"), 0n]],
            [sym("if"), [sym("=="), sym("ca"), 0n], [sym("ret"), 1n]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 3 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sCliRoutinesPart03(): unknown {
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
          [sym("n"), sym("i64"), 0n],
          [sym("got"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [sym("pos"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0n]],
              [sym("end_i"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
              [sym("ch"), sym("i64"), -1n]
            ],
            [
              sym("if"),
              [sym("<"), sym("pos"), sym("end_i")],
              [
                sym("progn"),
                [sym("set!"), sym("ch"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ip"), sym("pos")]]],
                [sym("store"), sym("i64"), sym("sp"), 0n, [sym("+"), sym("pos"), 1n]]
              ],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let"),
                  [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), sym("in_buf"), 65536n]]],
                  [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                  [sym("if"), [sym("<="), sym("rc"), 0n], [sym("break")]],
                  [sym("store"), sym("i64"), sym("sp"), 8n, sym("rc")],
                  [sym("set!"), sym("ch"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ip"), 0n]]],
                  [sym("store"), sym("i64"), sym("sp"), 0n, 1n],
                  [sym("break")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("ch"), 0n],
              [sym("if"), [sym("=="), sym("got"), 0n], [sym("ret"), -1n], [sym("break")]]
            ],
            [sym("set!"), sym("got"), 1n],
            [sym("if"), [sym("=="), sym("ch"), 10n], [sym("break")]],
            [
              sym("if"),
              [sym("<"), sym("n"), 65534n],
              [
                sym("progn"),
                [sym("store"), sym("i8"), sym("lp"), sym("n"), [sym("trunc"), sym("i8"), sym("ch")]],
                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym(">"), sym("n"), 0n],
            [
              sym("=="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), [sym("-"), sym("n"), 1n]]],
              13n
            ]
          ],
          [sym("set!"), sym("n"), [sym("-"), sym("n"), 1n]]
        ],
        [sym("store"), sym("i8"), sym("lp"), sym("n"), [sym("trunc"), sym("i8"), 0n]],
        [sym("ret"), sym("n")]
      ]
    ]
  ];
}

/** Part 4 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sCliRoutinesPart04(): unknown {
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
      null,
      [
        sym("let"),
        [[sym("etab"), sym("i64"), [sym("sym-addr"), "xa_exports_table"]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("init_cstr"), 0n], [sym("=="), sym("step_cstr"), 0n]],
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
                [sym("!="), sym("reply_cstr"), 0n],
                [sym("call"), "rt_find_export", sym("etab"), sym("reply_cstr")],
                [null]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), [sym("val->i64"), sym("init_clo")], 0n],
              [sym("=="), [sym("val->i64"), sym("step_clo")], 0n],
              [
                sym("and"),
                [sym("!="), sym("reply_cstr"), 0n],
                [sym("=="), [sym("val->i64"), sym("reply_clo")], 0n]
              ]
            ],
            [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_bad_call"]], [sym("ret")]]
          ],
          [
            sym("let*"),
            [
              [sym("state"), sym("val"), [sym("call"), "rt_apply_list", sym("init_clo"), [null]]],
              [sym("fd"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("!="), sym("sfile_cstr"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100n, sym("sfile_cstr"), 524288n, 0n]],
                [
                  sym("if"),
                  [sym("<"), sym("fd"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret")]]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("line_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]],
                [sym("turn_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 1048576n, 0n]],
                [sym("in_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]],
                [sym("rb_st_addr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
                [sym("turn_num"), sym("i64"), 0n],
                [sym("eof_flag"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<="), sym("line_buf"), 0n],
                  [sym("<="), sym("turn_buf"), 0n],
                  [sym("<="), sym("in_buf"), 0n]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">"), sym("line_buf"), 0n],
                    [sym("sys-void"), sym("munmap"), sym("line_buf"), 65536n]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("turn_buf"), 0n],
                    [sym("sys-void"), sym("munmap"), sym("turn_buf"), 1048576n]
                  ],
                  [sym("if"), [sym(">"), sym("in_buf"), 0n], [sym("sys-void"), sym("munmap"), sym("in_buf"), 65536n]],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("sfile_cstr"), 0n], [sym(">="), sym("fd"), 0n]],
                    [sym("sys-void"), sym("close"), sym("fd")]
                  ],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret")]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rb_st_addr")], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rb_st_addr")], 8n, 0n],
              [
                sym("while"),
                [sym("=="), sym("eof_flag"), 0n],
                [
                  sym("let"),
                  [[sym("tlen"), sym("i64"), 0n]],
                  [
                    sym("if"),
                    [sym("!="), sym("tsep_cstr"), 0n],
                    [
                      sym("while"),
                      [sym("=="), 1n, 1n],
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
                          [sym("<"), sym("rlen"), 0n],
                          [sym("progn"), [sym("set!"), sym("eof_flag"), 1n], [sym("break")]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("call"), "rt_cli_repl_cstr_eq", sym("line_buf"), sym("tsep_cstr")], 0n],
                          [sym("break")]
                        ],
                        [
                          sym("if"),
                          [sym(">"), sym("tlen"), 0n],
                          [
                            sym("if"),
                            [sym("<"), sym("tlen"), 1048570n],
                            [
                              sym("progn"),
                              [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("turn_buf")],
                                sym("tlen"),
                                [sym("trunc"), sym("i8"), 10n]
                              ],
                              [sym("set!"), sym("tlen"), [sym("+"), sym("tlen"), 1n]]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym(">"), sym("rlen"), 0n],
                            [sym("<"), [sym("+"), sym("tlen"), sym("rlen")], 1048570n]
                          ],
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
                      [sym("if"), [sym("<"), sym("rlen"), 0n], [sym("break")]],
                      [
                        sym("if"),
                        [sym(">"), sym("rlen"), 0n],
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
                    [sym("and"), [sym("!="), sym("eof_flag"), 0n], [sym("=="), sym("tlen"), 0n]],
                    [sym("break")]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("turn_buf")]],
                      [sym("s"), sym("i64"), 0n],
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
                            [sym("=="), sym("c"), 32n],
                            [sym("=="), sym("c"), 9n],
                            [sym("=="), sym("c"), 10n],
                            [sym("=="), sym("c"), 13n]
                          ],
                          [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]],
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
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("-"), sym("e"), 1n]]]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("c"), 32n],
                            [sym("=="), sym("c"), 9n],
                            [sym("=="), sym("c"), 10n],
                            [sym("=="), sym("c"), 13n]
                          ],
                          [sym("set!"), sym("e"), [sym("-"), sym("e"), 1n]],
                          [sym("break")]
                        ]
                      ]
                    ],
                    [sym("if"), [sym(">="), sym("s"), sym("e")], [sym("continue")]],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), sym("tsep_cstr"), 0n],
                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), sym("s")]], 35n]
                      ],
                      [sym("continue")]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("-"), sym("e"), sym("s")], 4n],
                      [
                        sym("let"),
                        [
                          [
                            sym("c0"),
                            sym("i64"),
                            [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), sym("s")]], 32n]
                          ],
                          [
                            sym("c1"),
                            sym("i64"),
                            [
                              sym("or"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("+"), sym("s"), 1n]]],
                              32n
                            ]
                          ],
                          [
                            sym("c2"),
                            sym("i64"),
                            [
                              sym("or"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("+"), sym("s"), 2n]]],
                              32n
                            ]
                          ],
                          [
                            sym("c3"),
                            sym("i64"),
                            [
                              sym("or"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("tp"), [sym("+"), sym("s"), 3n]]],
                              32n
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("=="), sym("c2"), 105n],
                            [sym("=="), sym("c3"), 116n],
                            [
                              sym("or"),
                              [sym("and"), [sym("=="), sym("c0"), 113n], [sym("=="), sym("c1"), 117n]],
                              [sym("and"), [sym("=="), sym("c0"), 101n], [sym("=="), sym("c1"), 120n]]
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
                        [sym("a1"), sym("val"), [sym("call"), "rt_b_cons", sym("state"), [null]]],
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
                              [sym("!="), sym("reply_cstr"), 0n],
                              [sym("call"), "rt_apply_list", sym("reply_clo"), [sym("call"), "rt_b_cons", sym("state"), [null]]],
                              sym("state")
                            ]
                          ],
                          [
                            sym("outs"),
                            sym("val"),
                            [
                              sym("if"),
                              [sym("=="), [sym("and"), [sym("val->i64"), sym("outv")], 7n], 2n],
                              sym("outv"),
                              [sym("call"), "rt_b_format_sexp", sym("outv")]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("turn_num"), [sym("+"), sym("turn_num"), 1n]],
                        [
                          sym("if"),
                          [sym("!="), sym("raw_flag"), 0n],
                          [
                            sym("progn"),
                            [sym("call-void"), "rt_write_cstr", 1n, sym("outs")],
                            [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_nl"]]
                          ],
                          [
                            sym("progn"),
                            [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_w1s_turn_h1"]],
                            [sym("call-void"), "rt_prof_write_u64", 1n, sym("turn_num")],
                            [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_w1s_turn_h2"]],
                            [sym("call-void"), "rt_write_cstr", 1n, sym("outs")],
                            [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_w1s_turn_e1"]],
                            [sym("call-void"), "rt_prof_write_u64", 1n, sym("turn_num")],
                            [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_w1s_turn_h2"]]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("sys-void"), sym("munmap"), sym("line_buf"), 65536n],
              [sym("sys-void"), sym("munmap"), sym("turn_buf"), 1048576n],
              [sym("sys-void"), sym("munmap"), sym("in_buf"), 65536n],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("sfile_cstr"), 0n], [sym(">="), sym("fd"), 0n]],
                [sym("sys-void"), sym("close"), sym("fd")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 5 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sCliRoutinesPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_cli_no_comp_daemon",
      null,
      sym("->"),
      null,
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_bad_call"]],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_cli_run_comp_daemon",
      null,
      sym("->"),
      null,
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
              [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w1s_dmn_pfx"]], 2n], 16n]
            ]
          ],
          [
            sym("comp_clo"),
            sym("val"),
            [
              sym("call"),
              "rt_find_export",
              sym("etab"),
              [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w1s_dmn_comp"]], 2n], 16n]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("val->i64"), sym("pfx_clo")], 0n],
            [sym("=="), [sym("val->i64"), sym("comp_clo")], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_bad_call"]], [sym("ret")]]
        ],
        [
          sym("let"),
          [[sym("pfx"), sym("val"), [sym("call"), "rt_apply_list", sym("pfx_clo"), [null]]]],
          [sym("call-void"), "rt_w1s_helper_reap", 100n],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [[sym("line"), sym("val"), [sym("call"), "rt_b_read_line"]]],
              [sym("call-void"), "rt_w1s_helper_reap", 0n],
              [sym("if"), [sym("=="), [sym("val->i64"), sym("line")], 7n], [sym("break")]],
              [
                sym("let*"),
                [
                  [sym("lobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("line")], 2n]],
                  [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lobj")], 8n]]
                ],
                [sym("if"), [sym("<="), sym("slen"), 0n], [sym("continue")]],
                [
                  sym("let*"),
                  [
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("lobj"), 16n]]],
                    [sym("b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), 0n]]]
                  ],
                  [sym("if"), [sym("=="), sym("b0"), 113n], [sym("break")]],
                  [
                    sym("let"),
                    [
                      [sym("is_man"), sym("i64"), [sym("if"), [sym("=="), sym("b0"), 109n], 1n, 0n]],
                      [sym("p1"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("p1"), sym("slen")],
                      [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), sym("p1")]]]],
                        [sym("if"), [sym("or"), [sym("=="), sym("c"), 9n], [sym("=="), sym("c"), 32n]], [sym("break")]],
                        [sym("set!"), sym("p1"), [sym("+"), sym("p1"), 1n]]
                      ]
                    ],
                    [sym("if"), [sym(">="), sym("p1"), sym("slen")], [sym("continue")]],
                    [
                      sym("let"),
                      [[sym("p2"), sym("i64"), [sym("+"), sym("p1"), 1n]]],
                      [
                        sym("while"),
                        [sym("<"), sym("p2"), sym("slen")],
                        [
                          sym("let"),
                          [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lp"), sym("p2")]]]],
                          [sym("if"), [sym("or"), [sym("=="), sym("c"), 9n], [sym("=="), sym("c"), 32n]], [sym("break")]],
                          [sym("set!"), sym("p2"), [sym("+"), sym("p2"), 1n]]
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
                              [sym("fix-word"), [sym("shl"), [sym("+"), sym("p1"), 1n], 3n]],
                              [sym("fix-word"), [sym("shl"), sym("p2"), 3n]]
                            ]
                          ],
                          [
                            sym("out_path"),
                            sym("val"),
                            [
                              sym("call"),
                              "rt_b_substring",
                              sym("line"),
                              [sym("fix-word"), [sym("shl"), [sym("+"), sym("p2"), 1n], 3n]],
                              [sym("fix-word"), [sym("shl"), sym("slen"), 3n]]
                            ]
                          ],
                          [
                            sym("forms"),
                            sym("val"),
                            [
                              sym("if"),
                              [sym("!="), sym("is_man"), 0n],
                              [sym("call"), "rt_cli_aln_manifest_val", sym("src_path")],
                              [sym("call"), "rt_parse_lisp", [sym("call"), "rt_b_read_file", sym("src_path")]]
                            ]
                          ],
                          [sym("a1"), sym("val"), [sym("call"), "rt_b_cons", sym("pfx"), [null]]],
                          [sym("a2"), sym("val"), [sym("call"), "rt_b_cons", sym("forms"), sym("a1")]],
                          [sym("packed"), sym("val"), [sym("call"), "rt_apply_list", sym("comp_clo"), sym("a2")]],
                          [sym("_w"), sym("val"), [sym("call"), "rt_b_write_elf_raw", sym("out_path"), sym("packed")]]
                        ],
                        [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_w1s_ok_pfx"]],
                        [sym("call-void"), "rt_write_cstr", 1n, sym("out_path")],
                        [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_nl"]]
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
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nbytes")],
          [
            sym("let*"),
            [
              [sym("j"), sym("i64"), [sym("shl"), sym("i"), 1n]],
              [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("j")]]],
              [
                sym("c1"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("j"), 1n]]]
              ],
              [sym("l0"), sym("i64"), [sym("or"), sym("c0"), 32n]],
              [sym("l1"), sym("i64"), [sym("or"), sym("c1"), 32n]],
              [
                sym("h0"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("c0"), 48n], [sym("<="), sym("c0"), 57n]],
                  [sym("-"), sym("c0"), 48n],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("l0"), 97n], [sym("<="), sym("l0"), 102n]],
                    [sym("-"), sym("l0"), 87n],
                    -1n
                  ]
                ]
              ],
              [
                sym("h1"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("c1"), 48n], [sym("<="), sym("c1"), 57n]],
                  [sym("-"), sym("c1"), 48n],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("l1"), 97n], [sym("<="), sym("l1"), 102n]],
                    [sym("-"), sym("l1"), 87n],
                    -1n
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("or"), [sym("<"), sym("h0"), 0n], [sym("<"), sym("h1"), 0n]], [sym("ret"), 0n]],
            [
              sym("store"),
              sym("i8"),
              sym("dp"),
              sym("i"),
              [sym("trunc"), sym("i8"), [sym("or"), [sym("shl"), sym("h0"), 4n], sym("h1")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_cli_write_elf_hex",
      [[sym("path"), sym("val")], [sym("hex_str"), sym("val")]],
      sym("->"),
      null,
      [
        sym("let"),
        [[sym("tag"), sym("i64"), [sym("and"), [sym("val->i64"), sym("hex_str")], 7n]]],
        [
          sym("if"),
          [sym("=="), sym("tag"), 2n],
          [
            sym("let*"),
            [
              [sym("ho0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hex_str")], 2n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho0")], 8n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("slen"), 1n], 0n],
              [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
            ],
            [
              sym("let*"),
              [
                [sym("nbytes"), sym("i64"), [sym("shr"), sym("slen"), 1n]],
                [sym("raw"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("nbytes"), 0n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("nbytes"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("ok"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_w1s_hex_decode_chunk",
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("hex_str")], 2n], 16n]],
                        sym("nbytes"),
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("raw")], 2n], 16n]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("ok"), 0n],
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
                      [sym("fix-word"), [sym("shl"), 493n, 3n]]
                    ]
                  ]
                ],
                [sym("ret")]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("tag"), 1n],
            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret")]],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("val->i64"), sym("hex_str")]], [sym("tot"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
                [
                  sym("let"),
                  [[sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7n]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("el"), 7n], 2n],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret")]]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("el"), 2n]], 8n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("slen"), 1n], 0n],
                      [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                    ],
                    [
                      sym("let"),
                      [[sym("nb"), sym("i64"), [sym("shr"), sym("slen"), 1n]]],
                      [
                        sym("if"),
                        [sym("u>"), sym("nb"), [sym("-"), 67108864n, sym("tot")]],
                        [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                      ],
                      [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("nb")]]
                    ]
                  ],
                  [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15n]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("cur"), 7n],
                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
              ],
              [
                sym("let*"),
                [
                  [sym("raw"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("tot"), 0n]],
                  [sym("dp0"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("raw")], 2n], 16n]],
                  [sym("off"), sym("i64"), 0n],
                  [sym("p"), sym("i64"), [sym("val->i64"), sym("hex_str")]]
                ],
                [
                  sym("while"),
                  [sym("=="), [sym("and"), sym("p"), 7n], 1n],
                  [
                    sym("let*"),
                    [
                      [sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 7n]],
                      [sym("sobj"), sym("i64"), [sym("-"), sym("el"), 2n]],
                      [
                        sym("nb"),
                        sym("i64"),
                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8n], 1n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">"), sym("nb"), 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("ok"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_w1s_hex_decode_chunk",
                              [sym("i64->ptr"), [sym("+"), sym("sobj"), 16n]],
                              sym("nb"),
                              [sym("i64->ptr"), [sym("+"), sym("dp0"), sym("off")]]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("ok"), 0n],
                          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret")]]
                        ],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("nb")]]
                      ]
                    ],
                    [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 15n]]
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
                        [sym("fix-word"), [sym("shl"), 493n, 3n]]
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
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
          ],
          [sym("idx"), sym("i64"), 0n]
        ],
        [sym("if"), [sym("=="), sym("envp"), 0n], [sym("ret"), 0n]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("ent"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("envp")], sym("idx"), 8n, 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("ent"), 0n], [sym("break")]],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), sym("pfx"), sym("plen")], 0n],
              [sym("ret"), 1n]
            ],
            [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 6 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines. */
// local
function xaAirRtW1sCliRoutinesPart06(): unknown {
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
            [sym("and"), [sym("=="), sym("kind"), 1n], [sym("u>="), sym("start"), sym("end")]],
            [sym("ret"), -1n]
          ],
          [sym("call-void"), "rt_w1s_helper_reap", 0n],
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 131072n, 3n, 34n, -1n, 0n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [sym("ret"), -1n]
            ],
            [
              sym("let*"),
              [
                [sym("stk"), sym("i64"), [sym("and"), [sym("+"), sym("m"), 65535n], -65536n]],
                [sym("tail"), sym("i64"), [sym("-"), [sym("+"), sym("m"), 131072n], [sym("+"), sym("stk"), 65536n]]],
                [sym("sp"), sym("i64"), [sym("+"), sym("stk"), 65464n]]
              ],
              [
                sym("if"),
                [sym("u>"), sym("stk"), sym("m")],
                [sym("sys-void"), sym("munmap"), sym("m"), [sym("-"), sym("stk"), sym("m")]]
              ],
              [
                sym("if"),
                [sym(">"), sym("tail"), 0n],
                [sym("sys-void"), sym("munmap"), [sym("+"), sym("stk"), 65536n], sym("tail")]
              ],
              [sym("impl"), [sym("aarch64"), [sym("set!"), sym("sp"), [sym("+"), sym("stk"), 65472n]]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n, [sym("sys"), sym("getpid")]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n, sym("kind")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16n, sym("start")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24n, sym("end")],
              [
                sym("let"),
                [[sym("pid"), sym("i64"), [sym("call"), "rt_w1s_helper_fork", sym("sp")]]],
                [sym("if"), [sym("<"), sym("pid"), 0n], [sym("sys-void"), sym("munmap"), sym("stk"), 65536n]],
                [sym("ret"), sym("pid")]
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), -1n]]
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
            [[sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 256n, sym("sp"), 0n, 0n, 0n]]],
            [sym("if"), [sym("=="), sym("pid"), 0n], [sym("tailcall"), "rt_w1s_helper_main"]],
            [sym("ret"), sym("pid")]
          ]
        ],
        [sym("portable"), [sym("ret"), -1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_helper_reap",
      [[sym("wait_ms"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("static"),
          [
            sym("let"),
            [
              [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
              [sym("n"), sym("i64"), 0n],
              [sym("waited"), sym("i64"), 0n]
            ],
            [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
            [sym("store"), sym("i64"), sym("ts"), 8n, 1000000n],
            [
              sym("while"),
              [sym("<"), sym("n"), 64n],
              [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("wait4"), -1n, 0n, 2147483649n, 0n]]],
                [
                  sym("if"),
                  [sym(">"), sym("rc"), 0n],
                  [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("or"), [sym("!="), sym("rc"), 0n], [sym(">="), sym("waited"), sym("wait_ms")]],
                      [sym("break")]
                    ],
                    [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0n],
                    [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1n]]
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
          [sym("sys-void"), sym("munmap"), sym("stk"), 65536n],
          [sym("sys-void"), sym("exit"), 0n],
          [sym("ret"), 0n]
        ],
        [sym("portable"), [sym("ret"), 0n]]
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
            [[sym("pad"), sym("ptr"), [sym("alloca"), 16n]]],
            [sym("store"), sym("i64"), sym("pad"), 0n, sym("sig")],
            [sym("tailcall"), "rt_w1s_helper_exit", [sym("and"), [sym("fp-get")], -65536n]]
          ]
        ],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ]
  ];
}

/** Part 7 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sCliRoutinesPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_helper_main",
      null,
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
              [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
              [sym("sa"), sym("ptr"), [sym("alloca"), 32n]],
              [sym("mb"), sym("i64"), [sym("+"), [sym("fp-get")], 8n]],
              [sym("sig"), sym("i64"), 1n]
            ],
            [sym("impl"), [sym("aarch64"), [sym("set!"), sym("mb"), [sym("+"), [sym("fp-get")], 16n]]]],
            [
              sym("if"),
              [sym("<"), [sym("sys"), sym("close_range"), 0n, 4294967295n, 0n], 0n],
              [
                sym("let"),
                [[sym("fd"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<="), sym("fd"), 1024n],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("set!"), sym("fd"), [sym("+"), sym("fd"), 1n]]
                ]
              ]
            ],
            [sym("store"), sym("i64"), sym("sa"), 0n, 1n],
            [sym("store"), sym("i64"), sym("sa"), 8n, 0n],
            [sym("store"), sym("i64"), sym("sa"), 16n, 0n],
            [sym("store"), sym("i64"), sym("sa"), 24n, 0n],
            [
              sym("while"),
              [sym("<="), sym("sig"), 31n],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("sig"), 7n],
                  [sym("!="), sym("sig"), 9n],
                  [sym("!="), sym("sig"), 11n],
                  [sym("!="), sym("sig"), 19n]
                ],
                [sym("sys-void"), sym("rt_sigaction"), sym("sig"), [sym("ptr->i64"), sym("sa")], 0n, 8n]
              ],
              [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1n]]
            ],
            [sym("store"), sym("i64"), sym("sa"), 0n, [sym("sym-addr"), "rt_w1s_helper_fault"]],
            [sym("store"), sym("i64"), sym("sa"), 8n, 67108864n],
            [sym("store"), sym("i64"), sym("sa"), 16n, [sym("sym-addr"), "rt_w1s_helper_fault"]],
            [sym("sys-void"), sym("rt_sigaction"), 11n, [sym("ptr->i64"), sym("sa")], 0n, 8n],
            [sym("sys-void"), sym("rt_sigaction"), 7n, [sym("ptr->i64"), sym("sa")], 0n, 8n],
            [
              sym("let"),
              [
                [sym("ppid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 0n]],
                [sym("kind"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 8n]],
                [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 16n]],
                [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mb")], 24n]],
                [sym("n"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("=="), sym("kind"), 1n],
                [
                  sym("progn"),
                  [
                    sym("let-mv"),
                    [[sym("old0"), sym("i64")], [sym("ok0"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 0n, 0n],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                  ],
                  [sym("set!"), sym("p"), [sym("+"), [sym("and"), sym("p"), -4096n], 4096n]],
                  [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("end")],
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n],
                        0n
                      ],
                      [sym("break")]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), [sym("and"), sym("p"), 1048575n], 0n],
                        [sym("!="), [sym("sys"), sym("getppid")], sym("ppid")]
                      ],
                      [sym("break")]
                    ],
                    [
                      sym("let-mv"),
                      [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                      [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 0n, 0n],
                      [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 4096n]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("kind"), 2n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
                  [sym("store"), sym("i64"), sym("ts"), 8n, 100000n],
                  [
                    sym("while"),
                    [sym("and"), [sym("<"), sym("n"), 20000n], [sym("=="), [sym("sys"), sym("getppid")], sym("ppid")]],
                    [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0n],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                  ],
                  [sym("store"), sym("i64"), sym("ts"), 8n, 2000000n],
                  [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0n]
                ]
              ],
              [sym("tailcall"), "rt_w1s_helper_exit", [sym("and"), sym("mb"), -65536n]]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_init_code_span",
      null,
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
            [sym("and"), [sym("u>="), sym("span"), 2097152n], [sym("u<"), sym("span"), 268435456n]],
            sym("span"),
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_prefault_init",
      [[sym("base"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("span"), sym("i64"), [sym("call"), "rt_w1s_init_code_span"]],
          [
            sym("re"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_end"]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("span"), 0n],
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n],
              sym("base")
            ],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
              0n
            ]
          ],
          [sym("ret")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_noprefault"], 18n], 0n],
          [sym("ret")]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 176n]],
          0n,
          1n
        ],
        [
          sym("let*"),
          [
            [sym("start"), sym("i64"), [sym("+"), sym("base"), 524288n]],
            [
              sym("end0"),
              sym("i64"),
              [
                sym("+"),
                sym("base"),
                [
                  sym("+"),
                  [sym("+"), sym("span"), [sym("shr"), sym("span"), 1n]],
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
                [sym("u<"), [sym("+"), sym("start"), 67108864n], sym("end1")],
                [sym("+"), sym("start"), 67108864n],
                sym("end1")
              ]
            ]
          ],
          [sym("if"), [sym("u>="), sym("start"), sym("end")], [sym("ret")]],
          [
            sym("let"),
            [[sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 1n, sym("start"), sym("end")]]],
            [sym("ret")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_prefault_nursery",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("u<"), [sym("tc-load"), sym("gc-bytes-alloc")], 4194304n],
          [sym("!="), [sym("call"), "rt_w1s_init_code_span"], 0n],
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
            0n
          ],
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("!="), [sym("tc-load"), sym("non-main")], 0n]
        ],
        [sym("ret")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_noprefault"], 18n], 0n],
        [sym("ret")]
      ],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 176n]],
        0n,
        1n
      ],
      [
        sym("let*"),
        [
          [sym("start"), sym("i64"), [sym("+"), [sym("tc-load"), sym("nursery-start")], 262144n]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [
            sym("end"),
            sym("i64"),
            [
              sym("if"),
              [sym("u<"), [sym("+"), sym("start"), 67108864n], sym("ne")],
              [sym("+"), sym("start"), 67108864n],
              sym("ne")
            ]
          ],
          [sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 1n, sym("start"), sym("end")]]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Part 8 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sCliRoutinesPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_compile_run_p",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("argc"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0n]
          ],
          [
            sym("argv"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n]
          ],
          [sym("i"), sym("i64"), 1n]
        ],
        [sym("if"), [sym("=="), sym("argv"), 0n], [sym("ret"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let"),
            [
              [
                sym("a"),
                sym("i64"),
                [
                  sym("load"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("argv"), [sym("shl"), sym("i"), 3n]]],
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("a"), [sym("data"), "rt_d_w1s_fl_outelf"]], 0n],
                [sym("!="), [sym("call"), "rt_cli_cstr_eq_str", sym("a"), [sym("data"), "rt_d_w1s_fl_outhex"]], 0n]
              ],
              [sym("ret"), 1n]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_exit_detach",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
            0n
          ],
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("!="), [sym("tc-load"), sym("non-main")], 0n]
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
                [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("cur"), sym("ns")]],
                [sym("-"), sym("cur"), sym("ns")],
                0n
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("u<"), sym("used"), 4194304n],
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ]
          ],
          [sym("ret")]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_syncexit"], 16n], 0n],
        [sym("ret")]
      ],
      [
        sym("let"),
        [[sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 2n, 0n, 0n]]],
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
      null,
      [
        sym("if"),
        [sym("!="), sym("outelf_cstr"), 0n],
        [
          sym("let*"),
          [
            [sym("path"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("outelf_cstr")]],
            [sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("res")], 7n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("tg"), 1n],
            [
              sym("let"),
              [[sym("_w"), sym("val"), [sym("call"), "rt_b_write_elf_raw", sym("path"), sym("res")]]],
              [sym("call-void"), "rt_w1s_exit_detach"],
              [sym("ret")]
            ],
            [
              sym("if"),
              [sym("=="), sym("tg"), 2n],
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
                      [sym("fix-word"), [sym("shl"), 493n, 3n]]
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
        [sym("!="), sym("outelfhex_cstr"), 0n],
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
        [sym("!="), sym("out_cstr"), 0n],
        [
          sym("let*"),
          [
            [sym("path"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("out_cstr")]],
            [
              sym("s"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), sym("raw_flag"), 2n],
                [sym("call"), "rt_b_format_program", sym("res")],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("raw_flag"), 0n],
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7n], 2n]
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
                [sym("fix-word"), [sym("shl"), 420n, 3n]]
              ]
            ]
          ],
          [sym("ret")]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("raw_flag"), 2n],
        [
          sym("let"),
          [[sym("s"), sym("val"), [sym("call"), "rt_b_format_program", sym("res")]]],
          [sym("call-void"), "rt_write_cstr", 1n, sym("s")]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("raw_flag"), 0n],
            [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7n], 2n]
          ],
          [sym("call-void"), "rt_write_cstr", 1n, sym("res")],
          [
            sym("let"),
            [[sym("s"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("res")]]],
            [sym("call-void"), "rt_write_cstr", 1n, sym("s")],
            [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_nl"]]
          ]
        ]
      ]
    ]
  ];
}

/** Part 9 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: zero-arity CLI `--args` parsers. */
// local
function xaAirRtW1sCliRoutinesPart09(): unknown {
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
          [sym("i"), sym("i64"), 0n],
          [sym("st"), sym("i64"), 0n],
          [sym("depth"), sym("i64"), 0n],
          [sym("ne"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("and"), [sym("<"), sym("i"), sym("n")], [sym("!="), sym("st"), 3n]],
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
              [sym("=="), sym("c"), 59n],
              [
                sym("progn"),
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("while"),
                  [
                    sym("and"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("i")]],
                      10n
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("if"), [sym("<"), sym("i"), sym("n")], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("c"), 32n],
                  [sym("=="), sym("c"), 9n],
                  [sym("=="), sym("c"), 10n],
                  [sym("=="), sym("c"), 13n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("if"),
                  [sym("=="), sym("st"), 2n],
                  [sym("set!"), sym("st"), 3n],
                  [
                    sym("if"),
                    [sym("=="), sym("st"), 1n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                      [
                        sym("if"),
                        [sym("=="), sym("c"), 41n],
                        [
                          sym("progn"),
                          [sym("set!"), sym("depth"), [sym("-"), sym("depth"), 1n]],
                          [sym("if"), [sym("=="), sym("depth"), 0n], [sym("set!"), sym("st"), 2n]]
                        ],
                        [
                          sym("progn"),
                          [sym("set!"), sym("ne"), 1n],
                          [sym("if"), [sym("=="), sym("c"), 40n], [sym("set!"), sym("depth"), [sym("+"), sym("depth"), 1n]]]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("c"), 40n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("st"), 1n],
                        [sym("set!"), sym("depth"), 1n],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("<="), [sym("+"), sym("i"), 3n], sym("n")],
                          [sym("=="), [sym("or"), sym("c"), 32n], 110n],
                          [
                            sym("=="),
                            [
                              sym("or"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], [sym("+"), sym("i"), 1n]]
                              ],
                              32n
                            ],
                            105n
                          ],
                          [
                            sym("=="),
                            [
                              sym("or"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], [sym("+"), sym("i"), 2n]]
                              ],
                              32n
                            ],
                            108n
                          ]
                        ],
                        [sym("progn"), [sym("set!"), sym("st"), 2n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 3n]]],
                        [sym("set!"), sym("st"), 3n]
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
          [sym("and"), [sym("!="), sym("st"), 0n], [sym("!="), sym("st"), 2n]],
          [sym("call-void"), "rt_err_arity"],
          [
            sym("if"),
            [sym("!="), sym("ne"), 0n],
            [
              sym("let*"),
              [
                [
                  sym("argc"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0n]
                ],
                [
                  sym("argv"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n]
                ],
                [sym("k"), sym("i64"), 1n]
              ],
              [
                sym("while"),
                [sym("and"), [sym("!="), sym("argv"), 0n], [sym("<"), sym("k"), sym("argc")]],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [
                      sym("call"),
                      "rt_cli_cstr_eq_str",
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("argv"), [sym("shl"), sym("k"), 3n]]],
                        0n
                      ],
                      [sym("data"), "rt_d_w1s_fl_call"]
                    ],
                    0n
                  ],
                  [sym("call-void"), "rt_err_arity"]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ]
            ]
          ]
        ],
        [sym("ret"), [null]]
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
          [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2n], 16n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n]]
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
        [[sym("p"), sym("i64"), [sym("val->i64"), sym("x")]], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [
            sym("!="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("n")]],
            0n
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
        ],
        [sym("tailcall"), "rt_cli_parse_zero_buf", sym("p"), sym("n")]
      ]
    ]
  ];
}

/** Part 10 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: compact scalar CLI result emitters. */
// local
function xaAirRtW1sCliRoutinesPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_cli_emit_qstr",
      [[sym("fd"), sym("i64")], [sym("s"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2n], 16n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n]],
          [sym("i"), sym("i64"), 0n],
          [sym("b"), sym("ptr"), [sym("alloca"), 2n]]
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
              [sym("k"), sym("i64"), 1n]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("c"), 34n],
                [sym("=="), sym("c"), 92n],
                [sym("=="), sym("c"), 10n],
                [sym("=="), sym("c"), 9n],
                [sym("=="), sym("c"), 13n]
              ],
              [
                sym("progn"),
                [sym("store"), sym("i8"), sym("b"), 0n, [sym("trunc"), sym("i8"), 92n]],
                [
                  sym("set!"),
                  sym("c"),
                  [
                    sym("if"),
                    [sym("=="), sym("c"), 10n],
                    110n,
                    [
                      sym("if"),
                      [sym("=="), sym("c"), 9n],
                      116n,
                      [sym("if"), [sym("=="), sym("c"), 13n], 114n, sym("c")]
                    ]
                  ]
                ],
                [sym("set!"), sym("k"), 2n]
              ]
            ],
            [sym("store"), sym("i8"), sym("b"), [sym("-"), sym("k"), 1n], [sym("trunc"), sym("i8"), sym("c")]],
            [sym("call-void"), "rt_write_all", sym("fd"), [sym("ptr->i64"), sym("b")], sym("k")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("res")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]],
          [
            sym("is_elf"),
            sym("b1"),
            [sym("or"), [sym("!="), sym("outelf_cstr"), 0n], [sym("!="), sym("outelfhex_cstr"), 0n]]
          ],
          [
            sym("path"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("outelf_cstr"), 0n],
              sym("outelf_cstr"),
              [sym("if"), [sym("!="), sym("outelfhex_cstr"), 0n], sym("outelfhex_cstr"), sym("out_cstr")]
            ]
          ]
        ],
        [
          sym("if"),
          sym("is_elf"),
          [
            sym("progn"),
            [sym("if"), [sym("!="), sym("tg"), 2n], [sym("call-void"), "rt_err_type"]],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("outelf_cstr"), 0n], [sym("!="), sym("outelfhex_cstr"), 0n]],
              [
                sym("let*"),
                [
                  [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2n], 16n]],
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n]],
                  [sym("vi"), sym("i64"), 0n],
                  [sym("bad"), sym("i64"), [sym("and"), sym("n"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("and"), [sym("=="), sym("bad"), 0n], [sym("<"), sym("vi"), sym("n")]],
                  [
                    sym("let*"),
                    [
                      [
                        sym("c"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("vi")]]
                      ],
                      [sym("lc"), sym("i64"), [sym("or"), sym("c"), 32n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("u>"), [sym("-"), sym("c"), 48n], 9n],
                        [sym("u>"), [sym("-"), sym("lc"), 97n], 5n]
                      ],
                      [sym("set!"), sym("bad"), 1n]
                    ]
                  ],
                  [sym("set!"), sym("vi"), [sym("+"), sym("vi"), 1n]]
                ],
                [sym("if"), [sym("!="), sym("bad"), 0n], [sym("call-void"), "rt_err_type"]]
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
                [sym("!="), sym("path"), 0n],
                [sym("sys"), sym("openat"), -100n, sym("path"), 524865n, [sym("if"), sym("is_elf"), 493n, 420n]],
                1n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("fd"), 0n],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_io"]]
          ],
          [
            sym("if"),
            [sym("!="), sym("outelf_cstr"), 0n],
            [sym("call-void"), "rt_write_cstr", sym("fd"), sym("res")],
            [
              sym("if"),
              [sym("!="), sym("outelfhex_cstr"), 0n],
              [
                sym("let*"),
                [
                  [sym("p"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 2n], 16n]],
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n]],
                  [sym("b"), sym("ptr"), [sym("alloca"), 1n]],
                  [sym("i"), sym("i64"), 0n],
                  [sym("hi"), sym("i64"), 0n]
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
                          [sym("<="), sym("c"), 57n],
                          [sym("-"), sym("c"), 48n],
                          [sym("-"), [sym("or"), sym("c"), 32n], 87n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("i"), 1n], 0n],
                      [sym("set!"), sym("hi"), [sym("shl"), sym("v"), 4n]],
                      [
                        sym("progn"),
                        [sym("store"), sym("i8"), sym("b"), 0n, [sym("trunc"), sym("i8"), [sym("or"), sym("hi"), sym("v")]]],
                        [sym("call-void"), "rt_write_all", sym("fd"), [sym("ptr->i64"), sym("b")], 1n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ],
              [
                sym("let"),
                [[sym("nl"), sym("b1"), [sym("=="), sym("out_cstr"), 0n]]],
                [
                  sym("if"),
                  [sym("=="), sym("raw_flag"), 2n],
                  [
                    sym("progn"),
                    [sym("if"), [sym("!="), sym("w"), 7n], [sym("call-void"), "rt_err_type"]],
                    [sym("set!"), sym("nl"), [sym("=="), 0n, 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tg"), 0n],
                    [
                      sym("let"),
                      [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3n]]],
                      [
                        sym("if"),
                        [sym("<"), sym("v"), 0n],
                        [
                          sym("let"),
                          [[sym("mb"), sym("ptr"), [sym("alloca"), 1n]]],
                          [sym("store"), sym("i8"), sym("mb"), 0n, [sym("trunc"), sym("i8"), 45n]],
                          [sym("call-void"), "rt_write_all", sym("fd"), [sym("ptr->i64"), sym("mb")], 1n],
                          [sym("set!"), sym("v"), [sym("-"), 0n, sym("v")]]
                        ]
                      ],
                      [sym("call-void"), "rt_prof_write_u64", sym("fd"), sym("v")]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("w"), 7n],
                      [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_nil"]],
                      [
                        sym("if"),
                        [sym("=="), sym("tg"), 3n],
                        [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_t"]],
                        [
                          sym("if"),
                          [sym("=="), sym("tg"), 2n],
                          [
                            sym("if"),
                            [sym("!="), sym("raw_flag"), 0n],
                            [
                              sym("progn"),
                              [sym("call-void"), "rt_write_cstr", sym("fd"), sym("res")],
                              [sym("set!"), sym("nl"), [sym("=="), 0n, 1n]]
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
          [sym("if"), sym("is_elf"), [sym("sys-void"), sym("fchmod"), sym("fd"), 493n]],
          [sym("if"), [sym("!="), sym("path"), 0n], [sym("sys-void"), sym("close"), sym("fd")]]
        ]
      ]
    ]
  ];
}

/** Assembles the cli-routines Alien-S v2 routine bundle by appending its 10 decomposed parts. */
export function xaAirRtW1sCliRoutines(): unknown {
  return append(
    xaAirRtW1sCliRoutinesPart01(),
    xaAirRtW1sCliRoutinesPart02(),
    xaAirRtW1sCliRoutinesPart03(),
    xaAirRtW1sCliRoutinesPart04(),
    xaAirRtW1sCliRoutinesPart05(),
    xaAirRtW1sCliRoutinesPart06(),
    xaAirRtW1sCliRoutinesPart07(),
    xaAirRtW1sCliRoutinesPart08(),
    xaAirRtW1sCliRoutinesPart09(),
    xaAirRtW1sCliRoutinesPart10()
  );
}

/** Expose the OS CSPRNG to scripts without relying on a device path or a subprocess. */
export function xaAirRtW1sEntropyRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_sys_random_bytes",
      [[sym("nv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [
        sym("let"),
        [[sym("n"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("nv")]]],
        [
          sym("if"),
          [sym("u>"), sym("n"), 256n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("let"),
          [[sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256n]]], [sym("off"), sym("i64"), 0n]],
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
                    0n
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("got"), -4n], [sym("continue")]],
              [
                sym("if"),
                [sym("<="), sym("got"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
              ],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("got")]]
            ]
          ],
          [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]
        ]
      ]
    ]
  ];
}

/** Public export concatenating all Wave 1 System Alien-S v2 routine groups for AIR runtime assembly. */
export function xaAirRtW1sRoutines(): unknown {
  return append(
    xaAirRtW1sHofRoutines(),
    xaAirRtW1sGcArenaRoutines(),
    xaAirRtW1sOsIoRoutines(),
    xaAirRtW1sEntropyRoutines(),
    xaAirRtW1sUnixRoutines(),
    xaAirRtW1sProcRoutines(),
    xaAirRtW1sLispIoRoutines(),
    xaAirRtW1sCliRoutines(),
    xaAirRtW1sNurseryRoutines()
  );
}

