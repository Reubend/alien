% [Alien pure view (erlang) | 33 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w2s_concat_rev/2, xa_air_rt_w2s_concat/1, xa_air_rt_w2s_data/0, xa_air_rt_w2s_iso_codec_routines/0, xa_air_rt_w2s_iso_routines/0, xa_air_rt_w2s_jit_helpers/0, xa_air_rt_w2s_pool_routines/0, xa_air_rt_w2s_nursery_thp_routines/0, xa_air_rt_w2s_qs_prefault_routines/0, xa_air_rt_w2s_routines/0]).

%% Tail-recursively flattens reversed routine-group lists while preserving routine order.
xa_air_rt_w2s_concat_rev(RevLists, Acc) ->
    case (RevLists =:= nil orelse RevLists =:= []) of
        true -> Acc;
        false -> xa_air_rt_w2s_concat_rev(al_cdr(RevLists), xa_obj_wasm_bs(lists:reverse(al_car(RevLists)), Acc))
    end.

%% Concatenates a list of routine-form lists in order; each shard-local part aggregator uses it to splice
%% per-part `def-` helpers back into one bundle `equal` to the original single quoted list.
xa_air_rt_w2s_concat(Parts) ->
    xa_air_rt_w2s_concat_rev(lists:reverse(Parts), nil).

%% Public export returning Wave 2 Sandbox static (data ...) forms: fuel/mem/stack/capability traps,
%% isolated-sandbox diagnostics, worker exec flags, and ok/err result tags.
xa_air_rt_w2s_data() ->
    [
        [
            data,
            "rt_vdso_clock_clo",
            "raw",
            [32, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
        ],
        [data, "rt_d_vdso_clock_x64", "raw", "__vdso_clock_gettime"],
        [data, "rt_d_vdso_clock_a64", "raw", "__kernel_clock_gettime"],
        [data, "rt_d_w2s_ok", "string", "ok"],
        [data, "rt_d_w2s_err", "string", "err"],
        [data, "rt_d_w2s_jit_comp", "string", "xa-jit-compile"],
        [data, "rt_d_w2s_jit_dem", "string", "xa-jit-compile-demand"],
        [data, "rt_d_w2s_jit_sb", "string", "xa-jit-compile-sandbox"],
        [data, "rt_d_w2s_msg_sb_fuel", "string", "Sandbox fuel limit exceeded"],
        [data, "rt_d_w2s_msg_sb_mem", "string", "Sandbox memory limit exceeded"],
        [data, "rt_d_w2s_msg_sb_stack", "string", "Sandbox stack limit exceeded"],
        [data, "rt_d_w2s_msg_sb_cap", "string", "Capability violation"],
        [data, "rt_d_w2s_msg_sb_lim", "string", "Sandbox invalid limits"],
        [data, "rt_d_w2s_msg_sb_arity", "string", "xa-jit-sandbox expects 6 arguments"],
        [data, "rt_d_w2s_msg_sb_err", "string", "Sandbox runtime error"],
        [data, "rt_d_w2s_msg_sb_jitcall", "string", "xa-jit-call is not allowed inside a sandbox"],
        [
            data,
            "rt_d_w2s_msg_sb_nested",
            "string",
            "xa-jit-sandbox cannot be nested inside a sandbox or xa-try"
        ],
        [data, "rt_d_w2s_msg_sb_try", "string", "xa-try is not available inside a sandbox"],
        [data, "rt_d_w2s_msg_jit_oom", "string", "JIT compilation or mmap failed"],
        [data, "rt_d_w2s_msg_notfound", "string", "Function not found"],
        [
            data,
            "rt_d_w2s_msg_nojit",
            "string",
            "JIT compiler is not available in this binary (JIT needs the embedded compiler)"
        ],
        [data, "rt_d_w2s_msg_clo_jit", "string", "JIT function cannot return closure"],
        [data, "rt_d_w2s_msg_depth", "string", "Maximum recursion depth exceeded\n"],
        [data, "rt_d_w2s_iso_self_exe", "string", "/proc/self/exe"],
        [data, "rt_d_w2s_iso_worker_flag", "string", "--sandbox-worker"],
        [data, "rt_d_w2s_iso_notc_flag", "string", "--no-typecheck"],
        [data, "rt_d_w2s_iso_strict_flag", "string", "--strict-types"],
        [data, "rt_d_w2s_iso_dashdash", "string", "--"],
        [data, "rt_d_w2s_iso_f_call", "string", "--call"],
        [data, "rt_d_w2s_iso_f_args", "string", "--args"],
        [data, "rt_d_w2s_iso_f_arg", "string", "--arg"],
        [data, "rt_d_w2s_iso_f_intarg", "string", "--int-arg"],
        [data, "rt_d_w2s_iso_f_farg", "string", "--file-arg"],
        [data, "rt_d_w2s_iso_f_farg2", "string", "--file-arg2"],
        [data, "rt_d_w2s_iso_f_larg", "string", "--aln-file-arg"],
        [data, "rt_d_w2s_iso_f_lman", "string", "--aln-manifest"],
        [data, "rt_d_w2s_iso_f_out", "string", "--out"],
        [data, "rt_d_w2s_iso_f_oelf", "string", "--out-elf"],
        [data, "rt_d_w2s_iso_f_ohex", "string", "--out-elf-hex"],
        [data, "rt_d_w2s_iso_f_jit", "string", "--jit-aln"],
        [data, "rt_d_w2s_iso_f_gcsz", "string", "--gc-size"],
        [data, "rt_d_w2s_iso_f_gcth", "string", "--gc-thresh"],
        [data, "rt_d_w2s_iso_f_bench", "string", "--bench"],
        [data, "rt_d_w2s_iso_f_rinit", "string", "--repl-init"],
        [data, "rt_d_w2s_iso_f_rstep", "string", "--repl-step"],
        [data, "rt_d_w2s_iso_f_rrep", "string", "--repl-reply"],
        [data, "rt_d_w2s_iso_f_tsep", "string", "--turn-sep"],
        [data, "rt_d_w2s_iso_f_sfile", "string", "--script-file"],
        [data, "rt_d_w2s_iso_f_s", "string", "-s"],
        [data, "rt_d_w2s_iso_none", "string", "none"],
        [data, "rt_d_w2s_iso_arity", "string", "xa-jit-sandbox-isolated expects 6 or 7 arguments"],
        [data, "rt_d_w2s_iso_fn", "string", "Isolated sandbox invalid fn-name"],
        [data, "rt_d_w2s_iso_args", "string", "Isolated sandbox invalid args"],
        [data, "rt_d_w2s_iso_caps", "string", "Isolated sandbox requires caps=none"],
        [data, "rt_d_w2s_iso_limits", "string", "Isolated sandbox invalid limits"],
        [data, "rt_d_w2s_iso_enc", "string", "Isolated sandbox request encode failed"],
        [data, "rt_d_w2s_iso_pipe", "string", "Isolated sandbox pipe failed"],
        [data, "rt_d_w2s_iso_fork", "string", "Isolated sandbox fork failed"],
        [data, "rt_d_w2s_iso_timeout", "string", "Isolated sandbox timeout"],
        [data, "rt_d_w2s_iso_seccomp", "string", "Isolated sandbox seccomp violation"],
        [data, "rt_d_w2s_iso_xcpu", "string", "Isolated sandbox CPU limit exceeded"],
        [data, "rt_d_w2s_iso_segv", "string", "Isolated sandbox memory/stack fault"],
        [data, "rt_d_w2s_iso_term", "string", "Isolated sandbox terminated"],
        [data, "rt_d_w2s_iso_inv_rep", "string", "Isolated sandbox invalid reply"],
        [data, "rt_d_w2s_iso_mal_rep", "string", "Isolated sandbox malformed reply"],
        [data, "rt_d_w2s_iso_rep_big", "string", "Isolated sandbox reply too large"],
        [data, "rt_d_w2s_iso_forms", "string", "Isolated sandbox invalid forms"],
        [
            data,
            "rt_d_w2s_jit_cache",
            "bytes",
            [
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
    ].

%% Part 01 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_u8/u32/i64/bytes, count_hnode, enc_hnode.
% local
xa_air_rt_w2s_iso_codec_part_01() ->
    [
        [
            routine,
            "rt_w2s_iso_enc_u8",
            [[cur_ptr, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                ['if', ['u>=', p, e], [ret, -1]],
                [store, i8, ['i64->ptr', p], 0, [trunc, i8, b]],
                [store, i64, cp, 0, ['+', p, 1]],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_enc_u32",
            [[cur_ptr, i64], [v, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                ['if', ['u>', ['+', p, 4], e], [ret, -1]],
                [store, i32, ['i64->ptr', p], 0, [trunc, i32, v]],
                [store, i64, cp, 0, ['+', p, 4]],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_enc_i64",
            [[cur_ptr, i64], [v, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                ['if', ['u>', ['+', p, 8], e], [ret, -1]],
                [store, i64, ['i64->ptr', p], 0, v],
                [store, i64, cp, 0, ['+', p, 8]],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_enc_bytes",
            [[cur_ptr, i64], [src, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -1]],
            [
                'let*',
                [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                ['if', ['u>', n, ['-', e, p]], [ret, -1]],
                ['if', ['>', n, 0], [memcpy, ['i64->ptr', p], ['i64->ptr', src], n]],
                [store, i64, cp, 0, ['+', p, n]],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_count_hnode",
            [[hn, val], [d, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['>', d, 64], [ret, -1]],
            [
                'let*',
                [
                    [op, ptr, ['i64->ptr', ['-', ['val->i64', hn], 5]]],
                    [totb, i64, [shr, [load, i64, op, 0], 8]],
                    [nslots, i64, [shr, ['-', totb, 16], 3]],
                    [cnt, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, nslots],
                    [
                        'let*',
                        [[el, val, [loadx, val, op, i, 8, 16]], [ew, i64, ['val->i64', el]]],
                        [
                            'if',
                            ['==', ['and', ew, 7], 1],
                            ['set!', cnt, ['+', cnt, 1]],
                            [
                                'if',
                                ['==', ['and', ew, 7], 5],
                                [
                                    'let',
                                    [[sub, i64, [call, "rt_w2s_iso_count_hnode", el, ['+', d, 1]]]],
                                    ['if', ['<', sub, 0], [ret, -1]],
                                    ['set!', cnt, ['+', cnt, sub]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, cnt]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_enc_hnode",
            [[cur_ptr, i64], [hn, val], [d, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['>', d, 64], [ret, -1]],
            [
                'let*',
                [
                    [op, ptr, ['i64->ptr', ['-', ['val->i64', hn], 5]]],
                    [totb, i64, [shr, [load, i64, op, 0], 8]],
                    [nslots, i64, [shr, ['-', totb, 16], 3]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, nslots],
                    [
                        'let*',
                        [[el, val, [loadx, val, op, i, 8, 16]], [ew, i64, ['val->i64', el]]],
                        [
                            'if',
                            ['==', ['and', ew, 7], 1],
                            [
                                'let*',
                                [[pp, ptr, ['i64->ptr', ['-', ew, 1]]], [k, val, [load, val, pp, 8]], [v, val, [load, val, pp, 16]]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_val", cur_ptr, k, ['+', d, 1]], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_val", cur_ptr, v, ['+', d, 1]], 0], [ret, -1]]
                            ],
                            [
                                'if',
                                ['==', ['and', ew, 7], 5],
                                ['if', ['<', [call, "rt_w2s_iso_enc_hnode", cur_ptr, el, ['+', d, 1]], 0], [ret, -1]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 02 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_val, iso_encode_into.
% local
xa_air_rt_w2s_iso_codec_part_02() ->
    [
        [
            routine,
            "rt_w2s_iso_enc_val",
            [[cur_ptr, i64], [v, val], [d, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['>', d, 256], [ret, -1]],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', w, 7], [tailcall, "rt_w2s_iso_enc_u8", cur_ptr, 0]],
                [
                    'if',
                    ['==', tg, 0],
                    [
                        progn,
                        ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 1], 0], [ret, -1]],
                        [tailcall, "rt_w2s_iso_enc_i64", cur_ptr, [sar, w, 3]]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 2],
                    [
                        'let*',
                        [[so, i64, ['-', w, 2]], [slen, i64, [load, i64, ['i64->ptr', so], 8]]],
                        ['if', ['or', ['<', slen, 0], ['u>', slen, 4194304]], [ret, -1]],
                        ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 3], 0], [ret, -1]],
                        ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, slen], 0], [ret, -1]],
                        [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', so, 16], slen]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 3],
                    [
                        'let*',
                        [
                            [sv, val, [load, val, ['i64->ptr', ['-', w, 3]], 8]],
                            [so, i64, ['-', ['val->i64', sv], 2]],
                            [slen, i64, [load, i64, ['i64->ptr', so], 8]]
                        ],
                        ['if', ['or', ['<', slen, 0], ['u>', slen, 4096]], [ret, -1]],
                        ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 4], 0], [ret, -1]],
                        ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, slen], 0], [ret, -1]],
                        [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', so, 16], slen]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 6],
                    [
                        'let*',
                        [
                            [bo, i64, ['-', w, 6]],
                            [sign, i64, [load, i64, ['i64->ptr', bo], 8]],
                            [nl, i64, [load, i64, ['i64->ptr', bo], 16]]
                        ],
                        ['if', ['or', ['<=', nl, 0], ['u>', nl, 65536]], [ret, -1]],
                        ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 2], 0], [ret, -1]],
                        ['if', ['<', [call, "rt_w2s_iso_enc_i64", cur_ptr, sign], 0], [ret, -1]],
                        ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, nl], 0], [ret, -1]],
                        [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', bo, 24], [shl, nl, 2]]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 1],
                    [
                        'let',
                        [[cur, val, v], [n_el, i64, 0]],
                        [
                            while,
                            ['==', ['and', ['val->i64', cur], 7], 1],
                            ['set!', n_el, ['+', n_el, 1]],
                            ['if', ['>', n_el, 65536], [ret, -1]],
                            ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 5], 0], [ret, -1]],
                            [
                                'let',
                                [[hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_val", cur_ptr, hd, ['+', d, 1]], 0], [ret, -1]]
                            ],
                            ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                        ],
                        [tailcall, "rt_w2s_iso_enc_val", cur_ptr, cur, ['+', d, 1]]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let*',
                        [
                            [obj, i64, ['-', w, 5]],
                            [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                            [sub, i64, ['and', hdr, 248]]
                        ],
                        [
                            'if',
                            ['==', sub, 216],
                            [
                                progn,
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 11], 0], [ret, -1]],
                                [tailcall, "rt_w2s_iso_enc_i64", cur_ptr, [load, i64, ['i64->ptr', obj], 8]]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', sub, 120], ['==', sub, 152]],
                            [
                                'let*',
                                [
                                    [totb, i64, [shr, hdr, 8]],
                                    [nf, i64, [shr, ['-', totb, 16], 3]],
                                    [tcode, i64, ['if', ['==', sub, 120], 13, 14]],
                                    [tval, val, [load, val, ['i64->ptr', obj], 8]]
                                ],
                                ['if', ['or', ['<', nf, 0], ['u>', nf, 65536]], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, tcode], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, nf], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_val", cur_ptr, tval, ['+', d, 1]], 0], [ret, -1]],
                                [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', obj, 16], [shl, nf, 3]]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 104],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', obj], 8]], [i, i64, 0]],
                                ['if', ['or', ['<', n, 0], ['u>', n, 65536]], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 6], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, n], 0], [ret, -1]],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'let',
                                        [[el, val, [loadx, val, ['i64->ptr', obj], i, 8, 16]]],
                                        ['if', ['<', [call, "rt_w2s_iso_enc_val", cur_ptr, el, ['+', d, 1]], 0], [ret, -1]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                [ret, 0]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 168],
                            [
                                'let',
                                [[root, val, [load, val, ['i64->ptr', obj], 16]]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 7], 0], [ret, -1]],
                                ['if', ['==', ['val->i64', root], 7], [tailcall, "rt_w2s_iso_enc_u32", cur_ptr, 0]],
                                [
                                    'let',
                                    [[cnt, i64, [call, "rt_w2s_iso_count_hnode", root, 0]]],
                                    ['if', ['<', cnt, 0], [ret, -1]],
                                    ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, cnt], 0], [ret, -1]],
                                    [tailcall, "rt_w2s_iso_enc_hnode", cur_ptr, root, 0]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', sub, 136], ['==', sub, 56]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', obj], 8]], [tcode, i64, ['if', ['==', sub, 136], 12, 21]]],
                                ['if', ['or', ['<', n, 0], ['u>', n, 524288]], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, tcode], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, n], 0], [ret, -1]],
                                [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', obj, 16], [shl, n, 3]]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', sub, 88], ['==', sub, 184]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', obj], 8]], [tcode, i64, ['if', ['==', sub, 88], 16, 17]]],
                                ['if', ['or', ['<', n, 0], ['u>', n, 1048576]], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, tcode], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, n], 0], [ret, -1]],
                                [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', obj, 16], [shl, n, 2]]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 248],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', obj], 8]]],
                                ['if', ['or', ['<', n, 0], ['u>', n, 4194304]], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 18], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, n], 0], [ret, -1]],
                                [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', obj, 16], n]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 64],
                            [
                                'let',
                                [[bk, i64, [load, i64, ['i64->ptr', obj], 8]]],
                                ['if', ['==', bk, 7], [ret, -1]],
                                [
                                    'let',
                                    [
                                        [off, i64, [load, i64, ['i64->ptr', obj], 16]],
                                        [slen, i64, [load, i64, ['i64->ptr', obj], 24]],
                                        [bko, i64, ['-', bk, 2]]
                                    ],
                                    ['if', ['or', ['<', slen, 0], ['u>', slen, 4194304]], [ret, -1]],
                                    ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 22], 0], [ret, -1]],
                                    ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, slen], 0], [ret, -1]],
                                    [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', bko, 16, off], slen]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 200],
                            [
                                'let*',
                                [
                                    [bk, val, [load, val, ['i64->ptr', obj], 8]],
                                    [off, i64, [load, i64, ['i64->ptr', obj], 16]],
                                    [slen, i64, [load, i64, ['i64->ptr', obj], 24]],
                                    [bko, i64, ['-', ['val->i64', bk], 2]]
                                ],
                                ['if', ['or', ['<', slen, 0], ['u>', slen, 4194304]], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u8", cur_ptr, 3], 0], [ret, -1]],
                                ['if', ['<', [call, "rt_w2s_iso_enc_u32", cur_ptr, slen], 0], [ret, -1]],
                                [tailcall, "rt_w2s_iso_enc_bytes", cur_ptr, ['+', bko, 16, off], slen]
                            ]
                        ]
                    ]
                ],
                [ret, -1]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_encode_into",
            [[v, val], [buf, i64], [max_len, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cp, ptr, [alloca, 16]]],
                [store, i64, cp, 0, buf],
                [store, i64, cp, 8, ['+', buf, max_len]],
                ['if', ['<', [call, "rt_w2s_iso_enc_val", ['ptr->i64', cp], v, 0], 0], [ret, -1]],
                [ret, ['-', [load, i64, cp, 0], buf]]
            ]
        ]
    ].

