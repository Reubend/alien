% [Alien pure view (erlang) | 27 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_core_data/0, xa_air_rt_core_io_err_routines/0, xa_air_rt_core_gc_routines/0, xa_air_rt_core_num_routines/0, xa_air_rt_core_list_routines/0, xa_air_rt_core_routines/0, xa_air_rt_core_mod/1, xa_air_rt_w1d_simd_extra_a/0, xa_air_rt_w1d_simd_extra_b/0]).

%% Returns M4a core portable runtime static (data ...) forms: formatting tokens, type names, and error messages.
xa_air_rt_core_data() ->
    [
        [data, "rt_d_err_pfx", "string", "LispError: "],
        [data, "rt_d_bt_hdr", "string", "Backtrace:\n"],
        [data, "rt_d_bt_at", "string", "  at "],
        [data, "rt_d_nl", "string", "\n"],
        [data, "rt_d_sp", "string", " "],
        [data, "rt_d_dot", "string", " . "],
        [data, "rt_d_lparen", "string", "("],
        [data, "rt_d_rparen", "string", ")"],
        [data, "rt_d_vec_open", "string", "#("],
        [data, "rt_d_nil", "string", "nil"],
        [data, "rt_d_t", "string", "t"],
        [
            data,
            "rt_d_sym_t_obj",
            "raw",
            [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
        ],
        [data, "rt_d_empty", "string", ""],
        [data, "rt_d_quote", "string", "\""],
        [data, "rt_d_esc_q", "string", "\\\""],
        [data, "rt_d_esc_bs", "string", "\\\\"],
        [data, "rt_d_clo_str", "string", "#<fn>"],
        [data, "rt_d_f64_str", "string", "#<f64>"],
        [data, "rt_d_big_str", "string", "#<bigint>"],
        [data, "rt_d_obj_str", "string", "#<obj>"],
        [data, "rt_d_msg_pair", "string", "Expected pair\n"],
        [data, "rt_d_msg_not_num", "string", "Expected integer\n"],
        [data, "rt_d_msg_not_str", "string", "Expected string\n"],
        [data, "rt_d_msg_not_vec", "string", "Expected vector\n"],
        [data, "rt_d_msg_div_zero", "string", "Division by zero\n"],
        [data, "rt_d_msg_oob", "string", "Index out of bounds\n"],
        [data, "rt_d_msg_str_big", "string", "String length limit exceeded (limit 67108864 bytes)\n"],
        [data, "rt_d_msg_arity", "string", "Arity mismatch\n"],
        [data, "rt_d_msg_notfn", "string", "Not callable\n"],
        [
            data,
            "rt_d_msg_gc_oom",
            "string",
            "Out of memory: heap size limit exceeded or cannot map more heap\n"
        ],
        [data, "rt_d_msg_stk_ovf", "string", "Stack overflow\n"],
        [data, "rt_d_msg_append_arg", "string", "append expects lists, got "],
        [data, "rt_d_type_nil", "string", "nil"],
        [data, "rt_d_type_int", "string", "integer"],
        [data, "rt_d_type_pair", "string", "pair"],
        [data, "rt_d_type_str", "string", "string"],
        [data, "rt_d_type_sym", "string", "symbol"],
        [data, "rt_d_type_fn", "string", "function"],
        [data, "rt_d_type_obj", "string", "object"],
        [data, "rt_d_type_vec", "string", "vec"],
        [data, "rt_d_type_f32v", "string", "f32-vec"],
        [data, "rt_d_type_i64v", "string", "i64-vec"],
        [data, "rt_d_type_map", "string", "map"],
        [data, "rt_d_type_i32v", "string", "i32-vec"],
        [data, "rt_d_type_slice", "string", "slice"],
        [data, "rt_d_type_strbuf", "string", "strbuf"],
        [data, "rt_d_type_eb", "string", "ext-bytes"],
        [data, "rt_d_type_mb", "string", "mut-bytes"],
        [data, "rt_d_type_f64", "string", "f64"],
        [data, "rt_d_type_u8v", "string", "u8-vec"],
        [data, "rt_d_type_f64v", "string", "f64-vec"],
        [data, "rt_d_type_pid", "string", "pid"],
        [data, "rt_d_type_struct", "string", "struct"],
        [data, "rt_d_msg_user", "string", "Runtime error"],
        [data, "rt_d_msg_error", "string", "error"],
        [data, "rt_d_msg_type", "string", "Runtime type error\n"],
        [
            data,
            "rt_d_msg_i64raw_ovf",
            "string",
            "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\n"
        ],
        [
            data,
            "rt_d_msg_i64ovf",
            "string",
            "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n"
        ],
        [data, "rt_d_msg_i64ty_pair", "string", "Type error: expected i64, got pair\n"],
        [data, "rt_d_msg_i64ty_str", "string", "Type error: expected i64, got string\n"],
        [data, "rt_d_msg_i64ty_sym", "string", "Type error: expected i64, got symbol\n"],
        [data, "rt_d_msg_i64ty_fn", "string", "Type error: expected i64, got function\n"],
        [data, "rt_d_msg_i64ty_vec", "string", "Type error: expected i64, got vec\n"],
        [data, "rt_d_msg_i64ty_f32v", "string", "Type error: expected i64, got f32-vec\n"],
        [data, "rt_d_msg_i64ty_i64v", "string", "Type error: expected i64, got i64-vec\n"],
        [data, "rt_d_msg_i64ty_map", "string", "Type error: expected i64, got map\n"],
        [data, "rt_d_msg_i64ty_i32v", "string", "Type error: expected i64, got i32-vec\n"],
        [data, "rt_d_msg_i64ty_slice", "string", "Type error: expected i64, got slice\n"],
        [data, "rt_d_msg_i64ty_f64", "string", "Type error: expected i64, got f64\n"],
        [data, "rt_d_msg_i64ty_u8v", "string", "Type error: expected i64, got u8-vec\n"],
        [data, "rt_d_msg_i64ty_f64v", "string", "Type error: expected i64, got f64-vec\n"],
        [data, "rt_d_msg_i64ty_pid", "string", "Type error: expected i64, got pid\n"],
        [data, "rt_d_msg_i64ty_struct", "string", "Type error: expected i64, got struct\n"],
        [data, "rt_d_msg_i64ty_obj", "string", "Type error: expected i64, got object\n"],
        [data, "rt_d_msg_i64ty_nil", "string", "Type error: expected i64, got nil\n"],
        [data, "rt_d_msg_i64ty_int", "string", "Type error: expected i64, got integer\n"],
        [data, "rt_d_ar_pfx", "string", "Arity mismatch: "],
        [data, "rt_d_ar_expects", "string", " expects "],
        [data, "rt_d_ar_arg", "string", " argument"],
        [data, "rt_d_ar_s", "string", "s"],
        [data, "rt_d_ar_got", "string", ", got "],
        [data, "rt_d_msg_sb_cap", "string", "Capability violation"],
        [data, "rt_d_msg_fuel", "string", "Sandbox fuel exhausted"],
        [data, "rt_d_msg_catch_depth", "string", "Catch-return nesting depth exceeded"],
        [data, "rt_d_efs_sapp", "string", "string-append expects strings, got "],
        [data, "rt_d_ef_len", "string", "len expects str, vec, map, slice, or list, got "],
        [data, "rt_d_ef_at", "string", "at expects str, list, vec, typed vec, or slice, got "],
        [data, "rt_d_ef_put", "string", "put expects vec, typed vec, f64-vec, or map, got "],
        [data, "rt_d_ef_int", "string", "int expects integer, str, or f64, got "],
        [data, "rt_d_ef_sym", "string", "sym expects str, sym, or slice, got "],
        [data, "rt_d_ef_vref", "string", "vec-ref expects vec, got "],
        [data, "rt_d_ef_vset", "string", "vec-set expects vec, got "],
        [data, "rt_d_ef_f64", "string", "expected an f64 value, got "],
        [data, "rt_d_ef_f64v", "string", "f64-vec operation expects an f64-vec, got "],
        [data, "rt_d_ef_f32v", "string", "f32-vec operation expects an f32-vec, got "],
        [data, "rt_d_ef_i32v", "string", "i32-vec operation expects an i32-vec, got "],
        [data, "rt_d_ef_u8v", "string", "u8-vec operation expects a u8-vec, got "],
        [data, "rt_d_ef_i64v", "string", "i64-vec operation expects an i64-vec, got "],
        [data, "rt_d_ef_aplist", "string", "apply expects a proper list as its last argument, got "],
        [data, "rt_d_ef_vsz1", "string", "Vector size out of range (valid sizes are 0 to "],
        [data, "rt_d_ef_vsz2", "string", " elements)\n"],
        [
            data,
            "rt_d_ef_vsz_33m",
            "string",
            "Vector size out of range (valid sizes are 0 to 33554432 elements)\n"
        ],
        [
            data,
            "rt_d_ef_vsz_134m",
            "string",
            "Vector size out of range (valid sizes are 0 to 134217724 elements)\n"
        ],
        [
            data,
            "rt_d_ef_vsz_268m",
            "string",
            "Vector size out of range (valid sizes are 0 to 268435456 elements)\n"
        ],
        [data, "rt_d_prof_hdr", "string", "PROFILE_TOP:\n"],
        [data, "rt_d_prof_at", "string", "  at "],
        [data, "rt_d_prof_calls", "string", " calls="],
        [data, "rt_d_prof_cyc", "string", " cycles="],
        [data, "rt_d_profj_hdr", "string", "{\"profile\":["],
        [data, "rt_d_profj_fn", "string", "{\"fn\":\""],
        [data, "rt_d_profj_calls", "string", "\",\"calls\":"],
        [data, "rt_d_profj_cyc", "string", ",\"cycles\":"],
        [data, "rt_d_profj_rbrace", "string", "}"],
        [data, "rt_d_profj_comma", "string", ","],
        [data, "rt_d_profj_end", "string", "]}\n"],
        [data, "rt_d_profj_esc_q", "string", "\\\""],
        [data, "rt_d_profj_esc_bs", "string", "\\\\"],
        [data, "rt_d_profj_ufffd", "string", "\\ufffd"],
        [data, "rt_d_env_profjson", "string", "ALIEN_PROFILE_JSON="],
        [data, "rt_d_env_gcstats", "string", "ALIEN_GC_STATS="],
        [data, "rt_d_env_noavx2", "string", "ALIEN_NO_AVX2="]
    ].

%% Core I/O and error-trap routines rt_write_all through rt_fatal_str (part 1 of 4 of xa-air-rt-core-io-err-routines).
% local
xa_air_rt_core_io_err_part_1() ->
    [
        [
            routine,
            "rt_write_all",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[off, i64, 0]],
                [
                    while,
                    ['<', off, n],
                    [
                        'let',
                        [[rc, i64, [sys, write, fd, ['+', buf, off], ['-', n, off]]]],
                        ['if', ['==', rc, -4], [continue], ['if', ['<=', rc, 0], [break], ['set!', off, ['+', off, rc]]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_write_cstr",
            [[fd, i64], [s, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [obj, i64, ['-', ['val->i64', s], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', obj], 8]],
                    [buf, i64, ['+', obj, 16]]
                ],
                ['call-void', "rt_write_all", fd, buf, slen]
            ]
        ],
        [
            routine,
            "rt_write_raw_cstr",
            [[fd, i64], [p, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[n, i64, 0]],
                [while, ['!=', [zext, i64, [load, i8, ['i64->ptr', p], n]], 0], ['set!', n, ['+', n, 1]]],
                ['call-void', "rt_write_all", fd, p, n]
            ]
        ],
        [
            routine,
            "rt_bt_scan_tbl",
            [[ret_addr, i64], [tbl, i64], [end_addr, i64], [best, ptr]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['==', tbl, 0], ['u>=', ret_addr, end_addr]], [ret]],
            [
                'let',
                [[best_start, i64, [load, i64, best, 0]], [best_name, i64, [load, i64, best, 8]], [cur, i64, tbl]],
                [
                    while,
                    ['!=', [load, i64, ['i64->ptr', cur], 0], 0],
                    [
                        'let',
                        [[name, i64, [load, i64, ['i64->ptr', cur], 0]], [clo, i64, [load, i64, ['i64->ptr', cur], 8]]],
                        [
                            'if',
                            ['!=', clo, 0],
                            [
                                'let',
                                [[fn_start, i64, [load, i64, ['i64->ptr', clo], 8]]],
                                [
                                    'if',
                                    ['and', ['u<', fn_start, ret_addr], ['u>', fn_start, best_start]],
                                    [progn, ['set!', best_start, fn_start], ['set!', best_name, name]]
                                ]
                            ],
                            [
                                'let',
                                [[bar_va, i64, [load, i64, ['i64->ptr', cur], 16]]],
                                [
                                    'if',
                                    ['and', ['!=', bar_va, 0], ['u<', bar_va, ret_addr], ['u>', bar_va, best_start]],
                                    [progn, ['set!', best_start, bar_va], ['set!', best_name, 0]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', cur, ['+', cur, 24]]
                ],
                [store, i64, best, 0, best_start],
                [store, i64, best, 8, best_name]
            ]
        ],
        [
            routine,
            "rt_bt_scan_tbl2",
            [[ret_addr, i64], [tbl, i64], [end_addr, i64], [best, ptr]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['==', tbl, 0], ['u>=', ret_addr, end_addr]], [ret]],
            [
                'let',
                [[best_start, i64, [load, i64, best, 0]], [best_name, i64, [load, i64, best, 8]], [cur, i64, tbl]],
                [
                    while,
                    ['!=', [load, i64, ['i64->ptr', cur], 0], 0],
                    [
                        'let',
                        [[name, i64, [load, i64, ['i64->ptr', cur], 0]], [fn_start, i64, [load, i64, ['i64->ptr', cur], 8]]],
                        [
                            'if',
                            ['and', ['!=', fn_start, 0], ['u<', fn_start, ret_addr], ['u>', fn_start, best_start]],
                            [progn, ['set!', best_start, fn_start], ['set!', best_name, ['if', ['==', name, 1], 0, name]]]
                        ]
                    ],
                    ['set!', cur, ['+', cur, 16]]
                ],
                [store, i64, best, 0, best_start],
                [store, i64, best, 8, best_name]
            ]
        ],
        [
            routine,
            "rt_bt_scan_any",
            [[ret_addr, i64], [tbl, i64], [end_addr, i64], [best, ptr]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['==', tbl, 0], ['u>=', ret_addr, end_addr]], [ret]],
            [
                'let',
                [[cur, i64, tbl]],
                [while, ['!=', [load, i64, ['i64->ptr', cur], 0], 0], ['set!', cur, ['+', cur, 24]]],
                [
                    'let',
                    [[magic, i64, [load, i64, ['i64->ptr', cur], 8]]],
                    [
                        'if',
                        ['==', magic, 1112817987],
                        [tailcall, "rt_bt_scan_tbl2", ret_addr, ['+', cur, 24], end_addr, best],
                        [
                            'if',
                            ['==', magic, 1112817986],
                            [tailcall, "rt_bt_scan_tbl", ret_addr, ['+', cur, 24], end_addr, best],
                            [tailcall, "rt_bt_scan_tbl", ret_addr, tbl, end_addr, best]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_print_backtrace",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [fp, i64, ['fp-get']],
                    [depth, i64, 0],
                    [printed, i64, 0],
                    [steps, i64, 0],
                    [tc, i64, ['tc-load', base]],
                    [aot_exp, i64, ['sym-addr', "xa_exports_table"]],
                    [aot_end, i64, ['sym-addr', "xa_init_program"]],
                    [best, ptr, [alloca, 16]]
                ],
                [
                    while,
                    ['and', ['u>=', fp, 4096], ['==', ['and', fp, 7], 0], ['<', depth, 24], ['<', steps, 4096]],
                    [
                        'let',
                        [[ret_addr, i64, [load, i64, ['i64->ptr', fp], 8]]],
                        [store, i64, best, 0, 0],
                        [store, i64, best, 8, 0],
                        ['call-void', "rt_bt_scan_any", ret_addr, aot_exp, aot_end, best],
                        [
                            'if',
                            ['!=', tc, 0],
                            [
                                'let',
                                [
                                    [jit_exp, i64, [load, i64, ['i64->ptr', ['+', tc, 296]], 0]],
                                    [jit_end, i64, [load, i64, ['i64->ptr', ['+', tc, 304]], 0]]
                                ],
                                ['if', ['!=', jit_exp, 0], ['call-void', "rt_bt_scan_any", ret_addr, jit_exp, jit_end, best]]
                            ]
                        ],
                        [
                            'let',
                            [[name, i64, [load, i64, best, 8]]],
                            [
                                'if',
                                ['!=', name, 0],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', printed, 0],
                                        [progn, ['set!', printed, 1], ['call-void', "rt_write_cstr", 2, [data, "rt_d_bt_hdr"]]]
                                    ],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_bt_at"]],
                                    ['call-void', "rt_write_raw_cstr", 2, name],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
                                    ['set!', depth, ['+', depth, 1]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[prev_fp, i64, [load, i64, ['i64->ptr', fp], 0]]],
                            [
                                'if',
                                ['or', ['u<=', prev_fp, fp], ['u>', ['-', prev_fp, fp], 16777216], ['!=', ['and', prev_fp, 7], 0]],
                                [break]
                            ],
                            ['set!', fp, prev_fp],
                            ['set!', steps, ['+', steps, 1]]
                        ]
                    ]
                ],
                [ret, printed]
            ]
        ],
        [
            routine,
            "rt_fatal_nl",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[obj, i64, ['-', ['val->i64', msg], 2]], [n, i64, [load, i64, ['i64->ptr', obj], 8]]],
                [
                    'if',
                    ['>', n, 0],
                    ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', obj], ['+', 15, n]]], 10], [ret]]
                ],
                ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]]
            ]
        ]
    ].

%% Core I/O and error-trap routines rt_restore_heap_regs and rt_fatal_str (part 1b of xa-air-rt-core-io-err-routines).
% local
xa_air_rt_core_io_err_part_1b() ->
    [
        [
            routine,
            "rt_restore_heap_regs",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [aarch64, [ret]],
                [
                    portable,
                    [
                        'let*',
                        [
                            [tc, i64, ['tc-load', base]],
                            [
                                sb_fp,
                                i64,
                                [
                                    'if',
                                    ['and', ['!=', tc, 0], ['!=', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 0]],
                                    [load, i64, ['i64->ptr', ['+', tc, 344]], 0],
                                    0
                                ]
                            ],
                            [ct, i64, ['if', ['!=', tc, 0], [load, i64, ['i64->ptr', ['+', tc, 208]], 0], 0]],
                            [
                                ct_fp,
                                i64,
                                ['if', ['and', ['u>=', ct, 4096], ['==', ['and', ct, 7], 0]], [load, i64, ['i64->ptr', ct], 8], 0]
                            ],
                            [cur_fp, i64, ['fp-get']],
                            [child_fp, i64, 0],
                            [stop0, i64, ['if', ['u>', sb_fp, cur_fp], sb_fp, 0]],
                            [
                                stop_fp,
                                i64,
                                ['if', ['and', ['u>', ct_fp, cur_fp], ['or', ['==', stop0, 0], ['u<', ct_fp, stop0]]], ct_fp, stop0]
                            ],
                            [steps, i64, 0]
                        ],
                        [
                            while,
                            [
                                'and',
                                ['u>=', cur_fp, 4096],
                                ['==', ['and', cur_fp, 7], 0],
                                ['<', steps, 65536],
                                ['or', ['==', stop_fp, 0], ['u<', cur_fp, stop_fp]]
                            ],
                            [
                                'let',
                                [[hdr, i64, [load, i64, ['i64->ptr', ['-', cur_fp, 8]], 0]]],
                                [
                                    'if',
                                    ['==', [shr, hdr, 8], 5921370],
                                    [
                                        'let*',
                                        [
                                            [q12, i64, ['and', [shr, hdr, 4], 15]],
                                            [q13, i64, ['and', hdr, 15]],
                                            [q12_ok, b1, ['or', ['==', q12, 0], ['and', ['>=', q12, 2], ['<=', q12, 6]]]],
                                            [q13_ok, b1, ['or', ['==', q13, 0], ['and', ['>=', q13, 2], ['<=', q13, 6]]]],
                                            [max_q, i64, ['if', ['>', q12, q13], q12, q13]]
                                        ],
                                        [
                                            'if',
                                            [
                                                'and',
                                                q12_ok,
                                                q13_ok,
                                                ['or', ['!=', q12, 0], ['!=', q13, 0]],
                                                ['or', ['==', q12, 0], ['!=', q12, q13]],
                                                ['!=', child_fp, 0],
                                                ['u>=', ['-', cur_fp, child_fp], ['+', [shl, max_q, 3], 8]]
                                            ],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['-', cur_fp, 8]], 0, 0],
                                                ['if', ['!=', q12, 0], ['hp-set', [load, i64, ['i64->ptr', ['-', cur_fp, [shl, q12, 3]]], 0]]],
                                                ['if', ['!=', q13, 0], ['hl-set', [load, i64, ['i64->ptr', ['-', cur_fp, [shl, q13, 3]]], 0]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[prev_fp, i64, [load, i64, ['i64->ptr', cur_fp], 0]]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['u<=', prev_fp, cur_fp],
                                        ['u>', ['-', prev_fp, cur_fp], 16777216],
                                        ['!=', ['and', prev_fp, 7], 0]
                                    ],
                                    [break]
                                ],
                                ['set!', child_fp, cur_fp],
                                ['set!', cur_fp, prev_fp],
                                ['set!', steps, ['+', steps, 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_fatal_str",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
            ['call-void', "rt_write_cstr", 2, msg],
            ['call-void', "rt_fatal_nl", msg],
            ['call-void', "rt_print_backtrace"],
            ['sys-void', exit_group, 1],
            [ret]
        ],
        [
            routine,
            "rt_fatal_str_plain",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
            ['call-void', "rt_write_cstr", 2, msg],
            ['call-void', "rt_fatal_nl", msg],
            ['call-void', "rt_print_backtrace"],
            ['sys-void', exit_group, 1],
            [ret]
        ],
        [routine, "rt_freeze_noop", nil, '->', nil, [attrs, noguard], [ret]],
        [routine, "rt_cli_noop_id", [[x, val]], '->', [val], [attrs, noguard], [ret, x]],
        [
            routine,
            "rt_apply_list_zero",
            [[clo, val], [args, val]],
            '->',
            [val],
            ['if', ['!=', ['val->i64', args], 7], [progn, ['call-void', "rt_err_arity"], [ret, [nil]]]],
            [tailcall, "rt_call_clo", clo, 0, 0]
        ],
        [
            routine,
            "rt_intern_t_only",
            [[buf, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sym_t_obj"]]]]],
                [store, i64, p, 0, 8216],
                [store, val, p, 8, [data, "rt_d_t"]],
                [store, i64, p, 16, 0],
                [store, i64, p, 24, 0],
                [ret, ['i64->val', ['or', ['ptr->i64', p], 3]]]
            ]
        ]
    ].

%% Core I/O and error-trap routines rt_type_name through rt_err_i64raw_ovf (part 2 of 4 of xa-air-rt-core-io-err-routines).
% local
xa_air_rt_core_io_err_part_2() ->
    [
        [
            routine,
            "rt_type_name",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[word, i64, ['val->i64', v]], [tag, i64, ['and', word, 7]]],
                ['if', ['or', ['==', tag, 0], ['==', tag, 6]], [ret, [data, "rt_d_type_int"]]],
                ['if', ['==', tag, 1], [ret, [data, "rt_d_type_pair"]]],
                ['if', ['==', tag, 2], [ret, [data, "rt_d_type_str"]]],
                ['if', ['==', tag, 3], [ret, [data, "rt_d_type_sym"]]],
                ['if', ['==', tag, 4], [ret, [data, "rt_d_type_fn"]]],
                [
                    'if',
                    ['==', tag, 5],
                    [
                        'if',
                        ['u<', word, 4096],
                        [ret, [data, "rt_d_type_obj"]],
                        [
                            'let',
                            [[kind, i64, ['and', [load, i64, ['i64->ptr', ['-', word, 5]], 0], 248]]],
                            ['if', ['==', kind, 104], [ret, [data, "rt_d_type_vec"]]],
                            ['if', ['==', kind, 88], [ret, [data, "rt_d_type_f32v"]]],
                            ['if', ['==', kind, 136], [ret, [data, "rt_d_type_i64v"]]],
                            ['if', ['==', kind, 168], [ret, [data, "rt_d_type_map"]]],
                            ['if', ['==', kind, 184], [ret, [data, "rt_d_type_i32v"]]],
                            ['if', ['==', kind, 200], [ret, [data, "rt_d_type_slice"]]],
                            ['if', ['==', kind, 208], [ret, [data, "rt_d_type_strbuf"]]],
                            ['if', ['==', kind, 64], [ret, [data, "rt_d_type_eb"]]],
                            ['if', ['==', kind, 96], [ret, [data, "rt_d_type_mb"]]],
                            ['if', ['==', kind, 216], [ret, [data, "rt_d_type_f64"]]],
                            ['if', ['==', kind, 248], [ret, [data, "rt_d_type_u8v"]]],
                            ['if', ['==', kind, 56], [ret, [data, "rt_d_type_f64v"]]],
                            ['if', ['==', kind, 72], [ret, [data, "rt_d_type_pid"]]],
                            ['if', ['or', ['==', kind, 120], ['==', kind, 152]], [ret, [data, "rt_d_type_struct"]]],
                            [ret, [data, "rt_d_type_obj"]]
                        ]
                    ]
                ],
                [ret, [data, "rt_d_type_nil"]]
            ]
        ],
        [
            routine,
            "rt_err_pair",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_pair"]]
        ],
        [
            routine,
            "rt_err_pair_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_pair"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_err_not_num",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_not_num"]]
        ],
        [
            routine,
            "rt_err_not_str",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_not_str"]]
        ],
        [
            routine,
            "rt_err_not_vec",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_not_vec"]]
        ],
        [
            routine,
            "rt_div_zero",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_div_zero"]]
        ],
        [
            routine,
            "rt_prim_oob",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_oob"]]
        ],
        [
            routine,
            "rt_prim_oob_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_prim_oob"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_err_str_big",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_str_big"]]
        ],
        [
            routine,
            "rt_err_str_big_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_str_big"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_err_arity",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_arity"]]
        ],
        [
            routine,
            "rt_err_notfn",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_notfn"]]
        ],
        [
            routine,
            "rt_gc_oom",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_gc_oom"]]
        ],
        [
            routine,
            "rt_sb_stack_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_stk_ovf"]]
        ],
        [
            routine,
            "rt_err_user",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_user"]]
        ],
        [
            routine,
            "rt_err_type",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_type"]]
        ],
        [
            routine,
            "rt_err_type_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_type"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_err_not_str_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_str"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_err_not_num_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_num"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_err_i64raw_ovf",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_i64raw_ovf"]]
        ]
    ].

%% Core I/O and error-trap routines rt_err_i64_msg through rt_clo_name (part 3 of 4 of xa-air-rt-core-io-err-routines).
% local
xa_air_rt_core_io_err_part_3() ->
    [
        [
            routine,
            "rt_err_i64_msg",
            [[w, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 6], [ret, [data, "rt_d_msg_i64ovf"]]],
                ['if', ['==', tg, 0], [ret, [data, "rt_d_msg_i64ty_int"]]],
                ['if', ['==', tg, 1], [ret, [data, "rt_d_msg_i64ty_pair"]]],
                ['if', ['==', tg, 2], [ret, [data, "rt_d_msg_i64ty_str"]]],
                ['if', ['==', tg, 3], [ret, [data, "rt_d_msg_i64ty_sym"]]],
                ['if', ['==', tg, 4], [ret, [data, "rt_d_msg_i64ty_fn"]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'if',
                        ['u<', w, 4096],
                        [ret, [data, "rt_d_msg_i64ty_obj"]],
                        [
                            'let',
                            [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                            ['if', ['==', sub, 104], [ret, [data, "rt_d_msg_i64ty_vec"]]],
                            ['if', ['==', sub, 88], [ret, [data, "rt_d_msg_i64ty_f32v"]]],
                            ['if', ['==', sub, 136], [ret, [data, "rt_d_msg_i64ty_i64v"]]],
                            ['if', ['==', sub, 168], [ret, [data, "rt_d_msg_i64ty_map"]]],
                            ['if', ['==', sub, 184], [ret, [data, "rt_d_msg_i64ty_i32v"]]],
                            ['if', ['==', sub, 200], [ret, [data, "rt_d_msg_i64ty_slice"]]],
                            ['if', ['==', sub, 96], [ret, [data, "rt_d_type_mb"]]],
                            ['if', ['==', sub, 216], [ret, [data, "rt_d_msg_i64ty_f64"]]],
                            ['if', ['==', sub, 248], [ret, [data, "rt_d_msg_i64ty_u8v"]]],
                            ['if', ['==', sub, 56], [ret, [data, "rt_d_msg_i64ty_f64v"]]],
                            ['if', ['==', sub, 72], [ret, [data, "rt_d_msg_i64ty_pid"]]],
                            ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [ret, [data, "rt_d_msg_i64ty_struct"]]],
                            [ret, [data, "rt_d_msg_i64ty_obj"]]
                        ]
                    ]
                ],
                [ret, [data, "rt_d_msg_i64ty_nil"]]
            ]
        ],
        [
            routine,
            "rt_err_i64_val",
            [[w, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [call, "rt_err_i64_msg", w]]
        ],
        [
            routine,
            "rt_sb_cap_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_sb_cap"]]
        ],
        [
            routine,
            "rt_sandbox_fuel_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_fuel"]]
        ],
        [
            routine,
            "rt_sb_charge",
            [[cost, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                    [
                        'let',
                        [[cur, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]]],
                        [
                            'if',
                            ['<', cur, cost],
                            [
                                progn,
                                [store, i64, ['i64->ptr', ['+', tc, 328]], 0, -1],
                                ['call-void', "rt_sandbox_fuel_err"],
                                [ret]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 328]], 0, ['-', cur, cost]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_err_catch_depth",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_catch_depth"]]
        ],
        [routine, "rt_rem_slot", [[slot_addr, i64], [vw, i64]], '->', nil, [attrs, noguard], [ret]],
        [routine, "rt_arena_unwind_to", [[fp, i64], [cb, i64]], '->', nil, [attrs, noguard], [ret]],
        [
            routine,
            "rt_val_to_i64",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [ret, [sar, w, 3]]
            ]
        ],
        [
            routine,
            "rt_val_to_raw_i64",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_val_to_i64", x]
        ],
        [
            routine,
            "rt_i64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [shl, x, 3]]],
                ['if', ['!=', [sar, s, 3], x], [progn, ['call-void', "rt_err_i64raw_ovf"], [ret, [nil]]]],
                [ret, ['i64->val', s]]
            ]
        ],
        [
            routine,
            "rt_err_expects",
            [[pfx, val], [w, i64]],
            '->',
            nil,
            [attrs, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            [
                'let',
                [[pw, i64, ['val->i64', pfx]]],
                ['if', ['or', ['!=', ['and', pw, 7], 2], ['u<', pw, 4096]], [tailcall, "rt_err_type"]],
                [
                    'let*',
                    [
                        [hdr, i64, [load, i64, ['i64->ptr', ['-', pw, 2]], 0]],
                        [totb, i64, [shr, hdr, 8]],
                        [slen, i64, [load, i64, ['i64->ptr', ['+', pw, 6]], 0]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', hdr, 255], 16],
                            ['!=', ['and', totb, 7], 0],
                            ['u>', slen, 256],
                            ['u<', totb, ['+', slen, 16]]
                        ],
                        [tailcall, "rt_err_type"]
                    ],
                    [
                        'let*',
                        [
                            [ty, val, [call, "rt_type_name", ['i64->val', w]]],
                            [m1, val, [call, "rt_str_append2", pfx, ty]],
                            [m2, val, [call, "rt_str_append2", m1, [data, "rt_d_nl"]]]
                        ],
                        [tailcall, "rt_fatal_str", m2]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_clo_name_in_table",
            [[w, i64], [tbl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, tbl]],
                ['if', ['==', cur, 0], [ret, 0]],
                [
                    while,
                    ['!=', [load, i64, ['i64->ptr', cur], 0], 0],
                    [
                        'if',
                        ['==', ['+', [load, i64, ['i64->ptr', cur], 8], 4], w],
                        [ret, [load, i64, ['i64->ptr', cur], 0]]
                    ],
                    ['set!', cur, ['+', cur, 24]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_clo_name",
            [[clo, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [w, i64, ['val->i64', clo]],
                    [name, i64, [call, "rt_clo_name_in_table", w, ['sym-addr', "xa_exports_table"]]],
                    [tc, i64, ['tc-load', base]]
                ],
                [
                    'if',
                    ['and', ['==', name, 0], ['!=', tc, 0]],
                    [
                        progn,
                        ['set!', name, [call, "rt_clo_name_in_table", w, [load, i64, ['i64->ptr', ['+', tc, 296]], 0]]],
                        [
                            'let',
                            [[node, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                            [
                                while,
                                ['and', ['==', name, 0], ['!=', node, 0]],
                                [
                                    'set!',
                                    name,
                                    [call, "rt_clo_name_in_table", w, [load, i64, ['i64->ptr', ['+', node, 33554376]], 0]]
                                ],
                                ['set!', node, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[nm, val, [data, "rt_d_type_fn"]]],
                    [
                        'if',
                        ['!=', name, 0],
                        [
                            'let',
                            [[n, i64, 0]],
                            [while, ['!=', [zext, i64, [load, i8, ['i64->ptr', name], n]], 0], ['set!', n, ['+', n, 1]]],
                            [
                                'if',
                                ['>', n, 0],
                                [
                                    progn,
                                    ['set!', nm, [call, "rt_str_alloc", n]],
                                    [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', nm], 2], 16]], ['i64->ptr', name], n]
                                ]
                            ]
                        ]
                    ],
                    [ret, nm]
                ]
            ]
        ]
    ].

%% Core I/O and error-trap routines rt_core_fmt_u64 through rt_err_len_type (part 4 of 4 of xa-air-rt-core-io-err-routines).
% local
xa_air_rt_core_io_err_part_4() ->
    [
        [
            routine,
            "rt_core_fmt_u64",
            [[u, i64]],
            '->',
            [val],
            [
                'let',
                [[buf_i, i64, ['ptr->i64', [alloca, 24]]], [i, i64, 24], [v, i64, u]],
                [
                    'if',
                    ['==', v, 0],
                    [progn, ['set!', i, 23], [store, i8, ['i64->ptr', buf_i], 23, [trunc, i8, 48]]],
                    [
                        while,
                        ['!=', v, 0],
                        [
                            'let',
                            [[q, i64, [udiv, v, 10]], [r, i64, [urem, v, 10]]],
                            ['set!', i, ['-', i, 1]],
                            [store, i8, ['i64->ptr', buf_i], i, [trunc, i8, ['+', 48, r]]],
                            ['set!', v, q]
                        ]
                    ]
                ],
                [
                    'let*',
                    [[n, i64, ['-', 24, i]], [s, val, [call, "rt_str_alloc", n]]],
                    [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', s], 2], 16]], ['i64->ptr', ['+', buf_i, i]], n],
                    [ret, s]
                ]
            ]
        ],
        [
            routine,
            "rt_err_arity_clo",
            [[clo, val], [got, i64]],
            '->',
            nil,
            [attrs, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            [
                'let',
                [[w, i64, ['val->i64', clo]]],
                [
                    'if',
                    ['or', ['!=', ['and', w, 7], 4], ['u<', w, 4096], ['u>', got, 1030]],
                    [tailcall, "rt_err_arity"]
                ],
                [
                    'let*',
                    [
                        [hdr, i64, [load, i64, ['i64->ptr', ['-', w, 4]], 0]],
                        [totb, i64, [shr, hdr, 8]],
                        [ar, i64, [load, i64, ['i64->ptr', ['+', w, 12]], 0]],
                        [nenv, i64, [load, i64, ['i64->ptr', ['+', w, 20]], 0]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', hdr, 255], 32],
                            ['!=', ['and', totb, 7], 0],
                            ['u>', ar, 1030],
                            [
                                'not',
                                [
                                    'or',
                                    ['and', ['==', totb, 32], ['==', nenv, 0]],
                                    ['and', ['>=', totb, 40], ['u<=', nenv, 67108864], ['==', totb, ['+', 40, [shl, nenv, 3]]]]
                                ]
                            ]
                        ],
                        [tailcall, "rt_err_arity"]
                    ],
                    [
                        'let',
                        [[nm, val, [call, "rt_clo_name", clo]]],
                        [
                            'let*',
                            [
                                [m1, val, [call, "rt_str_append2", [data, "rt_d_ar_pfx"], nm]],
                                [m2, val, [call, "rt_str_append2", m1, [data, "rt_d_ar_expects"]]],
                                [m3, val, [call, "rt_str_append2", m2, [call, "rt_core_fmt_u64", ar]]],
                                [m4, val, [call, "rt_str_append2", m3, [data, "rt_d_ar_arg"]]],
                                [m5, val, ['if', ['==', ar, 1], m4, [call, "rt_str_append2", m4, [data, "rt_d_ar_s"]]]],
                                [m6, val, [call, "rt_str_append2", m5, [data, "rt_d_ar_got"]]],
                                [m7, val, [call, "rt_str_append2", m6, [call, "rt_core_fmt_u64", got]]],
                                [m8, val, [call, "rt_str_append2", m7, [data, "rt_d_nl"]]]
                            ],
                            [tailcall, "rt_fatal_str", m8]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_err_len_type",
            [[x, val]],
            '->',
            nil,
            [attrs, noreturn],
            [tailcall, "rt_err_expects", [data, "rt_d_ef_len"], ['val->i64', x]]
        ]
    ].

%% Returns M4a core low-level write helpers, fatal/type/arity/OOB error traps, and stub GC/arena/i64 helpers.
xa_air_rt_core_io_err_routines() ->
    _Th1 = xa_air_rt_core_io_err_part_4(),
    _Th2 = xa_append_fast(xa_air_rt_core_io_err_part_3(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_core_io_err_part_2(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_core_io_err_part_1b(), _Th3),
    xa_append_fast(xa_air_rt_core_io_err_part_1(), _Th4).

%% Core allocator and copying-GC routines rt_alloc through rt_gc_sweep_syms (part 1 of 2 of xa-air-rt-core-gc-routines).
% local
xa_air_rt_core_gc_part_1() ->
    [
        [
            routine,
            "rt_alloc",
            [[nbytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', ['-', nbytes, 1], 536870911], [tailcall, "rt_alloc_slow", nbytes]],
            [
                'let*',
                [[sz, i64, ['and', ['+', nbytes, 7], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, sz]]],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [progn, ['hp-set', nxt], [ret, cur]],
                    [tailcall, "rt_alloc_slow", sz]
                ]
            ]
        ],
        [
            routine,
            "rt_alloc_slow",
            [[nbytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', nbytes, 536870912], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
            [
                'let*',
                [
                    [sz, i64, ['if', ['==', nbytes, 0], 8, ['and', ['+', nbytes, 7], -8]]],
                    [p, i64, ['hp-get']],
                    [np, i64, ['+', p, sz]]
                ],
                [
                    'if',
                    ['not', ['and', ['u>=', np, p], ['u<=', np, ['hl-get']]]],
                    [
                        progn,
                        ['call-void', "rt_gc_entry"],
                        ['set!', p, ['hp-get']],
                        ['set!', np, ['+', p, sz]],
                        [
                            'if',
                            ['not', ['and', ['u>=', np, p], ['u<=', np, ['hl-get']]]],
                            [
                                progn,
                                ['call-void', "rt_gc_grow_for", sz],
                                ['set!', p, ['hp-get']],
                                ['set!', np, ['+', p, sz]],
                                [
                                    'if',
                                    ['not', ['and', ['u>=', np, p], ['u<=', np, ['hl-get']]]],
                                    [progn, ['call-void', "rt_gc_oom"], [ret, 0]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['hp-set', np],
                [ret, p]
            ]
        ],
        [
            routine,
            "rt_gc_copy",
            [[v, i64], [from_s, i64], [from_e, i64], [to_ptr_slot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', v, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', v, 7]], [ret, v]],
                [
                    'let',
                    [[obj, i64, ['and', v, -8]]],
                    ['if', ['or', ['u<', obj, from_s], ['u>=', obj, from_e]], [ret, v]],
                    [
                        'let*',
                        [[op, ptr, ['i64->ptr', obj]], [hdr, i64, [load, i64, op, 0]]],
                        ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg]]],
                        [
                            'let*',
                            [
                                [totb, i64, [shr, hdr, 8]],
                                [tp, ptr, ['i64->ptr', to_ptr_slot]],
                                [dst, i64, [load, i64, tp, 0]],
                                [dp, ptr, ['i64->ptr', dst]]
                            ],
                            [store, i64, tp, 0, ['+', dst, totb]],
                            [
                                'if',
                                ['==', totb, 24],
                                [
                                    progn,
                                    [store, i64, dp, 0, hdr],
                                    [store, i64, dp, 8, [load, i64, op, 8]],
                                    [store, i64, dp, 16, [load, i64, op, 16]]
                                ],
                                [memcpy, dp, op, totb]
                            ],
                            [store, i64, op, 0, ['or', dst, 1]],
                            [ret, ['or', dst, tg]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_gc_scan_range",
            [[start_i, i64], [end_i, i64], [from_s, i64], [from_e, i64], [to_ptr_slot, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cur, i64, start_i]],
                [
                    while,
                    ['u<', cur, end_i],
                    [
                        'let',
                        [[old_v, i64, [load, i64, ['i64->ptr', cur], 0]]],
                        [
                            'if',
                            ['and', ['!=', ['and', old_v, 7], 0], ['!=', old_v, 7]],
                            [
                                'let',
                                [[new_v, i64, [call, "rt_gc_copy", old_v, from_s, from_e, to_ptr_slot]]],
                                ['if', ['!=', new_v, old_v], [store, i64, ['i64->ptr', cur], 0, new_v]]
                            ]
                        ]
                    ],
                    ['set!', cur, ['+', cur, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_gc_scan_obj",
            [[p, i64], [from_s, i64], [from_e, i64], [to_ptr_slot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [pp, ptr, ['i64->ptr', p]],
                    [hdr, i64, [load, i64, pp, 0]],
                    [sub, i64, ['and', hdr, 248]],
                    [totb, i64, [shr, hdr, 8]]
                ],
                [
                    'if',
                    ['==', sub, 8],
                    [
                        'let',
                        [[a, i64, [load, i64, pp, 8]], [b, i64, [load, i64, pp, 16]]],
                        [
                            'if',
                            ['and', ['!=', ['and', a, 7], 0], ['!=', a, 7]],
                            [
                                'let',
                                [[na, i64, [call, "rt_gc_copy", a, from_s, from_e, to_ptr_slot]]],
                                ['if', ['!=', na, a], [store, i64, pp, 8, na]]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['!=', ['and', b, 7], 0], ['!=', b, 7]],
                            [
                                'let',
                                [[nb, i64, [call, "rt_gc_copy", b, from_s, from_e, to_ptr_slot]]],
                                ['if', ['!=', nb, b], [store, i64, pp, 16, nb]]
                            ]
                        ],
                        [ret, ['+', p, 24]]
                    ]
                ],
                [
                    'let',
                    [[next, i64, ['+', p, totb]]],
                    ['if', ['==', sub, 16], [ret, next]],
                    [
                        'if',
                        ['==', sub, 104],
                        [
                            'let',
                            [[n, i64, [load, i64, pp, 8]]],
                            [
                                'call-void',
                                "rt_gc_scan_range",
                                ['+', p, 16],
                                ['+', p, ['+', 16, [shl, n, 3]]],
                                from_s,
                                from_e,
                                to_ptr_slot
                            ],
                            [ret, next]
                        ]
                    ],
                    [
                        'if',
                        ['==', sub, 32],
                        [
                            progn,
                            ['call-void', "rt_gc_scan_range", ['+', p, 32], next, from_s, from_e, to_ptr_slot],
                            [ret, next]
                        ]
                    ],
                    [
                        'if',
                        ['!=', ['and', [shr, 38306088, [shr, sub, 3]], 1], 0],
                        ['call-void', "rt_gc_scan_range", ['+', p, 8], ['+', p, 16], from_s, from_e, to_ptr_slot],
                        [
                            'if',
                            ['==', sub, 168],
                            ['call-void', "rt_gc_scan_range", ['+', p, 16], ['+', p, 24], from_s, from_e, to_ptr_slot],
                            [
                                'if',
                                ['==', sub, 232],
                                ['call-void', "rt_gc_scan_range", ['+', p, 16], next, from_s, from_e, to_ptr_slot]
                            ]
                        ]
                    ],
                    [ret, next]
                ]
            ]
        ],
        [
            routine,
            "rt_gc_sweep_syms",
            [[tc, i64], [from_s, i64], [from_e, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[prev_addr, i64, ['+', tc, 104]], [cur, i64, ['tc-load', 'weak-sym-head']]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', ['+', cur, 24]], 0]]],
                        [
                            'if',
                            ['and', ['u>=', cur, from_s], ['u<', cur, from_e]],
                            [
                                'let',
                                [[hdr, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                [
                                    'if',
                                    ['!=', ['and', hdr, 1], 0],
                                    [
                                        'let',
                                        [[moved, i64, ['-', hdr, 1]]],
                                        [store, i64, ['i64->ptr', prev_addr], 0, moved],
                                        [store, i64, ['i64->ptr', ['+', moved, 24]], 0, nxt],
                                        ['set!', prev_addr, ['+', moved, 24]]
                                    ],
                                    [store, i64, ['i64->ptr', prev_addr], 0, nxt]
                                ]
                            ],
                            ['set!', prev_addr, ['+', cur, 24]]
                        ],
                        ['set!', cur, nxt]
                    ]
                ]
            ]
        ]
    ].

%% Core allocator and copying-GC routines rt_gc_run through rt_gc_grow_for (part 2 of 2 of xa-air-rt-core-gc-routines).
% local
xa_air_rt_core_gc_part_2() ->
    [
        [
            routine,
            "rt_gc_run",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [from_s, i64, ['tc-load', 'nursery-start']],
                    [from_e, i64, ['tc-load', 'nursery-end']],
                    [sz0, i64, ['tc-load', 'nursery-size']],
                    [sz, i64, ['if', ['==', sz0, 0], ['if', ['u>', from_e, from_s], ['-', from_e, from_s], 65536], sz0]],
                    [to_s, i64, ['tc-load', 'old-alt-start']],
                    [to_e, i64, ['tc-load', 'old-alt-end']]
                ],
                [
                    'if',
                    ['or', ['==', to_s, 0], ['u<', ['-', to_e, to_s], sz]],
                    [
                        progn,
                        ['if', ['and', ['!=', to_s, 0], ['u>', to_e, to_s]], ['sys-void', munmap, to_s, ['-', to_e, to_s]]],
                        [
                            'let',
                            [[m, i64, [sys, mmap, 0, sz, 3, 34, -1, 0]]],
                            ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                            ['set!', to_s, m],
                            ['set!', to_e, ['+', m, sz]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[to_slot, i64, ['+', tc, 56]]],
                    [store, i64, ['i64->ptr', to_slot], 0, to_s],
                    [
                        'if',
                        ['!=', from_s, 0],
                        [
                            progn,
                            [
                                'let',
                                [[cur_fp, i64, ['fp-get']]],
                                [
                                    while,
                                    ['and', ['!=', cur_fp, 0], ['==', ['and', cur_fp, 7], 0]],
                                    [
                                        'let',
                                        [[nslots, i64, [load, i64, ['i64->ptr', ['-', cur_fp, 8]], 0]]],
                                        [
                                            'if',
                                            ['and', ['>', nslots, 0], ['<', nslots, 65536]],
                                            [
                                                'let',
                                                [[s_beg, i64, ['-', cur_fp, ['*', ['+', nslots, 1], 8]]], [s_end, i64, ['-', cur_fp, 8]]],
                                                ['call-void', "rt_gc_scan_range", s_beg, s_end, from_s, from_e, to_slot]
                                            ]
                                        ]
                                    ],
                                    ['set!', cur_fp, [load, i64, ['i64->ptr', cur_fp], 0]]
                                ]
                            ],
                            [
                                'let',
                                [[seg, i64, ['tc-load', 'ffi-saved-fp']]],
                                [
                                    while,
                                    ['and', ['!=', seg, 0], ['==', ['and', seg, 7], 0]],
                                    [
                                        'let',
                                        [[sfp, i64, [load, i64, ['i64->ptr', seg], 8]]],
                                        [
                                            while,
                                            ['and', ['!=', sfp, 0], ['==', ['and', sfp, 7], 0]],
                                            [
                                                'let',
                                                [[nslots, i64, [load, i64, ['i64->ptr', ['-', sfp, 8]], 0]]],
                                                [
                                                    'if',
                                                    ['and', ['>', nslots, 0], ['<', nslots, 65536]],
                                                    [
                                                        'let',
                                                        [[s_beg, i64, ['-', sfp, ['*', ['+', nslots, 1], 8]]], [s_end, i64, ['-', sfp, 8]]],
                                                        ['call-void', "rt_gc_scan_range", s_beg, s_end, from_s, from_e, to_slot]
                                                    ]
                                                ]
                                            ],
                                            ['set!', sfp, [load, i64, ['i64->ptr', sfp], 0]]
                                        ]
                                    ],
                                    ['set!', seg, [load, i64, ['i64->ptr', seg], 0]]
                                ]
                            ],
                            ['call-void', "rt_gc_scan_range", ['+', tc, 232], ['+', tc, 264], from_s, from_e, to_slot],
                            ['call-void', "rt_gc_scan_range", ['+', tc, 65480], ['+', tc, 65488], from_s, from_e, to_slot],
                            [
                                'let',
                                [
                                    [jrs, i64, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
                                    [jre, i64, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]]
                                ],
                                [
                                    'if',
                                    ['and', ['!=', jrs, 0], ['u<', jrs, jre]],
                                    ['call-void', "rt_gc_scan_range", jrs, jre, from_s, from_e, to_slot]
                                ]
                            ],
                            [
                                'let',
                                [[eargc, i64, ['tc-load', 'extra-argc']]],
                                [
                                    'if',
                                    ['>', eargc, 0],
                                    [
                                        'call-void',
                                        "rt_gc_scan_range",
                                        ['+', tc, 512],
                                        ['+', tc, ['+', 512, ['*', eargc, 8]]],
                                        from_s,
                                        from_e,
                                        to_slot
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[scan, i64, to_s]],
                                [
                                    while,
                                    ['u<', scan, [load, i64, ['i64->ptr', to_slot], 0]],
                                    ['set!', scan, [call, "rt_gc_scan_obj", scan, from_s, from_e, to_slot]]
                                ]
                            ],
                            ['call-void', "rt_gc_sweep_syms", tc, from_s, from_e]
                        ]
                    ],
                    [
                        'let',
                        [[new_hp, i64, [load, i64, ['i64->ptr', to_slot], 0]]],
                        ['tc-store', 'nursery-start', to_s],
                        ['tc-store', 'nursery-end', to_e],
                        ['tc-store', 'nursery-size', ['-', to_e, to_s]],
                        ['tc-store', 'old-alt-start', from_s],
                        ['tc-store', 'old-alt-end', from_e],
                        ['tc-store', 'gc-minor-cnt', ['+', ['tc-load', 'gc-minor-cnt'], 1]],
                        ['tc-store', 'gc-bytes-live', ['-', new_hp, to_s]],
                        ['hp-set', new_hp],
                        ['hl-set', to_e]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_gc_grow_for",
            [[nbytes, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [cur_s, i64, ['tc-load', 'nursery-start']],
                    [cur_e, i64, ['tc-load', 'nursery-end']],
                    [cur_hp, i64, ['hp-get']],
                    [live, i64, ['if', ['and', ['!=', cur_s, 0], ['u>=', cur_hp, cur_s]], ['-', cur_hp, cur_s], 0]],
                    [need, i64, ['+', live, nbytes]],
                    [cur_sz, i64, ['if', ['and', ['!=', cur_s, 0], ['u>', cur_e, cur_s]], ['-', cur_e, cur_s], 65536]],
                    [new_sz, i64, ['if', ['u<', cur_sz, 65536], 65536, cur_sz]]
                ],
                [
                    while,
                    ['u<', new_sz, need],
                    ['if', ['u>=', new_sz, 2147483648], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                    ['set!', new_sz, [shl, new_sz, 1]]
                ],
                [
                    'let',
                    [[alt_s, i64, ['tc-load', 'old-alt-start']], [alt_e, i64, ['tc-load', 'old-alt-end']]],
                    [
                        'if',
                        ['and', ['!=', alt_s, 0], ['u>', alt_e, alt_s]],
                        [
                            progn,
                            ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]],
                            ['tc-store', 'old-alt-start', 0],
                            ['tc-store', 'old-alt-end', 0]
                        ]
                    ]
                ],
                [
                    'let',
                    [[m, i64, [sys, mmap, 0, new_sz, 3, 34, -1, 0]]],
                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                    [
                        'if',
                        ['==', cur_s, 0],
                        [
                            progn,
                            ['tc-store', 'nursery-start', m],
                            ['tc-store', 'nursery-end', ['+', m, new_sz]],
                            ['tc-store', 'nursery-size', new_sz],
                            ['hp-set', m],
                            ['hl-set', ['+', m, new_sz]]
                        ],
                        [
                            progn,
                            ['tc-store', 'old-alt-start', m],
                            ['tc-store', 'old-alt-end', ['+', m, new_sz]],
                            ['call-void', "rt_gc_entry"]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Returns M4a core noguard copying-GC routines (rt_alloc, rt_alloc_slow, copy, scan, sweep, run, grow_for).
xa_air_rt_core_gc_routines() ->
    _Th1 = xa_air_rt_core_gc_part_2(),
    xa_append_fast(xa_air_rt_core_gc_part_1(), _Th1).

%% Core number and predicate routines rt_add2 through rt_b_fx_ge (part 1 of 3 of xa-air-rt-core-num-routines).
% local
xa_air_rt_core_num_part_1() ->
    [
        [
            routine,
            "rt_add2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['i64->val', ['+', wa, wb]]]
            ]
        ],
        [
            routine,
            "rt_sub2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['i64->val', ['-', wa, wb]]]
            ]
        ],
        [
            routine,
            "rt_mul2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['i64->val', ['*', [sar, wa, 3], wb]]]
            ]
        ],
        [
            routine,
            "rt_div2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['==', wb, 0], [progn, ['call-void', "rt_div_zero"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [ax, i64, [sar, wa, 3]],
                        [bx, i64, [sar, wb, 3]],
                        [q, i64, [sdiv, ax, bx]],
                        [r, i64, [srem, ax, bx]]
                    ],
                    ['if', ['and', ['!=', r, 0], ['<', ['xor', r, bx], 0]], ['set!', q, ['-', q, 1]]],
                    [ret, ['i64->val', [shl, q, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_mod2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['==', wb, 0], [progn, ['call-void', "rt_div_zero"], [ret, [nil]]]],
                [
                    'let*',
                    [[ax, i64, [sar, wa, 3]], [bx, i64, [sar, wb, 3]], [r, i64, [srem, ax, bx]]],
                    ['if', ['and', ['!=', r, 0], ['<', ['xor', r, bx], 0]], ['set!', r, ['+', r, bx]]],
                    [ret, ['i64->val', [shl, r, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_lt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['if', ['<', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_gt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['if', ['>', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_le",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['if', ['<=', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_ge",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['if', ['>=', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_num_eq",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['!=', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [ret, ['if', ['==', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_add",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_add2", a, b]
        ],
        [
            routine,
            "rt_b_fx_sub",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_sub2", a, b]
        ],
        [
            routine,
            "rt_b_fx_mul",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_mul2", a, b]
        ],
        [
            routine,
            "rt_b_fx_div",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_div2", a, b]
        ],
        [
            routine,
            "rt_b_fx_mod",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_mod2", a, b]
        ],
        [
            routine,
            "rt_b_fx_lt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_b_lt", a, b]
        ],
        [
            routine,
            "rt_b_fx_gt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_b_gt", a, b]
        ],
        [
            routine,
            "rt_b_fx_le",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_b_le", a, b]
        ],
        [
            routine,
            "rt_b_fx_ge",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_b_ge", a, b]
        ]
    ].

%% Core number and predicate routines rt_b_fx_eq through rt_b_add (part 2 of 3 of xa-air-rt-core-num-routines).
% local
xa_air_rt_core_num_part_2() ->
    [
        [
            routine,
            "rt_b_fx_eq",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_b_num_eq", a, b]
        ],
        [
            routine,
            "rt_b_fxand",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_err_not_num_val"]],
                [ret, ['i64->val', ['and', wa, wb]]]
            ]
        ],
        [
            routine,
            "rt_b_fxor",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_err_not_num_val"]],
                [ret, ['i64->val', ['or', wa, wb]]]
            ]
        ],
        [
            routine,
            "rt_b_fxxor",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_err_not_num_val"]],
                [ret, ['i64->val', ['xor', wa, wb]]]
            ]
        ],
        [
            routine,
            "rt_b_fxshl",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_err_not_num_val"]],
                [ret, ['i64->val', [shl, wa, [sar, wb, 3]]]]
            ]
        ],
        [
            routine,
            "rt_b_fxshr",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_err_not_num_val"]],
                [ret, ['i64->val', [shl, [sar, [sar, wa, 3], [sar, wb, 3]], 3]]]
            ]
        ],
        [
            routine,
            "rt_b_fxmulhi",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_err_not_num_val"]],
                [ret, ['fix-word', ['and', [shl, [mulh, wa, wb], 1], -8]]]
            ]
        ],
        [
            routine,
            "rt_b_numberp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', ['val->i64', x], 7]]],
                [ret, ['if', ['or', ['==', tg, 0], ['==', tg, 6]], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_null",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard, [entry, "rt_b_not"]],
            [ret, ['if', ['==', ['val->i64', x], 7], ['$alien:sym:true'], [nil]]]
        ],
        [
            routine,
            "rt_b_pairp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['if', ['==', ['and', ['val->i64', x], 7], 1], ['$alien:sym:true'], [nil]]]
        ],
        [
            routine,
            "rt_b_symbolp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['if', ['==', ['and', ['val->i64', x], 7], 3], ['$alien:sym:true'], [nil]]]
        ],
        [
            routine,
            "rt_b_stringp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['if', ['==', ['and', ['val->i64', x], 7], 2], ['$alien:sym:true'], [nil]]]
        ],
        [
            routine,
            "rt_b_functionp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['if', ['==', ['and', ['val->i64', x], 7], 4], ['$alien:sym:true'], [nil]]]
        ],
        [
            routine,
            "rt_b_vecp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    'let',
                    [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                    [
                        ret,
                        ['if', ['or', ['==', sub, 104], ['==', sub, 120], ['==', sub, 152]], ['$alien:sym:true'], [nil]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_eq",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['if', ['==', ['val->i64', a], ['val->i64', b]], ['$alien:sym:true'], [nil]]]
        ],
        [
            routine,
            "rt_variadic_arg",
            [[args, val], [argv, i64], [i, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['val->i64', args], 7], [ret, [loadx, val, ['i64->ptr', argv], i, 8, 0]]],
            [ret, [loadx, val, ['i64->ptr', ['-', ['val->i64', args], 5]], i, 8, 16]]
        ],
        [
            routine,
            "rt_variadic_f64p",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, 0]],
                [ret, ['if', ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_b_add",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[acc, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [[w, i64, ['val->i64', [loadx, val, argv, i, 8, 0]]]],
                        ['if', ['!=', ['and', w, 7], 0], [tailcall, "rt_variadic_add", [nil], argc, ['ptr->i64', argv]]],
                        [
                            'let',
                            [[s, i64, ['+', acc, w]]],
                            [
                                'if',
                                ['<', ['and', ['xor', s, acc], ['xor', s, w]], 0],
                                [tailcall, "rt_variadic_add", [nil], argc, ['ptr->i64', argv]]
                            ],
                            ['set!', acc, s],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ],
                [ret, ['i64->val', acc]]
            ]
        ]
    ].

%% Core number and predicate routines rt_variadic_add through rt_mul2_fold (part 3 of 3 of xa-air-rt-core-num-routines).
% local
xa_air_rt_core_num_part_3() ->
    [
        [
            routine,
            "rt_variadic_add",
            [[args, val], [argc, i64], [argv, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[av, i64, argv], [acc, val, ['i64->val', 0]], [i, i64, 0]],
                [
                    'if',
                    ['>=', argc, 2],
                    [
                        'let',
                        [
                            [a0, val, [call, "rt_variadic_arg", args, av, 0]],
                            [a1, val, [call, "rt_variadic_arg", args, av, 1]]
                        ],
                        [
                            'if',
                            ['and', ['!=', [call, "rt_variadic_f64p", a0], 0], ['!=', [call, "rt_variadic_f64p", a1], 0]],
                            [
                                'let',
                                [[facc, val, [call, "rt_add2", a0, a1]], [j, i64, 2]],
                                [
                                    while,
                                    ['<', j, argc],
                                    [
                                        'let',
                                        [[fe, val, [call, "rt_variadic_arg", args, av, j]]],
                                        [
                                            'if',
                                            ['==', [call, "rt_variadic_f64p", fe], 0],
                                            [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_f64"], ['val->i64', fe]], [ret, [nil]]]
                                        ],
                                        ['set!', facc, [call, "rt_add2", facc, fe]],
                                        ['set!', j, ['+', j, 1]]
                                    ]
                                ],
                                [ret, facc]
                            ]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [[elem, val, [call, "rt_variadic_arg", args, av, i]]],
                        ['set!', acc, [call, "rt_add2", acc, elem]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_b_mul",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_variadic_mul", [nil], argc, ['ptr->i64', argv]]
        ],
        [
            routine,
            "rt_variadic_mul",
            [[args, val], [argc, i64], [argv, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[av, i64, argv], [acc, val, ['i64->val', 8]], [i, i64, 0]],
                [
                    'if',
                    ['>=', argc, 2],
                    [
                        'let',
                        [
                            [a0, val, [call, "rt_variadic_arg", args, av, 0]],
                            [a1, val, [call, "rt_variadic_arg", args, av, 1]]
                        ],
                        [
                            'if',
                            ['and', ['!=', [call, "rt_variadic_f64p", a0], 0], ['!=', [call, "rt_variadic_f64p", a1], 0]],
                            [
                                'let',
                                [[facc, val, [call, "rt_mul2", a0, a1]], [j, i64, 2]],
                                [
                                    while,
                                    ['<', j, argc],
                                    [
                                        'let',
                                        [[fe, val, [call, "rt_variadic_arg", args, av, j]]],
                                        [
                                            'if',
                                            ['==', [call, "rt_variadic_f64p", fe], 0],
                                            [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_f64"], ['val->i64', fe]], [ret, [nil]]]
                                        ],
                                        ['set!', facc, [call, "rt_mul2", facc, fe]],
                                        ['set!', j, ['+', j, 1]]
                                    ]
                                ],
                                [ret, facc]
                            ]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [[elem, val, [call, "rt_variadic_arg", args, av, i]]],
                        ['set!', acc, [call, "rt_mul2", acc, elem]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_b_sub",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['<', argc, 1], [progn, ['call-void', "rt_err_arity"], [ret, [nil]]]],
            [
                'let*',
                [[av, i64, ['ptr->i64', argv]], [first, val, [loadx, val, ['i64->ptr', av], 0, 8, 0]]],
                ['if', ['==', argc, 1], [tailcall, "rt_sub2", ['i64->val', 0], first]],
                [
                    'let',
                    [[acc, val, first], [f64_fold, i64, 0], [i, i64, 1]],
                    [
                        'if',
                        ['and', ['>=', argc, 3], ['!=', [call, "rt_variadic_f64p", first], 0]],
                        ['set!', f64_fold, [call, "rt_variadic_f64p", [loadx, val, ['i64->ptr', av], 1, 8, 0]]]
                    ],
                    [
                        while,
                        ['<', i, argc],
                        [
                            'let',
                            [[elem, val, [loadx, val, ['i64->ptr', av], i, 8, 0]]],
                            [
                                'if',
                                ['and', ['!=', f64_fold, 0], ['==', [call, "rt_variadic_f64p", elem], 0]],
                                [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_f64"], ['val->i64', elem]], [ret, [nil]]]
                            ],
                            ['set!', acc, [call, "rt_sub2", acc, elem]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, acc]
                ]
            ]
        ],
        [
            routine,
            "rt_add2_fold",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['and', ['!=', [call, "rt_variadic_f64p", a], 0], ['==', [call, "rt_variadic_f64p", b], 0]],
                [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_f64"], ['val->i64', b]], [ret, [nil]]]
            ],
            [tailcall, "rt_add2", a, b]
        ],
        [
            routine,
            "rt_sub2_fold",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['and', ['!=', [call, "rt_variadic_f64p", a], 0], ['==', [call, "rt_variadic_f64p", b], 0]],
                [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_f64"], ['val->i64', b]], [ret, [nil]]]
            ],
            [tailcall, "rt_sub2", a, b]
        ],
        [
            routine,
            "rt_mul2_fold",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['and', ['!=', [call, "rt_variadic_f64p", a], 0], ['==', [call, "rt_variadic_f64p", b], 0]],
                [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_f64"], ['val->i64', b]], [ret, [nil]]]
            ],
            [tailcall, "rt_mul2", a, b]
        ]
    ].

%% Core 64-bit bit-manipulation routines (`i64-popcnt`, `i64-ctz`, `i64-clz`, plus `rt_b_i64_bit_raw`).
% local
xa_air_rt_core_bitop_routines() ->
    [
        [
            routine,
            "rt_b_i64_bit_raw",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 0], [ret, [sar, w, 3]]],
                ['if', ['!=', tg, 6], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, 6]],
                        [sign, i64, [load, i64, ['i64->ptr', obj], 8]],
                        [nl, i64, [load, i64, ['i64->ptr', obj], 16]],
                        [lp, ptr, ['i64->ptr', ['+', obj, 24]]]
                    ],
                    [
                        while,
                        ['>', nl, 0],
                        [
                            'if',
                            ['!=', [zext, i64, [load, i32, lp, ['*', ['-', nl, 1], 4]]], 0],
                            [break],
                            ['set!', nl, ['-', nl, 1]]
                        ]
                    ],
                    ['if', ['>', nl, 2], [progn, ['call-void', "rt_err_i64raw_ovf"], [ret, 0]]],
                    [
                        'let*',
                        [
                            [lo, i64, ['if', ['>=', nl, 1], [zext, i64, [load, i32, lp, 0]], 0]],
                            [hi, i64, ['if', ['>=', nl, 2], [zext, i64, [load, i32, lp, 4]], 0]],
                            [u, i64, ['or', lo, [shl, hi, 32]]]
                        ],
                        ['if', ['>=', sign, 0], [ret, u]],
                        ['if', ['u>', u, -9223372036854775808], [progn, ['call-void', "rt_err_i64raw_ovf"], [ret, 0]]],
                        [ret, ['-', 0, u]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i64_popcnt",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['==', ['and', w, 7], 0], [ret, ['fix-word', [shl, [popcnt, [sar, w, 3]], 3]]]],
                ['let', [[u, i64, [call, "rt_b_i64_bit_raw", x]]], [ret, ['fix-word', [shl, [popcnt, u], 3]]]]
            ]
        ],
        [
            routine,
            "rt_b_i64_ctz",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['==', ['and', w, 7], 0], [ret, ['fix-word', [shl, [ctz, [sar, w, 3]], 3]]]],
                ['let', [[u, i64, [call, "rt_b_i64_bit_raw", x]]], [ret, ['fix-word', [shl, [ctz, u], 3]]]]
            ]
        ],
        [
            routine,
            "rt_b_i64_clz",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['==', ['and', w, 7], 0], [ret, ['fix-word', [shl, [clz, [sar, w, 3]], 3]]]],
                ['let', [[u, i64, [call, "rt_b_i64_bit_raw", x]]], [ret, ['fix-word', [shl, [clz, u], 3]]]]
            ]
        ]
    ].

%% Returns M4a core fixnum/variadic arithmetic, bitwise fx* ops, 64-bit bitops, comparisons, eq, and type predicates.
xa_air_rt_core_num_routines() ->
    _Th1 = xa_air_rt_core_bitop_routines(),
    _Th2 = xa_append_fast(xa_air_rt_core_num_part_3(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_core_num_part_2(), _Th2),
    xa_append_fast(xa_air_rt_core_num_part_1(), _Th3).

%% Core pair and list routines rt_cons_slow through rt_b_elt (part 1 of 6 of xa-air-rt-core-list-routines).
% local
xa_air_rt_core_list_part_1() ->
    [
        [
            routine,
            "rt_cons_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", 24]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 6152],
                [store, val, pp, 8, a],
                [store, val, pp, 16, b],
                [ret, ['i64->val', ['or', p, 1]]]
            ]
        ],
        [
            routine,
            "rt_b_cons",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 24]]],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, 6152],
                            [store, val, pp, 8, a],
                            [store, val, pp, 16, b],
                            [ret, ['i64->val', ['or', cur, 1]]]
                        ]
                    ],
                    [tailcall, "rt_cons_slow", a, b]
                ]
            ]
        ],
        [
            routine,
            "rt_b_car",
            [[p, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', p]]],
                ['if', ['==', w, 7], [ret, [nil]]],
                ['if', ['!=', ['and', w, 7], 1], [tailcall, "rt_err_pair_val"]],
                [ret, [load, val, ['i64->ptr', ['-', w, 1]], 8]]
            ]
        ],
        [
            routine,
            "rt_b_cdr",
            [[p, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', p]]],
                ['if', ['==', w, 7], [ret, [nil]]],
                ['if', ['!=', ['and', w, 7], 1], [tailcall, "rt_err_pair_val"]],
                [ret, [load, val, ['i64->ptr', ['-', w, 1]], 16]]
            ]
        ],
        [
            routine,
            "rt_b_length",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 2], [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', ['-', w, 2]], 8], 3]]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let*',
                        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]], [sub, i64, ['and', hdr, 248]]],
                        ['if', ['==', sub, 104], [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', ['-', w, 5]], 8], 3]]]],
                        ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [ret, ['fix-word', ['-', [shr, hdr, 8], 8]]]]
                    ]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_length_slow", v]],
                [
                    'let',
                    [[cur, i64, w], [cnt, i64, 0]],
                    [
                        while,
                        ['==', ['and', cur, 7], 1],
                        ['set!', cnt, ['+', cnt, 1]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]]
                    ],
                    [ret, ['fix-word', [shl, cnt, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_length_slow",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, ['val->i64', v]], [cnt, i64, 0]],
                [
                    while,
                    ['==', ['and', cur, 7], 1],
                    ['set!', cnt, ['+', cnt, 1]],
                    ['if', ['==', ['and', cnt, 63], 0], ['call-void', "rt_sb_charge", 1]],
                    ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]]
                ],
                [ret, ['fix-word', [shl, cnt, 3]]]
            ]
        ],
        [
            routine,
            "rt_b_nth",
            [[idx, val], [lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wi, i64, ['val->i64', idx]]],
                [
                    'if',
                    ['or', ['!=', ['and', wi, 7], 0], ['==', ['tc-load', sandbox], 2]],
                    [tailcall, "rt_nth_slow", idx, lst]
                ],
                [
                    'let',
                    [[i, i64, [sar, wi, 3]], [cur, i64, ['val->i64', lst]]],
                    ['if', ['<', i, 0], [ret, [nil]]],
                    [
                        while,
                        ['>', i, 0],
                        ['if', ['!=', ['and', cur, 7], 1], [ret, [nil]]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]],
                        ['set!', i, ['-', i, 1]]
                    ],
                    ['if', ['==', ['and', cur, 7], 1], [ret, [load, val, ['i64->ptr', ['-', cur, 1]], 8]]],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_nth_slow",
            [[idx, val], [lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[i, i64, [sar, wi, 3]], [cur, i64, ['val->i64', lst]]],
                    ['if', ['<', i, 0], [ret, [nil]]],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [
                            while,
                            ['and', ['>', i, 0], ['==', ['and', cur, 7], 1]],
                            ['if', ['==', ['and', i, 63], 0], ['call-void', "rt_sb_charge", 1]],
                            ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]],
                            ['set!', i, ['-', i, 1]]
                        ],
                        [
                            while,
                            ['and', ['>', i, 0], ['==', ['and', cur, 7], 1]],
                            ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]],
                            ['set!', i, ['-', i, 1]]
                        ]
                    ],
                    ['if', ['==', ['and', cur, 7], 1], [ret, [load, val, ['i64->ptr', ['-', cur, 1]], 8]], [ret, [nil]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_elt",
            [[col, val], [idx, val]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', ['val->i64', idx], 7], 0],
                [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
            ],
            [
                'let*',
                [[w, i64, ['val->i64', col]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 2], [tailcall, "rt_b_string_ref", col, idx]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]]],
                        ['if', ['==', ['and', hdr, 248], 104], [tailcall, "rt_b_vec_ref", col, idx]]
                    ]
                ],
                [tailcall, "rt_b_nth", idx, col]
            ]
        ]
    ].

%% Core pair and list routines rt_reverse_slow through rt_b_append (part 2 of 6 of xa-air-rt-core-list-routines).
% local
xa_air_rt_core_list_part_2() ->
    [
        [
            routine,
            "rt_reverse_slow",
            [[lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_reverse_onto", lst, [nil]]
        ],
        [
            routine,
            "rt_reverse_onto",
            [[lst, val], [acc, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [out, val, acc], [sb, i64, ['tc-load', sandbox]]],
                [
                    'if',
                    ['!=', sb, 2],
                    [
                        progn,
                        [
                            while,
                            ['==', ['and', ['val->i64', cur], 7], 1],
                            [
                                'let*',
                                [
                                    [cp, ptr, ['i64->ptr', ['-', ['val->i64', cur], 1]]],
                                    [hd, val, [load, val, cp, 8]],
                                    [tl, val, [load, val, cp, 16]],
                                    [hp0, i64, ['hp-get']],
                                    [nxt, i64, ['+', hp0, 24]]
                                ],
                                [
                                    'if',
                                    ['u<=', nxt, ['hl-get']],
                                    [
                                        progn,
                                        ['hp-set', nxt],
                                        [
                                            'let',
                                            [[pp, ptr, ['i64->ptr', hp0]]],
                                            [store, i64, pp, 0, 6152],
                                            [store, val, pp, 8, hd],
                                            [store, val, pp, 16, out]
                                        ],
                                        ['set!', out, ['i64->val', ['or', hp0, 1]]]
                                    ],
                                    ['set!', out, [call, "rt_b_cons", hd, out]]
                                ],
                                ['set!', cur, tl]
                            ]
                        ],
                        [ret, out]
                    ]
                ],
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
                        ['set!', out, [call, "rt_b_cons", hd, out]],
                        ['set!', cur, tl]
                    ]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_b_reverse",
            [[lst, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_reverse_onto", lst, [nil]]],
            [
                'let',
                [[c, i64, ['val->i64', lst]]],
                ['if', ['!=', ['and', ['-', c, 1], 7], 0], [ret, [nil]]],
                [
                    'let*',
                    [[cur0, i64, ['hp-get']], [nxt0, i64, ['+', cur0, 24]]],
                    ['if', ['u>', nxt0, ['hl-get']], [tailcall, "rt_reverse_onto", lst, [nil]]],
                    ['hp-set', nxt0],
                    [store, i64, ['i64->ptr', cur0], 0, 6152],
                    [store, val, ['i64->ptr', cur0], 8, [load, val, ['i64->ptr', c], 7]],
                    [store, i64, ['i64->ptr', cur0], 16, 7]
                ],
                ['set!', c, ['val->i64', [load, val, ['i64->ptr', c], 15]]],
                [
                    while,
                    ['==', ['and', ['-', c, 1], 7], 0],
                    [
                        'let*',
                        [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 24]]],
                        [
                            'if',
                            ['u>', nxt, ['hl-get']],
                            [tailcall, "rt_reverse_onto", ['i64->val', c], ['i64->val', ['-', cur, 23]]]
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', cur], 0, 6152],
                        [store, val, ['i64->ptr', cur], 8, [load, val, ['i64->ptr', c], 7]],
                        [store, i64, ['i64->ptr', cur], 16, ['-', cur, 23]],
                        ['set!', c, ['val->i64', [load, val, ['i64->ptr', c], 15]]]
                    ]
                ],
                [ret, ['i64->val', ['-', ['hp-get'], 23]]]
            ]
        ],
        [
            routine,
            "rt_b_list",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['<=', argc, 0], [ret, [nil]]],
            [
                'if',
                ['<=', argc, 33554432],
                [
                    'let*',
                    [[totb, i64, ['*', argc, 24]], [hp0, i64, ['hp-get']], [nxt, i64, ['+', hp0, totb]]],
                    [
                        'if',
                        ['u<=', nxt, ['hl-get']],
                        [
                            progn,
                            ['hp-set', nxt],
                            [
                                'let',
                                [[wp, i64, hp0], [av, i64, ['ptr->i64', argv]], [last, i64, ['-', argc, 1]], [i, i64, 0]],
                                [
                                    while,
                                    ['<', i, last],
                                    [
                                        'let',
                                        [[nwp, i64, ['+', wp, 24]]],
                                        [store, i64, ['i64->ptr', wp], 0, 6152],
                                        [store, val, ['i64->ptr', wp], 8, [loadx, val, ['i64->ptr', av], i, 8, 0]],
                                        [store, i64, ['i64->ptr', wp], 16, ['or', nwp, 1]],
                                        ['set!', wp, nwp],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', wp], 0, 6152],
                                [store, val, ['i64->ptr', wp], 8, [loadx, val, ['i64->ptr', av], last, 8, 0]],
                                [store, i64, ['i64->ptr', wp], 16, 7],
                                [ret, ['i64->val', ['or', hp0, 1]]]
                            ]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_variadic_list", [nil], argc, ['ptr->i64', argv]]
        ],
        [
            routine,
            "rt_variadic_list",
            [[args, val], [argc, i64], [argv, i64]],
            '->',
            [val],
            [
                'let',
                [[av, i64, argv], [acc, val, [nil]], [i, i64, ['-', argc, 1]]],
                [
                    while,
                    ['>=', i, 0],
                    [
                        'let',
                        [[elem, val, [call, "rt_variadic_arg", args, av, i]]],
                        ['set!', acc, [call, "rt_b_cons", elem, acc]],
                        ['set!', i, ['-', i, 1]]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_b_append",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [tailcall, "rt_variadic_append", [nil], argc, ['ptr->i64', argv]]
        ]
    ].

%% Core pair and list routines rt_variadic_append through rt_core_nan_cand (part 3 of 6 of xa-air-rt-core-list-routines).
% local
xa_air_rt_core_list_part_3() ->
    [
        [
            routine,
            "rt_variadic_append",
            [[args, val], [argc, i64], [argv, i64]],
            '->',
            [val],
            ['if', ['<=', argc, 0], [ret, [nil]]],
            ['if', ['==', argc, 1], [ret, [call, "rt_variadic_arg", args, argv, 0]]],
            [
                'let',
                [[av, i64, argv], [lim, i64, ['-', argc, 1]]],
                [
                    'if',
                    ['and', ['==', ['val->i64', args], 7], ['!=', ['tc-load', sandbox], 2]],
                    [
                        'let',
                        [[n, i64, 0], [i0, i64, 0]],
                        [
                            while,
                            ['and', ['<', i0, lim], ['<=', n, 33554432]],
                            [
                                'let',
                                [[c0, i64, ['val->i64', [loadx, val, ['i64->ptr', av], i0, 8, 0]]]],
                                [
                                    while,
                                    ['and', ['==', ['and', c0, 7], 1], ['<=', n, 33554432]],
                                    ['set!', n, ['+', n, 1]],
                                    ['set!', c0, ['val->i64', [load, val, ['i64->ptr', ['-', c0, 1]], 16]]]
                                ]
                            ],
                            ['set!', i0, ['+', i0, 1]]
                        ],
                        ['if', ['==', n, 0], [ret, [loadx, val, ['i64->ptr', av], lim, 8, 0]]],
                        [
                            'if',
                            ['<=', n, 33554432],
                            [
                                'let*',
                                [
                                    [totb, i64, ['*', n, 24]],
                                    [hp0, i64, ['hp-get']],
                                    [hlim, i64, ['hl-get']],
                                    [nxt, i64, ['+', hp0, totb]]
                                ],
                                [
                                    'if',
                                    ['and', ['u>=', nxt, hp0], ['u<=', nxt, hlim]],
                                    [
                                        progn,
                                        ['hp-set', nxt],
                                        [
                                            'let',
                                            [[wp, i64, hp0], [i1, i64, 0]],
                                            [
                                                while,
                                                ['<', i1, lim],
                                                [
                                                    'let',
                                                    [[c1, i64, ['val->i64', [loadx, val, ['i64->ptr', av], i1, 8, 0]]]],
                                                    [
                                                        while,
                                                        ['==', ['and', c1, 7], 1],
                                                        [
                                                            'let*',
                                                            [
                                                                [cp, ptr, ['i64->ptr', ['-', c1, 1]]],
                                                                [hd, val, [load, val, cp, 8]],
                                                                [tl, i64, ['val->i64', [load, val, cp, 16]]],
                                                                [wpp, ptr, ['i64->ptr', wp]],
                                                                [nwp, i64, ['+', wp, 24]]
                                                            ],
                                                            [store, i64, wpp, 0, 6152],
                                                            [store, val, wpp, 8, hd],
                                                            [store, val, wpp, 16, ['i64->val', ['or', nwp, 1]]],
                                                            ['set!', wp, nwp],
                                                            ['set!', c1, tl]
                                                        ]
                                                    ]
                                                ],
                                                ['set!', i1, ['+', i1, 1]]
                                            ],
                                            [store, val, ['i64->ptr', ['-', wp, 24]], 16, [loadx, val, ['i64->ptr', av], lim, 8, 0]],
                                            [ret, ['i64->val', ['or', hp0, 1]]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[head, val, [nil]], [tail, val, [nil]], [i, i64, 0]],
                    [
                        'if',
                        ['!=', ['val->i64', args], 7],
                        [
                            'let',
                            [[j, i64, ['-', lim, 1]]],
                            [
                                while,
                                ['>=', j, 0],
                                [
                                    'let',
                                    [[arg, val, [call, "rt_variadic_arg", args, av, j]]],
                                    [
                                        'if',
                                        ['and', ['!=', ['val->i64', arg], 7], ['!=', ['and', ['val->i64', arg], 7], 1]],
                                        [
                                            progn,
                                            [
                                                'call-void',
                                                "rt_fatal_str",
                                                [
                                                    call,
                                                    "rt_str_append2",
                                                    [call, "rt_str_append2", [data, "rt_d_msg_append_arg"], [call, "rt_type_name", arg]],
                                                    [data, "rt_d_nl"]
                                                ]
                                            ],
                                            [ret, [nil]]
                                        ]
                                    ]
                                ],
                                ['set!', j, ['-', j, 1]]
                            ]
                        ]
                    ],
                    [
                        while,
                        ['<', i, lim],
                        [
                            'let',
                            [[cur, val, [call, "rt_variadic_arg", args, av, i]]],
                            [
                                while,
                                ['==', ['and', ['val->i64', cur], 7], 1],
                                [
                                    'let*',
                                    [
                                        [cp, i64, ['-', ['val->i64', cur], 1]],
                                        [hd, val, [load, val, ['i64->ptr', cp], 8]],
                                        [nxt, val, [load, val, ['i64->ptr', cp], 16]],
                                        [node, val, [call, "rt_b_cons", hd, [nil]]]
                                    ],
                                    [
                                        'if',
                                        ['==', ['val->i64', tail], 7],
                                        [progn, ['set!', head, node], ['set!', tail, node]],
                                        [
                                            'let',
                                            [[slot, i64, ['+', ['-', ['val->i64', tail], 1], 16]]],
                                            [store, val, ['i64->ptr', slot], 0, node],
                                            ['call-void', "rt_rem_slot", slot, ['val->i64', node]],
                                            ['set!', tail, node]
                                        ]
                                    ],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'let',
                        [[last, val, [call, "rt_variadic_arg", args, av, lim]]],
                        [
                            'if',
                            ['==', ['val->i64', tail], 7],
                            [ret, last],
                            [
                                'let',
                                [[slot, i64, ['+', ['-', ['val->i64', tail], 1], 16]]],
                                [store, val, ['i64->ptr', slot], 0, last],
                                ['call-void', "rt_rem_slot", slot, ['val->i64', last]],
                                [ret, head]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_core_eq_self_kind",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 1], [ret, 2]],
                ['if', ['!=', tg, 5], [ret, 0]],
                [
                    'let',
                    [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                    ['if', ['or', ['==', sub, 216], ['==', sub, 56], ['==', sub, 88], ['==', sub, 120]], [ret, 1]],
                    ['if', ['==', sub, 104], [ret, 2]],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_core_nan_cand",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 1], [ret, 1]],
                ['if', ['!=', tg, 5], [ret, 0]],
                [
                    'let*',
                    [[op, ptr, ['i64->ptr', ['-', w, 5]]], [sub, i64, ['and', [load, i64, op, 0], 248]]],
                    [
                        'if',
                        ['==', sub, 216],
                        ['let', [[fv, f64, [load, f64, op, 8]]], [ret, ['if', ['f-ord', fv, fv], 0, 2]]]
                    ],
                    ['if', ['or', ['==', sub, 56], ['==', sub, 88], ['==', sub, 104], ['==', sub, 120]], [ret, 1]],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Returns the tag-5 (boxed object) step of rt_core_has_nan, spliced into its scan loop: it checks f64 boxes and unboxed
%% float payloads directly and pushes NaN candidates from generic vectors onto the explicit stack.
% local
xa_air_rt_core_has_nan_boxed_step() ->
    [
        'if',
        ['==', tg, 5],
        [
            'let*',
            [
                [op, ptr, ['i64->ptr', ['-', cur, 5]]],
                [hdr, i64, [load, i64, op, 0]],
                [sub, i64, ['and', hdr, 248]]
            ],
            [
                'if',
                ['==', sub, 216],
                [
                    'let',
                    [[fv, f64, [load, f64, op, 8]]],
                    ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]],
                    ['set!', cur, 0],
                    [continue]
                ]
            ],
            [
                'if',
                ['==', sub, 56],
                [
                    'let',
                    [[n, i64, [load, i64, op, 8]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, n],
                        [
                            'let',
                            [[fv, f64, [loadx, f64, op, k, 8, 16]]],
                            ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['if', ['!=', res, 0], [break]],
                    ['set!', cur, 0],
                    [continue]
                ]
            ],
            [
                'if',
                ['==', sub, 88],
                [
                    'let',
                    [[n, i64, [load, i64, op, 8]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, n],
                        [
                            'let',
                            [[fv, f64, ['f32->f64', [loadx, f32, op, k, 4, 16]]]],
                            ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['if', ['!=', res, 0], [break]],
                    ['set!', cur, 0],
                    [continue]
                ]
            ],
            [
                'if',
                ['==', sub, 120],
                [
                    'let',
                    [[n, i64, [shr, ['-', [shr, hdr, 8], 16], 3]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, n],
                        [
                            'let',
                            [[fv, f64, [loadx, f64, op, k, 8, 16]]],
                            ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['if', ['!=', res, 0], [break]],
                    ['set!', cur, 0],
                    [continue]
                ]
            ],
            [
                'if',
                ['==', sub, 104],
                [
                    'let',
                    [[n, i64, [load, i64, op, 8]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, n],
                        [
                            'let*',
                            [[el, i64, [loadx, i64, op, k, 8, 16]], [ec, i64, [call, "rt_core_nan_cand", el]]],
                            ['if', ['==', ec, 2], [progn, ['set!', res, 1], [break]]],
                            [
                                'if',
                                ['==', ec, 1],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['>=', s_len, s_cap],
                                        [
                                            'let*',
                                            [
                                                [ncap, i64, ['if', ['==', s_cap, 64], 512, [shl, s_cap, 1]]],
                                                [ns, i64, [sys, mmap, 0, [shl, ncap, 3], 3, 34, -1, 0]]
                                            ],
                                            ['if', ['or', ['<=', ns, 0], ['u>', ns, -4096]], [progn, ['set!', res, 4], [break]]],
                                            [memcpy, ['i64->ptr', ns], ['i64->ptr', s_ptr], [shl, s_len, 3]],
                                            ['if', ['!=', s_cap, 64], ['sys-void', munmap, s_ptr, [shl, s_cap, 3]]],
                                            ['set!', s_ptr, ns],
                                            ['set!', s_cap, ncap]
                                        ]
                                    ],
                                    [storex, i64, ['i64->ptr', s_ptr], s_len, 8, 0, el],
                                    ['set!', s_len, ['+', s_len, 1]]
                                ]
                            ]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['if', ['!=', res, 0], [break]],
                    ['set!', cur, 0],
                    [continue]
                ]
            ]
        ]
    ].

%% Core pair and list routines rt_core_has_nan (part 4 of 6 of xa-air-rt-core-list-routines).
% local
xa_air_rt_core_list_part_4() ->
    [[routine, "rt_core_has_nan", [[root_w, i64]], '->', [i64], [attrs, noguard], ['let*', [[v_ptr, i64, ['ptr->i64', [alloca, 512]]], [s_ptr, i64, ['ptr->i64', [alloca, 512]]], [v_cap, i64, 64], [v_len, i64, 0], [s_cap, i64, 64], [s_len, i64, 0], [cur, i64, root_w], [res, i64, 0], [zi, i64, 0]], [while, ['<', zi, 64], [storex, i64, ['i64->ptr', v_ptr], zi, 8, 0, 0], ['set!', zi, ['+', zi, 1]]], [while, ['==', 1, 1], ['if', ['==', cur, 0], [progn, ['if', ['==', s_len, 0], [break]], ['set!', s_len, ['-', s_len, 1]], ['set!', cur, [loadx, i64, ['i64->ptr', s_ptr], s_len, 8, 0]]]], ['let*', [[mask, i64, ['-', v_cap, 1]], [hk, i64, [shr, cur, 3]], [idx, i64, ['and', ['*', ['xor', hk, [shr, hk, 30]], -7046029254386353131], mask]], [seen, i64, 0]], [while, ['==', 1, 1], ['let', [[ek, i64, [loadx, i64, ['i64->ptr', v_ptr], idx, 8, 0]]], ['if', ['==', ek, cur], [progn, ['set!', seen, 1], [break]]], ['if', ['==', ek, 0], [break]], ['set!', idx, ['and', ['+', idx, 1], mask]]]], ['if', ['!=', seen, 0], [progn, ['set!', cur, 0], [continue]]], ['if', ['>=', [shl, v_len, 1], v_cap], ['let*', [[ncap, i64, ['if', ['==', v_cap, 64], 512, [shl, v_cap, 1]]], [nbytes, i64, [shl, ncap, 3]], [nv, i64, [sys, mmap, 0, nbytes, 3, 34, -1, 0]]], ['if', ['or', ['<=', nv, 0], ['u>', nv, -4096]], [progn, ['set!', res, 4], [break]]], ['let', [[nmask, i64, ['-', ncap, 1]], [ri, i64, 0]], [while, ['<', ri, v_cap], ['let', [[ek, i64, [loadx, i64, ['i64->ptr', v_ptr], ri, 8, 0]]], ['if', ['!=', ek, 0], ['let*', [[rk, i64, [shr, ek, 3]], [rj, i64, ['and', ['*', ['xor', rk, [shr, rk, 30]], -7046029254386353131], nmask]]], [while, ['!=', [loadx, i64, ['i64->ptr', nv], rj, 8, 0], 0], ['set!', rj, ['and', ['+', rj, 1], nmask]]], [storex, i64, ['i64->ptr', nv], rj, 8, 0, ek]]]], ['set!', ri, ['+', ri, 1]]], ['if', ['!=', v_cap, 64], ['sys-void', munmap, v_ptr, [shl, v_cap, 3]]], ['set!', v_ptr, nv], ['set!', v_cap, ncap], ['set!', idx, ['and', ['*', ['xor', hk, [shr, hk, 30]], -7046029254386353131], nmask]], [while, ['!=', [loadx, i64, ['i64->ptr', v_ptr], idx, 8, 0], 0], ['set!', idx, ['and', ['+', idx, 1], nmask]]]]]], [storex, i64, ['i64->ptr', v_ptr], idx, 8, 0, cur], ['set!', v_len, ['+', v_len, 1]]], ['let', [[tg, i64, ['and', cur, 7]]], ['if', ['==', tg, 1], ['let*', [[op, ptr, ['i64->ptr', ['-', cur, 1]]], [hd, i64, [load, i64, op, 8]], [tl, i64, [load, i64, op, 16]], [hc, i64, [call, "rt_core_nan_cand", hd]]], ['if', ['==', hc, 2], [progn, ['set!', res, 1], [break]]], ['if', ['==', hc, 1], [progn, ['if', ['>=', s_len, s_cap], ['let*', [[ncap, i64, ['if', ['==', s_cap, 64], 512, [shl, s_cap, 1]]], [ns, i64, [sys, mmap, 0, [shl, ncap, 3], 3, 34, -1, 0]]], ['if', ['or', ['<=', ns, 0], ['u>', ns, -4096]], [progn, ['set!', res, 4], [break]]], [memcpy, ['i64->ptr', ns], ['i64->ptr', s_ptr], [shl, s_len, 3]], ['if', ['!=', s_cap, 64], ['sys-void', munmap, s_ptr, [shl, s_cap, 3]]], ['set!', s_ptr, ns], ['set!', s_cap, ncap]]], [storex, i64, ['i64->ptr', s_ptr], s_len, 8, 0, hd], ['set!', s_len, ['+', s_len, 1]]]], ['let', [[tc_c, i64, [call, "rt_core_nan_cand", tl]]], ['if', ['==', tc_c, 2], [progn, ['set!', res, 1], [break]]], ['if', ['==', tc_c, 1], [progn, ['set!', cur, tl], [continue]]]], ['set!', cur, 0], [continue]]], xa_air_rt_core_has_nan_boxed_step(), ['set!', cur, 0]]], ['if', ['!=', v_cap, 64], ['sys-void', munmap, v_ptr, [shl, v_cap, 3]]], ['if', ['!=', s_cap, 64], ['sys-void', munmap, s_ptr, [shl, s_cap, 3]]], ['if', ['==', res, 4], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]], [ret, res]]]].

%% Core pair and list routines rt_equal_bool through rt_equal_slow (part 5 of 6 of xa-air-rt-core-list-routines).
% local
xa_air_rt_core_list_part_5() ->
    [
        [
            routine,
            "rt_equal_bool",
            [[a, val], [b, val]],
            '->',
            [i64],
            [
                'let',
                [[ca, val, a], [cb, val, b]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[wa, i64, ['val->i64', ca]], [wb, i64, ['val->i64', cb]]],
                        [
                            'if',
                            ['==', wa, wb],
                            [
                                'let',
                                [[t0, i64, ['and', wa, 7]]],
                                ['if', ['and', ['!=', t0, 1], ['!=', t0, 5]], [ret, 1]],
                                [
                                    'let',
                                    [[sk, i64, [call, "rt_core_eq_self_kind", wa]]],
                                    ['if', ['==', sk, 0], [ret, 1]],
                                    ['if', ['==', sk, 2], [ret, ['if', ['==', [call, "rt_core_has_nan", wa], 0], 1, 0]]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[ta, i64, ['and', wa, 7]], [tb, i64, ['and', wb, 7]]],
                            ['if', ['!=', ta, tb], [ret, 0]],
                            [
                                'if',
                                ['==', ta, 2],
                                [
                                    'let*',
                                    [
                                        [oa, i64, ['-', wa, 2]],
                                        [ob, i64, ['-', wb, 2]],
                                        [la, i64, [load, i64, ['i64->ptr', oa], 8]],
                                        [lb, i64, [load, i64, ['i64->ptr', ob], 8]]
                                    ],
                                    ['if', ['!=', la, lb], [ret, 0]],
                                    [
                                        'let',
                                        [[pa, i64, ['+', oa, 16]], [pb, i64, ['+', ob, 16]], [k, i64, 0]],
                                        [
                                            'if',
                                            ['>=', la, 8],
                                            [
                                                progn,
                                                [
                                                    while,
                                                    ['<=', ['+', k, 8], la],
                                                    [
                                                        'if',
                                                        ['!=', [load, i64, ['i64->ptr', ['+', pa, k]], 0], [load, i64, ['i64->ptr', ['+', pb, k]], 0]],
                                                        [ret, 0]
                                                    ],
                                                    ['set!', k, ['+', k, 8]]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        '!=',
                                                        [load, i64, ['i64->ptr', ['+', pa, ['-', la, 8]]], 0],
                                                        [load, i64, ['i64->ptr', ['+', pb, ['-', la, 8]]], 0]
                                                    ],
                                                    [ret, 0]
                                                ],
                                                [ret, 1]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['>=', la, 4],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['!=', [zext, i64, [load, i32, ['i64->ptr', pa], 0]], [zext, i64, [load, i32, ['i64->ptr', pb], 0]]],
                                                    [ret, 0]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        '!=',
                                                        [zext, i64, [load, i32, ['i64->ptr', ['+', pa, ['-', la, 4]]], 0]],
                                                        [zext, i64, [load, i32, ['i64->ptr', ['+', pb, ['-', la, 4]]], 0]]
                                                    ],
                                                    [ret, 0]
                                                ],
                                                [ret, 1]
                                            ]
                                        ],
                                        [
                                            while,
                                            ['<', k, la],
                                            [
                                                'let',
                                                [[ba, i8, [load, i8, ['i64->ptr', pa], k]], [bb, i8, [load, i8, ['i64->ptr', pb], k]]],
                                                ['if', ['!=', [zext, i64, ba], [zext, i64, bb]], [ret, 0]],
                                                ['set!', k, ['+', k, 1]]
                                            ]
                                        ]
                                    ],
                                    [ret, 1]
                                ]
                            ],
                            [
                                'if',
                                ['==', ta, 3],
                                [
                                    'let',
                                    [[sa, val, [call, "rt_b_symbol_to_string", ca]], [sb, val, [call, "rt_b_symbol_to_string", cb]]],
                                    [tailcall, "rt_equal_bool", sa, sb]
                                ]
                            ],
                            [
                                'if',
                                ['==', ta, 1],
                                [
                                    'let*',
                                    [
                                        [ha, val, [load, val, ['i64->ptr', ['-', wa, 1]], 8]],
                                        [hb, val, [load, val, ['i64->ptr', ['-', wb, 1]], 8]]
                                    ],
                                    ['if', ['==', [call, "rt_equal_bool", ha, hb], 0], [ret, 0]],
                                    ['set!', ca, [load, val, ['i64->ptr', ['-', ['val->i64', ca], 1]], 16]],
                                    ['set!', cb, [load, val, ['i64->ptr', ['-', ['val->i64', cb], 1]], 16]],
                                    [continue]
                                ]
                            ],
                            [
                                'if',
                                ['==', ta, 5],
                                [
                                    'let*',
                                    [
                                        [pa_i, i64, ['-', wa, 5]],
                                        [pb_i, i64, ['-', wb, 5]],
                                        [ha, i64, [load, i64, ['i64->ptr', pa_i], 0]],
                                        [hb, i64, [load, i64, ['i64->ptr', pb_i], 0]],
                                        [suba, i64, ['and', ha, 248]],
                                        [subb, i64, ['and', hb, 248]]
                                    ],
                                    ['if', ['!=', suba, subb], [ret, 0]],
                                    [
                                        'if',
                                        ['==', suba, 216],
                                        [ret, ['if', ['f==', [load, f64, ['i64->ptr', pa_i], 8], [load, f64, ['i64->ptr', pb_i], 8]], 1, 0]]
                                    ],
                                    [
                                        'if',
                                        ['==', suba, 56],
                                        [
                                            'let',
                                            [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                                            ['if', ['!=', la, lb], [ret, 0]],
                                            [
                                                'let',
                                                [[k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, la],
                                                    [
                                                        'if',
                                                        [
                                                            'not',
                                                            ['f==', [loadx, f64, ['i64->ptr', pa_i], k, 8, 16], [loadx, f64, ['i64->ptr', pb_i], k, 8, 16]]
                                                        ],
                                                        [ret, 0]
                                                    ],
                                                    ['set!', k, ['+', k, 1]]
                                                ],
                                                [ret, 1]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', suba, 88],
                                        [
                                            'let',
                                            [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                                            ['if', ['!=', la, lb], [ret, 0]],
                                            [
                                                'let',
                                                [[k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, la],
                                                    [
                                                        'if',
                                                        [
                                                            'not',
                                                            [
                                                                'f==',
                                                                ['f32->f64', [loadx, f32, ['i64->ptr', pa_i], k, 4, 16]],
                                                                ['f32->f64', [loadx, f32, ['i64->ptr', pb_i], k, 4, 16]]
                                                            ]
                                                        ],
                                                        [ret, 0]
                                                    ],
                                                    ['set!', k, ['+', k, 1]]
                                                ],
                                                [ret, 1]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', suba, 120],
                                        [
                                            progn,
                                            ['if', ['!=', ha, hb], [ret, 0]],
                                            [
                                                'let',
                                                [[s0a, val, [load, val, ['i64->ptr', pa_i], 8]], [s0b, val, [load, val, ['i64->ptr', pb_i], 8]]],
                                                [
                                                    'if',
                                                    ['!=', ['val->i64', s0a], ['val->i64', s0b]],
                                                    ['if', ['==', [call, "rt_equal_bool", s0a, s0b], 0], [ret, 0]]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [[n, i64, [shr, ['-', [shr, ha, 8], 16], 3]], [k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, n],
                                                    [
                                                        'let',
                                                        [[pa_c, i64, ['-', ['val->i64', ca], 5]], [pb_c, i64, ['-', ['val->i64', cb], 5]]],
                                                        [
                                                            'if',
                                                            [
                                                                'not',
                                                                ['f==', [loadx, f64, ['i64->ptr', pa_c], k, 8, 16], [loadx, f64, ['i64->ptr', pb_c], k, 8, 16]]
                                                            ],
                                                            [ret, 0]
                                                        ]
                                                    ],
                                                    ['set!', k, ['+', k, 1]]
                                                ],
                                                [ret, 1]
                                            ]
                                        ]
                                    ],
                                    ['if', ['!=', suba, 104], [ret, 0]],
                                    [
                                        'let',
                                        [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                                        ['if', ['!=', la, lb], [ret, 0]],
                                        [
                                            'let',
                                            [[k, i64, 0]],
                                            [
                                                while,
                                                ['<', k, la],
                                                [
                                                    'let',
                                                    [
                                                        [ea, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', ca], 5]], k, 8, 16]],
                                                        [eb, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', cb], 5]], k, 8, 16]]
                                                    ],
                                                    ['if', ['==', [call, "rt_equal_bool", ea, eb], 0], [ret, 0]],
                                                    ['set!', k, ['+', k, 1]]
                                                ]
                                            ]
                                        ],
                                        [ret, 1]
                                    ]
                                ]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_equal_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['if', ['!=', [call, "rt_equal_bool", a, b], 0], ['$alien:sym:true'], [nil]]]
        ]
    ].

%% Core pair and list routines rt_b_equal (part 6 of 6 of xa-air-rt-core-list-routines).
% local
xa_air_rt_core_list_part_6() ->
    [
        [
            routine,
            "rt_b_equal",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', wa, wb],
                    [
                        progn,
                        ['if', ['!=', ['and', wa, 3], 1], [ret, ['$alien:sym:true']]],
                        [tailcall, "rt_equal_slow", a, b]
                    ]
                ],
                ['if', ['!=', ['and', ['xor', wa, wb], 7], 0], [ret, [nil]]],
                [
                    'let',
                    [[ta, i64, ['and', wa, 7]]],
                    [
                        'if',
                        ['==', ta, 2],
                        [
                            progn,
                            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_equal_slow", a, b]],
                            [
                                'let',
                                [[la, i64, [load, i64, ['i64->ptr', wa], 6]]],
                                ['if', ['!=', la, [load, i64, ['i64->ptr', wb], 6]], [ret, [nil]]],
                                ['if', ['==', la, 0], [ret, ['$alien:sym:true']]],
                                [
                                    'if',
                                    ['u<=', la, 8],
                                    [
                                        'let',
                                        [
                                            [diff, i64, ['xor', [load, i64, ['i64->ptr', wa], 14], [load, i64, ['i64->ptr', wb], 14]]],
                                            [mask, i64, [shr, -1, [shl, ['-', 8, la], 3]]]
                                        ],
                                        [ret, ['if', ['==', ['and', diff, mask], 0], ['$alien:sym:true'], [nil]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['u<=', la, 16],
                                    [
                                        'let',
                                        [
                                            [d0, i64, ['xor', [load, i64, ['i64->ptr', wa], 14], [load, i64, ['i64->ptr', wb], 14]]],
                                            [
                                                d1,
                                                i64,
                                                ['xor', [load, i64, ['i64->ptr', ['+', wa, la]], 6], [load, i64, ['i64->ptr', ['+', wb, la]], 6]]
                                            ]
                                        ],
                                        [ret, ['if', ['==', ['or', d0, d1], 0], ['$alien:sym:true'], [nil]]]
                                    ]
                                ],
                                [
                                    impl,
                                    [
                                        'x86-64',
                                        [
                                            'let',
                                            [[pa, ptr, ['i64->ptr', ['+', wa, 14]]], [pb, ptr, ['i64->ptr', ['+', wb, 14]]]],
                                            [
                                                'if',
                                                ['u<=', la, 32],
                                                [
                                                    ret,
                                                    [
                                                        select,
                                                        [
                                                            '==',
                                                            [
                                                                'and',
                                                                [vmask, [veq, [vload, [vec, i8, 16], pa, 0], [vload, [vec, i8, 16], pb, 0]]],
                                                                [vmask, [veq, [vload, [vec, i8, 16], pa, ['-', la, 16]], [vload, [vec, i8, 16], pb, ['-', la, 16]]]]
                                                            ],
                                                            65535
                                                        ],
                                                        ['$alien:sym:true'],
                                                        [nil]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u>=', la, 64], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                                                [
                                                    progn,
                                                    [
                                                        'if',
                                                        [
                                                            '!=',
                                                            [
                                                                'and',
                                                                [vmask, [veq, [vload, [vec, i8, 32], pa, ['-', la, 64]], [vload, [vec, i8, 32], pb, ['-', la, 64]]]],
                                                                [vmask, [veq, [vload, [vec, i8, 32], pa, ['-', la, 32]], [vload, [vec, i8, 32], pb, ['-', la, 32]]]]
                                                            ],
                                                            4294967295
                                                        ],
                                                        [progn, [vzeroupper], [ret, [nil]]]
                                                    ],
                                                    [
                                                        'let',
                                                        [[k, i64, [shr, ['-', la, 1], 6]]],
                                                        [
                                                            while,
                                                            ['>', k, 0],
                                                            [
                                                                'if',
                                                                [
                                                                    '!=',
                                                                    [
                                                                        'and',
                                                                        [vmask, [veq, [vload, [vec, i8, 32], pa, 0], [vload, [vec, i8, 32], pb, 0]]],
                                                                        [vmask, [veq, [vload, [vec, i8, 32], pa, 32], [vload, [vec, i8, 32], pb, 32]]]
                                                                    ],
                                                                    4294967295
                                                                ],
                                                                [progn, [vzeroupper], [ret, [nil]]]
                                                            ],
                                                            ['set!', pa, ['ptr+', pa, 64]],
                                                            ['set!', pb, ['ptr+', pb, 64]],
                                                            ['set!', k, ['-', k, 1]]
                                                        ]
                                                    ],
                                                    [vzeroupper],
                                                    [ret, ['$alien:sym:true']]
                                                ]
                                            ],
                                            [
                                                'if',
                                                [
                                                    '!=',
                                                    [
                                                        'and',
                                                        [vmask, [veq, [vload, [vec, i8, 16], pa, ['-', la, 32]], [vload, [vec, i8, 16], pb, ['-', la, 32]]]],
                                                        [vmask, [veq, [vload, [vec, i8, 16], pa, ['-', la, 16]], [vload, [vec, i8, 16], pb, ['-', la, 16]]]]
                                                    ],
                                                    65535
                                                ],
                                                [ret, [nil]]
                                            ],
                                            [
                                                'let',
                                                [[k, i64, [shr, ['-', la, 1], 5]]],
                                                [
                                                    while,
                                                    ['>', k, 0],
                                                    [
                                                        'if',
                                                        [
                                                            '!=',
                                                            [
                                                                'and',
                                                                [vmask, [veq, [vload, [vec, i8, 16], pa, 0], [vload, [vec, i8, 16], pb, 0]]],
                                                                [vmask, [veq, [vload, [vec, i8, 16], pa, 16], [vload, [vec, i8, 16], pb, 16]]]
                                                            ],
                                                            65535
                                                        ],
                                                        [ret, [nil]]
                                                    ],
                                                    ['set!', pa, ['ptr+', pa, 32]],
                                                    ['set!', pb, ['ptr+', pb, 32]],
                                                    ['set!', k, ['-', k, 1]]
                                                ]
                                            ],
                                            [ret, ['$alien:sym:true']]
                                        ]
                                    ],
                                    [
                                        aarch64,
                                        [
                                            'let',
                                            [[pa, ptr, ['i64->ptr', ['+', wa, 14]]], [pb, ptr, ['i64->ptr', ['+', wb, 14]]]],
                                            [
                                                'if',
                                                ['u<=', la, 32],
                                                [
                                                    ret,
                                                    [
                                                        select,
                                                        [
                                                            '==',
                                                            [
                                                                vred,
                                                                max,
                                                                [
                                                                    vadd,
                                                                    [veq, [vload, [vec, i8, 16], pa, 0], [vload, [vec, i8, 16], pb, 0]],
                                                                    [veq, [vload, [vec, i8, 16], pa, ['-', la, 16]], [vload, [vec, i8, 16], pb, ['-', la, 16]]]
                                                                ]
                                                            ],
                                                            -2
                                                        ],
                                                        ['$alien:sym:true'],
                                                        [nil]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                [
                                                    '!=',
                                                    [
                                                        vred,
                                                        max,
                                                        [
                                                            vadd,
                                                            [veq, [vload, [vec, i8, 16], pa, ['-', la, 32]], [vload, [vec, i8, 16], pb, ['-', la, 32]]],
                                                            [veq, [vload, [vec, i8, 16], pa, ['-', la, 16]], [vload, [vec, i8, 16], pb, ['-', la, 16]]]
                                                        ]
                                                    ],
                                                    -2
                                                ],
                                                [ret, [nil]]
                                            ],
                                            [
                                                'let',
                                                [[k, i64, [shr, ['-', la, 1], 5]]],
                                                [
                                                    while,
                                                    ['>', k, 0],
                                                    [
                                                        'if',
                                                        [
                                                            '!=',
                                                            [
                                                                vred,
                                                                max,
                                                                [
                                                                    vadd,
                                                                    [veq, [vload, [vec, i8, 16], pa, 0], [vload, [vec, i8, 16], pb, 0]],
                                                                    [veq, [vload, [vec, i8, 16], pa, 16], [vload, [vec, i8, 16], pb, 16]]
                                                                ]
                                                            ],
                                                            -2
                                                        ],
                                                        [ret, [nil]]
                                                    ],
                                                    ['set!', pa, ['ptr+', pa, 32]],
                                                    ['set!', pb, ['ptr+', pb, 32]],
                                                    ['set!', k, ['-', k, 1]]
                                                ]
                                            ],
                                            [ret, ['$alien:sym:true']]
                                        ]
                                    ],
                                    [
                                        portable,
                                        [
                                            'if',
                                            ['u<=', la, 32],
                                            [
                                                ret,
                                                [
                                                    'if',
                                                    [
                                                        'and',
                                                        ['==', [load, i64, ['i64->ptr', wa], 14], [load, i64, ['i64->ptr', wb], 14]],
                                                        ['==', [load, i64, ['i64->ptr', wa], 22], [load, i64, ['i64->ptr', wb], 22]],
                                                        ['==', [load, i64, ['i64->ptr', ['+', wa, la]], -2], [load, i64, ['i64->ptr', ['+', wb, la]], -2]],
                                                        ['==', [load, i64, ['i64->ptr', ['+', wa, la]], 6], [load, i64, ['i64->ptr', ['+', wb, la]], 6]]
                                                    ],
                                                    ['$alien:sym:true'],
                                                    [nil]
                                                ]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[k, i64, 0], [lim, i64, ['-', la, 8]]],
                                            [
                                                while,
                                                ['u<', k, lim],
                                                [
                                                    'if',
                                                    ['!=', [load, i64, ['i64->ptr', ['+', wa, k]], 14], [load, i64, ['i64->ptr', ['+', wb, k]], 14]],
                                                    [ret, [nil]]
                                                ],
                                                ['set!', k, ['+', k, 8]]
                                            ],
                                            [
                                                ret,
                                                [
                                                    'if',
                                                    ['==', [load, i64, ['i64->ptr', ['+', wa, lim]], 14], [load, i64, ['i64->ptr', ['+', wb, lim]], 14]],
                                                    ['$alien:sym:true'],
                                                    [nil]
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
                        ['and', ['==', ta, 5], ['!=', ['tc-load', sandbox], 2]],
                        [
                            'let',
                            [[sub, i64, ['and', [load, i64, ['i64->ptr', wa], -5], 248]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', sub, ['and', [load, i64, ['i64->ptr', wb], -5], 248]],
                                    ['or', ['==', sub, 136], ['==', sub, 184], ['==', sub, 248]]
                                ],
                                [
                                    'let',
                                    [[n, i64, [load, i64, ['i64->ptr', wa], 3]]],
                                    ['if', ['!=', n, [load, i64, ['i64->ptr', wb], 3]], [ret, [nil]]],
                                    [
                                        'let',
                                        [[nb, i64, [shl, n, [select, ['==', sub, 136], 3, [select, ['==', sub, 184], 2, 0]]]]],
                                        [tailcall, "rt_w1d_eq_bytes_val", ['+', wa, 11], nb, ['+', wb, 11], nb]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['==', ['and', [shr, 98, ta], 1], 0], [ret, [nil]]],
                    [tailcall, "rt_equal_slow", a, b]
                ]
            ]
        ]
    ].

%% Returns M4a core pair/list routines (cons, car, cdr, length, nth, elt, reverse, list, append, equal).
xa_air_rt_core_list_routines() ->
    _Th1 = xa_air_rt_core_list_part_6(),
    _Th2 = xa_append_fast(xa_air_rt_core_list_part_5(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_core_list_part_4(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_core_list_part_3(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_core_list_part_2(), _Th4),
    xa_append_fast(xa_air_rt_core_list_part_1(), _Th5).

%% Concatenates all six M4a core portable runtime routine groups in canonical order.
xa_air_rt_core_routines() ->
    _Th1 = xa_air_rt_core_vec_io_routines(),
    _Th2 = xa_append_fast(xa_air_rt_core_str_routines(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_core_list_routines(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_core_num_routines(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_core_gc_routines(), _Th4),
    xa_append_fast(xa_air_rt_core_io_err_routines(), _Th5).

%% Lowers the standalone M4a core runtime module (xa_rt_core) for a given target architecture.
xa_air_rt_core_mod(Target) ->
    Forms = xa_append_fast(xa_air_rt_core_data(), xa_air_rt_core_routines()),
    xa_air_rt_lower_mod("xa_rt_core", Forms, Target).

%% AVX2 byte-range equality (`rt_w1x_eq_bytes_avx_val`) and SIMD 64-bit word fill (`rt_w1x_fill64`).
xa_air_rt_w1d_simd_extra_a() ->
    [
        [
            routine,
            "rt_w1x_eq_bytes_avx_val",
            [[a, ptr], [b, ptr], [n, i64]],
            '->',
            [val],
            [attrs, noguard, 'x64-hw-leaf'],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [ae, ptr, ['ptr+', a, ['-', n, 32]]],
                            [be, ptr, ['ptr+', b, ['-', n, 32]]],
                            [z, [vec, i8, 32], [vzero, [vec, i8, 32]]]
                        ],
                        [
                            'if',
                            [
                                '!=',
                                [shl, ['+', [vmask, [veq, [vload, [vec, i8, 32], a, 0], [vload, [vec, i8, 32], b, 0]]], 1], 32],
                                0
                            ],
                            [progn, [vzeroupper], [ret, [nil]]]
                        ],
                        [
                            'let*',
                            [[adv, i64, ['-', 32, ['and', ['ptr->i64', a], 31]]], ['rem', i64, ['-', n, adv]]],
                            ['set!', a, ['ptr+', a, adv]],
                            ['set!', b, ['ptr+', b, adv]],
                            [
                                'if',
                                ['>=', 'rem', 256],
                                [
                                    progn,
                                    ['set!', a, ['ptr+', a, 128]],
                                    ['set!', b, ['ptr+', b, 128]],
                                    [
                                        while,
                                        ['>=', 'rem', 256],
                                        [
                                            'let*',
                                            [
                                                [
                                                    m0,
                                                    [vec, i8, 32],
                                                    [
                                                        vor,
                                                        [vxor, [vload, [vec, i8, 32], a, -128], [vload, [vec, i8, 32], b, -128]],
                                                        [vxor, [vload, [vec, i8, 32], a, -96], [vload, [vec, i8, 32], b, -96]]
                                                    ]
                                                ],
                                                [
                                                    m1,
                                                    [vec, i8, 32],
                                                    [
                                                        vor,
                                                        [vxor, [vload, [vec, i8, 32], a, -64], [vload, [vec, i8, 32], b, -64]],
                                                        [vxor, [vload, [vec, i8, 32], a, -32], [vload, [vec, i8, 32], b, -32]]
                                                    ]
                                                ],
                                                [m01, [vec, i8, 32], [vor, m0, m1]],
                                                [
                                                    m2,
                                                    [vec, i8, 32],
                                                    [
                                                        vor,
                                                        [vxor, [vload, [vec, i8, 32], a, 0], [vload, [vec, i8, 32], b, 0]],
                                                        [vxor, [vload, [vec, i8, 32], a, 32], [vload, [vec, i8, 32], b, 32]]
                                                    ]
                                                ],
                                                [
                                                    m3,
                                                    [vec, i8, 32],
                                                    [
                                                        vor,
                                                        [vxor, [vload, [vec, i8, 32], a, 64], [vload, [vec, i8, 32], b, 64]],
                                                        [vxor, [vload, [vec, i8, 32], a, 96], [vload, [vec, i8, 32], b, 96]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['!=', [shl, ['+', [vmask, [veq, [vor, m01, [vor, m2, m3]], z]], 1], 32], 0],
                                                [progn, [vzeroupper], [ret, [nil]]]
                                            ]
                                        ],
                                        ['set!', a, ['ptr+', a, 256]],
                                        ['set!', b, ['ptr+', b, 256]],
                                        ['set!', 'rem', ['-', 'rem', 256]]
                                    ],
                                    ['set!', a, ['ptr+', a, -128]],
                                    ['set!', b, ['ptr+', b, -128]]
                                ]
                            ],
                            [
                                while,
                                ['>=', 'rem', 32],
                                [
                                    'if',
                                    [
                                        '!=',
                                        [shl, ['+', [vmask, [veq, [vload, [vec, i8, 32], a, 0], [vload, [vec, i8, 32], b, 0]]], 1], 32],
                                        0
                                    ],
                                    [progn, [vzeroupper], [ret, [nil]]]
                                ],
                                ['set!', a, ['ptr+', a, 32]],
                                ['set!', b, ['ptr+', b, 32]],
                                ['set!', 'rem', ['-', 'rem', 32]]
                            ],
                            [
                                'if',
                                ['>', 'rem', 0],
                                [
                                    'if',
                                    [
                                        '!=',
                                        [shl, ['+', [vmask, [veq, [vload, [vec, i8, 32], ae, 0], [vload, [vec, i8, 32], be, 0]]], 1], 32],
                                        0
                                    ],
                                    [progn, [vzeroupper], [ret, [nil]]]
                                ]
                            ]
                        ],
                        [vzeroupper],
                        [ret, ['$alien:sym:true']]
                    ]
                ],
                [portable, [tailcall, "rt_w1d_eq_bytes_val", ['ptr->i64', a], n, ['ptr->i64', b], n]]
            ]
        ],
        [
            routine,
            "rt_w1x_eq_bytes_avx",
            [[pa, i64], [pb, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline],
            [
                ret,
                [
                    select,
                    ['==', ['val->i64', [call, "rt_w1x_eq_bytes_avx_val", ['i64->ptr', pa], ['i64->ptr', pb], n]], 7],
                    0,
                    1
                ]
            ]
        ],
        [
            routine,
            "rt_w1x_fill64",
            [[dp, ptr], [nw, i64], [w64, i64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['and', ['>=', nw, 16], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                        [
                            'let',
                            [[v, [vec, i64, 4], [vbcast, [vec, i64, 4], w64]], [k, i64, [shr, nw, 4]]],
                            [
                                while,
                                ['>', k, 0],
                                [vstore, [vec, i64, 4], dp, 0, v],
                                [vstore, [vec, i64, 4], dp, 32, v],
                                [vstore, [vec, i64, 4], dp, 64, v],
                                [vstore, [vec, i64, 4], dp, 96, v],
                                ['set!', dp, ['ptr+', dp, 128]],
                                ['set!', k, ['-', k, 1]]
                            ],
                            ['set!', k, ['and', [shr, nw, 2], 3]],
                            [
                                while,
                                ['>', k, 0],
                                [vstore, [vec, i64, 4], dp, 0, v],
                                ['set!', dp, ['ptr+', dp, 32]],
                                ['set!', k, ['-', k, 1]]
                            ],
                            [vzeroupper],
                            ['set!', k, ['and', nw, 3]],
                            [
                                while,
                                ['>', k, 0],
                                [store, i64, dp, 0, w64],
                                ['set!', dp, ['ptr+', dp, 8]],
                                ['set!', k, ['-', k, 1]]
                            ],
                            [ret, res]
                        ]
                    ],
                    [
                        'let',
                        [[v, [vec, i64, 2], [vbcast, [vec, i64, 2], w64]], [k, i64, [shr, nw, 3]]],
                        [
                            while,
                            ['>', k, 0],
                            [vstore, [vec, i64, 2], dp, 0, v],
                            [vstore, [vec, i64, 2], dp, 16, v],
                            [vstore, [vec, i64, 2], dp, 32, v],
                            [vstore, [vec, i64, 2], dp, 48, v],
                            ['set!', dp, ['ptr+', dp, 64]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', [shr, nw, 1], 3]],
                        [
                            while,
                            ['>', k, 0],
                            [vstore, [vec, i64, 2], dp, 0, v],
                            ['set!', dp, ['ptr+', dp, 16]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['if', ['!=', ['and', nw, 1], 0], [store, i64, dp, 0, w64]],
                        [ret, res]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [[v, [vec, i64, 2], [vbcast, [vec, i64, 2], w64]], [k, i64, [shr, nw, 3]]],
                        [
                            while,
                            ['>', k, 0],
                            [vstore, [vec, i64, 2], dp, 0, v],
                            [vstore, [vec, i64, 2], dp, 16, v],
                            [vstore, [vec, i64, 2], dp, 32, v],
                            [vstore, [vec, i64, 2], dp, 48, v],
                            ['set!', dp, ['ptr+', dp, 64]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', [shr, nw, 1], 3]],
                        [
                            while,
                            ['>', k, 0],
                            [vstore, [vec, i64, 2], dp, 0, v],
                            ['set!', dp, ['ptr+', dp, 16]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['if', ['!=', ['and', nw, 1], 0], [store, i64, dp, 0, w64]],
                        [ret, res]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[k, i64, [shr, nw, 2]]],
                        [
                            while,
                            ['>', k, 0],
                            [store, i64, dp, 0, w64],
                            [store, i64, dp, 8, w64],
                            [store, i64, dp, 16, w64],
                            [store, i64, dp, 24, w64],
                            ['set!', dp, ['ptr+', dp, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', nw, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [store, i64, dp, 0, w64],
                            ['set!', dp, ['ptr+', dp, 8]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ]
    ].

%% AVX2 exact 128-bit i64-vec sum kernel (`rt_w1x_i64_sum_avx`): sums sign-extended lo32/hi32 lanes via vpmovsxdq +
%% vpaddq and counts negative low halves via vmovmskps + popcnt, then folds to an inline fixnum or BigInt.
xa_air_rt_w1d_simd_extra_b() ->
    [
        [
            routine,
            "rt_w1x_i64_sum_avx",
            [[p, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [s0, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [s1, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [s2, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [s3, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [c, ptr, ['i64->ptr', p]],
                            [k, i64, [shr, n, 4]],
                            [neg_cnt, i64, 0],
                            [buf, ptr, [alloca, 32]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                'let*',
                                [
                                    [
                                        m0,
                                        i64,
                                        ['or', [vmask, [vload, [vec, i32, 8], c, 0]], [shl, [vmask, [vload, [vec, i32, 8], c, 32]], 8]]
                                    ],
                                    [
                                        m1,
                                        i64,
                                        ['or', [vmask, [vload, [vec, i32, 8], c, 64]], [shl, [vmask, [vload, [vec, i32, 8], c, 96]], 8]]
                                    ]
                                ],
                                ['set!', neg_cnt, ['+', neg_cnt, [popcnt, ['and', ['or', m0, [shl, m1, 16]], 1431655765]]]]
                            ],
                            ['set!', s0, [vadd, s0, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 0]]]],
                            ['set!', s1, [vadd, s1, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 16]]]],
                            ['set!', s2, [vadd, s2, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 32]]]],
                            ['set!', s3, [vadd, s3, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 48]]]],
                            ['set!', s0, [vadd, s0, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 64]]]],
                            ['set!', s1, [vadd, s1, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 80]]]],
                            ['set!', s2, [vadd, s2, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 96]]]],
                            ['set!', s3, [vadd, s3, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 112]]]],
                            ['set!', c, ['ptr+', c, 128]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [
                            'if',
                            ['!=', ['and', n, 8], 0],
                            [
                                progn,
                                [
                                    'let',
                                    [
                                        [
                                            m0,
                                            i64,
                                            ['or', [vmask, [vload, [vec, i32, 8], c, 0]], [shl, [vmask, [vload, [vec, i32, 8], c, 32]], 8]]
                                        ]
                                    ],
                                    ['set!', neg_cnt, ['+', neg_cnt, [popcnt, ['and', m0, 21845]]]]
                                ],
                                ['set!', s0, [vadd, s0, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 0]]]],
                                ['set!', s1, [vadd, s1, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 16]]]],
                                ['set!', s2, [vadd, s2, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 32]]]],
                                ['set!', s3, [vadd, s3, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 48]]]],
                                ['set!', c, ['ptr+', c, 64]]
                            ]
                        ],
                        [
                            'if',
                            ['!=', ['and', n, 4], 0],
                            [
                                progn,
                                ['set!', neg_cnt, ['+', neg_cnt, [popcnt, ['and', [vmask, [vload, [vec, i32, 8], c, 0]], 85]]]],
                                ['set!', s0, [vadd, s0, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 0]]]],
                                ['set!', s1, [vadd, s1, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 16]]]],
                                ['set!', c, ['ptr+', c, 32]]
                            ]
                        ],
                        [vstore, [vec, i64, 4], buf, 0, [vadd, [vadd, s0, s1], [vadd, s2, s3]]],
                        [vzeroupper],
                        [
                            'let',
                            [
                                [sl, i64, ['+', [load, i64, buf, 0], [load, i64, buf, 16]]],
                                [sh, i64, ['+', ['+', [load, i64, buf, 8], [load, i64, buf, 24]], neg_cnt]],
                                [r, i64, ['and', n, 3]]
                            ],
                            [
                                while,
                                ['>', r, 0],
                                ['set!', sl, ['+', sl, [zext, i64, [load, i32, c, 0]]]],
                                ['set!', sh, ['+', sh, [sext, i64, [load, i32, c, 4]]]],
                                ['set!', c, ['ptr+', c, 8]],
                                ['set!', r, ['-', r, 1]]
                            ],
                            [
                                'let*',
                                [
                                    [l1, i64, [shl, sh, 32]],
                                    [lo, i64, ['+', l1, sl]],
                                    [hi, i64, ['+', ['+', [sar, sh, 32], [sar, sl, 63]], ['if', ['u<', lo, l1], 1, 0]]]
                                ],
                                [
                                    'if',
                                    ['==', hi, [sar, lo, 63]],
                                    ['let', [[sx, i64, [shl, lo, 3]]], ['if', ['==', [sar, sx, 3], lo], [ret, ['fix-word', sx]]]]
                                ],
                                [tailcall, "rt_w1d_i128_to_val", lo, hi]
                            ]
                        ]
                    ]
                ],
                [portable, [ret, ['fix-word', 0]]]
            ]
        ]
    ].

