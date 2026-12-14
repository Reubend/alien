% [Alien pure view (erlang) | 27 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1s_delim_code/1, xa_air_rt_w1s_delim_bytes_rev/2, xa_air_rt_w1s_data/0, xa_air_rt_w1s_hof_routines/0, xa_air_rt_w1s_proc_routines/0, xa_air_rt_w1s_cli_routines/0, xa_air_rt_w1s_entropy_routines/0, xa_air_rt_w1s_routines/0]).

%% Classifies an ASCII byte as S-expression whitespace (2), delimiter (1), or atom byte (0).
xa_air_rt_w1s_delim_code(B) ->
    case ((B == 32) orelse (B == 9) orelse (B == 10) orelse (B == 13)) of
        true -> 2;
        false -> case ((B == 40) orelse
            (B == 41) orelse
            (B == 59) orelse
            (B == 34) orelse
            (B == 39) orelse
            (B == 44) orelse
            (B == 96)) of
            true -> 1;
            false -> 0
        end
    end.

%% Builds the 256-byte parse-lisp delimiter classification LUT (rt_d_w1s_pl_delim) from 255 down to 0.
xa_air_rt_w1s_delim_bytes_rev(B, Acc) ->
    case (B < 0) of
        true -> Acc;
        false -> xa_air_rt_w1s_delim_bytes_rev((B - 1), al_cons(xa_air_rt_w1s_delim_code(B), Acc))
    end.

%% Public export returning Wave 1 System static (data ...) forms: reader delimiter table,
%% parser/formatter keyword strings, and arena/apply/OS/exec error messages.
xa_air_rt_w1s_data() ->
    al_cons([data, "rt_d_w1s_pl_delim", "raw", xa_air_rt_w1s_delim_bytes_rev(255, nil)], [
    [data, "rt_d_w1s_arena_depth", "string", "with-arena nesting depth exceeded"],
    [data, "rt_d_w1s_ap_pre", "string", "Arity mismatch: apply of "],
    [
        data,
        "rt_d_w1s_ap_post",
        "string",
        " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n"
    ],
    [data, "rt_d_w1s_io", "string", "File I/O error\n"],
    [data, "rt_d_w1s_sb_mmap", "string", "mmap-file not allowed in sandbox"],
    [data, "rt_d_w1s_mmf_notreg", "string", "mmap-file: not a regular file\n"],
    [data, "rt_d_w1s_rf_toolarge", "string", "read-file: input exceeds 67108864-byte limit"],
    [data, "rt_d_w1s_sb_mem", "string", "Sandbox memory limit exceeded"],
    [data, "rt_d_w1s_sexec_pre", "string", "sys-exec: cannot execute '"],
    [data, "rt_d_w1s_pspawn_pre", "string", "proc-spawn: cannot execute '"],
    [data, "rt_d_w1s_rl_toolarge", "string", "read-line exceeded 16 MiB limit\n"],
    [data, "rt_d_w1s_proc_handle", "string", "proc: invalid or closed handle\n"],
    [data, "rt_d_w1s_proc_full", "string", "proc-spawn: process table full\n"],
    [data, "rt_d_w1s_argv_big", "string", "sys-exec/proc-spawn: argv exceeds 1048576 entries\n"],
    [data, "rt_d_w1s_argv_bytes", "string", "sys-exec/proc-spawn: argv exceeds 16777216 bytes\n"],
    [
        data,
        "rt_d_w1s_sexec_post",
        "string",
        "' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)"
    ],
    [data, "rt_d_w1s_sexec_post2", "string", "'"],
    [data, "rt_d_w1s_usrbin", "string", "/usr/bin/"],
    [data, "rt_d_w1s_bin", "string", "/bin/"],
    [data, "rt_d_w1s_usrlocbin", "string", "/usr/local/bin/"],
    [data, "rt_d_w1s_quote", "string", "quote"],
    [data, "rt_d_w1s_qq", "string", "quasiquote"],
    [data, "rt_d_w1s_unq", "string", "unquote"],
    [data, "rt_d_w1s_unqs", "string", "unquote-splicing"],
    [data, "rt_d_w1s_dot", "string", "."],
    [data, "rt_d_w1s_veclit", "string", "__xa_vec_lit"],
    [data, "rt_d_w1s_pl_ubar", "string", "Unterminated |symbol|"],
    [data, "rt_d_w1s_pl_ustr", "string", "Unterminated string literal"],
    [data, "rt_d_w1s_pl_unexp", "string", "Unexpected ')'"],
    [data, "rt_d_w1s_pl_dang", "string", "Dangling quote before ')'"],
    [data, "rt_d_w1s_pl_uncl", "string", "Unclosed '(' or '#(' or dangling quote"],
    [data, "rt_d_w1s_pl_vdot", "string", "Dotted pair syntax not allowed inside vector literal"],
    [data, "rt_d_w1s_cli_args", "string", "invalid --args: expected exactly one proper list"],
    [data, "rt_d_w1s_fp_sp8", "string", "        "],
    [data, "rt_d_w1s_fp_nl", "string", "\n"],
    [data, "rt_d_w1s_fp_nl2", "string", "\n\n"],
    [data, "rt_d_w1s_fp_defun_p", "string", "defun "],
    [data, "rt_d_w1s_fp_let_p", "string", "let ("],
    [data, "rt_d_w1s_fp_if_p", "string", "if "],
    [data, "rt_d_w1s_fp_while_p", "string", "while "],
    [data, "rt_d_w1s_fp_empty_p", "string", "()"],
    [data, "rt_d_w1s_defun_k", "string", "defun"],
    [data, "rt_d_w1s_let_k", "string", "let"],
    [data, "rt_d_w1s_if_k", "string", "if"],
    [data, "rt_d_w1s_list_k", "string", "list"],
    [data, "rt_d_w1s_catch_k", "string", "catch-return"],
    [data, "rt_d_w1s_while_k", "string", "while"],
    [data, "rt_d_w1s_progn_k", "string", "progn"],
    [data, "rt_d_w1s_and_k", "string", "and"],
    [data, "rt_d_w1s_or_k", "string", "or"],
    [data, "rt_d_w1s_turn_h1", "string", "===TURN "],
    [data, "rt_d_w1s_turn_h2", "string", "===\n"],
    [data, "rt_d_w1s_turn_e1", "string", "\n===END_TURN "],
    [data, "rt_d_w1s_ok_pfx", "string", "OK "],
    [data, "rt_d_w1s_bad_call", "string", "Unknown exported function"],
    [data, "rt_d_w1s_dmn_pfx", "string", "xa-daemon-prefix"],
    [data, "rt_d_w1s_dmn_comp", "string", "xa-daemon-compile"],
    [data, "rt_d_w1s_vcf_err", "string", "error: "],
    [data, "rt_d_w1s_vcf_unk", "string", "unknown option '"],
    [
        data,
        "rt_d_w1s_vcf_unk2",
        "string",
        "'\nusage: <program> [--call <fn>] [--args '(<arg> ...)'] [--gc-size <bytes>] [--bench <n>] [--gc-stats] [--profile] [-- <user args>]\n"
    ],
    [data, "rt_d_w1s_vcf_miss", "string", "missing value for '"],
    [data, "rt_d_w1s_vcf_miss2", "string", "'\n"],
    [data, "rt_d_w1s_vcf_inv", "string", "invalid value '"],
    [data, "rt_d_w1s_vcf_inv2", "string", "' for '"],
    [
        data,
        "rt_d_w1s_vcf_invgc",
        "string",
        "': expected a decimal integer from 0 to 4294967296 (sizes below 65536 use the 65536-byte minimum)\n"
    ],
    [data, "rt_d_w1s_vcf_invb", "string", "': expected a decimal integer from 0 to 4294967295\n"],
    [
        data,
        "rt_d_w1s_vcf_invs",
        "string",
        "': expected a decimal integer from 0 to 1099511627776 (sizes below 65536 use the 65536-byte minimum)\n"
    ],
    [
        data,
        "rt_d_w1s_vcf_invint",
        "string",
        "': expected an optional sign followed by decimal digits (e.g. -42)\n"
    ],
    [data, "rt_d_w1s_fl_dd", "string", "--"],
    [data, "rt_d_w1s_fl_gcsz", "string", "--gc-size"],
    [data, "rt_d_w1s_fl_gcth", "string", "--gc-thresh"],
    [data, "rt_d_w1s_fl_s", "string", "-s"],
    [data, "rt_d_w1s_fl_bench", "string", "--bench"],
    [data, "rt_d_w1s_fl_intarg", "string", "--int-arg"],
    [data, "rt_d_w1s_fl_outelf", "string", "--out-elf"],
    [data, "rt_d_w1s_fl_outhex", "string", "--out-elf-hex"],
    [data, "rt_d_w1s_fl_call", "string", "--call"],
    [
        data,
        "rt_d_w1s_val_flags",
        "string",
        "--call --arg --args --file-arg --file-arg2 --aln-file-arg --aln-manifest --out --out-elf --out-elf-hex --jit-aln --repl-init --repl-step --repl-reply --turn-sep --script-file"
    ],
    [
        data,
        "rt_d_w1s_bool_flags",
        "string",
        "--raw --format-program --gc-stats --profile --profile-json --sandbox-worker --compile-daemon --no-typecheck --strict-types"
    ],
    [data, "rt_d_w1s_env_syncexit", "string", "ALIEN_SYNC_EXIT="],
    [data, "rt_d_w1s_env_noprefault", "string", "ALIEN_NO_PREFAULT="]
]).