%% Part 03 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_u8/u32/i64.
% local
xa_air_rt_w2s_iso_codec_part_03() ->
    [
        [
            routine,
            "rt_w2s_iso_dec_u8",
            [[cur_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                ['if', ['u>=', p, e], [progn, [store, i64, cp, 16, 0], [ret, 0]]],
                [
                    'let',
                    [[b, i64, [zext, i64, [load, i8, ['i64->ptr', p], 0]]]],
                    [store, i64, cp, 0, ['+', p, 1]],
                    [ret, b]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_dec_u32",
            [[cur_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                ['if', ['u>', ['+', p, 4], e], [progn, [store, i64, cp, 16, 0], [ret, 0]]],
                [
                    'let',
                    [[v, i64, [zext, i64, [load, i32, ['i64->ptr', p], 0]]]],
                    [store, i64, cp, 0, ['+', p, 4]],
                    [ret, v]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_dec_i64",
            [[cur_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                ['if', ['u>', ['+', p, 8], e], [progn, [store, i64, cp, 16, 0], [ret, 0]]],
                ['let', [[v, i64, [load, i64, ['i64->ptr', p], 0]]], [store, i64, cp, 0, ['+', p, 8]], [ret, v]]
            ]
        ]
    ].

%% First half of iso_dec_val's inner tag-dispatch body (tags 0, 1, 11, 13/14, 3, 4, 2);
%% returned as a quoted list of body expressions spliced via append so part-04 stays composable.
% local
xa_air_rt_w2s_iso_dec_val_tags_a() ->
    [
        ['if', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], [ret, [nil]]],
        ['if', ['==', tag, 0], [ret, [nil]]],
        [
            'if',
            ['==', tag, 1],
            [
                'let',
                [[x, i64, [call, "rt_w2s_iso_dec_i64", cur_ptr]]],
                ['if', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], [ret, [nil]]],
                [
                    'if',
                    ['!=', [sar, [shl, x, 3], 3], x],
                    [progn, [store, i64, ['i64->ptr', cur_ptr], 16, 0], [ret, [nil]]]
                ],
                [ret, ['i64->val', [shl, x, 3]]]
            ]
        ],
        [
            'if',
            ['==', tag, 11],
            [
                'let',
                [[bits, i64, [call, "rt_w2s_iso_dec_i64", cur_ptr]]],
                ['if', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], [ret, [nil]]],
                [
                    'let*',
                    [[p, i64, [call, "rt_alloc", 16]], [pp, ptr, ['i64->ptr', p]]],
                    [store, i64, pp, 0, 4312],
                    [store, i64, pp, 8, bits],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            'if',
            ['or', ['==', tag, 13], ['==', tag, 14]],
            [
                'let*',
                [[nf, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]], [sub, i64, ['if', ['==', tag, 13], 120, 152]]],
                [
                    'if',
                    ['or', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], ['u>', nf, 65536]],
                    [progn, [store, i64, ['i64->ptr', cur_ptr], 16, 0], [ret, [nil]]]
                ],
                [
                    'let',
                    [[tval, val, [call, "rt_w2s_iso_dec_val", cur_ptr, ['+', d, 1]]]],
                    [
                        'if',
                        ['or', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], ['!=', ['and', ['val->i64', tval], 7], 3]],
                        [progn, [store, i64, ['i64->ptr', cur_ptr], 16, 0], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', cur_ptr]],
                            [p, i64, [load, i64, cp, 0]],
                            [e, i64, [load, i64, cp, 8]],
                            [dbytes, i64, [shl, nf, 3]]
                        ],
                        [
                            'if',
                            ['or', ['u>', dbytes, ['-', e, p]], ['u>', dbytes, 4194304]],
                            [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                        ],
                        [store, i64, cp, 0, ['+', p, dbytes]],
                        [
                            'let*',
                            [[totb, i64, ['+', 16, dbytes]], [vp, i64, [call, "rt_alloc", totb]]],
                            [store, i64, ['i64->ptr', vp], 0, ['or', [shl, totb, 8], sub]],
                            [store, val, ['i64->ptr', vp], 8, tval],
                            ['if', ['>', dbytes, 0], [memcpy, ['i64->ptr', ['+', vp, 16]], ['i64->ptr', p], dbytes]],
                            [ret, ['i64->val', ['or', vp, 5]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['==', tag, 22],
            [
                'let*',
                [
                    [slen, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]],
                    [cp, ptr, ['i64->ptr', cur_ptr]],
                    [p, i64, [load, i64, cp, 0]],
                    [e, i64, [load, i64, cp, 8]]
                ],
                [
                    'if',
                    ['or', ['==', [load, i64, cp, 16], 0], ['u>', slen, ['-', e, p]], ['u>', slen, 4194304]],
                    [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                ],
                [store, i64, cp, 0, ['+', p, slen]],
                [
                    'let',
                    [[sv, val, [call, "rt_w2s_str_from_buf", p, slen]]],
                    [ret, [call, "rt_ext_bytes_from_str", sv]]
                ]
            ]
        ],
        [
            'if',
            ['==', tag, 3],
            [
                'let*',
                [
                    [slen, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]],
                    [cp, ptr, ['i64->ptr', cur_ptr]],
                    [p, i64, [load, i64, cp, 0]],
                    [e, i64, [load, i64, cp, 8]]
                ],
                [
                    'if',
                    ['or', ['==', [load, i64, cp, 16], 0], ['u>', slen, ['-', e, p]], ['u>', slen, 4194304]],
                    [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                ],
                [store, i64, cp, 0, ['+', p, slen]],
                [ret, [call, "rt_w2s_str_from_buf", p, slen]]
            ]
        ],
        [
            'if',
            ['==', tag, 4],
            [
                'let*',
                [
                    [slen, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]],
                    [cp, ptr, ['i64->ptr', cur_ptr]],
                    [p, i64, [load, i64, cp, 0]],
                    [e, i64, [load, i64, cp, 8]]
                ],
                [
                    'if',
                    ['or', ['==', [load, i64, cp, 16], 0], ['u>', slen, ['-', e, p]], ['u>', slen, 4096]],
                    [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                ],
                [
                    'let',
                    [[k, i64, 0]],
                    [
                        while,
                        ['<', k, slen],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, ['i64->ptr', p], k]], 0],
                            [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ]
                ],
                [store, i64, cp, 0, ['+', p, slen]],
                [ret, [call, "rt_intern_buf", p, slen]]
            ]
        ],
        [
            'if',
            ['==', tag, 2],
            [
                'let*',
                [
                    [sign, i64, [call, "rt_w2s_iso_dec_i64", cur_ptr]],
                    [nl, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]],
                    [cp, ptr, ['i64->ptr', cur_ptr]],
                    [p, i64, [load, i64, cp, 0]],
                    [e, i64, [load, i64, cp, 8]],
                    [nbytes, i64, [shl, nl, 2]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', [load, i64, cp, 16], 0],
                        ['and', ['!=', sign, 1], ['!=', sign, -1]],
                        ['<=', nl, 0],
                        ['u>', nl, 65536],
                        ['u>', nbytes, ['-', e, p]]
                    ],
                    [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                ],
                [
                    'if',
                    ['==', [zext, i64, [load, i32, ['i64->ptr', p], ['*', ['-', nl, 1], 4]]], 0],
                    [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                ],
                [store, i64, cp, 0, ['+', p, nbytes]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', 24, nbytes, 7], -8]],
                        [bp, i64, [call, "rt_alloc", totb]],
                        [bpp, ptr, ['i64->ptr', bp]]
                    ],
                    [store, i64, bpp, 0, ['or', [shl, totb, 8], 48]],
                    [store, i64, bpp, 8, sign],
                    [store, i64, bpp, 16, nl],
                    [store, i64, bpp, ['-', totb, 8], 0],
                    [memcpy, ['i64->ptr', ['+', bp, 24]], ['i64->ptr', p], nbytes],
                    [ret, [call, "rt_big_norm", ['i64->val', ['or', bp, 6]]]]
                ]
            ]
        ]
    ].

%% Second half of iso_dec_val's inner tag-dispatch body (tags 5, 6, 7, 12/21/16/17/18 plus
%% the terminal fallthrough that marks the cursor invalid and returns nil).
% local
xa_air_rt_w2s_iso_dec_val_tags_b() ->
    [
        [
            'if',
            ['==', tag, 5],
            [
                'let',
                [[rev, val, [nil]], [cnt, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    ['set!', cnt, ['+', cnt, 1]],
                    ['if', ['>', cnt, 65536], [progn, [store, i64, ['i64->ptr', cur_ptr], 16, 0], [ret, [nil]]]],
                    [
                        'let',
                        [[hd, val, [call, "rt_w2s_iso_dec_val", cur_ptr, ['+', d, 1]]]],
                        ['if', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], [ret, [nil]]],
                        ['set!', rev, [call, "rt_b_cons", hd, rev]]
                    ],
                    [
                        'let*',
                        [[cp, ptr, ['i64->ptr', cur_ptr]], [p, i64, [load, i64, cp, 0]], [e, i64, [load, i64, cp, 8]]],
                        ['if', ['u>=', p, e], [progn, [store, i64, cp, 16, 0], [ret, [nil]]]],
                        ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', p], 0]], 5], [break]],
                        [store, i64, cp, 0, ['+', p, 1]]
                    ]
                ],
                [
                    'let',
                    [[acc, val, [call, "rt_w2s_iso_dec_val", cur_ptr, ['+', d, 1]]]],
                    ['if', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], [ret, [nil]]],
                    [
                        while,
                        ['==', ['and', ['val->i64', rev], 7], 1],
                        [
                            'let',
                            [
                                [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', rev], 1]], 8]],
                                [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', rev], 1]], 16]]
                            ],
                            ['set!', rev, tl],
                            ['set!', acc, [call, "rt_b_cons", hd, acc]]
                        ]
                    ],
                    [ret, acc]
                ]
            ]
        ],
        [
            'if',
            ['==', tag, 6],
            [
                'let',
                [[n, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]]],
                [
                    'if',
                    ['or', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], ['u>', n, 65536]],
                    [progn, [store, i64, ['i64->ptr', cur_ptr], 16, 0], [ret, [nil]]]
                ],
                [
                    'let',
                    [[rev, val, [nil]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let',
                            [[el, val, [call, "rt_w2s_iso_dec_val", cur_ptr, ['+', d, 1]]]],
                            ['if', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], [ret, [nil]]],
                            ['set!', rev, [call, "rt_b_cons", el, rev]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'let*',
                        [
                            [totb, i64, ['+', 16, ['*', n, 8]]],
                            [vp, i64, [call, "rt_alloc", totb]],
                            [vpp, ptr, ['i64->ptr', vp]],
                            [k, i64, ['-', n, 1]]
                        ],
                        [store, i64, vpp, 0, ['or', [shl, totb, 8], 104]],
                        [store, i64, vpp, 8, n],
                        [
                            while,
                            ['>=', k, 0],
                            [
                                'let',
                                [
                                    [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', rev], 1]], 8]],
                                    [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', rev], 1]], 16]]
                                ],
                                ['set!', rev, tl],
                                [storex, val, vpp, k, 8, 16, hd]
                            ],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, ['i64->val', ['or', vp, 5]]]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['==', tag, 7],
            [
                'let',
                [[cnt, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]]],
                [
                    'if',
                    ['or', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], ['u>', cnt, 65536]],
                    [progn, [store, i64, ['i64->ptr', cur_ptr], 16, 0], [ret, [nil]]]
                ],
                [
                    'let',
                    [[m, val, ['call-rt', "rt_b_make_map"]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, cnt],
                        [
                            'let*',
                            [
                                [k, val, [call, "rt_w2s_iso_dec_val", cur_ptr, ['+', d, 1]]],
                                [v, val, [call, "rt_w2s_iso_dec_val", cur_ptr, ['+', d, 1]]]
                            ],
                            ['if', ['==', [load, i64, ['i64->ptr', cur_ptr], 16], 0], [ret, [nil]]],
                            ['set!', m, ['call-rt', "rt_b_map_put", m, k, v]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, m]
                ]
            ]
        ],
        [
            'if',
            ['or', ['==', tag, 12], ['==', tag, 21], ['==', tag, 16], ['==', tag, 17], ['==', tag, 18]],
            [
                'let*',
                [
                    [n, i64, [call, "rt_w2s_iso_dec_u32", cur_ptr]],
                    [
                        shift,
                        i64,
                        [
                            'if',
                            ['or', ['==', tag, 12], ['==', tag, 21]],
                            3,
                            ['if', ['or', ['==', tag, 16], ['==', tag, 17]], 2, 0]
                        ]
                    ],
                    [
                        sub,
                        i64,
                        [
                            'if',
                            ['==', tag, 12],
                            136,
                            ['if', ['==', tag, 21], 56, ['if', ['==', tag, 16], 88, ['if', ['==', tag, 17], 184, 248]]]
                        ]
                    ],
                    [nbytes, i64, [shl, n, shift]],
                    [cp, ptr, ['i64->ptr', cur_ptr]],
                    [p, i64, [load, i64, cp, 0]],
                    [e, i64, [load, i64, cp, 8]]
                ],
                [
                    'if',
                    ['or', ['==', [load, i64, cp, 16], 0], ['u>', nbytes, ['-', e, p]], ['u>', nbytes, 4194304]],
                    [progn, [store, i64, cp, 16, 0], [ret, [nil]]]
                ],
                [store, i64, cp, 0, ['+', p, nbytes]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', 16, nbytes, 7], -8]],
                        [vp, i64, [call, "rt_alloc", totb]],
                        [vpp, ptr, ['i64->ptr', vp]]
                    ],
                    [store, i64, vpp, 0, ['or', [shl, totb, 8], sub]],
                    [store, i64, vpp, 8, n],
                    ['if', ['>', totb, 16], [store, i64, vpp, ['-', totb, 8], 0]],
                    ['if', ['>', nbytes, 0], [memcpy, ['i64->ptr', ['+', vp, 16]], ['i64->ptr', p], nbytes]],
                    [ret, ['i64->val', ['or', vp, 5]]]
                ]
            ]
        ],
        [store, i64, ['i64->ptr', cur_ptr], 16, 0],
        [ret, [nil]]
    ].

%% Part 04 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_val.
%% Assembled via list/append so the inner tag-dispatch body splits across two helpers while the
%% emitted (routine ...) s-expression stays byte-identical to the pre-split form.
% local
xa_air_rt_w2s_iso_codec_part_04() ->
    [
        [
            routine,
            "rt_w2s_iso_dec_val",
            [[cur_ptr, i64], [d, i64]],
            '->',
            [val],
            [
                'let',
                [[cp0, ptr, ['i64->ptr', cur_ptr]]],
                ['if', ['==', [load, i64, cp0, 16], 0], [ret, [nil]]],
                ['if', ['>', d, 256], [progn, [store, i64, cp0, 16, 0], [ret, [nil]]]],
                append(
                    ['let', [[tag, i64, [call, "rt_w2s_iso_dec_u8", cur_ptr]]]],
                    xa_air_rt_w2s_iso_dec_val_tags_a(),
                    xa_air_rt_w2s_iso_dec_val_tags_b()
                )
            ]
        ]
    ].

%% Part 05 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_decode_from.
% local
xa_air_rt_w2s_iso_codec_part_05() ->
    [
        [
            routine,
            "rt_w2s_iso_decode_from",
            [[buf, i64], [nbytes, i64], [ok_out, i64]],
            '->',
            [val],
            [
                'let*',
                [[cp, ptr, [alloca, 24]], [cp_i, i64, ['ptr->i64', cp]]],
                [store, i64, cp, 0, buf],
                [store, i64, cp, 8, ['+', buf, nbytes]],
                [store, i64, cp, 16, 1],
                [
                    'let*',
                    [
                        [v, val, [call, "rt_w2s_iso_dec_val", cp_i, 0]],
                        [ok, i64, [load, i64, ['i64->ptr', cp_i], 16]],
                        [endp, i64, [load, i64, ['i64->ptr', cp_i], 0]]
                    ],
                    [
                        'if',
                        ['or', ['==', ok, 0], ['!=', endp, ['+', buf, nbytes]]],
                        [progn, [store, i64, ['i64->ptr', ok_out], 0, 0], [ret, [nil]]]
                    ],
                    [store, i64, ['i64->ptr', ok_out], 0, 1],
                    [ret, v]
                ]
            ]
        ]
    ].

%% Returns Wave 2 Sandbox self-contained bounded wire codec: encoders and decoders for
%% the isolated-sandbox IPC request/reply protocol.
xa_air_rt_w2s_iso_codec_routines() ->
    xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_iso_codec_part_01(),
            xa_air_rt_w2s_iso_codec_part_02(),
            xa_air_rt_w2s_iso_codec_part_03(),
            xa_air_rt_w2s_iso_codec_part_04(),
            xa_air_rt_w2s_iso_codec_part_05()
        ]
    ).

%% Part 01 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: emit_bpf_ins, build_seccomp_bpf.
% local
xa_air_rt_w2s_iso_part_01() ->
    [
        [
            routine,
            "rt_w2s_emit_bpf_ins",
            [[buf_i64, i64], [idx, i64], [code, i64], [jt, i64], [jf, i64], [k, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', ['+', buf_i64, ['*', idx, 8]]]]],
                [store, i16, p, 0, [trunc, i16, code]],
                [store, i8, p, 2, [trunc, i8, jt]],
                [store, i8, p, 3, [trunc, i8, jf]],
                [store, i32, p, 4, [trunc, i32, k]]
            ]
        ],
        [
            routine,
            "rt_build_seccomp_bpf",
            [[buf, ptr], [is_a64, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [bi, i64, ['ptr->i64', buf]],
                    [a64, b1, ['!=', is_a64, 0]],
                    [arch_c, i64, ['if', a64, 3221225655, 3221225534]],
                    [nr_rd, i64, ['if', a64, 63, 0]],
                    [nr_wr, i64, ['if', a64, 64, 1]],
                    [nr_mp, i64, ['if', a64, 222, 9]],
                    [nr_pr, i64, ['if', a64, 226, 10]],
                    [nr_mu, i64, ['if', a64, 215, 11]],
                    [nr_ex, i64, ['if', a64, 93, 60]],
                    [nr_eg, i64, ['if', a64, 94, 231]]
                ],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 0, 32, 0, 0, 4],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 1, 21, 0, 32, arch_c],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 2, 32, 0, 0, 0],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 3, 21, 6, 0, nr_rd],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 4, 21, 9, 0, nr_wr],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 5, 21, 12, 0, nr_mp],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 6, 21, 21, 0, nr_pr],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 7, 21, 25, 0, nr_mu],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 8, 21, 24, 0, nr_ex],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 9, 21, 23, 24, nr_eg],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 10, 32, 0, 0, 20],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 11, 21, 0, 22, 0],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 12, 32, 0, 0, 16],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 13, 21, 19, 20, 0],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 14, 32, 0, 0, 20],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 15, 21, 0, 18, 0],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 16, 32, 0, 0, 16],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 17, 21, 15, 16, 1],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 18, 32, 0, 0, 36],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 19, 21, 0, 14, 0],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 20, 32, 0, 0, 32],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 21, 69, 12, 0, 4],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 22, 32, 0, 0, 40],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 23, 69, 0, 10, 32],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 24, 32, 0, 0, 52],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 25, 21, 0, 8, 4294967295],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 26, 32, 0, 0, 48],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 27, 21, 5, 6, 4294967295],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 28, 32, 0, 0, 36],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 29, 21, 0, 4, 0],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 30, 32, 0, 0, 32],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 31, 69, 0, 1, 2],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 32, 69, 1, 0, 4],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 33, 6, 0, 0, 2147418112],
                ['call-void', "rt_w2s_emit_bpf_ins", bi, 34, 6, 0, 0, 2147483648],
                [ret, 35]
            ]
        ]
    ].

