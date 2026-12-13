% [Alien pure view (erlang) | 34 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_pal_ffi_routines/0, xa_air_rt_pal_ffi_bmi2_nonx64_stubs/0, xa_air_rt_pal_ffi_scan_routines/0]).

%% Enforce the foreign-memory capability gate and marshal scalar values.
% local
xa_air_rt_pal_ffi_scalars() ->
    [
        [
            routine,
            "rt_ffi_sb_cap_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_sb_cap_err"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_ffi_sb_cap_i64",
            nil,
            '->',
            [i64],
            [attrs, noguard, noreturn],
            ['call-void', "rt_sb_cap_err"],
            [ret, 0]
        ],
        [
            routine,
            "rt_ffi_trap_msg",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_fatal_str", msg]
        ],
        [
            routine,
            "rt_ffi_i64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_i64_to_val", x]
        ],
        [
            routine,
            "rt_ffi_u64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_u64_to_val", x]
        ],
        [
            routine,
            "rt_ffi_val_to_i64",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_val_to_raw_i64", v]
        ],
        [
            routine,
            "rt_ffi_val_to_u64",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 0],
                    [
                        'let',
                        [[n, i64, [sar, w, 3]]],
                        ['if', ['<', n, 0], [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, 0]]],
                        [ret, n]
                    ]
                ],
                ['if', ['!=', tg, 6], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, 6]],
                        [sign, i64, [load, i64, ['i64->ptr', obj], 8]],
                        [nl, i64, [load, i64, ['i64->ptr', obj], 16]]
                    ],
                    [
                        'if',
                        ['or', ['<', sign, 0], ['u>', nl, 2]],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, 0]]
                    ],
                    [
                        'let',
                        [[u, i64, 0]],
                        [
                            'if',
                            ['>', nl, 0],
                            [
                                'let',
                                [[lp, ptr, ['i64->ptr', ['+', obj, 24]]]],
                                ['set!', u, [zext, i64, [load, i32, lp, 0]]],
                                ['if', ['==', nl, 2], ['set!', u, ['or', u, [shl, [zext, i64, [load, i32, lp, 4]], 32]]]]
                            ]
                        ],
                        [ret, u]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_val_to_i32",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[x, i64, [call, "rt_ffi_val_to_i64", v]]],
                [
                    'if',
                    ['or', ['<', x, -2147483648], ['>', x, 2147483647]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, 0]]
                ],
                [ret, x]
            ]
        ],
        [
            routine,
            "rt_ffi_val_to_u32",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[x, i64, [call, "rt_ffi_val_to_u64", v]]],
                [
                    'if',
                    ['u>', x, 4294967295],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, 0]]
                ],
                [ret, x]
            ]
        ],
        [
            routine,
            "rt_ffi_val_to_f64",
            [[v, val]],
            '->',
            [f64],
            [attrs, noguard],
            [tailcall, "rt_f64_unbox", v]
        ],
        [
            routine,
            "rt_ffi_val_to_f32",
            [[v, val]],
            '->',
            [f32],
            [attrs, noguard],
            ['let', [[d, f64, [call, "rt_f64_unbox", v]]], [ret, ['f64->f32', d]]]
        ],
        [
            routine,
            "rt_ffi_val_to_bool",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['val->i64', v], 7], [ret, 0], [ret, 1]]
        ],
        [routine, "rt_ffi_box_f64", [[x, f64]], '->', [val], [attrs, noguard], [tailcall, "rt_f64_box", x]],
        [
            routine,
            "rt_ffi_bool_to_val",
            [[b, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', b, 0], [ret, [nil]], [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]]]
        ]
    ].

%% Marshal C strings and unwind temporary allocations.
% local
xa_air_rt_pal_ffi_strings_and_cleanup() ->
    [
        [
            routine,
            "rt_ffi_cstr_to_val",
            [[p, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'if',
                ['==', p, 0],
                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
            ],
            [
                'let',
                [[n, i64, 0], [found, i64, 0]],
                [
                    impl,
                    [
                        wasm32,
                        [
                            'let',
                            [[top, i64, [shl, [call, "rt_wasm_memory_size"], 16]]],
                            [
                                'if',
                                ['u>=', p, top],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                            ],
                            [
                                while,
                                ['<', n, 16777216],
                                [
                                    'if',
                                    ['u>=', n, ['-', top, p]],
                                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                                ],
                                [
                                    'if',
                                    ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', p, n]], 0]], 0],
                                    [progn, ['set!', found, 1], [break]]
                                ],
                                ['set!', n, ['+', n, 1]]
                            ]
                        ]
                    ],
                    [
                        portable,
                        [
                            while,
                            ['<', n, 16777216],
                            [
                                'if',
                                ['u<', ['+', p, n], p],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_ptr_ovf"]], [ret, [nil]]]
                            ],
                            [
                                'if',
                                ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', p, n]], 0]], 0],
                                [progn, ['set!', found, 1], [break]]
                            ],
                            ['set!', n, ['+', n, 1]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', found, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_cstr_term"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [[s, val, [call, "rt_str_alloc", n]], [dst, i64, ['+', ['-', ['val->i64', s], 2], 16]]],
                    ['if', ['>', n, 0], [memcpy, ['i64->ptr', dst], ['i64->ptr', p], n]],
                    [ret, s]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_cbytes_to_val",
            [[p, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'if',
                ['or', ['<', n, 0], ['>', n, 1073741824]],
                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
            ],
            ['if', ['==', n, 0], [tailcall, "rt_str_alloc", 0]],
            [
                'if',
                ['==', p, 0],
                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
            ],
            [call, "rt_ffi_ptr_add_raw", p, n],
            [
                'let*',
                [[s, val, [call, "rt_str_alloc", n]], [dst, i64, ['+', ['-', ['val->i64', s], 2], 16]]],
                [memcpy, ['i64->ptr', dst], ['i64->ptr', p], n],
                [ret, s]
            ]
        ],
        [
            routine,
            "rt_ffi_val_to_cstr_buf",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_i64"]],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, 0]]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, 2]],
                        [slen, i64, [load, i64, ['i64->ptr', obj], 8]],
                        [src, i64, ['+', obj, 16]],
                        [i, i64, 0]
                    ],
                    [
                        'if',
                        ['u>', slen, 268435456],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, 0]]
                    ],
                    [
                        while,
                        ['u<=', ['+', i, 8], slen],
                        [
                            'let',
                            [[x, i64, [load, i64, ['i64->ptr', ['+', src, i]], 0]]],
                            [
                                'if',
                                ['!=', ['and', ['and', ['-', x, 72340172838076673], ['xor', x, -1]], -9187201950435737472], 0],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_cstr_nul"]], [ret, 0]]
                            ],
                            ['set!', i, ['+', i, 8]]
                        ]
                    ],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', src, i]], 0]], 0],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_cstr_nul"]], [ret, 0]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'if',
                        ['u<', slen, 1024],
                        [
                            'let*',
                            [
                                [tc, i64, ['tc-load', base]],
                                [top, i64, [load, i64, ['i64->ptr', ['+', tc, 70080]], 0]],
                                [need, i64, ['and', ['+', slen, 32], -16]]
                            ],
                            [
                                'if',
                                ['and', ['>=', top, 0], ['u<=', ['+', top, need], 2048]],
                                [
                                    'let',
                                    [[node, i64, ['+', ['+', tc, 70144], top]]],
                                    [store, i64, ['i64->ptr', node], 0, ['tc-load', 'ffi-cleanup-top']],
                                    [store, i64, ['i64->ptr', node], 8, 0],
                                    ['tc-store', 'ffi-cleanup-top', node],
                                    [store, i64, ['i64->ptr', ['+', tc, 70080]], 0, ['+', top, need]],
                                    ['if', ['>', slen, 0], [memcpy, ['i64->ptr', ['+', node, 16]], ['i64->ptr', src], slen]],
                                    [store, i8, ['i64->ptr', ['+', ['+', node, 16], slen]], 0, [trunc, i8, 0]],
                                    [ret, ['+', node, 16]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [tot, i64, ['and', ['+', ['+', slen, 17], 4095], -4096]],
                            [m, i64, [call, "rt_pal_mmap_anon", tot]]
                        ],
                        ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]],
                        [
                            'let',
                            [[prev, i64, ['tc-load', 'ffi-cleanup-top']]],
                            [store, i64, ['i64->ptr', m], 0, prev],
                            [store, i64, ['i64->ptr', m], 8, tot],
                            ['tc-store', 'ffi-cleanup-top', m]
                        ],
                        ['if', ['>', slen, 0], [memcpy, ['i64->ptr', ['+', m, 16]], ['i64->ptr', src], slen]],
                        [store, i8, ['i64->ptr', ['+', ['+', m, 16], slen]], 0, [trunc, i8, 0]],
                        [ret, ['+', m, 16]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_cleanup_free_node",
            [[node, i64], [sz, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', sz, 0],
                [
                    'let',
                    [[tc, i64, ['tc-load', base]]],
                    [store, i64, ['i64->ptr', ['+', tc, 70080]], 0, ['-', node, ['+', tc, 70144]]],
                    [ret]
                ]
            ],
            [
                'if',
                ['==', sz, 1],
                [
                    'let',
                    [[np, ptr, ['i64->ptr', node]], [tc, i64, ['tc-load', base]]],
                    [store, i64, np, 16, 0],
                    [store, i64, np, 24, 0],
                    [store, i64, np, 32, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 74224]], 0, [load, i64, np, 40]],
                    [ret]
                ]
            ],
            ['call-void', "rt_pal_munmap_raw", node, sz]
        ],
        [
            routine,
            "rt_ffi_cleanup_pop_one",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cur, i64, ['tc-load', 'ffi-cleanup-top']]],
                [
                    'if',
                    ['!=', cur, 0],
                    [
                        'let',
                        [[prev, i64, [load, i64, ['i64->ptr', cur], 0]], [sz, i64, [load, i64, ['i64->ptr', cur], 8]]],
                        ['tc-store', 'ffi-cleanup-top', prev],
                        ['call-void', "rt_ffi_cleanup_free_node", cur, sz]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_cleanup_unwind",
            [[target_top, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cur, i64, ['tc-load', 'ffi-cleanup-top']]],
                [
                    while,
                    ['and', ['!=', cur, 0], ['!=', cur, target_top]],
                    [
                        'let',
                        [[prev, i64, [load, i64, ['i64->ptr', cur], 0]], [sz, i64, [load, i64, ['i64->ptr', cur], 8]]],
                        ['tc-store', 'ffi-cleanup-top', prev],
                        ['call-void', "rt_ffi_cleanup_free_node", cur, sz],
                        ['set!', cur, prev]
                    ]
                ],
                ['tc-store', 'ffi-cleanup-top', target_top]
            ]
        ]
    ].

%% Track FFI errors and implement checked pointer arithmetic.
% local
xa_air_rt_pal_ffi_errors_and_pointers() ->
    [
        [
            routine,
            "rt_lib_err_active_add",
            [[delta, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [portable, [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_err_active"]], 0, delta], [ret]]
            ]
        ],
        [
            routine,
            "rt_ffi_set_last_err",
            [[msg_ptr, i64], [msg_len, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [dst, i64, ['+', tc, 65536]],
                    [n, i64, ['if', ['<', msg_len, 0], 0, ['if', ['>', msg_len, 1023], 1023, msg_len]]]
                ],
                [
                    'if',
                    ['and', ['!=', msg_ptr, 0], ['>', n, 0]],
                    [memcpy, ['i64->ptr', dst], ['i64->ptr', msg_ptr], n]
                ],
                [store, i8, ['i64->ptr', ['+', dst, n]], 0, [trunc, i8, 0]],
                [
                    'if',
                    ['==', ['tc-load', 'ffi-last-err'], 0],
                    [progn, ['tc-store', 'ffi-last-err', 1], ['call-void', "rt_lib_err_active_add", 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_clear_last_err",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', ['tc-load', 'ffi-last-err'], 0],
                [progn, ['tc-store', 'ffi-last-err', 0], ['call-void', "rt_lib_err_active_add", -1]]
            ]
        ],
        [
            routine,
            "rt_ffi_set_last_err_val",
            [[v, val]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_ffi_handle_poison_busy"],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 2],
                    [
                        'let*',
                        [[obj, i64, ['-', w, 2]], [slen, i64, [load, i64, ['i64->ptr', obj], 8]]],
                        ['call-void', "rt_ffi_set_last_err", ['+', obj, 16], slen],
                        [ret]
                    ]
                ],
                [
                    'let*',
                    [
                        [fb, i64, ['-', ['val->i64', [data, "rt_d_ffi_generic_err"]], 2]],
                        [fblen, i64, [load, i64, ['i64->ptr', fb], 8]]
                    ],
                    ['call-void', "rt_ffi_set_last_err", ['+', fb, 16], fblen]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_ptr_add_raw",
            [[p, i64], [off, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', p, 0],
                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, 0]]
            ],
            [
                impl,
                [
                    wasm32,
                    [
                        'let',
                        [[top, i64, [shl, [call, "rt_wasm_memory_size"], 16]]],
                        [
                            'if',
                            [
                                'or',
                                ['u>', p, top],
                                ['and', ['>=', off, 0], ['u>', off, ['-', top, p]]],
                                ['and', ['<', off, 0], ['u>', ['-', 0, off], p]]
                            ],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, 0]]
                        ]
                    ]
                ],
                [portable, [progn]]
            ],
            [
                'let',
                [[res, i64, ['+', p, off]]],
                [
                    'if',
                    ['and', ['>=', off, 0], ['u<', res, p]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_ptr_ovf"]], [ret, 0]]
                ],
                [
                    'if',
                    ['and', ['<', off, 0], ['u>', res, p]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_ptr_ovf"]], [ret, 0]]
                ],
                [ret, res]
            ]
        ],
        [
            routine,
            "rt_ffi_ptr_add",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [wasm32, [progn]],
                [
                    portable,
                    [
                        'let',
                        [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                        [
                            'if',
                            ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                            [
                                'let',
                                [[sum, i64, ['+', wp, wo]]],
                                [
                                    'if',
                                    ['and', ['>=', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                                    [ret, ['i64->val', sum]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [res, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [tailcall, "rt_ffi_u64_to_val", res]
            ]
        ]
    ].

%% Read and write foreign byte buffers and decode foreign strings.
% local
xa_air_rt_pal_ffi_bytes_and_strings() ->
    [
        [
            routine,
            "rt_ffi_read_bytes",
            [[pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['>', n, 0], [call, "rt_ffi_ptr_add_raw", p, n]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, n], 7], -8]],
                        [raw, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', raw]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                    [store, i64, pp, 8, n],
                    [
                        'if',
                        ['>', n, 0],
                        [
                            progn,
                            [store, i64, pp, ['-', totb, 8], 0],
                            [
                                impl,
                                [aarch64, [call, "rt_ffi_memcpy_raw", ['+', raw, 16], p, n]],
                                [portable, [memcpy, ['i64->ptr', ['+', raw, 16]], ['i64->ptr', p], n]]
                            ]
                        ]
                    ],
                    [ret, ['i64->val', ['or', raw, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_bytes",
            [[pv, val], [capv, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                impl,
                [wasm32, [tailcall, "rt_ffi_write_bytes_slow", pv, capv, b]],
                [
                    portable,
                    [
                        'let',
                        [[wp, i64, ['val->i64', pv]], [wc, i64, ['val->i64', capv]], [wb, i64, ['val->i64', b]]],
                        [
                            'if',
                            ['and', ['==', ['and', ['or', wp, wc], 7], 0], ['>', wp, 0], ['u<=', wc, 2147483648]],
                            [
                                'let',
                                [[tg, i64, ['and', wb, 7]]],
                                [
                                    'if',
                                    ['==', tg, 2],
                                    [
                                        'let*',
                                        [[obj, i64, ['-', wb, 2]], [n, i64, [load, i64, ['i64->ptr', obj], 8]]],
                                        ['if', ['u<=', n, [shr, wc, 3]], [tailcall, "rt_ffi_memcpy_raw", [shr, wp, 3], ['+', obj, 16], n]]
                                    ],
                                    [
                                        'if',
                                        ['==', tg, 5],
                                        [
                                            'let*',
                                            [[obj, i64, ['-', wb, 5]], [hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                                            [
                                                'if',
                                                ['==', ['and', hdr, 248], 248],
                                                [
                                                    'let',
                                                    [[n, i64, [load, i64, ['i64->ptr', obj], 8]]],
                                                    ['if', ['u<=', n, [shr, wc, 3]], [tailcall, "rt_ffi_memcpy_raw", [shr, wp, 3], ['+', obj, 16], n]]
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
            [tailcall, "rt_ffi_write_bytes_slow", pv, capv, b]
        ],
        [
            routine,
            "rt_ffi_write_bytes_slow",
            [[pv, val], [capv, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [cap, i64, [call, "rt_ffi_val_to_i64", capv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [[w, i64, ['val->i64', b]], [tg, i64, ['and', w, 7]]],
                    [
                        'if',
                        ['==', tg, 5],
                        [
                            'let*',
                            [[obj, i64, ['-', w, 5]], [hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                            [
                                'if',
                                ['!=', ['and', hdr, 248], 248],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_not_u8v_or_str"]], [ret, [nil]]]
                            ],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', obj], 8]]],
                                [
                                    'if',
                                    ['or', ['<', cap, 0], ['u>', n, cap]],
                                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                                ],
                                [
                                    'if',
                                    ['>', n, 0],
                                    [
                                        progn,
                                        [call, "rt_ffi_ptr_add_raw", p, n],
                                        [memcpy, ['i64->ptr', p], ['i64->ptr', ['+', obj, 16]], n]
                                    ]
                                ],
                                [ret, ['fix-word', [shl, n, 3]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', tg, 2],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_not_u8v_or_str"]], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [[obj, i64, ['-', w, 2]], [n, i64, [load, i64, ['i64->ptr', obj], 8]]],
                        [
                            'if',
                            ['or', ['<', cap, 0], ['u>', n, cap]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['>', n, 0],
                            [
                                progn,
                                [call, "rt_ffi_ptr_add_raw", p, n],
                                [memcpy, ['i64->ptr', p], ['i64->ptr', ['+', obj, 16]], n]
                            ]
                        ],
                        [ret, ['fix-word', [shl, n, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_str",
            [[pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['>', n, 0], [call, "rt_ffi_ptr_add_raw", p, n]],
                [
                    'let*',
                    [[s, val, [call, "rt_str_alloc", n]], [dst, i64, ['+', ['-', ['val->i64', s], 2], 16]]],
                    [
                        'if',
                        ['>', n, 0],
                        [
                            impl,
                            [aarch64, [call, "rt_ffi_memcpy_raw", dst, p, n]],
                            [portable, [memcpy, ['i64->ptr', dst], ['i64->ptr', p], n]]
                        ]
                    ],
                    [ret, s]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_cstr",
            [[pv, val], [maxv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [max_n, i64, [call, "rt_ffi_val_to_i64", maxv]]],
                ['if', ['==', p, 0], [ret, [nil]]],
                [
                    'if',
                    ['<', max_n, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [lim, i64, ['if', ['>', max_n, 16777216], 16777216, max_n]],
                        [top, i64, 0],
                        [n, i64, 0],
                        [found, i64, 0]
                    ],
                    [
                        impl,
                        [
                            wasm32,
                            ['set!', top, [shl, [call, "rt_wasm_memory_size"], 16]],
                            [
                                'if',
                                ['u>', p, top],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                            ]
                        ],
                        [portable, [progn]]
                    ],
                    [
                        while,
                        ['<', n, lim],
                        [
                            'let',
                            [[addr, i64, ['+', p, n]]],
                            [
                                'if',
                                ['and', ['>', n, 0], ['u<', addr, p]],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_ptr_ovf"]], [ret, [nil]]]
                            ],
                            [
                                impl,
                                [
                                    wasm32,
                                    [
                                        'if',
                                        ['u>=', addr, top],
                                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                                    ]
                                ],
                                [portable, [progn]]
                            ],
                            [
                                'if',
                                ['==', [zext, i64, [load, i8, ['i64->ptr', addr], 0]], 0],
                                [progn, ['set!', found, 1], [break]]
                            ]
                        ],
                        ['set!', n, ['+', n, 1]]
                    ],
                    [
                        'if',
                        ['==', found, 0],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_cstr_term"]], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [[s, val, [call, "rt_str_alloc", n]], [dst, i64, ['+', ['-', ['val->i64', s], 2], 16]]],
                        ['if', ['>', n, 0], [memcpy, ['i64->ptr', dst], ['i64->ptr', p], n]],
                        [ret, s]
                    ]
                ]
            ]
        ]
    ].

%% Read and write foreign i64 and f64 values.
%% Non-allocating (nogc) fixed-width scalar FFI reads/writes (`ffi-read-i64-fx`, `ffi-read-i32`, `ffi-read-u32`, `ffi-write-i32`).
%% Unlike `rt_ffi_read_i64`, `rt_ffi_read_i64_fx` traps on 61-bit fixnum overflow instead of allocating a BigInt,
%% preserving `nogc` and `no-heap-regs` across FFI callers.
% local
xa_air_rt_pal_ffi_i32_and_fx_scalars() ->
    [
        [
            routine,
            "rt_ffi_read_i64_fx",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let*',
                                [[x, i64, [load, i64, ['i64->ptr', [sar, sum, 3]], 0]], [s, i64, [shl, x, 3]]],
                                ['if', ['==', [sar, s, 3], x], [ret, ['i64->val', s]]],
                                ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 8],
                [
                    'let*',
                    [[x, i64, [load, i64, ['i64->ptr', addr], 0]], [s, i64, [shl, x, 3]]],
                    [
                        'if',
                        ['!=', [sar, s, 3], x],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, [nil]]]
                    ],
                    [ret, ['i64->val', s]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_i32",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let',
                                [[w, i32, [load, i32, ['i64->ptr', [sar, sum, 3]], 0]]],
                                [ret, ['i64->val', [shl, [sext, i64, w], 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 4],
                [
                    'let',
                    [[w, i32, [load, i32, ['i64->ptr', addr], 0]]],
                    [ret, ['i64->val', [shl, [sext, i64, w], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_u32",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let',
                                [[w, i32, [load, i32, ['i64->ptr', [sar, sum, 3]], 0]]],
                                [ret, ['i64->val', [shl, [zext, i64, w], 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 4],
                [
                    'let',
                    [[w, i32, [load, i32, ['i64->ptr', addr], 0]]],
                    [ret, ['i64->val', [shl, [zext, i64, w], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_i32",
            [[pv, val], [offv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]], [wv, i64, ['val->i64', v]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', ['or', wp, wo], wv], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]], [iv, i64, [sar, wv, 3]]],
                        [
                            'if',
                            [
                                'and',
                                ['>', sum, 0],
                                ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]],
                                ['u<=', ['+', iv, 2147483648], 6442450943]
                            ],
                            [progn, [store, i32, ['i64->ptr', [sar, sum, 3]], 0, [trunc, i32, iv]], [ret, [nil]]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]],
                    [x, i64, [call, "rt_ffi_val_to_i64", v]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 4],
                [
                    'if',
                    ['or', ['<', x, -2147483648], ['>', x, 4294967295]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, [nil]]]
                ],
                [store, i32, ['i64->ptr', addr], 0, [trunc, i32, x]],
                [ret, [nil]]
            ]
        ]
    ].

%% Builtin (ffi-read-i64 p off): signed 64-bit load.
% local
xa_air_rt_pal_ffi_wide_scalars() ->
    [
        [
            routine,
            "rt_ffi_read_i64",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let*',
                                [[x, i64, [load, i64, ['i64->ptr', [sar, sum, 3]], 0]], [s, i64, [shl, x, 3]]],
                                ['if', ['==', [sar, s, 3], x], [ret, ['i64->val', s]]],
                                [tailcall, "rt_i64_to_val", x]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 8],
                ['let', [[x, i64, [load, i64, ['i64->ptr', addr], 0]]], [tailcall, "rt_ffi_i64_to_val", x]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_i64",
            [[pv, val], [offv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]], [wv, i64, ['val->i64', v]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', ['or', wp, wo], wv], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [progn, [store, i64, ['i64->ptr', [sar, sum, 3]], 0, [sar, wv, 3]], [ret, [nil]]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 8],
                [
                    'let',
                    [[x, i64, [call, "rt_ffi_val_to_i64", v]]],
                    [store, i64, ['i64->ptr', addr], 0, x],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_f64",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [tailcall, "rt_f64_box", [load, f64, ['i64->ptr', [sar, sum, 3]], 0]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 8],
                ['let', [[x, f64, [load, f64, ['i64->ptr', addr], 0]]], [tailcall, "rt_f64_box", x]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_f64",
            [[pv, val], [offv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let',
                                [[x, f64, [call, "rt_f64_unbox", v]]],
                                [store, f64, ['i64->ptr', [sar, sum, 3]], 0, x],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 8],
                ['let', [[x, f64, [call, "rt_f64_unbox", v]]], [store, f64, ['i64->ptr', addr], 0, x], [ret, [nil]]]
            ]
        ]
    ].

%% Secret key storage outside the moving GC heap: a page-aligned anonymous mapping excluded from core dumps and
%% dropped from fork children, plus a wipe that the optimizer can never merge, sink or delete.
% local
xa_air_rt_pal_ffi_secret_memory() ->
    [
        [
            routine,
            "rt_ffi_secret_alloc",
            [[nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[n, i64, [call, "rt_ffi_val_to_i64", nv]], [lk, i64, 0]],
                ['if', ['<', n, 0], [progn, ['set!', n, ['-', 0, n]], ['set!', lk, 1]]],
                [
                    'if',
                    ['or', ['<=', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [[sz, i64, ['and', ['+', n, 4095], -4096]], [m, i64, [call, "rt_pal_mmap_anon", sz]]],
                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                    [call, "rt_pal_madvise", m, sz, 16],
                    [call, "rt_pal_madvise", m, sz, 18],
                    ['if', ['!=', lk, 0], [store, i64, ['i64->ptr', m], 0, [call, "rt_pal_mlock", m, sz]]],
                    [tailcall, "rt_ffi_u64_to_val", m]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_zeroize",
            [[pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[d, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['==', d, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['>', n, 0],
                    [
                        progn,
                        [call, "rt_ffi_ptr_add_raw", d, n],
                        [
                            'let',
                            [[i, i64, 0]],
                            [
                                while,
                                ['and', ['<', i, n], ['!=', ['and', ['+', d, i], 7], 0]],
                                ['store-rel', i8, ['i64->ptr', ['+', d, i]], 0, [trunc, i8, 0]],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [
                                while,
                                ['<=', ['+', i, 8], n],
                                ['store-rel', i64, ['i64->ptr', ['+', d, i]], 0, 0],
                                ['set!', i, ['+', i, 8]]
                            ],
                            [
                                while,
                                ['<', i, n],
                                ['store-rel', i8, ['i64->ptr', ['+', d, i]], 0, [trunc, i8, 0]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [fence]
                    ]
                ],
                [tailcall, "rt_ffi_i64_to_val", n]
            ]
        ]
    ].

%% Read and write foreign u8 values and provide byte copy and fill.
% local
xa_air_rt_pal_ffi_byte_memory() ->
    [
        [
            routine,
            "rt_ffi_read_u8",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let',
                                [[b, i8, [load, i8, ['i64->ptr', [sar, sum, 3]], 0]]],
                                [ret, ['i64->val', [shl, [zext, i64, b], 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                ['let', [[b, i8, [load, i8, ['i64->ptr', addr], 0]]], [ret, ['i64->val', [shl, [zext, i64, b], 3]]]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_u8",
            [[pv, val], [offv, val], [bv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]], [wb, i64, ['val->i64', bv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', ['or', wp, wo], wb], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]], [bi, i64, [sar, wb, 3]]],
                        [
                            'if',
                            [
                                'and',
                                ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                                ['and', ['>=', bi, 0], ['<=', bi, 255]]
                            ],
                            [progn, [store, i8, ['i64->ptr', [sar, sum, 3]], 0, [trunc, i8, bi]], [ret, [nil]]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]],
                    [bi, i64, [call, "rt_ffi_val_to_i64", bv]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', bi, 0], ['>', bi, 255]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, [nil]]]
                ],
                [store, i8, ['i64->ptr', addr], 0, [trunc, i8, bi]],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_ffi_memcpy",
            [[dstv, val], [srcv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wd, i64, ['val->i64', dstv]], [ws, i64, ['val->i64', srcv]], [wn, i64, ['val->i64', nv]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', wd, ws], wn], 7], 0],
                        ['<=', wd, 0],
                        ['<=', ws, 0],
                        ['u>', wn, 2147483648]
                    ],
                    [tailcall, "rt_ffi_memcpy_slow", dstv, srcv, nv]
                ],
                [tailcall, "rt_ffi_memcpy_raw", [shr, wd, 3], [shr, ws, 3], [shr, wn, 3]]
            ]
        ],
        [
            routine,
            "rt_ffi_memset",
            [[dstv, val], [bv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [
                    [d, i64, [call, "rt_ffi_val_to_u64", dstv]],
                    [bi, i64, [call, "rt_ffi_val_to_i64", bv]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['==', d, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', bi, 0], ['>', bi, 255]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['>', n, 0],
                    [
                        progn,
                        [call, "rt_ffi_ptr_add_raw", d, n],
                        [
                            'let',
                            [[i, i64, 0], [dp, ptr, ['i64->ptr', d]], [bb, i8, [trunc, i8, bi]]],
                            [while, ['<', i, n], [store, i8, dp, i, bb], ['set!', i, ['+', i, 1]]]
                        ]
                    ]
                ],
                [tailcall, "rt_ffi_i64_to_val", n]
            ]
        ]
    ].

%% Copy foreign f64 arrays to and from runtime vectors.
% local
xa_air_rt_pal_ffi_f64_vectors() ->
    [
        [
            routine,
            "rt_ffi_read_f64_vec",
            [[pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 33554432]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['>', n, 0], [call, "rt_ffi_ptr_add_raw", p, [shl, n, 3]]],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, [shl, n, 3]]],
                        [raw, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', raw]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                    [store, i64, pp, 8, n],
                    [
                        'if',
                        ['>', n, 0],
                        [
                            impl,
                            [aarch64, [call, "rt_ffi_memcpy_raw", ['+', raw, 16], p, [shl, n, 3]]],
                            [portable, [memcpy, ['i64->ptr', ['+', raw, 16]], ['i64->ptr', p], [shl, n, 3]]]
                        ]
                    ],
                    [ret, ['i64->val', ['or', raw, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_f64_vec_into",
            [[dstv, val], [pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wd, i64, ['val->i64', dstv]]],
                ['if', ['!=', ['and', wd, 7], 5], [tailcall, "rt_w1d_err_not_f64v_val", wd]],
                [
                    'let*',
                    [[ov, i64, ['-', wd, 5]], [hdr, i64, [load, i64, ['i64->ptr', ov], 0]]],
                    ['if', ['!=', ['and', hdr, 248], 56], [tailcall, "rt_w1d_err_not_f64v_val", wd]],
                    [
                        'let*',
                        [[nchk, i64, [call, "rt_ffi_val_to_i64", nv]], [dlen0, i64, [load, i64, ['i64->ptr', ov], 8]]],
                        [
                            'if',
                            ['or', ['<', nchk, 0], ['!=', nchk, dlen0]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                        ]
                    ],
                    [tailcall, "rt_ffi_read_f64_vec", pv, nv]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_ffi_read_f64_vec_into",
            [[dstv, val], [pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wd, i64, ['val->i64', dstv]]],
                ['if', ['!=', ['and', wd, 7], 5], [tailcall, "rt_w1d_err_not_f64v_val", wd]],
                [
                    'let*',
                    [[ov, i64, ['-', wd, 5]], [hdr, i64, [load, i64, ['i64->ptr', ov], 0]]],
                    ['if', ['!=', ['and', hdr, 248], 56], [tailcall, "rt_w1d_err_not_f64v_val", wd]],
                    [
                        'let*',
                        [
                            [nchk, i64, [call, "rt_ffi_val_to_i64", nv]],
                            [dlen0, i64, [load, i64, ['i64->ptr', ['-', wd, 5]], 8]]
                        ],
                        [
                            'if',
                            ['or', ['<', nchk, 0], ['!=', nchk, dlen0]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['u<', ov, lo], ['u>=', ov, ne]],
                                [
                                    'or',
                                    ['!=', ab, 0],
                                    ['!=', ['tc-load', 'arena-depth'], 0],
                                    ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                    ['u<', ov, ['tc-load', 'old-start']],
                                    ['u>=', ov, ['tc-load', 'old-bump']]
                                ]
                            ],
                            [tailcall, "rt_ffi_read_f64_vec", pv, nv]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                            [n, i64, [call, "rt_ffi_val_to_i64", nv]],
                            [dlen, i64, [load, i64, ['i64->ptr', ov], 8]]
                        ],
                        [
                            'if',
                            ['==', p, 0],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['or', ['<', n, 0], ['!=', n, dlen]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['>', n, 0],
                            [
                                progn,
                                [call, "rt_ffi_ptr_add_raw", p, [shl, n, 3]],
                                [
                                    impl,
                                    [aarch64, [call, "rt_ffi_memcpy_raw", ['+', ov, 16], p, [shl, n, 3]]],
                                    [portable, [memcpy, ['i64->ptr', ['+', ov, 16]], ['i64->ptr', p], [shl, n, 3]]]
                                ]
                            ]
                        ],
                        [ret, dstv]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_f64_vec",
            [[pv, val], [capv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [cap, i64, [call, "rt_ffi_val_to_i64", capv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[w, i64, ['val->i64', v]]],
                    ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                    [
                        'let*',
                        [[ov, i64, ['-', w, 5]], [hdr, i64, [load, i64, ['i64->ptr', ov], 0]]],
                        ['if', ['!=', ['and', hdr, 248], 56], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ov], 8]]],
                            [
                                'if',
                                ['or', ['<', cap, 0], ['u>', n, cap]],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                            ],
                            [
                                'if',
                                ['>', n, 0],
                                [
                                    progn,
                                    [call, "rt_ffi_ptr_add_raw", p, [shl, n, 3]],
                                    [
                                        impl,
                                        [aarch64, [call, "rt_ffi_memcpy_raw", p, ['+', ov, 16], [shl, n, 3]]],
                                        [portable, [memcpy, ['i64->ptr', p], ['i64->ptr', ['+', ov, 16]], [shl, n, 3]]]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_ffi_i64_to_val", n]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Copy foreign i64 arrays to and from runtime vectors.
% local
xa_air_rt_pal_ffi_i64_vectors() ->
    [
        [
            routine,
            "rt_ffi_read_i64_vec",
            [[pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 33554432]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['>', n, 0], [call, "rt_ffi_ptr_add_raw", p, [shl, n, 3]]],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, [shl, n, 3]]],
                        [raw, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', raw]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 136]],
                    [store, i64, pp, 8, n],
                    [
                        'if',
                        ['>', n, 0],
                        [
                            impl,
                            [aarch64, [call, "rt_ffi_memcpy_raw", ['+', raw, 16], p, [shl, n, 3]]],
                            [portable, [memcpy, ['i64->ptr', ['+', raw, 16]], ['i64->ptr', p], [shl, n, 3]]]
                        ]
                    ],
                    [ret, ['i64->val', ['or', raw, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_i64_vec",
            [[pv, val], [capv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [cap, i64, [call, "rt_ffi_val_to_i64", capv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[w, i64, ['val->i64', v]]],
                    ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                    [
                        'let*',
                        [[ov, i64, ['-', w, 5]], [hdr, i64, [load, i64, ['i64->ptr', ov], 0]]],
                        ['if', ['!=', ['and', hdr, 248], 136], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ov], 8]]],
                            [
                                'if',
                                ['or', ['<', cap, 0], ['u>', n, cap]],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                            ],
                            [
                                'if',
                                ['>', n, 0],
                                [
                                    progn,
                                    [call, "rt_ffi_ptr_add_raw", p, [shl, n, 3]],
                                    [
                                        impl,
                                        [aarch64, [call, "rt_ffi_memcpy_raw", p, ['+', ov, 16], [shl, n, 3]]],
                                        [portable, [memcpy, ['i64->ptr', p], ['i64->ptr', ['+', ov, 16]], [shl, n, 3]]]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_ffi_i64_to_val", n]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Supply the AVX2 and NEON variants of the foreign f64 dot kernel.
% local
xa_air_rt_pal_ffi_dot_avx() ->
    [
        [
            routine,
            "rt_pal_f64_dot_avx",
            [[pa, ptr], [pb, ptr], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [y0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y2, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y3, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [lim32, i64, ['and', m, -32]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim32],
                            ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 0], [vload, [vec, f64, 4], cb, 0], y0]],
                            ['set!', y1, [vfma, [vload, [vec, f64, 4], ca, 32], [vload, [vec, f64, 4], cb, 32], y1]],
                            ['set!', y2, [vfma, [vload, [vec, f64, 4], ca, 64], [vload, [vec, f64, 4], cb, 64], y2]],
                            ['set!', y3, [vfma, [vload, [vec, f64, 4], ca, 96], [vload, [vec, f64, 4], cb, 96], y3]],
                            ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 128], [vload, [vec, f64, 4], cb, 128], y0]],
                            ['set!', y1, [vfma, [vload, [vec, f64, 4], ca, 160], [vload, [vec, f64, 4], cb, 160], y1]],
                            ['set!', y2, [vfma, [vload, [vec, f64, 4], ca, 192], [vload, [vec, f64, 4], cb, 192], y2]],
                            ['set!', y3, [vfma, [vload, [vec, f64, 4], ca, 224], [vload, [vec, f64, 4], cb, 224], y3]],
                            ['set!', ca, ['ptr+', ca, 256]],
                            ['set!', cb, ['ptr+', cb, 256]],
                            ['set!', k, ['+', k, 32]]
                        ],
                        [
                            'if',
                            ['<', k, lim16],
                            [
                                progn,
                                ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 0], [vload, [vec, f64, 4], cb, 0], y0]],
                                ['set!', y1, [vfma, [vload, [vec, f64, 4], ca, 32], [vload, [vec, f64, 4], cb, 32], y1]],
                                ['set!', y2, [vfma, [vload, [vec, f64, 4], ca, 64], [vload, [vec, f64, 4], cb, 64], y2]],
                                ['set!', y3, [vfma, [vload, [vec, f64, 4], ca, 96], [vload, [vec, f64, 4], cb, 96], y3]],
                                ['set!', ca, ['ptr+', ca, 128]],
                                ['set!', cb, ['ptr+', cb, 128]],
                                ['set!', k, ['+', k, 16]]
                            ]
                        ],
                        ['set!', y0, [vadd, y0, y1]],
                        ['set!', y2, [vadd, y2, y3]],
                        ['set!', y0, [vadd, y0, y2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 0], [vload, [vec, f64, 4], cb, 0], y0]],
                            ['set!', ca, ['ptr+', ca, 32]],
                            ['set!', cb, ['ptr+', cb, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let*',
                            [
                                [hi, [vec, f64, 2], [vget, [vec, f64, 2], y0, 1]],
                                [lo, [vec, f64, 2], [vget, [vec, f64, 2], y0, 0]]
                            ],
                            [vzeroupper],
                            [
                                'let',
                                [[x, [vec, f64, 2], [vadd, lo, hi]]],
                                [
                                    'if',
                                    ['<=', ['+', k, 2], m],
                                    [
                                        progn,
                                        ['set!', x, [vadd, x, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                                        ['set!', ca, ['ptr+', ca, 16]],
                                        ['set!', cb, ['ptr+', cb, 16]],
                                        ['set!', k, ['+', k, 2]]
                                    ]
                                ],
                                ['set!', res, [fadd, [vget, f64, x, 0], [vget, f64, x, 1]]],
                                ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]]
                            ]
                        ],
                        [ret, res]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [a0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            ['set!', a0, [vfma, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0], a0]],
                            ['set!', b0, [vfma, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16], b0]],
                            ['set!', a1, [vfma, [vload, [vec, f64, 2], ca, 32], [vload, [vec, f64, 2], cb, 32], a1]],
                            ['set!', b1, [vfma, [vload, [vec, f64, 2], ca, 48], [vload, [vec, f64, 2], cb, 48], b1]],
                            ['set!', a2, [vfma, [vload, [vec, f64, 2], ca, 64], [vload, [vec, f64, 2], cb, 64], a2]],
                            ['set!', b2, [vfma, [vload, [vec, f64, 2], ca, 80], [vload, [vec, f64, 2], cb, 80], b2]],
                            ['set!', a3, [vfma, [vload, [vec, f64, 2], ca, 96], [vload, [vec, f64, 2], cb, 96], a3]],
                            ['set!', b3, [vfma, [vload, [vec, f64, 2], ca, 112], [vload, [vec, f64, 2], cb, 112], b3]],
                            ['set!', ca, ['ptr+', ca, 128]],
                            ['set!', cb, ['ptr+', cb, 128]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        ['set!', a0, [vadd, a0, a1]],
                        ['set!', b0, [vadd, b0, b1]],
                        ['set!', a2, [vadd, a2, a3]],
                        ['set!', b2, [vadd, b2, b3]],
                        ['set!', a0, [vadd, a0, a2]],
                        ['set!', b0, [vadd, b0, b2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', a0, [vfma, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0], a0]],
                            ['set!', b0, [vfma, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16], b0]],
                            ['set!', ca, ['ptr+', ca, 32]],
                            ['set!', cb, ['ptr+', cb, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let',
                            [[x, [vec, f64, 2], [vadd, a0, b0]]],
                            [
                                'if',
                                ['<=', ['+', k, 2], m],
                                [
                                    progn,
                                    ['set!', x, [vadd, x, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                                    ['set!', ca, ['ptr+', ca, 16]],
                                    ['set!', cb, ['ptr+', cb, 16]],
                                    ['set!', k, ['+', k, 2]]
                                ]
                            ],
                            ['set!', res, [fadd, [vget, f64, x, 0], [vget, f64, x, 1]]],
                            ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]]
                        ],
                        [ret, res]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[ca, ptr, pa], [cb, ptr, pb], [k, i64, 0], [res, f64, [f, 0.0]]],
                        [
                            while,
                            ['<', k, m],
                            ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]],
                            ['set!', ca, ['ptr+', ca, 8]],
                            ['set!', cb, ['ptr+', cb, 8]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ]
    ].

%% Supply the SSE and portable variants of the foreign f64 dot kernel.
% local
xa_air_rt_pal_ffi_dot_sse() ->
    [
        [
            routine,
            "rt_pal_f64_dot_sse",
            [[pa, ptr], [pb, ptr], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [x0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim8, i64, ['and', m, -8]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim8],
                            ['set!', x0, [vadd, x0, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                            ['set!', x1, [vadd, x1, [vmul, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16]]]],
                            ['set!', x2, [vadd, x2, [vmul, [vload, [vec, f64, 2], ca, 32], [vload, [vec, f64, 2], cb, 32]]]],
                            ['set!', x3, [vadd, x3, [vmul, [vload, [vec, f64, 2], ca, 48], [vload, [vec, f64, 2], cb, 48]]]],
                            ['set!', ca, ['ptr+', ca, 64]],
                            ['set!', cb, ['ptr+', cb, 64]],
                            ['set!', k, ['+', k, 8]]
                        ],
                        ['set!', x0, [vadd, x0, x1]],
                        ['set!', x2, [vadd, x2, x3]],
                        ['set!', x0, [vadd, x0, x2]],
                        [
                            while,
                            ['<=', ['+', k, 2], m],
                            ['set!', x0, [vadd, x0, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                            ['set!', ca, ['ptr+', ca, 16]],
                            ['set!', cb, ['ptr+', cb, 16]],
                            ['set!', k, ['+', k, 2]]
                        ],
                        ['set!', res, [fadd, [vget, f64, x0, 0], [vget, f64, x0, 1]]],
                        ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]],
                        [ret, res]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [a0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            ['set!', a0, [vfma, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0], a0]],
                            ['set!', b0, [vfma, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16], b0]],
                            ['set!', a1, [vfma, [vload, [vec, f64, 2], ca, 32], [vload, [vec, f64, 2], cb, 32], a1]],
                            ['set!', b1, [vfma, [vload, [vec, f64, 2], ca, 48], [vload, [vec, f64, 2], cb, 48], b1]],
                            ['set!', a2, [vfma, [vload, [vec, f64, 2], ca, 64], [vload, [vec, f64, 2], cb, 64], a2]],
                            ['set!', b2, [vfma, [vload, [vec, f64, 2], ca, 80], [vload, [vec, f64, 2], cb, 80], b2]],
                            ['set!', a3, [vfma, [vload, [vec, f64, 2], ca, 96], [vload, [vec, f64, 2], cb, 96], a3]],
                            ['set!', b3, [vfma, [vload, [vec, f64, 2], ca, 112], [vload, [vec, f64, 2], cb, 112], b3]],
                            ['set!', ca, ['ptr+', ca, 128]],
                            ['set!', cb, ['ptr+', cb, 128]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        ['set!', a0, [vadd, a0, a1]],
                        ['set!', b0, [vadd, b0, b1]],
                        ['set!', a2, [vadd, a2, a3]],
                        ['set!', b2, [vadd, b2, b3]],
                        ['set!', a0, [vadd, a0, a2]],
                        ['set!', b0, [vadd, b0, b2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', a0, [vfma, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0], a0]],
                            ['set!', b0, [vfma, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16], b0]],
                            ['set!', ca, ['ptr+', ca, 32]],
                            ['set!', cb, ['ptr+', cb, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let',
                            [[x, [vec, f64, 2], [vadd, a0, b0]]],
                            [
                                'if',
                                ['<=', ['+', k, 2], m],
                                [
                                    progn,
                                    ['set!', x, [vadd, x, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                                    ['set!', ca, ['ptr+', ca, 16]],
                                    ['set!', cb, ['ptr+', cb, 16]],
                                    ['set!', k, ['+', k, 2]]
                                ]
                            ],
                            ['set!', res, [fadd, [vget, f64, x, 0], [vget, f64, x, 1]]],
                            ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]]
                        ],
                        [ret, res]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[ca, ptr, pa], [cb, ptr, pb], [k, i64, 0], [res, f64, [f, 0.0]]],
                        [
                            while,
                            ['<', k, m],
                            ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]],
                            ['set!', ca, ['ptr+', ca, 8]],
                            ['set!', cb, ['ptr+', cb, 8]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ]
    ].

%% Single-pass AVX2+FMA3 (x86-64) / NEON (AArch64) fused dot(a,b) and norm2(b) kernel (m >= 4).
%% Loads b[i] once into vector registers and drives 4 independent FMA chains for dot and 4 for norm2.
%% Win64 allocates only xmm0..xmm5, too few for those eight live 256-bit accumulators, so it runs the 4-chain
%% rt_pal_f64_dot_avx twice (dot(a,b), then dot(b,b)): same lane split and summation order, bit-identical results.
% local
xa_air_rt_pal_ffi_dot_norm_avx() ->
    [
        [
            routine,
            "rt_pal_f64_dot_norm_avx",
            [[pa, ptr], [pb, ptr], [m, i64]],
            '->',
            [f64, f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64-pc-windows-msvc',
                    [
                        'let',
                        [
                            [dres, f64, [call, "rt_pal_f64_dot_avx", pa, pb, m]],
                            [nres, f64, [call, "rt_pal_f64_dot_avx", pb, pb, m]]
                        ],
                        [ret, dres, nres]
                    ]
                ],
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [d0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [d1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [d2, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [d3, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [n0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [n1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [n2, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [n3, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [dres, f64, [f, 0.0]],
                            [nres, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            [
                                'let',
                                [[vb0, [vec, f64, 4], [vload, [vec, f64, 4], cb, 0]]],
                                ['set!', d0, [vfma, [vload, [vec, f64, 4], ca, 0], vb0, d0]],
                                ['set!', n0, [vfma, vb0, vb0, n0]]
                            ],
                            [
                                'let',
                                [[vb1, [vec, f64, 4], [vload, [vec, f64, 4], cb, 32]]],
                                ['set!', d1, [vfma, [vload, [vec, f64, 4], ca, 32], vb1, d1]],
                                ['set!', n1, [vfma, vb1, vb1, n1]]
                            ],
                            [
                                'let',
                                [[vb2, [vec, f64, 4], [vload, [vec, f64, 4], cb, 64]]],
                                ['set!', d2, [vfma, [vload, [vec, f64, 4], ca, 64], vb2, d2]],
                                ['set!', n2, [vfma, vb2, vb2, n2]]
                            ],
                            [
                                'let',
                                [[vb3, [vec, f64, 4], [vload, [vec, f64, 4], cb, 96]]],
                                ['set!', d3, [vfma, [vload, [vec, f64, 4], ca, 96], vb3, d3]],
                                ['set!', n3, [vfma, vb3, vb3, n3]]
                            ],
                            ['set!', ca, ['ptr+', ca, 128]],
                            ['set!', cb, ['ptr+', cb, 128]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        ['set!', d0, [vadd, d0, d1]],
                        ['set!', d2, [vadd, d2, d3]],
                        ['set!', d0, [vadd, d0, d2]],
                        ['set!', n0, [vadd, n0, n1]],
                        ['set!', n2, [vadd, n2, n3]],
                        ['set!', n0, [vadd, n0, n2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            [
                                'let',
                                [[vb, [vec, f64, 4], [vload, [vec, f64, 4], cb, 0]]],
                                ['set!', d0, [vfma, [vload, [vec, f64, 4], ca, 0], vb, d0]],
                                ['set!', n0, [vfma, vb, vb, n0]]
                            ],
                            ['set!', ca, ['ptr+', ca, 32]],
                            ['set!', cb, ['ptr+', cb, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let*',
                            [
                                [dhi, [vec, f64, 2], [vget, [vec, f64, 2], d0, 1]],
                                [dlo, [vec, f64, 2], [vget, [vec, f64, 2], d0, 0]],
                                [nhi, [vec, f64, 2], [vget, [vec, f64, 2], n0, 1]],
                                [nlo, [vec, f64, 2], [vget, [vec, f64, 2], n0, 0]]
                            ],
                            [vzeroupper],
                            [
                                'let',
                                [[dx, [vec, f64, 2], [vadd, dlo, dhi]], [nx, [vec, f64, 2], [vadd, nlo, nhi]]],
                                [
                                    'if',
                                    ['<=', ['+', k, 2], m],
                                    [
                                        'let',
                                        [[vb, [vec, f64, 2], [vload, [vec, f64, 2], cb, 0]]],
                                        ['set!', dx, [vadd, dx, [vmul, [vload, [vec, f64, 2], ca, 0], vb]]],
                                        ['set!', nx, [vadd, nx, [vmul, vb, vb]]],
                                        ['set!', ca, ['ptr+', ca, 16]],
                                        ['set!', cb, ['ptr+', cb, 16]],
                                        ['set!', k, ['+', k, 2]]
                                    ]
                                ],
                                ['set!', dres, [fadd, [vget, f64, dx, 0], [vget, f64, dx, 1]]],
                                ['set!', nres, [fadd, [vget, f64, nx, 0], [vget, f64, nx, 1]]],
                                [
                                    'if',
                                    ['<', k, m],
                                    [
                                        'let',
                                        [[sb, f64, [load, f64, cb, 0]]],
                                        ['set!', dres, [fadd, dres, [fmul, [load, f64, ca, 0], sb]]],
                                        ['set!', nres, [fadd, nres, [fmul, sb, sb]]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, dres, nres]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [d0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [d1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [d2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [d3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim8, i64, ['and', m, -8]],
                            [dres, f64, [f, 0.0]],
                            [nres, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim8],
                            [
                                'let',
                                [[vb0, [vec, f64, 2], [vload, [vec, f64, 2], cb, 0]]],
                                ['set!', d0, [vfma, [vload, [vec, f64, 2], ca, 0], vb0, d0]],
                                ['set!', n0, [vfma, vb0, vb0, n0]]
                            ],
                            [
                                'let',
                                [[vb1, [vec, f64, 2], [vload, [vec, f64, 2], cb, 16]]],
                                ['set!', d1, [vfma, [vload, [vec, f64, 2], ca, 16], vb1, d1]],
                                ['set!', n1, [vfma, vb1, vb1, n1]]
                            ],
                            [
                                'let',
                                [[vb2, [vec, f64, 2], [vload, [vec, f64, 2], cb, 32]]],
                                ['set!', d2, [vfma, [vload, [vec, f64, 2], ca, 32], vb2, d2]],
                                ['set!', n2, [vfma, vb2, vb2, n2]]
                            ],
                            [
                                'let',
                                [[vb3, [vec, f64, 2], [vload, [vec, f64, 2], cb, 48]]],
                                ['set!', d3, [vfma, [vload, [vec, f64, 2], ca, 48], vb3, d3]],
                                ['set!', n3, [vfma, vb3, vb3, n3]]
                            ],
                            ['set!', ca, ['ptr+', ca, 64]],
                            ['set!', cb, ['ptr+', cb, 64]],
                            ['set!', k, ['+', k, 8]]
                        ],
                        ['set!', d0, [vadd, d0, d1]],
                        ['set!', d2, [vadd, d2, d3]],
                        ['set!', d0, [vadd, d0, d2]],
                        ['set!', n0, [vadd, n0, n1]],
                        ['set!', n2, [vadd, n2, n3]],
                        ['set!', n0, [vadd, n0, n2]],
                        [
                            while,
                            ['<=', ['+', k, 2], m],
                            [
                                'let',
                                [[vb, [vec, f64, 2], [vload, [vec, f64, 2], cb, 0]]],
                                ['set!', d0, [vfma, [vload, [vec, f64, 2], ca, 0], vb, d0]],
                                ['set!', n0, [vfma, vb, vb, n0]]
                            ],
                            ['set!', ca, ['ptr+', ca, 16]],
                            ['set!', cb, ['ptr+', cb, 16]],
                            ['set!', k, ['+', k, 2]]
                        ],
                        ['set!', dres, [fadd, [vget, f64, d0, 0], [vget, f64, d0, 1]]],
                        ['set!', nres, [fadd, [vget, f64, n0, 0], [vget, f64, n0, 1]]],
                        [
                            'if',
                            ['<', k, m],
                            [
                                'let',
                                [[sb, f64, [load, f64, cb, 0]]],
                                ['set!', dres, [fadd, dres, [fmul, [load, f64, ca, 0], sb]]],
                                ['set!', nres, [fadd, nres, [fmul, sb, sb]]]
                            ]
                        ],
                        [ret, dres, nres]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[ca, ptr, pa], [cb, ptr, pb], [k, i64, 0], [dres, f64, [f, 0.0]], [nres, f64, [f, 0.0]]],
                        [
                            while,
                            ['<', k, m],
                            [
                                'let',
                                [[sb, f64, [load, f64, cb, 0]]],
                                ['set!', dres, [fadd, dres, [fmul, [load, f64, ca, 0], sb]]],
                                ['set!', nres, [fadd, nres, [fmul, sb, sb]]]
                            ],
                            ['set!', ca, ['ptr+', ca, 8]],
                            ['set!', cb, ['ptr+', cb, 8]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, dres, nres]
                    ]
                ]
            ]
        ]
    ].

%% Supply the SSE and portable fused dot and norm kernel and its result boxing.
% local
xa_air_rt_pal_ffi_dot_norm_sse() ->
    [
        [
            routine,
            "rt_pal_f64_dot_norm_sse",
            [[pa, ptr], [pb, ptr], [m, i64]],
            '->',
            [f64, f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [d0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [d1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim4, i64, ['and', m, -4]],
                            [dres, f64, [f, 0.0]],
                            [nres, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim4],
                            [
                                'let',
                                [[vb0, [vec, f64, 2], [vload, [vec, f64, 2], cb, 0]]],
                                ['set!', d0, [vadd, d0, [vmul, [vload, [vec, f64, 2], ca, 0], vb0]]],
                                ['set!', n0, [vadd, n0, [vmul, vb0, vb0]]]
                            ],
                            [
                                'let',
                                [[vb1, [vec, f64, 2], [vload, [vec, f64, 2], cb, 16]]],
                                ['set!', d1, [vadd, d1, [vmul, [vload, [vec, f64, 2], ca, 16], vb1]]],
                                ['set!', n1, [vadd, n1, [vmul, vb1, vb1]]]
                            ],
                            ['set!', ca, ['ptr+', ca, 32]],
                            ['set!', cb, ['ptr+', cb, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        ['set!', d0, [vadd, d0, d1]],
                        ['set!', n0, [vadd, n0, n1]],
                        [
                            'if',
                            ['<=', ['+', k, 2], m],
                            [
                                'let',
                                [[vb, [vec, f64, 2], [vload, [vec, f64, 2], cb, 0]]],
                                ['set!', d0, [vadd, d0, [vmul, [vload, [vec, f64, 2], ca, 0], vb]]],
                                ['set!', n0, [vadd, n0, [vmul, vb, vb]]],
                                ['set!', ca, ['ptr+', ca, 16]],
                                ['set!', cb, ['ptr+', cb, 16]],
                                ['set!', k, ['+', k, 2]]
                            ]
                        ],
                        ['set!', dres, [fadd, [vget, f64, d0, 0], [vget, f64, d0, 1]]],
                        ['set!', nres, [fadd, [vget, f64, n0, 0], [vget, f64, n0, 1]]],
                        [
                            'if',
                            ['<', k, m],
                            [
                                'let',
                                [[sb, f64, [load, f64, cb, 0]]],
                                ['set!', dres, [fadd, dres, [fmul, [load, f64, ca, 0], sb]]],
                                ['set!', nres, [fadd, nres, [fmul, sb, sb]]]
                            ]
                        ],
                        [ret, dres, nres]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [d0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [d1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [d2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [d3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [n3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim8, i64, ['and', m, -8]],
                            [dres, f64, [f, 0.0]],
                            [nres, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim8],
                            [
                                'let',
                                [[vb0, [vec, f64, 2], [vload, [vec, f64, 2], cb, 0]]],
                                ['set!', d0, [vfma, [vload, [vec, f64, 2], ca, 0], vb0, d0]],
                                ['set!', n0, [vfma, vb0, vb0, n0]]
                            ],
                            [
                                'let',
                                [[vb1, [vec, f64, 2], [vload, [vec, f64, 2], cb, 16]]],
                                ['set!', d1, [vfma, [vload, [vec, f64, 2], ca, 16], vb1, d1]],
                                ['set!', n1, [vfma, vb1, vb1, n1]]
                            ],
                            [
                                'let',
                                [[vb2, [vec, f64, 2], [vload, [vec, f64, 2], cb, 32]]],
                                ['set!', d2, [vfma, [vload, [vec, f64, 2], ca, 32], vb2, d2]],
                                ['set!', n2, [vfma, vb2, vb2, n2]]
                            ],
                            [
                                'let',
                                [[vb3, [vec, f64, 2], [vload, [vec, f64, 2], cb, 48]]],
                                ['set!', d3, [vfma, [vload, [vec, f64, 2], ca, 48], vb3, d3]],
                                ['set!', n3, [vfma, vb3, vb3, n3]]
                            ],
                            ['set!', ca, ['ptr+', ca, 64]],
                            ['set!', cb, ['ptr+', cb, 64]],
                            ['set!', k, ['+', k, 8]]
                        ],
                        ['set!', d0, [vadd, d0, d1]],
                        ['set!', d2, [vadd, d2, d3]],
                        ['set!', d0, [vadd, d0, d2]],
                        ['set!', n0, [vadd, n0, n1]],
                        ['set!', n2, [vadd, n2, n3]],
                        ['set!', n0, [vadd, n0, n2]],
                        [
                            while,
                            ['<=', ['+', k, 2], m],
                            [
                                'let',
                                [[vb, [vec, f64, 2], [vload, [vec, f64, 2], cb, 0]]],
                                ['set!', d0, [vfma, [vload, [vec, f64, 2], ca, 0], vb, d0]],
                                ['set!', n0, [vfma, vb, vb, n0]]
                            ],
                            ['set!', ca, ['ptr+', ca, 16]],
                            ['set!', cb, ['ptr+', cb, 16]],
                            ['set!', k, ['+', k, 2]]
                        ],
                        ['set!', dres, [fadd, [vget, f64, d0, 0], [vget, f64, d0, 1]]],
                        ['set!', nres, [fadd, [vget, f64, n0, 0], [vget, f64, n0, 1]]],
                        [
                            'if',
                            ['<', k, m],
                            [
                                'let',
                                [[sb, f64, [load, f64, cb, 0]]],
                                ['set!', dres, [fadd, dres, [fmul, [load, f64, ca, 0], sb]]],
                                ['set!', nres, [fadd, nres, [fmul, sb, sb]]]
                            ]
                        ],
                        [ret, dres, nres]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[ca, ptr, pa], [cb, ptr, pb], [k, i64, 0], [dres, f64, [f, 0.0]], [nres, f64, [f, 0.0]]],
                        [
                            while,
                            ['<', k, m],
                            [
                                'let',
                                [[sb, f64, [load, f64, cb, 0]]],
                                ['set!', dres, [fadd, dres, [fmul, [load, f64, ca, 0], sb]]],
                                ['set!', nres, [fadd, nres, [fmul, sb, sb]]]
                            ],
                            ['set!', ca, ['ptr+', ca, 8]],
                            ['set!', cb, ['ptr+', cb, 8]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, dres, nres]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_f64_box2",
            [[x, f64], [y, f64]],
            '->',
            [val, val],
            [attrs, noguard],
            [
                'let*',
                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 32]]],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, 4312],
                            [store, f64, pp, 8, x],
                            [store, i64, pp, 16, 4312],
                            [store, f64, pp, 24, y],
                            [ret, ['i64->val', ['or', cur, 5]], ['i64->val', ['or', ['+', cur, 16], 5]]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [xb, i64, ['f64->bits', x]],
                            [yb, i64, ['f64->bits', y]],
                            [p, i64, [call, "rt_alloc", 32]],
                            [pp, ptr, ['i64->ptr', p]]
                        ],
                        [store, i64, pp, 0, 4312],
                        [store, i64, pp, 8, xb],
                        [store, i64, pp, 16, 4312],
                        [store, i64, pp, 24, yb],
                        [ret, ['i64->val', ['or', p, 5]], ['i64->val', ['or', ['+', p, 16], 5]]]
                    ]
                ]
            ]
        ]
    ].

%% Expose pointer-based dot operations and foreign buffer allocation.
% local
xa_air_rt_pal_ffi_dot_and_allocation() ->
    [
        [
            routine,
            "rt_ffi_f64_dot_ptr_u",
            [[ap, val], [bp, val], [nv, val]],
            '->',
            [f64],
            [attrs, noguard],
            ['if', ['!=', ['tc-load', sandbox], 0], ['call-void', "rt_w1s_chk_cap", 512]],
            [
                'let',
                [[wa, i64, ['val->i64', ap]], [wb, i64, ['val->i64', bp]], [wn, i64, ['val->i64', nv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wa, ['or', wb, wn]], 7], 0], ['>=', ['or', wa, wb], 0]],
                    [
                        'let',
                        [[n, i64, [sar, wn, 3]]],
                        [
                            'if',
                            ['or', ['<', n, 0], ['u>', n, 268435456]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [f, 0.0]]]
                        ],
                        ['if', ['==', n, 0], [ret, [f, 0.0]]],
                        [
                            'let',
                            [[a, i64, [sar, wa, 3]], [b, i64, [sar, wb, 3]]],
                            [
                                'if',
                                ['or', ['==', a, 0], ['==', b, 0]],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [f, 0.0]]]
                            ],
                            [
                                'if',
                                ['and', ['>=', n, 4], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                                [tailcall, "rt_pal_f64_dot_avx", ['i64->ptr', a], ['i64->ptr', b], n],
                                [tailcall, "rt_pal_f64_dot_sse", ['i64->ptr', a], ['i64->ptr', b], n]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [a, i64, [call, "rt_ffi_val_to_u64", ap]],
                    [b, i64, [call, "rt_ffi_val_to_u64", bp]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [f, 0.0]]]
                ],
                ['if', ['==', n, 0], [ret, [f, 0.0]]],
                [
                    'if',
                    ['or', ['==', a, 0], ['==', b, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [f, 0.0]]]
                ],
                [call, "rt_ffi_ptr_add_raw", a, [shl, n, 3]],
                [call, "rt_ffi_ptr_add_raw", b, [shl, n, 3]],
                [
                    'if',
                    ['and', ['>=', n, 4], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                    [tailcall, "rt_pal_f64_dot_avx", ['i64->ptr', a], ['i64->ptr', b], n],
                    [tailcall, "rt_pal_f64_dot_sse", ['i64->ptr', a], ['i64->ptr', b], n]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_f64_dot_ptr",
            [[ap, val], [bp, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_f64_box", [call, "rt_ffi_f64_dot_ptr_u", ap, bp, nv]]
        ],
        [
            routine,
            "rt_ffi_f64_dot_norm_ptr",
            [[ap, val], [bp, val], [nv, val]],
            '->',
            [val, val],
            [attrs, noguard],
            ['if', ['!=', ['tc-load', sandbox], 0], ['call-void', "rt_w1s_chk_cap", 512]],
            [
                'let',
                [[wa, i64, ['val->i64', ap]], [wb, i64, ['val->i64', bp]], [wn, i64, ['val->i64', nv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wa, ['or', wb, wn]], 7], 0], ['>=', ['or', wa, wb], 0]],
                    [
                        'let',
                        [[n, i64, [sar, wn, 3]]],
                        [
                            'if',
                            ['or', ['<', n, 0], ['u>', n, 268435456]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil], [nil]]]
                        ],
                        ['if', ['==', n, 0], [tailcall, "rt_pal_f64_box2", [f, 0.0], [f, 0.0]]],
                        [
                            'let',
                            [[a, i64, [sar, wa, 3]], [b, i64, [sar, wb, 3]]],
                            [
                                'if',
                                ['or', ['==', a, 0], ['==', b, 0]],
                                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil], [nil]]]
                            ],
                            [
                                'if',
                                ['and', ['>=', n, 4], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                                [
                                    'let-mv',
                                    [[d, f64], [n2, f64]],
                                    [call, "rt_pal_f64_dot_norm_avx", ['i64->ptr', a], ['i64->ptr', b], n],
                                    [tailcall, "rt_pal_f64_box2", d, n2]
                                ],
                                [
                                    'let-mv',
                                    [[d, f64], [n2, f64]],
                                    [call, "rt_pal_f64_dot_norm_sse", ['i64->ptr', a], ['i64->ptr', b], n],
                                    [tailcall, "rt_pal_f64_box2", d, n2]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [a, i64, [call, "rt_ffi_val_to_u64", ap]],
                    [b, i64, [call, "rt_ffi_val_to_u64", bp]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil], [nil]]]
                ],
                ['if', ['==', n, 0], [tailcall, "rt_pal_f64_box2", [f, 0.0], [f, 0.0]]],
                [
                    'if',
                    ['or', ['==', a, 0], ['==', b, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil], [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", a, [shl, n, 3]],
                [call, "rt_ffi_ptr_add_raw", b, [shl, n, 3]],
                [
                    'if',
                    ['and', ['>=', n, 4], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                    [
                        'let-mv',
                        [[d, f64], [n2, f64]],
                        [call, "rt_pal_f64_dot_norm_avx", ['i64->ptr', a], ['i64->ptr', b], n],
                        [tailcall, "rt_pal_f64_box2", d, n2]
                    ],
                    [
                        'let-mv',
                        [[d, f64], [n2, f64]],
                        [call, "rt_pal_f64_dot_norm_sse", ['i64->ptr', a], ['i64->ptr', b], n],
                        [tailcall, "rt_pal_f64_box2", d, n2]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_alloc_buf",
            [[nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['or', ['<=', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [[sz, i64, ['and', ['+', n, 4095], -4096]], [m, i64, [call, "rt_pal_mmap_anon", sz]]],
                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                    [tailcall, "rt_ffi_u64_to_val", m]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_free_buf",
            [[pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<=', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[sz, i64, ['and', ['+', n, 4095], -4096]]],
                    [call, "rt_ffi_ptr_add_raw", p, sz],
                    [call, "rt_pal_munmap", p, sz],
                    [ret, [nil]]
                ]
            ]
        ]
    ].

%% Read and write file descriptors directly into foreign memory.
% local
xa_air_rt_pal_ffi_fd_buffers() ->
    [
        [
            routine,
            "rt_b_sys_fd_read_ptr",
            [[fdv, val], [pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [
                    [fd, i64, [call, "rt_ffi_val_to_i64", fdv]],
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['or', ['<', fd, 0], ['>', fd, 2147483647]], [tailcall, "rt_ffi_i64_to_val", -9]],
                ['if', ['==', n, 0], [tailcall, "rt_ffi_i64_to_val", 0]],
                [call, "rt_ffi_ptr_add_raw", p, n],
                [
                    'let',
                    [[r, i64, -4]],
                    [while, ['==', r, -4], ['set!', r, [call, "rt_pal_read", fd, p, n]]],
                    [tailcall, "rt_ffi_i64_to_val", r]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_fd_read_exact_ptr",
            [[fdv, val], [pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [
                    [fd, i64, [call, "rt_ffi_val_to_i64", fdv]],
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['or', ['<', fd, 0], ['>', fd, 2147483647]], [tailcall, "rt_ffi_i64_to_val", -9]],
                ['if', ['==', n, 0], [tailcall, "rt_ffi_i64_to_val", 0]],
                [call, "rt_ffi_ptr_add_raw", p, n],
                [
                    'let',
                    [[got, i64, 0]],
                    [
                        while,
                        ['<', got, n],
                        [
                            'let',
                            [[r, i64, [call, "rt_pal_read", fd, ['+', p, got], ['-', n, got]]]],
                            ['if', ['==', r, -4], [continue]],
                            ['if', ['<', r, 0], [tailcall, "rt_ffi_i64_to_val", r]],
                            [
                                'if',
                                ['==', r, 0],
                                ['if', ['==', got, 0], [tailcall, "rt_ffi_i64_to_val", 0], [tailcall, "rt_ffi_i64_to_val", -1]]
                            ],
                            ['set!', got, ['+', got, r]]
                        ]
                    ],
                    [tailcall, "rt_ffi_i64_to_val", got]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_fd_write_ptr",
            [[fdv, val], [pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [
                    [fd, i64, [call, "rt_ffi_val_to_i64", fdv]],
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['or', ['<', fd, 0], ['>', fd, 2147483647]], [tailcall, "rt_ffi_i64_to_val", -9]],
                ['if', ['==', n, 0], [tailcall, "rt_ffi_i64_to_val", 0]],
                [call, "rt_ffi_ptr_add_raw", p, n],
                [
                    'let',
                    [[sent, i64, 0]],
                    [
                        while,
                        ['<', sent, n],
                        [
                            'let',
                            [[w, i64, [call, "rt_pal_write", fd, ['+', p, sent], ['-', n, sent]]]],
                            ['if', ['==', w, -4], [continue]],
                            ['if', ['<', w, 0], [tailcall, "rt_ffi_i64_to_val", w]],
                            ['if', ['==', w, 0], [tailcall, "rt_ffi_i64_to_val", -5]],
                            ['set!', sent, ['+', sent, w]]
                        ]
                    ],
                    [tailcall, "rt_ffi_i64_to_val", sent]
                ]
            ]
        ]
    ].

%% GC-rooted single-instance FFI state cell (rt_ffi_state_root in rt_static_roots_start..end).
% local
xa_air_rt_pal_ffi_state() ->
    [
        [
            routine,
            "rt_ffi_state_get",
            nil,
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'if',
                ['!=', ['tc-load', 'non-main'], 0],
                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_state_thread"]], [ret, [nil]]]
            ],
            [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_ffi_state_root"]], 0]]
        ],
        [
            routine,
            "rt_ffi_state_set",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'if',
                ['!=', ['tc-load', 'non-main'], 0],
                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_state_thread"]], [ret, [nil]]]
            ],
            [
                'let',
                [[depth, i64, ['tc-load', 'arena-depth']]],
                [
                    'if',
                    ['>', depth, 0],
                    [
                        'let',
                        [[arr, i64, ['+', ['tc-load', base], 63424]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, depth],
                            [
                                'let',
                                [[ent, i64, ['+', arr, [shl, i, 5]]]],
                                [store, i64, ['i64->ptr', ent], 16, ['or', [load, i64, ['i64->ptr', ent], 16], 1]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ]
            ],
            [store, val, ['i64->ptr', ['sym-addr', "rt_ffi_state_root"]], 0, v],
            [ret, v]
        ]
    ].

%% Return FFI value marshaling, cleanup unwind, error buffer, and foreign-memory builtins (§3.2). Every builtin that
%% reads, writes, copies, allocates or frees foreign memory (and the raw-pointer sys-fd-*-ptr ones) starts with the
%% Tier-1 gate (sandbox == 2 tail-calls rt_ffi_sb_cap_val): a host closure handed to a sandbox reaches these entries
%% past every static check. So do the c-str marshalers (rt_ffi_val_to_cstr_buf, rt_ffi_cstr_to_val), behind the gate
%% air-lower emits ahead of every extern-c call and ffi-callback address. ffi-ptr-add, ffi-null-ptr, ffi-ptr-null?
%% and the scalar marshalers only compute, compare or convert integers and floats.
xa_air_rt_pal_ffi_routines() ->
    _Th1 = xa_air_rt_pal_ffi_fd_buffers(),
    _Th2 = xa_append_fast(xa_air_rt_pal_ffi_state(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_pal_ffi_dot_and_allocation(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_sse(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_avx(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_pal_ffi_dot_sse(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_pal_ffi_dot_avx(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_pal_ffi_i64_vectors(), _Th7),
    _Th9 = xa_append_fast(xa_air_rt_pal_ffi_f64_vectors(), _Th8),
    _Th10 = xa_append_fast(xa_air_rt_pal_ffi_byte_memory(), _Th9),
    _Th11 = xa_append_fast(xa_air_rt_pal_ffi_secret_memory(), _Th10),
    _Th12 = xa_append_fast(xa_air_rt_pal_ffi_i32_and_fx_scalars(), _Th11),
    _Th13 = xa_append_fast(xa_air_rt_pal_ffi_wide_scalars(), _Th12),
    _Th14 = xa_append_fast(xa_air_rt_pal_ffi_bytes_and_strings(), _Th13),
    _Th15 = xa_append_fast(xa_air_rt_pal_ffi_errors_and_pointers(), _Th14),
    _Th16 = xa_append_fast(xa_air_rt_pal_ffi_strings_and_cleanup(), _Th15),
    xa_append_fast(xa_air_rt_pal_ffi_scalars(), _Th16).

%% Scan the remaining JSON string with bounded word loads, then copy only after validation.
% local
xa_air_rt_pal_ffi_json_long() ->
    [
        [
            routine,
            "rt_ffi_scan_copy_json_str_long",
            [[d, i64], [room, i64], [s, i64], [start, i64], ['end', i64], [j, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[sp, ptr, ['i64->ptr', s]]],
                [
                    impl,
                    [
                        'x86-64',
                        [
                            'if',
                            ['<=', ['+', j, 16], 'end'],
                            [
                                'let',
                                [
                                    [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                    [q, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                    [b, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]]
                                ],
                                [
                                    while,
                                    ['<=', ['+', j, 16], 'end'],
                                    [
                                        'let*',
                                        [
                                            [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, j]],
                                            [hit, i64, [vmask, [vor, [vgt, v32, w], [vor, [veq, w, q], [veq, w, b]]]]]
                                        ],
                                        ['if', ['!=', hit, 0], [progn, ['set!', j, ['+', j, [ctz, hit]]], [break]]],
                                        ['set!', j, ['+', j, 16]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        portable,
                        [
                            while,
                            ['<=', ['+', j, 8], 'end'],
                            [
                                'let*',
                                [
                                    [w, i64, [load, i64, sp, j]],
                                    [q, i64, ['xor', w, 2459565876494606882]],
                                    [b, i64, ['xor', w, 6655295901103053916]],
                                    [low, i64, ['or', w, ['-', w, 2314885530818453536]]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'or',
                                            low,
                                            [
                                                'or',
                                                ['and', ['-', q, 72340172838076673], ['xor', q, -1]],
                                                ['and', ['-', b, 72340172838076673], ['xor', b, -1]]
                                            ]
                                        ]
                                    ],
                                    [hit, i64, ['and', m, -9187201950435737472]]
                                ],
                                ['if', ['!=', hit, 0], [progn, ['set!', j, ['+', j, [shr, [ctz, hit], 3]]], [break]]],
                                ['set!', j, ['+', j, 8]]
                            ]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', j, 'end'],
                    [
                        'let',
                        [[b, i64, [zext, i64, [load, i8, sp, j]]]],
                        ['if', ['or', ['<', b, 32], ['>=', b, 128], ['==', b, 34], ['==', b, 92]], [break]]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                ['if', ['==', j, 'end'], [ret, ['fix-word', -16]]],
                ['if', ['!=', [zext, i64, [load, i8, sp, j]], 34], [ret, ['fix-word', -8]]],
                [
                    'let',
                    [[n, i64, ['-', j, start]]],
                    ['if', ['>', n, room], [ret, ['fix-word', -32]]],
                    [tailcall, "rt_ffi_json_copy_span", d, ['+', s, start], n, ['+', j, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_json_copy_span",
            [[d, i64], [s, i64], [n, i64], [next, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['or', ['==', n, 0], ['==', d, s]], [ret, ['fix-word', [shl, next, 3]]]],
            [
                'let',
                [[dp, ptr, ['i64->ptr', d]], [sp, ptr, ['i64->ptr', s]]],
                [
                    'if',
                    ['or', ['u<=', ['+', s, n], d], ['u<=', ['+', d, n], s]],
                    [memcpy, dp, sp, n],
                    [
                        'if',
                        ['u>', d, s],
                        [
                            progn,
                            [while, ['>=', n, 8], ['set!', n, ['-', n, 8]], [store, i64, dp, n, [load, i64, sp, n]]],
                            [while, ['>', n, 0], ['set!', n, ['-', n, 1]], [store, i8, dp, n, [load, i8, sp, n]]]
                        ],
                        [
                            'let',
                            [[i, i64, 0]],
                            [while, ['<=', ['+', i, 8], n], [store, i64, dp, i, [load, i64, sp, i]], ['set!', i, ['+', i, 8]]],
                            [while, ['<', i, n], [store, i8, dp, i, [load, i8, sp, i]], ['set!', i, ['+', i, 1]]]
                        ]
                    ]
                ]
            ],
            [ret, ['fix-word', [shl, next, 3]]]
        ]
    ].

%% Emit the gated JSON scan-copy entry and its cold checked BigInt path.
% local
xa_air_rt_pal_ffi_json_entry() ->
    [
        [
            routine,
            "rt_ffi_scan_copy_json_str",
            [[dpv, val], [dov, val], [dcv, val], [spv, val], [sov, val], [sev, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [wd, i64, ['val->i64', dpv]],
                    [wo, i64, ['val->i64', dov]],
                    [wc, i64, ['val->i64', dcv]],
                    [ws, i64, ['val->i64', spv]],
                    [wl, i64, ['val->i64', sov]],
                    [we, i64, ['val->i64', sev]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', ['or', wd, wo], wc], ['or', ['or', ws, wl], we]], 7], 0],
                        ['<', ['or', ['or', ['-', wd, 8], wd], ['or', ['-', ws, 8], ws]], 0],
                        ['u>', wo, wc],
                        ['u>=', ['or', wc, we], 2147483648],
                        ['u>', wl, we]
                    ],
                    [tailcall, "rt_ffi_scan_copy_json_str_slow", dpv, dov, dcv, spv, sov, sev]
                ],
                ['if', ['==', wl, we], [ret, ['fix-word', -16]]],
                [
                    'let*',
                    [[s_cur, i64, [shr, ['+', ws, wl], 3]], [sp, ptr, ['i64->ptr', s_cur]]],
                    ['if', ['!=', [zext, i64, [load, i8, sp, 0]], 34], [ret, ['fix-word', -16]]],
                    [
                        'let',
                        [[d, i64, [shr, ['+', wd, wo], 3]], [room, i64, [shr, ['-', wc, wo], 3]]],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'if',
                                    ['>=', ['-', we, wl], 136],
                                    [
                                        'let*',
                                        [
                                            [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, 1]],
                                            [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                            [q, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                            [b, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]],
                                            [hit, i64, [vmask, [vor, [vgt, v32, w], [vor, [veq, w, q], [veq, w, b]]]]]
                                        ],
                                        [
                                            'if',
                                            ['==', hit, 0],
                                            [
                                                'let',
                                                [[s, i64, [shr, ws, 3]], [start, i64, ['+', [shr, wl, 3], 1]]],
                                                [tailcall, "rt_ffi_scan_copy_json_str_long", d, room, s, start, [shr, we, 3], ['+', start, 16]]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[n, i64, [ctz, hit]]],
                                            ['if', ['!=', [zext, i64, [load, i8, sp, ['+', n, 1]]], 34], [ret, ['fix-word', -8]]],
                                            ['if', ['u>', n, room], [ret, ['fix-word', -32]]],
                                            [
                                                'if',
                                                ['>', n, 0],
                                                [
                                                    'let',
                                                    [[dp, ptr, ['i64->ptr', d]], [p, ptr, ['ptr+', sp, 1]]],
                                                    [
                                                        'if',
                                                        ['==', n, 1],
                                                        [store, i8, dp, 0, [load, i8, p, 0]],
                                                        [
                                                            'if',
                                                            ['<', n, 4],
                                                            [
                                                                'let',
                                                                [[a, i16, [load, i16, p, 0]], [z, i16, [load, i16, p, ['-', n, 2]]]],
                                                                [store, i16, dp, 0, a],
                                                                [store, i16, dp, ['-', n, 2], z]
                                                            ],
                                                            [
                                                                'if',
                                                                ['<', n, 8],
                                                                [
                                                                    'let',
                                                                    [[a, i32, [load, i32, p, 0]], [z, i32, [load, i32, p, ['-', n, 4]]]],
                                                                    [store, i32, dp, 0, a],
                                                                    [store, i32, dp, ['-', n, 4], z]
                                                                ],
                                                                [
                                                                    'let',
                                                                    [[a, i64, [load, i64, p, 0]], [z, i64, [load, i64, p, ['-', n, 8]]]],
                                                                    [store, i64, dp, 0, a],
                                                                    [store, i64, dp, ['-', n, 8], z]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [ret, ['fix-word', ['+', wl, [shl, ['+', n, 2], 3]]]]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[s, i64, [shr, ws, 3]], [start, i64, ['+', [shr, wl, 3], 1]]],
                                    [tailcall, "rt_ffi_scan_copy_json_str_long", d, room, s, start, [shr, we, 3], start]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let',
                                    [[s, i64, [shr, ws, 3]], [start, i64, ['+', [shr, wl, 3], 1]]],
                                    [tailcall, "rt_ffi_scan_copy_json_str_long", d, room, s, start, [shr, we, 3], start]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_scan_copy_json_str_slow",
            [[dpv, val], [dov, val], [dcv, val], [spv, val], [sov, val], [sev, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [d, i64, [call, "rt_ffi_val_to_u64", dpv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", dov]],
                    [cap, i64, [call, "rt_ffi_val_to_i64", dcv]],
                    [s, i64, [call, "rt_ffi_val_to_u64", spv]],
                    [lo, i64, [call, "rt_ffi_val_to_i64", sov]],
                    ['end', i64, [call, "rt_ffi_val_to_i64", sev]]
                ],
                [
                    'if',
                    ['or', ['==', d, 0], ['==', s, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['u>', off, cap], ['u>', cap, 268435456], ['u>', lo, 'end'], ['u>', 'end', 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", d, cap],
                [call, "rt_ffi_ptr_add_raw", s, 'end'],
                [
                    'if',
                    ['or', ['==', lo, 'end'], ['!=', [zext, i64, [load, i8, ['i64->ptr', s], lo]], 34]],
                    [ret, ['fix-word', -16]]
                ],
                [
                    tailcall,
                    "rt_ffi_scan_copy_json_str_long",
                    ['+', d, off],
                    ['-', cap, off],
                    s,
                    ['+', lo, 1],
                    'end',
                    ['+', lo, 1]
                ]
            ]
        ]
    ].

%% Share the unchecked decimal loop after both fast and cold paths have validated the spans.
% local
xa_air_rt_pal_ffi_parse_i64_body() ->
    [
        ['if', ['==', pos, 'end'], [ret, ['fix-word', -16]]],
        [
            'let*',
            [
                [sp, ptr, ['i64->ptr', s]],
                [b, i64, [zext, i64, [load, i8, sp, pos]]],
                [neg, i64, 0],
                [acc, i64, 0]
            ],
            [
                'if',
                ['==', b, 45],
                [
                    progn,
                    ['set!', neg, 1],
                    ['set!', pos, ['+', pos, 1]],
                    ['if', ['==', pos, 'end'], [ret, ['fix-word', -16]]],
                    ['set!', b, [zext, i64, [load, i8, sp, pos]]]
                ]
            ],
            ['set!', b, ['-', b, 48]],
            ['if', ['u>', b, 9], [ret, ['fix-word', -16]]],
            [
                while,
                ['u<=', b, 9],
                ['set!', acc, ['+', ['*', acc, 10], b]],
                ['set!', pos, ['+', pos, 1]],
                ['if', ['==', pos, 'end'], [break]],
                ['set!', b, ['-', [zext, i64, [load, i8, sp, pos]], 48]]
            ],
            ['if', ['!=', neg, 0], ['set!', acc, ['-', 0, acc]]],
            [store, i64, ['i64->ptr', out], 0, acc],
            [ret, ['fix-word', [shl, pos, 3]]]
        ]
    ].

%% Emit the gated decimal parser with no calls on the fixnum path and checked pointer math otherwise.
% local
xa_air_rt_pal_ffi_parse_i64_routines() ->
    [
        xa_append_fast(
            [
                routine,
                "rt_ffi_parse_i64_to",
                [[sv, val], [pv, val], [ev, val], [ov, val], [ofv, val]],
                '->',
                [val],
                [attrs, noguard],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]]
            ],
            [
                xa_append_fast(
                    [
                        'let*',
                        [
                            [ws, i64, ['val->i64', sv]],
                            [wp, i64, ['val->i64', pv]],
                            [we, i64, ['val->i64', ev]],
                            [wo, i64, ['val->i64', ov]],
                            [wf, i64, ['val->i64', ofv]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['and', ['or', ['or', ws, wp], ['or', we, ['or', wo, wf]]], 7], 0],
                                ['<', ['or', ['or', ['-', ws, 8], ws], ['or', ['-', wo, 8], wo]], 0],
                                ['u>', wp, we],
                                ['u>', we, 2147483648],
                                ['<=', wf, ['-', 0, wo]]
                            ],
                            [tailcall, "rt_ffi_parse_i64_to_slow", sv, pv, ev, ov, ofv]
                        ]
                    ],
                    [
                        xa_append_fast(
                            [
                                'let*',
                                [
                                    [s, i64, [shr, ws, 3]],
                                    [pos, i64, [shr, wp, 3]],
                                    ['end', i64, [shr, we, 3]],
                                    [out, i64, ['+', [shr, wo, 3], [sar, wf, 3]]]
                                ]
                            ],
                            xa_air_rt_pal_ffi_parse_i64_body()
                        )
                    ]
                )
            ]
        ),
        xa_append_fast(
            [
                routine,
                "rt_ffi_parse_i64_to_slow",
                [[sv, val], [pv, val], [ev, val], [ov, val], [ofv, val]],
                '->',
                [val],
                [attrs, noguard]
            ],
            [
                xa_append_fast(
                    [
                        'let*',
                        [
                            [s, i64, [call, "rt_ffi_val_to_u64", sv]],
                            [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                            ['end', i64, [call, "rt_ffi_val_to_i64", ev]],
                            [base, i64, [call, "rt_ffi_val_to_u64", ov]],
                            [off, i64, [call, "rt_ffi_val_to_i64", ofv]]
                        ],
                        [
                            'if',
                            ['or', ['==', s, 0], ['==', base, 0]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['or', ['u>', pos, 'end'], ['u>', 'end', 268435456]],
                            [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                        ],
                        [call, "rt_ffi_ptr_add_raw", s, 'end']
                    ],
                    [
                        xa_append_fast(
                            ['let', [[out, i64, [call, "rt_ffi_ptr_add_raw", base, off]]], [call, "rt_ffi_ptr_add_raw", out, 8]],
                            xa_air_rt_pal_ffi_parse_i64_body()
                        )
                    ]
                )
            ]
        )
    ].

%% Shared JSON float parser kernel reached via `tailcall` from both the fast and cold entrypoints.
%% Validates `[-]DIGITS[.DIGITS][(e|E)[+|-]DIGITS]`, accumulates up to 18 significant digits into
%% an unboxed i64 mantissa, scales by 10^|e10| computed inline via IEEE-754 square-and-multiply with
%% saturating short-circuit to +/-Inf or +/-0.0, and stores raw 8 bytes at `out`. Returns `(fix-word -16)`
%% (user-visible `-2`) on any syntax error without writing to `out`, else `(fix-word (shl pos 3))`.
%% Kept in an out-of-line helper so the fast/slow entrypoints compile 100% frameless.
% local
xa_air_rt_pal_ffi_parse_f64_core_body() ->
    [
        ['if', ['==', pos, 'end'], [ret, ['fix-word', -16]]],
        [
            'let*',
            [
                [sp, ptr, ['i64->ptr', s]],
                [b, i64, [zext, i64, [load, i8, sp, pos]]],
                [neg, i64, 0],
                [m, i64, 0],
                [ndig, i64, 0],
                [e10, i64, 0]
            ],
            [
                'if',
                ['==', b, 45],
                [
                    progn,
                    ['set!', neg, 1],
                    ['set!', pos, ['+', pos, 1]],
                    ['if', ['==', pos, 'end'], [ret, ['fix-word', -16]]],
                    ['set!', b, [zext, i64, [load, i8, sp, pos]]]
                ]
            ],
            ['if', ['u>', ['-', b, 48], 9], [ret, ['fix-word', -16]]],
            [
                while,
                ['<', pos, 'end'],
                [
                    'let',
                    [[d, i64, ['-', [zext, i64, [load, i8, sp, pos]], 48]]],
                    ['if', ['u>', d, 9], [break]],
                    [
                        'if',
                        ['<', ndig, 18],
                        [
                            'if',
                            ['or', ['!=', m, 0], ['!=', d, 0]],
                            [progn, ['set!', m, ['+', ['*', m, 10], d]], ['set!', ndig, ['+', ndig, 1]]]
                        ],
                        ['set!', e10, ['+', e10, 1]]
                    ],
                    ['set!', pos, ['+', pos, 1]]
                ]
            ],
            [
                'if',
                ['<', pos, 'end'],
                [
                    'if',
                    ['==', [zext, i64, [load, i8, sp, pos]], 46],
                    [
                        progn,
                        ['set!', pos, ['+', pos, 1]],
                        [
                            'let',
                            [[frac_start, i64, pos]],
                            [
                                while,
                                ['<', pos, 'end'],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, sp, pos]], 48]]],
                                    ['if', ['u>', d, 9], [break]],
                                    [
                                        'if',
                                        ['<', ndig, 18],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['or', ['!=', m, 0], ['!=', d, 0]],
                                                [progn, ['set!', m, ['+', ['*', m, 10], d]], ['set!', ndig, ['+', ndig, 1]]]
                                            ],
                                            ['set!', e10, ['-', e10, 1]]
                                        ]
                                    ],
                                    ['set!', pos, ['+', pos, 1]]
                                ]
                            ],
                            ['if', ['==', pos, frac_start], [ret, ['fix-word', -16]]]
                        ]
                    ]
                ]
            ],
            [
                'if',
                ['<', pos, 'end'],
                [
                    'let',
                    [[ec, i64, [zext, i64, [load, i8, sp, pos]]]],
                    [
                        'if',
                        ['or', ['==', ec, 101], ['==', ec, 69]],
                        [
                            'let',
                            [[es, i64, 0], [ev, i64, 0], [esaw, i64, 0]],
                            ['set!', pos, ['+', pos, 1]],
                            ['if', ['==', pos, 'end'], [ret, ['fix-word', -16]]],
                            [
                                'let',
                                [[eb, i64, [zext, i64, [load, i8, sp, pos]]]],
                                [
                                    'if',
                                    ['==', eb, 45],
                                    [progn, ['set!', es, 1], ['set!', pos, ['+', pos, 1]]],
                                    ['if', ['==', eb, 43], ['set!', pos, ['+', pos, 1]]]
                                ]
                            ],
                            ['if', ['==', pos, 'end'], [ret, ['fix-word', -16]]],
                            [
                                while,
                                ['<', pos, 'end'],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, sp, pos]], 48]]],
                                    ['if', ['u>', d, 9], [break]],
                                    ['set!', esaw, 1],
                                    ['if', ['<=', ev, 1000000000], ['set!', ev, ['+', ['*', ev, 10], d]]],
                                    ['set!', pos, ['+', pos, 1]]
                                ]
                            ],
                            ['if', ['==', esaw, 0], [ret, ['fix-word', -16]]],
                            ['if', ['!=', es, 0], ['set!', ev, ['-', 0, ev]]],
                            ['set!', e10, ['+', e10, ev]]
                        ]
                    ]
                ]
            ],
            [
                'if',
                ['==', m, 0],
                [
                    progn,
                    [store, f64, ['i64->ptr', out], 0, ['bits->f64', ['if', ['!=', neg, 0], -9223372036854775808, 0]]],
                    [ret, ['fix-word', [shl, pos, 3]]]
                ]
            ],
            [
                'let',
                [[val, f64, ['i64->f64', m]]],
                [
                    'if',
                    ['>', e10, 309],
                    [
                        progn,
                        [
                            store,
                            f64,
                            ['i64->ptr', out],
                            0,
                            ['bits->f64', ['if', ['!=', neg, 0], -4503599627370496, 9218868437227405312]]
                        ],
                        [ret, ['fix-word', [shl, pos, 3]]]
                    ]
                ],
                [
                    'if',
                    ['<', e10, -342],
                    [
                        progn,
                        [store, f64, ['i64->ptr', out], 0, ['bits->f64', ['if', ['!=', neg, 0], -9223372036854775808, 0]]],
                        [ret, ['fix-word', [shl, pos, 3]]]
                    ]
                ],
                [
                    'if',
                    ['!=', e10, 0],
                    [
                        'let',
                        [
                            [ae, i64, ['if', ['<', e10, 0], ['-', 0, e10], e10]],
                            [pow, f64, ['bits->f64', 4607182418800017408]]
                        ],
                        [
                            'if',
                            ['<', e10, 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['>=', ae, 256],
                                    [
                                        progn,
                                        ['set!', val, [fdiv, val, ['bits->f64', 8436737289693151036]]],
                                        ['set!', ae, ['-', ae, 256]]
                                    ]
                                ],
                                ['if', ['!=', ['and', ae, 1], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4621819117588971520]]]],
                                ['if', ['!=', ['and', ae, 2], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4636737291354636288]]]],
                                ['if', ['!=', ['and', ae, 4], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4666723172467343360]]]],
                                ['if', ['!=', ['and', ae, 8], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4726483295884279808]]]],
                                ['if', ['!=', ['and', ae, 16], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4846369599423283200]]]],
                                ['if', ['!=', ['and', ae, 32], 0], ['set!', pow, [fmul, pow, ['bits->f64', 5085611494797045271]]]],
                                ['if', ['!=', ['and', ae, 64], 0], ['set!', pow, [fmul, pow, ['bits->f64', 5564284217833028085]]]],
                                ['if', ['!=', ['and', ae, 128], 0], ['set!', pow, [fmul, pow, ['bits->f64', 6521906365687930162]]]],
                                ['set!', val, [fdiv, val, pow]]
                            ],
                            [
                                'let',
                                [[big256, i64, ['if', ['>', ae, 256], 1, 0]]],
                                ['if', ['!=', big256, 0], ['set!', ae, ['-', ae, 256]]],
                                ['if', ['!=', ['and', ae, 1], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4621819117588971520]]]],
                                ['if', ['!=', ['and', ae, 2], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4636737291354636288]]]],
                                ['if', ['!=', ['and', ae, 4], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4666723172467343360]]]],
                                ['if', ['!=', ['and', ae, 8], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4726483295884279808]]]],
                                ['if', ['!=', ['and', ae, 16], 0], ['set!', pow, [fmul, pow, ['bits->f64', 4846369599423283200]]]],
                                ['if', ['!=', ['and', ae, 32], 0], ['set!', pow, [fmul, pow, ['bits->f64', 5085611494797045271]]]],
                                ['if', ['!=', ['and', ae, 64], 0], ['set!', pow, [fmul, pow, ['bits->f64', 5564284217833028085]]]],
                                ['if', ['!=', ['and', ae, 128], 0], ['set!', pow, [fmul, pow, ['bits->f64', 6521906365687930162]]]],
                                ['if', ['!=', ['and', ae, 256], 0], ['set!', pow, [fmul, pow, ['bits->f64', 8436737289693151036]]]],
                                ['set!', val, [fmul, val, pow]],
                                ['if', ['!=', big256, 0], ['set!', val, [fmul, val, ['bits->f64', 8436737289693151036]]]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', neg, 0],
                    ['set!', val, ['bits->f64', ['xor', ['f64->bits', val], -9223372036854775808]]]
                ],
                [store, f64, ['i64->ptr', out], 0, val],
                [ret, ['fix-word', [shl, pos, 3]]]
            ]
        ]
    ].

%% Emit the gated f64 decimal parser: a frameless common-case inline fast path (1..15 digits,
%% optional fraction, no exponent, 1-load `rt_d_pow10_16` scaling), a cold slow path, and the
%% full-range out-of-line parse kernel (`rt_ffi_parse_f64_core`).
% local
xa_air_rt_pal_ffi_parse_f64_routines() ->
    [
        [
            routine,
            "rt_ffi_parse_f64_to",
            [[sv, val], [pv, val], [ev, val], [ov, val], [ofv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wp, i64, ['val->i64', pv]],
                    [we, i64, ['val->i64', ev]],
                    [wo, i64, ['val->i64', ov]],
                    [wf, i64, ['val->i64', ofv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', ws, wp], ['or', we, ['or', wo, wf]]], 7], 0],
                        ['<', ['or', ['or', ['-', ws, 8], ws], ['or', ['-', wo, 8], wo]], 0],
                        ['u>', wp, we],
                        ['u>', we, 2147483648],
                        ['<=', wf, ['-', 0, wo]]
                    ],
                    [tailcall, "rt_ffi_parse_f64_to_slow", sv, pv, ev, ov, ofv]
                ],
                [
                    'let*',
                    [
                        [s, i64, [shr, ws, 3]],
                        [pos0, i64, [shr, wp, 3]],
                        ['end', i64, [shr, we, 3]],
                        [out, i64, ['+', [shr, wo, 3], [sar, wf, 3]]]
                    ],
                    ['if', ['==', pos0, 'end'], [ret, ['fix-word', -16]]],
                    [
                        'let',
                        [[cur, i64, pos0], [m, i64, 0], [nf, i64, 0]],
                        [
                            'let',
                            [[b, i64, [zext, i64, [load, i8, ['i64->ptr', s], cur]]]],
                            [
                                'if',
                                ['==', b, 45],
                                [
                                    progn,
                                    ['set!', nf, 1],
                                    ['set!', cur, ['+', cur, 1]],
                                    ['if', ['==', cur, 'end'], [ret, ['fix-word', -16]]],
                                    ['set!', b, [zext, i64, [load, i8, ['i64->ptr', s], cur]]]
                                ]
                            ],
                            ['if', ['u>', ['-', b, 48], 9], [ret, ['fix-word', -16]]]
                        ],
                        [
                            while,
                            ['<', cur, 'end'],
                            [
                                'let',
                                [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', s], cur]], 48]]],
                                ['if', ['u>', d, 9], [break]],
                                ['set!', m, ['+', ['*', m, 10], d]],
                                ['if', ['>=', m, 1000000000000000], [tailcall, "rt_ffi_parse_f64_core", s, pos0, 'end', out]],
                                ['set!', cur, ['+', cur, 1]]
                            ]
                        ],
                        [
                            'if',
                            ['<', cur, 'end'],
                            [
                                'if',
                                ['==', [zext, i64, [load, i8, ['i64->ptr', s], cur]], 46],
                                [
                                    progn,
                                    ['set!', cur, ['+', cur, 1]],
                                    [
                                        while,
                                        ['<', cur, 'end'],
                                        [
                                            'let',
                                            [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', s], cur]], 48]]],
                                            ['if', ['u>', d, 9], [break]],
                                            ['set!', m, ['+', ['*', m, 10], d]],
                                            ['set!', nf, ['+', nf, 2]],
                                            [
                                                'if',
                                                ['or', ['>=', m, 1000000000000000], ['>=', nf, 32]],
                                                [tailcall, "rt_ffi_parse_f64_core", s, pos0, 'end', out]
                                            ],
                                            ['set!', cur, ['+', cur, 1]]
                                        ]
                                    ],
                                    ['if', ['<', nf, 2], [ret, ['fix-word', -16]]]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<', cur, 'end'],
                            [
                                'let',
                                [[ec, i64, [zext, i64, [load, i8, ['i64->ptr', s], cur]]]],
                                [
                                    'if',
                                    ['or', ['==', ec, 101], ['==', ec, 69]],
                                    [tailcall, "rt_ffi_parse_f64_core", s, pos0, 'end', out]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[val, f64, ['i64->f64', m]], [fdig, i64, [shr, nf, 1]]],
                            [
                                'if',
                                ['!=', fdig, 0],
                                [
                                    'set!',
                                    val,
                                    [
                                        fdiv,
                                        val,
                                        [load, f64, ['i64->ptr', ['+', ['val->i64', [data, "rt_d_pow10_16"]], [shl, fdig, 3]]], 0]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', ['and', nf, 1], 0],
                                ['set!', val, ['bits->f64', ['xor', ['f64->bits', val], -9223372036854775808]]]
                            ],
                            [store, f64, ['i64->ptr', out], 0, val],
                            [ret, ['fix-word', [shl, cur, 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_parse_f64_to_slow",
            [[sv, val], [pv, val], [ev, val], [ov, val], [ofv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [s, i64, [call, "rt_ffi_val_to_u64", sv]],
                    [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                    ['end', i64, [call, "rt_ffi_val_to_i64", ev]],
                    [base, i64, [call, "rt_ffi_val_to_u64", ov]],
                    [off, i64, [call, "rt_ffi_val_to_i64", ofv]]
                ],
                [
                    'if',
                    ['or', ['==', s, 0], ['==', base, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['u>', pos, 'end'], ['u>', 'end', 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", s, 'end'],
                [
                    'let',
                    [[out, i64, [call, "rt_ffi_ptr_add_raw", base, off]]],
                    [call, "rt_ffi_ptr_add_raw", out, 8],
                    [tailcall, "rt_ffi_parse_f64_core", s, pos, 'end', out]
                ]
            ]
        ],
        xa_append_fast(
            [
                routine,
                "rt_ffi_parse_f64_core",
                [[s, i64], [pos, i64], ['end', i64], [out, i64]],
                '->',
                [val],
                [attrs, noguard]
            ],
            xa_air_rt_pal_ffi_parse_f64_core_body()
        )
    ].

%% Cold slow paths for the zero-copy FFI scan, span-eq, copy-at, and memcpy entrypoints.
%% Kept out-of-line so the hot entrypoints contain zero calls and compile 100% frameless.
% local
xa_air_rt_pal_ffi_scan_slow_routines() ->
    [
        [
            routine,
            "rt_ffi_scan_slow",
            [[pv, val], [sv, val], [ev, val], [mode, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [lo, i64, [call, "rt_ffi_val_to_i64", sv]],
                    [hi, i64, [call, "rt_ffi_val_to_i64", ev]]
                ],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['or', ['<', lo, 0], ['<', hi, lo]], ['u>', hi, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['>', hi, 0], [call, "rt_ffi_ptr_add_raw", p, hi]],
                [
                    'if',
                    ['==', mode, 0],
                    [tailcall, "rt_w1d_json_special", p, lo, hi],
                    [tailcall, "rt_w1d_skip_ws_rest", p, lo, hi]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_span_eq_slow",
            [[pv, val], [offv, val], [litv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wl, i64, ['val->i64', litv]]],
                ['if', ['!=', ['and', wl, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [n, i64, [load, i64, ['i64->ptr', ['-', wl, 2]], 8]],
                        [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                        [off, i64, [call, "rt_ffi_val_to_i64", offv]]
                    ],
                    [
                        'if',
                        ['==', p, 0],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['or', ['<', off, 0], ['u>', n, 268435456]],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]],
                        ['if', ['>', n, 0], [call, "rt_ffi_ptr_add_raw", addr, n]],
                        [tailcall, "rt_w1d_eq_bytes_val", addr, n, ['+', ['-', ['val->i64', litv], 2], 16], n]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_copy_at_slow",
            [[dpv, val], [dov, val], [spv, val], [sov, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [dp, i64, [call, "rt_ffi_val_to_u64", dpv]],
                    [doff, i64, [call, "rt_ffi_val_to_i64", dov]],
                    [sp, i64, [call, "rt_ffi_val_to_u64", spv]],
                    [soff, i64, [call, "rt_ffi_val_to_i64", sov]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['or', ['==', dp, 0], ['==', sp, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[d, i64, [call, "rt_ffi_ptr_add_raw", dp, doff]], [s, i64, [call, "rt_ffi_ptr_add_raw", sp, soff]]],
                    [
                        'if',
                        ['or', ['==', d, 0], ['==', s, 0]],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                    ],
                    ['if', ['>', n, 0], [progn, [call, "rt_ffi_ptr_add_raw", d, n], [call, "rt_ffi_ptr_add_raw", s, n]]],
                    [tailcall, "rt_ffi_memcpy_raw", d, s, n]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_memcpy_slow",
            [[dstv, val], [srcv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [d, i64, [call, "rt_ffi_val_to_u64", dstv]],
                    [s, i64, [call, "rt_ffi_val_to_u64", srcv]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['or', ['==', d, 0], ['==', s, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['>', n, 0], [progn, [call, "rt_ffi_ptr_add_raw", d, n], [call, "rt_ffi_ptr_add_raw", s, n]]],
                [tailcall, "rt_ffi_memcpy_raw", d, s, n]
            ]
        ]
    ].

%% Zero-copy FFI scan, span-eq & short-span memcpy routines (tier-1 sandbox=2 gated, bounds/wrap checked).
%% Frameless foreign-buffer byte-equality comparison (`ffi-memeq p1 o1 p2 o2 n`) delegating to SIMD `rt_w1d_eq_bytes_val`.
% local
xa_air_rt_pal_ffi_memeq_routines() ->
    [
        [
            routine,
            "rt_ffi_memeq_slow",
            [[p1v, val], [o1v, val], [p2v, val], [o2v, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [p1, i64, [call, "rt_ffi_val_to_u64", p1v]],
                    [o1, i64, [call, "rt_ffi_val_to_i64", o1v]],
                    [p2, i64, [call, "rt_ffi_val_to_u64", p2v]],
                    [o2, i64, [call, "rt_ffi_val_to_i64", o2v]],
                    [n, i64, [call, "rt_ffi_val_to_i64", nv]]
                ],
                [
                    'if',
                    ['or', ['==', p1, 0], ['==', p2, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 0], ['u>', n, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [[a1, i64, [call, "rt_ffi_ptr_add_raw", p1, o1]], [a2, i64, [call, "rt_ffi_ptr_add_raw", p2, o2]]],
                    [
                        'if',
                        ['or', ['==', a1, 0], ['==', a2, 0]],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['>', n, 0],
                        [progn, [call, "rt_ffi_ptr_add_raw", a1, n], [call, "rt_ffi_ptr_add_raw", a2, n]]
                    ],
                    ['if', ['==', n, 0], [ret, ['$alien:sym:true']]],
                    [tailcall, "rt_w1d_eq_bytes_val", a1, n, a2, n]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_memeq",
            [[p1v, val], [o1v, val], [p2v, val], [o2v, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [wp1, i64, ['val->i64', p1v]],
                    [wo1, i64, ['val->i64', o1v]],
                    [wp2, i64, ['val->i64', p2v]],
                    [wo2, i64, ['val->i64', o2v]],
                    [wn, i64, ['val->i64', nv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', wp1, wo1], ['or', wp2, ['or', wo2, wn]]], 7], 0],
                        ['<=', wp1, 0],
                        ['<=', wp2, 0],
                        ['<=', wo1, ['-', 0, wp1]],
                        ['<=', wo2, ['-', 0, wp2]],
                        ['u>', wn, 2147483648]
                    ],
                    [tailcall, "rt_ffi_memeq_slow", p1v, o1v, p2v, o2v, nv]
                ],
                [
                    'let',
                    [
                        [n, i64, [shr, wn, 3]],
                        [a1, i64, ['+', [shr, wp1, 3], [sar, wo1, 3]]],
                        [a2, i64, ['+', [shr, wp2, 3], [sar, wo2, 3]]]
                    ],
                    ['if', ['==', n, 0], [ret, ['$alien:sym:true']]],
                    [
                        'if',
                        ['==', n, 4],
                        [
                            ret,
                            [
                                'if',
                                ['==', [zext, i64, [load, i32, ['i64->ptr', a1], 0]], [zext, i64, [load, i32, ['i64->ptr', a2], 0]]],
                                ['$alien:sym:true'],
                                [nil]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['u<=', n, 8],
                        [
                            progn,
                            [
                                'if',
                                ['u>=', n, 4],
                                [
                                    ret,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', [zext, i64, [load, i32, ['i64->ptr', a1], 0]], [zext, i64, [load, i32, ['i64->ptr', a2], 0]]],
                                            [
                                                '==',
                                                [zext, i64, [load, i32, ['i64->ptr', a1], ['-', n, 4]]],
                                                [zext, i64, [load, i32, ['i64->ptr', a2], ['-', n, 4]]]
                                            ]
                                        ],
                                        ['$alien:sym:true'],
                                        [nil]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['u>=', n, 2],
                                [
                                    ret,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', [zext, i64, [load, i16, ['i64->ptr', a1], 0]], [zext, i64, [load, i16, ['i64->ptr', a2], 0]]],
                                            [
                                                '==',
                                                [zext, i64, [load, i16, ['i64->ptr', a1], ['-', n, 2]]],
                                                [zext, i64, [load, i16, ['i64->ptr', a2], ['-', n, 2]]]
                                            ]
                                        ],
                                        ['$alien:sym:true'],
                                        [nil]
                                    ]
                                ]
                            ],
                            [
                                ret,
                                [
                                    'if',
                                    ['==', [zext, i64, [load, i8, ['i64->ptr', a1], 0]], [zext, i64, [load, i8, ['i64->ptr', a2], 0]]],
                                    ['$alien:sym:true'],
                                    [nil]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['u<=', n, 32],
                        [
                            'let',
                            [[p1, ptr, ['i64->ptr', a1]], [p2, ptr, ['i64->ptr', a2]]],
                            [
                                'if',
                                ['u<=', n, 16],
                                [
                                    ret,
                                    [
                                        'if',
                                        [
                                            '==',
                                            [
                                                'or',
                                                ['xor', [load, i64, p1, 0], [load, i64, p2, 0]],
                                                ['xor', [load, i64, p1, ['-', n, 8]], [load, i64, p2, ['-', n, 8]]]
                                            ],
                                            0
                                        ],
                                        ['$alien:sym:true'],
                                        [nil]
                                    ]
                                ],
                                [
                                    ret,
                                    [
                                        'if',
                                        [
                                            '==',
                                            [
                                                'or',
                                                [
                                                    'or',
                                                    ['xor', [load, i64, p1, 0], [load, i64, p2, 0]],
                                                    ['xor', [load, i64, p1, 8], [load, i64, p2, 8]]
                                                ],
                                                [
                                                    'or',
                                                    ['xor', [load, i64, p1, ['-', n, 16]], [load, i64, p2, ['-', n, 16]]],
                                                    ['xor', [load, i64, p1, ['-', n, 8]], [load, i64, p2, ['-', n, 8]]]
                                                ]
                                            ],
                                            0
                                        ],
                                        ['$alien:sym:true'],
                                        [nil]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [tailcall, "rt_w1d_eq_bytes_val", a1, n, a2, n]
                ]
            ]
        ]
    ].

%% Portable stubs for the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaves on non-x86-64-SysV targets.
xa_air_rt_pal_ffi_bmi2_nonx64_stubs() ->
    [
        [routine, "rt_ffi_bmi2_probe", [[dummy, i64]], '->', [i64], [attrs, noguard], [ret, 2]],
        [
            routine,
            "rt_ffi_leb128_dec_bmi2",
            [[s, i64], [pos, i64], ['end', i64], [dst, i64], [mc, i64]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['fix-word', -8]]
        ],
        [
            routine,
            "rt_ffi_leb128_enc_bmi2",
            [[src, i64], [mc, i64], [out, i64], [pos, i64], [cap, i64]],
            '->',
            [val],
            [attrs, noguard],
            [ret, ['fix-word', -8]]
        ]
    ].

%% Frameless LEB128 and ZigZag varint decoders writing full 64-bit words directly to foreign memory. Every
%% `(data "rt_d_ffi_bmi2_flags")` site lowers to its own 8-byte cell, so only the `_core` routines read the BMI2 flag
%% (each probes once and keeps its own copy); the builtins tail-call them instead of testing a cell nothing writes.
% local
xa_air_rt_pal_ffi_leb128_read_routines() ->
    [
        [
            routine,
            "rt_ffi_read_leb128_core",
            [[s, i64], [pos, i64], ['end', i64], [out, i64], [zz, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [fp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ffi_bmi2_flags"]]]],
                            [bf, i64, [load, i64, fp, 0]]
                        ],
                        [
                            'if',
                            ['==', bf, 0],
                            [progn, ['set!', bf, [call, "rt_ffi_bmi2_probe", 0]], [store, i64, fp, 0, bf]]
                        ],
                        [
                            'if',
                            ['==', bf, 1],
                            [tailcall, "rt_ffi_leb128_dec_bmi2", s, pos, 'end', out, ['if', ['==', zz, 0], -1, -2]]
                        ]
                    ]
                ],
                [portable, [progn]]
            ],
            ['if', ['>=', pos, 'end'], [ret, ['fix-word', -8]]],
            [
                'let',
                [[b0, i64, [zext, i64, [load, i8, ['i64->ptr', s], pos]]]],
                [
                    'if',
                    ['<', b0, 128],
                    [
                        'let',
                        [[v0, i64, ['if', ['==', zz, 0], b0, ['xor', [shr, b0, 1], ['-', 0, ['and', b0, 1]]]]]],
                        [store, i64, ['i64->ptr', out], 0, v0],
                        [ret, ['fix-word', [shl, ['+', pos, 1], 3]]]
                    ]
                ],
                [
                    'let',
                    [[acc, i64, ['and', b0, 127]], [p, i64, ['+', pos, 1]], [sh, i64, 7]],
                    [
                        'if',
                        ['>=', ['-', 'end', pos], 10],
                        [
                            'let',
                            [[w, i64, [shr, [load, i64, ['i64->ptr', s], pos], 8]]],
                            [
                                while,
                                ['<', sh, 56],
                                [
                                    'let',
                                    [[b, i64, ['and', w, 255]]],
                                    ['set!', p, ['+', p, 1]],
                                    ['set!', acc, ['or', acc, [shl, ['and', b, 127], sh]]],
                                    [
                                        'if',
                                        ['<', b, 128],
                                        [
                                            progn,
                                            ['if', ['!=', zz, 0], ['set!', acc, ['xor', [shr, acc, 1], ['-', 0, ['and', acc, 1]]]]],
                                            [store, i64, ['i64->ptr', out], 0, acc],
                                            [ret, ['fix-word', [shl, p, 3]]]
                                        ]
                                    ],
                                    ['set!', w, [shr, w, 8]],
                                    ['set!', sh, ['+', sh, 7]]
                                ]
                            ]
                        ]
                    ],
                    [
                        while,
                        ['<', sh, 63],
                        ['if', ['>=', p, 'end'], [ret, ['fix-word', -8]]],
                        [
                            'let',
                            [[b, i64, [zext, i64, [load, i8, ['i64->ptr', s], p]]]],
                            ['set!', p, ['+', p, 1]],
                            ['set!', acc, ['or', acc, [shl, ['and', b, 127], sh]]],
                            [
                                'if',
                                ['==', ['and', b, 128], 0],
                                [
                                    progn,
                                    ['if', ['!=', zz, 0], ['set!', acc, ['xor', [shr, acc, 1], ['-', 0, ['and', acc, 1]]]]],
                                    [store, i64, ['i64->ptr', out], 0, acc],
                                    [ret, ['fix-word', [shl, p, 3]]]
                                ]
                            ],
                            ['set!', sh, ['+', sh, 7]]
                        ]
                    ],
                    ['if', ['>=', p, 'end'], [ret, ['fix-word', -8]]],
                    [
                        'let',
                        [[b9, i64, [zext, i64, [load, i8, ['i64->ptr', s], p]]]],
                        ['if', ['u>', b9, 1], [ret, ['fix-word', -8]]],
                        ['set!', acc, ['or', acc, [shl, b9, 63]]],
                        ['set!', p, ['+', p, 1]],
                        ['if', ['!=', zz, 0], ['set!', acc, ['xor', [shr, acc, 1], ['-', 0, ['and', acc, 1]]]]],
                        [store, i64, ['i64->ptr', out], 0, acc],
                        [ret, ['fix-word', [shl, p, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_leb128_slow",
            [[sv, val], [pv, val], [ev, val], [ov, val], [ofv, val], [zz, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [s, i64, [call, "rt_ffi_val_to_u64", sv]],
                    [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                    ['end', i64, [call, "rt_ffi_val_to_i64", ev]],
                    [base, i64, [call, "rt_ffi_val_to_u64", ov]],
                    [off, i64, [call, "rt_ffi_val_to_i64", ofv]]
                ],
                [
                    'if',
                    ['or', ['==', s, 0], ['==', base, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', pos, 0], ['u>', pos, 'end'], ['u>', 'end', 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", s, 'end'],
                [
                    'let',
                    [[out, i64, [call, "rt_ffi_ptr_add_raw", base, off]]],
                    [
                        'if',
                        ['==', out, 0],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                    ],
                    [call, "rt_ffi_ptr_add_raw", out, 8],
                    [tailcall, "rt_ffi_read_leb128_core", s, pos, 'end', out, zz]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_leb128_to",
            [[sv, val], [pv, val], [ev, val], [ov, val], [ofv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wp, i64, ['val->i64', pv]],
                    [we, i64, ['val->i64', ev]],
                    [wo, i64, ['val->i64', ov]],
                    [wf, i64, ['val->i64', ofv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', ws, wp], ['or', we, ['or', wo, wf]]], 7], 0],
                        ['<=', ws, 0],
                        ['<=', wo, 0],
                        ['<=', wf, ['-', 0, wo]],
                        ['u>', wp, we],
                        ['u>', we, 2147483648]
                    ],
                    [tailcall, "rt_ffi_read_leb128_slow", sv, pv, ev, ov, ofv, 0]
                ],
                [
                    tailcall,
                    "rt_ffi_read_leb128_core",
                    [shr, ws, 3],
                    [shr, wp, 3],
                    [shr, we, 3],
                    ['+', [shr, wo, 3], [sar, wf, 3]],
                    0
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_zigzag_to",
            [[sv, val], [pv, val], [ev, val], [ov, val], [ofv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wp, i64, ['val->i64', pv]],
                    [we, i64, ['val->i64', ev]],
                    [wo, i64, ['val->i64', ov]],
                    [wf, i64, ['val->i64', ofv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', ws, wp], ['or', we, ['or', wo, wf]]], 7], 0],
                        ['<=', ws, 0],
                        ['<=', wo, 0],
                        ['<=', wf, ['-', 0, wo]],
                        ['u>', wp, we],
                        ['u>', we, 2147483648]
                    ],
                    [tailcall, "rt_ffi_read_leb128_slow", sv, pv, ev, ov, ofv, 1]
                ],
                [
                    tailcall,
                    "rt_ffi_read_leb128_core",
                    [shr, ws, 3],
                    [shr, wp, 3],
                    [shr, we, 3],
                    ['+', [shr, wo, 3], [sar, wf, 3]],
                    1
                ]
            ]
        ]
    ].

%% Frameless LEB128 and ZigZag varint encoders writing directly to foreign buffers (atomic on buffer full).
% local
xa_air_rt_pal_ffi_leb128_write_routines() ->
    [
        [
            routine,
            "rt_ffi_write_leb128_core",
            [[out, i64], [pos, i64], [cap, i64], [u, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [fp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ffi_bmi2_flags"]]]],
                            [bf, i64, [load, i64, fp, 0]]
                        ],
                        [
                            'if',
                            ['==', bf, 0],
                            [progn, ['set!', bf, [call, "rt_ffi_bmi2_probe", 0]], [store, i64, fp, 0, bf]]
                        ],
                        ['if', ['==', bf, 1], [tailcall, "rt_ffi_leb128_enc_bmi2", u, -1, out, pos, cap]]
                    ]
                ],
                [portable, [progn]]
            ],
            ['if', ['>=', pos, cap], [ret, ['fix-word', -8]]],
            [
                'if',
                ['u<', u, 128],
                [
                    progn,
                    [store, i8, ['i64->ptr', out], pos, [trunc, i8, u]],
                    [ret, ['fix-word', [shl, ['+', pos, 1], 3]]]
                ]
            ],
            [
                'if',
                ['>=', ['-', cap, pos], 10],
                [
                    'let',
                    [[p, i64, pos], [v, i64, u]],
                    [
                        while,
                        ['u>=', v, 128],
                        [store, i8, ['i64->ptr', out], p, [trunc, i8, ['or', ['and', v, 127], 128]]],
                        ['set!', p, ['+', p, 1]],
                        ['set!', v, [shr, v, 7]]
                    ],
                    [store, i8, ['i64->ptr', out], p, [trunc, i8, v]],
                    [ret, ['fix-word', [shl, ['+', p, 1], 3]]]
                ]
            ],
            [
                'let',
                [[true, i64, u], [need, i64, 1]],
                [while, ['u>=', true, 128], ['set!', true, [shr, true, 7]], ['set!', need, ['+', need, 1]]],
                ['if', ['>', ['+', pos, need], cap], [ret, ['fix-word', -8]]],
                [
                    'let',
                    [[p, i64, pos], [v, i64, u]],
                    [
                        while,
                        ['u>=', v, 128],
                        [store, i8, ['i64->ptr', out], p, [trunc, i8, ['or', ['and', v, 127], 128]]],
                        ['set!', p, ['+', p, 1]],
                        ['set!', v, [shr, v, 7]]
                    ],
                    [store, i8, ['i64->ptr', out], p, [trunc, i8, v]],
                    [ret, ['fix-word', [shl, ['+', p, 1], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_leb128_slow",
            [[ov, val], [pv, val], [cv, val], [vv, val], [zz, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [out, i64, [call, "rt_ffi_val_to_u64", ov]],
                    [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                    [cap, i64, [call, "rt_ffi_val_to_i64", cv]]
                ],
                [
                    'if',
                    ['==', out, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', pos, 0], ['u>', pos, cap], ['u>', cap, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", out, cap],
                [
                    'if',
                    ['==', zz, 0],
                    [
                        'let',
                        [[u, i64, [call, "rt_ffi_val_to_u64", vv]]],
                        [tailcall, "rt_ffi_write_leb128_core", out, pos, cap, u]
                    ],
                    [
                        'let',
                        [[v, i64, [call, "rt_ffi_val_to_i64", vv]]],
                        [tailcall, "rt_ffi_write_leb128_core", out, pos, cap, ['xor', [shl, v, 1], [sar, v, 63]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_leb128",
            [[ov, val], [pv, val], [cv, val], [vv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [wo, i64, ['val->i64', ov]],
                    [wp, i64, ['val->i64', pv]],
                    [wc, i64, ['val->i64', cv]],
                    [wv, i64, ['val->i64', vv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', wo, wp], ['or', wc, wv]], 7], 0],
                        ['<=', wo, 0],
                        ['<', wv, 0],
                        ['u>', wp, wc],
                        ['u>', wc, 2147483648]
                    ],
                    [tailcall, "rt_ffi_write_leb128_slow", ov, pv, cv, vv, 0]
                ],
                [tailcall, "rt_ffi_write_leb128_core", [shr, wo, 3], [shr, wp, 3], [shr, wc, 3], [shr, wv, 3]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_zigzag",
            [[ov, val], [pv, val], [cv, val], [vv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [wo, i64, ['val->i64', ov]],
                    [wp, i64, ['val->i64', pv]],
                    [wc, i64, ['val->i64', cv]],
                    [wv, i64, ['val->i64', vv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', wo, wp], ['or', wc, wv]], 7], 0],
                        ['<=', wo, 0],
                        ['u>', wp, wc],
                        ['u>', wc, 2147483648]
                    ],
                    [tailcall, "rt_ffi_write_leb128_slow", ov, pv, cv, vv, 1]
                ],
                [
                    'let',
                    [[v, i64, [sar, wv, 3]]],
                    [
                        tailcall,
                        "rt_ffi_write_leb128_core",
                        [shr, wo, 3],
                        [shr, wp, 3],
                        [shr, wc, 3],
                        ['xor', [shl, v, 1], [sar, v, 63]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_zigzag_from_slow",
            [[sv, val], [sfv, val], [ov, val], [pv, val], [cv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [s, i64, [call, "rt_ffi_val_to_u64", sv]],
                    [sf, i64, [call, "rt_ffi_val_to_i64", sfv]],
                    [out, i64, [call, "rt_ffi_val_to_u64", ov]],
                    [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                    [cap, i64, [call, "rt_ffi_val_to_i64", cv]]
                ],
                [
                    'if',
                    ['or', ['==', s, 0], ['==', out, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', pos, 0], ['u>', pos, cap], ['u>', cap, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", out, cap],
                [
                    'let',
                    [[saddr, i64, [call, "rt_ffi_ptr_add_raw", s, sf]]],
                    [
                        'if',
                        ['==', saddr, 0],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                    ],
                    [call, "rt_ffi_ptr_add_raw", saddr, 8],
                    [
                        'let',
                        [[v, i64, [load, i64, ['i64->ptr', saddr], 0]]],
                        [tailcall, "rt_ffi_write_leb128_core", out, pos, cap, ['xor', [shl, v, 1], [sar, v, 63]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_zigzag_from",
            [[sv, val], [sfv, val], [ov, val], [pv, val], [cv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wsf, i64, ['val->i64', sfv]],
                    [wo, i64, ['val->i64', ov]],
                    [wp, i64, ['val->i64', pv]],
                    [wc, i64, ['val->i64', cv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', ws, wsf], ['or', wo, ['or', wp, wc]]], 7], 0],
                        ['<=', ws, 0],
                        ['<=', wo, 0],
                        ['<=', wsf, ['-', 0, ws]],
                        ['u>', wp, wc],
                        ['u>', wc, 2147483648]
                    ],
                    [tailcall, "rt_ffi_write_zigzag_from_slow", sv, sfv, ov, pv, cv]
                ],
                [
                    'let',
                    [[v, i64, [load, i64, ['i64->ptr', ['+', [shr, ws, 3], [sar, wsf, 3]]], 0]]],
                    [
                        tailcall,
                        "rt_ffi_write_leb128_core",
                        [shr, wo, 3],
                        [shr, wp, 3],
                        [shr, wc, 3],
                        ['xor', [shl, v, 1], [sar, v, 63]]
                    ]
                ]
            ]
        ]
    ].

%% Bulk frameless non-overlapping ZigZag LEB128 array decoder (`ffi-read-zigzag-array`).
%% Source and destination buffers must not overlap (same contract as `ffi-memcpy` / `ffi-copy-at`).
% local
xa_air_rt_pal_ffi_leb128_read_array_routines() ->
    [
        [
            routine,
            "rt_ffi_read_zigzag_arr_core",
            [[s, i64], [pos, i64], ['end', i64], [dst, i64], [cnt, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [fp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ffi_bmi2_flags"]]]],
                            [bf, i64, [load, i64, fp, 0]]
                        ],
                        [
                            'if',
                            ['==', bf, 0],
                            [progn, ['set!', bf, [call, "rt_ffi_bmi2_probe", 0]], [store, i64, fp, 0, bf]]
                        ],
                        ['if', ['==', bf, 1], [tailcall, "rt_ffi_leb128_dec_bmi2", s, pos, 'end', dst, cnt]]
                    ]
                ],
                [portable, [progn]]
            ],
            [
                'let',
                [[p, i64, pos], [d, i64, dst], ['rem', i64, cnt], [safe, i64, ['-', 'end', 10]]],
                [
                    while,
                    ['and', ['>', 'rem', 0], ['<=', p, safe]],
                    [
                        'let',
                        [[w, i64, [load, i64, ['i64->ptr', s], p]]],
                        [
                            'if',
                            ['==', ['and', w, 128], 0],
                            [
                                'let',
                                [[b0, i64, ['and', w, 127]]],
                                [store, i64, ['i64->ptr', d], 0, ['xor', [shr, b0, 1], ['-', 0, ['and', b0, 1]]]],
                                ['set!', p, ['+', p, 1]]
                            ],
                            [
                                'let',
                                [[acc, i64, ['and', w, 127]], [rw, i64, [shr, w, 8]], [sh, i64, 7], [done, i64, 0]],
                                ['set!', p, ['+', p, 1]],
                                [
                                    while,
                                    ['and', ['<', sh, 56], ['==', done, 0]],
                                    [
                                        'let',
                                        [[b, i64, ['and', rw, 255]]],
                                        ['set!', p, ['+', p, 1]],
                                        ['set!', acc, ['or', acc, [shl, ['and', b, 127], sh]]],
                                        [
                                            'if',
                                            ['<', b, 128],
                                            ['set!', done, 1],
                                            [progn, ['set!', rw, [shr, rw, 8]], ['set!', sh, ['+', sh, 7]]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', done, 0],
                                    [
                                        'let',
                                        [[b8, i64, [zext, i64, [load, i8, ['i64->ptr', s], p]]]],
                                        ['set!', p, ['+', p, 1]],
                                        ['set!', acc, ['or', acc, [shl, ['and', b8, 127], 56]]],
                                        [
                                            'if',
                                            ['>=', b8, 128],
                                            [
                                                'let',
                                                [[b9, i64, [zext, i64, [load, i8, ['i64->ptr', s], p]]]],
                                                ['if', ['u>', b9, 1], [ret, ['fix-word', -8]]],
                                                ['set!', acc, ['or', acc, [shl, b9, 63]]],
                                                ['set!', p, ['+', p, 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', d], 0, ['xor', [shr, acc, 1], ['-', 0, ['and', acc, 1]]]]
                            ]
                        ]
                    ],
                    ['set!', d, ['+', d, 8]],
                    ['set!', 'rem', ['-', 'rem', 1]]
                ],
                [
                    while,
                    ['>', 'rem', 0],
                    ['if', ['>=', p, 'end'], [ret, ['fix-word', -8]]],
                    [
                        'let',
                        [[b0, i64, [zext, i64, [load, i8, ['i64->ptr', s], p]]]],
                        ['set!', p, ['+', p, 1]],
                        [
                            'if',
                            ['<', b0, 128],
                            [store, i64, ['i64->ptr', d], 0, ['xor', [shr, b0, 1], ['-', 0, ['and', b0, 1]]]],
                            [
                                'let',
                                [[acc, i64, ['and', b0, 127]], [sh, i64, 7], [done, i64, 0]],
                                [
                                    while,
                                    ['and', ['<', sh, 63], ['==', done, 0]],
                                    ['if', ['>=', p, 'end'], [ret, ['fix-word', -8]]],
                                    [
                                        'let',
                                        [[b, i64, [zext, i64, [load, i8, ['i64->ptr', s], p]]]],
                                        ['set!', p, ['+', p, 1]],
                                        ['set!', acc, ['or', acc, [shl, ['and', b, 127], sh]]],
                                        ['if', ['==', ['and', b, 128], 0], ['set!', done, 1], ['set!', sh, ['+', sh, 7]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', done, 0],
                                    [
                                        progn,
                                        ['if', ['>=', p, 'end'], [ret, ['fix-word', -8]]],
                                        [
                                            'let',
                                            [[b9, i64, [zext, i64, [load, i8, ['i64->ptr', s], p]]]],
                                            ['if', ['u>', b9, 1], [ret, ['fix-word', -8]]],
                                            ['set!', acc, ['or', acc, [shl, b9, 63]]],
                                            ['set!', p, ['+', p, 1]]
                                        ]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', d], 0, ['xor', [shr, acc, 1], ['-', 0, ['and', acc, 1]]]]
                            ]
                        ]
                    ],
                    ['set!', d, ['+', d, 8]],
                    ['set!', 'rem', ['-', 'rem', 1]]
                ],
                [ret, ['fix-word', [shl, p, 3]]]
            ]
        ],
        [
            routine,
            "rt_ffi_read_zigzag_arr_slow",
            [[sv, val], [pv, val], [ev, val], [dv, val], [cv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [s, i64, [call, "rt_ffi_val_to_u64", sv]],
                    [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                    ['end', i64, [call, "rt_ffi_val_to_i64", ev]],
                    [dst, i64, [call, "rt_ffi_val_to_u64", dv]],
                    [cnt, i64, [call, "rt_ffi_val_to_i64", cv]]
                ],
                [
                    'if',
                    ['or', ['==', s, 0], ['==', dst, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', pos, 0],
                        ['u>', pos, 'end'],
                        ['u>', 'end', 268435456],
                        ['<', cnt, 0],
                        ['u>', cnt, 33554432]
                    ],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", s, 'end'],
                ['if', ['>', cnt, 0], [call, "rt_ffi_ptr_add_raw", dst, [shl, cnt, 3]]],
                [tailcall, "rt_ffi_read_zigzag_arr_core", s, pos, 'end', dst, cnt]
            ]
        ],
        [
            routine,
            "rt_ffi_read_zigzag_array",
            [[sv, val], [pv, val], [ev, val], [dv, val], [cv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wp, i64, ['val->i64', pv]],
                    [we, i64, ['val->i64', ev]],
                    [wd, i64, ['val->i64', dv]],
                    [wc, i64, ['val->i64', cv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', ws, wp], ['or', we, ['or', wd, wc]]], 7], 0],
                        ['<=', ws, 0],
                        ['<=', wd, 0],
                        ['u>', wp, we],
                        ['u>', we, 2147483648],
                        ['u>', wc, 268435456]
                    ],
                    [tailcall, "rt_ffi_read_zigzag_arr_slow", sv, pv, ev, dv, cv]
                ],
                [
                    tailcall,
                    "rt_ffi_read_zigzag_arr_core",
                    [shr, ws, 3],
                    [shr, wp, 3],
                    [shr, we, 3],
                    [shr, wd, 3],
                    [shr, wc, 3]
                ]
            ]
        ]
    ].

%% Bulk frameless non-overlapping ZigZag LEB128 array encoder (`ffi-write-zigzag-array`).
% local
xa_air_rt_pal_ffi_leb128_write_array_routines() ->
    [
        [
            routine,
            "rt_ffi_write_zigzag_arr_core",
            [[src, i64], [cnt, i64], [out, i64], [pos, i64], [cap, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [fp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ffi_bmi2_flags"]]]],
                            [bf, i64, [load, i64, fp, 0]]
                        ],
                        [
                            'if',
                            ['==', bf, 0],
                            [progn, ['set!', bf, [call, "rt_ffi_bmi2_probe", 0]], [store, i64, fp, 0, bf]]
                        ],
                        ['if', ['==', bf, 1], [tailcall, "rt_ffi_leb128_enc_bmi2", src, cnt, out, pos, cap]]
                    ]
                ],
                [portable, [progn]]
            ],
            [
                'let',
                [[s, i64, src], ['rem', i64, cnt], [p, i64, pos]],
                [
                    while,
                    ['>', 'rem', 0],
                    [
                        'let*',
                        [[sv, i64, [load, i64, ['i64->ptr', s], 0]], [u, i64, ['xor', [shl, sv, 1], [sar, sv, 63]]]],
                        [
                            'if',
                            ['and', ['<', p, cap], ['u<', u, 128]],
                            [progn, [store, i8, ['i64->ptr', out], p, [trunc, i8, u]], ['set!', p, ['+', p, 1]]],
                            [
                                'if',
                                ['>=', ['-', cap, p], 10],
                                [
                                    progn,
                                    [
                                        while,
                                        ['u>=', u, 128],
                                        [store, i8, ['i64->ptr', out], p, [trunc, i8, ['or', ['and', u, 127], 128]]],
                                        ['set!', p, ['+', p, 1]],
                                        ['set!', u, [shr, u, 7]]
                                    ],
                                    [store, i8, ['i64->ptr', out], p, [trunc, i8, u]],
                                    ['set!', p, ['+', p, 1]]
                                ],
                                [
                                    'let',
                                    [[true, i64, u], [need, i64, 1]],
                                    [while, ['u>=', true, 128], ['set!', true, [shr, true, 7]], ['set!', need, ['+', need, 1]]],
                                    ['if', ['>', ['+', p, need], cap], [ret, ['fix-word', -8]]],
                                    [
                                        while,
                                        ['u>=', u, 128],
                                        [store, i8, ['i64->ptr', out], p, [trunc, i8, ['or', ['and', u, 127], 128]]],
                                        ['set!', p, ['+', p, 1]],
                                        ['set!', u, [shr, u, 7]]
                                    ],
                                    [store, i8, ['i64->ptr', out], p, [trunc, i8, u]],
                                    ['set!', p, ['+', p, 1]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', s, ['+', s, 8]],
                    ['set!', 'rem', ['-', 'rem', 1]]
                ],
                [ret, ['fix-word', [shl, p, 3]]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_zigzag_arr_slow",
            [[sv, val], [cv, val], [ov, val], [pv, val], [capv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [s, i64, [call, "rt_ffi_val_to_u64", sv]],
                    [cnt, i64, [call, "rt_ffi_val_to_i64", cv]],
                    [out, i64, [call, "rt_ffi_val_to_u64", ov]],
                    [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                    [cap, i64, [call, "rt_ffi_val_to_i64", capv]]
                ],
                [
                    'if',
                    ['or', ['==', s, 0], ['==', out, 0]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', cnt, 0],
                        ['u>', cnt, 33554432],
                        ['<', pos, 0],
                        ['u>', pos, cap],
                        ['u>', cap, 268435456]
                    ],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                ['if', ['>', cnt, 0], [call, "rt_ffi_ptr_add_raw", s, [shl, cnt, 3]]],
                [call, "rt_ffi_ptr_add_raw", out, cap],
                [tailcall, "rt_ffi_write_zigzag_arr_core", s, cnt, out, pos, cap]
            ]
        ],
        [
            routine,
            "rt_ffi_write_zigzag_array",
            [[sv, val], [cv, val], [ov, val], [pv, val], [capv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wc, i64, ['val->i64', cv]],
                    [wo, i64, ['val->i64', ov]],
                    [wp, i64, ['val->i64', pv]],
                    [wcap, i64, ['val->i64', capv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', ws, wc], ['or', wo, ['or', wp, wcap]]], 7], 0],
                        ['<=', ws, 0],
                        ['<=', wo, 0],
                        ['u>', wc, 268435456],
                        ['u>', wp, wcap],
                        ['u>', wcap, 2147483648]
                    ],
                    [tailcall, "rt_ffi_write_zigzag_arr_slow", sv, cv, ov, pv, capv]
                ],
                [
                    tailcall,
                    "rt_ffi_write_zigzag_arr_core",
                    [shr, ws, 3],
                    [shr, wc, 3],
                    [shr, wo, 3],
                    [shr, wp, 3],
                    [shr, wcap, 3]
                ]
            ]
        ]
    ].

%% Zero-division SWAR8 decimal i64 formatter writing signed 64-bit ASCII digits into foreign memory (`ffi-write-i64-dec`).
% local
xa_air_rt_pal_ffi_write_i64_dec_routines() ->
    [
        [
            routine,
            "rt_ffi_write_i64_dec_core",
            [[out, i64], [pos, i64], [cap, i64], [v, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[neg, i64, ['if', ['<', v, 0], 1, 0]], [m, i64, ['if', ['<', v, 0], ['-', 0, v], v]]],
                [
                    'if',
                    ['u<', m, 100000000],
                    [
                        'let*',
                        [[d, i64, xa_air_rt_w1n_dlen8(m)], [need, i64, ['+', d, neg]]],
                        ['if', ['>', ['+', pos, need], cap], [ret, ['fix-word', -8]]],
                        [
                            'let',
                            [[p, ptr, ['i64->ptr', ['+', out, pos]]]],
                            ['if', ['!=', neg, 0], [progn, [store, i8, p, 0, [trunc, i8, 45]], ['set!', p, ['ptr+', p, 1]]]],
                            xa_air_rt_w1n_put_d8(p, m, d),
                            [ret, ['fix-word', [shl, ['+', pos, need], 3]]]
                        ]
                    ],
                    [
                        'if',
                        ['u<', m, 10000000000000000],
                        [
                            'let*',
                            [
                                [hi, i64, [shr, [umulh, m, -6067343680855748867], 26]],
                                [lo, i64, ['-', m, ['*', hi, 100000000]]],
                                [hd, i64, xa_air_rt_w1n_dlen8(hi)],
                                [need, i64, ['+', ['+', hd, 8], neg]]
                            ],
                            ['if', ['>', ['+', pos, need], cap], [ret, ['fix-word', -8]]],
                            [
                                'let',
                                [[p, ptr, ['i64->ptr', ['+', out, pos]]]],
                                ['if', ['!=', neg, 0], [progn, [store, i8, p, 0, [trunc, i8, 45]], ['set!', p, ['ptr+', p, 1]]]],
                                xa_air_rt_w1n_put_d8(p, hi, hd),
                                ['let*', xa_air_rt_w1n_swar8_binds(lo, dw_lo), [store, i64, p, hd, dw_lo]],
                                [ret, ['fix-word', [shl, ['+', pos, need], 3]]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [q1, i64, [shr, [umulh, m, -6067343680855748867], 26]],
                                [lo, i64, ['-', m, ['*', q1, 100000000]]],
                                [top, i64, [shr, [umulh, q1, -6067343680855748867], 26]],
                                [mid, i64, ['-', q1, ['*', top, 100000000]]],
                                [td, i64, ['if', ['u<', top, 100], ['if', ['u<', top, 10], 1, 2], ['if', ['u<', top, 1000], 3, 4]]],
                                [need, i64, ['+', ['+', td, 16], neg]]
                            ],
                            ['if', ['>', ['+', pos, need], cap], [ret, ['fix-word', -8]]],
                            [
                                'let',
                                [[p, ptr, ['i64->ptr', ['+', out, pos]]]],
                                ['if', ['!=', neg, 0], [progn, [store, i8, p, 0, [trunc, i8, 45]], ['set!', p, ['ptr+', p, 1]]]],
                                xa_air_rt_w1n_put_d8(p, top, td),
                                ['let*', xa_air_rt_w1n_swar8_binds(mid, dw_mid), [store, i64, p, td, dw_mid]],
                                ['let*', xa_air_rt_w1n_swar8_binds(lo, dw_lo), [store, i64, p, ['+', td, 8], dw_lo]],
                                [ret, ['fix-word', [shl, ['+', pos, need], 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_i64_dec_slow",
            [[ov, val], [pv, val], [cv, val], [vv, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [out, i64, [call, "rt_ffi_val_to_u64", ov]],
                    [pos, i64, [call, "rt_ffi_val_to_i64", pv]],
                    [cap, i64, [call, "rt_ffi_val_to_i64", cv]]
                ],
                [
                    'if',
                    ['==', out, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', pos, 0], ['u>', pos, cap], ['u>', cap, 268435456]],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", out, cap],
                [
                    'let',
                    [[v, i64, [call, "rt_ffi_val_to_i64", vv]]],
                    [tailcall, "rt_ffi_write_i64_dec_core", out, pos, cap, v]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_write_i64_dec",
            [[ov, val], [pv, val], [cv, val], [vv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [
                    [wo, i64, ['val->i64', ov]],
                    [wp, i64, ['val->i64', pv]],
                    [wc, i64, ['val->i64', cv]],
                    [wv, i64, ['val->i64', vv]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['or', wo, wp], ['or', wc, wv]], 7], 0],
                        ['<=', wo, 0],
                        ['u>', wp, wc],
                        ['u>', wc, 2147483648]
                    ],
                    [tailcall, "rt_ffi_write_i64_dec_slow", ov, pv, cv, vv]
                ],
                [tailcall, "rt_ffi_write_i64_dec_core", [shr, wo, 3], [shr, wp, 3], [shr, wc, 3], [sar, wv, 3]]
            ]
        ]
    ].

%% Builtins (ffi-read/write-f32, ffi-read/write-u32-be, ffi-read/write-u64-be): IEEE-754 binary32 & big-endian scalar FFI.
% local
xa_air_rt_pal_ffi_be_f32_routines() ->
    [
        [
            routine,
            "rt_ffi_read_f32",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [tailcall, "rt_f64_box", ['f32->f64', [load, f32, ['i64->ptr', [sar, sum, 3]], 0]]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 4],
                [tailcall, "rt_f64_box", ['f32->f64', [load, f32, ['i64->ptr', addr], 0]]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_f32",
            [[pv, val], [offv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let',
                                [[bits, i32, [call, "rt_w1d_val_to_f32_bits", v]]],
                                [store, i32, ['i64->ptr', [sar, sum, 3]], 0, bits],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 4],
                [
                    'let',
                    [[bits, i32, [call, "rt_w1d_val_to_f32_bits", v]]],
                    [store, i32, ['i64->ptr', addr], 0, bits],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_read_u32_be",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [ret, ['i64->val', [shl, [zext, i64, [bswap32, [load, i32, ['i64->ptr', [sar, sum, 3]], 0]]], 3]]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 4],
                [ret, ['i64->val', [shl, [zext, i64, [bswap32, [load, i32, ['i64->ptr', addr], 0]]], 3]]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_u32_be",
            [[pv, val], [offv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]], [wv, i64, ['val->i64', v]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', ['or', wp, wo], wv], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]], [iv, i64, [sar, wv, 3]]],
                        [
                            'if',
                            [
                                'and',
                                ['>', sum, 0],
                                ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]],
                                ['u<=', iv, 4294967295]
                            ],
                            [progn, [store, i32, ['i64->ptr', [sar, sum, 3]], 0, [bswap32, [trunc, i32, iv]]], [ret, [nil]]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]],
                    [x, i64, [call, "rt_ffi_val_to_u32", v]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 4],
                [store, i32, ['i64->ptr', addr], 0, [bswap32, [trunc, i32, x]]],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_ffi_read_u64_be",
            [[pv, val], [offv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wp, wo], 7], 0], ['>', wp, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [
                                'let',
                                [[x, i64, [bswap64, [load, i64, ['i64->ptr', [sar, sum, 3]], 0]]]],
                                ['if', ['u<', x, 1152921504606846976], [ret, ['i64->val', [shl, x, 3]]]],
                                [tailcall, "rt_u64_to_val", x]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 8],
                [tailcall, "rt_ffi_u64_to_val", [bswap64, [load, i64, ['i64->ptr', addr], 0]]]
            ]
        ],
        [
            routine,
            "rt_ffi_write_u64_be",
            [[pv, val], [offv, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]], [wv, i64, ['val->i64', v]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', ['or', wp, wo], wv], 7], 0], ['>', wp, 0], ['>=', wv, 0]],
                    [
                        'let',
                        [[sum, i64, ['+', wp, wo]]],
                        [
                            'if',
                            ['and', ['>', sum, 0], ['if', ['>=', wo, 0], ['>=', sum, wp], ['<=', sum, wp]]],
                            [progn, [store, i64, ['i64->ptr', [sar, sum, 3]], 0, [bswap64, [shr, wv, 3]]], [ret, [nil]]]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [p, i64, [call, "rt_ffi_val_to_u64", pv]],
                    [off, i64, [call, "rt_ffi_val_to_i64", offv]],
                    [addr, i64, [call, "rt_ffi_ptr_add_raw", p, off]],
                    [x, i64, [call, "rt_ffi_val_to_u64", v]]
                ],
                [
                    'if',
                    ['==', addr, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", addr, 8],
                [store, i64, ['i64->ptr', addr], 0, [bswap64, x]],
                [ret, [nil]]
            ]
        ]
    ].

%% Scan routines for foreign-memory JSON parsing, copy-at, memeq, and LEB128/ZigZag codecs.
xa_air_rt_pal_ffi_scan_routines() ->
    xa_append_fast(
        [
            [
                routine,
                "rt_ffi_memcpy_raw",
                [[d, i64], [s, i64], [n, i64]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'if',
                    ['u>', n, 64],
                    [
                        impl,
                        [
                            aarch64,
                            [
                                'let',
                                [[dp, i64, d], [sp, i64, s], ['rem', i64, n]],
                                [
                                    while,
                                    ['u>=', 'rem', 64],
                                    [
                                        'let*',
                                        [
                                            [sv, ptr, ['i64->ptr', sp]],
                                            [dv, ptr, ['i64->ptr', dp]],
                                            [v0, [vec, i8, 16], [vload, [vec, i8, 16], sv, 0]],
                                            [v1, [vec, i8, 16], [vload, [vec, i8, 16], sv, 16]],
                                            [v2, [vec, i8, 16], [vload, [vec, i8, 16], sv, 32]],
                                            [v3, [vec, i8, 16], [vload, [vec, i8, 16], sv, 48]]
                                        ],
                                        [vstore, [vec, i8, 16], dv, 0, v0],
                                        [vstore, [vec, i8, 16], dv, 16, v1],
                                        [vstore, [vec, i8, 16], dv, 32, v2],
                                        [vstore, [vec, i8, 16], dv, 48, v3],
                                        ['set!', sp, ['+', sp, 64]],
                                        ['set!', dp, ['+', dp, 64]],
                                        ['set!', 'rem', ['-', 'rem', 64]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>', 'rem', 0],
                                    [
                                        'let*',
                                        [
                                            [sv, ptr, ['i64->ptr', ['-', ['+', s, n], 64]]],
                                            [dv, ptr, ['i64->ptr', ['-', ['+', d, n], 64]]],
                                            [v0, [vec, i8, 16], [vload, [vec, i8, 16], sv, 0]],
                                            [v1, [vec, i8, 16], [vload, [vec, i8, 16], sv, 16]],
                                            [v2, [vec, i8, 16], [vload, [vec, i8, 16], sv, 32]],
                                            [v3, [vec, i8, 16], [vload, [vec, i8, 16], sv, 48]]
                                        ],
                                        [vstore, [vec, i8, 16], dv, 0, v0],
                                        [vstore, [vec, i8, 16], dv, 16, v1],
                                        [vstore, [vec, i8, 16], dv, 32, v2],
                                        [vstore, [vec, i8, 16], dv, 48, v3]
                                    ]
                                ],
                                [ret, ['fix-word', [shl, n, 3]]]
                            ]
                        ],
                        [portable, [progn, [memcpy, ['i64->ptr', d], ['i64->ptr', s], n], [ret, ['fix-word', [shl, n, 3]]]]]
                    ]
                ],
                ['if', ['<=', n, 0], [ret, ['fix-word', 0]]],
                [
                    'let',
                    [[dp, ptr, ['i64->ptr', d]], [sp, ptr, ['i64->ptr', s]]],
                    [
                        'if',
                        ['u<=', n, 8],
                        [
                            'if',
                            ['u>=', n, 4],
                            [
                                'let',
                                [[a0, i32, [load, i32, sp, 0]], [a1, i32, [load, i32, sp, ['-', n, 4]]]],
                                [store, i32, dp, 0, a0],
                                [store, i32, dp, ['-', n, 4], a1],
                                [ret, ['fix-word', [shl, n, 3]]]
                            ],
                            [
                                'if',
                                ['u>=', n, 2],
                                [
                                    'let',
                                    [[a0, i16, [load, i16, sp, 0]], [a1, i16, [load, i16, sp, ['-', n, 2]]]],
                                    [store, i16, dp, 0, a0],
                                    [store, i16, dp, ['-', n, 2], a1],
                                    [ret, ['fix-word', [shl, n, 3]]]
                                ],
                                [progn, [store, i8, dp, 0, [load, i8, sp, 0]], [ret, ['fix-word', 8]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['u<=', n, 16],
                        [
                            'let',
                            [[b0, i64, [load, i64, sp, 0]], [b1, i64, [load, i64, sp, ['-', n, 8]]]],
                            [store, i64, dp, 0, b0],
                            [store, i64, dp, ['-', n, 8], b1],
                            [ret, ['fix-word', [shl, n, 3]]]
                        ]
                    ],
                    [
                        'if',
                        ['u<=', n, 32],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'let',
                                    [
                                        [v0, [vec, i8, 16], [vload, [vec, i8, 16], sp, 0]],
                                        [v1, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 16]]]
                                    ],
                                    [vstore, [vec, i8, 16], dp, 0, v0],
                                    [vstore, [vec, i8, 16], dp, ['-', n, 16], v1],
                                    [ret, ['fix-word', [shl, n, 3]]]
                                ]
                            ],
                            [
                                aarch64,
                                [
                                    'let',
                                    [
                                        [v0, [vec, i8, 16], [vload, [vec, i8, 16], sp, 0]],
                                        [v1, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 16]]]
                                    ],
                                    [vstore, [vec, i8, 16], dp, 0, v0],
                                    [vstore, [vec, i8, 16], dp, ['-', n, 16], v1],
                                    [ret, ['fix-word', [shl, n, 3]]]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let',
                                    [
                                        [q0, i64, [load, i64, sp, 0]],
                                        [q1, i64, [load, i64, sp, 8]],
                                        [q2, i64, [load, i64, sp, ['-', n, 16]]],
                                        [q3, i64, [load, i64, sp, ['-', n, 8]]]
                                    ],
                                    [store, i64, dp, 0, q0],
                                    [store, i64, dp, 8, q1],
                                    [store, i64, dp, ['-', n, 16], q2],
                                    [store, i64, dp, ['-', n, 8], q3],
                                    [ret, ['fix-word', [shl, n, 3]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        impl,
                        [
                            'x86-64',
                            [
                                'let',
                                [
                                    [v0, [vec, i8, 16], [vload, [vec, i8, 16], sp, 0]],
                                    [v1, [vec, i8, 16], [vload, [vec, i8, 16], sp, 16]],
                                    [v2, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 32]]],
                                    [v3, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 16]]]
                                ],
                                [vstore, [vec, i8, 16], dp, 0, v0],
                                [vstore, [vec, i8, 16], dp, 16, v1],
                                [vstore, [vec, i8, 16], dp, ['-', n, 32], v2],
                                [vstore, [vec, i8, 16], dp, ['-', n, 16], v3],
                                [ret, ['fix-word', [shl, n, 3]]]
                            ]
                        ],
                        [
                            aarch64,
                            [
                                'let',
                                [
                                    [v0, [vec, i8, 16], [vload, [vec, i8, 16], sp, 0]],
                                    [v1, [vec, i8, 16], [vload, [vec, i8, 16], sp, 16]],
                                    [v2, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 32]]],
                                    [v3, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 16]]]
                                ],
                                [vstore, [vec, i8, 16], dp, 0, v0],
                                [vstore, [vec, i8, 16], dp, 16, v1],
                                [vstore, [vec, i8, 16], dp, ['-', n, 32], v2],
                                [vstore, [vec, i8, 16], dp, ['-', n, 16], v3],
                                [ret, ['fix-word', [shl, n, 3]]]
                            ]
                        ],
                        [
                            portable,
                            [
                                'let',
                                [
                                    [q0, i64, [load, i64, sp, 0]],
                                    [q1, i64, [load, i64, sp, 8]],
                                    [q2, i64, [load, i64, sp, 16]],
                                    [q3, i64, [load, i64, sp, 24]],
                                    [q4, i64, [load, i64, sp, ['-', n, 32]]],
                                    [q5, i64, [load, i64, sp, ['-', n, 24]]],
                                    [q6, i64, [load, i64, sp, ['-', n, 16]]],
                                    [q7, i64, [load, i64, sp, ['-', n, 8]]]
                                ],
                                [store, i64, dp, 0, q0],
                                [store, i64, dp, 8, q1],
                                [store, i64, dp, 16, q2],
                                [store, i64, dp, 24, q3],
                                [store, i64, dp, ['-', n, 32], q4],
                                [store, i64, dp, ['-', n, 24], q5],
                                [store, i64, dp, ['-', n, 16], q6],
                                [store, i64, dp, ['-', n, 8], q7],
                                [ret, ['fix-word', [shl, n, 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_ffi_find_json_special",
                [[pv, val], [sv, val], [ev, val]],
                '->',
                [val],
                [attrs, noguard],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
                [
                    'let',
                    [[wp, i64, ['val->i64', pv]], [ws, i64, ['val->i64', sv]], [we, i64, ['val->i64', ev]]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', ['or', ['or', wp, ws], we], 7], 0],
                            ['<=', wp, 0],
                            ['<', ws, 0],
                            ['<', we, ws],
                            ['u>', we, 2147483648]
                        ],
                        [tailcall, "rt_ffi_scan_slow", pv, sv, ev, 0]
                    ],
                    [
                        'let',
                        [[p, i64, [shr, wp, 3]], [lo, i64, [shr, ws, 3]], [hi, i64, [shr, we, 3]]],
                        ['if', ['==', lo, hi], [ret, ev]],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'if',
                                    ['<=', ['+', lo, 16], hi],
                                    [
                                        'let*',
                                        [
                                            [w, [vec, i8, 16], [vload, [vec, i8, 16], ['i64->ptr', p], lo]],
                                            [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                            [qv, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                            [sv2, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]],
                                            [hit, i64, [vmask, [vor, [vgt, v32, w], [vor, [veq, w, qv], [veq, w, sv2]]]]]
                                        ],
                                        ['if', ['!=', hit, 0], [ret, ['fix-word', [shl, ['+', lo, [ctz, hit]], 3]]]],
                                        ['set!', lo, ['+', lo, 16]],
                                        ['if', ['==', lo, hi], [ret, ev]]
                                    ]
                                ],
                                [tailcall, "rt_w1d_json_special", p, lo, hi]
                            ],
                            [portable, [tailcall, "rt_w1d_json_special", p, lo, hi]]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_ffi_skip_json_ws",
                [[pv, val], [sv, val], [ev, val]],
                '->',
                [val],
                [attrs, noguard],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
                [
                    'let',
                    [[wp, i64, ['val->i64', pv]], [ws, i64, ['val->i64', sv]], [we, i64, ['val->i64', ev]]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', ['or', ['or', wp, ws], we], 7], 0],
                            ['<=', wp, 0],
                            ['<', ws, 0],
                            ['<', we, ws],
                            ['u>', we, 2147483648]
                        ],
                        [tailcall, "rt_ffi_scan_slow", pv, sv, ev, 1]
                    ],
                    [
                        'let',
                        [[p, i64, [shr, wp, 3]], [lo, i64, [shr, ws, 3]], [hi, i64, [shr, we, 3]]],
                        ['if', ['==', lo, hi], [ret, sv]],
                        ['if', ['>', [zext, i64, [load, i8, ['i64->ptr', p], lo]], 32], [ret, sv]],
                        [tailcall, "rt_w1d_skip_ws_rest", p, lo, hi]
                    ]
                ]
            ],
            [
                routine,
                "rt_ffi_span_eq",
                [[pv, val], [offv, val], [litv, val]],
                '->',
                [val],
                [attrs, noguard],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
                [
                    'let',
                    [[wp, i64, ['val->i64', pv]], [wo, i64, ['val->i64', offv]], [wl, i64, ['val->i64', litv]]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', wl, 7], 2],
                            ['!=', ['and', ['or', wp, wo], 7], 0],
                            ['<=', wp, 0],
                            ['<', wo, 0]
                        ],
                        [tailcall, "rt_ffi_span_eq_slow", pv, offv, litv]
                    ],
                    [
                        'let*',
                        [[lobj, i64, ['-', wl, 2]], [n, i64, [load, i64, ['i64->ptr', lobj], 8]]],
                        ['if', ['u>', n, 268435456], [tailcall, "rt_ffi_span_eq_slow", pv, offv, litv]],
                        [tailcall, "rt_w1d_eq_bytes_val", ['+', [shr, wp, 3], [shr, wo, 3]], n, ['+', lobj, 16], n]
                    ]
                ]
            ],
            [
                routine,
                "rt_ffi_copy_at",
                [[dpv, val], [dov, val], [spv, val], [sov, val], [nv, val]],
                '->',
                [val],
                [attrs, noguard],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
                [
                    'let',
                    [
                        [wdp, i64, ['val->i64', dpv]],
                        [wdo, i64, ['val->i64', dov]],
                        [wsp, i64, ['val->i64', spv]],
                        [wso, i64, ['val->i64', sov]],
                        [wn, i64, ['val->i64', nv]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', ['or', ['or', ['or', wdp, wdo], ['or', wsp, wso]], wn], 7], 0],
                            ['<', ['or', ['or', ['-', wdp, 8], wdp], ['or', ['-', wsp, 8], wsp]], 0],
                            ['u>', wn, 2147483648]
                        ],
                        [tailcall, "rt_ffi_copy_at_slow", dpv, dov, spv, sov, nv]
                    ],
                    [
                        'let',
                        [[d, i64, ['+', [shr, wdp, 3], [sar, wdo, 3]]], [s, i64, ['+', [shr, wsp, 3], [sar, wso, 3]]]],
                        [
                            'if',
                            ['or', ['<=', d, 0], ['<=', s, 0]],
                            [tailcall, "rt_ffi_copy_at_slow", dpv, dov, spv, sov, nv]
                        ],
                        [
                            'let',
                            [[n, i64, [shr, wn, 3]]],
                            ['if', ['==', n, 0], [ret, ['fix-word', 0]]],
                            [
                                'if',
                                ['u<=', n, 16],
                                [
                                    'let',
                                    [[dp, ptr, ['i64->ptr', d]], [sp, ptr, ['i64->ptr', s]]],
                                    [
                                        'if',
                                        ['u<=', n, 8],
                                        [
                                            'if',
                                            ['u>=', n, 4],
                                            [
                                                'let',
                                                [[a0, i32, [load, i32, sp, 0]], [a1, i32, [load, i32, sp, ['-', n, 4]]]],
                                                [store, i32, dp, 0, a0],
                                                [store, i32, dp, ['-', n, 4], a1],
                                                [ret, ['fix-word', [shl, n, 3]]]
                                            ],
                                            [
                                                'if',
                                                ['u>=', n, 2],
                                                [
                                                    'let',
                                                    [[a0, i16, [load, i16, sp, 0]], [a1, i16, [load, i16, sp, ['-', n, 2]]]],
                                                    [store, i16, dp, 0, a0],
                                                    [store, i16, dp, ['-', n, 2], a1],
                                                    [ret, ['fix-word', [shl, n, 3]]]
                                                ],
                                                [progn, [store, i8, dp, 0, [load, i8, sp, 0]], [ret, ['fix-word', 8]]]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[b0, i64, [load, i64, sp, 0]], [b1, i64, [load, i64, sp, ['-', n, 8]]]],
                                        [store, i64, dp, 0, b0],
                                        [store, i64, dp, ['-', n, 8], b1],
                                        [ret, ['fix-word', [shl, n, 3]]]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_ffi_memcpy_raw", d, s, n]
                        ]
                    ]
                ]
            ]
        ],
        begin
            _Th1 = xa_air_rt_pal_ffi_be_f32_routines(),
            _Th2 = xa_append_fast(xa_air_rt_pal_ffi_write_i64_dec_routines(), _Th1),
            _Th3 = xa_append_fast(xa_air_rt_pal_ffi_leb128_write_array_routines(), _Th2),
            _Th4 = xa_append_fast(xa_air_rt_pal_ffi_leb128_read_array_routines(), _Th3),
            _Th5 = xa_append_fast(xa_air_rt_pal_ffi_leb128_write_routines(), _Th4),
            _Th6 = xa_append_fast(xa_air_rt_pal_ffi_leb128_read_routines(), _Th5),
            _Th7 = xa_append_fast(xa_air_rt_pal_ffi_memeq_routines(), _Th6),
            _Th8 = xa_append_fast(xa_air_rt_pal_ffi_parse_i64_routines(), _Th7),
            _Th9 = xa_append_fast(xa_air_rt_pal_ffi_parse_f64_routines(), _Th8),
            _Th10 = xa_append_fast(xa_air_rt_pal_ffi_json_long(), _Th9),
            _Th11 = xa_append_fast(xa_air_rt_pal_ffi_json_entry(), _Th10),
            xa_append_fast(xa_air_rt_pal_ffi_scan_slow_routines(), _Th11)
        end
    ).