%% Part 1 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 6 routines.
% local
xa_air_rt_w1s_hof_routines_part_01() ->
    [
        [
            routine,
            "rt_alloc_clo",
            [[fn_ptr, i64], [arity, i64], [nenv, i64], [self_val, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['u>', nenv, 67108859], [tailcall, "rt_w1s_alloc_clo_slow", fn_ptr, arity, nenv, self_val]],
            [
                'let*',
                [[totb, i64, ['+', 40, [shl, nenv, 3]]], [p, i64, ['hp-get']], [nxt, i64, ['+', p, totb]]],
                [
                    'if',
                    ['or', ['u<', nxt, p], ['u>', nxt, ['hl-get']]],
                    [tailcall, "rt_w1s_alloc_clo_slow", fn_ptr, arity, nenv, self_val]
                ],
                ['hp-set', nxt],
                [
                    'let',
                    [[pp, ptr, ['i64->ptr', p]]],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 32]],
                    [store, i64, pp, 8, fn_ptr],
                    [store, i64, pp, 16, arity],
                    [store, i64, pp, 24, nenv],
                    [store, val, pp, 32, self_val],
                    [
                        'let',
                        [[i, i64, 0]],
                        [while, ['<', i, nenv], [storex, val, pp, i, 8, 40, [nil]], ['set!', i, ['+', i, 1]]]
                    ],
                    [ret, ['i64->val', ['or', p, 4]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_alloc_clo_slow",
            [[fn_ptr, i64], [arity, i64], [nenv, i64], [self_val, val]],
            '->',
            [val],
            [
                'if',
                ['or', ['<', nenv, 0], ['>', nenv, 67108864]],
                [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [totb, i64, ['+', 40, ['*', nenv, 8]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 32]],
                [store, i64, pp, 8, fn_ptr],
                [store, i64, pp, 16, arity],
                [store, i64, pp, 24, nenv],
                [store, val, pp, 32, self_val],
                [
                    'let',
                    [[i, i64, 0]],
                    [while, ['<', i, nenv], [storex, val, pp, i, 8, 40, [nil]], ['set!', i, ['+', i, 1]]]
                ],
                [ret, ['i64->val', ['or', p, 4]]]
            ]
        ],
        [
            routine,
            "rt_w1s_err_arity_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_arity"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_b_funcall",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['<', argc, 1], [tailcall, "rt_w1s_err_arity_val"]],
            [
                'let',
                [[clo, val, [load, val, argv, 0]]],
                [tailcall, "rt_call_clo", clo, ['-', argc, 1], ['+', ['ptr->i64', argv], 8]]
            ]
        ],
        [
            routine,
            "rt_b_apply",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['<', argc, 2], [tailcall, "rt_w1s_err_arity_val"]],
            [
                'let*',
                [
                    [av, i64, ['ptr->i64', argv]],
                    [clo, val, [load, val, ['i64->ptr', av], 0]],
                    [tail, val, [loadx, val, ['i64->ptr', av], ['-', argc, 1], 8, 0]]
                ],
                [tailcall, "rt_w1s_apply", clo, tail, ['-', argc, 2], ['+', av, 8], 1]
            ]
        ],
        [
            routine,
            "rt_w1s_large_apply_kind",
            [[clo, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cw, i64, ['val->i64', clo]]],
                ['if', ['!=', ['and', cw, 7], 4], [progn, ['call-void', "rt_err_notfn"], [ret, 0]]],
                [
                    'let',
                    [[entry, i64, [load, i64, ['i64->ptr', ['-', cw, 4]], 8]]],
                    ['if', ['==', entry, ['sym-addr', "rt_b_add"]], [ret, 1]],
                    ['if', ['==', entry, ['sym-addr', "rt_b_mul"]], [ret, 2]],
                    ['if', ['==', entry, ['sym-addr', "rt_b_list"]], [ret, 3]],
                    ['if', ['==', entry, ['sym-addr', "rt_b_vec"]], [ret, 4]],
                    ['if', ['==', entry, ['sym-addr', "rt_b_append"]], [ret, 5]],
                    ['if', ['==', entry, ['sym-addr', "rt_b_string_append"]], [ret, 6]],
                    [
                        'let*',
                        [
                            [nm, val, [call, "rt_clo_name", clo]],
                            [m1, val, [call, "rt_str_append2", [data, "rt_d_w1s_ap_pre"], nm]]
                        ],
                        ['call-void', "rt_fatal_str", [call, "rt_str_append2", m1, [data, "rt_d_w1s_ap_post"]]]
                    ],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_apply",
            [[clo, val], [tail, val], [npfx, i64], [prefix, i64], [tick_p, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cw, i64, ['val->i64', clo]]],
                [
                    'if',
                    ['and', ['!=', ['tc-load', sandbox], 2], ['==', ['and', cw, 7], 4], ['u<=', npfx, 16]],
                    [
                        'let',
                        [[arity, i64, [load, i64, ['i64->ptr', ['-', cw, 4]], 16]]],
                        [
                            'if',
                            ['and', ['>=', arity, 0], ['<=', arity, 16], ['<=', npfx, arity]],
                            [
                                'let*',
                                [
                                    [buf_i, i64, ['+', ['tc-load', base], 69800]],
                                    [buf, ptr, ['i64->ptr', buf_i]],
                                    [i, i64, 0],
                                    [cur, i64, ['val->i64', tail]]
                                ],
                                [
                                    while,
                                    ['<', i, npfx],
                                    [storex, val, buf, i, 8, 0, [loadx, val, ['i64->ptr', prefix], i, 8, 0]],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                [
                                    while,
                                    ['and', ['==', ['and', cur, 7], 1], ['<', i, arity]],
                                    [storex, i64, buf, i, 8, 0, [load, i64, ['i64->ptr', cur], 7]],
                                    ['set!', cur, [load, i64, ['i64->ptr', cur], 15]],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['if', ['and', ['==', cur, 7], ['==', i, arity]], [tailcall, "rt_call_clo", clo, arity, buf_i]]
                            ]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_w1s_apply_slow", clo, tail, npfx, prefix, tick_p]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 5 routines.
% local
xa_air_rt_w1s_hof_routines_part_02() ->
    [
        [
            routine,
            "rt_w1s_apply_slow",
            [[clo, val], [tail, val], [npfx, i64], [prefix, i64], [tick_p, i64]],
            '->',
            [val],
            [
                'let',
                [
                    [cnt, i64, npfx],
                    [cur, val, tail],
                    [kind, i64, 0],
                    [do_tick, b1, ['and', ['!=', tick_p, 0], ['==', ['tc-load', sandbox], 2]]]
                ],
                ['if', ['u>', cnt, 1030], ['set!', kind, [call, "rt_w1s_large_apply_kind", clo]]],
                [
                    'if',
                    ['and', ['not', do_tick], ['u<=', cnt, 1030]],
                    [
                        'let',
                        [[c, i64, ['val->i64', cur]]],
                        [
                            while,
                            ['and', ['==', ['and', c, 7], 1], ['<', cnt, 1030]],
                            ['set!', cnt, ['+', cnt, 1]],
                            ['set!', c, [load, i64, ['i64->ptr', c], 15]]
                        ],
                        ['set!', cur, ['i64->val', c]]
                    ]
                ],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', do_tick, ['call-void', "rt_w1s_sb_tick"]],
                    ['set!', cnt, ['+', cnt, 1]],
                    ['if', ['==', cnt, 1031], ['set!', kind, [call, "rt_w1s_large_apply_kind", clo]]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                [
                    'if',
                    ['!=', ['val->i64', cur], 7],
                    [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_aplist"], ['val->i64', cur]], [ret, [nil]]]
                ],
                ['if', ['u>', cnt, 33554432], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [
                    'let',
                    [[cw, i64, ['val->i64', clo]]],
                    [
                        'if',
                        ['and', ['==', ['and', cw, 7], 4], ['<=', cnt, 16]],
                        [
                            'let',
                            [[arity, i64, [load, i64, ['i64->ptr', ['-', cw, 4]], 16]]],
                            [
                                'if',
                                ['and', ['>=', arity, 0], ['==', arity, cnt]],
                                [
                                    'let*',
                                    [[buf_i, i64, ['+', ['tc-load', base], 69800]], [buf, ptr, ['i64->ptr', buf_i]], [i, i64, 0]],
                                    [
                                        while,
                                        ['<', i, npfx],
                                        [storex, val, buf, i, 8, 0, [loadx, val, ['i64->ptr', prefix], i, 8, 0]],
                                        ['set!', i, ['+', i, 1]]
                                    ],
                                    ['set!', cur, tail],
                                    [
                                        while,
                                        ['<', i, cnt],
                                        [storex, val, buf, i, 8, 0, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                        ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]],
                                        ['set!', i, ['+', i, 1]]
                                    ],
                                    [tailcall, "rt_call_clo", clo, cnt, buf_i]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, ['*', cnt, 8]]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]],
                        [vec, val, ['i64->val', ['or', p, 5]]],
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [ne, i64, ['tc-load', 'nursery-end']],
                        [i, i64, 0]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                    [store, i64, pp, 8, cnt],
                    [
                        'if',
                        ['and', ['==', ['tc-load', 'arena-depth'], 0], ['u<', ['-', p, ns], ['-', ne, ns]]],
                        [
                            'let',
                            [[dst, ptr, ['i64->ptr', ['+', p, 16]]], [c, i64, ['val->i64', tail]]],
                            [
                                while,
                                ['<', i, npfx],
                                [storex, val, dst, i, 8, 0, [loadx, val, ['i64->ptr', prefix], i, 8, 0]],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [
                                while,
                                ['<', i, cnt],
                                [storex, i64, dst, i, 8, 0, [load, i64, ['i64->ptr', c], 7]],
                                ['set!', c, [load, i64, ['i64->ptr', c], 15]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [
                            progn,
                            [
                                while,
                                ['<', i, npfx],
                                [
                                    'call-void',
                                    "rt_rem_slot",
                                    ['+', ['+', p, 16], ['*', i, 8]],
                                    ['val->i64', [loadx, val, ['i64->ptr', prefix], i, 8, 0]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            ['set!', cur, tail],
                            [
                                while,
                                ['<', i, cnt],
                                [
                                    'call-void',
                                    "rt_rem_slot",
                                    ['+', ['+', p, 16], ['*', i, 8]],
                                    ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]
                                ],
                                ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ]
                    ],
                    ['if', ['==', kind, 1], [tailcall, "rt_variadic_add", vec, cnt, 0]],
                    ['if', ['==', kind, 2], [tailcall, "rt_variadic_mul", vec, cnt, 0]],
                    ['if', ['==', kind, 3], [tailcall, "rt_variadic_list", vec, cnt, 0]],
                    ['if', ['==', kind, 4], [ret, vec]],
                    ['if', ['==', kind, 5], [tailcall, "rt_variadic_append", vec, cnt, 0]],
                    ['if', ['==', kind, 6], [tailcall, "rt_variadic_string_append", vec, cnt, 0]],
                    [tailcall, "rt_call_clo_vec", clo, vec]
                ]
            ]
        ],
        [
            routine,
            "rt_apply_tp",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_b_apply", argc, argv]
        ],
        [
            routine,
            "rt_b_caar",
            [[p, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', p]]],
                ['if', ['==', w, 7], [ret, [nil]]],
                ['if', ['!=', ['and', w, 7], 1], [tailcall, "rt_b_car", p]],
                [
                    'let*',
                    [[inner, val, [load, val, ['i64->ptr', ['-', w, 1]], 8]], [w2, i64, ['val->i64', inner]]],
                    ['if', ['==', w2, 7], [ret, [nil]]],
                    ['if', ['!=', ['and', w2, 7], 1], [tailcall, "rt_b_car", inner]],
                    [ret, [load, val, ['i64->ptr', ['-', w2, 1]], 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_cadr",
            [[p, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', p]]],
                ['if', ['==', w, 7], [ret, [nil]]],
                ['if', ['!=', ['and', w, 7], 1], [tailcall, "rt_b_cdr", p]],
                [
                    'let*',
                    [[inner, val, [load, val, ['i64->ptr', ['-', w, 1]], 16]], [w2, i64, ['val->i64', inner]]],
                    ['if', ['==', w2, 7], [ret, [nil]]],
                    ['if', ['!=', ['and', w2, 7], 1], [tailcall, "rt_b_car", inner]],
                    [ret, [load, val, ['i64->ptr', ['-', w2, 1]], 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_cdar",
            [[p, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', p]]],
                ['if', ['==', w, 7], [ret, [nil]]],
                ['if', ['!=', ['and', w, 7], 1], [tailcall, "rt_b_car", p]],
                [
                    'let*',
                    [[inner, val, [load, val, ['i64->ptr', ['-', w, 1]], 8]], [w2, i64, ['val->i64', inner]]],
                    ['if', ['==', w2, 7], [ret, [nil]]],
                    ['if', ['!=', ['and', w2, 7], 1], [tailcall, "rt_b_cdr", inner]],
                    [ret, [load, val, ['i64->ptr', ['-', w2, 1]], 16]]
                ]
            ]
        ]
    ].

%% Part 3 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 7 routines.
% local
xa_air_rt_w1s_hof_routines_part_03() ->
    [
        [
            routine,
            "rt_b_cddr",
            [[p, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', p]]],
                ['if', ['==', w, 7], [ret, [nil]]],
                ['if', ['!=', ['and', w, 7], 1], [tailcall, "rt_b_cdr", p]],
                [
                    'let*',
                    [[inner, val, [load, val, ['i64->ptr', ['-', w, 1]], 16]], [w2, i64, ['val->i64', inner]]],
                    ['if', ['==', w2, 7], [ret, [nil]]],
                    ['if', ['!=', ['and', w2, 7], 1], [tailcall, "rt_b_cdr", inner]],
                    [ret, [load, val, ['i64->ptr', ['-', w2, 1]], 16]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_member_slow",
            [[x, val], [lst, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [is_sb, b1, ['==', ['tc-load', sandbox], 2]]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', is_sb, ['call-void', "rt_w1s_sb_tick"]],
                    [
                        'let',
                        [[hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                        ['if', ['!=', [call, "rt_w1d_key_eq", x, hd], 0], [ret, cur]]
                    ],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_b_member",
            [[x, val], [lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[xw, i64, ['val->i64', x]], [tg, i64, ['and', xw, 7]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', sandbox], 2],
                        ['and', ['!=', tg, 3], ['and', ['!=', tg, 0], ['!=', tg, 7]]]
                    ],
                    [tailcall, "rt_w1s_member_slow", x, lst]
                ],
                [
                    'let',
                    [[cur, i64, ['val->i64', lst]]],
                    [
                        while,
                        ['==', ['and', ['-', cur, 1], 7], 0],
                        ['if', ['==', ['val->i64', [load, val, ['i64->ptr', cur], 7]], xw], [ret, ['i64->val', cur]]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]]
                    ],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_assoc_slow",
            [[key, val], [alist, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, alist], [is_sb, b1, ['==', ['tc-load', sandbox], 2]]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', is_sb, ['call-void', "rt_w1s_sb_tick"]],
                    [
                        'let',
                        [[entry, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                        [
                            'if',
                            ['==', ['and', ['val->i64', entry], 7], 1],
                            [
                                'let',
                                [[ek, val, [load, val, ['i64->ptr', ['-', ['val->i64', entry], 1]], 8]]],
                                ['if', ['!=', [call, "rt_w1d_key_eq", key, ek], 0], [ret, entry]]
                            ]
                        ]
                    ],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_b_assoc",
            [[key, val], [alist, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[kw, i64, ['val->i64', key]], [tg, i64, ['and', kw, 7]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', sandbox], 2],
                        ['and', ['!=', tg, 3], ['and', ['!=', tg, 0], ['!=', tg, 7]]]
                    ],
                    [tailcall, "rt_w1s_assoc_slow", key, alist]
                ],
                [
                    'let',
                    [[cur, i64, ['val->i64', alist]]],
                    [
                        while,
                        ['==', ['and', ['-', cur, 1], 7], 0],
                        [
                            'let',
                            [[ew, i64, ['val->i64', [load, val, ['i64->ptr', cur], 7]]]],
                            [
                                'if',
                                ['==', ['and', ['-', ew, 1], 7], 0],
                                ['if', ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw], [ret, ['i64->val', ew]]]
                            ]
                        ],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]]
                    ],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_rev_copy_slow",
            [[lst, val], [acc_in, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [acc, val, acc_in], [sb, i64, ['tc-load', sandbox]]],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        progn,
                        ['call-void', "rt_sandbox_tick"],
                        [
                            while,
                            ['==', ['and', ['val->i64', cur], 7], 1],
                            ['call-void', "rt_sandbox_tick"],
                            [
                                'let',
                                [
                                    [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                    [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                                ],
                                ['set!', acc, [call, "rt_b_cons", hd, acc]],
                                ['set!', cur, tl]
                            ]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    'if',
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let',
                        [
                            [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                            [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                        ],
                        ['set!', acc, [call, "rt_b_cons", hd, acc]],
                        [tailcall, "rt_w1s_rev_copy", tl, acc]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_w1s_rev_copy",
            [[lst, val], [acc_in, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1s_rev_copy_slow", lst, acc_in]],
            [
                'let',
                [
                    [cur, i64, ['val->i64', lst]],
                    [acc, i64, ['val->i64', acc_in]],
                    [wp, i64, ['hp-get']],
                    [lim, i64, ['hl-get']]
                ],
                ['if', ['u<', lim, 24], [tailcall, "rt_w1s_rev_copy_slow", lst, acc_in]],
                [
                    'let',
                    [[slim, i64, ['-', lim, 24]]],
                    [
                        while,
                        ['==', ['and', cur, 7], 1],
                        [
                            'if',
                            ['u>', wp, slim],
                            [progn, ['hp-set', wp], [tailcall, "rt_w1s_rev_copy_slow", ['i64->val', cur], ['i64->val', acc]]]
                        ],
                        [
                            'let*',
                            [
                                [hd, i64, [load, i64, ['i64->ptr', cur], 7]],
                                [tl, i64, [load, i64, ['i64->ptr', cur], 15]],
                                [wpp, ptr, ['i64->ptr', wp]]
                            ],
                            [store, i64, wpp, 0, 6152],
                            [store, i64, wpp, 8, hd],
                            [store, i64, wpp, 16, acc],
                            ['set!', acc, ['or', wp, 1]],
                            ['set!', wp, ['+', wp, 24]],
                            ['set!', cur, tl]
                        ]
                    ],
                    ['hp-set', wp],
                    [ret, ['i64->val', acc]]
                ]
            ]
        ]
    ].

%% Part 4 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_hof_routines_part_04() ->
    [
        [
            routine,
            "rt_fbip_reverse",
            [[lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[c0, i64, ['val->i64', lst]]],
                ['if', ['!=', ['and', ['-', c0, 1], 7], 0], [ret, [nil]]],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_reverse", lst]],
                [
                    'let',
                    [[c1, i64, ['val->i64', [load, val, ['i64->ptr', c0], 15]]]],
                    ['if', ['==', c1, 7], [ret, lst]],
                    [
                        'let*',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [lo, i64, [select, ['u<=', ab, ns], ns, ab]]
                        ],
                        ['if', ['u>=', lo, ne], [tailcall, "rt_w1s_rev_copy", lst, [nil]]],
                        [
                            'let',
                            [[lo1, i64, ['+', lo, 1]], [span, i64, ['-', ne, lo]]],
                            ['if', ['u>=', ['-', c0, lo1], span], [tailcall, "rt_w1s_rev_copy", lst, [nil]]],
                            [store, ptr, ['i64->ptr', c0], 15, ['i64->ptr', 7]],
                            [
                                'let',
                                [[d1, i64, ['-', c1, lo1]]],
                                ['if', ['!=', ['and', d1, 7], 0], [ret, lst]],
                                ['if', ['u>=', d1, span], [tailcall, "rt_w1s_rev_copy", ['i64->val', c1], lst]],
                                [
                                    'let',
                                    [[c2, i64, ['val->i64', [load, val, ['i64->ptr', c1], 15]]]],
                                    [store, ptr, ['i64->ptr', c1], 15, ['i64->ptr', c0]],
                                    ['if', ['==', c2, 7], [ret, ['i64->val', c1]]],
                                    [
                                        'let',
                                        [[d2, i64, ['-', c2, lo1]]],
                                        ['if', ['!=', ['and', d2, 7], 0], [ret, ['i64->val', c1]]],
                                        ['if', ['u>=', d2, span], [tailcall, "rt_w1s_rev_copy", ['i64->val', c2], ['i64->val', c1]]],
                                        [
                                            'let',
                                            [[c3, ptr, [load, ptr, ['i64->ptr', c2], 15]]],
                                            [store, ptr, ['i64->ptr', c2], 15, ['i64->ptr', c1]],
                                            ['if', ['==', ['ptr->i64', c3], 7], [ret, ['i64->val', c2]]],
                                            [
                                                'let',
                                                [[cur, ptr, c3], [acc, ptr, ['i64->ptr', c2]]],
                                                [
                                                    while,
                                                    ['==', 1, 1],
                                                    [
                                                        'let',
                                                        [[da, i64, ['-', ['ptr->i64', cur], lo1]]],
                                                        ['if', ['!=', ['and', da, 7], 0], [ret, ['i64->val', ['ptr->i64', acc]]]],
                                                        [
                                                            'if',
                                                            ['u>=', da, span],
                                                            [tailcall, "rt_w1s_rev_copy", ['i64->val', ['ptr->i64', cur]], ['i64->val', ['ptr->i64', acc]]]
                                                        ],
                                                        [
                                                            'let',
                                                            [[ca, ptr, [load, ptr, cur, 15]]],
                                                            [store, ptr, cur, 15, acc],
                                                            [
                                                                'let',
                                                                [[db, i64, ['-', ['ptr->i64', ca], lo1]]],
                                                                ['if', ['!=', ['and', db, 7], 0], [ret, ['i64->val', ['ptr->i64', cur]]]],
                                                                [
                                                                    'if',
                                                                    ['u>=', db, span],
                                                                    [tailcall, "rt_w1s_rev_copy", ['i64->val', ['ptr->i64', ca]], ['i64->val', ['ptr->i64', cur]]]
                                                                ],
                                                                [
                                                                    'let',
                                                                    [[cb, ptr, [load, ptr, ca, 15]]],
                                                                    [store, ptr, ca, 15, cur],
                                                                    ['set!', acc, ca],
                                                                    ['set!', cur, cb]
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
            routine,
            "rt_fbip_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_vec_set", v, idx, val_v]],
            [
                'let',
                [[wv, i64, ['val->i64', v]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', wv, 7], 5], [tailcall, "rt_b_vec_set", v, idx, val_v]],
                [
                    'let',
                    [[obj, i64, ['-', wv, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', obj], 0], 248], 104],
                        [tailcall, "rt_b_vec_set", v, idx, val_v]
                    ],
                    [
                        'let*',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [lo, i64, ['if', ['u>', ab, ns], ab, ns]]
                        ],
                        [
                            'if',
                            ['or', ['u>=', lo, ne], ['u>=', ['-', obj, lo], ['-', ne, lo]]],
                            [
                                progn,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', ab, 0],
                                        ['==', ['tc-load', 'arena-depth'], 0],
                                        ['or', ['==', ['tc-load', sandbox], 0], ['==', ['tc-load', sandbox], 3]],
                                        ['u>=', obj, ['tc-load', 'old-start']],
                                        ['u<', obj, ['tc-load', 'old-bump']]
                                    ],
                                    [tailcall, "rt_w1s_fbip_vec_set_old", v, idx, val_v]
                                ],
                                [tailcall, "rt_b_vec_set", v, idx, val_v]
                            ]
                        ],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let*',
                            [[n, i64, [load, i64, ['i64->ptr', obj], 8]], [i, i64, [sar, wi, 3]]],
                            ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                            ['if', ['or', ['<', i, 0], ['>=', i, n]], [tailcall, "rt_prim_oob_val"]],
                            [storex, val, ['i64->ptr', obj], i, 8, 16, val_v],
                            [ret, v]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fbip_vec_set_old",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', ['val->i64', v], 5]],
                        [n, i64, [load, i64, ['i64->ptr', obj], 8]],
                        [i, i64, [sar, wi, 3]]
                    ],
                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                    ['if', ['or', ['<', i, 0], ['>=', i, n]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [
                            [slot, i64, ['+', ['+', obj, 16], [shl, i, 3]]],
                            [ow, i64, [load, i64, ['i64->ptr', slot], 0]],
                            [otg, i64, ['and', ow, 7]],
                            [ns, i64, ['tc-load', 'nursery-start']]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['u<', ['-', otg, 1], 6],
                                ['u<', ['-', ['-', ow, otg], ns], ['-', ['tc-load', 'nursery-end'], ns]]
                            ],
                            [progn, [store, val, ['i64->ptr', slot], 0, val_v], [ret, v]]
                        ],
                        ['call-void', "rt_rem_slot", slot, ['val->i64', val_v]],
                        [ret, v]
                    ]
                ]
            ]
        ]
    ].

%% Part 5 of the xa-air-rt-w1s-hof-routines Alien-S routine bundle: compact `rt_apply_list_plain`.
% local
xa_air_rt_w1s_hof_routines_part_05() ->
    [
        [
            routine,
            "rt_apply_list_plain",
            [[clo, val], [args, val]],
            '->',
            [val],
            [
                'let',
                [[cw, i64, ['val->i64', clo]]],
                ['if', ['!=', ['and', cw, 7], 4], [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]],
                [
                    'let',
                    [[cnt, i64, 0], [cur, val, args]],
                    [
                        while,
                        ['==', ['and', ['val->i64', cur], 7], 1],
                        ['set!', cnt, ['+', cnt, 1]],
                        [
                            'if',
                            ['==', cnt, 1031],
                            [
                                'let*',
                                [
                                    [nm, val, [call, "rt_clo_name", clo]],
                                    [m1, val, [call, "rt_str_append2", [data, "rt_d_w1s_ap_pre"], nm]]
                                ],
                                ['call-void', "rt_fatal_str", [call, "rt_str_append2", m1, [data, "rt_d_w1s_ap_post"]]],
                                [ret, [nil]]
                            ]
                        ],
                        ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                    ],
                    [
                        'if',
                        ['!=', ['val->i64', cur], 7],
                        [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_aplist"], ['val->i64', cur]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['<=', cnt, 16],
                        [
                            'let',
                            [[arity, i64, [load, i64, ['i64->ptr', ['-', cw, 4]], 16]]],
                            [
                                'if',
                                ['and', ['>=', arity, 0], ['==', arity, cnt]],
                                [
                                    'let*',
                                    [[buf_i, i64, ['+', ['tc-load', base], 69800]], [buf, ptr, ['i64->ptr', buf_i]], [i, i64, 0]],
                                    ['set!', cur, args],
                                    [
                                        while,
                                        ['<', i, cnt],
                                        [storex, val, buf, i, 8, 0, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                        ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]],
                                        ['set!', i, ['+', i, 1]]
                                    ],
                                    [tailcall, "rt_call_clo", clo, cnt, buf_i]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [totb, i64, ['+', 16, ['*', cnt, 8]]],
                            [p, i64, [call, "rt_alloc", totb]],
                            [pp, ptr, ['i64->ptr', p]],
                            [vec, val, ['i64->val', ['or', p, 5]]],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [i, i64, 0]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                        [store, i64, pp, 8, cnt],
                        [
                            'if',
                            ['and', ['==', ['tc-load', 'arena-depth'], 0], ['u<', ['-', p, ns], ['-', ne, ns]]],
                            [
                                'let',
                                [[dst, ptr, ['i64->ptr', ['+', p, 16]]], [c, i64, ['val->i64', args]]],
                                [
                                    while,
                                    ['<', i, cnt],
                                    [storex, i64, dst, i, 8, 0, [load, i64, ['i64->ptr', c], 7]],
                                    ['set!', c, [load, i64, ['i64->ptr', c], 15]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ],
                            [
                                progn,
                                ['set!', cur, args],
                                [
                                    while,
                                    ['<', i, cnt],
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['+', p, 16], ['*', i, 8]],
                                        ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]
                                    ],
                                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ],
                        [tailcall, "rt_call_clo_vec", clo, vec]
                    ]
                ]
            ]
        ]
    ].

%% Assembles the hof-routines Alien-S v2 routine bundle by appending its 5 decomposed parts.
xa_air_rt_w1s_hof_routines() ->
    append(
        xa_air_rt_w1s_hof_routines_part_01(),
        xa_air_rt_w1s_hof_routines_part_02(),
        xa_air_rt_w1s_hof_routines_part_03(),
        xa_air_rt_w1s_hof_routines_part_04(),
        xa_air_rt_w1s_hof_routines_part_05()
    ).

%% Part 1 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_proc_routines_part_01() ->
    [
        [
            routine,
            "rt_w1s_proc_lock",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[lp, ptr, ['i64->ptr', ['sym-addr', "rt_proc_lock"]]]],
                [
                    while,
                    ['==', 1, 1],
                    ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [break]]],
                    ['spin-hint']
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_proc_unlock",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_proc_lock"]], 0, 0]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_proc_routines_part_02() ->
    [
        [
            routine,
            "rt_b_proc_spawn",
            [[argv, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'if',
                ['!=', ['and', ['val->i64', argv], 7], 1],
                [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [av_stk, i64, ['ptr->i64', [alloca, 2064]]],
                    [av_buf, i64, [call, "rt_w1s_argv_build", argv, av_stk]]
                ],
                [
                    'let',
                    [[slot_idx, i64, -1], [handle_i, i64, 0], [tab, i64, ['sym-addr', "rt_proc_tab"]]],
                    ['call-void', "rt_w1s_proc_lock"],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, 64],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', ['+', tab, [shl, i, 5]]], 0], 0],
                                [progn, ['set!', slot_idx, i], [break]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'if',
                        ['<', slot_idx, 0],
                        [
                            progn,
                            ['call-void', "rt_w1s_proc_unlock"],
                            ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_full"]],
                            [ret, [nil]]
                        ]
                    ],
                    [
                        'let*',
                        [[gp, ptr, ['i64->ptr', ['sym-addr', "rt_proc_generation"]]], [gen, i64, [load, i64, gp, 0]]],
                        [
                            'if',
                            ['u>=', gen, 281474976710655],
                            [
                                progn,
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_full"]],
                                [ret, [nil]]
                            ]
                        ],
                        ['set!', gen, ['+', gen, 1]],
                        [store, i64, gp, 0, gen],
                        ['set!', handle_i, ['or', [shl, gen, 6], slot_idx]],
                        [
                            'let',
                            [[sp, ptr, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]]]],
                            [store, i64, sp, 0, -1],
                            [store, i64, sp, 8, 0],
                            [store, i64, sp, 16, -1],
                            [store, i64, sp, 24, -1]
                        ]
                    ],
                    ['call-void', "rt_w1s_proc_unlock"],
                    [
                        'let*',
                        [
                            [p_in, i64, ['ptr->i64', [alloca, 8]]],
                            [p_out, i64, ['ptr->i64', [alloca, 8]]],
                            [r1, i64, [sys, pipe2, p_in, 524288]]
                        ],
                        [
                            'if',
                            ['<', r1, 0],
                            [
                                progn,
                                ['call-void', "rt_w1s_proc_lock"],
                                [store, i64, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]], 0, 0],
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['call-void', "rt_w1s_io_err"],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let',
                            [[r2, i64, [sys, pipe2, p_out, 524288]]],
                            [
                                'if',
                                ['<', r2, 0],
                                [
                                    progn,
                                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p_in], 0]]],
                                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p_in], 4]]],
                                    ['call-void', "rt_w1s_proc_lock"],
                                    [store, i64, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]], 0, 0],
                                    ['call-void', "rt_w1s_proc_unlock"],
                                    ['call-void', "rt_w1s_io_err"],
                                    [ret, [nil]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [in_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p_in], 0]]],
                                [in_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p_in], 4]]],
                                [out_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p_out], 0]]],
                                [out_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p_out], 4]]],
                                [pid, i64, [sys, clone, 17, 0, 0, 0, 0]]
                            ],
                            [
                                impl,
                                [
                                    darwin,
                                    [
                                        'set!',
                                        pid,
                                        [
                                            call,
                                            "rt_pal_spawn_exec_search",
                                            [load, i64, ['i64->ptr', av_buf], 0],
                                            av_buf,
                                            [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0],
                                            in_rd,
                                            out_wr,
                                            -1
                                        ]
                                    ]
                                ],
                                [portable]
                            ],
                            [
                                'if',
                                ['<', pid, 0],
                                [
                                    progn,
                                    ['sys-void', close, in_rd],
                                    ['sys-void', close, in_wr],
                                    ['sys-void', close, out_rd],
                                    ['sys-void', close, out_wr],
                                    ['call-void', "rt_w1s_proc_lock"],
                                    [store, i64, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]], 0, 0],
                                    ['call-void', "rt_w1s_proc_unlock"],
                                    ['call-void', "rt_w1s_io_err"],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'if',
                                ['==', pid, 0],
                                [
                                    'let',
                                    [
                                        [cmd0, i64, [load, i64, ['i64->ptr', av_buf], 0]],
                                        [envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]],
                                        [pbuf, i64, ['ptr->i64', [alloca, 512]]]
                                    ],
                                    ['call-void', "rt_w1s_sig_dfl_child"],
                                    ['if', ['==', in_rd, 0], ['sys-void', fcntl, 0, 2, 0], ['sys-void', dup3, in_rd, 0, 0]],
                                    ['if', ['==', out_wr, 1], ['sys-void', fcntl, 1, 2, 0], ['sys-void', dup3, out_wr, 1, 0]],
                                    ['call-void', "rt_w1s_close_gt2", in_rd],
                                    ['call-void', "rt_w1s_close_gt2", in_wr],
                                    ['call-void', "rt_w1s_close_gt2", out_rd],
                                    ['call-void', "rt_w1s_close_gt2", out_wr],
                                    [
                                        'let',
                                        [[has_slash, i64, 0], [clen, i64, 0]],
                                        [
                                            while,
                                            ['and', ['<', clen, 480], ['!=', [zext, i64, [load, i8, ['i64->ptr', cmd0], clen]], 0]],
                                            ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', cmd0], clen]], 47], ['set!', has_slash, 1]],
                                            ['set!', clen, ['+', clen, 1]]
                                        ],
                                        [
                                            'if',
                                            ['!=', has_slash, 0],
                                            ['sys-void', execve, cmd0, av_buf, envp],
                                            [
                                                'if',
                                                ['>', clen, 0],
                                                [
                                                    progn,
                                                    ['call-void', "rt_w1s_exec_try_pfx", [data, "rt_d_w1s_usrbin"], cmd0, pbuf, av_buf, envp],
                                                    ['call-void', "rt_w1s_exec_try_pfx", [data, "rt_d_w1s_bin"], cmd0, pbuf, av_buf, envp],
                                                    ['call-void', "rt_w1s_exec_try_pfx", [data, "rt_d_w1s_usrlocbin"], cmd0, pbuf, av_buf, envp]
                                                ]
                                            ]
                                        ],
                                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_pspawn_pre"]],
                                        ['call-void', "rt_write_all", 2, cmd0, clen],
                                        [
                                            'if',
                                            ['!=', has_slash, 0],
                                            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_sexec_post2"]],
                                            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_sexec_post"]]
                                        ],
                                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
                                        ['sys-void', exit_group, 127]
                                    ]
                                ]
                            ],
                            ['sys-void', close, in_rd],
                            ['sys-void', close, out_wr],
                            ['call-void', "rt_w1s_proc_lock"],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]]]],
                                [store, i64, sp, 8, pid],
                                [store, i64, sp, 16, in_wr],
                                [store, i64, sp, 24, out_rd],
                                [store, i64, sp, 0, handle_i]
                            ],
                            ['call-void', "rt_w1s_proc_unlock"],
                            [ret, ['fix-word', [shl, handle_i, 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 3 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_proc_routines_part_03() ->
    [
        [
            routine,
            "rt_b_proc_write",
            [[h, val], [data, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'let',
                [[hw, i64, ['val->i64', h]], [dw, i64, ['val->i64', data]]],
                [
                    'if',
                    ['!=', ['and', hw, 7], 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]]],
                    [
                        'if',
                        ['<', hi, 64],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_proc_tab"], [shl, ['and', hi, 63], 5]]]]],
                        [
                            'if',
                            ['==', dw, 7],
                            [
                                progn,
                                ['call-void', "rt_w1s_proc_lock"],
                                [
                                    'if',
                                    ['!=', [load, i64, sp, 0], hi],
                                    [
                                        progn,
                                        ['call-void', "rt_w1s_proc_unlock"],
                                        ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[old_fd, i64, [load, i64, sp, 16]]],
                                    [store, i64, sp, 16, -1],
                                    ['call-void', "rt_w1s_proc_unlock"],
                                    ['if', ['>=', old_fd, 0], ['sys-void', close, old_fd]],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ]
                        ],
                        ['if', ['!=', ['and', dw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                        ['call-void', "rt_w1s_proc_lock"],
                        [
                            'if',
                            ['!=', [load, i64, sp, 0], hi],
                            [
                                progn,
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let',
                            [[fd, i64, [load, i64, sp, 16]]],
                            [
                                'if',
                                ['<', fd, 0],
                                [progn, ['call-void', "rt_w1s_proc_unlock"], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                            ],
                            [
                                'let',
                                [[dupfd, i64, [sys, fcntl, fd, 1030, 0]]],
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['if', ['<', dupfd, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                [
                                    'let*',
                                    [
                                        [so, i64, ['-', dw, 2]],
                                        [slen, i64, [load, i64, ['i64->ptr', so], 8]],
                                        [rc, i64, [call, "rt_w1s_write_all_chk", dupfd, ['+', so, 16], slen]]
                                    ],
                                    ['sys-void', close, dupfd],
                                    ['if', ['<', rc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_proc_read_line",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                [
                    'if',
                    ['!=', ['and', hw, 7], 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]]],
                    [
                        'if',
                        ['<', hi, 64],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_proc_tab"], [shl, ['and', hi, 63], 5]]]]],
                        ['call-void', "rt_w1s_proc_lock"],
                        [
                            'if',
                            ['!=', [load, i64, sp, 0], hi],
                            [
                                progn,
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let',
                            [[fd, i64, [load, i64, sp, 24]]],
                            [
                                'if',
                                ['<', fd, 0],
                                [progn, ['call-void', "rt_w1s_proc_unlock"], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                            ],
                            [
                                'if',
                                ['!=', [shr, fd, 32], 0],
                                [
                                    progn,
                                    ['call-void', "rt_w1s_proc_unlock"],
                                    ['call-void', "rt_fatal_str", [data, "rt_d_w1s_rl_toolarge"]],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'let',
                                [[dupfd, i64, [sys, fcntl, fd, 1030, 0]]],
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['if', ['<', dupfd, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                [
                                    'let',
                                    [[tc, i64, ['tc-load', base]]],
                                    [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', dupfd, 1]],
                                    [
                                        'let',
                                        [[line, val, [call, "rt_w1s_fd_read_line", dupfd, hi]]],
                                        [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                        ['sys-void', close, dupfd],
                                        [ret, line]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 4 of the xa-air-rt-w1s-proc-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_proc_routines_part_04() ->
    [
        [
            routine,
            "rt_b_proc_wait",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                [
                    'if',
                    ['!=', ['and', hw, 7], 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]]],
                    [
                        'if',
                        ['<', hi, 64],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_proc_tab"], [shl, ['and', hi, 63], 5]]]]],
                        ['call-void', "rt_w1s_proc_lock"],
                        [
                            'if',
                            ['!=', [load, i64, sp, 0], hi],
                            [
                                progn,
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w1s_proc_handle"]],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [pid, i64, [load, i64, sp, 8]],
                                [in_w, i64, [load, i64, sp, 16]],
                                [out_raw, i64, [load, i64, sp, 24]],
                                [out_r, i64, ['if', ['<', out_raw, 0], -1, ['and', out_raw, 2147483647]]]
                            ],
                            [store, i64, sp, 0, -1],
                            [store, i64, sp, 8, 0],
                            [store, i64, sp, 16, -1],
                            [store, i64, sp, 24, -1],
                            ['call-void', "rt_w1s_proc_unlock"],
                            ['if', ['>=', in_w, 0], ['sys-void', close, in_w]],
                            [
                                'let',
                                [[wst, i64, ['ptr->i64', [alloca, 8]]], [wrc, i64, 0], [reaped, i64, 0]],
                                [store, i64, ['i64->ptr', wst], 0, 0],
                                [
                                    'if',
                                    ['>=', out_r, 0],
                                    [
                                        'let',
                                        [
                                            [dbuf, i64, ['ptr->i64', [alloca, 2048]]],
                                            [pfd, ptr, [alloca, 8]],
                                            [ts, ptr, [alloca, 16]],
                                            [poll_ms, i64, 5]
                                        ],
                                        [
                                            while,
                                            ['==', 1, 1],
                                            ['set!', wrc, [sys, wait4, pid, wst, 1, 0]],
                                            ['if', ['==', wrc, -4], [continue]],
                                            ['if', ['!=', wrc, 0], [progn, ['set!', reaped, 1], [break]]],
                                            [store, i32, pfd, 0, [trunc, i32, out_r]],
                                            [store, i16, pfd, 4, [trunc, i16, 1]],
                                            [store, i16, pfd, 6, [trunc, i16, 0]],
                                            [store, i64, ts, 0, 0],
                                            [store, i64, ts, 8, ['*', poll_ms, 1000000]],
                                            [
                                                'let',
                                                [[prc, i64, [sys, ppoll, ['ptr->i64', pfd], 1, ['ptr->i64', ts], 0, 8]]],
                                                ['if', ['==', prc, -4], [continue]],
                                                ['if', ['<', prc, 0], [break]],
                                                [
                                                    'if',
                                                    ['==', prc, 0],
                                                    [
                                                        progn,
                                                        [
                                                            'if',
                                                            ['<', poll_ms, 50],
                                                            [
                                                                progn,
                                                                ['set!', poll_ms, ['+', poll_ms, poll_ms]],
                                                                ['if', ['>', poll_ms, 50], ['set!', poll_ms, 50]]
                                                            ]
                                                        ],
                                                        [continue]
                                                    ]
                                                ],
                                                [
                                                    'let',
                                                    [[rev, i64, ['and', [sext, i64, [load, i16, pfd, 6]], 65535]]],
                                                    ['if', ['==', ['and', rev, 1], 0], [break]],
                                                    ['set!', poll_ms, 5],
                                                    [
                                                        'let',
                                                        [[rc, i64, [sys, read, out_r, dbuf, 2048]]],
                                                        ['if', ['==', rc, -4], [continue]],
                                                        ['if', ['<=', rc, 0], [break]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['sys-void', close, out_r]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', reaped, 0],
                                    [while, ['==', 1, 1], ['set!', wrc, [sys, wait4, pid, wst, 0, 0]], ['if', ['!=', wrc, -4], [break]]]
                                ],
                                ['call-void', "rt_w1s_proc_lock"],
                                [store, i64, sp, 0, 0],
                                ['call-void', "rt_w1s_proc_unlock"],
                                ['if', ['<', wrc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                [
                                    'let*',
                                    [
                                        [status, i64, ['and', [sext, i64, [load, i32, ['i64->ptr', wst], 0]], 65535]],
                                        [sig, i64, ['and', status, 127]],
                                        [code, i64, ['if', ['==', sig, 0], ['and', [shr, status, 8], 255], ['+', 128, sig]]]
                                    ],
                                    [ret, ['fix-word', [shl, code, 3]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Assembles the proc-routines Alien-S v2 routine bundle by appending its 4 decomposed parts.
xa_air_rt_w1s_proc_routines() ->
    append(
        xa_air_rt_w1s_proc_routines_part_01(),
        xa_air_rt_w1s_proc_routines_part_02(),
        xa_air_rt_w1s_proc_routines_part_03(),
        xa_air_rt_w1s_proc_routines_part_04()
    ).

%% Part 1 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 10 routines.
% local
xa_air_rt_w1s_cli_routines_part_01() ->
    [
        [
            routine,
            "rt_cli_file_arg",
            [[path_cstr, i64]],
            '->',
            [val],
            ['let', [[p, val, [call, "rt_w1s_str_from_cstr", path_cstr]]], [tailcall, "rt_b_read_file", p]]
        ],
        [
            routine,
            "rt_cli_aln_file_arg",
            [[path_cstr, i64]],
            '->',
            [val],
            [
                'let*',
                [[p, val, [call, "rt_w1s_str_from_cstr", path_cstr]], [src, val, [call, "rt_b_read_file", p]]],
                [tailcall, "rt_parse_lisp", src]
            ]
        ],
        [
            routine,
            "rt_cli_aln_manifest_val",
            [[path, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [content, val, [call, "rt_b_read_file", path]],
                    [slen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', content], 2]], 8]],
                    [pos, i64, 0],
                    [acc, val, [nil]]
                ],
                [
                    while,
                    ['<', pos, slen],
                    [
                        'let*',
                        [
                            [base, i64, ['+', ['-', ['val->i64', content], 2], 16]],
                            [bp, ptr, ['i64->ptr', base]],
                            [eol, i64, pos]
                        ],
                        [
                            while,
                            ['and', ['<', eol, slen], ['!=', [zext, i64, [load, i8, bp, eol]], 10]],
                            ['set!', eol, ['+', eol, 1]]
                        ],
                        [
                            'let',
                            [[ls, i64, pos], [le, i64, eol]],
                            ['set!', pos, ['if', ['<', eol, slen], ['+', eol, 1], eol]],
                            [
                                while,
                                ['<', ls, le],
                                [
                                    'let',
                                    [[c, i64, [zext, i64, [load, i8, bp, ls]]]],
                                    ['if', ['or', ['==', c, 32], ['==', c, 9], ['==', c, 13]], ['set!', ls, ['+', ls, 1]], [break]]
                                ]
                            ],
                            [
                                while,
                                ['>', le, ls],
                                [
                                    'let',
                                    [[c, i64, [zext, i64, [load, i8, bp, ['-', le, 1]]]]],
                                    ['if', ['or', ['==', c, 32], ['==', c, 9], ['==', c, 13]], ['set!', le, ['-', le, 1]], [break]]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['<', ls, le], ['!=', [zext, i64, [load, i8, bp, ls]], 35]],
                                [
                                    'let*',
                                    [
                                        [
                                            fname,
                                            val,
                                            [call, "rt_b_substring", content, ['fix-word', [shl, ls, 3]], ['fix-word', [shl, le, 3]]]
                                        ],
                                        [fsrc, val, [call, "rt_b_read_file", fname]],
                                        [forms, val, [call, "rt_parse_lisp", fsrc]]
                                    ],
                                    [
                                        while,
                                        ['==', ['and', ['val->i64', forms], 7], 1],
                                        [
                                            'let*',
                                            [
                                                [pobj, i64, ['-', ['val->i64', forms], 1]],
                                                [hd, val, [load, val, ['i64->ptr', pobj], 8]],
                                                [tl, val, [load, val, ['i64->ptr', pobj], 16]]
                                            ],
                                            ['set!', forms, tl],
                                            ['set!', acc, [call, "rt_b_cons", hd, acc]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_b_reverse", acc]
            ]
        ],
        [
            routine,
            "rt_cli_aln_manifest",
            [[path_cstr, i64]],
            '->',
            [val],
            [
                'let',
                [[p, val, [call, "rt_w1s_str_from_cstr", path_cstr]]],
                [tailcall, "rt_cli_aln_manifest_val", p]
            ]
        ],
        [
            routine,
            "rt_cli_cstr_eq_str",
            [[cstr, i64], [s, val]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', cstr, 0], [ret, 0]],
            [
                'let*',
                [
                    [sobj, i64, ['-', ['val->i64', s], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', sobj], 8]],
                    [sp, ptr, ['i64->ptr', ['+', sobj, 16]]],
                    [cp, ptr, ['i64->ptr', cstr]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, slen],
                    [
                        'let',
                        [[cc, i64, [zext, i64, [load, i8, cp, i]]]],
                        ['if', ['!=', cc, [zext, i64, [load, i8, sp, i]]], [ret, 0]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['if', ['==', [zext, i64, [load, i8, cp, slen]], 0], [ret, 1], [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_cli_validate_u64",
            [[val_cstr, i64], [max_v, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', val_cstr, 0], [ret, 0]],
            [
                'let',
                [[p, ptr, ['i64->ptr', val_cstr]], [acc, i64, 0], [n, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, p, n]]]],
                        ['if', ['==', c, 0], [break]],
                        ['if', ['or', ['<', c, 48], ['>', c, 57]], [ret, 0]],
                        ['set!', n, ['+', n, 1]],
                        ['if', ['>', n, 18], [ret, 0]],
                        ['set!', acc, ['+', ['*', acc, 10], ['-', c, 48]]]
                    ]
                ],
                ['if', ['or', ['==', n, 0], ['u>', acc, max_v]], [ret, 0], [ret, 1]]
            ]
        ],
        [
            routine,
            "rt_cli_validate_int",
            [[val_cstr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', val_cstr, 0], [ret, 0]],
            [
                'let',
                [[p, ptr, ['i64->ptr', val_cstr]], [i, i64, 0]],
                [
                    'let',
                    [[c0, i64, [zext, i64, [load, i8, p, 0]]]],
                    ['if', ['or', ['==', c0, 45], ['==', c0, 43]], ['set!', i, 1]]
                ],
                [
                    'let',
                    [[start, i64, i]],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, p, i]]]],
                            ['if', ['==', c, 0], [break]],
                            ['if', ['or', ['<', c, 48], ['>', c, 57]], [ret, 0]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    ['if', ['>', i, start], [ret, 1], [ret, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_cli_vcf_die_missing",
            [[flag_cstr, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_err"]],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_miss"]],
            ['call-void', "rt_prof_write_cstr_raw", 2, flag_cstr],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_miss2"]],
            ['sys-void', exit_group, 2],
            [ret]
        ],
        [
            routine,
            "rt_cli_vcf_die_invalid",
            [[flag_cstr, i64], [val_cstr, i64], [detail, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_err"]],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_inv"]],
            ['call-void', "rt_prof_write_cstr_raw", 2, val_cstr],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_inv2"]],
            ['call-void', "rt_prof_write_cstr_raw", 2, flag_cstr],
            ['call-void', "rt_write_cstr", 2, detail],
            ['sys-void', exit_group, 2],
            [ret]
        ],
        [
            routine,
            "rt_cli_vcf_die_unknown",
            [[flag_cstr, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_err"]],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_unk"]],
            ['call-void', "rt_prof_write_cstr_raw", 2, flag_cstr],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_vcf_unk2"]],
            ['sys-void', exit_group, 2],
            [ret]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
% local
xa_air_rt_w1s_cli_routines_part_02() ->
    [
        [
            routine,
            "rt_cli_cstr_in_words",
            [[cstr, i64], [s, val]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', cstr, 0], [ret, 0]],
            [
                'let*',
                [
                    [sobj, i64, ['-', ['val->i64', s], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', sobj], 8]],
                    [sp, ptr, ['i64->ptr', ['+', sobj, 16]]],
                    [cp, ptr, ['i64->ptr', cstr]],
                    [pos, i64, 0]
                ],
                [
                    while,
                    ['<', pos, slen],
                    [
                        'let',
                        [[start, i64, pos]],
                        [
                            while,
                            ['and', ['<', pos, slen], ['!=', [zext, i64, [load, i8, sp, pos]], 32]],
                            ['set!', pos, ['+', pos, 1]]
                        ],
                        [
                            'let',
                            [[tlen, i64, ['-', pos, start]], [j, i64, 0], [ok, i64, 1]],
                            [
                                'if',
                                ['>', tlen, 0],
                                [
                                    progn,
                                    [
                                        while,
                                        ['<', j, tlen],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, cp, j]], [zext, i64, [load, i8, sp, ['+', start, j]]]],
                                            [progn, ['set!', ok, 0], [break]]
                                        ],
                                        ['set!', j, ['+', j, 1]]
                                    ],
                                    ['if', ['and', ['!=', ok, 0], ['==', [zext, i64, [load, i8, cp, tlen]], 0]], [ret, 1]]
                                ]
                            ]
                        ],
                        ['if', ['<', pos, slen], ['set!', pos, ['+', pos, 1]]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_cli_is_val_flag",
            [[arg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_cli_cstr_in_words", arg, [data, "rt_d_w1s_val_flags"]]
        ],
        [
            routine,
            "rt_cli_is_bool_flag",
            [[arg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_cli_cstr_in_words", arg, [data, "rt_d_w1s_bool_flags"]]
        ],
        [
            routine,
            "rt_cli_validate_flags",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [argc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argc"]], 0]],
                    [argv, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0]],
                    [i, i64, 1]
                ],
                ['if', ['==', argv, 0], [ret]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [[arg, i64, [loadx, i64, ['i64->ptr', argv], i, 8, 0]]],
                        ['if', ['==', arg, 0], [break]],
                        ['if', ['!=', [call, "rt_cli_cstr_eq_str", arg, [data, "rt_d_w1s_fl_dd"]], 0], [ret]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', [call, "rt_cli_cstr_eq_str", arg, [data, "rt_d_w1s_fl_gcsz"]], 0],
                                ['!=', [call, "rt_cli_cstr_eq_str", arg, [data, "rt_d_w1s_fl_gcth"]], 0]
                            ],
                            [
                                progn,
                                ['set!', i, ['+', i, 1]],
                                ['if', ['>=', i, argc], ['call-void', "rt_cli_vcf_die_missing", arg]],
                                [
                                    'let',
                                    [[v, i64, [loadx, i64, ['i64->ptr', argv], i, 8, 0]]],
                                    [
                                        'if',
                                        ['==', [call, "rt_cli_validate_u64", v, 4294967296], 0],
                                        ['call-void', "rt_cli_vcf_die_invalid", arg, v, [data, "rt_d_w1s_vcf_invgc"]]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['!=', [call, "rt_cli_cstr_eq_str", arg, [data, "rt_d_w1s_fl_s"]], 0],
                            [
                                progn,
                                ['set!', i, ['+', i, 1]],
                                ['if', ['>=', i, argc], ['call-void', "rt_cli_vcf_die_missing", arg]],
                                [
                                    'let',
                                    [[v, i64, [loadx, i64, ['i64->ptr', argv], i, 8, 0]]],
                                    [
                                        'if',
                                        ['==', [call, "rt_cli_validate_u64", v, 1099511627776], 0],
                                        ['call-void', "rt_cli_vcf_die_invalid", arg, v, [data, "rt_d_w1s_vcf_invs"]]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['!=', [call, "rt_cli_cstr_eq_str", arg, [data, "rt_d_w1s_fl_bench"]], 0],
                            [
                                progn,
                                ['set!', i, ['+', i, 1]],
                                ['if', ['>=', i, argc], ['call-void', "rt_cli_vcf_die_missing", arg]],
                                [
                                    'let',
                                    [[v, i64, [loadx, i64, ['i64->ptr', argv], i, 8, 0]]],
                                    [
                                        'if',
                                        ['==', [call, "rt_cli_validate_u64", v, 4294967295], 0],
                                        ['call-void', "rt_cli_vcf_die_invalid", arg, v, [data, "rt_d_w1s_vcf_invb"]]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['!=', [call, "rt_cli_cstr_eq_str", arg, [data, "rt_d_w1s_fl_intarg"]], 0],
                            [
                                progn,
                                ['set!', i, ['+', i, 1]],
                                ['if', ['>=', i, argc], ['call-void', "rt_cli_vcf_die_missing", arg]],
                                [
                                    'let',
                                    [[v, i64, [loadx, i64, ['i64->ptr', argv], i, 8, 0]]],
                                    [
                                        'if',
                                        ['==', [call, "rt_cli_validate_int", v], 0],
                                        ['call-void', "rt_cli_vcf_die_invalid", arg, v, [data, "rt_d_w1s_vcf_invint"]]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['!=', [call, "rt_cli_is_val_flag", arg], 0],
                            [
                                progn,
                                ['set!', i, ['+', i, 1]],
                                ['if', ['>=', i, argc], ['call-void', "rt_cli_vcf_die_missing", arg]],
                                ['set!', i, ['+', i, 1]],
                                [continue]
                            ]
                        ],
                        ['if', ['!=', [call, "rt_cli_is_bool_flag", arg], 0], [progn, ['set!', i, ['+', i, 1]], [continue]]],
                        ['call-void', "rt_cli_vcf_die_unknown", arg],
                        [break]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_cli_repl_cstr_eq",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[pa, ptr, ['i64->ptr', a]], [pb, ptr, ['i64->ptr', b]], [i, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[ca, i64, [zext, i64, [load, i8, pa, i]]], [cb, i64, [zext, i64, [load, i8, pb, i]]]],
                        ['if', ['!=', ca, cb], [ret, 0]],
                        ['if', ['==', ca, 0], [ret, 1]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 3 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_cli_routines_part_03() ->
    [
        [
            routine,
            "rt_cli_repl_readline",
            [[fd, i64], [line_buf, i64], [in_buf, i64], [st_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [lp, ptr, ['i64->ptr', line_buf]],
                    [ip, ptr, ['i64->ptr', in_buf]],
                    [sp, ptr, ['i64->ptr', st_ptr]],
                    [n, i64, 0],
                    [got, i64, 0]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[pos, i64, [load, i64, sp, 0]], [end_i, i64, [load, i64, sp, 8]], [ch, i64, -1]],
                        [
                            'if',
                            ['<', pos, end_i],
                            [progn, ['set!', ch, [zext, i64, [load, i8, ip, pos]]], [store, i64, sp, 0, ['+', pos, 1]]],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let',
                                    [[rc, i64, [sys, read, fd, in_buf, 65536]]],
                                    ['if', ['==', rc, -4], [continue]],
                                    ['if', ['<=', rc, 0], [break]],
                                    [store, i64, sp, 8, rc],
                                    ['set!', ch, [zext, i64, [load, i8, ip, 0]]],
                                    [store, i64, sp, 0, 1],
                                    [break]
                                ]
                            ]
                        ],
                        ['if', ['<', ch, 0], ['if', ['==', got, 0], [ret, -1], [break]]],
                        ['set!', got, 1],
                        ['if', ['==', ch, 10], [break]],
                        ['if', ['<', n, 65534], [progn, [store, i8, lp, n, [trunc, i8, ch]], ['set!', n, ['+', n, 1]]]]
                    ]
                ],
                [
                    'if',
                    ['and', ['>', n, 0], ['==', [zext, i64, [load, i8, lp, ['-', n, 1]]], 13]],
                    ['set!', n, ['-', n, 1]]
                ],
                [store, i8, lp, n, [trunc, i8, 0]],
                [ret, n]
            ]
        ]
    ].

%% Part 4 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_cli_routines_part_04() ->
    [
        [
            routine,
            "rt_cli_run_repl",
            [
                [init_cstr, i64],
                [step_cstr, i64],
                [reply_cstr, i64],
                [tsep_cstr, i64],
                [sfile_cstr, i64],
                [raw_flag, i64]
            ],
            '->',
            nil,
            [
                'let',
                [[etab, i64, ['sym-addr', "xa_exports_table"]]],
                [
                    'if',
                    ['or', ['==', init_cstr, 0], ['==', step_cstr, 0]],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_bad_call"]], [ret]]
                ],
                [
                    'let',
                    [
                        [init_clo, val, [call, "rt_find_export", etab, init_cstr]],
                        [step_clo, val, [call, "rt_find_export", etab, step_cstr]],
                        [reply_clo, val, ['if', ['!=', reply_cstr, 0], [call, "rt_find_export", etab, reply_cstr], [nil]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['==', ['val->i64', init_clo], 0],
                            ['==', ['val->i64', step_clo], 0],
                            ['and', ['!=', reply_cstr, 0], ['==', ['val->i64', reply_clo], 0]]
                        ],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_bad_call"]], [ret]]
                    ],
                    [
                        'let*',
                        [[state, val, [call, "rt_apply_list", init_clo, [nil]]], [fd, i64, 0]],
                        [
                            'if',
                            ['!=', sfile_cstr, 0],
                            [
                                progn,
                                ['set!', fd, [sys, openat, -100, sfile_cstr, 524288, 0]],
                                ['if', ['<', fd, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret]]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [line_buf, i64, [call, "rt_w1s_mmap_anon", 65536, 0]],
                                [turn_buf, i64, [call, "rt_w1s_mmap_anon", 1048576, 0]],
                                [in_buf, i64, [call, "rt_w1s_mmap_anon", 65536, 0]],
                                [rb_st_addr, i64, ['ptr->i64', [alloca, 16]]],
                                [turn_num, i64, 0],
                                [eof_flag, i64, 0]
                            ],
                            [
                                'if',
                                ['or', ['<=', line_buf, 0], ['<=', turn_buf, 0], ['<=', in_buf, 0]],
                                [
                                    progn,
                                    ['if', ['>', line_buf, 0], ['sys-void', munmap, line_buf, 65536]],
                                    ['if', ['>', turn_buf, 0], ['sys-void', munmap, turn_buf, 1048576]],
                                    ['if', ['>', in_buf, 0], ['sys-void', munmap, in_buf, 65536]],
                                    ['if', ['and', ['!=', sfile_cstr, 0], ['>=', fd, 0]], ['sys-void', close, fd]],
                                    ['call-void', "rt_w1s_io_err"],
                                    [ret]
                                ]
                            ],
                            [store, i64, ['i64->ptr', rb_st_addr], 0, 0],
                            [store, i64, ['i64->ptr', rb_st_addr], 8, 0],
                            [
                                while,
                                ['==', eof_flag, 0],
                                [
                                    'let',
                                    [[tlen, i64, 0]],
                                    [
                                        'if',
                                        ['!=', tsep_cstr, 0],
                                        [
                                            while,
                                            ['==', 1, 1],
                                            [
                                                'let',
                                                [[rlen, i64, [call, "rt_cli_repl_readline", fd, line_buf, in_buf, rb_st_addr]]],
                                                ['if', ['<', rlen, 0], [progn, ['set!', eof_flag, 1], [break]]],
                                                ['if', ['!=', [call, "rt_cli_repl_cstr_eq", line_buf, tsep_cstr], 0], [break]],
                                                [
                                                    'if',
                                                    ['>', tlen, 0],
                                                    [
                                                        'if',
                                                        ['<', tlen, 1048570],
                                                        [progn, [store, i8, ['i64->ptr', turn_buf], tlen, [trunc, i8, 10]], ['set!', tlen, ['+', tlen, 1]]]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['and', ['>', rlen, 0], ['<', ['+', tlen, rlen], 1048570]],
                                                    [
                                                        progn,
                                                        [memcpy, ['i64->ptr', ['+', turn_buf, tlen]], ['i64->ptr', line_buf], rlen],
                                                        ['set!', tlen, ['+', tlen, rlen]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[rlen, i64, [call, "rt_cli_repl_readline", fd, line_buf, in_buf, rb_st_addr]]],
                                            ['if', ['<', rlen, 0], [break]],
                                            [
                                                'if',
                                                ['>', rlen, 0],
                                                [progn, [memcpy, ['i64->ptr', turn_buf], ['i64->ptr', line_buf], rlen], ['set!', tlen, rlen]]
                                            ]
                                        ]
                                    ],
                                    ['if', ['and', ['!=', eof_flag, 0], ['==', tlen, 0]], [break]],
                                    [
                                        'let',
                                        [[tp, ptr, ['i64->ptr', turn_buf]], [s, i64, 0], [e, i64, tlen]],
                                        [
                                            while,
                                            ['<', s, e],
                                            [
                                                'let',
                                                [[c, i64, [zext, i64, [load, i8, tp, s]]]],
                                                [
                                                    'if',
                                                    ['or', ['==', c, 32], ['==', c, 9], ['==', c, 10], ['==', c, 13]],
                                                    ['set!', s, ['+', s, 1]],
                                                    [break]
                                                ]
                                            ]
                                        ],
                                        [
                                            while,
                                            ['>', e, s],
                                            [
                                                'let',
                                                [[c, i64, [zext, i64, [load, i8, tp, ['-', e, 1]]]]],
                                                [
                                                    'if',
                                                    ['or', ['==', c, 32], ['==', c, 9], ['==', c, 10], ['==', c, 13]],
                                                    ['set!', e, ['-', e, 1]],
                                                    [break]
                                                ]
                                            ]
                                        ],
                                        ['if', ['>=', s, e], [continue]],
                                        ['if', ['and', ['==', tsep_cstr, 0], ['==', [zext, i64, [load, i8, tp, s]], 35]], [continue]],
                                        [
                                            'if',
                                            ['==', ['-', e, s], 4],
                                            [
                                                'let',
                                                [
                                                    [c0, i64, ['or', [zext, i64, [load, i8, tp, s]], 32]],
                                                    [c1, i64, ['or', [zext, i64, [load, i8, tp, ['+', s, 1]]], 32]],
                                                    [c2, i64, ['or', [zext, i64, [load, i8, tp, ['+', s, 2]]], 32]],
                                                    [c3, i64, ['or', [zext, i64, [load, i8, tp, ['+', s, 3]]], 32]]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        'and',
                                                        ['==', c2, 105],
                                                        ['==', c3, 116],
                                                        ['or', ['and', ['==', c0, 113], ['==', c1, 117]], ['and', ['==', c0, 101], ['==', c1, 120]]]
                                                    ],
                                                    [break]
                                                ]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [tstr, val, [call, "rt_w1s_str_from_buf", ['+', turn_buf, s], ['-', e, s]]],
                                                [a1, val, [call, "rt_b_cons", state, [nil]]],
                                                [a2, val, [call, "rt_b_cons", tstr, a1]]
                                            ],
                                            ['set!', state, [call, "rt_apply_list", step_clo, a2]],
                                            [
                                                'let*',
                                                [
                                                    [
                                                        outv,
                                                        val,
                                                        [
                                                            'if',
                                                            ['!=', reply_cstr, 0],
                                                            [call, "rt_apply_list", reply_clo, [call, "rt_b_cons", state, [nil]]],
                                                            state
                                                        ]
                                                    ],
                                                    [
                                                        outs,
                                                        val,
                                                        ['if', ['==', ['and', ['val->i64', outv], 7], 2], outv, [call, "rt_b_format_sexp", outv]]
                                                    ]
                                                ],
                                                ['set!', turn_num, ['+', turn_num, 1]],
                                                [
                                                    'if',
                                                    ['!=', raw_flag, 0],
                                                    [
                                                        progn,
                                                        ['call-void', "rt_write_cstr", 1, outs],
                                                        ['call-void', "rt_write_cstr", 1, [data, "rt_d_nl"]]
                                                    ],
                                                    [
                                                        progn,
                                                        ['call-void', "rt_write_cstr", 1, [data, "rt_d_w1s_turn_h1"]],
                                                        ['call-void', "rt_prof_write_u64", 1, turn_num],
                                                        ['call-void', "rt_write_cstr", 1, [data, "rt_d_w1s_turn_h2"]],
                                                        ['call-void', "rt_write_cstr", 1, outs],
                                                        ['call-void', "rt_write_cstr", 1, [data, "rt_d_w1s_turn_e1"]],
                                                        ['call-void', "rt_prof_write_u64", 1, turn_num],
                                                        ['call-void', "rt_write_cstr", 1, [data, "rt_d_w1s_turn_h2"]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['sys-void', munmap, line_buf, 65536],
                            ['sys-void', munmap, turn_buf, 1048576],
                            ['sys-void', munmap, in_buf, 65536],
                            ['if', ['and', ['!=', sfile_cstr, 0], ['>=', fd, 0]], ['sys-void', close, fd]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 5 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_cli_routines_part_05() ->
    [
        [
            routine,
            "rt_cli_no_comp_daemon",
            nil,
            '->',
            nil,
            ['call-void', "rt_fatal_str", [data, "rt_d_w1s_bad_call"]],
            [ret]
        ],
        [
            routine,
            "rt_cli_run_comp_daemon",
            nil,
            '->',
            nil,
            [
                'let*',
                [
                    [etab, i64, ['sym-addr', "xa_exports_table"]],
                    [
                        pfx_clo,
                        val,
                        [call, "rt_find_export", etab, ['+', ['-', ['val->i64', [data, "rt_d_w1s_dmn_pfx"]], 2], 16]]
                    ],
                    [
                        comp_clo,
                        val,
                        [call, "rt_find_export", etab, ['+', ['-', ['val->i64', [data, "rt_d_w1s_dmn_comp"]], 2], 16]]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', ['val->i64', pfx_clo], 0], ['==', ['val->i64', comp_clo], 0]],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_bad_call"]], [ret]]
                ],
                [
                    'let',
                    [[pfx, val, [call, "rt_apply_list", pfx_clo, [nil]]]],
                    ['call-void', "rt_w1s_helper_reap", 100],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[line, val, [call, "rt_b_read_line"]]],
                            ['call-void', "rt_w1s_helper_reap", 0],
                            ['if', ['==', ['val->i64', line], 7], [break]],
                            [
                                'let*',
                                [[lobj, i64, ['-', ['val->i64', line], 2]], [slen, i64, [load, i64, ['i64->ptr', lobj], 8]]],
                                ['if', ['<=', slen, 0], [continue]],
                                [
                                    'let*',
                                    [[lp, ptr, ['i64->ptr', ['+', lobj, 16]]], [b0, i64, [zext, i64, [load, i8, lp, 0]]]],
                                    ['if', ['==', b0, 113], [break]],
                                    [
                                        'let',
                                        [[is_man, i64, ['if', ['==', b0, 109], 1, 0]], [p1, i64, 0]],
                                        [
                                            while,
                                            ['<', p1, slen],
                                            [
                                                'let',
                                                [[c, i64, [zext, i64, [load, i8, lp, p1]]]],
                                                ['if', ['or', ['==', c, 9], ['==', c, 32]], [break]],
                                                ['set!', p1, ['+', p1, 1]]
                                            ]
                                        ],
                                        ['if', ['>=', p1, slen], [continue]],
                                        [
                                            'let',
                                            [[p2, i64, ['+', p1, 1]]],
                                            [
                                                while,
                                                ['<', p2, slen],
                                                [
                                                    'let',
                                                    [[c, i64, [zext, i64, [load, i8, lp, p2]]]],
                                                    ['if', ['or', ['==', c, 9], ['==', c, 32]], [break]],
                                                    ['set!', p2, ['+', p2, 1]]
                                                ]
                                            ],
                                            ['if', ['>=', p2, slen], [continue]],
                                            [
                                                'let*',
                                                [
                                                    [
                                                        src_path,
                                                        val,
                                                        [call, "rt_b_substring", line, ['fix-word', [shl, ['+', p1, 1], 3]], ['fix-word', [shl, p2, 3]]]
                                                    ],
                                                    [
                                                        out_path,
                                                        val,
                                                        [call, "rt_b_substring", line, ['fix-word', [shl, ['+', p2, 1], 3]], ['fix-word', [shl, slen, 3]]]
                                                    ],
                                                    [
                                                        forms,
                                                        val,
                                                        [
                                                            'if',
                                                            ['!=', is_man, 0],
                                                            [call, "rt_cli_aln_manifest_val", src_path],
                                                            [call, "rt_parse_lisp", [call, "rt_b_read_file", src_path]]
                                                        ]
                                                    ],
                                                    [a1, val, [call, "rt_b_cons", pfx, [nil]]],
                                                    [a2, val, [call, "rt_b_cons", forms, a1]],
                                                    [packed, val, [call, "rt_apply_list", comp_clo, a2]],
                                                    ['_w', val, [call, "rt_b_write_elf_raw", out_path, packed]]
                                                ],
                                                ['call-void', "rt_write_cstr", 1, [data, "rt_d_w1s_ok_pfx"]],
                                                ['call-void', "rt_write_cstr", 1, out_path],
                                                ['call-void', "rt_write_cstr", 1, [data, "rt_d_nl"]]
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
            routine,
            "rt_w1s_hex_decode_chunk",
            [[hp, ptr], [nbytes, i64], [dp, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, nbytes],
                    [
                        'let*',
                        [
                            [j, i64, [shl, i, 1]],
                            [c0, i64, [zext, i64, [load, i8, hp, j]]],
                            [c1, i64, [zext, i64, [load, i8, hp, ['+', j, 1]]]],
                            [l0, i64, ['or', c0, 32]],
                            [l1, i64, ['or', c1, 32]],
                            [
                                h0,
                                i64,
                                [
                                    'if',
                                    ['and', ['>=', c0, 48], ['<=', c0, 57]],
                                    ['-', c0, 48],
                                    ['if', ['and', ['>=', l0, 97], ['<=', l0, 102]], ['-', l0, 87], -1]
                                ]
                            ],
                            [
                                h1,
                                i64,
                                [
                                    'if',
                                    ['and', ['>=', c1, 48], ['<=', c1, 57]],
                                    ['-', c1, 48],
                                    ['if', ['and', ['>=', l1, 97], ['<=', l1, 102]], ['-', l1, 87], -1]
                                ]
                            ]
                        ],
                        ['if', ['or', ['<', h0, 0], ['<', h1, 0]], [ret, 0]],
                        [store, i8, dp, i, [trunc, i8, ['or', [shl, h0, 4], h1]]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_cli_write_elf_hex",
            [[path, val], [hex_str, val]],
            '->',
            nil,
            [
                'let',
                [[tag, i64, ['and', ['val->i64', hex_str], 7]]],
                [
                    'if',
                    ['==', tag, 2],
                    [
                        'let*',
                        [[ho0, i64, ['-', ['val->i64', hex_str], 2]], [slen, i64, [load, i64, ['i64->ptr', ho0], 8]]],
                        ['if', ['!=', ['and', slen, 1], 0], [progn, ['call-void', "rt_err_type"], [ret]]],
                        [
                            'let*',
                            [[nbytes, i64, [shr, slen, 1]], [raw, val, [call, "rt_w1s_str_alloc_large", nbytes, 0]]],
                            [
                                'if',
                                ['>', nbytes, 0],
                                [
                                    'let',
                                    [
                                        [
                                            ok,
                                            i64,
                                            [
                                                call,
                                                "rt_w1s_hex_decode_chunk",
                                                ['i64->ptr', ['+', ['-', ['val->i64', hex_str], 2], 16]],
                                                nbytes,
                                                ['i64->ptr', ['+', ['-', ['val->i64', raw], 2], 16]]
                                            ]
                                        ]
                                    ],
                                    ['if', ['==', ok, 0], [progn, ['call-void', "rt_err_type"], [ret]]]
                                ]
                            ],
                            [
                                'let',
                                [['_wr', val, [call, "rt_b_bytes_write_file", raw, path, ['fix-word', [shl, 493, 3]]]]],
                                [ret]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', tag, 1],
                        [progn, ['call-void', "rt_err_not_str"], [ret]],
                        [
                            'let',
                            [[cur, i64, ['val->i64', hex_str]], [tot, i64, 0]],
                            [
                                while,
                                ['==', ['and', cur, 7], 1],
                                [
                                    'let',
                                    [[el, i64, [load, i64, ['i64->ptr', cur], 7]]],
                                    ['if', ['!=', ['and', el, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret]]],
                                    [
                                        'let',
                                        [[slen, i64, [load, i64, ['i64->ptr', ['-', el, 2]], 8]]],
                                        ['if', ['!=', ['and', slen, 1], 0], [progn, ['call-void', "rt_err_type"], [ret]]],
                                        [
                                            'let',
                                            [[nb, i64, [shr, slen, 1]]],
                                            ['if', ['u>', nb, ['-', 67108864, tot]], [progn, ['call-void', "rt_err_type"], [ret]]],
                                            ['set!', tot, ['+', tot, nb]]
                                        ]
                                    ],
                                    ['set!', cur, [load, i64, ['i64->ptr', cur], 15]]
                                ]
                            ],
                            ['if', ['!=', cur, 7], [progn, ['call-void', "rt_err_type"], [ret]]],
                            [
                                'let*',
                                [
                                    [raw, val, [call, "rt_w1s_str_alloc_large", tot, 0]],
                                    [dp0, i64, ['+', ['-', ['val->i64', raw], 2], 16]],
                                    [off, i64, 0],
                                    [p, i64, ['val->i64', hex_str]]
                                ],
                                [
                                    while,
                                    ['==', ['and', p, 7], 1],
                                    [
                                        'let*',
                                        [
                                            [el, i64, [load, i64, ['i64->ptr', p], 7]],
                                            [sobj, i64, ['-', el, 2]],
                                            [nb, i64, [shr, [load, i64, ['i64->ptr', sobj], 8], 1]]
                                        ],
                                        [
                                            'if',
                                            ['>', nb, 0],
                                            [
                                                'let',
                                                [
                                                    [
                                                        ok,
                                                        i64,
                                                        [call, "rt_w1s_hex_decode_chunk", ['i64->ptr', ['+', sobj, 16]], nb, ['i64->ptr', ['+', dp0, off]]]
                                                    ]
                                                ],
                                                ['if', ['==', ok, 0], [progn, ['call-void', "rt_err_type"], [ret]]],
                                                ['set!', off, ['+', off, nb]]
                                            ]
                                        ],
                                        ['set!', p, [load, i64, ['i64->ptr', p], 15]]
                                    ]
                                ],
                                [
                                    'let',
                                    [['_wr', val, [call, "rt_b_bytes_write_file", raw, path, ['fix-word', [shl, 493, 3]]]]],
                                    [ret]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_env_flag1",
            [[pfx, val], [plen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]], [idx, i64, 0]],
                ['if', ['==', envp, 0], [ret, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[ent, i64, [loadx, i64, ['i64->ptr', envp], idx, 8, 0]]],
                        ['if', ['==', ent, 0], [break]],
                        ['if', ['!=', [call, "rt_cli_env_prefix_eq1", ent, pfx, plen], 0], [ret, 1]],
                        ['set!', idx, ['+', idx, 1]]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 6 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 5 routines.
% local
xa_air_rt_w1s_cli_routines_part_06() ->
    [
        [
            routine,
            "rt_w1s_helper_spawn",
            [[kind, i64], [start, i64], ['end', i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    static,
                    ['if', ['and', ['==', kind, 1], ['u>=', start, 'end']], [ret, -1]],
                    ['call-void', "rt_w1s_helper_reap", 0],
                    [
                        'let',
                        [[m, i64, [sys, mmap, 0, 131072, 3, 34, -1, 0]]],
                        ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, -1]],
                        [
                            'let*',
                            [
                                [stk, i64, ['and', ['+', m, 65535], -65536]],
                                [tail, i64, ['-', ['+', m, 131072], ['+', stk, 65536]]],
                                [sp, i64, ['+', stk, 65464]]
                            ],
                            ['if', ['u>', stk, m], ['sys-void', munmap, m, ['-', stk, m]]],
                            ['if', ['>', tail, 0], ['sys-void', munmap, ['+', stk, 65536], tail]],
                            [impl, [aarch64, ['set!', sp, ['+', stk, 65472]]]],
                            [store, i64, ['i64->ptr', sp], 0, [sys, getpid]],
                            [store, i64, ['i64->ptr', sp], 8, kind],
                            [store, i64, ['i64->ptr', sp], 16, start],
                            [store, i64, ['i64->ptr', sp], 24, 'end'],
                            [
                                'let',
                                [[pid, i64, [call, "rt_w1s_helper_fork", sp]]],
                                ['if', ['<', pid, 0], ['sys-void', munmap, stk, 65536]],
                                [ret, pid]
                            ]
                        ]
                    ]
                ],
                [portable, [ret, -1]]
            ]
        ],
        [
            routine,
            "rt_w1s_helper_fork",
            [[sp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[pid, i64, [sys, clone, 256, sp, 0, 0, 0]]],
                        ['if', ['==', pid, 0], [tailcall, "rt_w1s_helper_main"]],
                        [ret, pid]
                    ]
                ],
                [portable, [ret, -1]]
            ]
        ],
        [
            routine,
            "rt_w1s_helper_reap",
            [[wait_ms, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[ts, ptr, [alloca, 16]], [n, i64, 0], [waited, i64, 0]],
                        [store, i64, ts, 0, 0],
                        [store, i64, ts, 8, 1000000],
                        [
                            while,
                            ['<', n, 64],
                            [
                                'let',
                                [[rc, i64, [sys, wait4, -1, 0, 2147483649, 0]]],
                                [
                                    'if',
                                    ['>', rc, 0],
                                    ['set!', n, ['+', n, 1]],
                                    [
                                        progn,
                                        ['if', ['or', ['!=', rc, 0], ['>=', waited, wait_ms]], [break]],
                                        ['sys-void', nanosleep, ['ptr->i64', ts], 0],
                                        ['set!', waited, ['+', waited, 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_w1s_helper_exit",
            [[stk, i64]],
            '->',
            [i64],
            [attrs, noguard, noreturn],
            [
                impl,
                [static, ['sys-void', munmap, stk, 65536], ['sys-void', exit, 0], [ret, 0]],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_w1s_helper_fault",
            [[sig, i64], [info, i64], [uc, i64]],
            '->',
            [i64],
            [attrs, noguard, noreturn],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[pad, ptr, [alloca, 16]]],
                        [store, i64, pad, 0, sig],
                        [tailcall, "rt_w1s_helper_exit", ['and', ['fp-get'], -65536]]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ]
    ].

%% Part 7 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_cli_routines_part_07() ->
    [
        [
            routine,
            "rt_w1s_helper_main",
            nil,
            '->',
            [i64],
            [attrs, noguard, noreturn],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[ts, ptr, [alloca, 16]], [sa, ptr, [alloca, 32]], [mb, i64, ['+', ['fp-get'], 8]], [sig, i64, 1]],
                        [impl, [aarch64, ['set!', mb, ['+', ['fp-get'], 16]]]],
                        [
                            'if',
                            ['<', [sys, close_range, 0, 4294967295, 0], 0],
                            [
                                'let',
                                [[fd, i64, 0]],
                                [while, ['<=', fd, 1024], ['sys-void', close, fd], ['set!', fd, ['+', fd, 1]]]
                            ]
                        ],
                        [store, i64, sa, 0, 1],
                        [store, i64, sa, 8, 0],
                        [store, i64, sa, 16, 0],
                        [store, i64, sa, 24, 0],
                        [
                            while,
                            ['<=', sig, 31],
                            [
                                'if',
                                ['and', ['!=', sig, 7], ['!=', sig, 9], ['!=', sig, 11], ['!=', sig, 19]],
                                ['sys-void', rt_sigaction, sig, ['ptr->i64', sa], 0, 8]
                            ],
                            ['set!', sig, ['+', sig, 1]]
                        ],
                        [store, i64, sa, 0, ['sym-addr', "rt_w1s_helper_fault"]],
                        [store, i64, sa, 8, 67108864],
                        [store, i64, sa, 16, ['sym-addr', "rt_w1s_helper_fault"]],
                        ['sys-void', rt_sigaction, 11, ['ptr->i64', sa], 0, 8],
                        ['sys-void', rt_sigaction, 7, ['ptr->i64', sa], 0, 8],
                        [
                            'let',
                            [
                                [ppid, i64, [load, i64, ['i64->ptr', mb], 0]],
                                [kind, i64, [load, i64, ['i64->ptr', mb], 8]],
                                [p, i64, [load, i64, ['i64->ptr', mb], 16]],
                                ['end', i64, [load, i64, ['i64->ptr', mb], 24]],
                                [n, i64, 0]
                            ],
                            [
                                'if',
                                ['==', kind, 1],
                                [
                                    progn,
                                    ['let-mv', [[old0, i64], [ok0, b1]], [cas, i64, ['i64->ptr', p], 0, 0, 0], ['set!', n, ['+', n, 1]]],
                                    ['set!', p, ['+', ['and', p, -4096], 4096]],
                                    [
                                        while,
                                        ['u<', p, 'end'],
                                        ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0], 0], [break]],
                                        ['if', ['and', ['==', ['and', p, 1048575], 0], ['!=', [sys, getppid], ppid]], [break]],
                                        ['let-mv', [[old, i64], [ok, b1]], [cas, i64, ['i64->ptr', p], 0, 0, 0], ['set!', n, ['+', n, 1]]],
                                        ['set!', p, ['+', p, 4096]]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', kind, 2],
                                [
                                    progn,
                                    [store, i64, ts, 0, 0],
                                    [store, i64, ts, 8, 100000],
                                    [
                                        while,
                                        ['and', ['<', n, 20000], ['==', [sys, getppid], ppid]],
                                        ['sys-void', nanosleep, ['ptr->i64', ts], 0],
                                        ['set!', n, ['+', n, 1]]
                                    ],
                                    [store, i64, ts, 8, 2000000],
                                    ['sys-void', nanosleep, ['ptr->i64', ts], 0]
                                ]
                            ],
                            [tailcall, "rt_w1s_helper_exit", ['and', mb, -65536]]
                        ]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_w1s_init_code_span",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[span, i64, ['-', ['sym-addr', "rt_static_roots_start"], ['sym-addr', "xa_init_program"]]]],
                [ret, ['if', ['and', ['u>=', span, 2097152], ['u<', span, 268435456]], span, 0]]
            ]
        ],
        [
            routine,
            "rt_w1s_prefault_init",
            [[base, i64], [sz, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [span, i64, [call, "rt_w1s_init_code_span"]],
                    [re, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_end"]], 0]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', span, 0],
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0], base],
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0]
                    ],
                    [ret]
                ],
                ['if', ['!=', [call, "rt_w1s_env_flag1", [data, "rt_d_w1s_env_noprefault"], 18], 0], [ret]],
                [store, i64, ['i64->ptr', ['+', ['tc-load', base], 176]], 0, 1],
                [
                    'let*',
                    [
                        [start, i64, ['+', base, 524288]],
                        [end0, i64, ['+', base, ['+', ['+', span, [shr, span, 1]], [call, "rt_w1s_nursery_soft0", sz]]]],
                        [end1, i64, ['if', ['u<', end0, re], end0, re]],
                        ['end', i64, ['if', ['u<', ['+', start, 67108864], end1], ['+', start, 67108864], end1]]
                    ],
                    ['if', ['u>=', start, 'end'], [ret]],
                    ['let', [['_pid', i64, [call, "rt_w1s_helper_spawn", 1, start, 'end']]], [ret]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_prefault_nursery",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    ['u<', ['tc-load', 'gc-bytes-alloc'], 4194304],
                    ['!=', [call, "rt_w1s_init_code_span"], 0],
                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                    ['==', ['tc-load', sandbox], 2],
                    ['!=', ['tc-load', 'non-main'], 0]
                ],
                [ret]
            ],
            ['if', ['!=', [call, "rt_w1s_env_flag1", [data, "rt_d_w1s_env_noprefault"], 18], 0], [ret]],
            [store, i64, ['i64->ptr', ['+', ['tc-load', base], 176]], 0, 1],
            [
                'let*',
                [
                    [start, i64, ['+', ['tc-load', 'nursery-start'], 262144]],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    ['end', i64, ['if', ['u<', ['+', start, 67108864], ne], ['+', start, 67108864], ne]],
                    ['_pid', i64, [call, "rt_w1s_helper_spawn", 1, start, 'end']]
                ],
                [ret]
            ]
        ]
    ].

%% Part 8 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_cli_routines_part_08() ->
    [
        [
            routine,
            "rt_w1s_compile_run_p",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [argc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argc"]], 0]],
                    [argv, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0]],
                    [i, i64, 1]
                ],
                ['if', ['==', argv, 0], [ret, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [[a, i64, [load, i64, ['i64->ptr', ['+', argv, [shl, i, 3]]], 0]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', [call, "rt_cli_cstr_eq_str", a, [data, "rt_d_w1s_fl_outelf"]], 0],
                                ['!=', [call, "rt_cli_cstr_eq_str", a, [data, "rt_d_w1s_fl_outhex"]], 0]
                            ],
                            [ret, 1]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w1s_exit_detach",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                    ['==', ['tc-load', sandbox], 2],
                    ['!=', ['tc-load', 'non-main'], 0]
                ],
                [ret]
            ],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [cur, i64, ['hp-get']],
                    [
                        used,
                        i64,
                        [
                            '+',
                            ['tc-load', 'gc-bytes-alloc'],
                            ['if', ['and', ['!=', ns, 0], ['u>', cur, ns]], ['-', cur, ns], 0]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['u<', used, 4194304],
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0]
                    ],
                    [ret]
                ]
            ],
            ['if', ['!=', [call, "rt_w1s_env_flag1", [data, "rt_d_w1s_env_syncexit"], 16], 0], [ret]],
            ['let', [['_pid', i64, [call, "rt_w1s_helper_spawn", 2, 0, 0]]], [ret]]
        ],
        [
            routine,
            "rt_cli_emit_result",
            [[res, val], [raw_flag, i64], [out_cstr, i64], [outelf_cstr, i64], [outelfhex_cstr, i64]],
            '->',
            nil,
            [
                'if',
                ['!=', outelf_cstr, 0],
                [
                    'let*',
                    [[path, val, [call, "rt_w1s_str_from_cstr", outelf_cstr]], [tg, i64, ['and', ['val->i64', res], 7]]],
                    [
                        'if',
                        ['==', tg, 1],
                        [
                            'let',
                            [['_w', val, [call, "rt_b_write_elf_raw", path, res]]],
                            ['call-void', "rt_w1s_exit_detach"],
                            [ret]
                        ],
                        [
                            'if',
                            ['==', tg, 2],
                            [
                                'let',
                                [['_w', val, [call, "rt_b_bytes_write_file", res, path, ['fix-word', [shl, 493, 3]]]]],
                                ['call-void', "rt_w1s_exit_detach"],
                                [ret]
                            ],
                            [progn, ['call-void', "rt_err_type"], [ret]]
                        ]
                    ]
                ]
            ],
            [
                'if',
                ['!=', outelfhex_cstr, 0],
                [
                    'let',
                    [[path, val, [call, "rt_w1s_str_from_cstr", outelfhex_cstr]]],
                    ['call-void', "rt_cli_write_elf_hex", path, res],
                    ['call-void', "rt_w1s_exit_detach"],
                    [ret]
                ]
            ],
            [
                'if',
                ['!=', out_cstr, 0],
                [
                    'let*',
                    [
                        [path, val, [call, "rt_w1s_str_from_cstr", out_cstr]],
                        [
                            s,
                            val,
                            [
                                'if',
                                ['==', raw_flag, 2],
                                [call, "rt_b_format_program", res],
                                [
                                    'if',
                                    ['and', ['!=', raw_flag, 0], ['==', ['and', ['val->i64', res], 7], 2]],
                                    res,
                                    [call, "rt_b_format_sexp", res]
                                ]
                            ]
                        ],
                        ['_w', val, [call, "rt_b_bytes_write_file", s, path, ['fix-word', [shl, 420, 3]]]]
                    ],
                    [ret]
                ]
            ],
            [
                'if',
                ['==', raw_flag, 2],
                ['let', [[s, val, [call, "rt_b_format_program", res]]], ['call-void', "rt_write_cstr", 1, s]],
                [
                    'if',
                    ['and', ['!=', raw_flag, 0], ['==', ['and', ['val->i64', res], 7], 2]],
                    ['call-void', "rt_write_cstr", 1, res],
                    [
                        'let',
                        [[s, val, [call, "rt_b_format_sexp", res]]],
                        ['call-void', "rt_write_cstr", 1, s],
                        ['call-void', "rt_write_cstr", 1, [data, "rt_d_nl"]]
                    ]
                ]
            ]
        ]
    ].

%% Part 9 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: zero-arity CLI `--args` parsers.
% local
xa_air_rt_w1s_cli_routines_part_09() ->
    [
        [
            routine,
            "rt_cli_parse_zero_buf",
            [[p, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0], [st, i64, 0], [depth, i64, 0], [ne, i64, 0]],
                [
                    while,
                    ['and', ['<', i, n], ['!=', st, 3]],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', p], i]]]],
                        [
                            'if',
                            ['==', c, 59],
                            [
                                progn,
                                ['set!', i, ['+', i, 1]],
                                [
                                    while,
                                    ['and', ['<', i, n], ['!=', [zext, i64, [load, i8, ['i64->ptr', p], i]], 10]],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['if', ['<', i, n], ['set!', i, ['+', i, 1]]]
                            ],
                            [
                                'if',
                                ['or', ['==', c, 32], ['==', c, 9], ['==', c, 10], ['==', c, 13]],
                                ['set!', i, ['+', i, 1]],
                                [
                                    'if',
                                    ['==', st, 2],
                                    ['set!', st, 3],
                                    [
                                        'if',
                                        ['==', st, 1],
                                        [
                                            progn,
                                            ['set!', i, ['+', i, 1]],
                                            [
                                                'if',
                                                ['==', c, 41],
                                                [progn, ['set!', depth, ['-', depth, 1]], ['if', ['==', depth, 0], ['set!', st, 2]]],
                                                [progn, ['set!', ne, 1], ['if', ['==', c, 40], ['set!', depth, ['+', depth, 1]]]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', c, 40],
                                            [progn, ['set!', st, 1], ['set!', depth, 1], ['set!', i, ['+', i, 1]]],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['<=', ['+', i, 3], n],
                                                    ['==', ['or', c, 32], 110],
                                                    ['==', ['or', [zext, i64, [load, i8, ['i64->ptr', p], ['+', i, 1]]], 32], 105],
                                                    ['==', ['or', [zext, i64, [load, i8, ['i64->ptr', p], ['+', i, 2]]], 32], 108]
                                                ],
                                                [progn, ['set!', st, 2], ['set!', i, ['+', i, 3]]],
                                                ['set!', st, 3]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', st, 0], ['!=', st, 2]],
                    ['call-void', "rt_err_arity"],
                    [
                        'if',
                        ['!=', ne, 0],
                        [
                            'let*',
                            [
                                [argc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argc"]], 0]],
                                [argv, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0]],
                                [k, i64, 1]
                            ],
                            [
                                while,
                                ['and', ['!=', argv, 0], ['<', k, argc]],
                                [
                                    'if',
                                    [
                                        '!=',
                                        [
                                            call,
                                            "rt_cli_cstr_eq_str",
                                            [load, i64, ['i64->ptr', ['+', argv, [shl, k, 3]]], 0],
                                            [data, "rt_d_w1s_fl_call"]
                                        ],
                                        0
                                    ],
                                    ['call-void', "rt_err_arity"]
                                ],
                                ['set!', k, ['+', k, 1]]
                            ]
                        ]
                    ]
                ],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_cli_parse_zero_args",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, ['val->i64', x]],
                    [p, i64, ['+', ['-', w, 2], 16]],
                    [n, i64, [load, i64, ['i64->ptr', ['-', w, 2]], 8]]
                ],
                [tailcall, "rt_cli_parse_zero_buf", p, n]
            ]
        ],
        [
            routine,
            "rt_cli_parse_zero_args_cstr",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[p, i64, ['val->i64', x]], [n, i64, 0]],
                [while, ['!=', [zext, i64, [load, i8, ['i64->ptr', p], n]], 0], ['set!', n, ['+', n, 1]]],
                [tailcall, "rt_cli_parse_zero_buf", p, n]
            ]
        ]
    ].

%% Part 10 of the xa-air-rt-w1s-cli-routines Alien-S routine bundle: compact scalar CLI result emitters.
% local
xa_air_rt_w1s_cli_routines_part_10() ->
    [
        [
            routine,
            "rt_cli_emit_qstr",
            [[fd, i64], [s, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, ['val->i64', s]],
                    [p, i64, ['+', ['-', w, 2], 16]],
                    [n, i64, [load, i64, ['i64->ptr', ['-', w, 2]], 8]],
                    [i, i64, 0],
                    [b, ptr, [alloca, 2]]
                ],
                ['call-void', "rt_write_cstr", fd, [data, "rt_d_quote"]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', p], i]]], [k, i64, 1]],
                        [
                            'if',
                            ['or', ['==', c, 34], ['==', c, 92], ['==', c, 10], ['==', c, 9], ['==', c, 13]],
                            [
                                progn,
                                [store, i8, b, 0, [trunc, i8, 92]],
                                ['set!', c, ['if', ['==', c, 10], 110, ['if', ['==', c, 9], 116, ['if', ['==', c, 13], 114, c]]]],
                                ['set!', k, 2]
                            ]
                        ],
                        [store, i8, b, ['-', k, 1], [trunc, i8, c]],
                        ['call-void', "rt_write_all", fd, ['ptr->i64', b], k]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                ['call-void', "rt_write_cstr", fd, [data, "rt_d_quote"]]
            ]
        ],
        [
            routine,
            "rt_cli_emit_result_scalar",
            [[res, val], [raw_flag, i64], [out_cstr, i64], [outelf_cstr, i64], [outelfhex_cstr, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, ['val->i64', res]],
                    [tg, i64, ['and', w, 7]],
                    [is_elf, b1, ['or', ['!=', outelf_cstr, 0], ['!=', outelfhex_cstr, 0]]],
                    [
                        path,
                        i64,
                        [
                            'if',
                            ['!=', outelf_cstr, 0],
                            outelf_cstr,
                            ['if', ['!=', outelfhex_cstr, 0], outelfhex_cstr, out_cstr]
                        ]
                    ]
                ],
                [
                    'if',
                    is_elf,
                    [
                        progn,
                        ['if', ['!=', tg, 2], ['call-void', "rt_err_type"]],
                        [
                            'if',
                            ['and', ['==', outelf_cstr, 0], ['!=', outelfhex_cstr, 0]],
                            [
                                'let*',
                                [
                                    [p, i64, ['+', ['-', w, 2], 16]],
                                    [n, i64, [load, i64, ['i64->ptr', ['-', w, 2]], 8]],
                                    [vi, i64, 0],
                                    [bad, i64, ['and', n, 1]]
                                ],
                                [
                                    while,
                                    ['and', ['==', bad, 0], ['<', vi, n]],
                                    [
                                        'let*',
                                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', p], vi]]], [lc, i64, ['or', c, 32]]],
                                        ['if', ['and', ['u>', ['-', c, 48], 9], ['u>', ['-', lc, 97], 5]], ['set!', bad, 1]]
                                    ],
                                    ['set!', vi, ['+', vi, 1]]
                                ],
                                ['if', ['!=', bad, 0], ['call-void', "rt_err_type"]]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[fd, i64, ['if', ['!=', path, 0], [sys, openat, -100, path, 524865, ['if', is_elf, 493, 420]], 1]]],
                    ['if', ['<', fd, 0], ['call-void', "rt_fatal_str", [data, "rt_d_w1s_io"]]],
                    [
                        'if',
                        ['!=', outelf_cstr, 0],
                        ['call-void', "rt_write_cstr", fd, res],
                        [
                            'if',
                            ['!=', outelfhex_cstr, 0],
                            [
                                'let*',
                                [
                                    [p, i64, ['+', ['-', w, 2], 16]],
                                    [n, i64, [load, i64, ['i64->ptr', ['-', w, 2]], 8]],
                                    [b, ptr, [alloca, 1]],
                                    [i, i64, 0],
                                    [hi, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'let*',
                                        [
                                            [c, i64, [zext, i64, [load, i8, ['i64->ptr', p], i]]],
                                            [v, i64, ['if', ['<=', c, 57], ['-', c, 48], ['-', ['or', c, 32], 87]]]
                                        ],
                                        [
                                            'if',
                                            ['==', ['and', i, 1], 0],
                                            ['set!', hi, [shl, v, 4]],
                                            [
                                                progn,
                                                [store, i8, b, 0, [trunc, i8, ['or', hi, v]]],
                                                ['call-void', "rt_write_all", fd, ['ptr->i64', b], 1]
                                            ]
                                        ]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ],
                            [
                                'let',
                                [[nl, b1, ['==', out_cstr, 0]]],
                                [
                                    'if',
                                    ['==', raw_flag, 2],
                                    [progn, ['if', ['!=', w, 7], ['call-void', "rt_err_type"]], ['set!', nl, ['==', 0, 1]]],
                                    [
                                        'if',
                                        ['==', tg, 0],
                                        [
                                            'let',
                                            [[v, i64, [sar, w, 3]]],
                                            [
                                                'if',
                                                ['<', v, 0],
                                                [
                                                    'let',
                                                    [[mb, ptr, [alloca, 1]]],
                                                    [store, i8, mb, 0, [trunc, i8, 45]],
                                                    ['call-void', "rt_write_all", fd, ['ptr->i64', mb], 1],
                                                    ['set!', v, ['-', 0, v]]
                                                ]
                                            ],
                                            ['call-void', "rt_prof_write_u64", fd, v]
                                        ],
                                        [
                                            'if',
                                            ['==', w, 7],
                                            ['call-void', "rt_write_cstr", fd, [data, "rt_d_nil"]],
                                            [
                                                'if',
                                                ['==', tg, 3],
                                                ['call-void', "rt_write_cstr", fd, [data, "rt_d_t"]],
                                                [
                                                    'if',
                                                    ['==', tg, 2],
                                                    [
                                                        'if',
                                                        ['!=', raw_flag, 0],
                                                        [progn, ['call-void', "rt_write_cstr", fd, res], ['set!', nl, ['==', 0, 1]]],
                                                        ['call-void', "rt_cli_emit_qstr", fd, res]
                                                    ],
                                                    ['call-void', "rt_err_type"]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', nl, ['call-void', "rt_write_cstr", fd, [data, "rt_d_nl"]]]
                            ]
                        ]
                    ],
                    ['if', is_elf, ['sys-void', fchmod, fd, 493]],
                    ['if', ['!=', path, 0], ['sys-void', close, fd]]
                ]
            ]
        ]
    ].

%% Assembles the cli-routines Alien-S v2 routine bundle by appending its 10 decomposed parts.
xa_air_rt_w1s_cli_routines() ->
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
    ).

%% Expose the OS CSPRNG to scripts without relying on a device path or a subprocess.
xa_air_rt_w1s_entropy_routines() ->
    [
        [
            routine,
            "rt_b_sys_random_bytes",
            [[nv, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            [
                'let',
                [[n, i64, [call, "rt_val_to_raw_i64", nv]]],
                ['if', ['u>', n, 256], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                ['if', ['==', n, 0], [ret, [data, "rt_d_empty"]]],
                [
                    'let',
                    [[buf, i64, ['ptr->i64', [alloca, 256]]], [off, i64, 0]],
                    [
                        while,
                        ['<', off, n],
                        [
                            'let',
                            [[got, i64, [sys, getrandom, ['+', buf, off], ['-', n, off], 0]]],
                            ['if', ['==', got, -4], [continue]],
                            ['if', ['<=', got, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                            ['set!', off, ['+', off, got]]
                        ]
                    ],
                    [ret, [call, "rt_w1s_str_from_buf", buf, n]]
                ]
            ]
        ]
    ].

%% Public export concatenating all Wave 1 System Alien-S v2 routine groups for AIR runtime assembly.
xa_air_rt_w1s_routines() ->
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
    ).

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