%% Part 02 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_mk_pair/mk_err/now_ms, iso_write_timed, iso_read_timed.
% local
xa_air_rt_w2s_iso_part_02() ->
    [
        [
            routine,
            "rt_w2s_iso_mk_pair",
            [[tag, val], [payload, val]],
            '->',
            [val],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", 32]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 8296],
                [store, i64, pp, 8, 2],
                [store, val, pp, 16, tag],
                [store, val, pp, 24, payload],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_mk_err",
            [[msg, val]],
            '->',
            [val],
            [
                'let',
                [[esym, val, [call, "rt_intern_buf", ['+', ['-', ['val->i64', [data, "rt_d_w2s_err"]], 2], 16], 3]]],
                [tailcall, "rt_w2s_iso_mk_pair", esym, msg]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_now_ms",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[ts, ptr, [alloca, 16]], [rc, i64, [sys, clock_gettime, 1, ['ptr->i64', ts]]]],
                ['if', ['<', rc, 0], [ret, 0]],
                [ret, ['+', ['*', [load, i64, ts, 0], 1000], [sdiv, [load, i64, ts, 8], 1000000]]]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_write_timed",
            [[fd, i64], [buf_in, i64], [n_in, i64], [deadline_ms, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [buf, i64, buf_in],
                    ['rem', i64, n_in],
                    [pfd, i64, ['ptr->i64', [alloca, 8]]],
                    [ts, i64, ['ptr->i64', [alloca, 16]]]
                ],
                [
                    while,
                    ['>', 'rem', 0],
                    [
                        'let',
                        [[left_ms, i64, ['-', deadline_ms, [call, "rt_w2s_iso_now_ms"]]]],
                        ['if', ['<=', left_ms, 0], [ret, -2]],
                        [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, fd]],
                        [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, 4]],
                        [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
                        [store, i64, ['i64->ptr', ts], 0, [sdiv, left_ms, 1000]],
                        [store, i64, ['i64->ptr', ts], 8, ['*', [srem, left_ms, 1000], 1000000]],
                        [
                            'let',
                            [[prc, i64, [sys, ppoll, pfd, 1, ts, 0, 8]]],
                            ['if', ['==', prc, -4], [continue]],
                            ['if', ['==', prc, 0], [ret, -2]],
                            ['if', ['<', prc, 0], [ret, -1]],
                            [
                                'let',
                                [[rev, i64, ['and', [zext, i64, [load, i16, ['i64->ptr', pfd], 6]], 65535]]],
                                ['if', ['!=', ['and', rev, 56], 0], [ret, -1]],
                                ['if', ['==', ['and', rev, 4], 0], [continue]]
                            ],
                            [
                                'let*',
                                [[chunk, i64, ['if', ['>', 'rem', 4096], 4096, 'rem']], [wrc, i64, [sys, write, fd, buf, chunk]]],
                                ['if', ['or', ['==', wrc, -4], ['==', wrc, -11]], [continue]],
                                ['if', ['<=', wrc, 0], [ret, -1]],
                                ['set!', buf, ['+', buf, wrc]],
                                ['set!', 'rem', ['-', 'rem', wrc]]
                            ]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_read_timed",
            [[fd, i64], [buf_in, i64], [n_in, i64], [deadline_ms, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [buf, i64, buf_in],
                    ['rem', i64, n_in],
                    [pfd, i64, ['ptr->i64', [alloca, 8]]],
                    [ts, i64, ['ptr->i64', [alloca, 16]]]
                ],
                [
                    while,
                    ['>', 'rem', 0],
                    [
                        'let',
                        [[left_ms, i64, ['-', deadline_ms, [call, "rt_w2s_iso_now_ms"]]]],
                        ['if', ['<=', left_ms, 0], [ret, -2]],
                        [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, fd]],
                        [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, 1]],
                        [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
                        [store, i64, ['i64->ptr', ts], 0, [sdiv, left_ms, 1000]],
                        [store, i64, ['i64->ptr', ts], 8, ['*', [srem, left_ms, 1000], 1000000]],
                        [
                            'let',
                            [[prc, i64, [sys, ppoll, pfd, 1, ts, 0, 8]]],
                            ['if', ['==', prc, -4], [continue]],
                            ['if', ['==', prc, 0], [ret, -2]],
                            ['if', ['<', prc, 0], [ret, -1]],
                            [
                                'let',
                                [[rev, i64, ['and', [zext, i64, [load, i16, ['i64->ptr', pfd], 6]], 65535]]],
                                ['if', ['==', ['and', rev, 1], 0], [ret, -1]]
                            ],
                            [
                                'let',
                                [[rrc, i64, [sys, read, fd, buf, 'rem']]],
                                ['if', ['or', ['==', rrc, -4], ['==', rrc, -11]], [continue]],
                                ['if', ['<=', rrc, 0], [ret, -1]],
                                ['set!', buf, ['+', buf, rrc]],
                                ['set!', 'rem', ['-', 'rem', rrc]]
                            ]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 03 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_read_exact .. iso_dup3_retry.
% local
xa_air_rt_w2s_iso_part_03() ->
    [
        [
            routine,
            "rt_w2s_iso_read_exact",
            [[fd, i64], [buf_in, i64], [n_in, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[buf, i64, buf_in], ['rem', i64, n_in]],
                [
                    while,
                    ['>', 'rem', 0],
                    [
                        'let',
                        [[rc, i64, [sys, read, fd, buf, 'rem']]],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['<=', rc, 0], [ret, 0]],
                        ['set!', buf, ['+', buf, rc]],
                        ['set!', 'rem', ['-', 'rem', rc]]
                    ]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_write_all_chk",
            [[fd, i64], [buf_in, i64], [n_in, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[buf, i64, buf_in], ['rem', i64, n_in]],
                [
                    while,
                    ['>', 'rem', 0],
                    [
                        'let',
                        [[rc, i64, [sys, write, fd, buf, 'rem']]],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['<=', rc, 0], [ret, -1]],
                        ['set!', buf, ['+', buf, rc]],
                        ['set!', 'rem', ['-', 'rem', rc]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_wait_reap",
            [[pid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wst, i64, ['ptr->i64', [alloca, 8]]]],
                [store, i64, ['i64->ptr', wst], 0, 0],
                [while, ['==', [sys, wait4, pid, wst, 0, 0], -4], ['set!', pid, pid]],
                [ret, [zext, i64, [load, i32, ['i64->ptr', wst], 0]]]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_reap_err",
            [[pid, i64]],
            '->',
            [val],
            [
                'let',
                [
                    [wst, i64, ['ptr->i64', [alloca, 8]]],
                    [ts, i64, ['ptr->i64', [alloca, 16]]],
                    [tries, i64, 10],
                    [status, i64, 0],
                    [got, i64, 0]
                ],
                [
                    while,
                    ['>', tries, 0],
                    [store, i64, ['i64->ptr', wst], 0, 0],
                    [
                        'let',
                        [[wrc, i64, [sys, wait4, pid, wst, 1, 0]]],
                        ['if', ['==', wrc, -4], [continue]],
                        [
                            'if',
                            ['>', wrc, 0],
                            [progn, ['set!', status, [zext, i64, [load, i32, ['i64->ptr', wst], 0]]], ['set!', got, 1], [break]]
                        ],
                        ['if', ['<', wrc, 0], [progn, ['set!', got, 1], [break]]]
                    ],
                    ['set!', tries, ['-', tries, 1]],
                    [
                        'if',
                        ['>', tries, 0],
                        [
                            progn,
                            [store, i64, ['i64->ptr', ts], 0, 0],
                            [store, i64, ['i64->ptr', ts], 8, 5000000],
                            ['sys-void', nanosleep, ts, 0]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', got, 0],
                    [progn, ['sys-void', kill, pid, 9], ['set!', status, [call, "rt_w2s_iso_wait_reap", pid]]]
                ],
                [
                    'let',
                    [[sig, i64, ['and', status, 127]]],
                    ['if', ['==', sig, 31], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_seccomp"]]],
                    ['if', ['==', sig, 24], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_xcpu"]]],
                    ['if', ['==', sig, 11], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_segv"]]],
                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_term"]]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_move_fd_ge2",
            [[fd_in, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['>=', fd_in, 2], [ret, fd_in]],
            ['let', [[nfd, i64, [sys, fcntl, fd_in, 0, 3]]], [ret, nfd]]
        ],
        [
            routine,
            "rt_w2s_iso_dup3_retry",
            [[oldfd, i64], [newfd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', oldfd, newfd], [ret, 0]],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[rc, i64, [sys, dup3, oldfd, newfd, 0]]],
                    ['if', ['==', rc, -4], [continue]],
                    ['if', ['<', rc, 0], [ret, -1]],
                    [ret, 0]
                ]
            ],
            [ret, -1]
        ]
    ].

%% Dead indexer anchor so sync-doc-links can resolve the `xa-jit-sandbox-isolated` builtin
%% (`rt_b_xa_jit_sandbox_isolated`) back to this split routine assembled by xa-air-rt-w2s-iso-part-04 below.
% local
xa_air_rt_w2s_iso_jit_sb_anchor() ->
    [[routine, "rt_b_xa_jit_sandbox_isolated", [[argc, i64], [argv, ptr]], '->', [val]]].

%% Child-process branch of rt_b_xa_jit_sandbox_isolated as a single quoted (if (== pid 0) ...)
%% sexp spliced into part-04. Keeps the exec argv/env setup logic in one place.
% local
xa_air_rt_w2s_iso_jit_sb_child() ->
    [
        'if',
        ['==', pid, 0],
        [
            'let',
            [
                [fd_in, i64, [call, "rt_w2s_iso_move_fd_ge2", p0_rd]],
                [fd_out, i64, [call, "rt_w2s_iso_move_fd_ge2", p1_wr]]
            ],
            [
                'if',
                [
                    'or',
                    ['<', fd_in, 0],
                    ['<', fd_out, 0],
                    ['<', [call, "rt_w2s_iso_dup3_retry", fd_in, 0], 0],
                    ['<', [call, "rt_w2s_iso_dup3_retry", fd_out, 1], 0]
                ],
                ['sys-void', exit_group, 127]
            ],
            ['sys-void', close, 2],
            ['if', ['>', fd_in, 2], ['sys-void', close, fd_in]],
            ['if', ['>', fd_out, 2], ['sys-void', close, fd_out]],
            [
                'if',
                ['<', [sys, close_range, 3, 4294967295, 0], 0],
                [
                    'let',
                    [[cfd, i64, 3]],
                    [while, ['<=', cfd, 1024], ['sys-void', close, cfd], ['set!', cfd, ['+', cfd, 1]]]
                ]
            ],
            [
                'let',
                [
                    [av_exec, ptr, [alloca, 40]],
                    [ev_exec, ptr, [alloca, 8]],
                    [notc, i64, 0],
                    [argc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argc"]], 0]],
                    [argv_base, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0]],
                    [ai, i64, 1]
                ],
                [
                    while,
                    ['<', ai, argc],
                    [
                        'let',
                        [[ap, i64, [load, i64, ['i64->ptr', ['+', argv_base, [shl, ai, 3]]], 0]]],
                        ['if', ['==', ap, 0], [break]],
                        [
                            'if',
                            [
                                '!=',
                                [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_dashdash"]], 2], 16]],
                                0
                            ],
                            [break]
                        ],
                        [
                            'if',
                            [
                                '!=',
                                [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_notc_flag"]], 2], 16]],
                                0
                            ],
                            [progn, ['set!', notc, ['or', notc, 1]], ['set!', ai, ['+', ai, 1]], [continue]]
                        ],
                        [
                            'if',
                            [
                                '!=',
                                [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_strict_flag"]], 2], 16]],
                                0
                            ],
                            [progn, ['set!', notc, ['or', notc, 2]], ['set!', ai, ['+', ai, 1]], [continue]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_call"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_args"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_arg"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_intarg"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_farg"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_farg2"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_larg"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_lman"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_out"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_oelf"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_ohex"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_jit"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_gcsz"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_gcth"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_bench"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_rinit"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_rstep"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_rrep"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_tsep"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_sfile"]], 2], 16]],
                                    0
                                ],
                                [
                                    '!=',
                                    [call, "rt_w2s_cstr_eq", ap, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_f_s"]], 2], 16]],
                                    0
                                ]
                            ],
                            ['set!', ai, ['+', ai, 2]],
                            ['set!', ai, ['+', ai, 1]]
                        ]
                    ]
                ],
                [store, i64, av_exec, 0, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_self_exe"]], 2], 16]],
                [store, i64, av_exec, 8, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_worker_flag"]], 2], 16]],
                [
                    'if',
                    ['==', notc, 3],
                    [
                        progn,
                        [store, i64, av_exec, 16, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_notc_flag"]], 2], 16]],
                        [store, i64, av_exec, 24, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_strict_flag"]], 2], 16]],
                        [store, i64, av_exec, 32, 0]
                    ],
                    [
                        'if',
                        ['==', notc, 1],
                        [
                            progn,
                            [store, i64, av_exec, 16, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_notc_flag"]], 2], 16]],
                            [store, i64, av_exec, 24, 0]
                        ],
                        [
                            'if',
                            ['==', notc, 2],
                            [
                                progn,
                                [store, i64, av_exec, 16, ['+', ['-', ['val->i64', [data, "rt_d_w2s_iso_strict_flag"]], 2], 16]],
                                [store, i64, av_exec, 24, 0]
                            ],
                            [store, i64, av_exec, 16, 0]
                        ]
                    ]
                ],
                [store, i64, ev_exec, 0, 0],
                ['sys-void', execve, [load, i64, av_exec, 0], ['ptr->i64', av_exec], ['ptr->i64', ev_exec]],
                ['sys-void', exit_group, 127]
            ]
        ]
    ].

%% First three body expressions of the parent coordinator's (let ((deadline ...)) ...) block:
%% write encoded request length + payload, then read the 4-byte reply length prefix.
% local
xa_air_rt_w2s_iso_jit_sb_parent_io() ->
    [
        [store, i32, ['i64->ptr', ['+', ipc_buf, 20]], 0, [trunc, i32, enc_len]],
        [
            'let',
            [[wrc, i64, [call, "rt_w2s_iso_write_timed", p0_wr, ['+', ipc_buf, 20], ['+', enc_len, 4], deadline]]],
            ['sys-void', close, p0_wr],
            [
                'if',
                ['==', wrc, -2],
                [
                    progn,
                    ['sys-void', close, p1_rd],
                    ['sys-void', kill, pid, 9],
                    ['call-void', "rt_w2s_iso_wait_reap", pid],
                    ['sys-void', munmap, ipc_buf, 4198400],
                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_timeout"]]
                ]
            ],
            [
                'if',
                ['<', wrc, 0],
                [
                    progn,
                    ['sys-void', close, p1_rd],
                    ['sys-void', munmap, ipc_buf, 4198400],
                    [tailcall, "rt_w2s_iso_reap_err", pid]
                ]
            ]
        ],
        [
            'let',
            [[rrc, i64, [call, "rt_w2s_iso_read_timed", p1_rd, ['+', ipc_buf, 20], 4, deadline]]],
            [
                'if',
                ['==', rrc, -2],
                [
                    progn,
                    ['sys-void', close, p1_rd],
                    ['sys-void', kill, pid, 9],
                    ['call-void', "rt_w2s_iso_wait_reap", pid],
                    ['sys-void', munmap, ipc_buf, 4198400],
                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_timeout"]]
                ]
            ],
            [
                'if',
                ['<', rrc, 0],
                [
                    progn,
                    ['sys-void', close, p1_rd],
                    ['sys-void', munmap, ipc_buf, 4198400],
                    [tailcall, "rt_w2s_iso_reap_err", pid]
                ]
            ]
        ]
    ].

%% Fourth (final) body expression of the parent coordinator's (let ((deadline ...)) ...) block:
%% read reply payload, validate the wire packet, decode, and classify ok/err tag.
% local
xa_air_rt_w2s_iso_jit_sb_parent_decode() ->
    [
        'let',
        [
            [rep_len, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', ipc_buf, 20]], 0]]],
            [rep_cap, i64, ['if', ['<', mb, 4096], 4096, ['if', ['>', mb, 4194304], 4194304, mb]]]
        ],
        [
            'if',
            ['or', ['<', rep_len, 1], ['u>', rep_len, rep_cap]],
            [
                progn,
                ['sys-void', close, p1_rd],
                ['sys-void', kill, pid, 9],
                ['call-void', "rt_w2s_iso_wait_reap", pid],
                ['sys-void', munmap, ipc_buf, 4198400],
                [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_inv_rep"]]
            ]
        ],
        [
            'let',
            [[rrc2, i64, [call, "rt_w2s_iso_read_timed", p1_rd, ['+', ipc_buf, 24], rep_len, deadline]]],
            ['sys-void', close, p1_rd],
            [
                'if',
                ['==', rrc2, -2],
                [
                    progn,
                    ['sys-void', kill, pid, 9],
                    ['call-void', "rt_w2s_iso_wait_reap", pid],
                    ['sys-void', munmap, ipc_buf, 4198400],
                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_timeout"]]
                ]
            ],
            [
                'if',
                ['<', rrc2, 0],
                [progn, ['sys-void', munmap, ipc_buf, 4198400], [tailcall, "rt_w2s_iso_reap_err", pid]]
            ]
        ],
        ['sys-void', kill, pid, 9],
        ['call-void', "rt_w2s_iso_wait_reap", pid],
        [
            'let*',
            [
                [bgt, ptr, [alloca, 24]],
                [nb0, i64, [shr, mb, 3]],
                [nb1, i64, ['if', ['<', nb0, 512], 512, ['if', ['>', nb0, 262144], 262144, nb0]]],
                [mb0, i64, [shr, mb, 8]],
                [mb1, i64, ['if', ['<', mb0, 64], 64, ['if', ['>', mb0, 65536], 65536, mb0]]],
                [rbuf, i64, ['+', ipc_buf, 24]],
                [rend, i64, ['+', rbuf, rep_len]]
            ],
            [store, i64, bgt, 0, 1024],
            [store, i64, bgt, 8, nb1],
            [store, i64, bgt, 16, mb1],
            [
                'if',
                ['!=', [call, "rt_w2p_validate_wire", rbuf, rend, 0, ['ptr->i64', bgt]], rend],
                [
                    progn,
                    ['sys-void', munmap, ipc_buf, 4198400],
                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_inv_rep"]]
                ]
            ]
        ],
        [
            'let*',
            [[tc, i64, ['tc-load', base]], [ok_i, i64, ['ptr->i64', [alloca, 8]]]],
            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, ipc_buf],
            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 4198400],
            [
                'let',
                [
                    [rep, val, [call, "rt_w2s_iso_decode_from", ['+', ipc_buf, 24], rep_len, ok_i]],
                    [ok, i64, [load, i64, ['i64->ptr', ok_i], 0]]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                ['sys-void', munmap, ipc_buf, 4198400],
                ['if', ['==', ok, 0], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_inv_rep"]]],
                [
                    'let',
                    [[rw, i64, ['val->i64', rep]]],
                    ['if', ['!=', ['and', rw, 7], 5], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_mal_rep"]]],
                    [
                        'let',
                        [[rp, ptr, ['i64->ptr', ['-', rw, 5]]]],
                        [
                            'if',
                            ['or', ['!=', ['and', [load, i64, rp, 0], 248], 104], ['!=', [load, i64, rp, 8], 2]],
                            [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_mal_rep"]]
                        ],
                        [
                            'let*',
                            [
                                [tag_v, val, [load, val, rp, 16]],
                                [ok_sym, val, [call, "rt_intern_buf", ['+', ['-', ['val->i64', [data, "rt_d_w2s_ok"]], 2], 16], 2]]
                            ],
                            ['if', ['==', ['val->i64', tag_v], ['val->i64', ok_sym]], [ret, rep]],
                            [
                                'let*',
                                [
                                    [rp2, ptr, ['i64->ptr', ['-', ['val->i64', rep], 5]]],
                                    [tag2, val, [load, val, rp2, 16]],
                                    [
                                        err_sym,
                                        val,
                                        [call, "rt_intern_buf", ['+', ['-', ['val->i64', [data, "rt_d_w2s_err"]], 2], 16], 3]
                                    ]
                                ],
                                ['if', ['==', ['val->i64', tag2], ['val->i64', err_sym]], [ret, rep]]
                            ],
                            [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_mal_rep"]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Parent coordinator block (let ((deadline ...)) ...) assembled from the I/O prelude and
%% the reply decode tail. Byte-identical to the pre-split single-let form.
% local
xa_air_rt_w2s_iso_jit_sb_parent() ->
    append(
        ['let', [[deadline, i64, ['+', [call, "rt_w2s_iso_now_ms"], tmo_ms]]]],
        xa_air_rt_w2s_iso_jit_sb_parent_io(),
        [xa_air_rt_w2s_iso_jit_sb_parent_decode()]
    ).

%% Part 04 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_b_xa_jit_sandbox_isolated.
%% Assembled via list/cons/append over 4 same-shard helpers (child branch, parent I/O prelude, parent
%% decode tail, and the parent (let ((deadline ...)) ...) wrapper); the emitted (routine ...) s-expression
%% is byte-identical to the pre-split form so wire/seccomp semantics and syscall numbers are preserved.
% local
xa_air_rt_w2s_iso_part_04() ->
    [
        [
            routine,
            "rt_b_xa_jit_sandbox_isolated",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [
                'let',
                [[sb, i64, ['tc-load', sandbox]]],
                ['if', ['or', ['==', sb, 2], ['==', sb, 1]], [progn, ['call-void', "rt_sb_cap_err"], [ret, [nil]]]]
            ],
            [
                'if',
                ['and', ['!=', argc, 6], ['!=', argc, 7]],
                [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_arity"]]
            ],
            [
                'let*',
                [
                    [av, i64, ['ptr->i64', argv]],
                    [forms, val, [loadx, val, ['i64->ptr', av], 0, 8, 0]],
                    [fn_name, val, [loadx, val, ['i64->ptr', av], 1, 8, 0]],
                    [fn_args, val, [loadx, val, ['i64->ptr', av], 2, 8, 0]],
                    [caps, val, [loadx, val, ['i64->ptr', av], 3, 8, 0]],
                    [mem_v, val, [loadx, val, ['i64->ptr', av], 4, 8, 0]],
                    [steps_v, val, [loadx, val, ['i64->ptr', av], 5, 8, 0]]
                ],
                [
                    'let*',
                    [[fw, i64, ['val->i64', forms]], [ftg, i64, ['and', fw, 7]]],
                    [
                        'if',
                        ['and', ['!=', fw, 7], ['!=', ftg, 1]],
                        [
                            'if',
                            ['or', ['!=', ftg, 2], ['u>', [load, i64, ['i64->ptr', ['-', fw, 2]], 8], 1048576]],
                            [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_forms"]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[fnw, i64, ['val->i64', fn_name]]],
                    ['if', ['!=', ['and', fnw, 7], 2], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_fn"]]],
                    [
                        'let*',
                        [[fno, i64, ['-', fnw, 2]], [fnlen, i64, [load, i64, ['i64->ptr', fno], 8]], [i, i64, 0]],
                        [
                            'if',
                            ['or', ['<', fnlen, 1], ['>', fnlen, 255]],
                            [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_fn"]]
                        ],
                        [
                            while,
                            ['<', i, fnlen],
                            [
                                'if',
                                ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', fno, 16]], i]], 0],
                                [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_fn"]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[aw, i64, ['val->i64', fn_args]]],
                    [
                        'if',
                        ['and', ['!=', aw, 7], ['!=', ['and', aw, 7], 1]],
                        [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_args"]]
                    ]
                ],
                [
                    'let',
                    [[cw, i64, ['val->i64', caps]]],
                    [
                        'if',
                        ['!=', cw, 7],
                        [
                            progn,
                            ['if', ['!=', ['and', cw, 7], 2], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_caps"]]],
                            [
                                'let',
                                [[co, ptr, ['i64->ptr', ['-', cw, 2]]]],
                                [
                                    'if',
                                    ['or', ['!=', [load, i64, co, 8], 4], ['!=', [zext, i64, [load, i32, co, 16]], 1701736302]],
                                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_caps"]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[mw, i64, ['val->i64', mem_v]], [sw, i64, ['val->i64', steps_v]]],
                    [
                        'if',
                        ['or', ['!=', ['and', mw, 7], 0], ['!=', ['and', sw, 7], 0]],
                        [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_limits"]]
                    ],
                    [
                        'let',
                        [[mb, i64, [sar, mw, 3]], [ms, i64, [sar, sw, 3]], [tmo_ms, i64, 5000]],
                        [
                            'if',
                            ['or', ['<', mb, 1], ['>', mb, 67108864], ['<', ms, 1], ['>', ms, 1000000000]],
                            [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_limits"]]
                        ],
                        [
                            'if',
                            ['==', argc, 7],
                            [
                                'let',
                                [[tw, i64, ['val->i64', [loadx, val, ['i64->ptr', av], 6, 8, 0]]]],
                                ['if', ['!=', ['and', tw, 7], 0], [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_limits"]]],
                                ['set!', tmo_ms, [sar, tw, 3]],
                                [
                                    'if',
                                    ['or', ['<', tmo_ms, 1], ['>', tmo_ms, 60000]],
                                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_limits"]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[req_p, i64, [call, "rt_alloc", 56]], [req_pp, ptr, ['i64->ptr', req_p]]],
                            [store, i64, req_pp, 0, 14440],
                            [store, i64, req_pp, 8, 5],
                            [storex, val, req_pp, 0, 8, 16, forms],
                            [storex, val, req_pp, 1, 8, 16, fn_name],
                            [storex, val, req_pp, 2, 8, 16, fn_args],
                            [storex, val, req_pp, 3, 8, 16, mem_v],
                            [storex, val, req_pp, 4, 8, 16, steps_v],
                            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', fn_args]],
                            [
                                'let*',
                                [[req, val, ['i64->val', ['or', req_p, 5]]], [ipc_buf, i64, [sys, mmap, 0, 4198400, 3, 34, -1, 0]]],
                                [
                                    'if',
                                    ['or', ['<=', ipc_buf, 0], ['u>', ipc_buf, -4096]],
                                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_enc"]]
                                ],
                                [
                                    'let',
                                    [[enc_len, i64, [call, "rt_w2s_iso_encode_into", req, ['+', ipc_buf, 24], 4194304]]],
                                    [
                                        'if',
                                        ['or', ['<=', enc_len, 0], ['u>', enc_len, 4194304]],
                                        [
                                            progn,
                                            ['sys-void', munmap, ipc_buf, 4198400],
                                            [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_enc"]]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[p0, i64, ['ptr->i64', [alloca, 8]]], [p1, i64, ['ptr->i64', [alloca, 8]]]],
                                        [
                                            'if',
                                            ['<', [sys, pipe2, p0, 524288], 0],
                                            [
                                                progn,
                                                ['sys-void', munmap, ipc_buf, 4198400],
                                                [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_pipe"]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['<', [sys, pipe2, p1, 524288], 0],
                                            [
                                                progn,
                                                ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p0], 0]]],
                                                ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p0], 4]]],
                                                ['sys-void', munmap, ipc_buf, 4198400],
                                                [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_pipe"]]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [p0_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p0], 0]]],
                                                [p0_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p0], 4]]],
                                                [p1_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p1], 0]]],
                                                [p1_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p1], 4]]],
                                                [pid, i64, [sys, clone, 17, 0, 0, 0, 0]]
                                            ],
                                            [
                                                'if',
                                                ['<', pid, 0],
                                                [
                                                    progn,
                                                    ['sys-void', close, p0_rd],
                                                    ['sys-void', close, p0_wr],
                                                    ['sys-void', close, p1_rd],
                                                    ['sys-void', close, p1_wr],
                                                    ['sys-void', munmap, ipc_buf, 4198400],
                                                    [tailcall, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_fork"]]
                                                ]
                                            ],
                                            xa_air_rt_w2s_iso_jit_sb_child(),
                                            ['sys-void', close, p0_rd],
                                            ['sys-void', close, p1_wr],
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
    ].

%% Part 05 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_set_rlimit, iso_prctl.
% local
xa_air_rt_w2s_iso_part_05() ->
    [
        [
            routine,
            "rt_w2s_iso_set_rlimit",
            [[res, i64], [lim_in, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[rl, ptr, [alloca, 16]], [rl_i, i64, ['ptr->i64', rl]], [lim, i64, lim_in]],
                [
                    'if',
                    ['==', [sys, prlimit64, 0, res, 0, rl_i], 0],
                    ['let', [[hmax, i64, [load, i64, rl, 8]]], ['if', ['u<', hmax, lim], ['set!', lim, hmax]]]
                ],
                [store, i64, rl, 0, lim],
                [store, i64, rl, 8, lim],
                ['if', ['<', [sys, prlimit64, 0, res, rl_i, 0], 0], ['sys-void', exit_group, 125]]
            ]
        ],
        [
            routine,
            "rt_w2s_iso_prctl",
            [[opt, i64], [a2, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['<', [sys, prctl, opt, a2, 0, 0, 0], 0], ['sys-void', exit_group, 124]]
        ]
    ].

%% Part 06 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_sandbox_worker_main.
% local
xa_air_rt_w2s_iso_part_06() ->
    [
        [
            routine,
            "rt_sandbox_worker_main",
            nil,
            '->',
            nil,
            [attrs, noreturn],
            ['call-void', "rt_w2s_iso_set_rlimit", 4, 0],
            ['call-void', "rt_w2s_iso_set_rlimit", 1, 0],
            ['call-void', "rt_w2s_iso_set_rlimit", 6, 0],
            ['call-void', "rt_w2s_iso_set_rlimit", 7, 4],
            ['call-void', "rt_w2s_iso_set_rlimit", 0, 60],
            ['call-void', "rt_w2s_iso_set_rlimit", 9, 536870912],
            ['call-void', "rt_w2s_iso_prctl", 1, 9],
            ['call-void', "rt_w2s_iso_prctl", 4, 0],
            ['call-void', "rt_w2s_iso_prctl", 38, 1],
            [
                'let*',
                [
                    [bpf_buf, ptr, [alloca, 512]],
                    [n_insns, i64, [call, "rt_build_seccomp_bpf", bpf_buf, ['arch-id']]],
                    [prog, ptr, [alloca, 16]]
                ],
                [store, i16, prog, 0, [trunc, i16, n_insns]],
                [store, i64, prog, 8, ['ptr->i64', bpf_buf]],
                ['if', ['!=', [sys, seccomp, 1, 0, ['ptr->i64', prog]], 0], ['sys-void', exit_group, 123]]
            ],
            [
                'let',
                [[ipc_buf, i64, [sys, mmap, 0, 4198400, 3, 34, -1, 0]]],
                ['if', ['or', ['<=', ipc_buf, 0], ['u>', ipc_buf, -4096]], ['sys-void', exit_group, 1]],
                [
                    'if',
                    ['==', [call, "rt_w2s_iso_read_exact", 0, ['+', ipc_buf, 20], 4], 0],
                    ['sys-void', exit_group, 1]
                ],
                [
                    'let',
                    [[req_len, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', ipc_buf, 20]], 0]]]],
                    ['if', ['or', ['<', req_len, 1], ['u>', req_len, 4194304]], ['sys-void', exit_group, 1]],
                    [
                        'if',
                        ['==', [call, "rt_w2s_iso_read_exact", 0, ['+', ipc_buf, 24], req_len], 0],
                        ['sys-void', exit_group, 1]
                    ],
                    [
                        'let*',
                        [
                            [ok_i, i64, ['ptr->i64', [alloca, 8]]],
                            [req, val, [call, "rt_w2s_iso_decode_from", ['+', ipc_buf, 24], req_len, ok_i]]
                        ],
                        ['if', ['==', [load, i64, ['i64->ptr', ok_i], 0], 0], ['sys-void', exit_group, 1]],
                        [
                            'let',
                            [[rw, i64, ['val->i64', req]]],
                            ['if', ['!=', ['and', rw, 7], 5], ['sys-void', exit_group, 1]],
                            [
                                'let',
                                [[rp, ptr, ['i64->ptr', ['-', rw, 5]]]],
                                [
                                    'if',
                                    ['or', ['!=', ['and', [load, i64, rp, 0], 248], 104], ['!=', [load, i64, rp, 8], 5]],
                                    ['sys-void', exit_group, 1]
                                ],
                                [
                                    'let*',
                                    [
                                        [forms, val, [load, val, rp, 16]],
                                        [fn_name, val, [load, val, rp, 24]],
                                        [fn_args, val, [load, val, rp, 32]],
                                        [mem_v, val, [load, val, rp, 40]],
                                        [mem_v_orig, val, mem_v],
                                        [steps_v, val, [load, val, rp, 48]],
                                        [rep, val, [nil]],
                                        [parse_err, i64, 0]
                                    ],
                                    [
                                        'if',
                                        ['==', ['and', ['val->i64', forms], 7], 2],
                                        [
                                            'let',
                                            [
                                                [fo, ptr, ['i64->ptr', ['-', ['val->i64', forms], 2]]],
                                                [mw, i64, ['val->i64', mem_v]],
                                                [sw, i64, ['val->i64', steps_v]]
                                            ],
                                            [
                                                'if',
                                                ['or', ['u>', [load, i64, fo, 8], 1048576], ['!=', ['and', mw, 7], 0], ['!=', ['and', sw, 7], 0]],
                                                ['sys-void', exit_group, 1]
                                            ],
                                            [
                                                'let',
                                                [[mb, i64, [sar, mw, 3]], [ms, i64, [sar, sw, 3]]],
                                                [
                                                    'if',
                                                    ['or', ['<', mb, 1], ['>', mb, 67108864], ['<', ms, 1], ['>', ms, 1000000000]],
                                                    ['sys-void', exit_group, 1]
                                                ],
                                                [
                                                    'let',
                                                    [
                                                        [pav, ptr, [alloca, 8]],
                                                        [tc, i64, ['tc-load', base]],
                                                        [cur_hp, i64, ['hp-get']],
                                                        [cur_hl, i64, ['hl-get']]
                                                    ],
                                                    [store, i64, ['i64->ptr', ['+', tc, 408]], 0, cur_hp],
                                                    [store, i64, ['i64->ptr', ['+', tc, 368]], 0, cur_hl],
                                                    [store, i64, ['i64->ptr', ['+', tc, 416]], 0, 0],
                                                    [store, i64, ['i64->ptr', ['+', tc, 424]], 0, 0],
                                                    [
                                                        'let',
                                                        [[end_mb, i64, ['+', cur_hp, mb]]],
                                                        ['if', ['and', ['u>=', end_mb, cur_hp], ['u<', end_mb, cur_hl]], ['hl-set', end_mb]]
                                                    ],
                                                    [store, val, pav, 0, forms],
                                                    [
                                                        'let',
                                                        [
                                                            [
                                                                pres,
                                                                val,
                                                                [
                                                                    'call-rt',
                                                                    "rt_jit_invoke_tramp",
                                                                    ['sym-addr', "rt_parse_lisp"],
                                                                    1,
                                                                    ['ptr->i64', pav],
                                                                    2,
                                                                    ms,
                                                                    mb,
                                                                    0
                                                                ]
                                                            ],
                                                            [orig_hl, i64, [load, i64, ['i64->ptr', ['+', tc, 368]], 0]]
                                                        ],
                                                        ['if', ['!=', orig_hl, 0], ['hl-set', orig_hl]],
                                                        [
                                                            'let*',
                                                            [
                                                                [prp, ptr, ['i64->ptr', ['-', ['val->i64', pres], 5]]],
                                                                [ptag, val, [load, val, prp, 16]],
                                                                [pval, val, [load, val, prp, 24]],
                                                                [ok_sym, val, [call, "rt_intern_buf", ['+', ['-', ['val->i64', [data, "rt_d_w2s_ok"]], 2], 16], 2]]
                                                            ],
                                                            [
                                                                'if',
                                                                ['==', ['val->i64', ptag], ['val->i64', ok_sym]],
                                                                [
                                                                    'let*',
                                                                    [
                                                                        [rem_ms, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]],
                                                                        [rem_m, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]],
                                                                        [sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]],
                                                                        [oom_f, i64, [load, i64, ['i64->ptr', ['+', tc, 424]], 0]],
                                                                        [cur_hp2, i64, ['hp-get']],
                                                                        [cur_used, i64, ['if', ['u>', cur_hp2, sbhp], ['-', cur_hp2, sbhp], 0]],
                                                                        [rem_mb, i64, ['if', ['!=', oom_f, 0], 0, ['-', rem_m, cur_used]]]
                                                                    ],
                                                                    [
                                                                        'if',
                                                                        ['<=', rem_mb, 0],
                                                                        [
                                                                            progn,
                                                                            ['set!', rep, [call, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_msg_sb_mem"]]],
                                                                            ['set!', parse_err, 1]
                                                                        ],
                                                                        [
                                                                            'if',
                                                                            ['<=', rem_ms, 0],
                                                                            [
                                                                                progn,
                                                                                ['set!', rep, [call, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_msg_sb_fuel"]]],
                                                                                ['set!', parse_err, 1]
                                                                            ],
                                                                            [
                                                                                progn,
                                                                                ['set!', mem_v, ['fix-word', [shl, rem_mb, 3]]],
                                                                                ['set!', steps_v, ['fix-word', [shl, rem_ms, 3]]],
                                                                                ['set!', forms, pval]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [progn, ['set!', rep, pres], ['set!', parse_err, 1]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', parse_err, 0],
                                        [
                                            'let',
                                            [[sba, ptr, [alloca, 48]]],
                                            [storex, val, sba, 0, 8, 0, forms],
                                            [storex, val, sba, 1, 8, 0, fn_name],
                                            [storex, val, sba, 2, 8, 0, fn_args],
                                            [storex, val, sba, 3, 8, 0, [data, "rt_d_w2s_iso_none"]],
                                            [storex, val, sba, 4, 8, 0, mem_v],
                                            [storex, val, sba, 5, 8, 0, steps_v],
                                            ['set!', rep, [call, "rt_w2s_sb_common", 6, sba, 0]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [mw_o, i64, ['val->i64', mem_v_orig]],
                                            [mb_o, i64, ['if', ['==', ['and', mw_o, 7], 0], [sar, mw_o, 3], 4194304]],
                                            [rep_cap, i64, ['if', ['<', mb_o, 4096], 4096, ['if', ['>', mb_o, 4194304], 4194304, mb_o]]],
                                            [rep_len, i64, [call, "rt_w2s_iso_encode_into", rep, ['+', ipc_buf, 24], rep_cap]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['<=', rep_len, 0], ['u>', rep_len, rep_cap]],
                                            [
                                                'let',
                                                [[er, val, [call, "rt_w2s_iso_mk_err", [data, "rt_d_w2s_iso_rep_big"]]]],
                                                ['set!', rep_len, [call, "rt_w2s_iso_encode_into", er, ['+', ipc_buf, 24], 4096]],
                                                ['if', ['or', ['<=', rep_len, 0], ['u>', rep_len, 4096]], ['sys-void', exit_group, 1]]
                                            ]
                                        ],
                                        [store, i32, ['i64->ptr', ['+', ipc_buf, 20]], 0, [trunc, i32, rep_len]],
                                        ['call-void', "rt_w2s_iso_write_all_chk", 1, ['+', ipc_buf, 20], ['+', rep_len, 4]],
                                        ['sys-void', exit_group, 0],
                                        [ret]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Returns Wave 2 Sandbox arch-aware seccomp-BPF filter builder, timed pipe IPC,
%% fork/exec xa-jit-sandbox-isolated, rlimit/prctl lockdown, and the worker main.
xa_air_rt_w2s_iso_routines() ->
    xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_iso_part_01(),
            xa_air_rt_w2s_iso_part_02(),
            xa_air_rt_w2s_iso_part_03(),
            xa_air_rt_w2s_iso_part_04(),
            xa_air_rt_w2s_iso_part_05(),
            xa_air_rt_w2s_iso_part_06()
        ]
    ).

%% Part 01 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_cstr_len .. rt_jit_lookup_sym.
% local
xa_air_rt_w2s_jit_helpers_part_01() ->
    [
        [
            routine,
            "rt_w2s_cstr_len",
            [[p, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[n, i64, 0]],
                [while, ['!=', [zext, i64, [load, i8, ['i64->ptr', p], n]], 0], ['set!', n, ['+', n, 1]]],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_w2s_cstr_eq",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [
                            [ca, i64, [zext, i64, [load, i8, ['i64->ptr', a], i]]],
                            [cb, i64, [zext, i64, [load, i8, ['i64->ptr', b], i]]]
                        ],
                        ['if', ['!=', ca, cb], [ret, 0]],
                        ['if', ['==', ca, 0], [ret, 1]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_str_has_nul",
            [[s, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[obj, i64, ['-', ['val->i64', s], 2]], [slen, i64, [load, i64, ['i64->ptr', obj], 8]], [i, i64, 0]],
                [
                    while,
                    ['<', i, slen],
                    ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', obj, 16]], i]], 0], [ret, 1]],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_check_no_nul",
            [[s, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', w, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret]]],
                ['if', ['!=', [call, "rt_w2s_str_has_nul", s], 0], [progn, ['call-void', "rt_w1s_io_err"], [ret]]]
            ]
        ],
        [
            routine,
            "rt_w2s_str_from_buf",
            [[buf, i64], [n, i64]],
            '->',
            [val],
            ['if', ['<=', n, 0], [ret, [data, "rt_d_empty"]]],
            [
                'let',
                [[out, val, [call, "rt_str_alloc", n]]],
                [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]], ['i64->ptr', buf], n],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w2s_str_from_cstr",
            [[p, i64]],
            '->',
            [val],
            ['let', [[n, i64, [call, "rt_w2s_cstr_len", p]]], [tailcall, "rt_w2s_str_from_buf", p, n]]
        ],
        [
            routine,
            "rt_find_export",
            [[tbl, i64], [name_cstr, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cur, ptr, ['i64->ptr', tbl]], [name_p, ptr, ['i64->ptr', name_cstr]]],
                ['if', ['==', tbl, 0], [ret, ['i64->val', 0]]],
                ['if', ['==', [load, i64, cur, 0], 0], [ret, ['i64->val', 0]]],
                [
                    'let',
                    [[first, i64, [zext, i64, [load, i8, name_p, 0]]]],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[nm, i64, [load, i64, cur, 0]]],
                            ['if', ['==', nm, 0], [ret, ['i64->val', 0]]],
                            [
                                'let',
                                [[nm_p, ptr, ['i64->ptr', nm]]],
                                [
                                    'if',
                                    ['==', first, [zext, i64, [load, i8, nm_p, 0]]],
                                    [
                                        'let',
                                        [[i, i64, 1]],
                                        ['if', ['==', first, 0], [ret, ['i64->val', ['+', [load, i64, cur, 8], 4]]]],
                                        [
                                            while,
                                            ['==', 1, 1],
                                            [
                                                'let',
                                                [[ch, i64, [zext, i64, [load, i8, nm_p, i]]]],
                                                ['if', ['!=', ch, [zext, i64, [load, i8, name_p, i]]], [break]],
                                                ['if', ['==', ch, 0], [ret, ['i64->val', ['+', [load, i64, cur, 8], 4]]]],
                                                ['set!', i, ['+', i, 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', cur, ['i64->ptr', ['+', ['ptr->i64', cur], 24]]]
                        ]
                    ]
                ],
                [ret, ['i64->val', 0]]
            ]
        ],
        [
            routine,
            "rt_w2s_jit_cache_cells",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [ret, ['+', ['-', ['val->i64', [data, "rt_d_w2s_jit_cache"]], 2], 16]]
        ],
        [
            routine,
            "rt_w2s_host_export_cached",
            [[cell, i64], [name_cstr, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [slot, i64, ['+', [call, "rt_w2s_jit_cache_cells"], cell]],
                    [c, i64, ['load-acq', i64, ['i64->ptr', slot], 0]]
                ],
                ['if', ['!=', c, 0], [ret, ['i64->val', c]]],
                [
                    'let',
                    [[clo, val, [call, "rt_find_export", ['sym-addr', "xa_exports_table"], name_cstr]]],
                    ['if', ['!=', ['val->i64', clo], 0], ['store-rel', i64, ['i64->ptr', slot], 0, ['val->i64', clo]]],
                    [ret, clo]
                ]
            ]
        ],
        [
            routine,
            "rt_jit_lookup_sym",
            [[symtab, i64], [name_cstr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, symtab]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nm, i64, [load, i64, ['i64->ptr', cur], 0]]],
                        ['if', ['==', nm, 0], [ret, 0]],
                        ['if', ['!=', [call, "rt_w2s_cstr_eq", nm, name_cstr], 0], [ret, [load, i64, ['i64->ptr', cur], 8]]],
                        ['set!', cur, ['+', cur, 16]]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 02 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_build_jit_symalist .. rt_w2s_unpack_chunks.
% local
xa_air_rt_w2s_jit_helpers_part_02() ->
    [
        [
            routine,
            "rt_build_jit_symalist",
            nil,
            '->',
            [val],
            [
                impl,
                [
                    static,
                    [
                        'let*',
                        [[slot, i64, [call, "rt_w2s_jit_cache_cells"]], [c, i64, ['load-acq', i64, ['i64->ptr', slot], 0]]],
                        ['if', ['!=', c, 0], [ret, ['i64->val', c]]],
                        ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w2s_symalist_heap"]],
                        [
                            'let',
                            [[p, i64, [call, "rt_w2s_symalist_perm"]]],
                            ['if', ['==', p, 0], [tailcall, "rt_w2s_symalist_heap"]],
                            [
                                'let-mv',
                                [[old, i64], [ok, b1]],
                                [cas, i64, ['i64->ptr', slot], 0, 0, p],
                                ['if', ok, [ret, ['i64->val', p]]],
                                [ret, ['i64->val', old]]
                            ]
                        ]
                    ]
                ],
                [portable, [tailcall, "rt_w2s_symalist_heap"]]
            ]
        ],
        [
            routine,
            "rt_w2s_symalist_perm",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, ['sym-addr', "rt_jit_symtab"]], [total, i64, 0]],
                [
                    while,
                    ['!=', [load, i64, ['i64->ptr', cur], 0], 0],
                    [
                        'let',
                        [[n, i64, [call, "rt_w2s_cstr_len", [load, i64, ['i64->ptr', cur], 0]]]],
                        ['if', ['u>', ['-', n, 1], 67108863], [ret, 0]],
                        ['set!', total, ['+', total, ['+', ['and', ['+', n, 24], -8], 48]]]
                    ],
                    ['set!', cur, ['+', cur, 16]]
                ],
                ['if', ['==', total, 0], [ret, 7]],
                [
                    'let',
                    [[p, i64, [call, "rt_perm_alloc_try", total]], [acc, i64, 7]],
                    ['if', ['==', p, 0], [ret, 0]],
                    ['set!', cur, ['sym-addr', "rt_jit_symtab"]],
                    [
                        while,
                        ['!=', [load, i64, ['i64->ptr', cur], 0], 0],
                        [
                            'let*',
                            [
                                [nm, i64, [load, i64, ['i64->ptr', cur], 0]],
                                [n, i64, [call, "rt_w2s_cstr_len", nm]],
                                [sbytes, i64, ['and', ['+', n, 24], -8]],
                                [sp, ptr, ['i64->ptr', p]],
                                [pair, i64, ['+', p, sbytes]],
                                [pp, ptr, ['i64->ptr', pair]]
                            ],
                            [store, i64, sp, 0, ['or', [shl, sbytes, 8], 16]],
                            [store, i64, sp, 8, n],
                            [store, i64, sp, ['-', sbytes, 8], 0],
                            [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', nm], n],
                            [store, i64, pp, 0, 6152],
                            [store, i64, pp, 8, ['or', p, 2]],
                            [store, i64, pp, 16, [shl, [load, i64, ['i64->ptr', cur], 8], 3]],
                            [store, i64, pp, 24, 6152],
                            [store, i64, pp, 32, ['or', pair, 1]],
                            [store, i64, pp, 40, acc],
                            ['set!', acc, ['or', ['+', pair, 24], 1]],
                            ['set!', p, ['+', pair, 48]]
                        ],
                        ['set!', cur, ['+', cur, 16]]
                    ],
                    [ret, acc]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_symalist_heap",
            nil,
            '->',
            [val],
            [
                'let',
                [[acc, val, [nil]], [cur, i64, ['sym-addr', "rt_jit_symtab"]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[nm, i64, [load, i64, ['i64->ptr', cur], 0]]],
                        ['if', ['==', nm, 0], [ret, acc]],
                        [
                            'let*',
                            [
                                [addr, val, ['fix-word', [shl, [load, i64, ['i64->ptr', cur], 8], 3]]],
                                [n, i64, [call, "rt_w2s_cstr_len", nm]],
                                [sbytes, i64, ['and', ['+', n, 24], -8]],
                                [hp, i64, ['hp-get']],
                                [next, i64, ['+', ['+', hp, sbytes], 48]]
                            ],
                            [
                                'if',
                                ['and', ['u<=', ['-', n, 1], 67108863], ['u<=', next, ['hl-get']]],
                                [
                                    'let*',
                                    [[sp, ptr, ['i64->ptr', hp]], [pair, i64, ['+', hp, sbytes]], [pp, ptr, ['i64->ptr', pair]]],
                                    ['hp-set', next],
                                    [store, i64, sp, 0, ['or', [shl, sbytes, 8], 16]],
                                    [store, i64, sp, 8, n],
                                    [store, i64, sp, ['-', sbytes, 8], 0],
                                    [memcpy, ['i64->ptr', ['+', hp, 16]], ['i64->ptr', nm], n],
                                    [store, i64, pp, 0, 6152],
                                    [store, val, pp, 8, ['i64->val', ['or', hp, 2]]],
                                    [store, val, pp, 16, addr],
                                    [store, i64, pp, 24, 6152],
                                    [store, val, pp, 32, ['i64->val', ['or', pair, 1]]],
                                    [store, val, pp, 40, acc],
                                    ['set!', acc, ['i64->val', ['or', ['+', pair, 24], 1]]]
                                ],
                                [
                                    'let*',
                                    [[s, val, [call, "rt_w2s_str_from_buf", nm, n]], [entry, val, [call, "rt_b_cons", s, addr]]],
                                    ['set!', acc, [call, "rt_b_cons", entry, acc]]
                                ]
                            ]
                        ],
                        ['set!', cur, ['+', cur, 16]]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_apply_list",
            [[clo, val], [args, val]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', ['val->i64', clo], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            [tailcall, "rt_w1s_apply", clo, args, 0, 0, 0]
        ],
        [
            routine,
            "rt_w2s_unpack_chunks",
            [[dst_start, i64], [chunks, val], [dst_end, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, dst_start], [cur, i64, ['val->i64', chunks]]],
                [
                    while,
                    ['==', ['and', cur, 7], 1],
                    [
                        'let',
                        [[el, i64, [load, i64, ['i64->ptr', ['-', cur, 1]], 8]]],
                        ['set!', cur, [load, i64, ['i64->ptr', ['-', cur, 1]], 16]],
                        [
                            'if',
                            ['==', ['and', el, 7], 0],
                            [
                                'let',
                                [[v, i64, [sar, el, 3]]],
                                [
                                    'if',
                                    ['<', v, 0],
                                    [
                                        'let',
                                        [[zc, i64, ['-', 0, v]]],
                                        ['if', ['u>', zc, ['-', dst_end, p]], [ret, -1]],
                                        ['set!', p, ['+', p, zc]]
                                    ],
                                    [
                                        'let',
                                        [[cnt, i64, [shr, v, 56]]],
                                        ['if', ['or', ['u>', cnt, 7], ['u>', cnt, ['-', dst_end, p]]], [ret, -1]],
                                        [
                                            'let*',
                                            [[wide, i64, ['and', cnt, 4]], [mid, i64, ['and', cnt, 2]], [tail, i64, ['+', wide, mid]]],
                                            ['if', ['!=', wide, 0], [store, i32, ['i64->ptr', p], 0, [trunc, i32, v]]],
                                            [
                                                'if',
                                                ['!=', mid, 0],
                                                [store, i16, ['i64->ptr', ['+', p, wide]], 0, [trunc, i16, [shr, v, [shl, wide, 3]]]]
                                            ],
                                            [
                                                'if',
                                                ['!=', ['and', cnt, 1], 0],
                                                [store, i8, ['i64->ptr', ['+', p, tail]], 0, [trunc, i8, [shr, v, [shl, tail, 3]]]]
                                            ],
                                            ['set!', p, ['+', p, cnt]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', ['and', el, 7], 2],
                                [
                                    'let*',
                                    [[sobj, i64, ['-', el, 2]], [slen, i64, [load, i64, ['i64->ptr', sobj], 8]]],
                                    ['if', ['u>', slen, ['-', dst_end, p]], [ret, -1]],
                                    ['if', ['>', slen, 0], [memcpy, ['i64->ptr', p], ['i64->ptr', ['+', sobj, 16]], slen]],
                                    ['set!', p, ['+', p, slen]]
                                ],
                                [ret, -1]
                            ]
                        ]
                    ]
                ],
                ['if', ['or', ['!=', cur, 7], ['!=', p, dst_end]], [ret, -1]],
                [ret, 0]
            ]
        ]
    ].

%% Part 03 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_install_jit, rt_w2s_jit_mmap, rt_w2s_now_ns.
% local
xa_air_rt_w2s_jit_helpers_part_03() ->
    [
        [
            routine,
            "rt_w2s_install_jit",
            [[base, i64], [pkg, val]],
            '->',
            [i64, i64, i64, i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, ['val->i64', pkg]], [fields, ptr, [alloca, 48]], [i, i64, 0]],
                [
                    while,
                    ['<', i, 6],
                    ['if', ['!=', ['and', cur, 7], 1], [ret, 0, 0, 0, 0]],
                    [
                        'let*',
                        [[cell, ptr, ['i64->ptr', ['-', cur, 1]]], [w, i64, [load, i64, cell, 8]]],
                        ['if', ['!=', ['and', w, 7], 0], [ret, 0, 0, 0, 0]],
                        [storex, i64, fields, i, 8, 0, [sar, w, 3]],
                        ['set!', cur, [load, i64, cell, 16]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', cur, 7], 1], ['!=', [load, i64, ['i64->ptr', ['-', cur, 1]], 16], 7]],
                    [ret, 0, 0, 0, 0]
                ],
                [
                    'let*',
                    [
                        [total, i64, [load, i64, fields, 0]],
                        [code, i64, [load, i64, fields, 8]],
                        [entry, i64, [load, i64, fields, 16]],
                        [exports, i64, [load, i64, fields, 24]],
                        [roots_lo, i64, [load, i64, fields, 32]],
                        [roots_hi, i64, [load, i64, fields, 40]],
                        [align_mask, i64, ['if', ['==', ['arch-id'], 1], 65535, 4095]],
                        [data_lo, i64, ['+', base, code]],
                        ['end', i64, ['+', base, total]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<=', code, 0],
                            ['u>', code, 33488896],
                            ['u>', total, 33554344],
                            ['u>', code, total],
                            ['!=', ['and', code, align_mask], 0],
                            ['u>=', ['-', entry, base], code],
                            ['and', ['==', ['arch-id'], 1], ['!=', ['and', entry, 3], 0]],
                            [
                                'and',
                                ['!=', exports, 0],
                                [
                                    'or',
                                    ['u<', exports, data_lo],
                                    ['u>', exports, 'end'],
                                    ['u<', ['-', 'end', exports], 24],
                                    ['!=', ['and', exports, 7], 0]
                                ]
                            ],
                            [
                                'and',
                                ['or', ['!=', roots_lo, 0], ['!=', roots_hi, 0]],
                                [
                                    'or',
                                    ['u<', roots_lo, data_lo],
                                    ['u>', roots_lo, roots_hi],
                                    ['u>', roots_hi, 'end'],
                                    ['!=', ['and', ['or', roots_lo, roots_hi], 7], 0]
                                ]
                            ]
                        ],
                        [ret, 0, 0, 0, 0]
                    ],
                    [
                        impl,
                        [
                            darwin,
                            [
                                'let',
                                [
                                    [mj, i64, [load, i64, ['i64->ptr', base], 33554344]],
                                    [chunks, val, [load, val, ['i64->ptr', ['-', cur, 1]], 8]]
                                ],
                                [
                                    'if',
                                    ['and', ['!=', mj, 0], ['u<', code, 33488896]],
                                    [
                                        'if',
                                        ['!=', [sys, mmap, ['+', base, code], ['-', 33488896, code], 3, 50, -1, 0], ['+', base, code]],
                                        [ret, 0, 0, 0, 0]
                                    ]
                                ],
                                ['call-void', "rt_pal_jit_write_protect", 1],
                                [
                                    'let',
                                    [[urc, i64, [call, "rt_w2s_unpack_chunks", base, chunks, 'end']]],
                                    ['call-void', "rt_pal_jit_write_protect", 0],
                                    ['if', ['!=', urc, 0], [ret, 0, 0, 0, 0]]
                                ],
                                ['call-void', "rt_pal_jit_icache_invalidate", base, code],
                                ['if', ['==', mj, 0], ['if', ['<', [sys, mprotect, base, code, 5], 0], [ret, 0, 0, 0, 0]]]
                            ]
                        ],
                        [
                            portable,
                            [store, i64, ['i64->ptr', base], 33554344, total],
                            [
                                'let',
                                [[chunks, val, [load, val, ['i64->ptr', ['-', cur, 1]], 8]]],
                                ['if', ['!=', [call, "rt_w2s_unpack_chunks", base, chunks, 'end'], 0], [ret, 0, 0, 0, 0]]
                            ],
                            ['icache-flush', base, code],
                            ['if', ['<', [sys, mprotect, base, code, 5], 0], [ret, 0, 0, 0, 0]]
                        ]
                    ],
                    [store, i64, ['i64->ptr', base], 33554408, roots_lo],
                    [store, i64, ['i64->ptr', base], 33554416, roots_hi],
                    [ret, entry, exports, roots_lo, roots_hi]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_jit_mmap",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let',
                        [[mj, i64, [call, "rt_pal_jit_alloc", 33554432]]],
                        [
                            'if',
                            ['and', ['>', mj, 0], ['u<=', mj, -4096]],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', [sys, mmap, ['+', mj, 33488896], 65536, 3, 50, -1, 0], ['+', mj, 33488896]],
                                    [progn, [store, i64, ['i64->ptr', mj], 33554344, 1], [ret, mj]]
                                ],
                                ['sys-void', munmap, mj, 33554432]
                            ]
                        ]
                    ]
                ],
                [portable]
            ],
            [
                'if',
                ['==', ['arch-id'], 0],
                [
                    'let',
                    [[m, i64, [sys, mmap, 0, 33554432, 3, 98, -1, 0]]],
                    [
                        'if',
                        ['and', ['>', m, 0], ['u<=', m, -4096]],
                        [
                            'if',
                            ['and', ['u<=', m, 1515870975], ['u>', ['+', m, 33554432], 1515870720]],
                            ['sys-void', munmap, m, 33554432],
                            [ret, m]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[m2, i64, [sys, mmap, 0, 33554432, 3, 34, -1, 0]]],
                ['if', ['or', ['<=', m2, 0], ['u>', m2, -4096]], [ret, -1]],
                [ret, m2]
            ]
        ],
        [
            routine,
            "rt_w2s_now_ns",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[ts, ptr, [alloca, 16]], [rc, i64, [sys, clock_gettime, 1, ['ptr->i64', ts]]]],
                ['if', ['<', rc, 0], [ret, 0]],
                [
                    'let',
                    [[sec, i64, [load, i64, ts, 0]], [nsec, i64, [load, i64, ts, 8]]],
                    [ret, ['+', ['*', sec, 1000000000], nsec]]
                ]
            ]
        ]
    ].

%% Returns Wave 2 Sandbox JIT export/symbol-table lookup, NUL-safe string builders,
%% code-chunk unpacking, W^X mmap helpers, and monotonic timestamp utilities.
xa_air_rt_w2s_jit_helpers() ->
    xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_jit_helpers_part_01(),
            xa_air_rt_w2s_jit_helpers_part_02(),
            xa_air_rt_w2s_jit_helpers_part_03()
        ]
    ).

%% Part 01 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_acquire, jit_release, freeze_chain_roots/gc, cli_freeze.
% local
xa_air_rt_w2s_pool_part_01() ->
    [
        [
            routine,
            "rt_w2s_jit_acquire",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[cells, i64, [call, "rt_w2s_jit_cache_cells"]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, 2],
                            [
                                'let*',
                                [[sp, i64, ['+', cells, ['+', 24, [shl, i, 3]]]], [r, i64, ['load-acq', i64, ['i64->ptr', sp], 0]]],
                                [
                                    'if',
                                    ['!=', r, 0],
                                    ['let-mv', [[old, i64], [ok, b1]], [cas, i64, ['i64->ptr', sp], 0, r, 0], ['if', ok, [ret, r]]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [tailcall, "rt_w2s_jit_mmap"]
                    ]
                ],
                [portable, [tailcall, "rt_w2s_jit_mmap"]]
            ]
        ],
        [
            routine,
            "rt_w2s_jit_release",
            [[base, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[ext, i64, [load, i64, ['i64->ptr', base], 33554344]]],
                        [
                            'if',
                            ['or', ['u>', ext, 1048576], ['and', ['!=', ext, 0], ['<', [sys, mprotect, base, ext, 3], 0]]],
                            [progn, ['sys-void', munmap, base, 33554432], [ret]]
                        ],
                        ['if', ['!=', ext, 0], [memset, ['i64->ptr', base], 0, ext]],
                        [memset, ['i64->ptr', ['+', base, 33554344]], 0, 88],
                        [
                            'let',
                            [[cells, i64, [call, "rt_w2s_jit_cache_cells"]], [i, i64, 0]],
                            [
                                while,
                                ['<', i, 2],
                                [
                                    'let-mv',
                                    [[old, i64], [ok, b1]],
                                    [cas, i64, ['i64->ptr', ['+', cells, ['+', 24, [shl, i, 3]]]], 0, 0, base],
                                    ['if', ok, [ret]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        ['sys-void', munmap, base, 33554432]
                    ]
                ],
                [portable, ['sys-void', munmap, base, 33554432]]
            ]
        ],
        [
            routine,
            "rt_w2s_freeze_chain_roots",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[node, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 400]], 0]], [changed, i64, 0]],
                [
                    while,
                    ['!=', node, 0],
                    [
                        'let',
                        [
                            [cur, i64, [load, i64, ['i64->ptr', ['+', node, 33554408]], 0]],
                            [hi, i64, [load, i64, ['i64->ptr', ['+', node, 33554416]], 0]]
                        ],
                        [
                            'if',
                            ['!=', cur, 0],
                            [
                                while,
                                ['u<', cur, hi],
                                [
                                    'let*',
                                    [[v, i64, [load, i64, ['i64->ptr', cur], 0]], [fv, i64, [call, "rt_w1s_freeze_val", v]]],
                                    ['if', ['!=', fv, v], [progn, [store, i64, ['i64->ptr', cur], 0, fv], ['set!', changed, 1]]]
                                ],
                                ['set!', cur, ['+', cur, 8]]
                            ]
                        ]
                    ],
                    ['set!', node, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]]
                ],
                [ret, changed]
            ]
        ],
        [
            routine,
            "rt_w2s_freeze_chain_gc",
            nil,
            '->',
            [i64],
            [
                'let*',
                [[sb, i64, [call, "rt_w2s_freeze_enter"]], [gc, i64, [call, "rt_w2s_freeze_chain_roots"]]],
                ['if', ['!=', gc, 0], [progn, ['tc-store', 'is-major', 1], ['call-void', "rt_gc_entry"]]],
                ['call-void', "rt_w2s_freeze_leave", sb, gc],
                [ret, gc]
            ]
        ],
        [
            routine,
            "rt_w2s_cli_freeze",
            [[late, i64]],
            '->',
            nil,
            ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0], [ret]],
            [
                'let',
                [[node, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 400]], 0]]],
                ['if', ['==', node, 0], [ret]],
                ['if', ['!=', [load, i64, ['i64->ptr', ['+', node, 33554352]], 0], 2], [ret]],
                [
                    'let*',
                    [[sb, i64, [call, "rt_w2s_freeze_enter"]], [moved, i64, [call, "rt_w2s_freeze_chain_roots"]]],
                    [
                        'if',
                        ['and', ['!=', moved, 0], ['!=', late, 0]],
                        [progn, ['tc-store', 'is-major', 1], ['call-void', "rt_gc_entry"]]
                    ],
                    ['if', ['and', ['!=', moved, 0], ['==', late, 0]], ['call-void', "rt_w1s_fwd_all_roots"]],
                    [tailcall, "rt_w2s_freeze_leave", sb, ['if', ['==', late, 0], 0, moved]]
                ]
            ]
        ]
    ].

%% Part 02 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_init_freeze, freeze_enter, freeze_leave.
% local
xa_air_rt_w2s_pool_part_02() ->
    [
        [
            routine,
            "rt_w2s_jit_init_freeze",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_w2s_cli_freeze", 0]
        ],
        [
            routine,
            "rt_w2s_freeze_enter",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sb, i64, ['tc-load', sandbox]]],
                ['if', ['==', sb, 0], [ret, 0]],
                [
                    'let',
                    [[slim, i64, ['tc-load', 'stack-limit']]],
                    [
                        'if',
                        ['and', ['!=', slim, 0], ['u<=', ['-', ['fp-get'], 16384], slim]],
                        ['call-void', "rt_sb_stack_err"]
                    ]
                ],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        'let*',
                        [
                            [tc_p, ptr, ['i64->ptr', ['tc-load', base]]],
                            [cur_hp, i64, ['hp-get']],
                            [sbhp, i64, [load, i64, tc_p, 408]],
                            [used, i64, ['if', ['u>', cur_hp, sbhp], ['-', cur_hp, sbhp], 0]],
                            [mlft, i64, [load, i64, tc_p, 336]]
                        ],
                        [store, i64, tc_p, 336, ['if', ['u>', used, mlft], 0, ['-', mlft, used]]],
                        [store, i64, tc_p, 408, cur_hp],
                        [store, i64, tc_p, 416, cur_hp]
                    ]
                ],
                ['tc-store', sandbox, 0],
                [ret, sb]
            ]
        ],
        [
            routine,
            "rt_w2s_freeze_leave",
            [[sb, i64], [gc, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', sb, 0], [ret]],
            [
                'if',
                ['and', ['==', sb, 2], ['!=', gc, 0]],
                [
                    'let*',
                    [
                        [tc_p, ptr, ['i64->ptr', ['tc-load', base]]],
                        [cur_hp, i64, ['hp-get']],
                        [cur_hl, i64, ['hl-get']],
                        [mlft, i64, [load, i64, tc_p, 336]]
                    ],
                    [store, i64, tc_p, 368, cur_hl],
                    [store, i64, tc_p, 408, cur_hp],
                    [store, i64, tc_p, 416, cur_hp],
                    ['if', ['u<', mlft, ['-', cur_hl, cur_hp]], ['hl-set', ['+', cur_hp, mlft]]]
                ]
            ],
            ['tc-store', sandbox, sb]
        ]
    ].

%% Returns the Wave 2 Sandbox region cache (rt_w2s_jit_acquire / rt_w2s_jit_release) and the
%% JIT-unit constant freeze hooks (rt_w2s_freeze_chain_roots, rt_w2s_freeze_chain_gc, rt_w2s_cli_freeze, rt_w2s_jit_init_freeze).
xa_air_rt_w2s_pool_routines() ->
    xa_air_rt_w2s_concat([xa_air_rt_w2s_pool_part_01(), xa_air_rt_w2s_pool_part_02()]).

%% Returns the soft main-nursery huge-page routines: the soft young space of a program that stays small keeps 4 KiB
%% pages instead of faulting a partly used 2 MiB page past the hinted boundary of the main nursery reservation.
xa_air_rt_w2s_nursery_thp_routines() ->
    [
        [
            routine,
            "rt_w2s_nursery_soft_init",
            [[base, i64], [nb, i64], [nsz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [e, i64, ['+', nb, [call, "rt_w1s_nursery_soft0", nsz]]],
                    [thp, i64, ['and', ['+', base, 4194303], -2097152]]
                ],
                ['if', ['or', ['u<=', e, thp], ['u>=', e, ['+', nb, nsz]]], [ret, e]],
                ['if', ['u>=', thp, ['+', nb, 65536]], [ret, thp]],
                [
                    'call-void',
                    "rt_w2s_thp_advise",
                    ['and', ['+', nb, 2097151], -2097152],
                    ['and', ['+', e, 2097151], -2097152],
                    15
                ],
                [ret, e]
            ]
        ],
        [
            routine,
            "rt_w2s_thp_advise",
            [[lo, i64], [hi, i64], [advice, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'linux-kernel',
                    [
                        'let',
                        [[tcb, i64, ['tc-load', base]]],
                        [
                            'if',
                            [
                                'and',
                                ['u<', lo, hi],
                                ['!=', ['tc-load', sandbox], 2],
                                ['==', [load, i64, ['i64->ptr', ['+', tcb, 122888]], 0], 0],
                                ['==', [load, i64, ['i64->ptr', ['+', tcb, 123000]], 0], 0],
                                ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0]
                            ],
                            ['sys-void', madvise, lo, ['-', hi, lo], advice]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Returns the static quote image prefault routines that a program's `xa-qs-prefault-ir` / `xa_qs_chk` stubs call.
xa_air_rt_w2s_qs_prefault_routines() ->
    [
        [
            routine,
            "rt_w2s_qs_prefault",
            [[pf, i64], [lo, i64], [hi, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                    ['!=', [call, "rt_w1s_env_flag1", [data, "rt_d_w1s_env_noprefault"], 18], 0]
                ],
                [ret]
            ],
            [store, i64, ['i64->ptr', ['+', ['tc-load', base], 176]], 0, 1],
            [
                'let*',
                [
                    [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]],
                    [re, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_end"]], 0]],
                    [start, i64, ['+', rb, 524288]],
                    [e0, i64, ['+', ['+', rb, [call, "rt_w1s_nursery_soft0", ['tc-load', 'nursery-size']]], 1048576]],
                    [e1, i64, ['if', ['u<', e0, re], e0, re]],
                    ['end', i64, ['if', ['u<', ['+', start, 67108864], e1], ['+', start, 67108864], e1]]
                ],
                [
                    'if',
                    ['and', ['!=', rb, 0], ['u<', start, 'end'], ['==', [call, "rt_w1s_init_code_span"], 0]],
                    ['call-void', "rt_w1s_helper_spawn", 1, start, 'end']
                ]
            ],
            ['store-rel', i64, ['i64->ptr', pf], 0, 1],
            ['if', ['!=', [call, "rt_w1s_compile_run_p"], 0], ['call-void', "rt_w2s_qs_pf_kick", pf, lo, hi]]
        ],
        [
            routine,
            "rt_w2s_qs_pf_kick",
            [[pf, i64], [lo, i64], [hi, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['and', ['==', ['load-acq', i64, ['i64->ptr', pf], 0], 1], ['!=', ['tc-load', sandbox], 2]],
                [
                    'let-mv',
                    [[old, i64], [ok, b1]],
                    [cas, i64, ['i64->ptr', pf], 0, 1, 2],
                    ['if', ['==', old, 1], ['call-void', "rt_w1s_helper_spawn", 1, lo, hi]]
                ]
            ],
            [ret]
        ]
    ].

%% Public export concatenating all Wave 2 Sandbox Alien-S v2 routine groups for AIR runtime assembly.
%% Groups guard, jev, and sb live in xa_air_rt_w2_sb_iso.aln; the rest live here.
xa_air_rt_w2s_routines() ->
    xa_air_rt_w2s_concat_rev(
        lists:reverse([
            xa_air_rt_w2s_guard_routines(),
            xa_air_rt_w2s_jit_helpers(),
            xa_air_rt_w2s_jev_routines(),
            xa_air_rt_w2s_sb_routines(),
            xa_air_rt_w2s_iso_codec_routines(),
            xa_air_rt_w2s_iso_routines(),
            xa_air_rt_w2s_pool_routines(),
            xa_air_rt_w2s_nursery_thp_routines(),
            xa_air_rt_w2s_qs_prefault_routines()
        ]),
        nil
    ).

%% Alien semantics helpers

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

