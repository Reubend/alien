% [Alien pure view (erlang) | 122 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_wasm_find_fn/2, xa_be_wasm_build_rt_mode/11, xa_be_wasm_stub_missing_dep/2, xa_be_wasm_verify_live_stubs/3, xa_be_wasm_map_inter/3, xa_be_wasm_spec_print_mod/2, xa_be_wasm_spec_f64_mod/3]).

%% Compact Wasm32 no-op Linux/multicore GC hook overrides, tight MCU old-gen sizing, and 2-gen weak-symbol sweeper.
%% Preserves the portable 2-generation GC so peak linear memory, large-live-heap churn, and `alien_wasm_gc_stress` match.
% local
xa_be_wasm_diet_gc_hooks(UsesSyms, RtSet, CompactP) ->
    H0 = [
        case al_truthy(UsesSyms) of
            true ->
                [
                    routine,
                    "rt_w1s_gc_sweep_syms_2gen",
                    [[tc, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [is_maj, i64]],
                    '->',
                    nil,
                    [attrs, noguard],
                    [
                        'let',
                        [[dirty, i64, ['tc-load', 'weak-sym-dirty']]],
                        [
                            'if',
                            ['==', is_maj, 0],
                            ['if', ['==', ['and', dirty, 1], 0], [ret]],
                            ['if', ['==', ['and', dirty, 3], 0], [ret]]
                        ],
                        [
                            'let',
                            [[bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]]],
                            ['if', ['==', bkts, 0], [ret]],
                            [
                                'let*',
                                [
                                    [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                                    [osz, i64, ['if', ['and', ['!=', is_maj, 0], ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]],
                                    [bp, i64, bkts],
                                    [bend, i64, ['+', bkts, 131072]],
                                    [any_surv, i64, 0]
                                ],
                                [
                                    while,
                                    ['u<', bp, bend],
                                    [
                                        'let',
                                        [[cur, i64, [load, i64, ['i64->ptr', bp], 0]]],
                                        [
                                            'if',
                                            ['!=', cur, 0],
                                            [
                                                'let',
                                                [[pa, i64, bp]],
                                                [
                                                    while,
                                                    ['!=', cur, 0],
                                                    [
                                                        'let',
                                                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 24]]],
                                                        [
                                                            'if',
                                                            ['or', ['u<', ['-', cur, ns], nsz], ['u<', ['-', cur, os], osz]],
                                                            [
                                                                'let',
                                                                [[hdr, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                                                [
                                                                    'if',
                                                                    ['!=', ['and', hdr, 1], 0],
                                                                    [
                                                                        'let',
                                                                        [[mv, i64, ['-', hdr, 1]]],
                                                                        [store, i64, ['i64->ptr', pa], 0, mv],
                                                                        [store, i64, ['i64->ptr', mv], 24, nxt],
                                                                        ['set!', pa, ['+', mv, 24]],
                                                                        ['set!', any_surv, 1]
                                                                    ],
                                                                    [store, i64, ['i64->ptr', pa], 0, nxt]
                                                                ]
                                                            ],
                                                            ['set!', pa, ['+', cur, 24]]
                                                        ],
                                                        ['set!', cur, nxt]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', bp, ['+', bp, 8]]
                                ],
                                [
                                    'if',
                                    ['!=', is_maj, 0],
                                    ['tc-store', 'weak-sym-dirty', ['if', ['!=', any_surv, 0], 2, 0]],
                                    [
                                        'if',
                                        ['==', ['tc-load', 'old-start'], 0],
                                        ['tc-store', 'weak-sym-dirty', ['if', ['!=', any_surv, 0], 1, 0]],
                                        [
                                            'tc-store',
                                            'weak-sym-dirty',
                                            ['if', ['or', ['!=', any_surv, 0], ['!=', ['and', dirty, 2], 0]], 2, 0]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ];
            false ->
                [
                    routine,
                    "rt_w1s_gc_sweep_syms_2gen",
                    [[tc, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [is_maj, i64]],
                    '->',
                    nil,
                    [attrs, noguard],
                    [ret]
                ]
        end,
        [
            routine,
            "rt_w1s_fut_weak_sweep",
            [[tc, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [is_maj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [ret]
        ],
        [routine, "rt_w1s_sbin_sweep", [[tc, i64]], '->', nil, [attrs, noguard], [ret]],
        [
            routine,
            "rt_w1s_slab_pool_op",
            [[op, i64], [a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, 0]
        ],
        [routine, "rt_w1s_slab_drop_tc", [[tc, i64], [m, i64]], '->', nil, [attrs, noguard, 'no-tc'], [ret]],
        [
            routine,
            "rt_w1s_worker_slab_alloc",
            [[totb, i64], [sub, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [routine, "rt_w1s_sbin_mark", [[m, i64]], '->', nil, [attrs, noguard], [ret]],
        [
            routine,
            "rt_w1s_sbin_mark_in",
            [[tab, i64], [m, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [ret]
        ],
        [routine, "rt_w1s_ring_ok", [[ns, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
        [
            routine,
            "rt_w1s_pfree_large_alloc",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_alloc", sz]
        ],
        [routine, "rt_w1s_ring_leave", [[os, i64], [oe, i64]], '->', nil, [attrs, noguard], [ret]],
        [routine, "rt_w1s_ring_cap", nil, '->', [i64], [attrs, noguard], [ret, 0]],
        [
            routine,
            "rt_w1s_thp_hint",
            [[base, i64], [sz, i64], [skip, i64]],
            '->',
            nil,
            [attrs, noguard],
            [ret]
        ],
        [routine, "rt_w1s_thp_hint_heap", [[base, i64], [sz, i64]], '->', nil, [attrs, noguard], [ret]],
        [routine, "rt_w1s_env_old_va_cap", nil, '->', [i64], [attrs, noguard], [ret, -1]],
        [routine, "rt_w1s_max_heap_cap_tc", [[tc, i64]], '->', [i64], [attrs, noguard, 'no-tc'], [ret, 0]],
        [routine, "rt_w1s_max_heap_cap", nil, '->', [i64], [attrs, noguard], [ret, 0]],
        [routine, "rt_w1s_nursery_soft0", [[nsz, i64]], '->', [i64], [attrs, noguard], [ret, nsz]],
        [
            routine,
            "rt_w1s_nursery_soft_end",
            [[ns, i64], [ne, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, ne]
        ],
        [
            routine,
            "rt_w1s_nursery_next_end",
            [[ns, i64], [ne, i64], [surv, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, ne]
        ],
        [routine, "rt_w1s_nursery_lift", [[need, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
        [routine, "rt_w1s_nursery_unsoft", nil, '->', [i64], [attrs, noguard], [ret, ['hl-get']]],
        [routine, "rt_w1s_nursery_grow_pf", [[lo, i64], [hi, i64]], '->', nil, [attrs, noguard], [ret]],
        [
            routine,
            "rt_w1s_nursery_unmap",
            [[ns, i64], [ne, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['sys-void', munmap, ns, ['-', ne, ns]]]
        ],
        [
            routine,
            "rt_w1s_old_soft_oe",
            [[tc, i64], [os, i64], [oe, i64], [ob, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, oe]
        ],
        case al_truthy(CompactP) of
            true ->
                [
                    routine,
                    "rt_w1s_old_init_sz",
                    [[sz, i64], [nsz, i64]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let*',
                        [
                            [need_sz, i64, ['and', ['+', sz, 4095], -4096]],
                            [b0, i64, [shl, nsz, 1]],
                            [base_sz, i64, ['if', ['u>', b0, 131072], b0, 131072]]
                        ],
                        [ret, ['if', ['u<', base_sz, need_sz], need_sz, base_sz]]
                    ]
                ];
            false ->
                [
                    routine,
                    "rt_w1s_old_init_sz",
                    [[sz, i64], [nsz, i64]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let*',
                        [
                            [need_sz, i64, ['and', ['+', sz, 4095], -4096]],
                            [base_sz, i64, ['if', ['u>', nsz, 1048576], nsz, 1048576]]
                        ],
                        [ret, ['if', ['u<', base_sz, need_sz], need_sz, base_sz]]
                    ]
                ]
        end,
        case al_truthy(CompactP) of
            true -> [routine, "rt_w1s_req_room", [[req, i64]], '->', [i64], [attrs, noguard], [ret, req]];
            false -> [routine, "rt_w1s_req_room", [[req, i64]], '->', [i64], [attrs, noguard], [ret, [shl, req, 2]]]
        end,
        [
            routine,
            "rt_w1s_old_keep",
            [[new_sz, i64], [live_o, i64], [req, i64], [young, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [nsz, i64, ['tc-load', 'nursery-size']],
                    [yz, i64, ['if', ['u>', young, nsz], young, nsz]],
                    [k0, i64, ['+', ['+', [shl, live_o, 1], [call, "rt_w1s_req_room", req]], 4096]],
                    [semi, i64, ['tc-load', 'semi-size']],
                    [k1, i64, ['+', ['if', ['u>', semi, k0], semi, k0], yz]],
                    [keep0, i64, ['and', ['+', k1, 4095], -4096]],
                    [min_k, i64, ['and', ['+', ['+', live_o, req], 4095], -4096]],
                    [keep, i64, ['if', ['u<', keep0, min_k], min_k, keep0]]
                ],
                [ret, ['if', ['u<', keep, new_sz], keep, new_sz]]
            ]
        ]
    ],
    case (not al_null(maps:get("rt_w1s_gc_scan_major_loop", RtSet, nil))) of
        true ->
            al_cons([
    routine,
    "rt_w1s_gc_scan_major_loop_sbin",
    [[scan_s, i64], [to_p_in, i64], [ns, i64], [nsz, i64], [os, i64], [osz, i64]],
    '->',
    [i64],
    [attrs, noguard],
    [tailcall, "rt_w1s_gc_scan_major_loop", scan_s, to_p_in, ns, nsz, os, osz]
], H0);
        false -> H0
    end.

%% Compact single-threaded Wasm32 symbol interner core routines (hash, hit probe, arena-safe old-gen alloc, `rt_intern_buf*`).
% local
xa_be_wasm_diet_sym_core() ->
    [
        [
            routine,
            "rt_wasm_sym_hash",
            [[buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[h, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]], [i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [c0, i64, [zext, i64, [load, i8, ['i64->ptr', buf], i]]],
                            [c, i64, ['if', ['and', ['>=', c0, 65], ['<=', c0, 90]], ['+', c0, 32], c0]]
                        ],
                        ['set!', h, ['*', ['xor', h, c], 1099511628211]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, ['xor', h, [shr, h, 33]]]
            ]
        ],
        [
            routine,
            "rt_wasm_intern_hit",
            [[buf, i64], [n, i64], [h, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]],
                    [cur, i64, [load, i64, ['i64->ptr', ['+', bkts, [shl, ['and', h, 16383], 3]]], 0]]
                ],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', cur], 16], h],
                        [
                            'let*',
                            [
                                [nm, i64, ['-', [load, i64, ['i64->ptr', cur], 8], 2]],
                                [nlen, i64, [load, i64, ['i64->ptr', nm], 8]]
                            ],
                            [
                                'if',
                                ['==', nlen, n],
                                [
                                    'let',
                                    [[k, i64, 0], [eqp, i64, 1]],
                                    [
                                        while,
                                        ['<', k, n],
                                        [
                                            'let*',
                                            [
                                                [c0, i64, [zext, i64, [load, i8, ['i64->ptr', buf], k]]],
                                                [c, i64, ['if', ['and', ['>=', c0, 65], ['<=', c0, 90]], ['+', c0, 32], c0]]
                                            ],
                                            [
                                                'if',
                                                ['!=', c, [zext, i64, [load, i8, ['i64->ptr', ['+', nm, 16]], k]]],
                                                [progn, ['set!', eqp, 0], [break]]
                                            ]
                                        ],
                                        ['set!', k, ['+', k, 1]]
                                    ],
                                    ['if', ['!=', eqp, 0], [ret, ['i64->val', ['or', cur, 3]]]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', cur, [load, i64, ['i64->ptr', cur], 24]]
                ],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_intern_str_wasm",
            [[n, i64]],
            '->',
            [val],
            ['if', ['==', ['tc-load', 'arena-depth'], 0], [tailcall, "rt_str_alloc", n]],
            [
                'let*',
                [
                    [sz, i64, ['and', ['+', ['+', n, 16], 7], -8]],
                    [p, i64, [call, "rt_old_alloc", sz]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, sz, 8], 16]],
                [store, i64, pp, 8, n],
                [ret, ['i64->val', ['or', p, 2]]]
            ]
        ],
        [
            routine,
            "rt_intern_link_wasm",
            [[nm, val], [h, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [in_ar, i64, ['if', ['!=', ['tc-load', 'arena-depth'], 0], 1, 0]],
                    [p, i64, ['if', ['!=', in_ar, 0], [call, "rt_old_alloc", 32], [call, "rt_alloc", 32]]],
                    [pp, ptr, ['i64->ptr', p]],
                    [
                        slot_a,
                        i64,
                        ['+', [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0], [shl, ['and', h, 16383], 3]]
                    ],
                    [head, i64, [load, i64, ['i64->ptr', slot_a], 0]]
                ],
                [store, i64, pp, 0, 8216],
                [store, val, pp, 8, nm],
                [store, i64, pp, 16, h],
                [store, i64, pp, 24, head],
                [store, i64, ['i64->ptr', slot_a], 0, p],
                [
                    'tc-store',
                    'weak-sym-dirty',
                    ['or', ['tc-load', 'weak-sym-dirty'], ['if', ['!=', in_ar, 0], 2, 1]]
                ],
                [ret, ['i64->val', ['or', p, 3]]]
            ]
        ],
        [
            routine,
            "rt_intern_buf_ptr",
            [[buf, i64], [n, i64]],
            '->',
            [val],
            [
                'let*',
                [[h, i64, [call, "rt_wasm_sym_hash", buf, n]], [hit, val, [call, "rt_wasm_intern_hit", buf, n, h]]],
                ['if', ['!=', ['val->i64', hit], 7], [ret, hit]],
                [
                    'if',
                    ['==', n, 0],
                    [tailcall, "rt_intern_link_wasm", [load, val, ['i64->ptr', ['sym-addr', "rt_val_empty_str"]], 0], h]
                ],
                [
                    'if',
                    ['<=', n, 512],
                    [
                        'let',
                        [[tmp, ptr, [alloca, 512]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, n],
                            [
                                'let*',
                                [
                                    [c0, i64, [zext, i64, [load, i8, ['i64->ptr', buf], i]]],
                                    [c, i64, ['if', ['and', ['>=', c0, 65], ['<=', c0, 90]], ['+', c0, 32], c0]]
                                ],
                                [store, i8, tmp, i, [trunc, i8, c]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [
                            'let',
                            [[nm, val, [call, "rt_intern_str_wasm", n]]],
                            [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', nm], 2], 16]], tmp, n],
                            [tailcall, "rt_intern_link_wasm", nm, h]
                        ]
                    ]
                ],
                [
                    'let',
                    [[nm, val, [call, "rt_intern_str_wasm", n]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [c0, i64, [zext, i64, [load, i8, ['i64->ptr', buf], i]]],
                                [c, i64, ['if', ['and', ['>=', c0, 65], ['<=', c0, 90]], ['+', c0, 32], c0]]
                            ],
                            [store, i8, ['i64->ptr', ['+', ['-', ['val->i64', nm], 2], 16]], i, [trunc, i8, c]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [tailcall, "rt_intern_link_wasm", nm, h]
                ]
            ]
        ],
        [
            routine,
            "rt_intern_buf",
            [[buf, i64], [n, i64]],
            '->',
            [val],
            [tailcall, "rt_intern_buf_ptr", buf, n]
        ]
    ].

%% Compact single-threaded Wasm32 symbol string/range entrypoints and startup blob initializers.
% local
xa_be_wasm_diet_sym_routines(HasCstrNum) ->
    Tail = [
        [
            routine,
            "rt_b_string_to_symbol",
            [[s, val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                    ['if', ['<=', slen, 512], [tailcall, "rt_intern_buf_ptr", ['+', ['-', ws, 2], 16], slen]],
                    [
                        'let*',
                        [
                            [h, i64, [call, "rt_wasm_sym_hash", ['+', ['-', ws, 2], 16], slen]],
                            [hit, val, [call, "rt_wasm_intern_hit", ['+', ['-', ws, 2], 16], slen, h]]
                        ],
                        ['if', ['!=', ['val->i64', hit], 7], [ret, hit]],
                        [
                            'let',
                            [[nm, val, [call, "rt_intern_str_wasm", slen]], [i, i64, 0]],
                            [
                                'let',
                                [
                                    [src, i64, ['+', ['-', ['val->i64', s], 2], 16]],
                                    [dst, i64, ['+', ['-', ['val->i64', nm], 2], 16]]
                                ],
                                [
                                    while,
                                    ['<', i, slen],
                                    [
                                        'let*',
                                        [
                                            [c0, i64, [zext, i64, [load, i8, ['i64->ptr', src], i]]],
                                            [c, i64, ['if', ['and', ['>=', c0, 65], ['<=', c0, 90]], ['+', c0, 32], c0]]
                                        ],
                                        [store, i8, ['i64->ptr', dst], i, [trunc, i8, c]],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_intern_link_wasm", nm, h]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_str_range_to_sym",
            [[s, val], [i, val], [j, val]],
            '->',
            [val],
            [
                'let',
                [[wi, i64, ['val->i64', i]], [wj, i64, ['val->i64', j]]],
                [
                    'if',
                    ['or', ['!=', ['and', wi, 7], 0], ['!=', ['and', wj, 7], 0]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [si, i64, [sar, wi, 3]],
                        [sj, i64, [sar, wj, 3]],
                        [ws, i64, ['val->i64', s]],
                        [ts, i64, ['and', ws, 7]],
                        [bstr, val, s],
                        [off, i64, 0],
                        [slen, i64, 0]
                    ],
                    [
                        'if',
                        ['==', ts, 2],
                        ['set!', slen, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]],
                        [
                            'if',
                            ['and', ['==', ts, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', ws, 5]], 0], 248], 200]],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['-', ws, 5]]]],
                                ['set!', bstr, [load, val, sp, 8]],
                                ['set!', off, [load, i64, sp, 16]],
                                ['set!', slen, [load, i64, sp, 24]]
                            ],
                            [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                        ]
                    ],
                    [
                        'if',
                        ['or', ['<', si, 0], ['>', si, sj], ['>', sj, slen]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[rlen, i64, ['-', sj, si]]],
                        [
                            'if',
                            ['<=', rlen, 512],
                            [
                                tailcall,
                                "rt_intern_buf_ptr",
                                ['+', ['+', ['-', ['val->i64', bstr], 2], ['+', 16, off]], si],
                                rlen
                            ]
                        ],
                        [
                            'let',
                            [[tmp, val, [call, "rt_str_alloc", rlen]]],
                            [
                                memcpy,
                                ['i64->ptr', ['+', ['-', ['val->i64', tmp], 2], 16]],
                                ['i64->ptr', ['+', ['+', ['-', ['val->i64', bstr], 2], ['+', 16, off]], si]],
                                rlen
                            ],
                            [tailcall, "rt_b_string_to_symbol", tmp]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_init_syms_wasm",
            [[slots, i64], [cnt, i64], [blob, i64]],
            '->',
            nil,
            [
                'let',
                [[i, i64, 0], [p, i64, blob]],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let*',
                        [
                            [n, i64, [zext, i64, [load, i32, ['i64->ptr', p], 0]]],
                            [sv, val, [call, "rt_intern_buf_ptr", ['+', p, 4], n]]
                        ],
                        [store, val, ['i64->ptr', ['+', slots, [shl, i, 3]]], 0, sv],
                        ['set!', p, ['+', ['+', p, 4], n]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ]
    ],
    xa_append_fast(
        xa_be_wasm_diet_sym_core(),
        case al_truthy(HasCstrNum) of
            true ->
                al_cons([
            routine,
            "rt_init_bigs_wasm",
            [[slots, i64], [cnt, i64], [blob, i64]],
            '->',
            nil,
            [
                'let',
                [[i, i64, 0], [p, i64, blob]],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let*',
                        [
                            [n, i64, [zext, i64, [load, i32, ['i64->ptr', p], 0]]],
                            [bv, val, [call, "rt_cstr_to_num", ['+', p, 4], n]]
                        ],
                        [store, val, ['i64->ptr', ['+', slots, [shl, i, 3]]], 0, bv],
                        ['set!', p, ['+', ['+', p, 4], n]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ], Tail);
            false -> Tail
        end
    ).

%% Compact Wasm32 `rt_init_main_tc` routine: skips `rt_sym_buckets`/`rt_intern_buf` when `uses-syms` is nil,
%% skips unused nursery mmap when `uses-heap` is nil, and skips high-TC (>4 KiB) FFI slots in 1-page MCU mode.
% local
xa_be_wasm_diet_init_tc_routine(UsesSyms, UsesHeap, McuP) ->
    xa_append_fast(
        [
            routine,
            "rt_init_main_tc",
            [[argc, i64], [argv, i64], [nursery_bytes, i64]],
            '->',
            nil,
            [attrs, noguard],
            case al_truthy(UsesHeap) of
                true ->
                    [
                        'let',
                        [[nur, i64, [call, "rt_pal_mmap_anon_raw", nursery_bytes]]],
                        ['if', ['or', ['<=', nur, 0], ['u>', nur, -4096]], ['call-void', "rt_pal_exit", 1]],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_semi_size"]], 0, nursery_bytes],
                        [
                            'let',
                            [['end', i64, ['+', nur, nursery_bytes]]],
                            ['tc-store', 'nursery-start', nur],
                            ['tc-store', 'nursery-end', 'end'],
                            ['tc-store', 'nursery-size', nursery_bytes],
                            ['tc-store', 'semi-size', nursery_bytes],
                            ['tc-store', 'ffi-saved-hp', nur],
                            ['tc-store', 'ffi-saved-hl', 'end'],
                            ['hp-set', nur],
                            ['hl-set', 'end']
                        ]
                    ];
                false -> [store, i64, ['i64->ptr', ['sym-addr', "rt_semi_size"]], 0, nursery_bytes]
            end,
            [store, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0, -7046029254386353131],
            [
                store,
                i64,
                ['i64->ptr', ['sym-addr', "rt_val_empty_str"]],
                0,
                ['+', ['sym-addr', "rt_str_empty"], 2]
            ],
            case al_truthy(UsesSyms) of
                true ->
                    [
                        progn,
                        [
                            'let',
                            [[tab, i64, [call, "rt_pal_mmap_anon_raw", 135168]]],
                            ['if', ['or', ['<=', tab, 0], ['u>', tab, -4096]], ['call-void', "rt_pal_exit", 1]],
                            [store, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0, tab]
                        ],
                        [
                            'let',
                            [[tv, val, [call, "rt_intern_buf_ptr", ['+', ['sym-addr', "rt_wasm_static_str_t"], 16], 1]]],
                            [store, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0, tv]
                        ]
                    ];
                false ->
                    [
                        progn,
                        [
                            store,
                            i64,
                            ['i64->ptr', ['sym-addr', "rt_wasm_static_sym_t"]],
                            8,
                            ['+', ['sym-addr', "rt_wasm_static_str_t"], 2]
                        ],
                        [
                            store,
                            i64,
                            ['i64->ptr', ['sym-addr', "rt_val_t"]],
                            0,
                            ['+', ['sym-addr', "rt_wasm_static_sym_t"], 3]
                        ]
                    ]
            end
        ],
        case al_truthy(McuP) of
            true -> nil;
            false ->
                [
                    ['tc-store', 'ffi-saved-hp', ['hp-get']],
                    ['tc-store', 'ffi-saved-hl', ['hl-get']],
                    ['tc-store', 'ffi-tramp-prev', 1]
                ]
        end
    ).

%% Compact `rt_b_number_to_string` (dropping the 2.4 KiB `rt_d_w1n_i100_strs` table and pruning `rt_w1n_fmt_big` when
%% `has-big` is false), plus a compact loop `rt_w1n_fmt_u64` under `--wasm-compact` (dropping ~4.4 KiB of unrolled helpers).
% local
xa_be_wasm_diet_fmt_num_routines(HasBig, CompactP) ->
    N2s = [
        routine,
        "rt_b_number_to_string",
        [[n, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[w, i64, ['val->i64', n]]],
            [
                'if',
                ['==', ['and', w, 7], 0],
                [
                    'let',
                    [[mask, i64, [sar, w, 63]], [x, i64, [sar, w, 3]]],
                    [tailcall, "rt_w1n_fmt_u64", ['-', ['xor', x, mask], mask], ['and', mask, 1]]
                ]
            ],
            case al_truthy(HasBig) of
                true -> ['if', ['==', ['and', w, 7], 6], [tailcall, "rt_w1n_fmt_big", n]];
                false -> ['set!', w, w]
            end,
            ['call-void', "rt_err_not_num"],
            [ret, [nil]]
        ]
    ],
    case (not al_truthy(CompactP)) of
        true -> [N2s];
        false ->
            [
                N2s,
                [
                    routine,
                    "rt_w1n_fmt_u64",
                    [[u, i64], [neg, i64]],
                    '->',
                    [val],
                    [
                        'let',
                        [[tmp, i64, u], [nd, i64, ['if', ['!=', neg, 0], 2, 1]]],
                        [while, ['u>=', tmp, 10], ['set!', nd, ['+', nd, 1]], ['set!', tmp, [udiv, tmp, 10]]],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", nd]],
                                [oo, i64, ['-', ['val->i64', out], 2]],
                                ['rem', i64, u],
                                [idx, i64, ['-', nd, 1]]
                            ],
                            [
                                while,
                                ['u>=', 'rem', 10],
                                [store, i8, ['i64->ptr', ['+', oo, 16]], idx, [trunc, i8, ['+', [urem, 'rem', 10], 48]]],
                                ['set!', 'rem', [udiv, 'rem', 10]],
                                ['set!', idx, ['-', idx, 1]]
                            ],
                            [store, i8, ['i64->ptr', ['+', oo, 16]], idx, [trunc, i8, ['+', 'rem', 48]]],
                            ['if', ['!=', neg, 0], [store, i8, ['i64->ptr', ['+', oo, 16]], 0, [trunc, i8, 45]]],
                            [ret, out]
                        ]
                    ]
                ]
            ]
    end.

%% Compact Wasm32 `rt_crc32c_sw` building its 4x256 slice-by-4 Castagnoli table lazily in BSS (0 B in `.data`, full speed).
% local
xa_be_wasm_diet_crc32c_routines() ->
    [
        [
            routine,
            "rt_crc32c_sw",
            [[seed, i64], [base, i64], [len, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tab, i64, ['sym-addr', "rt_wasm_crc32c_tab"]]],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_wasm_crc32c_init"]], 0], 0],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, 256],
                            [
                                'let',
                                [[c, i64, i], [k, i64, 0]],
                                [
                                    while,
                                    ['<', k, 8],
                                    ['set!', c, ['if', ['!=', ['and', c, 1], 0], ['xor', [shr, c, 1], 2197175160], [shr, c, 1]]],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [store, i32, ['i64->ptr', tab], [shl, i, 2], [trunc, i32, c]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['set!', i, 0],
                        [
                            while,
                            ['<', i, 256],
                            [
                                'let*',
                                [
                                    [c0, i64, [zext, i64, [load, i32, ['i64->ptr', tab], [shl, i, 2]]]],
                                    [
                                        c1,
                                        i64,
                                        ['xor', [shr, c0, 8], [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', c0, 255], 2]]]]
                                    ],
                                    [
                                        c2,
                                        i64,
                                        ['xor', [shr, c1, 8], [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', c1, 255], 2]]]]
                                    ],
                                    [
                                        c3,
                                        i64,
                                        ['xor', [shr, c2, 8], [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', c2, 255], 2]]]]
                                    ]
                                ],
                                [store, i32, ['i64->ptr', ['+', tab, 1024]], [shl, i, 2], [trunc, i32, c1]],
                                [store, i32, ['i64->ptr', ['+', tab, 2048]], [shl, i, 2], [trunc, i32, c2]],
                                [store, i32, ['i64->ptr', ['+', tab, 3072]], [shl, i, 2], [trunc, i32, c3]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_wasm_crc32c_init"]], 0, 1]
                    ]
                ],
                [
                    'let',
                    [
                        [crc, i64, ['xor', ['and', seed, 4294967295], 4294967295]],
                        [pos, i64, 0],
                        [lim4, i64, ['-', len, 3]]
                    ],
                    [
                        while,
                        ['<', pos, lim4],
                        [
                            'let*',
                            [
                                [w, i64, ['xor', crc, [zext, i64, [load, i32, ['i64->ptr', base], pos]]]],
                                [t3, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', tab, 3072]], [shl, ['and', w, 255], 2]]]],
                                [
                                    t2,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tab, 2048]], [shl, ['and', [shr, w, 8], 255], 2]]]
                                ],
                                [
                                    t1,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tab, 1024]], [shl, ['and', [shr, w, 16], 255], 2]]]
                                ],
                                [t0, i64, [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', [shr, w, 24], 255], 2]]]]
                            ],
                            ['set!', crc, ['xor', ['xor', t3, t2], ['xor', t1, t0]]],
                            ['set!', pos, ['+', pos, 4]]
                        ]
                    ],
                    [
                        while,
                        ['<', pos, len],
                        [
                            'let',
                            [[b, i64, [zext, i64, [load, i8, ['i64->ptr', base], pos]]]],
                            [
                                'set!',
                                crc,
                                [
                                    'xor',
                                    [shr, crc, 8],
                                    [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', ['xor', crc, b], 255], 2]]]
                                ]
                            ],
                            ['set!', pos, ['+', pos, 1]]
                        ]
                    ],
                    [ret, ['xor', ['and', crc, 4294967295], 4294967295]]
                ]
            ]
        ]
    ].

%% Compact Wasm32 `rt_b_error` formatting multi-argument user errors without native actor/JIT sandbox hooks,
%% plus `rt_wasm_error_str` and compact outlined guard helpers.
% local
xa_be_wasm_diet_error_routines() ->
    [
        [
            routine,
            "rt_wasm_error_str",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
            ['call-void', "rt_write_cstr", 2, msg],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
            ['sys-void', exit_group, 1],
            [ret]
        ],
        [
            routine,
            "rt_wasm_chk_tag2",
            [[v, val]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['and', ['val->i64', v], 7], 2], ['call-void', "rt_err_type"]],
            [ret]
        ],
        [
            routine,
            "rt_wasm_chk_pair",
            [[v, val]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['and', ['val->i64', v], 7], 1], ['call-void', "rt_err_pair"]],
            [ret]
        ],
        [
            routine,
            "rt_wasm_chk_sub",
            [[v, val], [sub, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', w, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], sub]
                    ],
                    ['call-void', "rt_err_type"]
                ]
            ],
            [ret]
        ],
        [
            routine,
            "rt_wasm_vref0",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', ['-', ['val->i64', v], 5]]]],
                [
                    'if',
                    ['==', ['and', [load, i64, p, 0], 248], 104],
                    [ret, [load, val, p, 16]],
                    [ret, [load, val, p, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_wasm_vref1",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_b_vec_ref", v, ['i64->val', 8]]
        ],
        [
            routine,
            "rt_wasm_match_adt2",
            [[v, val], [vlen, val], [t0, i64], [t1, i64], [ma, val], [mf, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lf, i64, ['val->i64', vlen]]],
                ['if', ['<', lf, 8], ['call-void', "rt_wasm_error_str", mf]],
                [
                    'let',
                    [[tg, i64, ['val->i64', [call, "rt_wasm_vref0", v]]]],
                    [
                        'if',
                        ['==', tg, t0],
                        [progn, ['if', ['!=', lf, 16], ['call-void', "rt_wasm_error_str", ma]], [ret, 1]]
                    ],
                    [
                        'if',
                        ['==', tg, t1],
                        [progn, ['if', ['!=', lf, 16], ['call-void', "rt_wasm_error_str", ma]], [ret, 0]]
                    ],
                    ['call-void', "rt_wasm_error_str", mf],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_wasm_chk_i64",
            [[v, val]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['and', ['val->i64', v], 7], 0], ['call-void', "rt_err_i64_val", v]],
            [ret]
        ],
        [
            routine,
            "rt_wasm_chk_int",
            [[v, val]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['and', ['val->i64', v], 7], 0], ['call-void', "rt_err_not_num"]],
            [ret]
        ],
        [
            routine,
            "rt_wasm_chk_tag_msg",
            [[v, val], [tg, i64], [msg, val]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['and', ['val->i64', v], 7], tg], ['call-void', "rt_wasm_error_str", msg]],
            [ret]
        ],
        [
            routine,
            "rt_wasm_chk_struct",
            [[v, val], [len_fx, i64], [sym, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'and',
                        ['==', ['and', w, 7], 5],
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 104],
                        ['==', [shl, [load, i64, ['i64->ptr', ['-', w, 5]], 8], 3], len_fx],
                        ['==', ['val->i64', [load, val, ['i64->ptr', ['-', w, 5]], 16]], ['val->i64', sym]]
                    ],
                    [ret]
                ],
                ['call-void', "rt_wasm_error_str", [data, "rt_d_msg_type"]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_wasm_chk_adt",
            [[v, val], [lo_w, i64], [hi_w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'and',
                        ['==', ['and', w, 7], 5],
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 104]
                    ],
                    [
                        'let',
                        [[lfx, i64, [shl, [load, i64, ['i64->ptr', ['-', w, 5]], 8], 3]]],
                        [
                            'if',
                            ['>=', lfx, 8],
                            [
                                'let',
                                [[t0, i64, ['val->i64', [load, val, ['i64->ptr', ['-', w, 5]], 16]]]],
                                ['if', ['and', ['==', ['and', t0, 7], 0], ['>=', t0, lo_w], ['<', t0, hi_w]], [ret, lfx]]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_wasm_error_str", [data, "rt_d_msg_type"]],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_wasm_f64_from_num",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 0], [tailcall, "rt_f64_box", ['i64->f64', [sar, w, 3]]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        progn,
                        [
                            'if',
                            ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216],
                            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                        ],
                        [ret, x]
                    ]
                ],
                ['if', ['==', tg, 6], ['let', [[f, f64, [call, "rt_f64_unbox", x]]], [tailcall, "rt_f64_box", f]]],
                ['call-void', "rt_err_not_num"],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_b_error",
            [[argc, i64], [argv, ptr]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let',
                [[av, i64, ['ptr->i64', argv]], [i, i64, 0]],
                ['call-void', "rt_restore_heap_regs"],
                ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
                ['if', ['<=', argc, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_msg_error"]]],
                [
                    while,
                    ['<', i, argc],
                    ['if', ['>', i, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_sp"]]],
                    [
                        'let*',
                        [
                            [a, val, [loadx, val, ['i64->ptr', av], i, 8, 0]],
                            [s, val, ['if', ['==', ['and', ['val->i64', a], 7], 2], a, [call, "rt_b_format_sexp", a]]]
                        ],
                        ['call-void', "rt_write_cstr", 2, s]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
                ['sys-void', exit_group, 1],
                [ret]
            ]
        ],
        [
            routine,
            "rt_err_vsz",
            [[mx, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            [
                'if',
                ['not', ['or', ['==', mx, 33554432], ['==', mx, 134217724], ['==', mx, 268435456]]],
                [tailcall, "rt_prim_oob"]
            ],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_ef_vsz1"]],
            [
                'let',
                [[buf, ptr, [alloca, 16]], [idx, i64, 16], [u, i64, mx]],
                [
                    while,
                    ['!=', u, 0],
                    ['set!', idx, ['-', idx, 1]],
                    [store, i8, buf, idx, [trunc, i8, ['+', [urem, u, 10], 48]]],
                    ['set!', u, [udiv, u, 10]]
                ],
                ['call-void', "rt_write_all", 2, ['+', ['ptr->i64', buf], idx], ['-', 16, idx]]
            ],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_ef_vsz2"]],
            ['sys-void', exit_group, 1],
            [ret]
        ]
    ].

%% Build one subtype branch for `rt_err_i64_msg` when `caps` has `k`, else a no-op.
% local
xa_be_wasm_i64_sub_arms(Spec, Caps, Acc) ->
    case (Spec =:= nil orelse Spec =:= []) of
        true -> lists:reverse(al_cons([ret, [data, "rt_d_msg_i64ty_obj"]], Acc));
        false ->
            E = al_car(Spec),
            xa_be_wasm_i64_sub_arms(
                al_cdr(Spec),
                Caps,
                case al_truthy(maps:get(al_nth(0, E), Caps, nil)) of
                    true -> al_cons(['if', ['==', sub, al_nth(1, E)], [ret, [data, al_nth(2, E)]]], Acc);
                    false -> Acc
                end
            )
    end.

%% Subtype-pruned `rt_err_i64_msg` omitting unconstructible subtype error strings from closed-world `.data`.
% local
xa_be_wasm_diet_err_i64_routine(Caps) ->
    StArm = case (al_truthy(maps:get("has-f64s", Caps, nil)) orelse al_truthy(maps:get("has-i64s", Caps, nil))) of
        true -> [['if', ['or', ['==', sub, 120], ['==', sub, 152]], [ret, [data, "rt_d_msg_i64ty_struct"]]]];
        false -> nil
    end,
    Subs = xa_be_wasm_i64_sub_arms(
        [
            ["has-vec", 104, "rt_d_msg_i64ty_vec"],
            ["has-f32v", 88, "rt_d_msg_i64ty_f32v"],
            ["has-i64v", 136, "rt_d_msg_i64ty_i64v"],
            ["has-map", 168, "rt_d_msg_i64ty_map"],
            ["has-i32v", 184, "rt_d_msg_i64ty_i32v"],
            ["has-slice", 200, "rt_d_msg_i64ty_slice"],
            ["has-f64", 216, "rt_d_msg_i64ty_f64"],
            ["has-u8v", 248, "rt_d_msg_i64ty_u8v"],
            ["has-f64v", 56, "rt_d_msg_i64ty_f64v"],
            ["has-pid", 72, "rt_d_msg_i64ty_pid"]
        ],
        Caps,
        StArm
    ),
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
            case al_truthy(maps:get("has-big", Caps, nil)) of
                true -> ['if', ['==', tg, 6], [ret, [data, "rt_d_msg_i64ovf"]]];
                false -> ['set!', tg, tg]
            end,
            ['if', ['==', tg, 0], [ret, [data, "rt_d_msg_i64ty_int"]]],
            ['if', ['==', tg, 1], [ret, [data, "rt_d_msg_i64ty_pair"]]],
            ['if', ['==', tg, 2], [ret, [data, "rt_d_msg_i64ty_str"]]],
            case al_truthy(maps:get("uses-syms", Caps, nil)) of
                true -> ['if', ['==', tg, 3], [ret, [data, "rt_d_msg_i64ty_sym"]]];
                false -> ['set!', tg, tg]
            end,
            ['if', ['==', tg, 4], [ret, [data, "rt_d_msg_i64ty_fn"]]],
            [
                'if',
                ['==', tg, 5],
                [
                    'if',
                    ['u<', w, 4096],
                    [ret, [data, "rt_d_msg_i64ty_obj"]],
                    ['let' | al_cons([[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]], Subs)]
                ]
            ],
            [ret, [data, "rt_d_msg_i64ty_nil"]]
        ]
    ].

%% Compact Wasm32 `rt_w1d_has_nan` (returns 0 when no float subtypes exist; DAG/cycle-safe compact scan otherwise).
% local
xa_be_wasm_diet_has_nan_routines(HasFlt) ->
    case (not al_truthy(HasFlt)) of
        true ->
            [
                [routine, "rt_w1d_has_nan", [[root_w, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
                [routine, "rt_w1d_eq_self_fast", [[w, i64]], '->', [i64], [attrs, noguard], [ret, 1]]
            ];
        false ->
            [
                [
                    routine,
                    "rt_wasm_nan_vis",
                    [[w, i64], [st, ptr]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let*',
                        [[vp, i64, [load, i64, st, 0]], [vc, i64, [load, i64, st, 8]], [vl, i64, [load, i64, st, 16]]],
                        [
                            'if',
                            ['>=', ['+', vl, vl], vc],
                            [
                                'let*',
                                [
                                    [nc, i64, ['if', ['==', vc, 64], 512, [shl, vc, 1]]],
                                    [nv, i64, [sys, mmap, 0, [shl, nc, 3], 3, 34, -1, 0]]
                                ],
                                ['if', ['or', ['<=', nv, 0], ['u>', nv, -4096]], [ret, -1]],
                                [
                                    'let',
                                    [[j, i64, 0], [nm, i64, ['-', nc, 1]]],
                                    [
                                        while,
                                        ['<', j, vc],
                                        [
                                            'let',
                                            [[k, i64, [loadx, i64, ['i64->ptr', vp], j, 8, 0]]],
                                            [
                                                'if',
                                                ['!=', k, 0],
                                                [
                                                    'let',
                                                    [[sl, i64, ['and', ['*', [shr, k, 3], -7046029254386353131], nm]]],
                                                    [
                                                        while,
                                                        ['!=', [loadx, i64, ['i64->ptr', nv], sl, 8, 0], 0],
                                                        ['set!', sl, ['and', ['+', sl, 1], nm]]
                                                    ],
                                                    [storex, i64, ['i64->ptr', nv], sl, 8, 0, k]
                                                ]
                                            ]
                                        ],
                                        ['set!', j, ['+', j, 1]]
                                    ]
                                ],
                                ['if', ['!=', vc, 64], ['sys-void', munmap, vp, [shl, vc, 3]]],
                                ['set!', vp, nv],
                                ['set!', vc, nc],
                                [store, i64, st, 0, vp],
                                [store, i64, st, 8, vc]
                            ]
                        ],
                        [
                            'let*',
                            [[msk, i64, ['-', vc, 1]], [sl, i64, ['and', ['*', [shr, w, 3], -7046029254386353131], msk]]],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let',
                                    [[e, i64, [loadx, i64, ['i64->ptr', vp], sl, 8, 0]]],
                                    ['if', ['==', e, w], [ret, 1]],
                                    [
                                        'if',
                                        ['==', e, 0],
                                        [progn, [storex, i64, ['i64->ptr', vp], sl, 8, 0, w], [store, i64, st, 16, ['+', vl, 1]], [ret, 0]]
                                    ],
                                    ['set!', sl, ['and', ['+', sl, 1], msk]]
                                ]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_wasm_nan_push",
                    [[w, i64], [st, ptr]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let',
                        [[tg, i64, ['and', w, 7]]],
                        ['if', ['and', ['!=', tg, 1], ['!=', tg, 5]], [ret, 0]],
                        [
                            'let',
                            [[sp, i64, [load, i64, st, 24]], [sc, i64, [load, i64, st, 32]], [sl, i64, [load, i64, st, 40]]],
                            [
                                'if',
                                ['>=', sl, sc],
                                [
                                    'let*',
                                    [
                                        [nc, i64, ['if', ['==', sc, 64], 512, [shl, sc, 1]]],
                                        [ns, i64, [sys, mmap, 0, [shl, nc, 3], 3, 34, -1, 0]]
                                    ],
                                    ['if', ['or', ['<=', ns, 0], ['u>', ns, -4096]], [ret, 1]],
                                    [memcpy, ['i64->ptr', ns], ['i64->ptr', sp], [shl, sl, 3]],
                                    ['if', ['!=', sc, 64], ['sys-void', munmap, sp, [shl, sc, 3]]],
                                    ['set!', sp, ns],
                                    ['set!', sc, nc],
                                    [store, i64, st, 24, sp],
                                    [store, i64, st, 32, sc]
                                ]
                            ],
                            [storex, i64, ['i64->ptr', sp], sl, 8, 0, w],
                            [store, i64, st, 40, ['+', sl, 1]],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_has_nan",
                    [[root_w, i64]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let',
                        [[tg0, i64, ['and', root_w, 7]]],
                        ['if', ['and', ['!=', tg0, 1], ['!=', tg0, 5]], [ret, 0]],
                        [
                            'let*',
                            [[vbuf, ptr, [alloca, 512]], [sbuf, ptr, [alloca, 512]], [st, ptr, [alloca, 48]], [res, i64, 0]],
                            [memset, vbuf, [trunc, i8, 0], 512],
                            [store, i64, st, 0, ['ptr->i64', vbuf]],
                            [store, i64, st, 8, 64],
                            [store, i64, st, 16, 0],
                            [store, i64, st, 24, ['ptr->i64', sbuf]],
                            [store, i64, st, 32, 64],
                            [store, i64, st, 40, 1],
                            [store, i64, sbuf, 0, root_w],
                            [
                                while,
                                ['>', [load, i64, st, 40], 0],
                                [
                                    'let*',
                                    [
                                        [sl, i64, ['-', [load, i64, st, 40], 1]],
                                        [cur, i64, [loadx, i64, ['i64->ptr', [load, i64, st, 24]], sl, 8, 0]],
                                        [tg, i64, ['and', cur, 7]]
                                    ],
                                    [store, i64, st, 40, sl],
                                    [
                                        'if',
                                        ['==', tg, 1],
                                        [
                                            'let',
                                            [[vr, i64, [call, "rt_wasm_nan_vis", cur, st]]],
                                            ['if', ['<', vr, 0], [progn, ['set!', res, 4], [break]]],
                                            [
                                                'if',
                                                ['==', vr, 0],
                                                [
                                                    'let',
                                                    [[pp, ptr, ['i64->ptr', ['-', cur, 1]]]],
                                                    [
                                                        'if',
                                                        [
                                                            'or',
                                                            ['!=', [call, "rt_wasm_nan_push", [load, i64, pp, 16], st], 0],
                                                            ['!=', [call, "rt_wasm_nan_push", [load, i64, pp, 8], st], 0]
                                                        ],
                                                        [progn, ['set!', res, 4], [break]]
                                                    ]
                                                ]
                                            ]
                                        ],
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
                                                        ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['or', ['==', sub, 56], ['==', sub, 88], ['==', sub, 120]],
                                                        [
                                                            'let',
                                                            [[vr, i64, [call, "rt_wasm_nan_vis", cur, st]]],
                                                            ['if', ['<', vr, 0], [progn, ['set!', res, 4], [break]]],
                                                            [
                                                                'if',
                                                                ['==', vr, 0],
                                                                [
                                                                    'let',
                                                                    [
                                                                        [n, i64, ['if', ['==', sub, 120], [shr, ['-', [shr, hdr, 8], 16], 3], [load, i64, op, 8]]],
                                                                        [k, i64, 0]
                                                                    ],
                                                                    [
                                                                        'if',
                                                                        ['and', ['==', sub, 120], ['!=', [call, "rt_wasm_nan_push", [load, i64, op, 8], st], 0]],
                                                                        [progn, ['set!', res, 4], [break]]
                                                                    ],
                                                                    [
                                                                        while,
                                                                        ['<', k, n],
                                                                        [
                                                                            'let',
                                                                            [
                                                                                [
                                                                                    fv,
                                                                                    f64,
                                                                                    ['if', ['==', sub, 88], ['f32->f64', [loadx, f32, op, k, 4, 16]], [loadx, f64, op, k, 8, 16]]
                                                                                ]
                                                                            ],
                                                                            ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                                                                        ],
                                                                        ['set!', k, ['+', k, 1]]
                                                                    ],
                                                                    ['if', ['!=', res, 0], [break]]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            'if',
                                                            ['==', sub, 168],
                                                            [
                                                                'let',
                                                                [[rh, i64, [load, i64, op, 16]]],
                                                                [
                                                                    'if',
                                                                    ['and', ['>', [load, i64, op, 8], 0], ['!=', rh, 7]],
                                                                    ['if', ['!=', [call, "rt_wasm_nan_push", rh, st], 0], [progn, ['set!', res, 4], [break]]]
                                                                ]
                                                            ],
                                                            [
                                                                'if',
                                                                ['or', ['==', sub, 104], ['==', sub, 232]],
                                                                [
                                                                    'let',
                                                                    [[vr, i64, [call, "rt_wasm_nan_vis", cur, st]]],
                                                                    ['if', ['<', vr, 0], [progn, ['set!', res, 4], [break]]],
                                                                    [
                                                                        'if',
                                                                        ['==', vr, 0],
                                                                        [
                                                                            'let',
                                                                            [
                                                                                [n, i64, ['if', ['==', sub, 104], [load, i64, op, 8], [shr, ['-', [shr, hdr, 8], 16], 3]]],
                                                                                [k, i64, 0]
                                                                            ],
                                                                            [
                                                                                while,
                                                                                ['<', k, n],
                                                                                [
                                                                                    'if',
                                                                                    ['!=', [call, "rt_wasm_nan_push", [loadx, i64, op, k, 8, 16], st], 0],
                                                                                    [progn, ['set!', res, 4], [break]]
                                                                                ],
                                                                                ['set!', k, ['+', k, 1]]
                                                                            ],
                                                                            ['if', ['!=', res, 0], [break]]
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
                                'if',
                                ['!=', [load, i64, st, 8], 64],
                                ['sys-void', munmap, [load, i64, st, 0], [shl, [load, i64, st, 8], 3]]
                            ],
                            [
                                'if',
                                ['!=', [load, i64, st, 32], 64],
                                ['sys-void', munmap, [load, i64, st, 24], [shl, [load, i64, st, 32], 3]]
                            ],
                            ['if', ['==', res, 4], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]],
                            [ret, res]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_eq_self_fast",
                    [[w, i64]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let',
                        [[tg, i64, ['and', w, 7]]],
                        ['if', ['and', ['!=', tg, 1], ['!=', tg, 5]], [ret, 1]],
                        [ret, ['if', ['==', [call, "rt_w1d_has_nan", w], 0], 1, 0]]
                    ]
                ]
            ]
    end.

%% Prepend `form` to `acc` when `cond-p` holds and runtime routine `rnm` exists in `rt-set`.
% local
xa_be_wasm_diet_arm(CondP, RtSet, Rnm, Form, Acc) ->
    case (al_truthy(CondP) andalso (not al_null(maps:get(Rnm, RtSet, nil)))) of
        true -> al_cons(Form, Acc);
        false -> Acc
    end.

%% Build a subtype-guarded `rt_w1d_fmt_tag_len` arm when `cap-k` is set in `caps`, else a no-op.
% local
xa_be_wasm_diet_fmt_tag_arm(Caps, CapK, SubId, PfxLbl, Off) ->
    case al_truthy(maps:get(CapK, Caps, nil)) of
        true ->
            [
                'if',
                ['==', sub, SubId],
                [tailcall, "rt_w1d_fmt_tag_len", [data, PfxLbl], [load, i64, ['i64->ptr', op_i], Off]]
            ];
        false -> ['set!', sub, sub]
    end.

%% Subtype-pruned `rt_b_put` omitting unreachable typed-vector / map arms proven unconstructible in `caps`.
% local
xa_be_wasm_diet_put_routine(Caps, RtSet) ->
    A0 = xa_be_wasm_diet_arm(
        maps:get("has-u8v", Caps, nil),
        RtSet,
        "rt_b_u8_vec_set",
        ['if', ['==', sub, 248], [tailcall, "rt_b_u8_vec_set", col, k, v]],
        nil
    ),
    A1 = xa_be_wasm_diet_arm(
        maps:get("has-i32v", Caps, nil),
        RtSet,
        "rt_b_i32_vec_set",
        ['if', ['==', sub, 184], [tailcall, "rt_b_i32_vec_set", col, k, v]],
        A0
    ),
    A2 = xa_be_wasm_diet_arm(
        maps:get("has-f32v", Caps, nil),
        RtSet,
        "rt_b_f32_vec_set",
        ['if', ['==', sub, 88], [tailcall, "rt_b_f32_vec_set", col, k, v]],
        A1
    ),
    A3 = xa_be_wasm_diet_arm(
        maps:get("has-f64v", Caps, nil),
        RtSet,
        "rt_b_f64_vec_set",
        ['if', ['==', sub, 56], [tailcall, "rt_b_f64_vec_set", col, k, v]],
        A2
    ),
    A4 = xa_be_wasm_diet_arm(
        maps:get("has-i64v", Caps, nil),
        RtSet,
        "rt_b_i64_vec_set",
        ['if', ['==', sub, 136], [tailcall, "rt_b_i64_vec_set", col, k, v]],
        A3
    ),
    A5 = xa_be_wasm_diet_arm(
        case maps:get("has-vec", Caps, nil) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case maps:get("has-f64s", Caps, nil) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        maps:get("has-i64s", Caps, nil)
                end
        end,
        RtSet,
        "rt_b_vec_set",
        [
            'if',
            ['or', ['==', sub, 104], ['==', sub, 120], ['==', sub, 152]],
            [tailcall, "rt_b_vec_set", col, k, v]
        ],
        A4
    ),
    A6 = xa_be_wasm_diet_arm(
        maps:get("has-map", Caps, nil),
        RtSet,
        "rt_w1d_map_put_unchecked",
        ['if', ['==', sub, 168], [tailcall, "rt_w1d_map_put_unchecked", col, k, v]],
        A5
    ),
    [
        routine,
        "rt_b_put",
        [[col, val], [k, val], [v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [[w, i64, ['val->i64', col]], [tg, i64, ['and', w, 7]]],
            case (A6 =:= nil orelse A6 =:= []) of
                true -> ['set!', tg, tg];
                false ->
                    [
                        'if',
                        ['==', tg, 5],
                        ['let' | al_cons([[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]], A6)]
                    ]
            end,
            [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_put"], w]
        ]
    ].

%% Subtype-pruned `rt_b_at` omitting unreachable typed-vector / slice / raw-struct arms proven unconstructible in `caps`.
% local
xa_be_wasm_diet_at_routine(Caps, RtSet) ->
    A0 = xa_be_wasm_diet_arm(
        maps:get("has-u8v", Caps, nil),
        RtSet,
        "rt_b_u8_vec_ref",
        ['if', ['==', sub, 248], [tailcall, "rt_b_u8_vec_ref", col, idx]],
        nil
    ),
    A1 = xa_be_wasm_diet_arm(
        maps:get("has-i32v", Caps, nil),
        RtSet,
        "rt_b_i32_vec_ref",
        ['if', ['==', sub, 184], [tailcall, "rt_b_i32_vec_ref", col, idx]],
        A0
    ),
    A2 = xa_be_wasm_diet_arm(
        maps:get("has-f32v", Caps, nil),
        RtSet,
        "rt_b_f32_vec_ref",
        ['if', ['==', sub, 88], [tailcall, "rt_b_f32_vec_ref", col, idx]],
        A1
    ),
    A3 = xa_be_wasm_diet_arm(
        maps:get("has-f64v", Caps, nil),
        RtSet,
        "rt_b_f64_vec_ref",
        ['if', ['==', sub, 56], [tailcall, "rt_b_f64_vec_ref", col, idx]],
        A2
    ),
    A4 = xa_be_wasm_diet_arm(
        maps:get("has-i64v", Caps, nil),
        RtSet,
        "rt_b_i64_vec_ref",
        ['if', ['==', sub, 136], [tailcall, "rt_b_i64_vec_ref", col, idx]],
        A3
    ),
    A5 = xa_be_wasm_diet_arm(
        maps:get("has-slice", Caps, nil),
        RtSet,
        "rt_b_slice_ref",
        ['if', ['==', sub, 200], [tailcall, "rt_b_slice_ref", col, idx]],
        A4
    ),
    A6 = xa_be_wasm_diet_arm(
        maps:get("has-i64s", Caps, nil),
        RtSet,
        "rt_w1d_raws_at",
        ['if', ['==', sub, 152], [tailcall, "rt_w1d_raws_at", col, idx, 1]],
        A5
    ),
    A7 = xa_be_wasm_diet_arm(
        maps:get("has-f64s", Caps, nil),
        RtSet,
        "rt_w1d_raws_at",
        ['if', ['==', sub, 120], [tailcall, "rt_w1d_raws_at", col, idx, 0]],
        A6
    ),
    A8 = xa_be_wasm_diet_arm(
        maps:get("has-vec", Caps, nil),
        RtSet,
        "rt_b_vec_ref",
        ['if', ['==', sub, 104], [tailcall, "rt_b_vec_ref", col, idx]],
        A7
    ),
    [
        routine,
        "rt_b_at",
        [[col, val], [idx, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [[w, i64, ['val->i64', col]], [tg, i64, ['and', w, 7]]],
            ['if', ['==', tg, 2], [tailcall, "rt_b_char_code_at", col, idx]],
            ['if', ['or', ['==', tg, 1], ['==', w, 7]], [tailcall, "rt_b_nth", idx, col]],
            case (A8 =:= nil orelse A8 =:= []) of
                true -> ['set!', tg, tg];
                false ->
                    [
                        'if',
                        ['==', tg, 5],
                        ['let' | al_cons([[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]], A8)]
                    ]
            end,
            [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_at"], w]
        ]
    ].

%% Subtype-pruned `rt_b_str` omitting `rt_b_f64_to_str` and `rt_b_slice_to_string` when unconstructible.
% local
xa_be_wasm_diet_str_routine(Caps, RtSet) ->
    A0 = xa_be_wasm_diet_arm(
        maps:get("has-f64", Caps, nil),
        RtSet,
        "rt_b_f64_to_str",
        ['if', ['==', sub, 216], [tailcall, "rt_b_f64_to_str", x]],
        nil
    ),
    A1 = xa_be_wasm_diet_arm(
        maps:get("has-slice", Caps, nil),
        RtSet,
        "rt_b_slice_to_string",
        ['if', ['==', sub, 200], [tailcall, "rt_b_slice_to_string", x]],
        A0
    ),
    [
        routine,
        "rt_b_str",
        [[x, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
            ['if', ['==', tg, 2], [ret, x]],
            ['if', ['or', ['==', tg, 0], ['==', tg, 6]], [tailcall, "rt_b_number_to_string", x]],
            ['if', ['or', ['==', tg, 3], ['==', w, 7]], [tailcall, "rt_b_symbol_to_string", x]],
            case (A1 =:= nil orelse A1 =:= []) of
                true -> ['set!', tg, tg];
                false ->
                    [
                        'if',
                        ['==', tg, 5],
                        ['let' | al_cons([[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]], A1)]
                    ]
            end,
            [tailcall, "rt_b_format_sexp", x]
        ]
    ].

%% Subtype-pruned `rt_w1d_fmt_inner` omitting unreachable float, symbol, slice, typed-vec, map, pid, and vec arms.
% local
xa_be_wasm_diet_fmt_inner_routine(Caps, RtSet) ->
    Noop = ['set!', sub, sub],
    F64Arm = case (al_truthy(maps:get("has-f64", Caps, nil)) andalso
        (not al_null(maps:get("rt_b_f64_to_str", RtSet, nil)))) of
        true -> ['if', ['==', sub, 216], [ret, ['call-rt', "rt_b_f64_to_str", x]]];
        false -> Noop
    end,
    SymArm = case al_truthy(maps:get("uses-syms", Caps, nil)) of
        true -> ['if', ['==', tg, 3], [tailcall, "rt_w1d_fmt_sym", x]];
        false -> ['set!', tg, tg]
    end,
    SlcArm = case al_truthy(maps:get("has-slice", Caps, nil)) of
        true -> ['if', ['==', sub, 200], [tailcall, "rt_w1d_quote_bytes", x, 1]];
        false -> Noop
    end,
    MapArm = xa_be_wasm_diet_fmt_tag_arm(Caps, "has-map", 168, "rt_d_fmt_map_pfx", 8),
    I64vArm = xa_be_wasm_diet_fmt_tag_arm(Caps, "has-i64v", 136, "rt_d_fmt_i64v_pfx", 8),
    F64vArm = xa_be_wasm_diet_fmt_tag_arm(Caps, "has-f64v", 56, "rt_d_fmt_f64v_pfx", 8),
    F32vArm = xa_be_wasm_diet_fmt_tag_arm(Caps, "has-f32v", 88, "rt_d_fmt_f32v_pfx", 8),
    I32vArm = xa_be_wasm_diet_fmt_tag_arm(Caps, "has-i32v", 184, "rt_d_fmt_i32v_pfx", 8),
    U8vArm = xa_be_wasm_diet_fmt_tag_arm(Caps, "has-u8v", 248, "rt_d_fmt_u8v_pfx", 8),
    PidArm = case al_truthy(maps:get("has-pid", Caps, nil)) of
        true ->
            [
                'if',
                ['==', sub, 72],
                [
                    'let*',
                    [
                        [pv, i64, [load, i64, ['i64->ptr', op_i], 8]],
                        [ns, val, [call, "rt_w1d_u64_to_str", [shr, pv, 32]]],
                        [ls, val, [call, "rt_w1d_u64_to_str", ['and', pv, 4294967295]]],
                        [s1, val, [call, "rt_str_append2", [data, "rt_d_fmt_pid_pfx"], ns]],
                        [s2, val, [call, "rt_str_append2", s1, [data, "rt_d_fmt_dotch"]]],
                        [s3, val, [call, "rt_str_append2", s2, ls]]
                    ],
                    [tailcall, "rt_str_append2", s3, [data, "rt_d_fmt_gt"]]
                ]
            ];
        false -> Noop
    end,
    EbArm = xa_be_wasm_diet_fmt_tag_arm(Caps, "has-ext-bytes", 64, "rt_d_fmt_eb_pfx", 24),
    MbArm = case al_truthy(maps:get("has-mut-bytes", Caps, nil)) of
        true -> ['if', ['==', sub, 96], [ret, [data, "rt_d_fmt_mb"]]];
        false -> Noop
    end,
    VecArm = case al_truthy(maps:get("has-vec", Caps, nil)) of
        true ->
            [
                'if',
                ['==', sub, 104],
                [
                    'let',
                    [
                        [n, i64, [load, i64, ['i64->ptr', op_i], 8]],
                        [rchunks, val, [call, "rt_b_cons", [data, "rt_d_vec_open"], [nil]]],
                        [tot, i64, 2],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, n],
                        [
                            'if',
                            ['>', i, 0],
                            [
                                progn,
                                ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_sp"], rchunks]],
                                ['set!', tot, ['+', tot, 1]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', x], 5]], i, 8, 16]],
                                [es, val, [call, "rt_b_format_sexp", el]]
                            ],
                            ['set!', rchunks, [call, "rt_b_cons", es, rchunks]],
                            ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', es], 2]], 8]]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_rparen"], rchunks]],
                    [tailcall, "rt_w1d_join_rev_chunks", rchunks, ['+', tot, 1]]
                ]
            ];
        false -> Noop
    end,
    RawsArm = case ((al_truthy(maps:get("has-f64s", Caps, nil)) orelse al_truthy(maps:get("has-i64s", Caps, nil))) andalso
        (not al_null(maps:get("rt_w1d_i64_to_val", RtSet, nil)))) of
        true ->
            [
                'if',
                ['or', ['==', sub, 120], ['==', sub, 152]],
                [
                    'let',
                    [
                        [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]],
                        [rchunks, val, [call, "rt_b_cons", [data, "rt_d_vec_open"], [nil]]],
                        [tot, i64, 2],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, n],
                        [
                            'if',
                            ['>', i, 0],
                            [
                                progn,
                                ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_sp"], rchunks]],
                                ['set!', tot, ['+', tot, 1]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [oc, i64, ['-', ['val->i64', x], 5]],
                                [
                                    el,
                                    val,
                                    [
                                        'if',
                                        ['==', i, 0],
                                        [load, val, ['i64->ptr', oc], 8],
                                        case (al_truthy(maps:get("has-f64s", Caps, nil)) andalso
                                            (not al_null(maps:get("rt_f64_box", RtSet, nil)))) of
                                            true ->
                                                [
                                                    'if',
                                                    ['==', sub, 120],
                                                    [call, "rt_f64_box", [loadx, f64, ['i64->ptr', oc], i, 8, 8]],
                                                    [call, "rt_w1d_i64_to_val", [loadx, i64, ['i64->ptr', oc], i, 8, 8]]
                                                ];
                                            false -> [call, "rt_w1d_i64_to_val", [loadx, i64, ['i64->ptr', oc], i, 8, 8]]
                                        end
                                    ]
                                ],
                                [es, val, [call, "rt_b_format_sexp", el]]
                            ],
                            ['set!', rchunks, [call, "rt_b_cons", es, rchunks]],
                            ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', es], 2]], 8]]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_rparen"], rchunks]],
                    [tailcall, "rt_w1d_join_rev_chunks", rchunks, ['+', tot, 1]]
                ]
            ];
        false -> Noop
    end,
    [
        routine,
        "rt_w1d_fmt_inner",
        [[x, val]],
        '->',
        [val],
        [
            'let*',
            [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
            ['if', ['==', w, 7], [ret, [data, "rt_d_nil"]]],
            ['if', ['==', w, ['val->i64', ['$alien:sym:true']]], [ret, [data, "rt_d_t"]]],
            ['if', ['or', ['==', tg, 0], ['==', tg, 6]], [tailcall, "rt_b_number_to_string", x]],
            ['if', ['==', tg, 2], [tailcall, "rt_w1d_quote_bytes", x, 0]],
            SymArm,
            ['if', ['==', tg, 4], [ret, [data, "rt_d_clo_str"]]],
            ['if', ['==', tg, 1], [tailcall, "rt_w1d_fmt_list", x]],
            [
                'if',
                ['==', tg, 5],
                [
                    'let*',
                    [
                        [op_i, i64, ['-', w, 5]],
                        [hdr, i64, [load, i64, ['i64->ptr', op_i], 0]],
                        [sub, i64, ['and', hdr, 248]]
                    ],
                    F64Arm,
                    SlcArm,
                    MapArm,
                    I64vArm,
                    F64vArm,
                    F32vArm,
                    I32vArm,
                    U8vArm,
                    ['if', ['==', sub, 176], [ret, [data, "rt_d_fmt_fut"]]],
                    EbArm,
                    MbArm,
                    PidArm,
                    VecArm,
                    RawsArm
                ]
            ],
            [ret, [data, "rt_d_obj_str"]]
        ]
    ].

%% Build one zero-float stub routine `(a val) (b val) -> val` raising `rt_err_not_num`.
% local
xa_be_wasm_diet_no_f64_one(Nm) ->
    [
        routine,
        Nm,
        [[a, val], [b, val]],
        '->',
        [val],
        [attrs, noguard],
        ['call-void', "rt_err_not_num"],
        [ret, [nil]]
    ].

%% Zero-float stubs for `rt_b_f64_{add,sub,mul,div}` when `has-f64` is provably false.
% local
xa_be_wasm_diet_no_f64_arith(RtSet) ->
    R0 = case (not al_null(maps:get("rt_b_f64_div", RtSet, nil))) of
        true -> [xa_be_wasm_diet_no_f64_one("rt_b_f64_div")];
        false -> nil
    end,
    R1 = case (not al_null(maps:get("rt_b_f64_mul", RtSet, nil))) of
        true -> al_cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_mul"), R0);
        false -> R0
    end,
    R2 = case (not al_null(maps:get("rt_b_f64_sub", RtSet, nil))) of
        true -> al_cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_sub"), R1);
        false -> R1
    end,
    case (not al_null(maps:get("rt_b_f64_add", RtSet, nil))) of
        true -> al_cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_add"), R2);
        false -> R2
    end.

%% Compact HAMT map entrypoints delegating to the generic `rt_w1d_map_put_slow` / `rt_w1d_map_find_slow` routines,
%% dropping ~16 KiB of duplicated 2-level unrolled native-x64 HAMT specializations while keeping exact semantics.
% local
xa_be_wasm_diet_hamt_routines(RtSet) ->
    HasErr = (not al_null(maps:get("rt_w1d_err_not_map_val", RtSet, nil))),
    P0 = case (al_truthy(HasErr) andalso (not al_null(maps:get("rt_w1d_map_put_slow", RtSet, nil)))) of
        true ->
            [
                [
                    routine,
                    "rt_w1d_map_put_unchecked",
                    [[m, val], [k, val], [v, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [tailcall, "rt_w1d_map_put_slow", m, k, v]
                ],
                [
                    routine,
                    "rt_b_map_put",
                    [[m, val], [k, val], [v, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[w, i64, ['val->i64', m]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['and', w, 7], 5],
                                ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 168]
                            ],
                            [tailcall, "rt_w1d_err_not_map_val"]
                        ],
                        [tailcall, "rt_w1d_map_put_slow", m, k, v]
                    ]
                ],
                [
                    routine,
                    "rt_fbip_map_put",
                    [[m, val], [k, val], [v, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [tailcall, "rt_b_map_put", m, k, v]
                ]
            ];
        false -> nil
    end,
    G0 = case (al_truthy(HasErr) andalso (not al_null(maps:get("rt_w1d_map_find_slow", RtSet, nil)))) of
        true ->
            [
                [
                    routine,
                    "rt_b_map_get_raw",
                    [[m, val], [k, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[r, val, [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                        ['if', ['==', ['val->i64', r], 7], [ret, [nil]]],
                        [tailcall, "rt_w1d_map_find_slow", r, k, 1]
                    ]
                ],
                [
                    routine,
                    "rt_b_map_has_raw",
                    [[m, val], [k, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[r, val, [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                        ['if', ['==', ['val->i64', r], 7], [ret, [nil]]],
                        [tailcall, "rt_w1d_map_find_slow", r, k, 2]
                    ]
                ],
                [
                    routine,
                    "rt_b_map_get",
                    [[m, val], [k, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[w, i64, ['val->i64', m]]],
                        [
                            'if',
                            ['or', ['!=', ['and', w, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 168]],
                            [tailcall, "rt_w1d_err_not_map_val"]
                        ],
                        [tailcall, "rt_b_map_get_raw", m, k]
                    ]
                ],
                [
                    routine,
                    "rt_b_map_has",
                    [[m, val], [k, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[w, i64, ['val->i64', m]]],
                        [
                            'if',
                            ['or', ['!=', ['and', w, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 168]],
                            [tailcall, "rt_w1d_err_not_map_val"]
                        ],
                        [tailcall, "rt_b_map_has_raw", m, k]
                    ]
                ]
            ];
        false -> nil
    end,
    xa_append_fast(P0, G0).

%% Build one typed-vector comparison arm for `rt_w1d_key_cmp_atom` (gated on `cap-k` in `caps`).
% local
xa_be_wasm_diet_cmp_vec_arm(Caps, CapK, Rank, Step) ->
    case (not al_truthy(maps:get(CapK, Caps, nil))) of
        true -> ['set!', ra, ra];
        false ->
            [
                'if',
                ['==', ra, Rank],
                [
                    'let*',
                    [
                        [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                        [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                        [la, i64, [load, i64, oa, 8]],
                        [lb, i64, [load, i64, ob, 8]]
                    ],
                    ['if', ['<', la, lb], [ret, -1]],
                    ['if', ['>', la, lb], [ret, 1]],
                    ['let', [[i, i64, 0]], [while, ['<', i, la], Step, ['set!', i, ['+', i, 1]]]],
                    [ret, 0]
                ]
            ]
    end.

%% Subtype-pruned `rt_w1d_key_cmp_atom` omitting unconstructible vector/slice/float/symbol arms and avoiding `rt_b_str`
%% on rank-10 atoms when `has-pid` is false (`#<fn>` < `#<future>` < `#<obj>` matches `rt_b_str` order exactly).
% local
xa_be_wasm_diet_key_cmp_atom_routine(Caps) ->
    Noop = ['set!', ra, ra],
    [
        routine,
        "rt_w1d_key_cmp_atom",
        [[a, val], [b, val], [ra, i64]],
        '->',
        [i64],
        ['if', ['==', ra, 0], [tailcall, "rt_w1d_cmp_num", a, b]],
        case al_truthy(maps:get("has-f64", Caps, nil)) of
            true ->
                [
                    'if',
                    ['==', ra, 1],
                    [
                        tailcall,
                        "rt_w1d_cmp_f64",
                        [load, f64, ['i64->ptr', ['-', ['val->i64', a], 5]], 8],
                        [load, f64, ['i64->ptr', ['-', ['val->i64', b], 5]], 8]
                    ]
                ];
            false -> Noop
        end,
        ['if', ['==', ra, 2], [tailcall, "rt_w1d_cmp_str", a, b]],
        case al_truthy(maps:get("uses-syms", Caps, nil)) of
            true ->
                [
                    'if',
                    ['==', ra, 3],
                    [
                        'let',
                        [[sa, val, [call, "rt_b_symbol_to_string", a]], [sb, val, [call, "rt_b_symbol_to_string", b]]],
                        [tailcall, "rt_w1d_cmp_str", sa, sb]
                    ]
                ];
            false -> Noop
        end,
        ['if', ['==', ra, 4], [ret, 0]],
        case al_truthy(maps:get("has-slice", Caps, nil)) of
            true ->
                [
                    'if',
                    ['==', ra, 8],
                    [
                        'let*',
                        [
                            [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                            [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                            [sa, val, [load, val, oa, 8]],
                            [sb, val, [load, val, ob, 8]]
                        ],
                        [
                            tailcall,
                            "rt_w1d_cmp_bytes",
                            ['+', ['-', ['val->i64', sa], 2], ['+', 16, [load, i64, oa, 16]]],
                            [load, i64, oa, 24],
                            ['+', ['-', ['val->i64', sb], 2], ['+', 16, [load, i64, ob, 16]]],
                            [load, i64, ob, 24]
                        ]
                    ]
                ];
            false -> Noop
        end,
        xa_be_wasm_diet_cmp_vec_arm(
            Caps,
            "has-i64v",
            9,
            [
                'let',
                [[va, i64, [loadx, i64, oa, i, 8, 16]], [vb, i64, [loadx, i64, ob, i, 8, 16]]],
                ['if', ['<', va, vb], [ret, -1]],
                ['if', ['>', va, vb], [ret, 1]]
            ]
        ),
        xa_be_wasm_diet_cmp_vec_arm(
            Caps,
            "has-f64v",
            11,
            [
                'let',
                [[cf, i64, [call, "rt_w1d_cmp_f64", [loadx, f64, oa, i, 8, 16], [loadx, f64, ob, i, 8, 16]]]],
                ['if', ['!=', cf, 0], [ret, cf]]
            ]
        ),
        xa_be_wasm_diet_cmp_vec_arm(
            Caps,
            "has-f32v",
            12,
            [
                'let',
                [
                    [
                        cf,
                        i64,
                        [
                            call,
                            "rt_w1d_cmp_f64",
                            ['f32->f64', [loadx, f32, oa, i, 4, 16]],
                            ['f32->f64', [loadx, f32, ob, i, 4, 16]]
                        ]
                    ]
                ],
                ['if', ['!=', cf, 0], [ret, cf]]
            ]
        ),
        xa_be_wasm_diet_cmp_vec_arm(
            Caps,
            "has-i32v",
            13,
            [
                'let',
                [
                    [va, i64, [sext, i64, [loadx, i32, oa, i, 4, 16]]],
                    [vb, i64, [sext, i64, [loadx, i32, ob, i, 4, 16]]]
                ],
                ['if', ['<', va, vb], [ret, -1]],
                ['if', ['>', va, vb], [ret, 1]]
            ]
        ),
        xa_be_wasm_diet_cmp_vec_arm(
            Caps,
            "has-u8v",
            14,
            [
                'let',
                [
                    [va, i64, [zext, i64, [loadx, i8, oa, i, 1, 16]]],
                    [vb, i64, [zext, i64, [loadx, i8, ob, i, 1, 16]]]
                ],
                ['if', ['<', va, vb], [ret, -1]],
                ['if', ['>', va, vb], [ret, 1]]
            ]
        ),
        case al_truthy(maps:get("has-pid", Caps, nil)) of
            true ->
                [
                    'let*',
                    [[sa, val, [call, "rt_b_str", a]], [sb, val, [call, "rt_b_str", b]]],
                    [tailcall, "rt_w1d_cmp_str", sa, sb]
                ];
            false ->
                [
                    'let*',
                    [
                        [wa, i64, ['val->i64', a]],
                        [wb, i64, ['val->i64', b]],
                        [ta, i64, ['and', wa, 7]],
                        [tb, i64, ['and', wb, 7]],
                        [
                            ka,
                            i64,
                            [
                                'if',
                                ['==', ta, 4],
                                0,
                                [
                                    'if',
                                    ['and', ['==', ta, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 176]],
                                    1,
                                    2
                                ]
                            ]
                        ],
                        [
                            kb,
                            i64,
                            [
                                'if',
                                ['==', tb, 4],
                                0,
                                [
                                    'if',
                                    ['and', ['==', tb, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 176]],
                                    1,
                                    2
                                ]
                            ]
                        ]
                    ],
                    [ret, ['if', ['<', ka, kb], -1, ['if', ['>', ka, kb], 1, 0]]]
                ]
        end
    ].

%% Compact Wasm32 f32 dot/sum kernels without software FMA, preserving exact 16-acc tiled reduction parity for m >= 8.
%% Exact IEEE-754 parity: f32->f64(a)*f32->f64(b) has at most 48 significand bits (exact in f64), so fadd(fmul) == fma.
% local
xa_be_wasm_diet_f32_dot_routines() ->
    [
        [
            routine,
            "rt_w1d_f32_red_chunk",
            [[a, val], [b, val], [start, i64], [m, i64], [has_avx, i64], [dot, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [
                    [pa, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', a], 5], 16], [shl, start, 2]]]],
                    [pb, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', b], 5], 16], [shl, start, 2]]]],
                    [k, i64, 0],
                    [acc, f64, [f, 0.0]]
                ],
                [
                    'if',
                    ['>=', m, 8],
                    [
                        'let',
                        [[ys, ptr, [alloca, 128]], [lim16, i64, ['and', m, -16]], [j, i64, 0]],
                        [while, ['<', j, 16], [storex, i64, ys, j, 8, 0, 0], ['set!', j, ['+', j, 1]]],
                        [
                            while,
                            ['<', k, lim16],
                            ['set!', j, 0],
                            [
                                'if',
                                ['!=', dot, 0],
                                [
                                    while,
                                    ['<', j, 16],
                                    [
                                        storex,
                                        f64,
                                        ys,
                                        j,
                                        8,
                                        0,
                                        [
                                            fadd,
                                            [fmul, ['f32->f64', [loadx, f32, pa, j, 4, 0]], ['f32->f64', [loadx, f32, pb, j, 4, 0]]],
                                            [loadx, f64, ys, j, 8, 0]
                                        ]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ],
                                [
                                    while,
                                    ['<', j, 16],
                                    [
                                        storex,
                                        f64,
                                        ys,
                                        j,
                                        8,
                                        0,
                                        [fadd, [loadx, f64, ys, j, 8, 0], ['f32->f64', [loadx, f32, pa, j, 4, 0]]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ],
                            ['set!', pa, ['ptr+', pa, 64]],
                            ['set!', pb, ['ptr+', pb, 64]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        [
                            'let',
                            [
                                [
                                    y0,
                                    f64,
                                    [
                                        fadd,
                                        [fadd, [load, f64, ys, 0], [load, f64, ys, 32]],
                                        [fadd, [load, f64, ys, 64], [load, f64, ys, 96]]
                                    ]
                                ],
                                [
                                    y1,
                                    f64,
                                    [
                                        fadd,
                                        [fadd, [load, f64, ys, 8], [load, f64, ys, 40]],
                                        [fadd, [load, f64, ys, 72], [load, f64, ys, 104]]
                                    ]
                                ],
                                [
                                    y2,
                                    f64,
                                    [
                                        fadd,
                                        [fadd, [load, f64, ys, 16], [load, f64, ys, 48]],
                                        [fadd, [load, f64, ys, 80], [load, f64, ys, 112]]
                                    ]
                                ],
                                [
                                    y3,
                                    f64,
                                    [
                                        fadd,
                                        [fadd, [load, f64, ys, 24], [load, f64, ys, 56]],
                                        [fadd, [load, f64, ys, 88], [load, f64, ys, 120]]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', dot, 0],
                                [
                                    while,
                                    ['<=', ['+', k, 4], m],
                                    ['set!', y0, [fadd, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]], y0]],
                                    ['set!', y1, [fadd, [fmul, ['f32->f64', [load, f32, pa, 4]], ['f32->f64', [load, f32, pb, 4]]], y1]],
                                    ['set!', y2, [fadd, [fmul, ['f32->f64', [load, f32, pa, 8]], ['f32->f64', [load, f32, pb, 8]]], y2]],
                                    [
                                        'set!',
                                        y3,
                                        [fadd, [fmul, ['f32->f64', [load, f32, pa, 12]], ['f32->f64', [load, f32, pb, 12]]], y3]
                                    ],
                                    ['set!', pa, ['ptr+', pa, 16]],
                                    ['set!', pb, ['ptr+', pb, 16]],
                                    ['set!', k, ['+', k, 4]]
                                ],
                                [
                                    while,
                                    ['<=', ['+', k, 4], m],
                                    ['set!', y0, [fadd, y0, ['f32->f64', [load, f32, pa, 0]]]],
                                    ['set!', y1, [fadd, y1, ['f32->f64', [load, f32, pa, 4]]]],
                                    ['set!', y2, [fadd, y2, ['f32->f64', [load, f32, pa, 8]]]],
                                    ['set!', y3, [fadd, y3, ['f32->f64', [load, f32, pa, 12]]]],
                                    ['set!', pa, ['ptr+', pa, 16]],
                                    ['set!', k, ['+', k, 4]]
                                ]
                            ],
                            ['set!', acc, [fadd, [fadd, [fadd, [fadd, acc, y0], y1], y2], y3]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', dot, 0],
                    [
                        while,
                        ['<', k, m],
                        [
                            'set!',
                            acc,
                            [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                        ],
                        ['set!', pa, ['ptr+', pa, 4]],
                        ['set!', pb, ['ptr+', pb, 4]],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [
                        while,
                        ['<', k, m],
                        ['set!', acc, [fadd, acc, ['f32->f64', [load, f32, pa, 0]]]],
                        ['set!', pa, ['ptr+', pa, 4]],
                        ['set!', k, ['+', k, 1]]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_dot32_sc",
            [[qp, i64], [rp, i64], [dim, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [
                    [acc, ptr, [alloca, 128]],
                    [pq, ptr, ['i64->ptr', qp]],
                    [pr, ptr, ['i64->ptr', rp]],
                    [lim16, i64, ['and', dim, -16]],
                    [j, i64, 0],
                    [k, i64, 0],
                    [d, f64, [f, 0.0]]
                ],
                [while, ['<', j, 16], [storex, f64, acc, j, 8, 0, [f, 0.0]], ['set!', j, ['+', j, 1]]],
                [
                    while,
                    ['<', k, lim16],
                    ['set!', j, 0],
                    [
                        while,
                        ['<', j, 16],
                        [
                            storex,
                            f64,
                            acc,
                            j,
                            8,
                            0,
                            [
                                'f32->f64',
                                [
                                    'f64->f32',
                                    [
                                        fadd,
                                        [fmul, ['f32->f64', [loadx, f32, pq, j, 4, 0]], ['f32->f64', [loadx, f32, pr, j, 4, 0]]],
                                        [loadx, f64, acc, j, 8, 0]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ],
                    ['set!', pq, ['ptr+', pq, 64]],
                    ['set!', pr, ['ptr+', pr, 64]],
                    ['set!', k, ['+', k, 16]]
                ],
                [
                    'if',
                    ['<=', ['+', k, 8], dim],
                    [
                        progn,
                        ['set!', j, 0],
                        [
                            while,
                            ['<', j, 8],
                            [
                                storex,
                                f64,
                                acc,
                                j,
                                8,
                                0,
                                [
                                    'f32->f64',
                                    [
                                        'f64->f32',
                                        [
                                            fadd,
                                            [fmul, ['f32->f64', [loadx, f32, pq, j, 4, 0]], ['f32->f64', [loadx, f32, pr, j, 4, 0]]],
                                            [loadx, f64, acc, j, 8, 0]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        ['set!', pq, ['ptr+', pq, 32]],
                        ['set!', pr, ['ptr+', pr, 32]],
                        ['set!', k, ['+', k, 8]]
                    ]
                ],
                ['set!', j, 0],
                [
                    while,
                    ['<', j, 8],
                    [
                        storex,
                        f64,
                        acc,
                        j,
                        8,
                        0,
                        ['f32->f64', ['f64->f32', [fadd, [loadx, f64, acc, j, 8, 0], [loadx, f64, acc, j, 8, 64]]]]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                [
                    'set!',
                    d,
                    [
                        fadd,
                        [
                            fadd,
                            [fadd, [load, f64, acc, 0], [load, f64, acc, 32]],
                            [fadd, [load, f64, acc, 16], [load, f64, acc, 48]]
                        ],
                        [
                            fadd,
                            [fadd, [load, f64, acc, 8], [load, f64, acc, 40]],
                            [fadd, [load, f64, acc, 24], [load, f64, acc, 56]]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', k, dim],
                    ['set!', d, [fadd, d, [fmul, ['f32->f64', [load, f32, pq, 0]], ['f32->f64', [load, f32, pr, 0]]]]],
                    ['set!', pq, ['ptr+', pq, 4]],
                    ['set!', pr, ['ptr+', pr, 4]],
                    ['set!', k, ['+', k, 1]]
                ],
                [ret, d]
            ]
        ]
    ].

%% Compact multi-block Wasm32 SHA-256 compressor (4x-unrolled rotr32 fused schedule, single exit wbuf wipe).
% local
xa_be_wasm_diet_compact_sha256_routine() ->
    Stvars = [a, b, c, d, e, f, g, h],
    R03 = xa_air_rt_w1d_sha_rounds_loop(0, 4, nil, Stvars, nil),
    RSched4 = xa_air_rt_w1d_sha_rounds_loop(0, 4, true, Stvars, nil),
    Swap4 = [
        'let',
        [[ta, i64, a], [tb, i64, b], [tc, i64, c], [td, i64, d]],
        ['set!', a, e],
        ['set!', b, f],
        ['set!', c, g],
        ['set!', d, h],
        ['set!', e, ta],
        ['set!', f, tb],
        ['set!', g, tc],
        ['set!', h, td]
    ],
    [
        [
            routine,
            "rt_w1d_sha256_blocks_scalar",
            [[st, ptr], [blk, i64], [nblks, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['<=', nblks, 0], [ret]],
            [
                'let',
                [
                    [wbuf, ptr, [alloca, 256]],
                    [kbase, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_k64"]]]],
                    [bp, ptr, ['i64->ptr', blk]],
                    [nrem, i64, nblks],
                    [h0, i64, [zext, i64, [load, i32, st, 0]]],
                    [h1, i64, [zext, i64, [load, i32, st, 4]]],
                    [h2, i64, [zext, i64, [load, i32, st, 8]]],
                    [h3, i64, [zext, i64, [load, i32, st, 12]]],
                    [h4, i64, [zext, i64, [load, i32, st, 16]]],
                    [h5, i64, [zext, i64, [load, i32, st, 20]]],
                    [h6, i64, [zext, i64, [load, i32, st, 24]]],
                    [h7, i64, [zext, i64, [load, i32, st, 28]]]
                ],
                [
                    while,
                    ['>', nrem, 0],
                    [
                        'let',
                        [
                            [kptr, ptr, kbase],
                            [wp, ptr, wbuf],
                            [a, i64, h0],
                            [b, i64, h1],
                            [c, i64, h2],
                            [d, i64, h3],
                            [e, i64, h4],
                            [f, i64, h5],
                            [g, i64, h6],
                            [h, i64, h7],
                            ['rem', i64, 4]
                        ],
                        [
                            progn,
                            [
                                while,
                                ['>', 'rem', 0],
                                [
                                    progn,
                                    ['let' | al_cons([[q01, i64, [bswap64, [load, i64, bp, 0]]], [q23, i64, [bswap64, [load, i64, bp, 8]]]], R03)],
                                    Swap4,
                                    ['set!', bp, ['ptr+', bp, 16]],
                                    ['set!', wp, ['ptr+', wp, 16]],
                                    ['set!', kptr, ['ptr+', kptr, 32]],
                                    ['set!', 'rem', ['-', 'rem', 1]]
                                ]
                            ],
                            ['set!', 'rem', 12],
                            [
                                while,
                                ['>', 'rem', 0],
                                al_cons(progn, (RSched4 ++ [
                                    Swap4,
                                    ['set!', wp, ['ptr+', wp, 16]],
                                    ['set!', kptr, ['ptr+', kptr, 32]],
                                    ['set!', 'rem', ['-', 'rem', 1]]
                                ]))
                            ],
                            ['set!', h0, ['+', h0, a]],
                            ['set!', h1, ['+', h1, b]],
                            ['set!', h2, ['+', h2, c]],
                            ['set!', h3, ['+', h3, d]],
                            ['set!', h4, ['+', h4, e]],
                            ['set!', h5, ['+', h5, f]],
                            ['set!', h6, ['+', h6, g]],
                            ['set!', h7, ['+', h7, h]],
                            ['set!', nrem, ['-', nrem, 1]]
                        ]
                    ]
                ],
                [store, i32, st, 0, [trunc, i32, h0]],
                [store, i32, st, 4, [trunc, i32, h1]],
                [store, i32, st, 8, [trunc, i32, h2]],
                [store, i32, st, 12, [trunc, i32, h3]],
                [store, i32, st, 16, [trunc, i32, h4]],
                [store, i32, st, 20, [trunc, i32, h5]],
                [store, i32, st, 24, [trunc, i32, h6]],
                [store, i32, st, 28, [trunc, i32, h7]],
                [
                    'let',
                    [[wbase, i64, ['ptr->i64', wbuf]], [wi, i64, 0]],
                    [
                        while,
                        ['<', wi, 256],
                        ['store-rel', i64, ['i64->ptr', ['+', wbase, wi]], 0, 0],
                        ['set!', wi, ['+', wi, 8]]
                    ]
                ],
                [fence],
                [ret]
            ]
        ]
    ].

%% Compact Wasm32 `rt_w1d_heap_down_max` and `rt_b_bytes_concat` under `--wasm-compact`.
% local
xa_be_wasm_diet_compact_heap_routines() ->
    [
        [
            routine,
            "rt_wasm_pair_lt",
            [[k1, f64], [p1, f64], [k2, f64], [p2, f64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['f<', k1, k2], [ret, 1]],
            ['if', ['f<', k2, k1], [ret, 0]],
            [
                'let*',
                [
                    [a, i64, [select, ['f-ord', k1, k1], ['f64->bits', k1], 9223372036854775807]],
                    [b, i64, [select, ['f-ord', k2, k2], ['f64->bits', k2], 9223372036854775807]]
                ],
                ['set!', a, ['xor', a, [shr, [sar, a, 63], 1]]],
                ['set!', b, ['xor', b, [shr, [sar, b, 63], 1]]],
                ['if', ['!=', a, b], [ret, [select, ['<', a, b], 1, 0]]],
                ['set!', a, [select, ['f-ord', p1, p1], ['f64->bits', p1], 9223372036854775807]],
                ['set!', b, [select, ['f-ord', p2, p2], ['f64->bits', p2], 9223372036854775807]],
                ['set!', a, ['xor', a, [shr, [sar, a, 63], 1]]],
                ['set!', b, ['xor', b, [shr, [sar, b, 63], 1]]],
                ['if', ['!=', a, b], [ret, [select, ['<', a, b], 1, 0]]],
                ['set!', a, ['f64->bits', k1]],
                ['set!', b, ['f64->bits', k2]],
                ['if', ['!=', a, b], [ret, [select, ['<', a, b], 1, 0]]],
                [ret, [select, ['<', ['f64->bits', p1], ['f64->bits', p2]], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_heap_down_max",
            [[h, i64], [n, i64], [i, i64], [key, f64], [pay, f64], [e, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [pe, i64, ['+', h, [shl, n, 4]]],
                    [dh, i64, ['-', 16, h]],
                    [pj, i64, ['+', h, [shl, i, 4]]],
                    [pl, i64, ['+', ['+', pj, pj], dh]],
                    [x, f64, key],
                    [y, f64, pay],
                    [left, i64, e]
                ],
                [
                    while,
                    ['>=', left, 0],
                    [
                        while,
                        ['u<', pl, pe],
                        [
                            'let',
                            [[pc, i64, pl]],
                            [
                                'if',
                                ['u<', ['+', pl, 16], pe],
                                [
                                    'if',
                                    [
                                        '!=',
                                        [
                                            call,
                                            "rt_wasm_pair_lt",
                                            [load, f64, ['i64->ptr', pl], 0],
                                            [load, f64, ['i64->ptr', pl], 8],
                                            [load, f64, ['i64->ptr', pl], 16],
                                            [load, f64, ['i64->ptr', pl], 24]
                                        ],
                                        0
                                    ],
                                    ['set!', pc, ['+', pl, 16]]
                                ]
                            ],
                            [
                                'let',
                                [[ck, f64, [load, f64, ['i64->ptr', pc], 0]], [cp, f64, [load, f64, ['i64->ptr', pc], 8]]],
                                [
                                    'if',
                                    ['!=', [call, "rt_wasm_pair_lt", x, y, ck, cp], 0],
                                    [
                                        progn,
                                        [store, f64, ['i64->ptr', pj], 0, ck],
                                        [store, f64, ['i64->ptr', pj], 8, cp],
                                        ['set!', pj, pc],
                                        ['set!', pl, ['+', ['+', pc, pc], dh]]
                                    ],
                                    ['set!', pl, pe]
                                ]
                            ]
                        ]
                    ],
                    [store, f64, ['i64->ptr', pj], 0, x],
                    [store, f64, ['i64->ptr', pj], 8, y],
                    ['set!', left, ['-', left, 1]],
                    [
                        'if',
                        ['>=', left, 0],
                        [
                            progn,
                            ['set!', pe, ['-', pe, 16]],
                            ['set!', pj, ['-', 16, dh]],
                            ['set!', x, [load, f64, ['i64->ptr', pe], 0]],
                            ['set!', y, [load, f64, ['i64->ptr', pe], 8]],
                            [store, f64, ['i64->ptr', pe], 0, [load, f64, ['i64->ptr', pj], 0]],
                            [store, f64, ['i64->ptr', pe], 8, [load, f64, ['i64->ptr', pj], 8]],
                            ['set!', pl, ['+', pj, 16]]
                        ]
                    ]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_b_bytes_concat",
            [[lst, val]],
            '->',
            [val],
            [
                'let',
                [[cur, i64, ['val->i64', lst]], [tot, i64, 0]],
                ['if', ['==', cur, 7], [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_empty_str"]], 0]]],
                ['if', ['!=', ['and', cur, 7], 1], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['-', cur, 1]], 16], 7],
                    [
                        'let',
                        [[hd, i64, [load, i64, ['i64->ptr', ['-', cur, 1]], 8]]],
                        ['if', ['!=', ['and', hd, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                        [ret, ['i64->val', hd]]
                    ]
                ],
                [
                    while,
                    ['!=', cur, 7],
                    ['if', ['!=', ['and', cur, 7], 1], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                    [
                        'let',
                        [[hd, i64, [load, i64, ['i64->ptr', ['-', cur, 1]], 8]]],
                        ['if', ['!=', ['and', hd, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                        ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', hd, 2]], 8]]],
                        ['if', ['<', tot, 0], [progn, ['call-void', "rt_err_str_big_val"], [ret, [nil]]]]
                    ],
                    ['set!', cur, [load, i64, ['i64->ptr', ['-', cur, 1]], 16]]
                ],
                ['if', ['==', tot, 0], [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_empty_str"]], 0]]],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", tot]],
                        [dp, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                        [c2, i64, ['val->i64', lst]]
                    ],
                    [
                        while,
                        ['!=', c2, 7],
                        [
                            'let*',
                            [
                                [hd, i64, [load, i64, ['i64->ptr', ['-', c2, 1]], 8]],
                                [sl, i64, [load, i64, ['i64->ptr', ['-', hd, 2]], 8]]
                            ],
                            ['if', ['>', sl, 0], [memcpy, ['i64->ptr', dp], ['i64->ptr', ['+', ['-', hd, 2], 16]], sl]],
                            ['set!', dp, ['+', dp, sl]],
                            ['set!', c2, [load, i64, ['i64->ptr', ['-', c2, 1]], 16]]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Build one `rt_alloc_vecK_wasm` routine form for `k` slots (`params` = `(a b ...)`).
% local
xa_be_wasm_diet_mk_alloc_vec_rt(K, Params) ->
    Sz = al_wrap((16 + al_wrap((8 * K)))),
    Hdr = (al_wrap((Sz bsl 8)) bor 104),
    Pds = xa_be_wasm_diet_val_params(Params, nil),
    Sts = xa_be_wasm_diet_vec_stores(Params, 16, nil),
    [
        routine,
        ("rt_alloc_vec" ++ (al_str(K) ++ "_wasm")),
        Pds,
        '->',
        [val],
        ['let*' | [[[p, i64, [call, "rt_alloc", Sz]], [pp, ptr, ['i64->ptr', p]]] | [[store, i64, pp, 0, Hdr] | al_cons([store, i64, pp, 8, K], xa_append_fast(Sts, [[ret, ['i64->val', ['or', p, 5]]]]))]]]
    ].

%% Wrap parameter symbol list `ps` into `((p val) ...)` declarations.
% local
xa_be_wasm_diet_val_params(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_diet_val_params(al_cdr(Ps), al_cons([al_car(Ps), val], Acc))
    end.

%% Emit `(store val pp off p)` forms for each symbol in `ps`.
% local
xa_be_wasm_diet_vec_stores(Ps, Off, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_wasm_diet_vec_stores(
                al_cdr(Ps),
                al_wrap((Off + 8)),
                al_cons([store, val, pp, Off, al_car(Ps)], Acc)
            )
    end.

%% Build deduplicated `rt_tvec_set_<tag>_wasm` + `rt_b_<tag>_vec_set` + `rt_fbip_<tag>_vec_set` routines.
% local
xa_be_wasm_diet_mk_tvec_set(Tag, Sub, ErrFn, ConvTy, ConvFn, StTy, Stride, StExpr) ->
    Wnm = ("rt_tvec_set_" ++ (Tag ++ "_wasm")),
    [
        [
            routine,
            Wnm,
            [[v, val], [idx, val], [val_v, val], [uniq, i64]],
            '->',
            [val],
            [
                'let',
                [[w, i64, ['val->i64', v]], [wi, i64, ['val->i64', idx]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', w, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], Sub]
                    ],
                    [tailcall, ErrFn, w]
                ],
                ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[i, i64, [sar, wi, 3]], [n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]]],
                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [
                            [cv, ConvTy, [call, ConvFn, val_v]],
                            [
                                c,
                                val,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', uniq, 0],
                                        ['!=', ['tc-load', sandbox], 2],
                                        ['!=', [call, "rt_w1d_vec_writable", ['-', ['val->i64', v], 5]], 0]
                                    ],
                                    v,
                                    [call, "rt_tvec_copy_wasm", v]
                                ]
                            ]
                        ],
                        [storex, StTy, ['i64->ptr', ['-', ['val->i64', c], 5]], i, Stride, 16, StExpr],
                        [ret, c]
                    ]
                ]
            ]
        ],
        [
            routine,
            ("rt_b_" ++ (Tag ++ "_vec_set")),
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, Wnm, v, idx, val_v, 0]
        ],
        [
            routine,
            ("rt_fbip_" ++ (Tag ++ "_vec_set")),
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, Wnm, v, idx, val_v, 1]
        ]
    ].

%% Compact Wasm32 fixed-size vec allocators and deduplicated `rt_b_*` / `rt_fbip_*` typed-vector setters under `--wasm-compact`.
% local
xa_be_wasm_diet_compact_vec_routines() ->
    xa_append_fast(
        [
            xa_be_wasm_diet_mk_alloc_vec_rt(1, [a]),
            xa_be_wasm_diet_mk_alloc_vec_rt(2, [a, b]),
            xa_be_wasm_diet_mk_alloc_vec_rt(3, [a, b, c]),
            xa_be_wasm_diet_mk_alloc_vec_rt(4, [a, b, c, d]),
            xa_be_wasm_diet_mk_alloc_vec_rt(5, [a, b, c, d, e]),
            xa_be_wasm_diet_mk_alloc_vec_rt(6, [a, b, c, d, e, f]),
            xa_be_wasm_diet_mk_alloc_vec_rt(7, [a, b, c, d, e, f, g]),
            xa_be_wasm_diet_mk_alloc_vec_rt(8, [a, b, c, d, e, f, g, h]),
            [
                routine,
                "rt_tvec_copy_wasm",
                [[v, val]],
                '->',
                [val],
                [
                    'let*',
                    [
                        [totb, i64, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 0], 8]],
                        [p, i64, [call, "rt_alloc", totb]]
                    ],
                    [memcpy, ['i64->ptr', p], ['i64->ptr', ['-', ['val->i64', v], 5]], totb],
                    [store, i64, ['i64->ptr', p], 0, ['and', [load, i64, ['i64->ptr', p], 0], -5]],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        xa_append_fast(
            xa_be_wasm_diet_mk_tvec_set(
                "f32",
                88,
                "rt_w1d_err_not_f32v_val",
                i32,
                "rt_w1d_val_to_f32_bits",
                i32,
                4,
                cv
            ),
            xa_append_fast(
                xa_be_wasm_diet_mk_tvec_set(
                    "i32",
                    184,
                    "rt_w1d_err_not_i32v_val",
                    i64,
                    "rt_w1d_val_to_i32",
                    i32,
                    4,
                    [trunc, i32, cv]
                ),
                xa_be_wasm_diet_mk_tvec_set(
                    "u8",
                    248,
                    "rt_w1d_err_not_u8v_val",
                    i64,
                    "rt_w1d_val_to_u8",
                    i8,
                    1,
                    [trunc, i8, cv]
                )
            )
        )
    ).

%% Compact deduplicated FBIP beam and vector-batch entrypoints (in-place when unique, copy otherwise without pulling `rt_b_*`).
% local
xa_be_wasm_diet_compact_fbip_beam_routines() ->
    [
        [
            routine,
            "rt_fbip_f64_beam_reset",
            [[s, val], [beam_v, val], [k_v, val], [a_v, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_beam_reset_chk", s, beam_v, k_v, a_v], 0], [ret, [nil]]],
            [
                'let',
                [[c, val, ['if', ['!=', [call, "rt_w1d_f64v_inplace", s], 0], s, [call, "rt_w1d_f64v_copy", s]]]],
                [
                    'call-void',
                    "rt_w1d_beam_reset_run",
                    ['val->i64', c],
                    [sar, ['val->i64', beam_v], 3],
                    [sar, ['val->i64', k_v], 3],
                    [sar, ['val->i64', a_v], 3]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f64_beam_merge",
            [[s, val], [ko_v, val], [ids, val], [io_v, val], [cnt_v, val], [beam_v, val], [skip, val]],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_beam_merge_chk", s, ko_v, ids, io_v, cnt_v, beam_v, skip], 0],
                [ret, [nil]]
            ],
            [
                'let',
                [[c, val, ['if', ['!=', [call, "rt_w1d_f64v_inplace", s], 0], s, [call, "rt_w1d_f64v_copy", s]]]],
                [
                    'call-void',
                    "rt_w1d_beam_merge_run",
                    ['val->i64', c],
                    [sar, ['val->i64', ko_v], 3],
                    ['val->i64', ids],
                    [sar, ['val->i64', io_v], 3],
                    [sar, ['val->i64', cnt_v], 3],
                    [sar, ['val->i64', beam_v], 3],
                    ['val->i64', skip]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f64_beam_sort",
            [[s, val], [beam_v, val], [m_v, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, beam_v], 0], [ret, [nil]]],
            [
                'if',
                ['or', ['!=', ['and', ['val->i64', m_v], 7], 0], ['<', ['val->i64', m_v], 0]],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let',
                [[c, val, ['if', ['!=', [call, "rt_w1d_f64v_inplace", s], 0], s, [call, "rt_w1d_f64v_copy", s]]]],
                [
                    'call-void',
                    "rt_w1d_beam_sort_run",
                    ['val->i64', c],
                    [sar, ['val->i64', beam_v], 3],
                    [sar, ['val->i64', m_v], 3]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f32_beam_step",
            [
                [s, val],
                [b_v, val],
                [q, val],
                [fl, val],
                [rs_v, val],
                [v, val],
                [off_v, val],
                [cnt_v, val],
                [skip, val],
                [sl_v, val]
            ],
            '->',
            [val],
            [
                'let',
                [[lim, i64, [call, "rt_w1d_beam_step_chk", s, b_v, q, fl, rs_v, v, off_v, cnt_v, skip, sl_v]]],
                ['if', ['<', lim, 0], [ret, [nil]]],
                [
                    'let',
                    [[c, val, ['if', ['!=', [call, "rt_w1d_f64v_inplace", s], 0], s, [call, "rt_w1d_f64v_copy", s]]]],
                    [
                        'call-void',
                        "rt_w1d_beam_step_run",
                        ['val->i64', c],
                        [sar, ['val->i64', b_v], 3],
                        ['val->i64', q],
                        ['val->i64', fl],
                        [sar, ['val->i64', rs_v], 3],
                        ['val->i64', v],
                        [sar, ['val->i64', off_v], 3],
                        [sar, ['val->i64', cnt_v], 3],
                        ['val->i64', skip],
                        [sar, ['val->i64', sl_v], 3]
                    ],
                    [ret, c]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_f32_beam_search",
            [
                [s, val],
                [b_v, val],
                [q, val],
                [fl, val],
                [rs_v, val],
                [g, val],
                [gb_v, val],
                [gs_v, val],
                [skip, val],
                [sl_v, val]
            ],
            '->',
            [val],
            [
                'let',
                [[lim, i64, [call, "rt_w1d_beam_search_chk", s, b_v, q, fl, rs_v, g, gb_v, gs_v, skip, sl_v]]],
                ['if', ['<', lim, 0], [ret, [nil]]],
                [
                    'let',
                    [[c, val, ['if', ['!=', [call, "rt_w1d_f64v_inplace", s], 0], s, [call, "rt_w1d_f64v_copy", s]]]],
                    [
                        'if',
                        [
                            '==',
                            [
                                call,
                                "rt_w1d_beam_search_run",
                                ['val->i64', c],
                                [sar, ['val->i64', b_v], 3],
                                ['val->i64', q],
                                ['val->i64', fl],
                                [sar, ['val->i64', rs_v], 3],
                                ['val->i64', g],
                                [sar, ['val->i64', gb_v], 3],
                                [sar, ['val->i64', gs_v], 3],
                                ['val->i64', skip],
                                [sar, ['val->i64', sl_v], 3],
                                lim
                            ],
                            0
                        ],
                        [ret, [nil]]
                    ],
                    [ret, c]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_f32_vec_dot_batch",
            [[q, val], [fl, val], [dim_v, val], [rs_v, val], [ids, val], [off_v, val], [cnt_v, val], [out, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_f32_dots_chk", q, fl, dim_v, rs_v, cnt_v, out], 0], [ret, [nil]]],
            [
                'if',
                ['==', [call, "rt_w1d_f32_dot_ids_chk", fl, dim_v, rs_v, ids, off_v, cnt_v], 0],
                [ret, [nil]]
            ],
            [
                'let',
                [
                    [
                        c,
                        val,
                        ['if', ['!=', [call, "rt_w1d_f64v_inplace", out], 0], out, [call, "rt_w1d_f64v_copy", out]]
                    ]
                ],
                [
                    'call-void',
                    "rt_w1d_f32_dots",
                    ['+', ['val->i64', q], 11],
                    ['+', ['val->i64', fl], 11],
                    [sar, ['val->i64', dim_v], 3],
                    [sar, ['val->i64', rs_v], 3],
                    ['+', ['+', ['val->i64', ids], 11], [shl, [sar, ['val->i64', off_v], 3], 2]],
                    0,
                    [sar, ['val->i64', cnt_v], 3],
                    ['+', ['val->i64', c], 11]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_ext_bytes_f32_dot_batch",
            [
                [q, val],
                [eb, val],
                [bo_v, val],
                [dim_v, val],
                [rs_v, val],
                [ids, val],
                [off_v, val],
                [cnt_v, val],
                [out, val]
            ],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_eb_f32_dots_chk", q, eb, bo_v, dim_v, rs_v, ids, off_v, cnt_v, out], 0],
                [ret, [nil]]
            ],
            [
                'let',
                [
                    [
                        c,
                        val,
                        ['if', ['!=', [call, "rt_w1d_f64v_inplace", out], 0], out, [call, "rt_w1d_f64v_copy", out]]
                    ]
                ],
                [
                    'let-mv',
                    [[base, i64], ['_blen', i64]],
                    [call, "rt_ext_bytes_resolve", eb],
                    [
                        'call-void',
                        "rt_w1d_f32_dots",
                        ['+', ['val->i64', q], 11],
                        ['+', base, [sar, ['val->i64', bo_v], 3]],
                        [sar, ['val->i64', dim_v], 3],
                        [sar, ['val->i64', rs_v], 3],
                        ['+', ['+', ['val->i64', ids], 11], [shl, [sar, ['val->i64', off_v], 3], 2]],
                        0,
                        [sar, ['val->i64', cnt_v], 3],
                        ['+', ['val->i64', c], 11]
                    ]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_ext_bytes_f32_beam_search",
            [[q, val], [eb, val], [meta, val], [s, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_eb_beam_chk", q, eb, meta, s], 0], [ret, [nil]]],
            [
                'let',
                [[c, val, ['if', ['!=', [call, "rt_w1d_f64v_inplace", s], 0], s, [call, "rt_w1d_f64v_copy", s]]]],
                [
                    'let-mv',
                    [[base, i64], ['_blen', i64]],
                    [call, "rt_ext_bytes_resolve", eb],
                    [
                        'if',
                        ['==', [call, "rt_w1d_eb_beam_run", ['val->i64', q], base, ['val->i64', meta], ['val->i64', c]], 0],
                        [ret, [nil]]
                    ]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f32_vec_rng_select",
            [
                [g, val],
                [ob_v, val],
                [mt_v, val],
                [s, val],
                [b_v, val],
                [qadd, val],
                [fl, val],
                [dim_v, val],
                [rs_v, val],
                [mc_v, val]
            ],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_rng_chk", g, ob_v, mt_v, s, b_v, qadd, fl, dim_v, rs_v, mc_v], 0],
                [ret, [nil]]
            ],
            [
                'let',
                [
                    [
                        c,
                        val,
                        [
                            'if',
                            [
                                'and',
                                ['!=', ['tc-load', sandbox], 2],
                                ['!=', [call, "rt_w1d_vec_writable", ['-', ['val->i64', g], 5]], 0]
                            ],
                            g,
                            [call, "rt_tvec_copy_wasm", g]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        '==',
                        [
                            call,
                            "rt_w1d_rng_run",
                            ['val->i64', c],
                            [sar, ['val->i64', ob_v], 3],
                            [sar, ['val->i64', mt_v], 3],
                            ['val->i64', s],
                            [sar, ['val->i64', b_v], 3],
                            [load, f64, ['i64->ptr', ['val->i64', qadd]], 3],
                            ['val->i64', fl],
                            [sar, ['val->i64', dim_v], 3],
                            [sar, ['val->i64', rs_v], 3],
                            [sar, ['val->i64', mc_v], 3]
                        ],
                        0
                    ],
                    [ret, [nil]]
                ],
                [ret, c]
            ]
        ]
    ].

%% Compact deduplicated 2-gen Wasm32 GC scanners under `--wasm-compact`: replaces 6 unrolled SIMD copy ladders,
%% duplicate minor/major root/frame/remset walkers, and dead Linux JIT root chains while keeping exact 2-gen GC semantics.
% local
xa_be_wasm_diet_compact_gc_loops() ->
    [
        [
            routine,
            "rt_w1s_gc_copy_2gen",
            [[v, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [to_slot, i64], [is_maj, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', v, 7]]],
                ['if', ['u>=', ['-', tg, 1], 6], [ret, v]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', v, tg]],
                        [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                        [osz, i64, ['if', ['and', ['!=', is_maj, 0], ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]]
                    ],
                    ['if', ['not', ['or', ['u<', ['-', obj, os], osz], ['u<', ['-', obj, ns], nsz]]], [ret, v]],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                        ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg]]],
                        [
                            'let',
                            [[totb, i64, [shr, hdr, 8]], [dst, i64, [load, i64, ['i64->ptr', to_slot], 0]]],
                            [store, i64, ['i64->ptr', to_slot], 0, ['+', dst, totb]],
                            [memcpy, ['i64->ptr', dst], ['i64->ptr', obj], totb],
                            [store, i64, ['i64->ptr', obj], 0, ['or', dst, 1]],
                            [ret, ['or', dst, tg]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_gc_scan_range_2gen",
            [[s_i, i64], [e_i, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [to_slot, i64], [is_maj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cur, i64, s_i]],
                [
                    while,
                    ['u<', cur, e_i],
                    [
                        'let*',
                        [[ov, i64, [load, i64, ['i64->ptr', cur], 0]], [tg, i64, ['and', ov, 7]]],
                        [
                            'if',
                            ['u<', ['-', tg, 1], 6],
                            [
                                'let',
                                [[nv, i64, [call, "rt_w1s_gc_copy_2gen", ov, ns, ne, os, oe, to_slot, is_maj]]],
                                ['if', ['!=', nv, ov], [store, i64, ['i64->ptr', cur], 0, nv]]
                            ]
                        ]
                    ],
                    ['set!', cur, ['+', cur, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_wasm_gc_scan_fp",
            [[fp_in, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [to_slot, i64], [is_maj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[fp, i64, fp_in]],
                [
                    while,
                    ['and', ['!=', fp, 0], ['==', ['and', fp, 7], 0]],
                    [
                        'let',
                        [[nsl, i64, [load, i64, ['i64->ptr', ['-', fp, 8]], 0]]],
                        [
                            'if',
                            ['and', ['>', nsl, 0], ['<', nsl, 65536]],
                            [
                                'call-void',
                                "rt_w1s_gc_scan_range_2gen",
                                ['-', fp, [shl, ['+', nsl, 1], 3]],
                                ['-', fp, 8],
                                ns,
                                ne,
                                os,
                                oe,
                                to_slot,
                                is_maj
                            ]
                        ]
                    ],
                    ['set!', fp, [load, i64, ['i64->ptr', fp], 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_gc_scan_all_roots",
            [
                [tc, i64],
                [ns, i64],
                [ne, i64],
                [os, i64],
                [oe, i64],
                [to_slot, i64],
                [is_maj, i64],
                [scan_rem, i64]
            ],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_wasm_gc_scan_fp", ['fp-get'], ns, ne, os, oe, to_slot, is_maj],
            [
                'let',
                [[seg, i64, ['tc-load', 'ffi-saved-fp']]],
                [
                    while,
                    ['and', ['!=', seg, 0], ['==', ['and', seg, 7], 0]],
                    [
                        'call-void',
                        "rt_wasm_gc_scan_fp",
                        [load, i64, ['i64->ptr', seg], 8],
                        ns,
                        ne,
                        os,
                        oe,
                        to_slot,
                        is_maj
                    ],
                    ['set!', seg, [load, i64, ['i64->ptr', seg], 0]]
                ]
            ],
            [
                'call-void',
                "rt_w1s_gc_scan_range_2gen",
                ['+', tc, 232],
                ['+', tc, 264],
                ns,
                ne,
                os,
                oe,
                to_slot,
                is_maj
            ],
            [
                'call-void',
                "rt_w1s_gc_scan_range_2gen",
                ['+', tc, 65480],
                ['+', tc, 65488],
                ns,
                ne,
                os,
                oe,
                to_slot,
                is_maj
            ],
            [
                'call-void',
                "rt_w1s_gc_scan_range_2gen",
                ['+', tc, 69744],
                ['+', tc, 69800],
                ns,
                ne,
                os,
                oe,
                to_slot,
                is_maj
            ],
            [
                'let',
                [[eargc, i64, ['tc-load', 'extra-argc']]],
                [
                    'if',
                    ['>', eargc, 0],
                    [
                        'call-void',
                        "rt_w1s_gc_scan_range_2gen",
                        ['+', tc, 512],
                        ['+', tc, ['+', 512, [shl, eargc, 3]]],
                        ns,
                        ne,
                        os,
                        oe,
                        to_slot,
                        is_maj
                    ]
                ]
            ],
            [
                'let',
                [
                    [sr_s, i64, ['sym-addr', "rt_static_roots_start"]],
                    [sr_e, i64, ['sym-addr', "rt_static_roots_end"]],
                    [mg_s, i64, ['sym-addr', "xa_mut_globals_start"]],
                    [mg_e, i64, ['sym-addr', "xa_mut_globals_end"]]
                ],
                [
                    'if',
                    ['u<', sr_s, sr_e],
                    ['call-void', "rt_w1s_gc_scan_range_2gen", sr_s, sr_e, ns, ne, os, oe, to_slot, is_maj]
                ],
                [
                    'if',
                    ['u<', mg_s, mg_e],
                    ['call-void', "rt_w1s_gc_scan_range_2gen", mg_s, mg_e, ns, ne, os, oe, to_slot, is_maj]
                ]
            ],
            [
                'if',
                ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0], 0],
                [
                    'let',
                    [
                        [cg_s, i64, ['sym-addr', "xa_const_globals_start"]],
                        [cg_e, i64, ['sym-addr', "xa_const_globals_end"]]
                    ],
                    [
                        'if',
                        ['u<', cg_s, cg_e],
                        ['call-void', "rt_w1s_gc_scan_range_2gen", cg_s, cg_e, ns, ne, os, oe, to_slot, is_maj]
                    ]
                ]
            ],
            [
                'if',
                ['!=', scan_rem, 0],
                [
                    'let',
                    [[rcnt, i64, ['tc-load', 'remset-count']], [rbuf, i64, ['tc-load', 'remset-buf']], [ri, i64, 0]],
                    [
                        'if',
                        ['and', ['!=', rbuf, 0], ['>', rcnt, 0]],
                        [
                            while,
                            ['<', ri, rcnt],
                            [
                                'let',
                                [[sa, i64, [loadx, i64, ['i64->ptr', rbuf], ri, 8, 0]]],
                                [
                                    'if',
                                    ['!=', ['and', sa, 1], 0],
                                    [
                                        'let',
                                        [[wob, i64, ['-', sa, 1]]],
                                        [
                                            'if',
                                            ['and', ['==', is_maj, 0], ['==', ['and', [load, i64, ['i64->ptr', wob], 0], 1], 0]],
                                            [
                                                'let',
                                                [['_nx', i64, [call, "rt_w1s_gc_scan_obj_2gen", wob, ns, ne, os, oe, to_slot, is_maj]]],
                                                ['set!', '_nx', 0]
                                            ]
                                        ]
                                    ],
                                    ['call-void', "rt_w1s_gc_scan_range_2gen", sa, ['+', sa, 8], ns, ne, os, oe, to_slot, is_maj]
                                ]
                            ],
                            ['set!', ri, ['+', ri, 1]]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[hmask, i64, [load, i64, ['i64->ptr', ['+', tc, 73696]], 0]]],
                [
                    'if',
                    ['!=', hmask, 0],
                    [
                        'let',
                        [[hi, i64, 0]],
                        [
                            while,
                            ['<', hi, 62],
                            [
                                'if',
                                ['!=', ['and', [shr, hmask, hi], 1], 0],
                                [
                                    'let',
                                    [[hs, i64, ['+', ['+', tc, 72704], [shl, hi, 4]]]],
                                    ['call-void', "rt_w1s_gc_scan_range_2gen", hs, ['+', hs, 8], ns, ne, os, oe, to_slot, is_maj]
                                ]
                            ],
                            ['set!', hi, ['+', hi, 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_gc_scan_all_roots_minor",
            [[tc, i64], [ns, i64], [nsz, i64], [to_slot, i64]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_w1s_gc_scan_all_roots", tc, ns, ['+', ns, nsz], 0, 0, to_slot, 0, 1]
        ],
        [
            routine,
            "rt_w1s_gc_scan_minor_loop",
            [[scan_s, i64], [to_p_in, i64], [ns, i64], [nsz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_w1s_gc_scan_major_loop", scan_s, to_p_in, ns, nsz, 0, 0]
        ],
        [
            routine,
            "rt_w1s_gc_scan_major_loop",
            [[scan_s, i64], [to_p_in, i64], [ns, i64], [nsz, i64], [os, i64], [osz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[scan, i64, scan_s], [to_p, i64, to_p_in], [tmp, ptr, [alloca, 8]]],
                [
                    while,
                    ['u<', scan, to_p],
                    [store, i64, tmp, 0, to_p],
                    [
                        'set!',
                        scan,
                        [
                            call,
                            "rt_w1s_gc_scan_obj_2gen",
                            scan,
                            ns,
                            ['+', ns, nsz],
                            os,
                            ['+', os, osz],
                            ['ptr->i64', tmp],
                            1
                        ]
                    ],
                    ['set!', to_p, [load, i64, tmp, 0]]
                ],
                [ret, to_p]
            ]
        ]
    ].

%% Build self-equality action for `wa == wb` (`rt_w1d_eq_self_fast` only when `has-flt`, else instant 1).
% local
xa_be_wasm_diet_eq_self(HasFlt, W, T) ->
    case al_truthy(HasFlt) of
        true -> [progn, ['if', ['and', ['!=', T, 1], ['!=', T, 5]], [ret, 1]], [tailcall, "rt_w1d_eq_self_fast", W]];
        false -> [ret, 1]
    end.

%% Build one nested element equality step for pair/vec elements in `rt_w1d_eq_rec`.
% local
xa_be_wasm_diet_eq_elem(HasFlt, Ea, Eb, Eaw, Ebw, Et) ->
    [
        'if',
        ['==', Eaw, Ebw],
        case al_truthy(HasFlt) of
            true ->
                [
                    'if',
                    ['or', ['==', Et, 1], ['==', Et, 5]],
                    ['let', [[r, i64, [call, "rt_w1d_eq_self_fast", Eaw]]], ['if', ['!=', r, 1], [ret, r]]]
                ];
            false -> ['set!', wa, wa]
        end,
        [
            progn,
            [
                'if',
                ['or', ['!=', Et, ['and', Ebw, 7]], ['==', Et, 0], ['==', Et, 3], ['==', Et, 4], ['==', Et, 7]],
                [ret, 0]
            ],
            ['let', [[r, i64, [call, "rt_w1d_eq_rec", Ea, Eb, nrem, slim]]], ['if', ['!=', r, 1], [ret, r]]]
        ]
    ].

%% Build a raw-byte typed-vector equality arm `(sub, shift)` for `rt_w1d_eq_rec` when `cap-k` is set in `caps`.
% local
xa_be_wasm_diet_eq_bvec_arm(Caps, CapK, Sub, Sh) ->
    case (not al_truthy(maps:get(CapK, Caps, nil))) of
        true -> ['set!', suba, suba];
        false ->
            [
                'if',
                ['==', suba, Sub],
                [
                    'let',
                    [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]]],
                    ['if', ['!=', la, [load, i64, ['i64->ptr', pb_i], 8]], [ret, 0]],
                    [
                        tailcall,
                        "rt_w1d_eq_bytes",
                        ['+', pa_i, 16],
                        ['+', pb_i, 16],
                        case (Sh =:= 0) of
                            true -> la;
                            false -> [shl, la, Sh]
                        end
                    ]
                ]
            ]
    end.

%% Closed-world subtype-pruned Wasm32 `rt_w1d_eq_rec`, `rt_w1d_eq_rec_top`, `rt_w1d_equal_slow`, `rt_equal_bool`, and `rt_w1d_eq_bytes*`.
% local
xa_be_wasm_diet_eq_routines(Caps, HasFlt, CompactP) ->
    Noop = ['set!', suba, suba],
    Dchk = [
        'if',
        ['or', ['<', 'rem', 2], ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]]],
        ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2], [progn, ['call-void', "rt_err_depth"], [ret, 0]]]
    ],
    HasRaws = ((not al_null(maps:get("has-f64s", Caps, nil))) orelse
        (not al_null(maps:get("has-i64s", Caps, nil)))),
    NeqSub = case al_truthy(HasRaws) of
        true ->
            [
                'if',
                ['!=', suba, subb],
                [
                    progn,
                    [
                        'if',
                        ['and', ['==', suba, 152], ['==', subb, 104]],
                        [tailcall, "rt_w1d_eq_cross_struct", ca, cb, 1, nrem, slim]
                    ],
                    [
                        'if',
                        ['and', ['==', suba, 104], ['==', subb, 152]],
                        [tailcall, "rt_w1d_eq_cross_struct", cb, ca, 1, nrem, slim]
                    ],
                    [
                        'if',
                        ['and', ['==', suba, 120], ['==', subb, 104]],
                        [tailcall, "rt_w1d_eq_cross_struct", ca, cb, 0, nrem, slim]
                    ],
                    [
                        'if',
                        ['and', ['==', suba, 104], ['==', subb, 120]],
                        [tailcall, "rt_w1d_eq_cross_struct", cb, ca, 0, nrem, slim]
                    ],
                    [ret, 0]
                ]
            ];
        false -> ['if', ['!=', suba, subb], [ret, 0]]
    end,
    EqRec = [
        routine,
        "rt_w1d_eq_rec",
        [[a, val], [b, val], ['rem', i64], [slim, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [[wa0, i64, ['val->i64', a]], [wb0, i64, ['val->i64', b]], [ta0, i64, ['and', wa0, 7]]],
            ['if', ['==', wa0, wb0], xa_be_wasm_diet_eq_self(HasFlt, wa0, ta0)],
            ['if', ['or', ['!=', ta0, ['and', wb0, 7]], ['==', ta0, 0]], [ret, 0]],
            [
                'let',
                [
                    [ca, val, a],
                    [cb, val, b],
                    [wa, i64, wa0],
                    [wb, i64, wb0],
                    [ta, i64, ta0],
                    [nrem, i64, ['-', 'rem', 2]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'if',
                        ['==', ta, 1],
                        [
                            progn,
                            Dchk,
                            [
                                'let*',
                                [
                                    [ha, val, [load, val, ['i64->ptr', ['-', wa, 1]], 8]],
                                    [hb, val, [load, val, ['i64->ptr', ['-', wb, 1]], 8]],
                                    [haw, i64, ['val->i64', ha]],
                                    [hbw, i64, ['val->i64', hb]],
                                    [ht, i64, ['and', haw, 7]]
                                ],
                                xa_be_wasm_diet_eq_elem(HasFlt, ha, hb, haw, hbw, ht)
                            ],
                            ['set!', ca, [load, val, ['i64->ptr', ['-', ['val->i64', ca], 1]], 16]],
                            ['set!', cb, [load, val, ['i64->ptr', ['-', ['val->i64', cb], 1]], 16]],
                            ['set!', wa, ['val->i64', ca]],
                            ['set!', wb, ['val->i64', cb]],
                            ['set!', ta, ['and', wa, 7]],
                            ['if', ['==', wa, wb], xa_be_wasm_diet_eq_self(HasFlt, wa, ta)],
                            ['if', ['or', ['!=', ta, ['and', wb, 7]], ['==', ta, 0]], [ret, 0]],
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
                                [hdra, i64, [load, i64, ['i64->ptr', pa_i], 0]],
                                [hdrb, i64, [load, i64, ['i64->ptr', pb_i], 0]],
                                [suba, i64, ['and', hdra, 248]],
                                [subb, i64, ['and', hdrb, 248]]
                            ],
                            NeqSub,
                            case al_truthy(maps:get("has-pid", Caps, nil)) of
                                true ->
                                    [
                                        'if',
                                        ['==', suba, 72],
                                        [ret, ['if', ['==', [load, i64, ['i64->ptr', pa_i], 8], [load, i64, ['i64->ptr', pb_i], 8]], 1, 0]]
                                    ];
                                false -> Noop
                            end,
                            case al_truthy(maps:get("has-f64", Caps, nil)) of
                                true ->
                                    [
                                        'if',
                                        ['==', suba, 216],
                                        [ret, ['if', ['f==', [load, f64, ['i64->ptr', pa_i], 8], [load, f64, ['i64->ptr', pb_i], 8]], 1, 0]]
                                    ];
                                false -> Noop
                            end,
                            case al_truthy(maps:get("has-slice", Caps, nil)) of
                                true ->
                                    [
                                        'if',
                                        ['==', suba, 200],
                                        [
                                            'let',
                                            [[la, i64, [load, i64, ['i64->ptr', pa_i], 24]]],
                                            ['if', ['!=', la, [load, i64, ['i64->ptr', pb_i], 24]], [ret, 0]],
                                            [
                                                tailcall,
                                                "rt_w1d_eq_bytes",
                                                [
                                                    '+',
                                                    ['+', ['-', ['val->i64', [load, val, ['i64->ptr', pa_i], 8]], 2], 16],
                                                    [load, i64, ['i64->ptr', pa_i], 16]
                                                ],
                                                [
                                                    '+',
                                                    ['+', ['-', ['val->i64', [load, val, ['i64->ptr', pb_i], 8]], 2], 16],
                                                    [load, i64, ['i64->ptr', pb_i], 16]
                                                ],
                                                la
                                            ]
                                        ]
                                    ];
                                false -> Noop
                            end,
                            case al_truthy(maps:get("has-map", Caps, nil)) of
                                true ->
                                    [
                                        'if',
                                        ['==', suba, 168],
                                        [
                                            'let',
                                            [[cnt, i64, [load, i64, ['i64->ptr', pa_i], 8]]],
                                            ['if', ['!=', cnt, [load, i64, ['i64->ptr', pb_i], 8]], [ret, 0]],
                                            ['if', ['==', cnt, 0], [ret, 1]],
                                            Dchk,
                                            [
                                                tailcall,
                                                "rt_w1d_hnode_eq",
                                                [load, val, ['i64->ptr', pa_i], 16],
                                                [load, val, ['i64->ptr', pb_i], 16],
                                                nrem,
                                                slim
                                            ]
                                        ]
                                    ];
                                false -> Noop
                            end,
                            [
                                'if',
                                ['==', suba, 104],
                                [
                                    'let',
                                    [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]]],
                                    ['if', ['!=', la, [load, i64, ['i64->ptr', pb_i], 8]], [ret, 0]],
                                    ['if', ['==', la, 0], [ret, 1]],
                                    Dchk,
                                    [
                                        'let',
                                        [[k, i64, 0]],
                                        [
                                            while,
                                            ['<', k, la],
                                            [
                                                'let*',
                                                [
                                                    [ea, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', ca], 5]], k, 8, 16]],
                                                    [eb, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', cb], 5]], k, 8, 16]],
                                                    [eaw, i64, ['val->i64', ea]],
                                                    [ebw, i64, ['val->i64', eb]],
                                                    [et, i64, ['and', eaw, 7]]
                                                ],
                                                xa_be_wasm_diet_eq_elem(HasFlt, ea, eb, eaw, ebw, et)
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        [ret, 1]
                                    ]
                                ]
                            ],
                            xa_be_wasm_diet_eq_bvec_arm(Caps, "has-i64v", 136, 3),
                            case al_truthy(maps:get("has-f64v", Caps, nil)) of
                                true ->
                                    [
                                        'if',
                                        ['==', suba, 56],
                                        [
                                            'let',
                                            [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [k, i64, 0]],
                                            ['if', ['!=', la, [load, i64, ['i64->ptr', pb_i], 8]], [ret, 0]],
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
                                    ];
                                false -> Noop
                            end,
                            case al_truthy(maps:get("has-f32v", Caps, nil)) of
                                true ->
                                    [
                                        'if',
                                        ['==', suba, 88],
                                        [
                                            'let',
                                            [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [k, i64, 0]],
                                            ['if', ['!=', la, [load, i64, ['i64->ptr', pb_i], 8]], [ret, 0]],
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
                                    ];
                                false -> Noop
                            end,
                            xa_be_wasm_diet_eq_bvec_arm(Caps, "has-i32v", 184, 2),
                            xa_be_wasm_diet_eq_bvec_arm(Caps, "has-u8v", 248, 0),
                            case al_truthy(HasRaws) of
                                true ->
                                    [
                                        'if',
                                        ['or', ['==', suba, 120], ['==', suba, 152]],
                                        [
                                            progn,
                                            ['if', ['!=', hdra, hdrb], [ret, 0]],
                                            Dchk,
                                            [
                                                'let',
                                                [
                                                    [n, i64, [shr, ['-', [shr, hdra, 8], 16], 3]],
                                                    [s0a, val, [load, val, ['i64->ptr', ['-', ['val->i64', ca], 5]], 8]],
                                                    [s0b, val, [load, val, ['i64->ptr', ['-', ['val->i64', cb], 5]], 8]],
                                                    [k, i64, 0]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', ['val->i64', s0a], ['val->i64', s0b]],
                                                    ['let', [[r, i64, [call, "rt_w1d_eq_rec", s0a, s0b, nrem, slim]]], ['if', ['!=', r, 1], [ret, r]]]
                                                ],
                                                [
                                                    while,
                                                    ['<', k, n],
                                                    [
                                                        'let',
                                                        [[pa_c, i64, ['-', ['val->i64', ca], 5]], [pb_c, i64, ['-', ['val->i64', cb], 5]]],
                                                        [
                                                            'if',
                                                            ['==', suba, 120],
                                                            [
                                                                'if',
                                                                [
                                                                    'not',
                                                                    ['f==', [loadx, f64, ['i64->ptr', pa_c], k, 8, 16], [loadx, f64, ['i64->ptr', pb_c], k, 8, 16]]
                                                                ],
                                                                [ret, 0]
                                                            ],
                                                            [
                                                                'if',
                                                                ['!=', [loadx, i64, ['i64->ptr', pa_c], k, 8, 16], [loadx, i64, ['i64->ptr', pb_c], k, 8, 16]],
                                                                [ret, 0]
                                                            ]
                                                        ]
                                                    ],
                                                    ['set!', k, ['+', k, 1]]
                                                ],
                                                [ret, 1]
                                            ]
                                        ]
                                    ];
                                false -> Noop
                            end
                        ]
                    ],
                    [
                        'if',
                        ['==', ta, 2],
                        [
                            'let',
                            [[la, i64, [load, i64, ['i64->ptr', ['-', wa, 2]], 8]]],
                            ['if', ['!=', la, [load, i64, ['i64->ptr', ['-', wb, 2]], 8]], [ret, 0]],
                            [tailcall, "rt_w1d_eq_bytes", ['+', ['-', wa, 2], 16], ['+', ['-', wb, 2], 16], la]
                        ]
                    ],
                    case al_truthy(maps:get("has-big", Caps, nil)) of
                        true ->
                            [
                                'if',
                                ['==', ta, 6],
                                [
                                    'let',
                                    [[pa_i, i64, ['-', wa, 6]], [pb_i, i64, ['-', wb, 6]]],
                                    [
                                        'let',
                                        [[na, i64, [load, i64, ['i64->ptr', pa_i], 16]], [k, i64, 0]],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['!=', [load, i64, ['i64->ptr', pa_i], 8], [load, i64, ['i64->ptr', pb_i], 8]],
                                                ['!=', na, [load, i64, ['i64->ptr', pb_i], 16]]
                                            ],
                                            [ret, 0]
                                        ],
                                        [
                                            while,
                                            ['<', k, na],
                                            [
                                                'if',
                                                [
                                                    '!=',
                                                    [zext, i64, [loadx, i32, ['i64->ptr', pa_i], k, 4, 24]],
                                                    [zext, i64, [loadx, i32, ['i64->ptr', pb_i], k, 4, 24]]
                                                ],
                                                [ret, 0]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        [ret, 1]
                                    ]
                                ]
                            ];
                        false -> ['set!', ta, ta]
                    end,
                    [ret, 0]
                ],
                [ret, 0]
            ]
        ]
    ],
    EqBool = [
        routine,
        "rt_equal_bool",
        [[a, val], [b, val]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]], [ta, i64, ['and', wa, 7]]],
            ['if', ['==', wa, wb], xa_be_wasm_diet_eq_self(HasFlt, wa, ta)],
            [
                'if',
                ['or', ['!=', ta, ['and', wb, 7]], ['==', ta, 0], ['==', ta, 3], ['==', ta, 4], ['==', ta, 7]],
                [ret, 0]
            ],
            [
                'if',
                ['==', ta, 2],
                [
                    'let',
                    [[la, i64, [load, i64, ['i64->ptr', wa], 6]]],
                    ['if', ['!=', la, [load, i64, ['i64->ptr', wb], 6]], [ret, 0]],
                    [tailcall, "rt_w1d_eq_bytes", ['+', wa, 14], ['+', wb, 14], la]
                ]
            ],
            [tailcall, "rt_w1d_equal_slow", a, b]
        ]
    ],
    EqBytes = [
        routine,
        "rt_w1d_eq_bytes",
        [[b1, i64], [b2, i64], [n, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['==', b1, b2], [ret, 1]],
        [
            'let',
            [[p1, ptr, ['i64->ptr', b1]], [p2, ptr, ['i64->ptr', b2]], [i, i64, 0]],
            [
                while,
                ['<=', ['+', i, 8], n],
                ['if', ['!=', [load, i64, p1, i], [load, i64, p2, i]], [ret, 0]],
                ['set!', i, ['+', i, 8]]
            ],
            [
                while,
                ['<', i, n],
                ['if', ['!=', [zext, i64, [load, i8, p1, i]], [zext, i64, [load, i8, p2, i]]], [ret, 0]],
                ['set!', i, ['+', i, 1]]
            ],
            [ret, 1]
        ]
    ],
    Base = [
        EqRec,
        EqBytes,
        [
            routine,
            "rt_w1d_eq_rec_top",
            [[a, val], [b, val], ['rem', i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_w1d_eq_rec", a, b, 'rem', ['tc-load', 'stack-limit']]
        ],
        [
            routine,
            "rt_w1d_equal_slow",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_w1d_eq_rec", a, b, 1024, ['tc-load', 'stack-limit']]
        ]
    ],
    case al_truthy(CompactP) of
        true ->
            [EqBool | [[
    routine,
    "rt_w1d_key_eq",
    [[a, val], [b, val]],
    '->',
    [i64],
    [attrs, noguard],
    [tailcall, "rt_equal_bool", a, b]
] | al_cons([
    routine,
    "rt_w1d_eq_bytes_raw",
    [[a, i64], [la, i64], [b, i64], [lb, i64]],
    '->',
    [i64],
    [attrs, noguard],
    ['if', ['!=', la, lb], [ret, 0]],
    [tailcall, "rt_w1d_eq_bytes", a, b, la]
], Base)]];
        false -> Base
    end.

%% Compact Wasm32 2-gen `rt_gc_run` under `--wasm-compact`: drops dead Linux sandbox/ring/THP/sbin/AArch64 branches while
%% preserving exact 2-gen minor promotion, major compaction, staged nursery swap, weak-sym sweep, and tight MCU sizing.
% local
xa_be_wasm_diet_compact_gc_run() ->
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
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [sz0, i64, ['tc-load', 'nursery-size']],
                    [nsz, i64, ['if', ['==', sz0, 0], ['if', ['u>', ne, ns], ['-', ne, ns], 65536], sz0]],
                    [cur_hp, i64, ['hp-get']],
                    [used_n, i64, ['if', ['and', ['!=', ns, 0], ['u>=', cur_hp, ns]], ['-', cur_hp, ns], 0]],
                    [os, i64, ['tc-load', 'old-start']],
                    [oe, i64, ['tc-load', 'old-end']],
                    [ob, i64, ['tc-load', 'old-bump']],
                    [alt_s, i64, ['tc-load', 'old-alt-start']],
                    [alt_e, i64, ['tc-load', 'old-alt-end']],
                    [maj_req, i64, ['tc-load', 'is-major']]
                ],
                ['tc-store', 'is-major', 0],
                ['tc-store', 'gc-bytes-alloc', ['+', ['tc-load', 'gc-bytes-alloc'], used_n]],
                [
                    'if',
                    ['and', ['==', os, 0], ['!=', ns, 0], ['==', maj_req, 0]],
                    [
                        'let*',
                        [[isz, i64, ['if', ['u<', nsz, 65536], 65536, nsz]], [m, i64, [sys, mmap, 0, isz, 3, 34, -1, 0]]],
                        ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                        ['tc-store', 'old-start', m],
                        ['tc-store', 'old-bump', m],
                        ['tc-store', 'old-end', ['+', m, isz]],
                        ['if', ['==', ['tc-load', 'semi-size'], 0], ['tc-store', 'semi-size', isz]],
                        ['set!', os, m],
                        ['set!', ob, m],
                        ['set!', oe, ['+', m, isz]]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', os, 0], ['==', ns, 0]],
                    [
                        'let',
                        [[to_s, i64, alt_s], [to_e, i64, alt_e]],
                        [
                            'if',
                            ['or', ['==', to_s, 0], ['u<', ['-', to_e, to_s], nsz]],
                            [
                                progn,
                                ['tc-store', 'old-alt-start', 0],
                                ['tc-store', 'old-alt-end', 0],
                                ['if', ['and', ['!=', to_s, 0], ['u>', to_e, to_s]], ['sys-void', munmap, to_s, ['-', to_e, to_s]]],
                                [
                                    'let',
                                    [[m, i64, [sys, mmap, 0, nsz, 3, 34, -1, 0]]],
                                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                                    ['set!', to_s, m],
                                    ['set!', to_e, ['+', m, nsz]]
                                ]
                            ]
                        ],
                        ['tc-store', 'nursery-start', to_s],
                        ['tc-store', 'nursery-end', to_e],
                        ['tc-store', 'nursery-size', ['-', to_e, to_s]],
                        ['tc-store', 'old-alt-start', 0],
                        ['tc-store', 'old-alt-end', 0],
                        ['tc-store', 'old-bump', 0],
                        ['tc-store', 'remset-count', 0],
                        ['tc-store', 'gc-minor-cnt', ['+', ['tc-load', 'gc-minor-cnt'], 1]],
                        ['tc-store', 'gc-bytes-live', 0],
                        ['hp-set', to_s],
                        ['hl-set', to_e],
                        ['call-void', "rt_w1s_sync_arenas", tc, to_s],
                        [ret]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', maj_req, 0], ['!=', ns, 0], ['!=', os, 0], ['u<=', ['+', ob, used_n], oe]],
                    [
                        'let',
                        [
                            [to_slot, i64, ['+', tc, 56]],
                            [scan_s, i64, ob],
                            [nsz_cur, i64, ['if', ['u>', ne, ns], ['-', ne, ns], 0]]
                        ],
                        ['call-void', "rt_w1s_gc_scan_all_roots", tc, ns, ne, 0, 0, to_slot, 0, 1],
                        [
                            'let',
                            [
                                [
                                    new_ob,
                                    i64,
                                    [
                                        call,
                                        "rt_w1s_gc_scan_major_loop",
                                        scan_s,
                                        [load, i64, ['i64->ptr', to_slot], 0],
                                        ns,
                                        nsz_cur,
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            [store, i64, ['i64->ptr', to_slot], 0, new_ob],
                            ['call-void', "rt_w1s_gc_sweep_syms_2gen", tc, ns, ne, 0, 0, 0],
                            ['tc-store', 'remset-count', 0],
                            ['tc-store', 'gc-minor-cnt', ['+', ['tc-load', 'gc-minor-cnt'], 1]],
                            ['tc-store', 'gc-bytes-live', ['-', new_ob, os]],
                            [
                                'if',
                                ['and', ['!=', alt_s, 0], ['!=', alt_s, os], ['u>', alt_e, alt_s]],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['u>', ['-', alt_e, alt_s], nsz],
                                        [
                                            progn,
                                            ['sys-void', munmap, ns, ['-', ne, ns]],
                                            ['set!', ns, alt_s],
                                            ['set!', ne, alt_e],
                                            ['tc-store', 'nursery-start', alt_s],
                                            ['tc-store', 'nursery-end', alt_e],
                                            ['tc-store', 'nursery-size', ['-', alt_e, alt_s]]
                                        ],
                                        ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]]
                                    ],
                                    ['tc-store', 'old-alt-start', 0],
                                    ['tc-store', 'old-alt-end', 0]
                                ]
                            ],
                            ['hp-set', ns],
                            ['hl-set', ne],
                            ['call-void', "rt_w1s_sync_arenas", tc, ns],
                            [ret]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [old_used, i64, ['if', ['u>=', ob, os], ['-', ob, os], 0]],
                        [extra_need, i64, ['if', ['>', maj_req, 1], maj_req, 0]],
                        [need, i64, ['+', ['+', ['+', old_used, used_n], extra_need], 4096]],
                        [min_sz, i64, ['and', ['+', need, 4095], -4096]],
                        [s0, i64, ['+', ['tc-load', 'semi-size'], nsz]],
                        [new_sz, i64, ['if', ['u<', s0, 65536], 65536, s0]],
                        [new_old, i64, 0]
                    ],
                    [
                        while,
                        ['and', ['u<', new_sz, min_sz], ['u<', new_sz, 1073741824]],
                        ['set!', new_sz, [shl, new_sz, 1]]
                    ],
                    ['if', ['u<', new_sz, min_sz], ['set!', new_sz, min_sz]],
                    [
                        'if',
                        ['and', ['>', extra_need, 0], ['u>', new_sz, ['+', min_sz, nsz]]],
                        ['set!', new_sz, ['and', ['+', ['+', min_sz, nsz], 4095], -4096]]
                    ],
                    ['set!', new_old, [sys, mmap, 0, new_sz, 3, 34, -1, 0]],
                    [
                        'if',
                        ['and', ['or', ['<=', new_old, 0], ['u>', new_old, -4096]], ['u<', min_sz, new_sz]],
                        [progn, ['set!', new_sz, min_sz], ['set!', new_old, [sys, mmap, 0, new_sz, 3, 34, -1, 0]]]
                    ],
                    [
                        'if',
                        ['or', ['<=', new_old, 0], ['u>', new_old, -4096]],
                        [progn, ['call-void', "rt_gc_oom"], [ret]]
                    ],
                    [
                        'let*',
                        [
                            [tmp, ptr, [alloca, 8]],
                            [to_slot, i64, ['ptr->i64', tmp]],
                            [nsz_cur, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                            [osz_cur, i64, ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]]
                        ],
                        [store, i64, tmp, 0, new_old],
                        ['call-void', "rt_w1s_gc_scan_all_roots", tc, ns, ne, os, oe, to_slot, 1, 0],
                        [
                            'let*',
                            [
                                [
                                    final_to,
                                    i64,
                                    [call, "rt_w1s_gc_scan_major_loop", new_old, [load, i64, tmp, 0], ns, nsz_cur, os, osz_cur]
                                ],
                                [live_o, i64, ['-', final_to, new_old]],
                                [s_need, i64, [shl, live_o, 1]],
                                [s_cur, i64, ['if', ['u<', nsz, 65536], 65536, nsz]]
                            ],
                            ['call-void', "rt_w1s_gc_sweep_syms_2gen", tc, ns, ne, os, oe, 1],
                            ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['sys-void', munmap, os, ['-', oe, os]]],
                            ['tc-store', 'old-start', new_old],
                            ['tc-store', 'old-end', ['+', new_old, new_sz]],
                            ['tc-store', 'old-bump', final_to],
                            [
                                while,
                                ['and', ['u<=', s_cur, s_need], ['u<', s_cur, 1073741824]],
                                ['set!', s_cur, [shl, s_cur, 1]]
                            ],
                            ['tc-store', 'semi-size', s_cur],
                            ['tc-store', 'gc-bytes-live', live_o],
                            ['tc-store', 'remset-count', 0],
                            ['tc-store', 'gc-major-cnt', ['+', ['tc-load', 'gc-major-cnt'], 1]],
                            [
                                'if',
                                ['and', ['!=', alt_s, 0], ['!=', alt_s, os], ['u>', alt_e, alt_s]],
                                [
                                    'if',
                                    ['and', ['!=', ns, 0], ['u>', ['-', alt_e, alt_s], nsz]],
                                    [
                                        progn,
                                        ['sys-void', munmap, ns, ['-', ne, ns]],
                                        ['set!', ns, alt_s],
                                        ['set!', ne, alt_e],
                                        ['tc-store', 'nursery-start', alt_s],
                                        ['tc-store', 'nursery-end', alt_e],
                                        ['tc-store', 'nursery-size', ['-', alt_e, alt_s]]
                                    ],
                                    ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]]
                                ]
                            ],
                            ['tc-store', 'old-alt-start', 0],
                            ['tc-store', 'old-alt-end', 0],
                            [
                                'if',
                                ['!=', ns, 0],
                                [progn, ['hp-set', ns], ['hl-set', ne], ['call-void', "rt_w1s_sync_arenas", tc, ns]]
                            ],
                            [
                                'call-void',
                                "rt_w1s_old_trim",
                                new_old,
                                new_sz,
                                live_o,
                                extra_need,
                                ['if', ['!=', ns, 0], ['-', ne, ns], 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Compact no-BigInt `rt_w1n_f64_unbox_slow` and `rt_w1d_val_to_f32_bits` when BigInts are provably unconstructible.
% local
xa_be_wasm_diet_nobig_flt_routines() ->
    [
        [
            routine,
            "rt_w1n_f64_unbox_slow",
            [[x, val]],
            '->',
            [f64],
            [attrs, noguard],
            ['call-void', "rt_err_not_num"],
            [ret, ['bits->f64', 0]]
        ],
        [
            routine,
            "rt_w1d_val_to_f32_bits",
            [[x, val]],
            '->',
            [i32],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 0],
                    [
                        'let',
                        [[v, i64, [sar, w, 3]]],
                        ['if', ['==', v, 0], [ret, [trunc, i32, 0]]],
                        [
                            'let*',
                            [
                                [neg, i64, ['if', ['<', v, 0], 1, 0]],
                                [mag, i64, ['if', ['!=', neg, 0], ['-', 0, v], v]],
                                [lz, i64, [clz, mag]],
                                [norm64, i64, [shl, mag, lz]],
                                [exp, i64, ['-', 63, lz]],
                                [mant, i64, [shr, norm64, 40]],
                                [rem40, i64, ['and', norm64, 1099511627775]],
                                [rnd, i64, [shr, rem40, 39]],
                                [stk, i64, ['and', rem40, 549755813887]]
                            ],
                            [
                                'if',
                                ['and', ['!=', rnd, 0], ['or', ['!=', stk, 0], ['!=', ['and', mant, 1], 0]]],
                                [
                                    progn,
                                    ['set!', mant, ['+', mant, 1]],
                                    [
                                        'if',
                                        ['!=', [shr, mant, 24], 0],
                                        [progn, ['set!', mant, [shr, mant, 1]], ['set!', exp, ['+', exp, 1]]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[fbits, i64, ['or', [shl, ['+', exp, 127], 23], ['and', mant, 8388607]]]],
                                [ret, [trunc, i32, ['if', ['!=', neg, 0], ['or', fbits, 2147483648], fbits]]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216]],
                    [ret, ['f32->bits', ['f64->f32', [load, f64, ['i64->ptr', ['-', w, 5]], 8]]]]
                ],
                ['call-void', "rt_err_not_num"],
                [ret, [trunc, i32, 0]]
            ]
        ]
    ].

%% Zero-heap fixnum-only FFI scalar marshalers when `has-big` is nil and every `i64`/`u64`/`int` export param is guarded.
% local
xa_be_wasm_diet_ffi_fix_routines() ->
    [
        [
            routine,
            "rt_ffi_i64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [shl, x, 3]]],
                [
                    'if',
                    ['!=', [sar, s, 3], x],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_msg_i64ovf"]], [ret, [nil]]]
                ],
                [ret, ['i64->val', s]]
            ]
        ],
        [
            routine,
            "rt_ffi_u64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['u>', x, 1152921504606846975],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_msg_i64ovf"]], [ret, [nil]]]
            ],
            [ret, ['i64->val', [shl, x, 3]]]
        ],
        [
            routine,
            "rt_ffi_val_to_i64",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['==', ['and', w, 7], 0], [ret, [sar, w, 3]]],
                ['call-void', "rt_err_not_num"],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_ffi_val_to_u64",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    ['==', ['and', w, 7], 0],
                    [
                        'let',
                        [[n, i64, [sar, w, 3]]],
                        ['if', ['<', n, 0], [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_int_ovf"]], [ret, 0]]],
                        [ret, n]
                    ]
                ],
                ['call-void', "rt_err_not_num"],
                [ret, 0]
            ]
        ]
    ].

%% Assemble all compact Wasm32 runtime overrides for raw-level overlay (pruned by closed-world `caps`).
% local
xa_be_wasm_rt_diet_overrides_for(Caps, RtSet, CompactP, FfiFixP, McuP) ->
    UsesSyms = (not al_null(maps:get("uses-syms", Caps, nil))),
    UsesHeap = (not al_null(maps:get("uses-heap", Caps, nil))),
    HasBig = (not al_null(maps:get("has-big", Caps, nil))),
    HasFlt = ((not al_null(maps:get("has-f64", Caps, nil))) orelse
        (not al_null(maps:get("has-f64v", Caps, nil))) orelse
        (not al_null(maps:get("has-f32v", Caps, nil))) orelse
        (not al_null(maps:get("has-f64s", Caps, nil)))),
    R0 = [[routine, "rt_restore_heap_regs", nil, '->', nil, [attrs, noguard], [ret]] | al_cons(xa_be_wasm_diet_init_tc_routine(UsesSyms, UsesHeap, McuP), xa_append_fast(
    xa_be_wasm_diet_gc_hooks(UsesSyms, RtSet, CompactP),
    xa_append_fast(
        xa_be_wasm_diet_eq_routines(Caps, HasFlt, CompactP),
        xa_append_fast(
            xa_be_wasm_diet_hamt_routines(RtSet),
            xa_append_fast(xa_be_wasm_diet_f32_dot_routines(), xa_be_wasm_diet_sym_routines(true))
        )
    )
))],
    R0a = case (not al_null(maps:get("uses-arena", Caps, nil))) of
        true -> R0;
        false ->
            xa_append_fast(
                [
                    [routine, "rt_w1s_arena_grow", [[need, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
                    [routine, "rt_w1s_sync_arenas", [[tc, i64], [base_hp, i64]], '->', nil, [attrs, noguard], [ret]]
                ],
                R0
            )
    end,
    R0b = case al_truthy(CompactP) of
        true ->
            xa_append_fast(
                xa_be_wasm_diet_compact_gc_loops(),
                xa_append_fast(
                    xa_be_wasm_diet_compact_gc_run(),
                    xa_append_fast(
                        xa_be_wasm_diet_compact_sha256_routine(),
                        xa_append_fast(
                            xa_be_wasm_diet_compact_heap_routines(),
                            xa_append_fast(
                                xa_be_wasm_diet_compact_vec_routines(),
                                xa_append_fast(xa_be_wasm_diet_compact_fbip_beam_routines(), R0a)
                            )
                        )
                    )
                )
            );
        false -> R0a
    end,
    R0c = case (not al_null(maps:get("has-map", Caps, nil))) of
        true -> R0b;
        false ->
            xa_append_fast(
                [
                    [
                        routine,
                        "rt_w1d_hnode_eq",
                        [[hn1, val], [hn2, val], ['rem', i64], [slim, i64]],
                        '->',
                        [i64],
                        [attrs, noguard],
                        [ret, 0]
                    ],
                    [
                        routine,
                        "rt_w1d_hnode_eq_sb",
                        [[hn1, val], [hn2, val], ['rem', i64], [slim, i64]],
                        '->',
                        [i64],
                        [attrs, noguard],
                        [ret, 0]
                    ],
                    [routine, "rt_w1d_hnode_no_nan", [[hn, val]], '->', [i64], [attrs, noguard], [ret, 1]]
                ],
                R0b
            )
    end,
    R0d = case ((not al_null(maps:get("has-f64s", Caps, nil))) orelse
        (not al_null(maps:get("has-i64s", Caps, nil)))) of
        true -> R0c;
        false ->
            xa_append_fast(
                [
                    [
                        routine,
                        "rt_vec_ref_raw",
                        [[col, val], [idx, val], [is_i64, i64]],
                        '->',
                        [val],
                        [attrs, noguard],
                        ['call-void', "rt_err_type"],
                        [ret, [nil]]
                    ],
                    [
                        routine,
                        "rt_w1d_eq_cross_struct",
                        [[rs, val], [bv, val], [is_i64, i64], [nrem, i64], [slim, i64]],
                        '->',
                        [i64],
                        [attrs, noguard],
                        [ret, 0]
                    ]
                ],
                R0c
            )
    end,
    R1a = case al_truthy(HasBig) of
        true -> R0d;
        false ->
            xa_append_fast(
                xa_be_wasm_diet_nobig_flt_routines(),
                case al_truthy(FfiFixP) of
                    true -> xa_append_fast(xa_be_wasm_diet_ffi_fix_routines(), R0d);
                    false -> R0d
                end
            )
    end,
    R1 = case al_truthy(HasFlt) of
        true -> R1a;
        false -> xa_append_fast(xa_be_wasm_diet_no_f64_arith(RtSet), R1a)
    end,
    R2 = al_cons([
    routine,
    "rt_f64_parse_fast_raw",
    [[s, val], [slen, i64]],
    '->',
    [val],
    [attrs, noguard],
    [tailcall, "rt_w1n_f64_parse_general", s, slen]
], R1),
    R3 = xa_append_fast(
        xa_be_wasm_diet_fmt_num_routines(HasBig, CompactP),
        xa_append_fast(
            xa_be_wasm_diet_strbuf_i64_routines(),
            xa_append_fast(
                xa_be_wasm_diet_crc32c_routines(),
                xa_append_fast(
                    xa_be_wasm_diet_error_routines(),
                    xa_append_fast(
                        xa_be_wasm_diet_sget_routines(),
                        xa_append_fast(xa_be_wasm_diet_has_nan_routines(HasFlt), R2)
                    )
                )
            )
        )
    ),
    [xa_be_wasm_diet_put_routine(Caps, RtSet) | [xa_be_wasm_diet_at_routine(Caps, RtSet) | [xa_be_wasm_diet_str_routine(Caps, RtSet) | [xa_be_wasm_diet_fmt_inner_routine(Caps, RtSet) | [xa_be_wasm_diet_err_i64_routine(Caps) | al_cons(xa_be_wasm_diet_key_cmp_atom_routine(Caps), R3)]]]]].

%% True when `nm` is a generic arithmetic/formatting dispatcher whose `rt_f64_box` edge only runs if an f64 already exists.
% local
xa_be_wasm_generic_f64_hub_p(Nm) ->
    xa_be_wasm_str_case(
        Nm,
        (("rt_add2")("rt_sub2", "rt_mul2", "rt_div2", "rt_mod2", "rt_w1n_add_slow", "rt_w1n_sub_slow", "rt_w1n_mul_slow", "rt_b_f64_add", "rt_b_f64_sub", "rt_b_f64_mul", "rt_b_f64_div", "rt_w1n_f64_add_slow", "rt_w1n_f64_sub_slow", "rt_w1n_f64_mul_slow", "rt_w1n_f64_div_slow", "rt_w1d_raws_at", "rt_w1d_fmt_inner", "rt_f64_box", "rt_w1d_f64_box", "rt_ffi_box_f64", "rt_b_f64_vec_ref", "rt_b_f32_vec_ref", "rt_vec_ref_raw"))(true),
        else_(nil)
    ).

%% True when any non-hub surviving raw routine in `ks` calls `rt_f64_box` or `rt_w1d_f64_box`.
% local
xa_be_wasm_raw_has_f64_prod_p(Ks, BodyM, Td, BcloTbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            Nm = al_car(Ks),
            Bh = case al_truthy(xa_be_wasm_generic_f64_hub_p(Nm)) of
                true -> nil;
                false -> xa_sb_get(Nm, BodyM)
            end,
            Refs = case (Bh =:= nil orelse Bh =:= []) of
                true -> nil;
                false -> xa_air_rt_raw_scan_body(al_cdr(Bh), Td, BcloTbl, nil)
            end,
            case (al_truthy(xa_air_v_in_list_p("rt_f64_box", Refs)) orelse
                al_truthy(xa_air_v_in_list_p("rt_w1d_f64_box", Refs))) of
                true -> true;
                false -> xa_be_wasm_raw_has_f64_prod_p(al_cdr(Ks), BodyM, Td, BcloTbl)
            end
    end.

%% Set capability key `k` in `m` when already set or any runtime producer in `prods` survived in `rt-set`.
% local
xa_be_wasm_cap_or_rt(M, K, Prods, RtSet) ->
    case ((not al_null(maps:get(K, M, nil))) orelse al_truthy(xa_be_wasm_blk_live_p(Prods, RtSet))) of
        true -> al_put(M, K, true);
        false -> M
    end.

%% Refine closed-world capability flags from raw shaken `visited` + `body-m` before lowering, ensuring
%% runtime-constructed BigInts, typed vectors, slices, pids, symbols, arenas, heap, and floats are never missed.
% local
xa_be_wasm_refine_caps_raw(Caps0, Visited, BodyM, Td, BcloTbl) ->
    C1 = xa_be_wasm_cap_or_rt(
        Caps0,
        "has-big",
        [
            "rt_alloc_big",
            "rt_w1n_alloc_big_raw",
            "rt_i64_to_val",
            "rt_u64_to_val",
            "rt_w1d_i64_to_val",
            "rt_w1d_u64_to_val",
            "rt_w1d_alloc_big2",
            "rt_w1d_i128_to_val",
            "rt_big_norm",
            "rt_cstr_to_num"
        ],
        Visited
    ),
    C2 = xa_be_wasm_cap_or_rt(
        C1,
        "has-u8v",
        [
            "rt_b_u8_vec_make",
            "rt_b_u8_vec_from_list",
            "rt_w1d_u8_vec_make_slow",
            "rt_b_f64_vec_mask_filter",
            "rt_b_i32_vec_mask_range",
            "rt_b_sys_fd_read_bytes",
            "rt_b_fd_pread_u8",
            "rt_ffi_read_bytes"
        ],
        Visited
    ),
    C3 = xa_be_wasm_cap_or_rt(
        C2,
        "has-i32v",
        [
            "rt_b_i32_vec_make",
            "rt_b_i32_vec_from_list",
            "rt_w1d_i32_vec_make_slow",
            "rt_b_f64_vec_filter_sel",
            "rt_b_i32_vec_filter_range",
            "rt_b_i32_vec_filter_sel",
            "rt_b_i32_vec_pack_cond",
            "rt_b_i32_vec_add"
        ],
        Visited
    ),
    C4 = xa_be_wasm_cap_or_rt(
        C3,
        "has-i64v",
        [
            "rt_b_i64_vec_make",
            "rt_b_i64_vec_from_list",
            "rt_w1d_i64_vec_make_slow",
            "rt_b_i32_vec_hist",
            "rt_b_i64_vec_radix_part8",
            "rt_ffi_read_i64_vec"
        ],
        Visited
    ),
    C5 = xa_be_wasm_cap_or_rt(
        C4,
        "has-f32v",
        [
            "rt_b_f32_vec_make",
            "rt_b_f32_vec_from_list",
            "rt_w1d_f32_vec_make_slow",
            "rt_b_f32_vec_add",
            "rt_b_f32_vec_scale"
        ],
        Visited
    ),
    C6 = xa_be_wasm_cap_or_rt(
        C5,
        "has-f64v",
        [
            "rt_b_f64_vec_make",
            "rt_b_f64_vec_from_list",
            "rt_w1d_f64_vec_make_slow",
            "rt_b_f32_vec_dot_batch",
            "rt_b_f32_vec_dot_rows",
            "rt_b_i64_vec_hash_sum",
            "rt_b_i64_vec_radix_part8",
            "rt_ffi_read_f64_vec",
            "rt_b_fd_mmap_read_f64_vec"
        ],
        Visited
    ),
    C7 = xa_be_wasm_cap_or_rt(C6, "has-slice", ["rt_b_slice", "rt_w1d_slice_alloc_slow"], Visited),
    C7b = xa_be_wasm_cap_or_rt(C7, "has-pid", ["rt_b_spawn", "rt_b_self", "rt_b_make_pid"], Visited),
    C7c = xa_be_wasm_cap_or_rt(
        C7b,
        "has-ext-bytes",
        ["rt_ext_bytes_from_str", "rt_ext_bytes_slice", "rt_ffi_ext_bytes_wrap"],
        Visited
    ),
    C7d = xa_be_wasm_cap_or_rt(
        C7c,
        "has-mut-bytes",
        [
            "rt_mut_bytes_wrap",
            "rt_mut_bytes_len",
            "rt_mut_bytes_u8_at",
            "rt_mut_bytes_u16_at",
            "rt_mut_bytes_u32_at",
            "rt_mut_bytes_u8_set",
            "rt_mut_bytes_u16_set",
            "rt_mut_bytes_u32_set",
            "rt_mut_bytes_copy_from",
            "rt_mut_bytes_resolve"
        ],
        Visited
    ),
    C8 = xa_be_wasm_cap_or_rt(
        C7d,
        "uses-syms",
        [
            "rt_intern_buf",
            "rt_intern_buf_ptr",
            "rt_b_string_to_symbol",
            "rt_str_range_to_sym",
            "rt_init_syms_wasm"
        ],
        Visited
    ),
    C9 = xa_be_wasm_cap_or_rt(
        C8,
        "uses-arena",
        ["rt_arena_enter", "rt_arena_exit", "rt_arena_exit_mv", "rt_w2p_wasm_arena_unwind"],
        Visited
    ),
    C10 = xa_be_wasm_cap_or_rt(
        C9,
        "uses-heap",
        [
            "rt_alloc",
            "rt_alloc_slow",
            "rt_str_alloc",
            "rt_old_alloc",
            "rt_gc_run",
            "rt_b_cons",
            "rt_b_vec",
            "rt_b_map_from_pairs",
            "rt_intern_buf_ptr"
        ],
        Visited
    ),
    C11 = case al_truthy(maps:get("uses-syms", C10, nil)) of
        true -> al_put(C10, "uses-heap", true);
        false -> C10
    end,
    HasF64 = case (not al_null(maps:get("has-f64", C11, nil))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(maps:get("has-f64v", C11, nil))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_null(maps:get("has-f32v", C11, nil))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case ((not al_null(maps:get("rt_f64_box", Visited, nil))) orelse
                                (not al_null(maps:get("rt_w1d_f64_box", Visited, nil)))) of
                                true ->
                                    xa_be_wasm_raw_has_f64_prod_p(maps:keys(Visited), BodyM, Td, BcloTbl);
                                false -> nil
                            end
                    end
            end
    end,
    case al_truthy(HasF64) of
        true -> al_put(C11, "has-f64", true);
        false -> C11
    end.

%% Overlay Alien-S routine forms `forms` onto `(list body-m alias-m sigs lbl-m form-m ovr-set)`.
% local
xa_be_wasm_overlay_forms(Forms, St, MarkOvr) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> St;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                true ->
                    Hdr = xa_air_rt_parse_routine_hdr(F),
                    Nm = al_nth(0, Hdr),
                    Ps = al_nth(1, Hdr),
                    Rs = al_nth(2, Hdr),
                    Ats = al_nth(3, Hdr),
                    Bd = al_nth(4, Hdr),
                    Ar = case al_truthy(xa_air_rt_variadic_rt_p(Nm)) of
                        true -> -1;
                        false -> xa_list_len(Ps)
                    end,
                    xa_be_wasm_overlay_forms(
                        al_cdr(Forms),
                        [
                            xa_sb_put(Nm, Bd, al_nth(0, St)),
                            xa_air_rt_shake_reg_attr_aliases(Ats, Nm, xa_sb_put(Nm, Nm, al_nth(1, St))),
                            xa_sb_put(Nm, Rs, al_nth(2, St)),
                            xa_air_rt_reg_entry_aliases(Ats, Ar, xa_sb_put(Nm, [Nm, nil, Ar], al_nth(3, St))),
                            al_put(al_nth(4, St), Nm, F),
                            case al_truthy(MarkOvr) of
                                true -> al_put(al_nth(5, St), Nm, true);
                                false -> al_nth(5, St)
                            end
                        ],
                        MarkOvr
                    );
                false -> xa_be_wasm_overlay_forms(al_cdr(Forms), St, MarkOvr)
            end
    end.

%% Collect exact Wasm32 runtime roots from user AIR operands `ops` (`const-p` true only for `h.const`).
% local
xa_be_wasm_root_ops(Ops, Dm, ConstP, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            A1 = xa_air_v_op_arg1(Op),
            Acc1 = case (al_truthy(ConstP) andalso
                (Tg =:= 'imm-sym') andalso
                (not (string:lowercase(al_str(A1)) =:= "t"))) of
                true -> ["rt_init_syms_wasm" | al_cons("rt_intern_buf_ptr", Acc)];
                false -> case (al_truthy(ConstP) andalso
                    (Tg =:= 'imm-i') andalso
                    is_number(A1) andalso
                    (not is_float(A1)) andalso
                    (not al_truthy(xa_be_a64_fixnum_fits(A1)))) of
                    true -> ["rt_init_bigs_wasm" | al_cons("rt_cstr_to_num", Acc)];
                    false -> case (Tg =:= 'imm-data') of
                        true -> E = case (Dm =:= nil orelse Dm =:= []) of
                            true -> nil;
                            false -> maps:get(A1, Dm, nil)
                        end,
                        Kd = case (E =:= nil orelse E =:= []) of
                            true -> "";
                            false -> al_nth(0, E)
                        end,
                        case (Kd =:= "symbol") of
                            true -> ["rt_init_syms_wasm" | al_cons("rt_intern_buf_ptr", Acc)];
                            false -> case (Kd =:= "bigint") of
                                true -> ["rt_init_bigs_wasm" | al_cons("rt_cstr_to_num", Acc)];
                                false -> case ((Kd =:= "pair") orelse (Kd =:= "vec") orelse (Kd =:= "map")) of
                                    true -> ["rt_b_cons" | ["rt_b_vec" | ["rt_w2p_alloc_vec_nil" | ["rt_rem_slot" | ["rt_b_map_from_pairs" | ["rt_init_syms_wasm" | al_cons("rt_intern_buf_ptr", Acc)]]]]]];
                                    false -> Acc
                                end
                            end
                        end;
                        false -> Acc
                    end
                end
            end,
            xa_be_wasm_root_ops(al_cdr(Ops), Dm, ConstP, Acc1)
    end.

%% Collect exact Wasm32 runtime roots from user AIR instructions `i..n-1` onto `acc`.
% local
xa_be_wasm_root_insts(Insts, I, N, Dm, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            A0 = xa_be_wasm_root_ops(Args, Dm, (Op =:= "h.const"), Acc),
            A1 = case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                true -> Cn = xa_air_v_callee_name(Args),
                case (is_list(Cn) andalso al_truthy(string_eq_at(Cn, 0, "rt_"))) of
                    true -> al_cons(Cn, A0);
                    false -> A0
                end;
                false -> case (Op =:= "l.sym.addr") of
                    true -> Sn = al_str(xa_air_v_op_arg1(al_car(Args))),
                    case al_truthy(string_eq_at(Sn, 0, "rt_")) of
                        true -> al_cons(Sn, A0);
                        false -> A0
                    end;
                    false -> case (Op =:= "l.alloc") of
                        true -> ["rt_cons_slow" | ["rt_alloc_slow" | ["rt_alloc" | al_cons("rt_gc_run", A0)]]];
                        false -> case (Op =:= "l.alloc.fill") of
                            true -> ["rt_alloc_slow" | ["rt_alloc" | ["rt_gc_run" | ["rt_wasm_alloc_fill" | al_cons("rt_rem_slot", A0)]]]];
                            false -> case (Op =:= "l.store.wb") of
                                true -> al_cons("rt_rem_slot", A0);
                                false -> case (Op =:= "h.clo.new") of
                                    true -> case (xa_list_len(Args) > 1) of
                                        true -> ["rt_alloc_clo" | ["rt_rem_slot" | ["rt_alloc_slow" | ["rt_gc_run" | al_cons("rt_err_arity_clo", A0)]]]];
                                        false -> al_cons("rt_err_arity_clo", A0)
                                    end;
                                    false -> case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
                                        true -> ["rt_err_notfn" | al_cons("rt_err_arity_clo", A0)];
                                        false -> case ((Op =:= "l.sdiv") orelse (Op =:= "l.udiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.urem")) of
                                            true -> al_cons("rt_div_zero", A0);
                                            false -> case ((Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit")) of
                                                true -> ["rt_arena_enter" | ["rt_arena_exit" | ["rt_arena_exit_mv" | ["rt_arena_unwind_to_depth" | al_cons("rt_w2p_wasm_arena_unwind", A0)]]]];
                                                false -> case (Op =:= "l.bswap") of
                                                    true -> al_cons("rt_wasm_bswap64", A0);
                                                    false -> case (Op =:= "l.mulh") of
                                                        true -> al_cons("rt_wasm_mulh", A0);
                                                        false -> case (Op =:= "l.umulh") of
                                                            true -> al_cons("rt_wasm_umulh", A0);
                                                            false -> case (Op =:= "l.sys") of
                                                                true -> al_cons(("rt_wasm_sys_" ++ al_str(xa_air_v_op_arg1(al_car(Args)))), A0);
                                                                false -> case ((Op =:= "l.fma") orelse (Op =:= "v.fma")) of
                                                                    true -> ["rt_fma_soft_f64" | al_cons("rt_fma_soft_f32", A0)];
                                                                    false -> case ((Op =:= "l.fmsub") orelse (Op =:= "v.fmsub")) of
                                                                        true -> ["rt_fmsub_soft_f64" | al_cons("rt_fmsub_soft_f32", A0)];
                                                                        false -> case ((Op =:= "l.f16.widen") orelse (Op =:= "v.f16.widen")) of
                                                                            true -> al_cons("rt_f16_to_f32", A0);
                                                                            false -> case ((Op =:= "l.f16.narrow") orelse (Op =:= "v.f16.narrow")) of
                                                                                true -> al_cons("rt_f32_to_f16", A0);
                                                                                false -> A0
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_be_wasm_root_insts(Insts, al_wrap((I + 1)), N, Dm, A1)
    end.

%% Collect exact Wasm32 runtime roots across blocks `bi..nb-1` of a user function (including `unreachable` -> `rt_err_type`).
% local
xa_be_wasm_root_blks(Blks, Bi, Nb, Dm, Acc) ->
    case (Bi >= Nb) of
        true -> Acc;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            A0 = xa_be_wasm_root_insts(Insts, 0, xa_air_v_ninsts(Insts), Dm, Acc),
            Tm = xa_air_blk_term(B),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            A1 = xa_be_wasm_root_ops(Targs, Dm, nil, A0),
            Rg = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (not al_null(xa_be_wasm_retguard(xa_air_term_attrs(Tm))))) of
                true -> ["rt_wasm_retguard" | ["rt_wasm_retguard_state" | ["rt_err_i64_val" | al_cons("rt_err_type", A1)]]];
                false -> A1
            end,
            A2 = case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u") orelse (Top =:= "tailcall.rt")) of
                true -> Cn = xa_air_v_callee_name(Targs),
                case (is_list(Cn) andalso al_truthy(string_eq_at(Cn, 0, "rt_"))) of
                    true -> al_cons(Cn, Rg);
                    false -> Rg
                end;
                false -> case (Top =:= "tailcall.clo") of
                    true -> ["rt_err_notfn" | al_cons("rt_err_arity_clo", Rg)];
                    false -> case (Top =:= "trap") of
                        true -> K = al_str(xa_air_v_op_arg1(al_car(Targs))),
                        al_cons(case (K =:= "user") of
    true -> "rt_b_error";
    false -> case (K =:= "user_str") of
        true -> "rt_wasm_error_str";
        false -> xa_air_rt_trap_label(K)
    end
end, Rg);
                        false -> case (Top =:= "unreachable") of
                            true -> al_cons("rt_err_type", Rg);
                            false -> Rg
                        end
                    end
                end
            end,
            xa_be_wasm_root_blks(Blks, al_wrap((Bi + 1)), Nb, Dm, A2)
    end.

%% Collect exact Wasm32 runtime roots across all user functions `fns`.
% local
xa_be_wasm_root_fns(Fns, Dm, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_be_wasm_root_fns(al_cdr(Fns), Dm, xa_be_wasm_root_blks(Blks, 0, xa_air_v_nblks(Blks), Dm, Acc))
    end.

%% True when `s` is a built-in Wasm32 backend intrinsic or unconditionally emitted Wasm static data cell (safe on the
%% zero-portable fast path without overlaying `xa-be-wasm-rt-diet-overrides-for`).
% local
xa_be_wasm_fast_builtin_p(S) ->
    ((S =:= "rt_wasm_memory_size") orelse
        (S =:= "rt_wasm_memory_grow") orelse
        (S =:= "rt_wasm_host_write") orelse
        (S =:= "rt_wasm_host_read") orelse
        (S =:= "rt_wasm_host_exit") orelse
        (S =:= "rt_wasm_clock_ns") orelse
        (S =:= "rt_wasm_wall_ns") orelse
        (S =:= "rt_wasm_stack_trap") orelse
        (S =:= "rt_wasm_oob_trap") orelse
        (S =:= "rt_wasm_sync_memlim") orelse
        (S =:= "rt_wasm_host_return") orelse
        (S =:= "rt_wasm_reset_state") orelse
        (S =:= "rt_wasm_leaf_cold") orelse
        (S =:= "rt_wasm_msg_i64ovf") orelse
        (S =:= "rt_wasm_restore_state") orelse
        (S =:= "rt_wasm_image_end") orelse
        (S =:= "rt_wasm_mmap_base") orelse
        (S =:= "rt_wasm_mm_brk") orelse
        (S =:= "rt_wasm_mm_free") orelse
        (S =:= "rt_wasm_ffi_base") orelse
        (S =:= "rt_wasm_ffi_extent") orelse
        (S =:= "rt_wasm_ffi_free_head") orelse
        (S =:= "rt_wasm_ffi_limit") orelse
        (S =:= "rt_wasm_msg_oob") orelse
        (S =:= "rt_wasm_msg_stk") orelse
        (S =:= "rt_wasm_sp_nl") orelse
        (S =:= "rt_wasm_tail_argv") orelse
        (S =:= "rt_wasm_scratch_cells") orelse
        (S =:= "rt_wasm_static_str_t") orelse
        (S =:= "rt_wasm_static_sym_t") orelse
        (S =:= "rt_semi_size") orelse
        (S =:= "rt_hash_seed") orelse
        (S =:= "rt_val_empty_str") orelse
        (S =:= "rt_str_empty") orelse
        (S =:= "rt_val_t") orelse
        (S =:= "rt_main_stk_limit")).

%% True when every symbol in `ks` is either in `own-alias` or a built-in Wasm32 intrinsic/static data cell.
% local
xa_be_wasm_all_fast_ok_p(Ks, OwnAlias) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            S = al_car(Ks),
            case (al_truthy(xa_sb_has_p(S, OwnAlias)) orelse al_truthy(xa_be_wasm_fast_builtin_p(S))) of
                true -> xa_be_wasm_all_fast_ok_p(al_cdr(Ks), OwnAlias);
                false -> nil
            end
    end.

%% Filter routine forms in `forms` to those visited in `vis` and matching `want-ovr` membership in `ovr-set`.
% local
xa_be_wasm_pick_forms(Forms, Vis, OvrSet, WantOvr, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                true ->
                    Nm = xa_air_rt_routine_name(F),
                    Keep = ((not al_null(maps:get(Nm, Vis, nil))) andalso
                        ((not al_null(maps:get(Nm, OvrSet, nil))) =:= WantOvr)),
                    xa_be_wasm_pick_forms(
                        al_cdr(Forms),
                        Vis,
                        OvrSet,
                        WantOvr,
                        case al_truthy(Keep) of
                            true -> al_cons(F, Acc);
                            false -> Acc
                        end
                    );
                false -> xa_be_wasm_pick_forms(al_cdr(Forms), Vis, OvrSet, WantOvr, Acc)
            end
    end.

%% Collect visited own/override forms from `form-m` in deterministic order `names` (deduplicated via `seen`).
% local
xa_be_wasm_pick_own(Names, Vis, FormM, Seen, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            case (al_null(maps:get(Nm, Vis, nil)) orelse (not al_null(maps:get(Nm, Seen, nil)))) of
                true -> xa_be_wasm_pick_own(al_cdr(Names), Vis, FormM, Seen, Acc);
                false ->
                    F = maps:get(Nm, FormM, nil),
                    xa_be_wasm_pick_own(
                        al_cdr(Names),
                        Vis,
                        FormM,
                        al_put(Seen, Nm, true),
                        case (F =:= nil orelse F =:= []) of
                            true -> Acc;
                            false -> al_cons(F, Acc)
                        end
                    )
            end
    end.

%% True when maps `m1` and `m2` contain the exact same key set (used for monotonic fixpoint convergence).
% local
xa_be_wasm_map_eq_p(M1, M2) ->
    case (al_len(M1) =:= al_len(M2)) of
        true ->
            xa_be_wasm_nf_all_in_p(maps:keys(M1), M2);
        false -> nil
    end.

%% Compute exact raw-shaking roots for one fixpoint iteration given base `roots`, current `caps`, and previous `vis`.
% local
xa_be_wasm_rt_iter_roots(Roots, Caps, Vis) ->
    W0 = case al_truthy(maps:get("uses-heap", Caps, nil)) of
        true -> xa_append_fast(["rt_gc_run", "rt_alloc_slow", "rt_rem_slot", "rt_wasm_alloc_fill"], Roots);
        false -> Roots
    end,
    W1 = case al_truthy(maps:get("uses-arena", Caps, nil)) of
        true -> xa_append_fast(["rt_arena_unwind_to_depth", "rt_w2p_wasm_arena_unwind"], W0);
        false -> W0
    end,
    W2 = case al_truthy(maps:get("uses-syms", Caps, nil)) of
        true -> ["rt_init_syms_wasm" | al_cons("rt_intern_buf_ptr", W1)];
        false -> W1
    end,
    W3 = case al_truthy(maps:get("has-big", Caps, nil)) of
        true -> ["rt_init_bigs_wasm" | al_cons("rt_cstr_to_num", W2)];
        false -> W2
    end,
    W4 = case ((not (Vis =:= nil orelse Vis =:= [])) andalso al_truthy(maps:get("rt_call_clo", Vis, nil))) of
        true -> al_cons("rt_err_notfn", W3);
        false -> W3
    end,
    case ((not (Vis =:= nil orelse Vis =:= [])) andalso al_truthy(maps:get("rt_call_clo_vec", Vis, nil))) of
        true -> ["rt_err_notfn" | ["rt_err_not_vec" | al_cons("rt_prim_oob", W4)]];
        false -> W4
    end.

%% True when S-expr `x` is a strippable ext-bytes (`sub`/`kind` 64, `code` 22) or mut-bytes (`sub`/`kind` 96, `code` 23)
%% atomic equality test under `(strip-eb strip-mb)`.
% local
xa_be_wasm_eb_atom_test_p(X, StripEb, StripMb) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case (al_car(X) =:= '==') of
                true ->
                    case al_pairp(al_cdr(X)) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(X))) of
                                true ->
                                    case al_null(al_cdr(al_cdr(al_cdr(X)))) of
                                        true ->
                                            case case al_truthy(StripEb) of
                                                true ->
                                                    ((((al_nth(1, X) =:= sub) orelse (al_nth(1, X) =:= kind)) andalso (al_nth(2, X) =:= 64)) orelse
                                                        ((al_nth(1, X) =:= code) andalso (al_nth(2, X) =:= 22)));
                                                false -> nil
                                            end of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case al_truthy(StripMb) of
                                                        true ->
                                                            ((((al_nth(1, X) =:= sub) orelse (al_nth(1, X) =:= kind)) andalso (al_nth(2, X) =:= 96)) orelse
                                                                ((al_nth(1, X) =:= code) andalso (al_nth(2, X) =:= 23)));
                                                        false -> nil
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every element of `xs` satisfies `xa-be-wasm-eb-atom-test-p`.
% local
xa_be_wasm_eb_all_atoms_p(Xs, StripEb, StripMb) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not al_truthy(xa_be_wasm_eb_atom_test_p(al_car(Xs), StripEb, StripMb))) of
            true -> nil;
            false -> xa_be_wasm_eb_all_atoms_p(al_cdr(Xs), StripEb, StripMb)
        end
    end.

%% True when S-expr `x` is a strippable test (single equality or `(or ...)` whose arms are all strippable).
% local
xa_be_wasm_eb_test_p(X, StripEb, StripMb) ->
    case xa_be_wasm_eb_atom_test_p(X, StripEb, StripMb) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case (al_car(X) =:= 'or') of
                        true ->
                            case al_pairp(al_cdr(X)) of
                                true ->
                                    xa_be_wasm_eb_all_atoms_p(al_cdr(X), StripEb, StripMb);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Strip unreachable ext-bytes/mut-bytes arms and revert ext-bytes GC bitmasks in one Alien-S expression.
%% Uses explicit continuation stack so Stage-0 compliance holds (zero non-tail direct self-recursion).
% local
xa_be_wasm_strip_eb_expr(Expr, StripEb, StripMb) ->
    xa_be_wasm_strip_eb_step(Expr, StripEb, StripMb, nil).

%% Continuation trampoline for `xa-be-wasm-strip-eb-expr`.
% local
xa_be_wasm_strip_eb_step(X, StripEb, StripMb, K) ->
    case (al_truthy(StripEb) andalso (X =:= 38306088)) of
        true -> xa_be_wasm_strip_eb_cont(38305832, StripEb, StripMb, K);
        false -> case (al_truthy(StripEb) andalso (X =:= 577282360)) of
            true -> xa_be_wasm_strip_eb_cont(577282104, StripEb, StripMb, K);
            false -> case (al_truthy(StripEb) andalso (X =:= 577282362)) of
                true -> xa_be_wasm_strip_eb_cont(577282106, StripEb, StripMb, K);
                false -> case (not (is_list(X) andalso X =/= [])) of
                    true -> xa_be_wasm_strip_eb_cont(X, StripEb, StripMb, K);
                    false -> case ((al_car(X) =:= 'if') andalso
                        al_pairp(al_cdr(X)) andalso
                        al_truthy(xa_be_wasm_eb_test_p(al_nth(1, X), StripEb, StripMb)) andalso
                        al_null(al_cdr(al_cdr(al_cdr(X))))) of
                        true -> xa_be_wasm_strip_eb_cont([progn], StripEb, StripMb, K);
                        false -> xa_be_wasm_strip_eb_list(X, nil, (al_car(X) =:= 'or'), StripEb, StripMb, K)
                    end
                end
            end
        end
    end.

%% Strip elements of list `xs`, dropping strippable tests from `(or ...)` forms and unwrapping 1-arm `(or a)`.
% local
xa_be_wasm_strip_eb_list(Xs, Acc, OrP, StripEb, StripMb, K) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Res = lists:reverse(Acc),
        V = case (al_truthy(OrP) andalso
            (is_list(Res) andalso Res =/= []) andalso
            al_pairp(al_cdr(Res)) andalso
            al_null(al_cdr(al_cdr(Res)))) of
            true -> al_car(al_cdr(Res));
            false -> Res
        end,
        xa_be_wasm_strip_eb_cont(V, StripEb, StripMb, K);
        false -> case (al_truthy(OrP) andalso al_truthy(xa_be_wasm_eb_test_p(al_car(Xs), StripEb, StripMb))) of
            true -> xa_be_wasm_strip_eb_list(al_cdr(Xs), Acc, OrP, StripEb, StripMb, K);
            false -> xa_be_wasm_strip_eb_step(al_car(Xs), StripEb, StripMb, al_cons([Acc, al_cdr(Xs), OrP], K))
        end
    end.

%% Apply one continuation frame of `xa-be-wasm-strip-eb-step`.
% local
xa_be_wasm_strip_eb_cont(V, StripEb, StripMb, K) ->
    case (K =:= nil orelse K =:= []) of
        true -> V;
        false ->
            Fr = al_car(K),
            xa_be_wasm_strip_eb_list(
                al_nth(1, Fr),
                al_cons(V, al_nth(0, Fr)),
                al_nth(2, Fr),
                StripEb,
                StripMb,
                al_cdr(K)
            )
    end.

%% Shared routine names stripped of ext-bytes/mut-bytes arms when those types are absent.
% local
xa_be_wasm_eb_names() ->
    [
        "rt_type_name",
        "rt_w1d_hash_d",
        "rt_wasm_retguard",
        "rt_gc_scan_obj",
        "rt_w1s_gc_scan_major_loop",
        "rt_w1s_gc_scan_minor_loop",
        "rt_w1s_arena_evac_val",
        "rt_w1s_evac_slots",
        "rt_w1s_remset_ptr_obj_p",
        "rt_w1s_gc_scan_obj_2gen",
        "rt_w1s_gc_scan_obj_minor"
    ].

%% Collect routine forms matching `xa-be-wasm-eb-names` into a name -> form map for zero-bloat Wasm32 pruning.
% local
xa_be_wasm_eb_collect_forms(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xa_be_wasm_eb_collect_forms(
                al_cdr(Forms),
                case ((is_list(F) andalso F =/= []) andalso
                    (xa_air_rt_kw_str(al_car(F)) =:= "routine") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_list(al_nth(1, F)) andalso
                    al_truthy(xa_tgt_impl_has_p(xa_be_wasm_eb_names(), al_nth(1, F)))) of
                    true -> al_put(Acc, al_nth(1, F), F);
                    false -> Acc
                end
            )
    end.

%% Produce stripped Wasm32 overrides for shared routines containing kind-64/96 / code-22/23 arms when absent.
% local
xa_be_wasm_eb_zero_bloat_overrides(Caps, EbFmap, StBase) ->
    StripEb = (not al_truthy(maps:get("has-ext-bytes", Caps, nil))),
    StripMb = (not al_truthy(maps:get("has-mut-bytes", Caps, nil))),
    case ((not al_truthy(StripEb)) andalso (not al_truthy(StripMb))) of
        true -> nil;
        false -> xa_be_wasm_eb_zb_loop(xa_be_wasm_eb_names(), EbFmap, al_nth(4, StBase), StripEb, StripMb, nil)
    end.

%% Lookup and strip each named routine in `nms` from `ovrmap` (preferred) or `base-fmap`, prepending to `acc`.
% local
xa_be_wasm_eb_zb_loop(Nms, BaseFmap, Ovrmap, StripEb, StripMb, Acc) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Nms),
            F0 = maps:get(Nm, Ovrmap, nil),
            F = case (F0 =:= nil orelse F0 =:= []) of
                true -> maps:get(Nm, BaseFmap, nil);
                false -> F0
            end,
            xa_be_wasm_eb_zb_loop(
                al_cdr(Nms),
                BaseFmap,
                Ovrmap,
                StripEb,
                StripMb,
                case (F =:= nil orelse F =:= []) of
                    true -> Acc;
                    false -> al_cons(xa_be_wasm_strip_eb_expr(F, StripEb, StripMb), Acc)
                end
            )
    end.

%% Run monotonic capability-refinement and raw runtime shaking to a genuine fixpoint (fails closed if `rem` exhausts).
% local
xa_be_wasm_rt_fixpoint(Rem, Caps, Vis, St0, RtFullSet, OwnBase, BaseRoots, Td, BcloTbl, CompactP, EbFmap, FfiFixP, McuP) ->
    Ovrs0 = xa_append_fast(
        OwnBase,
        xa_append_fast(
            xa_be_wasm_rt_override_routines(),
            xa_append_fast(
                xa_be_wasm_bulk_rt_overrides(),
                xa_append_fast(
                    xa_be_wasm_r5_png_overrides(),
                    xa_be_wasm_rt_diet_overrides_for(Caps, RtFullSet, CompactP, FfiFixP, McuP)
                )
            )
        )
    ),
    StPre = xa_be_wasm_overlay_forms(Ovrs0, St0, true),
    Zb = xa_be_wasm_eb_zero_bloat_overrides(Caps, EbFmap, StPre),
    St = case (Zb =:= nil orelse Zb =:= []) of
        true -> StPre;
        false -> xa_be_wasm_overlay_forms(Zb, StPre, true)
    end,
    W = xa_be_wasm_rt_iter_roots(BaseRoots, Caps, Vis),
    VisNext = xa_air_rt_raw_worklist_indexed(W, #{}, al_nth(1, St), al_nth(0, St), Td, BcloTbl, nil),
    CapsNext = xa_be_wasm_refine_caps_raw(Caps, VisNext, al_nth(0, St), Td, BcloTbl),
    case ((not (Vis =:= nil orelse Vis =:= [])) andalso
        al_truthy(xa_be_wasm_map_eq_p(Caps, CapsNext)) andalso
        al_truthy(xa_be_wasm_map_eq_p(Vis, VisNext))) of
        true -> [CapsNext, VisNext, St];
        false -> case (Rem =< 1) of
            true -> error("xa-be-wasm: runtime capability/shaking fixpoint did not converge");
            false -> xa_be_wasm_rt_fixpoint(
                al_wrap((Rem - 1)),
                CapsNext,
                VisNext,
                St0,
                RtFullSet,
                OwnBase,
                BaseRoots,
                Td,
                BcloTbl,
                CompactP,
                EbFmap,
                FfiFixP,
                McuP
            )
        end
    end.

%% Collect exact `rt_ffi_*` param marshalers for export-c parameter list `ps`.
% local
xa_be_wasm_exp_proots(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_exp_proots(
                al_cdr(Ps),
                xa_be_wasm_str_case(
                    al_str(al_cdr(al_car(Ps))),
                    (("i64")("int", "i32"))(al_cons("rt_ffi_i64_to_val", Acc)),
                    (("u64")("u32", "c-ptr"))(al_cons("rt_ffi_u64_to_val", Acc)),
                    ("bool")(al_cons("rt_ffi_bool_to_val", Acc)),
                    (("f64")("f32"))(al_cons("rt_ffi_box_f64", Acc)),
                    ("c-str")(al_cons("rt_ffi_cstr_to_val", Acc)),
                    ("c-bytes")(al_cons("rt_ffi_cbytes_to_val", Acc)),
                    ("c-mut-bytes")(al_cons("rt_ffi_cmutbytes_to_val", Acc)),
                    else_(Acc)
                )
            )
    end.

%% Collect exact `rt_ffi_*` param and return marshalers required across all export-c descriptors `exps`.
% local
xa_be_wasm_exp_roots(Exps, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Acc;
        false ->
            D = al_car(Exps),
            A0 = xa_be_wasm_exp_proots(xa_ffi_exp_params(D), Acc),
            xa_be_wasm_exp_roots(
                al_cdr(Exps),
                xa_be_wasm_str_case(
                    al_str(xa_ffi_exp_ret(D)),
                    (("i64")("int"))(al_cons("rt_ffi_val_to_i64", A0)),
                    ("u64")(al_cons("rt_ffi_val_to_u64", A0)),
                    ("i32")(al_cons("rt_ffi_val_to_i32", A0)),
                    (("u32")("c-ptr"))(al_cons("rt_ffi_val_to_u32", A0)),
                    ("bool")(al_cons("rt_ffi_val_to_bool", A0)),
                    ("f64")(al_cons("rt_ffi_val_to_f64", A0)),
                    ("f32")(al_cons("rt_ffi_val_to_f32", A0)),
                    else_(A0)
                )
            )
    end.

%% Scan instructions `i..n-1` of an entry guard block, recording `rt_wasm_chk_i64` vars until the first non-guard op.
% local
xa_be_wasm_fn_fix_insts(Insts, I, N, Ok) ->
    case (I >= N) of
        true -> al_cons(true, Ok);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "call.rt") andalso
                (xa_air_v_callee_name(Args) =:= "rt_wasm_chk_i64") andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                true -> xa_be_wasm_fn_fix_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    al_put(Ok, xa_air_v_op_arg1(al_nth(1, Args)), true)
                );
                false -> case ((Op =:= "l.val.bits") orelse
                    (Op =:= "l.and") orelse
                    (Op =:= "l.eq") orelse
                    (Op =:= "l.ne") orelse
                    (Op =:= "h.const") orelse
                    (Op =:= "h.refine")) of
                    true -> xa_be_wasm_fn_fix_insts(Insts, al_wrap((I + 1)), N, Ok);
                    false -> al_cons(nil, Ok)
                end
            end
    end.

%% Walk entry fixnum-guard blocks of `fn` (supporting both outlined `rt_wasm_chk_i64` and raw `br` -> `trap i64` diamonds).
% local
xa_be_wasm_fn_fix_walk(Blks, Bidx, Bi, Rem, Ok) ->
    case ((Bi =:= nil orelse Bi =:= []) orelse (Rem =< 0)) of
        true -> Ok;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Insts),
            Sr = xa_be_wasm_fn_fix_insts(Insts, 0, Ni, Ok),
            Ok1 = al_cdr(Sr),
            Tm = xa_air_blk_term(B),
            case (al_null(al_car(Sr)) orelse (Tm =:= nil orelse Tm =:= [])) of
                true -> Ok1;
                false ->
                    Top = al_str(xa_air_term_op(Tm)),
                    Ta = xa_air_term_args(Tm),
                    case ((Top =:= "jump") andalso
                        (is_list(Ta) andalso Ta =/= []) andalso
                        (al_car(al_car(Ta)) =:= 'blk-ref') andalso
                        al_null(al_nth(2, al_car(Ta)))) of
                        true -> xa_be_wasm_fn_fix_walk(
                            Blks,
                            Bidx,
                            maps:get(al_nth(1, al_car(Ta)), Bidx, nil),
                            al_wrap((Rem - 1)),
                            Ok1
                        );
                        false -> case ((Top =:= "br") andalso
                            (xa_list_len(Ta) >= 3) andalso
                            (xa_air_v_op_tag(al_car(Ta)) =:= var) andalso
                            (al_car(al_nth(1, Ta)) =:= 'blk-ref') andalso
                            al_null(al_nth(2, al_nth(1, Ta))) andalso
                            (al_car(al_nth(2, Ta)) =:= 'blk-ref') andalso
                            al_null(al_nth(2, al_nth(2, Ta)))) of
                            true -> Gv = xa_be_wasm_blk_tag0_var(Insts, 0, Ni, xa_air_v_op_arg1(al_car(Ta)), #{}, #{}, #{}),
                            case (Gv =:= nil orelse Gv =:= []) of
                                true -> Ok1;
                                false ->
                                    OkBn = al_nth(1, case al_truthy(al_cdr(Gv)) of
    true -> al_nth(1, Ta);
    false -> al_nth(2, Ta)
end),
                                    TrBi = maps:get(al_nth(1, case al_truthy(al_cdr(Gv)) of
    true -> al_nth(2, Ta);
    false -> al_nth(1, Ta)
end), Bidx, nil),
                                    Tb = case (TrBi =:= nil orelse TrBi =:= []) of
                                        true -> nil;
                                        false -> xa_air_v_blk_at(Blks, TrBi)
                                    end,
                                    Ttm = case (Tb =:= nil orelse Tb =:= []) of
                                        true -> nil;
                                        false -> xa_air_blk_term(Tb)
                                    end,
                                    Tta = case (Ttm =:= nil orelse Ttm =:= []) of
                                        true -> nil;
                                        false -> xa_air_term_args(Ttm)
                                    end,
                                    case ((not (Tb =:= nil orelse Tb =:= [])) andalso
                                        (xa_air_v_ninsts(xa_air_blk_insts(Tb)) =:= 0) andalso
                                        (not (Ttm =:= nil orelse Ttm =:= [])) andalso
                                        (al_str(xa_air_term_op(Ttm)) =:= "trap") andalso
                                        (xa_list_len(Tta) =:= 2) andalso
                                        (al_str(xa_air_v_op_arg1(al_car(Tta))) =:= "i64") andalso
                                        (xa_air_v_op_tag(al_nth(1, Tta)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, Tta)) =:= al_car(Gv))) of
                                        true ->
                                            xa_be_wasm_fn_fix_walk(
                                                Blks,
                                                Bidx,
                                                maps:get(OkBn, Bidx, nil),
                                                al_wrap((Rem - 1)),
                                                al_put(Ok1, al_car(Gv), true)
                                            );
                                        false -> Ok1
                                    end
                            end;
                            false -> Ok1
                        end
                    end
            end
    end.

%% Verify every export-c parameter in `eps` fits in fixnum/imm or is entry-guarded as `i64` in `ok`.
% local
xa_be_wasm_exp_pfix_p(Eps, Fps, Ok) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> true;
        false -> case (Fps =:= nil orelse Fps =:= []) of
            true -> nil;
            false -> Ty = al_str(al_cdr(al_car(Eps))),
            Pn = xa_air_v_param_name(al_car(Fps)),
            case ((Ty =:= "i32") orelse (Ty =:= "u32") orelse (Ty =:= "c-ptr") orelse (Ty =:= "bool")) of
                true -> xa_be_wasm_exp_pfix_p(al_cdr(Eps), al_cdr(Fps), Ok);
                false -> case (((Ty =:= "i64") orelse (Ty =:= "int") orelse (Ty =:= "u64")) andalso
                    (not al_null(maps:get(Pn, Ok, nil)))) of
                    true -> xa_be_wasm_exp_pfix_p(al_cdr(Eps), al_cdr(Fps), Ok);
                    false -> nil
                end
            end
        end
    end.

%% True when every export in `exps` has zero heap-allocating params and entry-guards all 64-bit integer params as `i64`.
% local
xa_be_wasm_exps_fix_p(Exps, Fns) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> true;
        false ->
            D = al_car(Exps),
            Fn = xa_be_wasm_find_fn(al_str(xa_ffi_exp_alien_fn(D)), Fns),
            case ((Fn =:= nil orelse Fn =:= []) orelse (xa_air_v_nblks(xa_air_fn_blocks(Fn)) =< 0)) of
                true -> nil;
                false ->
                    Blks = xa_air_fn_blocks(Fn),
                    Ep = xa_air_blk_params(xa_air_v_blk_at(Blks, 0)),
                    Fps = case (Ep =:= nil orelse Ep =:= []) of
                        true -> xa_air_fn_params(Fn);
                        false -> Ep
                    end,
                    Ok = xa_be_wasm_fn_fix_walk(Blks, xa_air_fn_blkidx(Fn), 0, 32, #{}),
                    case al_truthy(xa_be_wasm_exp_pfix_p(xa_ffi_exp_params(D), Fps, Ok)) of
                        true -> xa_be_wasm_exps_fix_p(al_cdr(Exps), Fns);
                        false -> nil
                    end
            end
    end.

%% Find AIR-L function named `nm` in list `fns`, or nil.
xa_be_wasm_find_fn(Nm, Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case (al_str(xa_air_fn_name(al_car(Fns))) =:= Nm) of
            true -> al_car(Fns);
            false -> xa_be_wasm_find_fn(Nm, al_cdr(Fns))
        end
    end.

%% Build and tree-shake the Wasm runtime with optional MCU zero-pointer-FFI shaking (`allow-mcu`).
xa_be_wasm_build_rt_mode(Td, Lmod, Cmod, Dm, BcloFlbls, BcloRefs0, Exps, Exts, Caps0, LibP, AllowMcu) ->
    BcloTbl = xa_air_rt_bclo_table(),
    Ufns = xa_air_mod_funcs(Lmod),
    FfiFixP = case (is_list(Exps) andalso Exps =/= []) of
        true ->
            xa_be_wasm_exps_fix_p(Exps, Ufns);
        false -> nil
    end,
    CapsIn = case al_truthy(FfiFixP) of
        true -> xa_be_wasm_analyze_caps(Lmod, Dm, nil, Exts, BcloFlbls);
        false -> Caps0
    end,
    McuP = case al_truthy(AllowMcu) of
        true ->
            xa_be_wasm_mcu_cand_p(Td, LibP, CapsIn, Exps, Exts, BcloFlbls, Ufns);
        false -> nil
    end,
    SeedRt = case al_truthy(McuP) of
        true -> ["rt_init_main_tc"];
        false -> ["rt_init_main_tc", "rt_wasm_ffi_alloc", "rt_wasm_ffi_free"]
    end,
    R0 = xa_be_wasm_root_fns(Ufns, Dm, xa_append_fast(BcloFlbls, SeedRt)),
    R1 = case (is_list(BcloFlbls) andalso BcloFlbls =/= []) of
        true -> al_cons("rt_err_arity_clo", R0);
        false -> R0
    end,
    R2 = case (is_list(Exps) andalso Exps =/= []) of
        true -> xa_be_wasm_exp_roots(Exps, R1);
        false -> R1
    end,
    R3a = case ((is_list(Exts) andalso Exts =/= []) orelse
        al_truthy(maps:get("uses-ffi-cleanup", CapsIn, nil))) of
        true -> al_cons("rt_ffi_cleanup_unwind", R2);
        false -> R2
    end,
    R3 = case (al_truthy(xa_tgt_impl_has_p(R0, "rt_ffi_handle_take")) orelse
        al_truthy(xa_tgt_impl_has_p(R0, "rt_ffi_handle_new"))) of
        true -> al_cons("rt_ffi_handle_poison_busy", R3a);
        false -> R3a
    end,
    R4 = case al_truthy(maps:get("uses-arena", CapsIn, nil)) of
        true ->
            xa_append_fast(
                [
                    "rt_arena_unwind_to_depth",
                    "rt_w2p_wasm_arena_unwind",
                    "rt_arena_enter",
                    "rt_arena_exit",
                    "rt_arena_exit_mv"
                ],
                R3
            );
        false -> R3
    end,
    R5 = case al_truthy(maps:get("uses-syms", CapsIn, nil)) of
        true -> ["rt_init_syms_wasm" | al_cons("rt_intern_buf_ptr", R4)];
        false -> R4
    end,
    R6 = case al_truthy(maps:get("has-big", CapsIn, nil)) of
        true -> ["rt_init_bigs_wasm" | al_cons("rt_cstr_to_num", R5)];
        false -> R5
    end,
    OwnBase = xa_append_fast(
        xa_be_wasm_rt_sys_routines(),
        xa_append_fast(xa_be_wasm_rt_helper_routines(), xa_be_wasm_rt_ffi_routines())
    ),
    FastTry = (al_null(maps:get("uses-heap", CapsIn, nil)) andalso
        al_null(maps:get("uses-syms", CapsIn, nil)) andalso
        al_null(maps:get("uses-arena", CapsIn, nil)) andalso
        al_null(maps:get("uses-ffi-cleanup", CapsIn, nil)) andalso
        (Exps =:= nil orelse Exps =:= []) andalso
        (Exts =:= nil orelse Exts =:= []) andalso
        (BcloFlbls =:= nil orelse BcloFlbls =:= [])),
    FastForms = case al_truthy(FastTry) of
        true ->
            [xa_be_wasm_diet_init_tc_routine(nil, nil, nil) | [[routine, "rt_restore_heap_regs", nil, '->', nil, [attrs, noguard], [ret]] | al_cons([
    routine,
    "rt_sb_stack_err",
    nil,
    '->',
    nil,
    [attrs, noguard, noreturn],
    ['call-void', "rt_wasm_stack_trap"],
    [ret]
], OwnBase)]];
        false -> nil
    end,
    Fst = case al_truthy(FastTry) of
        true ->
            xa_be_wasm_overlay_forms(
                FastForms,
                [#{}, #{}, xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()), #{}, #{}, #{}],
                true
            );
        false -> nil
    end,
    Fvis = case al_truthy(FastTry) of
        true -> xa_air_rt_raw_worklist_indexed(R6, #{}, al_nth(1, Fst), al_nth(0, Fst), Td, BcloTbl, nil);
        false -> nil
    end,
    case (al_truthy(FastTry) andalso
        al_truthy(xa_be_wasm_all_fast_ok_p(maps:keys(Fvis), al_nth(1, Fst)))) of
        true ->
            Ofrms = xa_be_wasm_pick_own(maps:keys(al_nth(5, Fst)), Fvis, al_nth(4, Fst), #{}, nil),
            Ofns = xa_air_rt_lower_routines(Ofrms, Td, al_nth(2, Fst)),
            [nil, Ofns, #{}, #{}, nil, CapsIn, BcloRefs0, nil];
        false -> xa_be_wasm_build_rt_general(Td, Cmod, R6, OwnBase, BcloRefs0, BcloTbl, CapsIn, FfiFixP, McuP)
    end.

%% General single-pass Wasm32 runtime builder when at least one portable runtime routine is reachable.
% local
xa_be_wasm_build_rt_general(Td, Cmod, Roots, OwnBase, BcloRefs0, BcloTbl, Caps0, FfiFixP, McuP) ->
    Wo = al_nth(8, Td),
    CompactP = ((not (Wo =:= nil orelse Wo =:= [])) andalso (not al_null(maps:get("compact", Wo, nil)))),
    Forms = xa_air_rt_full_merged_forms_for(Td),
    Maps = xa_air_rt_raw_build_maps_and_lbls(
        Forms,
        #{},
        #{},
        xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()),
        nil,
        #{}
    ),
    St0 = [al_nth(0, Maps), al_nth(1, Maps), al_nth(2, Maps), al_nth(4, Maps), #{}, #{}],
    RtFullSet = al_nth(0, Maps),
    SysRoots = [
        "rt_sb_stack_err",
        "rt_wasm_sys_mmap",
        "rt_wasm_sys_munmap",
        "rt_wasm_sys_write",
        "rt_wasm_sys_read",
        "rt_wasm_sys_exit_group",
        "rt_wasm_sys_exit",
        "rt_wasm_sys_clock_gettime",
        "rt_wasm_bswap64",
        "rt_wasm_umulh",
        "rt_wasm_mulh"
    ],
    BaseRoots = xa_append_fast(SysRoots, Roots),
    EbFmap = xa_be_wasm_eb_collect_forms(Forms, #{}),
    Fp = xa_be_wasm_rt_fixpoint(
        16,
        Caps0,
        nil,
        St0,
        RtFullSet,
        OwnBase,
        BaseRoots,
        Td,
        BcloTbl,
        CompactP,
        EbFmap,
        FfiFixP,
        McuP
    ),
    Caps = al_nth(0, Fp),
    Vis = al_nth(1, Fp),
    St = al_nth(2, Fp),
    Dr = xa_air_rt_split_mod_items(Forms, nil, nil),
    RtModData = xa_air_rt_raw_live_data(al_car(Dr), Vis, nil),
    RfnsRaw = xa_be_wasm_pick_forms(al_cdr(Dr), Vis, al_nth(5, St), nil, nil),
    OwnRaw = xa_be_wasm_pick_own(maps:keys(al_nth(5, St)), Vis, al_nth(4, St), #{}, nil),
    Rfns = xa_air_rt_lower_routines(RfnsRaw, Td, al_nth(2, St)),
    OwnFns = xa_air_rt_lower_routines(OwnRaw, Td, al_nth(2, St)),
    RtMod = xa_air_mk_mod("xa_rt_full", RtModData, xa_append_fast(Rfns, OwnFns), ["privileged"]),
    BcloRefs1 = xa_air_m4b_merge_bclos(BcloRefs0, xa_air_rt_collect_bclo_refs(RtMod, Cmod)),
    RtDm = xa_air_build_data_map_loop(RtModData, #{}),
    RtLblMap = xa_air_rt_add_tramp_lbls(al_nth(3, St)),
    [Rfns, OwnFns, RtDm, RtLblMap, RtModData, Caps, BcloRefs1, McuP].

%% Return the first missing runtime dependency name for stub `nm` in `mc`, or nil when all required helpers exist.
xa_be_wasm_stub_missing_dep(Nm, Mc) ->
    xa_be_wasm_str_case(
        Nm,
        ("rt_gc_entry")(case al_null(xa_be_wasm_fn_info("rt_gc_run", Mc)) of
            true -> "rt_gc_run";
            false -> nil
        end),
        ("rt_call_clo")(case al_null(xa_be_wasm_fn_info("rt_err_notfn", Mc)) of
            true -> "rt_err_notfn";
            false -> nil
        end),
        ("rt_call_clo_vec")(case al_null(xa_be_wasm_fn_info("rt_err_notfn", Mc)) of
            true -> "rt_err_notfn";
            false -> case al_null(xa_be_wasm_fn_info("rt_err_not_vec", Mc)) of
                true -> "rt_err_not_vec";
                false -> case al_null(xa_be_wasm_fn_info("rt_prim_oob", Mc)) of
                    true -> "rt_prim_oob";
                    false -> nil
                end
            end
        end),
        ("__wasm_alloc_hdr")(case al_null(xa_be_wasm_fn_info("rt_alloc_slow", Mc)) of
            true -> "rt_alloc_slow";
            false -> nil
        end),
        (("__wasm_sdiv")("__wasm_udiv", "__wasm_srem", "__wasm_urem"))(case al_null(xa_be_wasm_fn_info("rt_div_zero", Mc)) of
            true -> "rt_div_zero";
            false -> nil
        end),
        else_(nil)
    ).

%% Fail closed at build time if any reachable stub in `live-seen` is missing a required runtime dependency.
xa_be_wasm_verify_live_stubs(Specs, LiveSeen, Mc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> true;
        false ->
            Nm = al_nth(0, al_car(Specs)),
            Idx = xa_be_wasm_fidx(Nm, Mc),
            Dep = case al_null(maps:get(Idx, LiveSeen, nil)) of
                true -> nil;
                false -> xa_be_wasm_stub_missing_dep(Nm, Mc)
            end,
            case (not (Dep =:= nil orelse Dep =:= [])) of
                true -> error(("xa-be-wasm: reachable stub " ++ Nm ++ " missing required runtime helper " ++ Dep));
                false -> xa_be_wasm_verify_live_stubs(al_cdr(Specs), LiveSeen, Mc)
            end
    end.

%% True when runtime builtin `nm` always returns a tagged string (tag 2).
% local
xa_be_wasm_str_rt_p(Nm) ->
    xa_be_wasm_str_case(
        Nm,
        (("rt_b_str")("rt_str_append2", "rt_b_string_append", "rt_b_string_join", "rt_b_substring", "rt_b_string_downcase", "rt_b_symbol_to_string", "rt_b_number_to_string", "rt_b_format_sexp", "rt_b_f64_to_str", "rt_b_slice_to_string", "rt_b_strbuf_to_str", "rt_b_bytes_concat", "rt_b_read_file", "rt_b_mmap_file", "rt_wasm_print_str_fd"))(true),
        else_(nil)
    ).

%% True when `fn` mentions any `rt_b_print`, `rt_b_print_err`, `rt_b_str`, or single-arg `trap user`.
% local
xa_be_wasm_fn_has_ps_p(Blks, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> nil;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Tn = case (Top =:= "tailcall.rt") of
                true -> xa_air_v_callee_name(Targs);
                false -> nil
            end,
            IsUerr = ((Top =:= "trap") andalso
                (xa_list_len(Targs) =:= 2) andalso
                (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= "user")),
            case ((Tn =:= "rt_b_print") orelse
                (Tn =:= "rt_b_print_err") orelse
                (Tn =:= "rt_b_str") orelse
                al_truthy(IsUerr) orelse
                al_truthy(xa_be_wasm_insts_has_ps_p(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B))))) of
                true -> true;
                false -> xa_be_wasm_fn_has_ps_p(Blks, al_wrap((Bi + 1)), Nb)
            end
    end.

%% Helper for `xa-be-wasm-fn-has-ps-p` over block instructions `i..n-1`.
% local
xa_be_wasm_insts_has_ps_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Cn = case (al_str(xa_air_inst_op(Ins)) =:= "call.rt") of
                true -> xa_air_v_callee_name(xa_air_inst_args(Ins));
                false -> nil
            end,
            case ((Cn =:= "rt_b_print") orelse (Cn =:= "rt_b_print_err") orelse (Cn =:= "rt_b_str")) of
                true -> true;
                false -> xa_be_wasm_insts_has_ps_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Collect direct string-typed and fixnum-typed SSA defs across instructions `i..n-1` into `(cons sm fm)`.
% local
xa_be_wasm_sf_insts(Insts, I, N, Dm, Sm, Fm) ->
    case (I >= N) of
        true -> al_cons(Sm, Fm);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((Ds =:= nil orelse Ds =:= []) orelse al_pairp(al_cdr(Ds))) of
                true -> xa_be_wasm_sf_insts(Insts, al_wrap((I + 1)), N, Dm, Sm, Fm);
                false ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    Op = al_str(xa_air_inst_op(Ins)),
                    Args = xa_air_inst_args(Ins),
                    Fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(Ins)),
                    IsS = case (Fk =:= "string") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case (Op =:= "h.const") of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-str') of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') of
                                                        true ->
                                                            begin
                                                                E = case (Dm =:= nil orelse Dm =:= []) of
                                                                    true -> nil;
                                                                    false -> maps:get(xa_air_v_op_arg1(al_car(Args)), Dm, nil)
                                                                end,
                                                                ((is_list(E) andalso E =/= []) andalso (al_nth(0, E) =:= "string"))
                                                            end;
                                                        false -> nil
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case ((Op =:= "l.tag") andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, Args)) =:= 2)) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Op =:= "call.rt") of
                                                true ->
                                                    xa_be_wasm_str_rt_p(xa_air_v_callee_name(Args));
                                                false -> nil
                                            end
                                    end
                            end
                    end,
                    IsF = case (Fk =:= "fix") of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            case (Op =:= "l.fix.word") of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    case (Op =:= "h.const") of
                                        true ->
                                            case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') of
                                                        true ->
                                                            case is_number(xa_air_v_op_arg1(al_car(Args))) of
                                                                true ->
                                                                    case (not is_float(xa_air_v_op_arg1(al_car(Args)))) of
                                                                        true ->
                                                                            xa_be_a64_fixnum_fits(xa_air_v_op_arg1(al_car(Args)));
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end,
                    xa_be_wasm_sf_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Dm,
                        case al_truthy(IsS) of
                            true -> al_put(Sm, Dn, true);
                            false -> Sm
                        end,
                        case al_truthy(IsF) of
                            true -> al_put(Fm, Dn, true);
                            false -> Fm
                        end
                    )
            end
    end.

%% Collect `(blk-ref name args)` nodes from an operand worklist `stk` onto `acc` (100% tail-recursive).
% local
xa_be_wasm_collect_brefs(Stk, Acc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_be_wasm_collect_brefs(Rem, Acc);
                false -> case (al_car(X) =:= 'blk-ref') of
                    true -> xa_be_wasm_collect_brefs(Rem, al_cons(X, Acc));
                    false -> case (al_car(X) =:= var) of
                        true -> xa_be_wasm_collect_brefs(Rem, Acc);
                        false -> case is_atom(al_car(X)) of
                            true -> xa_be_wasm_collect_brefs(al_cons(al_cdr(X), Rem), Acc);
                            false -> xa_be_wasm_collect_brefs([al_car(X) | al_cons(al_cdr(X), Rem)], Acc)
                        end
                    end
                end
            end
    end.

%% Collect `(blk-ref ...)` nodes from block instructions `i..n-1` (covers `h.catch.enter` handler edges).
% local
xa_be_wasm_inst_brefs(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            xa_be_wasm_inst_brefs(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_be_wasm_collect_brefs(xa_air_inst_args(Ins), Acc)
            )
    end.

%% Collect direct `(sm fm)` facts and per-block outgoing `(blk-ref ...)` edges (instructions + terminators).
% local
xa_be_wasm_sf_blks(Blks, Bi, Nb, Dm, Sm, Fm, Bmap, RawEdges) ->
    case (Bi >= Nb) of
        true -> [Sm, Fm, Bmap, RawEdges];
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            Insts = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Insts),
            Sf = xa_be_wasm_sf_insts(Insts, 0, Ni, Dm, Sm, Fm),
            Tm = xa_air_blk_term(B),
            Eb0 = xa_be_wasm_inst_brefs(Insts, 0, Ni, nil),
            Ebs = case (Tm =:= nil orelse Tm =:= []) of
                true -> Eb0;
                false -> xa_be_wasm_collect_brefs(xa_air_term_args(Tm), Eb0)
            end,
            xa_be_wasm_sf_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Dm,
                al_car(Sf),
                al_cdr(Sf),
                al_put(Bmap, Bn, B),
                al_put(RawEdges, Bn, Ebs)
            )
    end.

%% Compute the exact set of block names reachable from entry worklist `wl` over `raw-edges`.
% local
xa_be_wasm_cfg_reach(Wl, Reach, RawEdges) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Reach;
        false -> case (not al_null(maps:get(al_car(Wl), Reach, nil))) of
            true -> xa_be_wasm_cfg_reach(al_cdr(Wl), Reach, RawEdges);
            false -> Bn = al_car(Wl),
            xa_be_wasm_cfg_reach(
                xa_air_ipa_fwd_names(maps:get(Bn, RawEdges, nil), al_cdr(Wl)),
                al_put(Reach, Bn, true),
                RawEdges
            )
        end
    end.

%% Record reachable outgoing edges `brs` from `src-bn` into `(list in-cnt rpreds rincs)` (counting multiplicity).
% local
xa_be_wasm_add_reach_edges(Brs, SrcBn, InCnt, Rpreds, Rincs) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> [InCnt, Rpreds, Rincs];
        false ->
            Br = al_car(Brs),
            Tn = al_nth(1, Br),
            As = al_nth(2, Br),
            C = maps:get(Tn, InCnt, nil),
            xa_be_wasm_add_reach_edges(
                al_cdr(Brs),
                SrcBn,
                al_put(InCnt, Tn, case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end),
                al_put(Rpreds, Tn, al_cons(SrcBn, maps:get(Tn, Rpreds, nil))),
                case (As =:= nil orelse As =:= []) of
                    true -> Rincs;
                    false -> al_put(Rincs, Tn, al_cons(al_cons(SrcBn, As), maps:get(Tn, Rincs, nil)))
                end
            )
    end.

%% Build `(list in-cnt rpreds rincs)` restricted to edges leaving reachable blocks in `reach`.
% local
xa_be_wasm_build_reach_cfg(Blks, Bi, Nb, Reach, RawEdges, InCnt, Rpreds, Rincs) ->
    case (Bi >= Nb) of
        true -> [InCnt, Rpreds, Rincs];
        false ->
            Bn = xa_air_blk_name(xa_air_v_blk_at(Blks, Bi)),
            case al_null(maps:get(Bn, Reach, nil)) of
                true -> xa_be_wasm_build_reach_cfg(Blks, al_wrap((Bi + 1)), Nb, Reach, RawEdges, InCnt, Rpreds, Rincs);
                false ->
                    St = xa_be_wasm_add_reach_edges(maps:get(Bn, RawEdges, nil), Bn, InCnt, Rpreds, Rincs),
                    xa_be_wasm_build_reach_cfg(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Reach,
                        RawEdges,
                        al_nth(0, St),
                        al_nth(1, St),
                        al_nth(2, St)
                    )
            end
    end.

%% Scan block instructions for `(l.eq (l.and (l.val.bits v) 7) 2)` tag-2 guard on `cond-nm`; return `v` or nil.
% local
xa_be_wasm_blk_tag2_var(Insts, I, N, CondNm, Bm, Am, Em) ->
    case (I >= N) of
        true -> maps:get(CondNm, Em, nil);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Bm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.val.bits") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true -> al_put(Bm, Dn, xa_air_v_op_arg1(al_car(Args)));
                false -> Bm
            end,
            Am1 = case (al_truthy(Dn) andalso
                (Op =:= "l.and") andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= 7) andalso
                al_truthy(maps:get(xa_air_v_op_arg1(al_car(Args)), Bm1, nil))) of
                true -> al_put(Am, Dn, maps:get(xa_air_v_op_arg1(al_car(Args)), Bm1, nil));
                false -> Am
            end,
            Em1 = case (al_truthy(Dn) andalso
                (Op =:= "l.eq") andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= 2) andalso
                al_truthy(maps:get(xa_air_v_op_arg1(al_car(Args)), Am1, nil))) of
                true -> al_put(Em, Dn, maps:get(xa_air_v_op_arg1(al_car(Args)), Am1, nil));
                false -> Em
            end,
            xa_be_wasm_blk_tag2_var(Insts, al_wrap((I + 1)), N, CondNm, Bm1, Am1, Em1)
    end.

%% Attach tag-2 guard var `gv` strictly to single-predecessor true-branch targets (`in-cnt[tn] == 1`, `tn != entry`,
%% `tn != g`, `tn != fn-blk`), never to the guard block `g` itself or any block before it.
% local
xa_be_wasm_seed_guards(Blks, Bi, Nb, Entry, Reach, InCnt, Sg) ->
    case (Bi >= Nb) of
        true -> Sg;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            case al_null(maps:get(Bn, Reach, nil)) of
                true -> xa_be_wasm_seed_guards(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, InCnt, Sg);
                false ->
                    Tm = xa_air_blk_term(B),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Targs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    Sg1 = case ((Top =:= "br") andalso
                        (xa_list_len(Targs) >= 3) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= var) andalso
                        (al_car(al_nth(1, Targs)) =:= 'blk-ref') andalso
                        (al_car(al_nth(2, Targs)) =:= 'blk-ref')) of
                        true ->
                            Tn = al_nth(1, al_nth(1, Targs)),
                            Fn = al_nth(1, al_nth(2, Targs)),
                            Ic = begin
                                V = maps:get(Tn, InCnt, nil),
                                case (V =:= nil orelse V =:= []) of
                                    true -> 0;
                                    false -> V
                                end
                            end,
                            case ((not (Tn =:= Entry)) andalso (not (Tn =:= Bn)) andalso (not (Tn =:= Fn)) andalso (Ic =:= 1)) of
                                true ->
                                    Gv = xa_be_wasm_blk_tag2_var(
                                        xa_air_blk_insts(B),
                                        0,
                                        xa_air_v_ninsts(xa_air_blk_insts(B)),
                                        xa_air_v_op_arg1(al_car(Targs)),
                                        #{},
                                        #{},
                                        #{}
                                    ),
                                    case (Gv =:= nil orelse Gv =:= []) of
                                        true -> Sg;
                                        false -> al_put(Sg, Tn, Gv)
                                    end;
                                false -> Sg
                            end;
                        false -> Sg
                    end,
                    xa_be_wasm_seed_guards(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, InCnt, Sg1)
            end
    end.

%% Intersect key sets of map `m1` (keys `ks`) and map `m2` into `acc`.
xa_be_wasm_map_inter(Ks, M2, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xa_be_wasm_map_inter(
                al_cdr(Ks),
                M2,
                case al_null(maps:get(K, M2, nil)) of
                    true -> Acc;
                    false -> al_put(Acc, K, true)
                end
            )
    end.

%% Intersect predecessor guard maps across `preds` in `eff` (missing entry = `'top`).
% local
xa_be_wasm_pred_inter(Preds, Eff, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Acc;
        false ->
            Pv = maps:get(al_car(Preds), Eff, nil),
            case (Pv =:= nil orelse Pv =:= []) of
                true -> xa_be_wasm_pred_inter(al_cdr(Preds), Eff, Acc);
                false -> case (Acc =:= top) of
                    true -> xa_be_wasm_pred_inter(al_cdr(Preds), Eff, Pv);
                    false -> xa_be_wasm_pred_inter(al_cdr(Preds), Eff, xa_be_wasm_map_inter(maps:keys(Acc), Pv, #{}))
                end
            end
    end.

%% One forward must-analysis pass computing per-block guard-proven string vars `eff` (intersection of preds union seed).
% local
xa_be_wasm_eff_pass(Blks, Bi, Nb, Entry, Reach, Rpreds, Sg, Eff, Changed) ->
    case (Bi >= Nb) of
        true -> al_cons(Eff, Changed);
        false ->
            Bn = xa_air_blk_name(xa_air_v_blk_at(Blks, Bi)),
            case ((Bn =:= Entry) orelse al_null(maps:get(Bn, Reach, nil))) of
                true -> xa_be_wasm_eff_pass(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, Rpreds, Sg, Eff, Changed);
                false ->
                    Inter = xa_be_wasm_pred_inter(maps:get(Bn, Rpreds, nil), Eff, top),
                    case (Inter =:= top) of
                        true -> xa_be_wasm_eff_pass(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, Rpreds, Sg, Eff, Changed);
                        false ->
                            Gv = maps:get(Bn, Sg, nil),
                            Nxt = case (Gv =:= nil orelse Gv =:= []) of
                                true -> Inter;
                                false -> al_put(Inter, Gv, true)
                            end,
                            Old = maps:get(Bn, Eff, nil),
                            Diff = ((Old =:= nil orelse Old =:= []) orelse (not al_truthy(xa_be_wasm_map_eq_p(Old, Nxt)))),
                            xa_be_wasm_eff_pass(
                                Blks,
                                al_wrap((Bi + 1)),
                                Nb,
                                Entry,
                                Reach,
                                Rpreds,
                                Sg,
                                case al_truthy(Diff) of
                                    true -> al_put(Eff, Bn, Nxt);
                                    false -> Eff
                                end,
                                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Diff end
                            )
                    end
            end
    end.

%% Iterate forward must-analysis to fixed point, returning `eff` mapping each reachable block to its guarded string vars.
% local
xa_be_wasm_eff_loop(Blks, Nb, Entry, Reach, Rpreds, Sg, Eff) ->
    Pr = xa_be_wasm_eff_pass(Blks, 0, Nb, Entry, Reach, Rpreds, Sg, Eff, nil),
    case al_truthy(al_cdr(Pr)) of
        true -> xa_be_wasm_eff_loop(Blks, Nb, Entry, Reach, Rpreds, Sg, al_car(Pr));
        false -> al_car(Pr)
    end.

%% Compute flow-sensitive per-block guarded string-var maps `eff` (empty map when no tag-2 guards exist).
% local
xa_be_wasm_compute_eff(Blks, Nb, Entry, Reach, Rpreds, Sg) ->
    case (al_len(Sg) =:= 0) of
        true -> #{};
        false -> xa_be_wasm_eff_loop(Blks, Nb, Entry, Reach, Rpreds, Sg, al_put(#{}, Entry, #{}))
    end.

%% Look up guard-proven string map for block `bn` (nil when absent or unreachable).
% local
xa_be_wasm_blk_gm(Bn, Eff) ->
    V = maps:get(Bn, Eff, nil),
    case is_map(V) of
        true -> V;
        false -> nil
    end.

%% True when SSA var `v` is proven a string either unconditionally (`sm`) or on entry to the current block (`gm`).
% local
xa_be_wasm_is_str_var_p(V, Sm, Gm) ->
    ((not al_null(maps:get(V, Sm, nil))) orelse
        ((not (Gm =:= nil orelse Gm =:= [])) andalso (not al_null(maps:get(V, Gm, nil))))).

%% True when every reachable incoming `(pred . args)` edge in `iedges` passes a string-proven var at index `k`.
% local
xa_be_wasm_all_inc_str_p(Iedges, K, Sm, Eff) ->
    case (Iedges =:= nil orelse Iedges =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Ie = al_car(Iedges),
            Op = al_nth(K, al_cdr(Ie)),
            case (is_list(Op) andalso Op =/= []) of
                true ->
                    case (xa_air_v_op_tag(Op) =:= var) of
                        true ->
                            xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(Op), Sm, xa_be_wasm_blk_gm(al_car(Ie), Eff));
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_wasm_all_inc_str_p(al_cdr(Iedges), K, Sm, Eff);
            false -> nil
        end
    end.

%% Check block parameters `ps` from index `k` against reachable incoming `iedges` and add all-string params to `sm`.
% local
xa_be_wasm_bparam_loop(Ps, K, Iedges, Sm, Eff) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Sm;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            xa_be_wasm_bparam_loop(
                al_cdr(Ps),
                al_wrap((K + 1)),
                Iedges,
                case (al_null(maps:get(Pn, Sm, nil)) andalso al_truthy(xa_be_wasm_all_inc_str_p(Iedges, K, Sm, Eff))) of
                    true -> al_put(Sm, Pn, true);
                    false -> Sm
                end,
                Eff
            )
    end.

%% One pass marking block parameters of reachable non-entry, non-handler blocks whose every incoming edge carries a proven string.
% local
xa_be_wasm_bparam_pass(Blks, Bi, Nb, Reach, InCnt, Rincs, Eff, Sm) ->
    case (Bi >= Nb) of
        true -> Sm;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            Ps = xa_air_blk_params(B),
            Ic = maps:get(Bn, InCnt, nil),
            Iedges = case ((Bi =:= 0) orelse
                (Ps =:= nil orelse Ps =:= []) orelse
                al_null(maps:get(Bn, Reach, nil)) orelse
                (Ic =:= nil orelse Ic =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B), "handler"))) of
                true -> nil;
                false ->
                    Es = maps:get(Bn, Rincs, nil),
                    case ((not (Es =:= nil orelse Es =:= [])) andalso (xa_list_len(Es) =:= Ic)) of
                        true -> Es;
                        false -> nil
                    end
            end,
            xa_be_wasm_bparam_pass(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Reach,
                InCnt,
                Rincs,
                Eff,
                case (Iedges =:= nil orelse Iedges =:= []) of
                    true -> Sm;
                    false -> xa_be_wasm_bparam_loop(Ps, 0, Iedges, Sm, Eff)
                end
            )
    end.

%% Propagate string-proven block parameters across reachable blocks to fixed point.
% local
xa_be_wasm_bparam_strs(Blks, Nb, Reach, InCnt, Rincs, Eff, Sm) ->
    Sm1 = xa_be_wasm_bparam_pass(Blks, 0, Nb, Reach, InCnt, Rincs, Eff, Sm),
    case (al_len(Sm1) > al_len(Sm)) of
        true -> xa_be_wasm_bparam_strs(Blks, Nb, Reach, InCnt, Rincs, Eff, Sm1);
        false -> Sm1
    end.

%% True when every operand in `ops` is a var proven string in `(sm, gm)`.
% local
xa_be_wasm_all_str_ops_p(Ops, Sm, Gm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
            al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(al_car(Ops)), Sm, Gm))) of
            true -> xa_be_wasm_all_str_ops_p(al_cdr(Ops), Sm, Gm);
            false -> nil
        end
    end.

%% Emit prefix `rt_wasm_print_str_sp` calls for `ops[0..len-2]` onto reversed `acc`, returning `(cons last-op acc)`.
% local
xa_be_wasm_emit_print_sp_pfx(Fd, Ops, Src, Attrs, Acc) ->
    case al_null(al_cdr(Ops)) of
        true -> al_cons(al_car(Ops), Acc);
        false ->
            xa_be_wasm_emit_print_sp_pfx(
                Fd,
                al_cdr(Ops),
                Src,
                Attrs,
                al_cons(xa_air_mk_inst(
                    nil,
                    "call.rt",
                    [['imm-sym', "rt_wasm_print_str_sp"], ['imm-i', Fd], al_car(Ops)],
                    nil,
                    Src,
                    Attrs
                ), Acc)
            )
    end.

%% Detect a tag-0 fixnum guard `((l.and (l.val.bits x) 7) == 0)` or `(!= 0)` in block `insts` for `cond-nm`.
%% Returns `(cons var eq-p)` (`eq-p` true when `cond-nm` true implies fixnum, false when `cond-nm` false implies fixnum).
% local
xa_be_wasm_blk_tag0_var(Insts, I, N, CondNm, Bm, Am, Em) ->
    case (I >= N) of
        true -> maps:get(CondNm, Em, nil);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Bm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.val.bits") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true -> al_put(Bm, Dn, xa_air_v_op_arg1(al_car(Args)));
                false -> Bm
            end,
            Am1 = case (al_truthy(Dn) andalso
                (Op =:= "l.and") andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= 7) andalso
                al_truthy(maps:get(xa_air_v_op_arg1(al_car(Args)), Bm1, nil))) of
                true -> al_put(Am, Dn, maps:get(xa_air_v_op_arg1(al_car(Args)), Bm1, nil));
                false -> Am
            end,
            Em1 = case (al_truthy(Dn) andalso
                ((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= 0) andalso
                al_truthy(maps:get(xa_air_v_op_arg1(al_car(Args)), Am1, nil))) of
                true -> al_put(Em, Dn, al_cons(maps:get(xa_air_v_op_arg1(al_car(Args)), Am1, nil), (Op =:= "l.eq")));
                false -> Em
            end,
            xa_be_wasm_blk_tag0_var(Insts, al_wrap((I + 1)), N, CondNm, Bm1, Am1, Em1)
    end.

%% Attach tag-0 fixnum guard vars strictly to single-predecessor guarded targets (`in-cnt[t] == 1`).
% local
xa_be_wasm_seed_fix_guards(Blks, Bi, Nb, Entry, Reach, InCnt, Fg) ->
    case (Bi >= Nb) of
        true -> Fg;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            case al_null(maps:get(Bn, Reach, nil)) of
                true -> xa_be_wasm_seed_fix_guards(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, InCnt, Fg);
                false ->
                    Tm = xa_air_blk_term(B),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Targs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    Fg1 = case ((Top =:= "br") andalso
                        (xa_list_len(Targs) >= 3) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= var) andalso
                        (al_car(al_nth(1, Targs)) =:= 'blk-ref') andalso
                        (al_car(al_nth(2, Targs)) =:= 'blk-ref')) of
                        true ->
                            Gv = xa_be_wasm_blk_tag0_var(
                                xa_air_blk_insts(B),
                                0,
                                xa_air_v_ninsts(xa_air_blk_insts(B)),
                                xa_air_v_op_arg1(al_car(Targs)),
                                #{},
                                #{},
                                #{}
                            ),
                            case (Gv =:= nil orelse Gv =:= []) of
                                true -> Fg;
                                false ->
                                    Tgt = al_nth(1, case al_truthy(al_cdr(Gv)) of
    true -> al_nth(1, Targs);
    false -> al_nth(2, Targs)
end),
                                    Oth = al_nth(1, case al_truthy(al_cdr(Gv)) of
    true -> al_nth(2, Targs);
    false -> al_nth(1, Targs)
end),
                                    Ic = begin
                                        V = maps:get(Tgt, InCnt, nil),
                                        case (V =:= nil orelse V =:= []) of
                                            true -> 0;
                                            false -> V
                                        end
                                    end,
                                    case ((not (Tgt =:= Entry)) andalso
                                        (not (Tgt =:= Bn)) andalso
                                        (not (Tgt =:= Oth)) andalso
                                        (Ic =:= 1)) of
                                        true -> al_put(Fg, Tgt, al_car(Gv));
                                        false -> Fg
                                    end
                            end;
                        false -> Fg
                    end,
                    xa_be_wasm_seed_fix_guards(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, InCnt, Fg1)
            end
    end.

%% Rewrite string-proven `rt_b_print`/`rt_b_print_err` and string/fixnum `rt_b_str` calls in block instructions `i..n-1`.
% local
xa_be_wasm_spec_insts(Insts, I, N, Sm, Gm, Fm, Fgm, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Nm = case (Op =:= "call.rt") of
                true -> xa_air_v_callee_name(Args);
                false -> nil
            end,
            Cargs = case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> al_cdr(Args)
            end,
            Src = xa_air_inst_src(Ins),
            At = xa_air_inst_attrs(Ins),
            case ((Nm =:= "rt_b_str") andalso
                (xa_list_len(Cargs) =:= 1) andalso
                al_truthy(xa_be_wasm_all_str_ops_p(Cargs, Sm, Gm))) of
                true -> xa_be_wasm_spec_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Sm,
                    Gm,
                    Fm,
                    Fgm,
                    al_cons(xa_air_mk_inst(xa_air_inst_dsts(Ins), "h.refine", Cargs, xa_air_inst_facts(Ins), Src, At), Acc)
                );
                false -> case ((Nm =:= "rt_b_str") andalso
                    (xa_list_len(Cargs) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(Cargs)) =:= var) andalso
                    (al_truthy(maps:get(xa_air_v_op_arg1(al_car(Cargs)), Fm, nil)) orelse
                        ((not (Fgm =:= nil orelse Fgm =:= [])) andalso
                            al_truthy(maps:get(xa_air_v_op_arg1(al_car(Cargs)), Fgm, nil))))) of
                    true -> xa_be_wasm_spec_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Sm,
                        Gm,
                        Fm,
                        Fgm,
                        al_cons(xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            "call.rt",
                            al_cons(['imm-sym', "rt_b_number_to_string"], Cargs),
                            xa_air_inst_facts(Ins),
                            Src,
                            At
                        ), Acc)
                    );
                    false -> case (((Nm =:= "rt_b_print") orelse (Nm =:= "rt_b_print_err")) andalso
                        al_truthy(xa_be_wasm_all_str_ops_p(Cargs, Sm, Gm))) of
                        true -> Fd = case (Nm =:= "rt_b_print") of
                            true -> 1;
                            false -> 2
                        end,
                        case (Cargs =:= nil orelse Cargs =:= []) of
                            true ->
                                xa_be_wasm_spec_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Sm,
                                    Gm,
                                    Fm,
                                    Fgm,
                                    al_cons(xa_air_mk_inst(
                                        xa_air_inst_dsts(Ins),
                                        "call.rt",
                                        [['imm-sym', "rt_wasm_print_nl_fd"], ['imm-i', Fd]],
                                        xa_air_inst_facts(Ins),
                                        Src,
                                        At
                                    ), Acc)
                                );
                            false ->
                                Pr = xa_be_wasm_emit_print_sp_pfx(Fd, Cargs, Src, At, Acc),
                                xa_be_wasm_spec_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Sm,
                                    Gm,
                                    Fm,
                                    Fgm,
                                    al_cons(xa_air_mk_inst(
                                        xa_air_inst_dsts(Ins),
                                        "call.rt",
                                        [['imm-sym', "rt_wasm_print_str_fd"], ['imm-i', Fd], al_car(Pr)],
                                        xa_air_inst_facts(Ins),
                                        Src,
                                        At
                                    ), al_cdr(Pr))
                                )
                        end;
                        false -> xa_be_wasm_spec_insts(Insts, al_wrap((I + 1)), N, Sm, Gm, Fm, Fgm, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Rewrite all blocks of one function for flow-sensitive string-print and string/fixnum-`str` specialization.
% local
xa_be_wasm_spec_blks(Blks, Bi, Nb, Reach, Eff, Feff, Sm, Fm, Acc) ->
    case (Bi >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            Gm = case al_null(maps:get(Bn, Reach, nil)) of
                true -> nil;
                false -> xa_be_wasm_blk_gm(Bn, Eff)
            end,
            Fgm = case al_null(maps:get(Bn, Reach, nil)) of
                true -> nil;
                false -> xa_be_wasm_blk_gm(Bn, Feff)
            end,
            Insts = xa_air_blk_insts(B),
            Irev = xa_be_wasm_spec_insts(Insts, 0, xa_air_v_ninsts(Insts), Sm, Gm, Fm, Fgm, nil),
            Tm = xa_air_blk_term(B),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Tnm = case (Top =:= "tailcall.rt") of
                true -> xa_air_v_callee_name(Targs);
                false -> nil
            end,
            Tcargs = case (Tnm =:= nil orelse Tnm =:= []) of
                true -> nil;
                false -> al_cdr(Targs)
            end,
            Tat = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_attrs(Tm)
            end,
            Tsrc = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_src(Tm)
            end,
            Pair = case ((Top =:= "trap") andalso
                (xa_list_len(Targs) =:= 2) andalso
                (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= "user") andalso
                al_truthy(xa_be_wasm_all_str_ops_p(al_cdr(Targs), Sm, Gm))) of
                true -> al_cons(Irev, xa_air_mk_term("trap", [['imm-sym', "user_str"], al_nth(1, Targs)], Tsrc, Tat));
                false -> case ((Tnm =:= "rt_b_str") andalso
                    (xa_list_len(Tcargs) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(Tcargs)) =:= var) andalso
                    (al_truthy(maps:get(xa_air_v_op_arg1(al_car(Tcargs)), Fm, nil)) orelse
                        ((not (Fgm =:= nil orelse Fgm =:= [])) andalso
                            al_truthy(maps:get(xa_air_v_op_arg1(al_car(Tcargs)), Fgm, nil))))) of
                    true -> al_cons(Irev, xa_air_mk_term("tailcall.rt", al_cons(['imm-sym', "rt_b_number_to_string"], Tcargs), Tsrc, Tat));
                    false -> case (((Tnm =:= "rt_b_print") orelse (Tnm =:= "rt_b_print_err")) andalso
                        al_truthy(xa_be_wasm_all_str_ops_p(Tcargs, Sm, Gm))) of
                        true -> Fd = case (Tnm =:= "rt_b_print") of
                            true -> 1;
                            false -> 2
                        end,
                        case (Tcargs =:= nil orelse Tcargs =:= []) of
                            true -> al_cons(Irev, xa_air_mk_term("tailcall.rt", [['imm-sym', "rt_wasm_print_nl_fd"], ['imm-i', Fd]], Tsrc, Tat));
                            false ->
                                Pr = xa_be_wasm_emit_print_sp_pfx(Fd, Tcargs, Tsrc, nil, Irev),
                                al_cons(al_cdr(Pr), xa_air_mk_term(
    "tailcall.rt",
    [['imm-sym', "rt_wasm_print_str_fd"], ['imm-i', Fd], al_car(Pr)],
    Tsrc,
    Tat
))
                        end;
                        false -> al_cons(Irev, Tm)
                    end
                end
            end,
            xa_be_wasm_spec_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Reach,
                Eff,
                Feff,
                Sm,
                Fm,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(B),
                    Bn,
                    xa_air_blk_params(B),
                    xa_air_list_to_vec(lists:reverse(al_car(Pair))),
                    al_cdr(Pair),
                    xa_air_blk_attrs(B)
                ), Acc)
            )
    end.

%% Seed `sm` and `fm` from proven closed-world parameter facts (`(kind string)` and `"fix"`) on `ps`.
% local
xa_be_wasm_sf_seed_params(Ps, Sm, Fm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Sm, Fm);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Fs = xa_air_v_param_facts(P),
            Kf = xa_air_v_get_fact(Fs, "kind"),
            IsS = ((is_list(Kf) andalso Kf =/= []) andalso (al_str(al_cdr(Kf)) =:= "string")),
            IsF = xa_air_v_has_fact_p(Fs, "fix"),
            xa_be_wasm_sf_seed_params(
                al_cdr(Ps),
                case al_truthy(IsS) of
                    true -> al_put(Sm, Pn, true);
                    false -> Sm
                end,
                case al_truthy(IsF) of
                    true -> al_put(Fm, Pn, true);
                    false -> Fm
                end
            )
    end.

%% Apply flow-sensitive string-print and string/fixnum-`str` specialization across function list `fns`.
% local
xa_be_wasm_spec_print_fns(Fns, Dm, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = xa_air_v_nblks(Blks),
            xa_be_wasm_spec_print_fns(
                al_cdr(Fns),
                Dm,
                al_cons(case ((Nb =< 0) orelse (not al_truthy(xa_be_wasm_fn_has_ps_p(Blks, 0, Nb)))) of
                    true -> Fn;
                    false ->
                        Entry = xa_air_blk_name(xa_air_v_blk_at(Blks, 0)),
                        P0 = xa_be_wasm_sf_seed_params(xa_air_fn_params(Fn), #{}, #{}),
                        P1 = xa_be_wasm_sf_seed_params(xa_air_blk_params(xa_air_v_blk_at(Blks, 0)), al_car(P0), al_cdr(P0)),
                        St = xa_be_wasm_sf_blks(Blks, 0, Nb, Dm, al_car(P1), al_cdr(P1), #{}, #{}),
                        Reach = xa_be_wasm_cfg_reach([Entry], #{}, al_nth(3, St)),
                        Rcfg = xa_be_wasm_build_reach_cfg(Blks, 0, Nb, Reach, al_nth(3, St), #{}, #{}, #{}),
                        Sg = xa_be_wasm_seed_guards(Blks, 0, Nb, Entry, Reach, al_nth(0, Rcfg), #{}),
                        Eff = xa_be_wasm_compute_eff(Blks, Nb, Entry, Reach, al_nth(1, Rcfg), Sg),
                        Fg = xa_be_wasm_seed_fix_guards(Blks, 0, Nb, Entry, Reach, al_nth(0, Rcfg), #{}),
                        Feff = xa_be_wasm_compute_eff(Blks, Nb, Entry, Reach, al_nth(1, Rcfg), Fg),
                        Sm = xa_be_wasm_bparam_strs(Blks, Nb, Reach, al_nth(0, Rcfg), al_nth(2, Rcfg), Eff, al_nth(0, St)),
                        xa_air_mk_fn(
                            xa_air_fn_name(Fn),
                            xa_air_fn_params(Fn),
                            xa_air_fn_rets(Fn),
                            xa_air_fn_effects(Fn),
                            xa_air_fn_caps(Fn),
                            xa_be_wasm_spec_blks(Blks, 0, Nb, Reach, Eff, Feff, Sm, al_nth(1, St), nil),
                            xa_air_fn_valtbl(Fn),
                            xa_air_fn_valord(Fn),
                            xa_air_fn_blkidx(Fn),
                            xa_air_fn_attrs(Fn)
                        )
                end, Acc)
            )
    end.

%% Specialize statically-proven all-string `rt_b_print`/`rt_b_print_err` and fixnum `rt_b_str` calls in user `lmod`.
xa_be_wasm_spec_print_mod(Lmod, Dm) ->
    xa_air_mk_mod(
        xa_air_mod_name(Lmod),
        xa_air_mod_data(Lmod),
        xa_be_wasm_spec_print_fns(xa_air_mod_funcs(Lmod), Dm, nil),
        xa_air_mod_attrs(Lmod)
    ).

%% True when `fn` mentions any `rt_b_f64` direct call or tail call.
% local
xa_be_wasm_fn_has_f64_p(Blks, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> nil;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            Tn = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "tailcall.rt")) of
                true -> xa_air_v_callee_name(xa_air_term_args(Tm));
                false -> nil
            end,
            case ((Tn =:= "rt_b_f64") orelse
                al_truthy(xa_be_wasm_insts_has_f64_p(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B))))) of
                true -> true;
                false -> xa_be_wasm_fn_has_f64_p(Blks, al_wrap((Bi + 1)), Nb)
            end
    end.

%% Helper for `xa-be-wasm-fn-has-f64-p` over block instructions `i..n-1`.
% local
xa_be_wasm_insts_has_f64_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Cn = case (al_str(xa_air_inst_op(Ins)) =:= "call.rt") of
                true -> xa_air_v_callee_name(xa_air_inst_args(Ins));
                false -> nil
            end,
            case (Cn =:= "rt_b_f64") of
                true -> true;
                false -> xa_be_wasm_insts_has_f64_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Scan block instructions for a tag-0 fixnum guard (`(l.eq (l.and (l.val.bits v) 7) 0)`), returning `v` or nil.
% local
xa_be_wasm_blk_num_guard(Insts, I, N, CondNm, Bm, Am, Em) ->
    case (I >= N) of
        true -> maps:get(CondNm, Em, nil);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Bm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.val.bits") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true -> al_put(Bm, Dn, xa_air_v_op_arg1(al_car(Args)));
                false -> Bm
            end,
            Am1 = case (al_truthy(Dn) andalso
                (Op =:= "l.and") andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= 7) andalso
                al_truthy(maps:get(xa_air_v_op_arg1(al_car(Args)), Bm1, nil))) of
                true -> al_put(Am, Dn, maps:get(xa_air_v_op_arg1(al_car(Args)), Bm1, nil));
                false -> Am
            end,
            Em1 = case (al_truthy(Dn) andalso
                (Op =:= "l.eq") andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= 0) andalso
                al_truthy(maps:get(xa_air_v_op_arg1(al_car(Args)), Am1, nil))) of
                true -> al_put(Em, Dn, maps:get(xa_air_v_op_arg1(al_car(Args)), Am1, nil));
                false -> Em
            end,
            xa_be_wasm_blk_num_guard(Insts, al_wrap((I + 1)), N, CondNm, Bm1, Am1, Em1)
    end.

%% True when a runtime callee name is one of the trapping fixnum comparison helpers (`rt_b_fx_eq/lt/gt/le/ge`).
% local
xa_be_wasm_fx_cmp_rt_p(Cn) ->
    ((Cn =:= "rt_b_fx_eq") orelse
        (Cn =:= "rt_b_fx_lt") orelse
        (Cn =:= "rt_b_fx_gt") orelse
        (Cn =:= "rt_b_fx_le") orelse
        (Cn =:= "rt_b_fx_ge")).

%% Scan block instructions for a `call.rt rt_b_fx_eq/lt/gt/le/ge` whose argument `v` is proven fixnum on normal return.
% local
xa_be_wasm_blk_fxcall_var(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Cn = case (Op =:= "call.rt") of
                true -> xa_air_v_callee_name(Args);
                false -> nil
            end,
            case ((not (Cn =:= nil orelse Cn =:= [])) andalso
                al_truthy(xa_be_wasm_fx_cmp_rt_p(Cn)) andalso
                (xa_list_len(Args) >= 2) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                true -> xa_air_v_op_arg1(al_nth(1, Args));
                false -> xa_be_wasm_blk_fxcall_var(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Seed single-predecessor successor `sn` with fixnum var `fxv` if not entry/self and not already guarded.
% local
xa_be_wasm_seed_succ_fx(Fg, Sn, Entry, Bn, InCnt, Fxv) ->
    case ((Fxv =:= nil orelse Fxv =:= []) orelse
        (Sn =:= Entry) orelse
        (Sn =:= Bn) orelse
        (not al_null(maps:get(Sn, Fg, nil)))) of
        true -> Fg;
        false ->
            Ic = begin
                V = maps:get(Sn, InCnt, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            case (Ic =:= 1) of
                true -> al_put(Fg, Sn, Fxv);
                false -> Fg
            end
    end.

%% Seed single-predecessor true-branch targets with tag-0 fixnum guards (`fg`), plus single-predecessor
%% successors of blocks calling trapping `rt_b_fx_*` comparisons (never the block entry itself).
% local
xa_be_wasm_seed_num_guards(Blks, Bi, Nb, Entry, Reach, InCnt, Fg) ->
    case (Bi >= Nb) of
        true -> Fg;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            case al_null(maps:get(Bn, Reach, nil)) of
                true -> xa_be_wasm_seed_num_guards(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, InCnt, Fg);
                false ->
                    Insts = xa_air_blk_insts(B),
                    Ni = xa_air_v_ninsts(Insts),
                    Fxv = xa_be_wasm_blk_fxcall_var(Insts, 0, Ni),
                    Tm = xa_air_blk_term(B),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Targs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    FgNext = case ((Top =:= "br") andalso
                        (xa_list_len(Targs) >= 3) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= var) andalso
                        (al_car(al_nth(1, Targs)) =:= 'blk-ref') andalso
                        (al_car(al_nth(2, Targs)) =:= 'blk-ref')) of
                        true -> Tn = al_nth(1, al_nth(1, Targs)),
                        Fn = al_nth(1, al_nth(2, Targs)),
                        Ic = begin
                            V = maps:get(Tn, InCnt, nil),
                            case (V =:= nil orelse V =:= []) of
                                true -> 0;
                                false -> V
                            end
                        end,
                        Fg0 = case ((not (Tn =:= Entry)) andalso (not (Tn =:= Bn)) andalso (not (Tn =:= Fn)) andalso (Ic =:= 1)) of
                            true ->
                                G = xa_be_wasm_blk_num_guard(Insts, 0, Ni, xa_air_v_op_arg1(al_car(Targs)), #{}, #{}, #{}),
                                case (G =:= nil orelse G =:= []) of
                                    true -> Fg;
                                    false -> al_put(Fg, Tn, G)
                                end;
                            false -> Fg
                        end,
                        Fg1 = xa_be_wasm_seed_succ_fx(Fg0, Tn, Entry, Bn, InCnt, Fxv),
                        xa_be_wasm_seed_succ_fx(Fg1, Fn, Entry, Bn, InCnt, Fxv);
                        false -> case ((Top =:= "jump") andalso
                            (is_list(Targs) andalso Targs =/= []) andalso
                            (al_car(al_car(Targs)) =:= 'blk-ref')) of
                            true -> xa_be_wasm_seed_succ_fx(Fg, al_nth(1, al_car(Targs)), Entry, Bn, InCnt, Fxv);
                            false -> Fg
                        end
                    end,
                    xa_be_wasm_seed_num_guards(Blks, al_wrap((Bi + 1)), Nb, Entry, Reach, InCnt, FgNext)
            end
    end.

%% Collect runtime-proven numeric SSA defs (`fix`/`bigint`/`f64` facts and `l.fix.word`) in block instructions into `nm`.
% local
xa_be_wasm_nm_insts(Insts, I, N, Nm) ->
    case (I >= N) of
        true -> Nm;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((Ds =:= nil orelse Ds =:= []) orelse al_pairp(al_cdr(Ds))) of
                true -> xa_be_wasm_nm_insts(Insts, al_wrap((I + 1)), N, Nm);
                false ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    Op = al_str(xa_air_inst_op(Ins)),
                    Fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(Ins)),
                    IsN = ((Fk =:= "fix") orelse (Fk =:= "bigint") orelse (Fk =:= "f64") orelse (Op =:= "l.fix.word")),
                    xa_be_wasm_nm_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        case al_truthy(IsN) of
                            true -> al_put(Nm, Dn, true);
                            false -> Nm
                        end
                    )
            end
    end.

%% Collect runtime-proven numeric SSA defs across all reachable blocks into `nm`.
% local
xa_be_wasm_nm_blks(Blks, Bi, Nb, Reach, Nm) ->
    case (Bi >= Nb) of
        true -> Nm;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            Nm1 = case al_null(maps:get(Bn, Reach, nil)) of
                true -> Nm;
                false -> xa_be_wasm_nm_insts(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B)), Nm)
            end,
            xa_be_wasm_nm_blks(Blks, al_wrap((Bi + 1)), Nb, Reach, Nm1)
    end.

%% Rewrite `call.rt rt_b_f64 v` -> `call.rt rt_wasm_f64_from_num v` in instructions `i..n-1` when `v` is proven numeric.
%% Adds trapping `rt_b_fx_*` fixnum facts to `fgm` strictly AFTER visiting the call so earlier `(f64 x)` never sees them.
%% Returns `(cons rev-insts fgm-out)`.
% local
xa_be_wasm_spec_f64_insts(Insts, I, N, Nm, Fgm, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, Fgm);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Cn = case (Op =:= "call.rt") of
                true -> xa_air_v_callee_name(Args);
                false -> nil
            end,
            Cargs = case (Cn =:= nil orelse Cn =:= []) of
                true -> nil;
                false -> al_cdr(Args)
            end,
            Fgm1 = case ((not (Cn =:= nil orelse Cn =:= [])) andalso
                al_truthy(xa_be_wasm_fx_cmp_rt_p(Cn)) andalso
                (is_list(Cargs) andalso Cargs =/= []) andalso
                (xa_air_v_op_tag(al_car(Cargs)) =:= var)) of
                true ->
                    al_put(case (Fgm =:= nil orelse Fgm =:= []) of
    true -> #{};
    false -> Fgm
end, xa_air_v_op_arg1(al_car(Cargs)), true);
                false -> Fgm
            end,
            case ((Cn =:= "rt_b_f64") andalso
                (xa_list_len(Cargs) =:= 1) andalso
                (xa_air_v_op_tag(al_car(Cargs)) =:= var) andalso
                al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(al_car(Cargs)), Nm, Fgm))) of
                true ->
                    xa_be_wasm_spec_f64_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Nm,
                        Fgm1,
                        al_cons(xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            "call.rt",
                            al_cons(['imm-sym', "rt_wasm_f64_from_num"], Cargs),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ), Acc)
                    );
                false -> xa_be_wasm_spec_f64_insts(Insts, al_wrap((I + 1)), N, Nm, Fgm1, al_cons(Ins, Acc))
            end
    end.

%% Rewrite all blocks of one function for numeric `(f64 x)` specialization.
% local
xa_be_wasm_spec_f64_blks(Blks, Bi, Nb, Reach, FgEff, Nm, Acc) ->
    case (Bi >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            Fgm = case al_null(maps:get(Bn, Reach, nil)) of
                true -> nil;
                false -> xa_be_wasm_blk_gm(Bn, FgEff)
            end,
            Insts = xa_air_blk_insts(B),
            Pr = xa_be_wasm_spec_f64_insts(Insts, 0, xa_air_v_ninsts(Insts), Nm, Fgm, nil),
            Irev = al_car(Pr),
            FgmOut = al_cdr(Pr),
            Tm = xa_air_blk_term(B),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Tnm = case (Top =:= "tailcall.rt") of
                true -> xa_air_v_callee_name(Targs);
                false -> nil
            end,
            Tcargs = case (Tnm =:= nil orelse Tnm =:= []) of
                true -> nil;
                false -> al_cdr(Targs)
            end,
            Tm1 = case ((Tnm =:= "rt_b_f64") andalso
                (xa_list_len(Tcargs) =:= 1) andalso
                (xa_air_v_op_tag(al_car(Tcargs)) =:= var) andalso
                al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(al_car(Tcargs)), Nm, FgmOut))) of
                true ->
                    xa_air_mk_term(
                        "tailcall.rt",
                        al_cons(['imm-sym', "rt_wasm_f64_from_num"], Tcargs),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    );
                false -> Tm
            end,
            xa_be_wasm_spec_f64_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Reach,
                FgEff,
                Nm,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(B),
                    Bn,
                    xa_air_blk_params(B),
                    xa_air_list_to_vec(lists:reverse(Irev)),
                    Tm1,
                    xa_air_blk_attrs(B)
                ), Acc)
            )
    end.

%% Apply flow-sensitive runtime-proven numeric `(f64 x)` specialization across function list `fns`.
% local
xa_be_wasm_spec_f64_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = xa_air_v_nblks(Blks),
            xa_be_wasm_spec_f64_fns(
                al_cdr(Fns),
                al_cons(case ((Nb =< 0) orelse (not al_truthy(xa_be_wasm_fn_has_f64_p(Blks, 0, Nb)))) of
                    true -> Fn;
                    false ->
                        Entry = xa_air_blk_name(xa_air_v_blk_at(Blks, 0)),
                        St = xa_be_wasm_sf_blks(Blks, 0, Nb, nil, #{}, #{}, #{}, #{}),
                        Reach = xa_be_wasm_cfg_reach([Entry], #{}, al_nth(3, St)),
                        Rcfg = xa_be_wasm_build_reach_cfg(Blks, 0, Nb, Reach, al_nth(3, St), #{}, #{}, #{}),
                        Fg = xa_be_wasm_seed_num_guards(Blks, 0, Nb, Entry, Reach, al_nth(0, Rcfg), #{}),
                        FgEff = xa_be_wasm_compute_eff(Blks, Nb, Entry, Reach, al_nth(1, Rcfg), Fg),
                        Nm0 = xa_be_wasm_nm_blks(Blks, 0, Nb, Reach, al_nth(1, St)),
                        Nm = xa_be_wasm_bparam_strs(Blks, Nb, Reach, al_nth(0, Rcfg), al_nth(2, Rcfg), FgEff, Nm0),
                        xa_air_mk_fn(
                            xa_air_fn_name(Fn),
                            xa_air_fn_params(Fn),
                            xa_air_fn_rets(Fn),
                            xa_air_fn_effects(Fn),
                            xa_air_fn_caps(Fn),
                            xa_be_wasm_spec_f64_blks(Blks, 0, Nb, Reach, FgEff, Nm, nil),
                            xa_air_fn_valtbl(Fn),
                            xa_air_fn_valord(Fn),
                            xa_air_fn_blkidx(Fn),
                            xa_air_fn_attrs(Fn)
                        )
                end, Acc)
            )
    end.

%% Apply flow-sensitive numeric `(f64 x)` specialization (and `--wasm-compact` diamond/guard/alloc outlining) across `lmod`.
xa_be_wasm_spec_f64_mod(Lmod, Cmod, Td) ->
    M1 = xa_air_mk_mod(
        xa_air_mod_name(Lmod),
        xa_air_mod_data(Lmod),
        xa_be_wasm_spec_f64_fns(xa_air_mod_funcs(Lmod), nil),
        xa_air_mod_attrs(Lmod)
    ),
    Wo = case (Td =:= nil orelse Td =:= []) of
        true -> nil;
        false -> al_nth(8, Td)
    end,
    DbgP = ((not (Wo =:= nil orelse Wo =:= [])) andalso (not al_null(maps:get("dbg", Wo, nil)))),
    case ((not (Wo =:= nil orelse Wo =:= [])) andalso (not al_null(maps:get("compact", Wo, nil)))) of
        true ->
            M2 = xa_air_mk_mod(
                xa_air_mod_name(M1),
                xa_air_mod_data(M1),
                xa_be_wasm_diet_diamonds_fns(xa_air_mod_funcs(M1), nil),
                xa_air_mod_attrs(M1)
            ),
            xa_be_wasm_diet_guards_mod(M2, xa_air_build_data_map_loop(xa_air_mod_data(M2), #{}), DbgP);
        false -> M1
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

