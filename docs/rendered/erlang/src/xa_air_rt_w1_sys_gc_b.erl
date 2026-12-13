% [Alien pure view (erlang) | 56 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1s_rt_gc_run_form_for/1, xa_air_rt_w1s_gc_arena_routines_b/0, xa_air_rt_w1s_lisp_io_routines/0]).

%% Single-slot nursery copy helper for `rt_w1s_gc_scan_minor_loop` (zero spills).
% local
xa_air_rt_w1s_gc_minor_slot_local(OvExpr, DstBase, DstOff) ->
    [
        'let',
        [[ov, i64, OvExpr]],
        [
            'if',
            ['and', ['u<', ['-', ov, ns], tagged_span], ['u<', ['-', ['and', ov, 7], 1], 6]],
            [
                'let*',
                [
                    [tg, i64, ['and', ov, 7]],
                    [op, ptr, ['i64->ptr', ['and', ov, -8]]],
                    [chdr, i64, [load, i64, op, 0]]
                ],
                xa_air_rt_w1s_gc_copy_slot(op, chdr, tg, DstBase, DstOff, nil)
            ]
        ]
    ].

%% Pair (hdr == 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies).
% local
xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_pair_scan() ->
    [
        'let',
        [
            [ps, i64, scan],
            [ov0, i64, [load, i64, ['i64->ptr', scan], 8]],
            [ov1, i64, [load, i64, ['i64->ptr', scan], 16]]
        ],
        ['set!', scan, ['+', scan, 24]],
        [
            'if',
            ['and', ['u<', ['-', ov0, ns], tagged_span], ['u<', ['-', ['and', ov0, 7], 1], 6]],
            [
                'let*',
                [
                    [tg0, i64, ['and', ov0, 7]],
                    [op0, ptr, ['i64->ptr', ['and', ov0, -8]]],
                    [chdr0, i64, [load, i64, op0, 0]],
                    [chdr1, i64, 0]
                ],
                [
                    'if',
                    ['and', ['u<', ['-', ov1, ns], tagged_span], ['u<', ['-', ['and', ov1, 7], 1], 6]],
                    ['set!', chdr1, [load, i64, ['i64->ptr', ['and', ov1, -8]], 0]]
                ],
                xa_air_rt_w1s_gc_copy_slot(op0, chdr0, tg0, ps, 8, nil),
                [
                    'if',
                    ['!=', chdr1, 0],
                    [
                        'let',
                        [[tg1, i64, ['and', ov1, 7]], [op1, ptr, ['i64->ptr', ['and', ov1, -8]]]],
                        ['if', ['==', ['ptr->i64', op1], ['ptr->i64', op0]], ['set!', chdr1, [load, i64, op1, 0]]],
                        xa_air_rt_w1s_gc_copy_slot(op1, chdr1, tg1, ps, 16, nil)
                    ]
                ]
            ],
            xa_air_rt_w1s_gc_minor_slot_local(ov1, ps, 16)
        ]
    ].

%% Generic (hdr != 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 1-slot loop with fast paths for strings (16),
%% HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
% local
xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_generic_scan() ->
    [
        'let',
        [[sub, i64, ['and', hdr, 248]], [totb, i64, [shr, hdr, 8]], [sb, i64, 0], [se, i64, 0]],
        ['if', ['==', sub, 16], [progn, ['set!', scan, ['+', scan, totb]], [continue]]],
        [
            'if',
            ['==', sub, 232],
            [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, totb]]],
            [
                'if',
                ['==', sub, 168],
                [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, 24]]],
                [
                    progn,
                    [
                        'if',
                        ['==', ['and', [shr, 577282360, [shr, sub, 3]], 1], 0],
                        [progn, ['set!', scan, ['+', scan, totb]], [continue]]
                    ],
                    [
                        'if',
                        ['==', sub, 104],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', scan], 8]]],
                            ['set!', sb, ['+', scan, 16]],
                            ['set!', se, ['+', ['+', scan, 16], [shl, n, 3]]]
                        ],
                        [
                            'if',
                            ['==', sub, 32],
                            [progn, ['set!', sb, ['+', scan, 32]], ['set!', se, ['+', scan, totb]]],
                            [progn, ['set!', sb, ['+', scan, 8]], ['set!', se, ['+', scan, 16]]]
                        ]
                    ]
                ]
            ]
        ],
        ['set!', scan, ['+', scan, totb]],
        [
            while,
            ['u<', sb, se],
            xa_air_rt_w1s_gc_minor_slot_local([load, i64, ['i64->ptr', sb], 0], sb, 0),
            ['set!', sb, ['+', sb, 8]]
        ]
    ].

%% Builds compact single-body minor-GC remset scanner `rt_w1s_gc_scan_remset_minor`, pausing on bit-0 entries.
% local
xa_air_rt_w1s_gc_scan_remset_minor_form() ->
    [
        routine,
        "rt_w1s_gc_scan_remset_minor",
        [[rbuf, i64], [ri_in, i64], [rcnt, i64], [ns, i64], [nsz, i64], [to_slot, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [
                [ri, i64, ri_in],
                [tagged_span, i64, ['and', ['+', nsz, 7], -8]],
                [to_p, ptr, ['i64->ptr', [load, i64, ['i64->ptr', to_slot], 0]]]
            ],
            [
                while,
                ['<', ri, rcnt],
                [
                    'let',
                    [[slot_addr, i64, [loadx, i64, ['i64->ptr', rbuf], ri, 8, 0]]],
                    [
                        'if',
                        ['!=', ['and', slot_addr, 1], 0],
                        [progn, [store, i64, ['i64->ptr', to_slot], 0, ['ptr->i64', to_p]], [ret, ri]]
                    ],
                    xa_air_rt_w1s_gc_minor_slot_local([load, i64, ['i64->ptr', slot_addr], 0], slot_addr, 0),
                    ['set!', ri, ['+', ri, 1]]
                ]
            ],
            [store, i64, ['i64->ptr', to_slot], 0, ['ptr->i64', to_p]],
            [ret, ri]
        ]
    ].

%% Rebuilds the call-free leaf `rt_w1s_gc_scan_minor_loop` routine from zero-spill pair and generic branches.
% local
xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_form() ->
    [
        routine,
        "rt_w1s_gc_scan_minor_loop",
        [[scan_s, i64], [to_p_in, i64], [ns, i64], [nsz, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [
                [scan, i64, scan_s],
                [to_p, ptr, ['i64->ptr', to_p_in]],
                [tagged_span, i64, ['and', ['+', nsz, 7], -8]]
            ],
            [
                while,
                ['u<', scan, ['ptr->i64', to_p]],
                [
                    'let',
                    [[hdr, i64, [load, i64, ['i64->ptr', scan], 0]]],
                    [
                        'if',
                        ['!=', hdr, 6152],
                        xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_generic_scan(),
                        xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_pair_scan()
                    ]
                ]
            ],
            [ret, ['ptr->i64', to_p]]
        ]
    ].

%% Piece 1 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form.
% local
xa_air_rt_w1s_rt_gc_run_piece_1() ->
    [[attrs, noguard]].

%% Piece 2 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form-for; constructs the top-level `(let* ...)` with same-shard sub-helpers for the Path A/B/C bodies so each `def-` stays <= 140 LOC.
% local
xa_air_rt_w1s_rt_gc_run_piece_2(AcrPoolP) ->
    [
        ['let*' | al_cons(([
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
        ] ++ case al_truthy(AcrPoolP) of
            true ->
                [
                    [
                        want_sz,
                        i64,
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                            [load, i64, ['i64->ptr', ['+', tc, 123000]], 0],
                            0
                        ]
                    ]
                ];
            false -> nil
        end), (xa_air_rt_w1s_rt_gc_run_preamble_stmts(AcrPoolP) ++ [
            xa_air_rt_w1s_rt_gc_run_path_a_form(),
            xa_air_rt_w1s_rt_gc_run_path_b_form(AcrPoolP),
            xa_air_rt_w1s_rt_gc_run_path_c_form(AcrPoolP)
        ]))]
    ].

%% Initial old-gen lazy creation statement for `rt_gc_run`; when acr-pool-p is truthy, draws from rt_acr_old_alloc and clears TC+184.
% local
xa_air_rt_w1s_rt_gc_run_init_old_stmt(AcrPoolP) ->
    case al_truthy(AcrPoolP) of
        true ->
            [
                'if',
                ['and', ['==', os, 0], ['!=', ns, 0], ['==', maj_req, 0]],
                [
                    'let*',
                    [
                        [
                            init0,
                            i64,
                            [
                                'if',
                                ['and', ['!=', ['tc-load', sandbox], 2], ['u>=', nsz, 1048576]],
                                [shl, nsz, 1],
                                ['if', ['u<', nsz, 65536], 65536, nsz]
                            ]
                        ],
                        [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                        [init_osz, i64, ['if', ['and', ['>', mcap, 0], ['u>', init0, mcap]], mcap, init0]],
                        [m, i64, [call, "rt_acr_old_alloc", init_osz]]
                    ],
                    [
                        'if',
                        ['or', ['<=', m, 0], ['u>', m, -4096]],
                        [progn, ['tc-store', 'is-major', 0], ['call-void', "rt_gc_oom"], [ret]]
                    ],
                    ['tc-store', 'old-start', m],
                    ['tc-store', 'old-bump', m],
                    ['tc-store', 'old-end', ['+', m, init_osz]],
                    [store, i64, ['i64->ptr', ['+', tc, 184]], 0, 0],
                    ['if', ['==', ['tc-load', 'semi-size'], 0], ['tc-store', 'semi-size', init_osz]],
                    ['set!', os, m],
                    ['set!', ob, m],
                    ['set!', oe, ['+', m, init_osz]]
                ]
            ];
        false ->
            [
                'if',
                ['and', ['==', os, 0], ['!=', ns, 0], ['==', maj_req, 0]],
                [
                    'let*',
                    [
                        [
                            init0,
                            i64,
                            [
                                'if',
                                ['and', ['!=', ['tc-load', sandbox], 2], ['u>=', nsz, 1048576]],
                                [shl, nsz, 1],
                                ['if', ['u<', nsz, 65536], 65536, nsz]
                            ]
                        ],
                        [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                        [init_osz, i64, ['if', ['and', ['>', mcap, 0], ['u>', init0, mcap]], mcap, init0]],
                        [m, i64, [sys, mmap, 0, init_osz, 3, 34, -1, 0]]
                    ],
                    [
                        'if',
                        ['or', ['<=', m, 0], ['u>', m, -4096]],
                        [progn, ['tc-store', 'is-major', 0], ['call-void', "rt_gc_oom"], [ret]]
                    ],
                    ['tc-store', 'old-start', m],
                    ['tc-store', 'old-bump', m],
                    ['tc-store', 'old-end', ['+', m, init_osz]],
                    ['if', ['==', ['tc-load', 'semi-size'], 0], ['tc-store', 'semi-size', init_osz]],
                    ['set!', os, m],
                    ['set!', ob, m],
                    ['set!', oe, ['+', m, init_osz]]
                ]
            ]
    end.

%% Pooled transient arena-nursery borrow expression for `rt_acr_gc_run`: when `rt_acr_nursery_grow` cannot grow
%% inside `with-arena` because `acr_nur_budget` is full, borrow a warm power-of-2 slab (64 KiB..256 KiB) from
%% `rt_acr_old_alloc`, track it in `acr_nur_grown`, and mark `TC+122992` bit 62 so `rt_arena_exit` returns it.
% local
xa_air_rt_w1s_acr_borrow_arena_form(ReqExpr) ->
    ['if', ['and', ['>', ['tc-load', 'arena-depth'], 0], ['!=', ReqExpr, 0], ['u<=', ReqExpr, 131072], ['==', [load, i64, ['i64->ptr', ['+', tc, 122904]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0], 0], ['or', ['==', ['tc-load', sandbox], 0], ['==', ['tc-load', sandbox], 3]]], ['let*', [[pol, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_max"]], 0]], [cap, i64, ['if', ['<', pol, 0], ['-', 0, pol], pol]], [act, i64, [load, i64, ['i64->ptr', ['+', tc, 122888]], 0]], [stk, i64, ['if', ['==', act, 0], 0, [load, i64, ['i64->ptr', act], 40]]], [target, i64, ['if', ['u<=', ReqExpr, 49152], 65536, ['if', ['u<=', ReqExpr, 98304], 131072, 262144]]]], ['if', ['and', ['!=', stk, 0], ['u>', target, nsz], ['u<=', target, cap]], ['let', [[mem, i64, [call, "rt_acr_old_alloc", target]]], ['if', ['and', ['>', mem, 0], ['u<=', mem, -4096]], ['let*', [[cns, i64, ['+', ['+', stk, [load, i64, ['i64->ptr', act], 48]], 3456]], [held, i64, ['if', ['==', ns, cns], 0, nsz]]], ['if', ['!=', held, 0], ['if', ['and', ['u>=', nsz, 65536], ['u<=', nsz, 2097152], ['==', ['and', nsz, ['-', nsz, 1]], 0]], ['call-void', "rt_acr_old_free", ns, nsz, nsz], ['sys-void', munmap, ns, nsz]]], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0, ['-', target, held]], ['tc-store', 'nursery-start', mem], ['tc-store', 'nursery-end', ['+', mem, target]], ['tc-store', 'nursery-size', target], [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, ['or', cap, 4611686018427387904]], ['set!', ns, mem], ['set!', ne, ['+', mem, target]]]]]]]].

%% Pooled transient arena-nursery return expression for `rt_acr_gc_run`: restores the in-slot slab nursery `cns`,
%% decrements `acr_nur_grown`, resets `TC+122992`, and returns the emptied slab to `rt_acr_old_free`.
% local
xa_air_rt_w1s_acr_return_arena_form() ->
    [
        'if',
        [
            'and',
            ['==', want_sz, -1],
            ['!=', ns, 0],
            ['==', alt_s, 0],
            ['==', [load, i64, ['i64->ptr', ['+', tc, 122904]], 0], 0],
            ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0], 0]
        ],
        [
            'let*',
            [
                [act, i64, [load, i64, ['i64->ptr', ['+', tc, 122888]], 0]],
                [stk, i64, ['if', ['==', act, 0], 0, [load, i64, ['i64->ptr', act], 40]]],
                [base_nsz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]]
            ],
            [
                'if',
                ['and', ['!=', stk, 0], ['u>', nsz, base_nsz]],
                [
                    'let',
                    [[cns, i64, ['+', ['+', stk, [load, i64, ['i64->ptr', act], 48]], 3456]]],
                    [
                        'if',
                        ['!=', ns, cns],
                        [
                            'let',
                            [
                                [old_ns, i64, ns],
                                [old_nsz, i64, nsz],
                                [pol, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_max"]], 0]]
                            ],
                            [xadd, i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0, ['-', 0, old_nsz]],
                            ['tc-store', 'nursery-start', cns],
                            ['tc-store', 'nursery-end', ['+', cns, base_nsz]],
                            ['tc-store', 'nursery-size', base_nsz],
                            [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, ['if', ['<', pol, 0], ['-', 0, pol], pol]],
                            ['set!', ns, cns],
                            ['set!', ne, ['+', cns, base_nsz]],
                            ['set!', nsz, base_nsz],
                            [
                                'if',
                                [
                                    'and',
                                    ['u>=', old_nsz, 65536],
                                    ['u<=', old_nsz, 2097152],
                                    ['==', ['and', old_nsz, ['-', old_nsz, 1]], 0]
                                ],
                                ['call-void', "rt_acr_old_free", old_ns, old_nsz, old_nsz],
                                ['sys-void', munmap, old_ns, old_nsz]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Preamble statements of `rt_gc_run` body: consume the pending major-GC request, clear any ACR medium-alloc hint
%% (growing an empty nursery in O(1) without allocating old-gen, or borrowing/returning a pooled transient arena
%% nursery under budget pressure), drop a stale ring spare, re-check escalation triggers, bump gc-bytes-alloc, and
%% lazily initialize the 2-gen old-gen on the first GC.
% local
xa_air_rt_w1s_rt_gc_run_preamble_stmts(AcrPoolP) ->
    append(
        case al_truthy(AcrPoolP) of
            true -> [['if', ['!=', want_sz, 0], [progn, [store, i64, ['i64->ptr', ['+', tc, 123000]], 0, 0], ['if', ['==', want_sz, -1], [progn, [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 1048575]], ['if', ['and', ['==', maj_req, 0], ['==', used_n, 0], ['==', ['tc-load', 'remset-count'], 0]], [progn, xa_air_rt_w1s_acr_return_arena_form(), ['hp-set', ns], ['hl-set', ne], ['call-void', "rt_w1s_sync_arenas", tc, ns], [ret]]]]], ['if', ['and', ['>', want_sz, 0], ['!=', ns, 0], ['==', maj_req, 0], ['==', used_n, 0], ['==', ['tc-load', 'remset-count'], 0], ['==', alt_s, 0], ['u>=', nsz, 16384], ['u>=', want_sz, [shr, nsz, 1]], ['u<=', want_sz, 131072]], ['let*', [[gw, i64, ['if', ['and', ['>', ['tc-load', 'arena-depth'], 0], ['u>=', want_sz, 16384]], ['if', ['u<=', want_sz, 49152], 24576, ['if', ['u<=', want_sz, 98304], 49152, want_sz]], want_sz]], [tgt, i64, ['if', ['u<=', want_sz, 49152], 65536, ['if', ['u<=', want_sz, 98304], 131072, 262144]]], [storm, i64, ['if', ['and', ['>', ['tc-load', 'arena-depth'], 0], ['>', ['*', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0], tgt], ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_budget"]], 0]]], 1, 0]], [next, i64, ['if', ['!=', storm, 0], 0, [call, "rt_acr_nursery_grow", ns, nsz, gw, 0]]]], ['if', ['!=', next, 0], ['let', [[nne, i64, ['tc-load', 'nursery-end']]], ['tc-store', 'gc-minor-cnt', ['+', ['tc-load', 'gc-minor-cnt'], 1]], ['hp-set', next], ['hl-set', nne], ['call-void', "rt_w1s_sync_arenas", tc, next], [ret]], [progn, xa_air_rt_w1s_acr_borrow_arena_form(want_sz), ['if', ['!=', ns, ['tc-load', 'nursery-start']], [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, nsz], ['if', ['u>', ['tc-load', 'nursery-size'], nsz], [progn, ['tc-store', 'gc-minor-cnt', ['+', ['tc-load', 'gc-minor-cnt'], 1]], ['hp-set', ns], ['hl-set', ne], ['call-void', "rt_w1s_sync_arenas", tc, ns]], [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, nsz]]], [ret]]]]]]]];
            false -> nil
        end,
        [
            ['tc-store', 'is-major', 0],
            [
                'if',
                [
                    'and',
                    ['!=', ['and', alt_s, 1], 0],
                    ['or', ['==', os, 0], ['==', [call, "rt_w1s_ring_ok", ns], 0]]
                ],
                [progn, ['call-void', "rt_w1s_ring_leave", os, oe], ['set!', alt_s, 0], ['set!', alt_e, 0]]
            ],
            [
                'if',
                ['==', maj_req, 0],
                [
                    progn,
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 69648]], 0], 0],
                        [
                            'let*',
                            [
                                [sb_bytes, i64, [load, i64, ['i64->ptr', ['+', tc, 69704]], 0]],
                                [sb_cnt, i64, [load, i64, ['i64->ptr', ['+', tc, 69712]], 0]],
                                [old_live, i64, ['if', ['and', ['!=', os, 0], ['u>', ob, os]], ['-', ob, os], 0]],
                                [half_old, i64, [shr, old_live, 1]],
                                [t0, i64, ['if', ['u>', nsz, 16777216], nsz, 16777216]],
                                [sb_thresh, i64, ['if', ['u>', half_old, t0], half_old, t0]]
                            ],
                            ['if', ['or', ['u>=', sb_bytes, sb_thresh], ['u>=', sb_cnt, 128]], ['set!', maj_req, 1]]
                        ]
                    ],
                    [
                        'let',
                        [[ftab, i64, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]]],
                        [
                            'if',
                            ['and', ['==', maj_req, 0], ['!=', ftab, 0]],
                            [
                                'let',
                                [[flen, i64, [load, i64, ['i64->ptr', ftab], 8]], [fhd, i64, [load, i64, ['i64->ptr', ftab], 24]]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['and', ['>=', flen, 64], ['>=', flen, [shl, [shr, fhd, 32], 1]]],
                                        ['>=', ['and', fhd, 4294967295], 64]
                                    ],
                                    ['set!', maj_req, 1]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            ['tc-store', 'gc-bytes-alloc', ['+', ['tc-load', 'gc-bytes-alloc'], used_n]]
        ],
        [xa_air_rt_w1s_rt_gc_run_init_old_stmt(AcrPoolP)]
    ).

%% Path A of `rt_gc_run`: empty-nursery fallback when both `os == 0` and `ns == 0`; maps a fresh nursery (recycling an eligible `alt` region) and publishes it as the new to-space.
% local
xa_air_rt_w1s_rt_gc_run_path_a_form() ->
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
                        [
                            'if',
                            ['or', ['<=', m, 0], ['u>', m, -4096]],
                            [progn, ['tc-store', 'is-major', 0], ['call-void', "rt_gc_oom"], [ret]]
                        ],
                        ['set!', to_s, m],
                        ['set!', to_e, ['+', m, nsz]]
                    ]
                ]
            ],
            [
                'let',
                [[to_slot, i64, ['+', tc, 56]]],
                [store, i64, ['i64->ptr', to_slot], 0, to_s],
                [
                    'let',
                    [[new_hp, i64, [load, i64, ['i64->ptr', to_slot], 0]]],
                    ['tc-store', 'nursery-start', to_s],
                    ['tc-store', 'nursery-end', to_e],
                    ['tc-store', 'nursery-size', ['-', to_e, to_s]],
                    ['tc-store', 'old-alt-start', ns],
                    ['tc-store', 'old-alt-end', ne],
                    ['tc-store', 'old-bump', 0],
                    ['tc-store', 'remset-count', 0],
                    ['tc-store', 'gc-minor-cnt', ['+', ['tc-load', 'gc-minor-cnt'], 1]],
                    ['tc-store', 'gc-bytes-live', ['-', new_hp, to_s]],
                    ['hp-set', new_hp],
                    ['hl-set', to_e],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [
                            progn,
                            [store, i64, ['i64->ptr', ['+', tc, 368]], 0, to_e],
                            [store, i64, ['i64->ptr', ['+', tc, 408]], 0, new_hp],
                            [store, i64, ['i64->ptr', ['+', tc, 416]], 0, new_hp]
                        ]
                    ],
                    ['call-void', "rt_w1s_sync_arenas", tc, new_hp],
                    [ret]
                ]
            ]
        ]
    ].

%% Path B of `rt_gc_run`: 2-Gen minor GC (when no major request and nursery survivors fit in old-gen); promotes nursery live set into old-gen then publishes the new bump.
% local
xa_air_rt_w1s_rt_gc_run_path_b_form(AcrPoolP) ->
    ['if', ['and', ['==', maj_req, 0], ['!=', ns, 0], ['!=', os, 0]], ['let*', [[b_oe, i64, case al_truthy(AcrPoolP) of
    true -> [call, "rt_acr_old_soft_end", tc, os, oe, nsz];
    false -> oe
end], [mcap, i64, [call, "rt_w1s_max_heap_cap"]], [lim_oe, i64, ['if', ['and', ['>', mcap, 0], ['u>', ['-', b_oe, os], mcap]], ['+', os, mcap], b_oe]]], ['if', ['u<=', ['+', ob, used_n], lim_oe], ['let', [[to_slot, i64, ['+', tc, 56]], [scan_s, i64, ob], [nsz_cur, i64, ['if', ['u>', ne, ns], ['-', ne, ns], 0]]], ['if', ['==', ob, os], ['call-void', "rt_w1s_thp_hint_heap", os, ['-', oe, os]]], ['call-void', "rt_w1s_gc_scan_all_roots_minor", tc, ns, nsz_cur, to_slot], (['let'] ++ [[[new_ob, i64, [call, "rt_w1s_gc_scan_minor_loop", scan_s, [load, i64, ['i64->ptr', to_slot], 0], ns, nsz_cur]]]] ++ [[store, i64, ['i64->ptr', to_slot], 0, new_ob]] ++ [['call-void', "rt_w1s_gc_sweep_syms_2gen", tc, ns, ne, 0, 0, 0]] ++ [['call-void', "rt_w1s_fut_weak_sweep", tc, ns, ne, os, oe, 0]] ++ [['tc-store', 'remset-count', 0]] ++ [['tc-store', 'gc-minor-cnt', ['+', ['tc-load', 'gc-minor-cnt'], 1]]] ++ [['tc-store', 'gc-bytes-live', ['-', new_ob, os]]] ++ [['if', ['and', ['!=', alt_s, 0], ['==', ['and', alt_s, 1], 0], ['!=', alt_s, os], ['u>', alt_e, alt_s]], [progn, ['if', ['u>', ['-', alt_e, alt_s], nsz], [progn, ['call-void', "rt_w1s_nursery_unmap", ns, ne], ['set!', ns, alt_s], ['set!', ne, alt_e], ['tc-store', 'nursery-start', alt_s], ['tc-store', 'nursery-end', alt_e], ['tc-store', 'nursery-size', ['-', alt_e, alt_s]]], ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]]], ['tc-store', 'old-alt-start', 0], ['tc-store', 'old-alt-end', 0]]]] ++ case al_truthy(AcrPoolP) of
    true -> [xa_air_rt_w1s_acr_grow_young(['-', new_ob, scan_s])];
    false -> nil
end ++ [['set!', ne, [call, "rt_w1s_nursery_next_end", ns, ne, ['-', new_ob, scan_s]]]] ++ [['tc-store', 'nursery-end', ne]] ++ [['hp-set', ns]] ++ [['hl-set', ne]] ++ [['if', ['==', ['tc-load', sandbox], 2], [progn, [store, i64, ['i64->ptr', ['+', tc, 368]], 0, ne], [store, i64, ['i64->ptr', ['+', tc, 408]], 0, ns], [store, i64, ['i64->ptr', ['+', tc, 416]], 0, ns]]]] ++ [['call-void', "rt_w1s_sync_arenas", tc, ns]] ++ [[ret]])]]]].

%% Move an emptied ACR nursery only after all roots and weak objects have been processed; surv-expr names the bytes
%% the collection promoted (a minor one's, 0 after a major one), rt_acr_nursery_grow's evidence of surviving data.
% local
xa_air_rt_w1s_acr_grow_young(SurvExpr) ->
    ['if', ['==', want_sz, -1], xa_air_rt_w1s_acr_return_arena_form(), ['let*', [[req_w, i64, ['if', ['>', want_sz, 0], want_sz, maj_req]], [want, i64, ['if', ['and', ['u>=', req_w, [shr, nsz, 1]], ['u<=', req_w, 131072]], req_w, 0]], [gw, i64, ['if', ['and', ['>', ['tc-load', 'arena-depth'], 0], ['u>=', want, 16384]], ['if', ['u<=', want, 49152], 24576, ['if', ['u<=', want, 98304], 49152, want]], want]], [tgt, i64, ['if', ['u<=', want, 49152], 65536, ['if', ['u<=', want, 98304], 131072, 262144]]], [storm, i64, ['if', ['and', ['>', ['tc-load', 'arena-depth'], 0], ['!=', want, 0], ['>', ['*', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0], tgt], ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_budget"]], 0]]], 1, 0]]], ['if', ['and', ['==', alt_s, 0], ['u>=', nsz, 16384], ['or', ['u>=', used_n, [shr, nsz, 1]], ['!=', want, 0]]], ['let', [[next, i64, ['if', ['!=', storm, 0], 0, [call, "rt_acr_nursery_grow", ns, nsz, gw, SurvExpr]]]], ['if', ['!=', next, 0], [progn, ['set!', ns, next], ['set!', ne, ['tc-load', 'nursery-end']]], ['if', ['>', want_sz, 0], [progn, xa_air_rt_w1s_acr_borrow_arena_form(want_sz), ['if', ['==', ['tc-load', 'nursery-size'], nsz], [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, nsz]]]]]]]]].

%% Path C to-space allocation statement: stock calls sys mmap verbatim; ACR rounds <= 2 MiB to a power-of-2 bucket (also clamping any non-power-of-2 doubling overshoot when need <= 2 MiB) and draws from rt_acr_old_alloc.
% local
xa_air_rt_w1s_rt_gc_run_path_c_alloc(AcrPoolP) ->
    case al_truthy(AcrPoolP) of
        true ->
            [
                'if',
                ['==', new_old, 0],
                [
                    progn,
                    ['if', ['and', ['u<=', need, 2097152], ['u>', new_sz, 2097152]], ['set!', new_sz, 2097152]],
                    [
                        'if',
                        ['u<=', new_sz, 65536],
                        ['set!', new_sz, 65536],
                        [
                            'if',
                            ['u<=', new_sz, 131072],
                            ['set!', new_sz, 131072],
                            [
                                'if',
                                ['u<=', new_sz, 262144],
                                ['set!', new_sz, 262144],
                                [
                                    'if',
                                    ['u<=', new_sz, 524288],
                                    ['set!', new_sz, 524288],
                                    [
                                        'if',
                                        ['u<=', new_sz, 1048576],
                                        ['set!', new_sz, 1048576],
                                        ['if', ['u<=', new_sz, 2097152], ['set!', new_sz, 2097152]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', new_old, [call, "rt_acr_old_alloc", new_sz]],
                    [
                        'if',
                        ['or', ['<=', new_old, 0], ['u>', new_old, -4096]],
                        [
                            'let',
                            [
                                [
                                    min_sz,
                                    i64,
                                    [
                                        'if',
                                        ['==', ['arch-id'], 1],
                                        ['and', ['+', need0, 16383], -16384],
                                        ['and', ['+', need0, 4095], -4096]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['u<', min_sz, new_sz],
                                [progn, ['set!', new_sz, min_sz], ['set!', new_old, [sys, mmap, 0, new_sz, 3, 34, -1, 0]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['or', ['<=', new_old, 0], ['u>', new_old, -4096]],
                        [progn, ['tc-store', 'is-major', 0], ['call-void', "rt_gc_oom"], [ret]]
                    ]
                ]
            ];
        false ->
            [
                'if',
                ['==', new_old, 0],
                [
                    progn,
                    ['set!', new_old, [sys, mmap, 0, new_sz, 3, 34, -1, 0]],
                    [
                        'if',
                        ['or', ['<=', new_old, 0], ['u>', new_old, -4096]],
                        [
                            'let',
                            [
                                [
                                    min_sz,
                                    i64,
                                    [
                                        'if',
                                        ['==', ['arch-id'], 1],
                                        ['and', ['+', need0, 16383], -16384],
                                        ['and', ['+', need0, 4095], -4096]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['u<', min_sz, new_sz],
                                [progn, ['set!', new_sz, min_sz], ['set!', new_old, [sys, mmap, 0, new_sz, 3, 34, -1, 0]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['or', ['<=', new_old, 0], ['u>', new_old, -4096]],
                        [progn, ['tc-store', 'is-major', 0], ['call-void', "rt_gc_oom"], [ret]]
                    ]
                ]
            ]
    end.

%% Path C of `rt_gc_run`: 2-gen major GC head (sizing, ring-region bookkeeping, to-space allocation); delegates the actual root-scan/copy/finalize sequence to `xa-air-rt-w1s-rt-gc-run-path-c-inner`.
% local
xa_air_rt_w1s_rt_gc_run_path_c_form(AcrPoolP) ->
    ['let*' | al_cons([
    [old_used, i64, ['if', ['u>=', ob, os], ['-', ob, os], 0]],
    [extra_need, i64, ['if', ['>', maj_req, 1], maj_req, 0]],
    [need0, i64, ['+', ['+', ['+', old_used, used_n], extra_need], 4096]],
    [room, i64, [call, "rt_w1s_req_room", extra_need]],
    [need, i64, ['if', ['u>', room, need0], room, need0]],
    [semi0, i64, ['tc-load', 'semi-size']],
    [new_sz0, i64, ['if', ['u<', ['+', semi0, nsz], 65536], 65536, ['+', semi0, nsz]]],
    [new_sz, i64, ['if', ['u>', new_sz0, 4294967296], 4294967296, new_sz0]],
    [ring_keep, i64, ['and', alt_s, 1]],
    [ring_use, i64, 0],
    [ring_sz, i64, 0],
    [new_old, i64, 0]
], (case al_truthy(AcrPoolP) of
    true ->
        [
            [
                'if',
                ['u<=', new_sz, 65536],
                ['set!', new_sz, 65536],
                [
                    'if',
                    ['u<=', new_sz, 131072],
                    ['set!', new_sz, 131072],
                    [
                        'if',
                        ['u<=', new_sz, 262144],
                        ['set!', new_sz, 262144],
                        [
                            'if',
                            ['u<=', new_sz, 524288],
                            ['set!', new_sz, 524288],
                            [
                                'if',
                                ['u<=', new_sz, 1048576],
                                ['set!', new_sz, 1048576],
                                ['if', ['u<=', new_sz, 2097152], ['set!', new_sz, 2097152]]
                            ]
                        ]
                    ]
                ]
            ]
        ];
    false -> nil
end ++ [
    [
        while,
        ['u<', new_sz, need],
        [
            'if',
            ['u>=', new_sz, 4294967296],
            [
                'if',
                ['u>', need, 8589934592],
                [progn, ['tc-store', 'is-major', 0], ['call-void', "rt_gc_oom"], [ret]],
                [
                    'let',
                    [
                        [
                            ns_need,
                            i64,
                            [
                                'if',
                                ['==', ['arch-id'], 1],
                                ['and', ['+', need, 16383], -16384],
                                ['and', ['+', need, 4095], -4096]
                            ]
                        ]
                    ],
                    ['set!', new_sz, ['if', ['u>', ns_need, 8589934592], 8589934592, ns_need]]
                ]
            ],
            [
                'let',
                [[dbl, i64, [shl, new_sz, 1]]],
                ['set!', new_sz, ['if', ['u>', dbl, 4294967296], 4294967296, dbl]]
            ]
        ]
    ],
    [
        'if',
        ['!=', ring_keep, 0],
        [
            'let',
            [[cur_rsz, i64, ['-', alt_e, ['and', alt_s, -2]]]],
            [
                'if',
                ['u<=', new_sz, cur_rsz],
                [progn, ['set!', new_old, ['and', alt_s, -2]], ['set!', ring_use, 1], ['set!', ring_sz, cur_rsz]],
                [
                    progn,
                    ['call-void', "rt_w1s_ring_leave", os, oe],
                    ['set!', ring_keep, 0],
                    ['set!', alt_s, 0],
                    ['set!', alt_e, 0]
                ]
            ]
        ]
    ],
    [
        'if',
        ['and', ['==', new_old, 0], ['==', alt_s, 0], ['!=', [call, "rt_w1s_ring_ok", ns], 0]],
        [
            'let',
            [[rcap, i64, [call, "rt_w1s_ring_cap"]]],
            [
                'if',
                ['and', ['>', rcap, 0], ['u<=', new_sz, rcap]],
                [
                    'let',
                    [[rm, i64, [sys, mmap, 0, rcap, 3, 16418, -1, 0]]],
                    [
                        'if',
                        ['and', ['>', rm, 0], ['u<=', rm, -4096]],
                        [progn, ['set!', new_old, rm], ['set!', ring_use, 1], ['set!', ring_sz, rcap]]
                    ]
                ]
            ]
        ]
    ],
    xa_air_rt_w1s_rt_gc_run_path_c_alloc(AcrPoolP),
    ['call-void', "rt_w1s_thp_hint_heap", new_old, new_sz],
    [progn, xa_air_rt_w1s_rt_gc_run_path_c_inner(AcrPoolP)]
]))].

%% Path C old-space release statement: stock unmaps os directly; ACR checks the VMA-split flag at TC+184 and recycles unsplit slabs via rt_acr_old_free.
% local
xa_air_rt_w1s_rt_gc_run_path_c_free_os(AcrPoolP) ->
    case al_truthy(AcrPoolP) of
        true ->
            [
                'if',
                ['==', ring_keep, 0],
                [
                    'let',
                    [[os_split, i64, [load, i64, ['i64->ptr', ['+', tc, 184]], 0]]],
                    ['if', ['!=', os_split, 0], [store, i64, ['i64->ptr', ['+', tc, 184]], 0, 0]],
                    [
                        'if',
                        ['and', ['!=', os, 0], ['u>', oe, os]],
                        [
                            'if',
                            ['!=', os_split, 0],
                            ['sys-void', munmap, os, ['-', oe, os]],
                            [
                                'call-void',
                                "rt_acr_old_free",
                                os,
                                ['-', oe, os],
                                ['if', ['u>=', ob, os], ['-', ob, os], ['-', oe, os]]
                            ]
                        ]
                    ]
                ]
            ];
        false ->
            [
                'if',
                ['and', ['!=', os, 0], ['u>', oe, os], ['==', ring_keep, 0]],
                ['sys-void', munmap, os, ['-', oe, os]]
            ]
    end.

%% Path C plain to-space trim statement: stock trims all plain old-gens; ACR leaves pooled <= 2 MiB power-of-2 slabs untrimmed so they recycle intact (rt_acr_old_soft_end then bounds what minor collections promote into one).
% local
xa_air_rt_w1s_rt_gc_run_path_c_trim(AcrPoolP) ->
    case al_truthy(AcrPoolP) of
        true ->
            [
                'if',
                ['or', ['u>', new_sz, 2097152], ['u<', new_sz, 65536], ['!=', ['and', new_sz, ['-', new_sz, 1]], 0]],
                ['call-void', "rt_w1s_old_trim", new_old, new_sz, ['-', final_to, new_old], extra_need, ysz]
            ];
        false -> ['call-void', "rt_w1s_old_trim", new_old, new_sz, ['-', final_to, new_old], extra_need, ysz]
    end.

%% Path C inner body of `rt_gc_run`: scans roots, drives the major copy loop, sweeps syms/weaks/sbin, retunes old-gen, and either plain-trims or ring-rolls the to-space.
% local
xa_air_rt_w1s_rt_gc_run_path_c_inner(AcrPoolP) ->
    ['let*', [[tmp_slot, ptr, [alloca, 8]], [to_slot, i64, ['ptr->i64', tmp_slot]], [nsz_cur, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]], [osz_cur, i64, ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]]], [store, i64, tmp_slot, 0, new_old], ['call-void', "rt_w1s_gc_scan_all_roots", tc, ns, ne, os, oe, to_slot, 1, 0], (['let*'] ++ [[[to_p0, i64, case al_truthy(AcrPoolP) of
    true -> [load, i64, ['i64->ptr', to_slot], 0];
    false -> [load, i64, tmp_slot, 0]
end], [final_to, i64, ['if', ['==', [load, i64, ['i64->ptr', ['+', tc, 69648]], 0], 0], [call, "rt_w1s_gc_scan_major_loop", new_old, to_p0, ns, nsz_cur, os, osz_cur], [call, "rt_w1s_gc_scan_major_loop_sbin", new_old, to_p0, ns, nsz_cur, os, osz_cur]]]]] ++ [['call-void', "rt_w1s_gc_sweep_syms_2gen", tc, ns, ne, os, oe, 1]] ++ [['call-void', "rt_w1s_fut_weak_sweep", tc, ns, ne, os, oe, 1]] ++ [['call-void', "rt_w1s_sbin_sweep", tc]] ++ [xa_air_rt_w1s_rt_gc_run_path_c_free_os(AcrPoolP)] ++ [['tc-store', 'old-start', new_old]] ++ [['tc-store', 'old-end', ['+', new_old, new_sz]]] ++ [['tc-store', 'old-bump', final_to]] ++ [['let*', [[live_o, i64, ['-', final_to, new_old]], [s_need, i64, [shl, live_o, 1]], [s_cur0, i64, ['if', ['u<', nsz, 65536], 65536, nsz]], [s_cur, i64, ['if', ['u>', s_cur0, 2147483648], 2147483648, s_cur0]]], [while, ['and', ['u<=', s_cur, s_need], ['u<', s_cur, 2147483648]], ['let', [[sd, i64, [shl, s_cur, 1]]], ['set!', s_cur, ['if', ['u>', sd, 2147483648], 2147483648, sd]]]], ['tc-store', 'semi-size', s_cur], ['tc-store', 'gc-bytes-live', live_o]]] ++ [['tc-store', 'remset-count', 0]] ++ [['tc-store', 'gc-major-cnt', ['+', ['tc-load', 'gc-major-cnt'], 1]]] ++ [['if', ['and', ['!=', alt_s, 0], ['==', ring_keep, 0], ['!=', alt_s, os], ['u>', alt_e, alt_s]], ['if', ['and', ['!=', ns, 0], ['u>', ['-', alt_e, alt_s], nsz]], [progn, ['call-void', "rt_w1s_nursery_unmap", ns, ne], ['set!', ns, alt_s], ['set!', ne, alt_e], ['tc-store', 'nursery-start', alt_s], ['tc-store', 'nursery-end', alt_e], ['tc-store', 'nursery-size', ['-', alt_e, alt_s]]], ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]]]]] ++ [['tc-store', 'old-alt-start', 0]] ++ [['tc-store', 'old-alt-end', 0]] ++ case al_truthy(AcrPoolP) of
    true ->
        [
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                [
                    'let',
                    [
                        [pol, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_max"]], 0]],
                        [bfl, i64, ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 4611686018427387904]]
                    ],
                    [
                        store,
                        i64,
                        ['i64->ptr', ['+', tc, 122992]],
                        0,
                        ['or', ['if', ['<', pol, 0], ['-', 0, pol], pol], bfl]
                    ]
                ]
            ],
            xa_air_rt_w1s_acr_grow_young(0)
        ];
    false -> nil
end ++ [['if', ['!=', ns, 0], [progn, ['set!', ne, [call, "rt_w1s_nursery_soft_end", ns, ne]], ['tc-store', 'nursery-end', ne], ['hp-set', ns], ['hl-set', ne], ['if', ['==', ['tc-load', sandbox], 2], [progn, [store, i64, ['i64->ptr', ['+', tc, 368]], 0, ne], [store, i64, ['i64->ptr', ['+', tc, 408]], 0, ns], [store, i64, ['i64->ptr', ['+', tc, 416]], 0, ns]]], ['call-void', "rt_w1s_sync_arenas", tc, ns]]]] ++ [['let', [[ysz, i64, ['if', ['!=', ns, 0], ['-', ne, ns], 0]]], ['if', ['==', ring_use, 0], xa_air_rt_w1s_rt_gc_run_path_c_trim(AcrPoolP), [progn, ['tc-store', 'old-end', ['+', new_old, [call, "rt_w1s_old_keep", new_sz, ['-', final_to, new_old], extra_need, ysz]]], ['if', ['!=', ring_keep, 0], [progn, ['tc-store', 'old-alt-start', ['or', os, 1]], ['tc-store', 'old-alt-end', ['+', os, ring_sz]]], ['let', [[rm2, i64, [sys, mmap, 0, ring_sz, 3, 16418, -1, 0]]], ['if', ['and', ['>', rm2, 0], ['u<=', rm2, -4096]], [progn, ['tc-store', 'old-alt-start', ['or', rm2, 1]], ['tc-store', 'old-alt-end', ['+', rm2, ring_sz]]], ['let*', [[oe0, i64, ['tc-load', 'old-end']], [te, i64, ['+', new_old, ['if', ['==', ['arch-id'], 1], ['and', ['+', ['-', oe0, new_old], 16383], -16384], ['and', ['+', ['-', oe0, new_old], 4095], -4096]]]]], ['if', ['u<', te, ['+', new_old, ring_sz]], ['sys-void', munmap, te, ['-', ['+', new_old, ring_sz], te]]]]]]]]], ['let', [[mcap, i64, [call, "rt_w1s_max_heap_cap"]]], ['if', ['and', ['>', mcap, 0], ['u>', ['+', ['-', final_to, new_old], extra_need], mcap]], ['call-void', "rt_gc_oom"]]]]])].

%% Build either stock `rt_gc_run` (acr-pool-p = nil, exact original form) or ACR's pooled `rt_acr_gc_run` (acr-pool-p = t).
xa_air_rt_w1s_rt_gc_run_form_for(AcrPoolP) ->
    append(
        [
            routine,
            case al_truthy(AcrPoolP) of
                true -> "rt_acr_gc_run";
                false -> "rt_gc_run"
            end,
            nil,
            '->',
            nil
        ],
        xa_air_rt_w1s_rt_gc_run_piece_1(),
        xa_air_rt_w1s_rt_gc_run_piece_2(AcrPoolP)
    ).

%% Rebuilds the oversized stock `rt_gc_run` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
% local
xa_air_rt_w1s_rt_gc_run_form() ->
    xa_air_rt_w1s_rt_gc_run_form_for(nil).

%% Piece 1 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_1() ->
    [
        [
            'if',
            ['!=', ['and', ['val->i64', src], 7], 2],
            [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
        ]
    ].

%% Piece 2 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form; constructs the top-level `(let ...)` with same-shard sub-helpers for the dispatch/while/close/atom branches so each `def-` stays <= 140 LOC.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_2() ->
    [
        [
            'let',
            [
                [slen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', src], 2]], 8]],
                [tc, i64, ['tc-load', base]],
                [is_sb, b1, ['==', ['tc-load', sandbox], 2]]
            ],
            [
                'if',
                is_sb,
                [
                    'let',
                    [[slim, i64, [load, i64, ['i64->ptr', ['+', tc, 504]], 0]]],
                    ['if', ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]], ['call-void', "rt_sb_stack_err"]],
                    [
                        'let',
                        [[f, i64, ['-', [load, i64, ['i64->ptr', ['+', tc, 328]], 0], ['+', slen, 1]]]],
                        [store, i64, ['i64->ptr', ['+', tc, 328]], 0, f],
                        ['if', ['<', f, 0], ['call-void', "rt_sandbox_fuel_err"]]
                    ]
                ]
            ],
            [
                'if',
                [
                    'and',
                    ['==', [load, i64, ['i64->ptr', ['+', tc, 69752]], 0], 0],
                    ['==', ['tc-load', 'arena-depth'], 0]
                ],
                ['call-void', "rt_w1s_pl_cache_syms", tc]
            ],
            xa_air_rt_w1s_rt_w1s_parse_lisp_core_main_form()
        ]
    ].

%% Inner `(let* ...)` body of `rt_w1s_parse_lisp_core`: binds every scanner state variable, skips a shebang on line 0, drives the main scanner `while`, and tail-returns the reversed accumulator.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_main_form() ->
    [
        'let*',
        [
            [has_cache, b1, ['!=', [load, i64, ['i64->ptr', ['+', tc, 69752]], 0], 0]],
            [
                sym_q,
                val,
                [
                    'if',
                    has_cache,
                    [load, val, ['i64->ptr', ['+', tc, 69752]], 0],
                    [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_quote"]]
                ]
            ],
            [
                sym_qq,
                val,
                [
                    'if',
                    has_cache,
                    [load, val, ['i64->ptr', ['+', tc, 69760]], 0],
                    [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_qq"]]
                ]
            ],
            [
                sym_unq,
                val,
                [
                    'if',
                    has_cache,
                    [load, val, ['i64->ptr', ['+', tc, 69768]], 0],
                    [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_unq"]]
                ]
            ],
            [
                sym_unqs,
                val,
                [
                    'if',
                    has_cache,
                    [load, val, ['i64->ptr', ['+', tc, 69776]], 0],
                    [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_unqs"]]
                ]
            ],
            [
                sym_dot,
                val,
                [
                    'if',
                    has_cache,
                    [load, val, ['i64->ptr', ['+', tc, 69784]], 0],
                    [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_dot"]]
                ]
            ],
            [
                sym_veclit,
                val,
                [
                    'if',
                    has_cache,
                    [load, val, ['i64->ptr', ['+', tc, 69792]], 0],
                    [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_veclit"]]
                ]
            ],
            [delim_p, i64, ['val->i64', [data, "rt_d_w1s_pl_delim"]]],
            [kbuf_i, i64, ['ptr->i64', [alloca, 4096]]],
            [kstk_ovf, val, [nil]],
            [depth, i64, 0],
            [cur_k, i64, 0],
            [stk, val, [nil]],
            [cur_items, val, [nil]],
            [qstk, val, [nil]],
            [cur_q, val, [nil]],
            [idx, i64, 0]
        ],
        [
            'if',
            ['>=', slen, 2],
            [
                'let',
                [[sb_p, i64, ['+', ['-', ['val->i64', src], 2], 16]]],
                [
                    'if',
                    [
                        'and',
                        ['==', [zext, i64, [load, i8, ['i64->ptr', sb_p], 0]], 35],
                        ['==', [zext, i64, [load, i8, ['i64->ptr', sb_p], 1]], 33]
                    ],
                    [
                        progn,
                        ['set!', idx, 2],
                        [
                            while,
                            ['<', idx, slen],
                            [
                                'let',
                                [[ch, i64, [zext, i64, [load, i8, ['i64->ptr', sb_p], idx]]]],
                                ['set!', idx, ['+', idx, 1]],
                                ['if', ['==', ch, 10], [break]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            while,
            ['<', idx, slen],
            ['if', is_sb, ['call-void', "rt_w1s_sb_tick"]],
            xa_air_rt_w1s_rt_w1s_parse_lisp_core_scan_body()
        ],
        [
            'if',
            ['or', ['!=', depth, 0], ['!=', ['val->i64', cur_q], 7]],
            [progn, ['call-void', "rt_w1s_pl_err", [data, "rt_d_w1s_pl_uncl"]], [ret, [nil]]]
        ],
        [tailcall, "rt_fbip_reverse", cur_items]
    ].

%% One scan iteration of `rt_w1s_parse_lisp_core`: skips whitespace, dispatches line comment, prefix quote, open list/vec, then delegates the close-paren / string / atom parse/attach-item work to further same-shard sub-helpers.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_scan_body() ->
    [
        'let',
        [[base_p, i64, ['+', ['-', ['val->i64', src], 2], 16]]],
        [
            while,
            ['<', idx, slen],
            [
                'let',
                [[wc, i64, [zext, i64, [load, i8, ['i64->ptr', base_p], idx]]]],
                [
                    'if',
                    ['==', [zext, i64, [load, i8, ['i64->ptr', delim_p], wc]], 2],
                    ['set!', idx, ['+', idx, 1]],
                    [break]
                ]
            ]
        ],
        ['if', ['>=', idx, slen], [break]],
        [
            'let',
            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', base_p], idx]]]],
            [
                'if',
                ['==', c, 59],
                [
                    'let',
                    [
                        [
                            nl,
                            i64,
                            [
                                sar,
                                ['val->i64', [call, "rt_w1d_find_byte_short", ['i64->ptr', base_p], ['+', idx, 1], slen, 10]],
                                3
                            ]
                        ]
                    ],
                    ['set!', idx, ['if', ['<', nl, 0], slen, ['+', nl, 1]]],
                    [continue]
                ]
            ],
            [
                'if',
                ['or', ['==', c, 39], ['==', c, 96], ['==', c, 44]],
                [
                    'let',
                    [[qsym, val, ['if', ['==', c, 39], sym_q, ['if', ['==', c, 96], sym_qq, sym_unq]]]],
                    ['set!', idx, ['+', idx, 1]],
                    [
                        'if',
                        [
                            'and',
                            ['==', c, 44],
                            ['<', idx, slen],
                            ['==', [zext, i64, [load, i8, ['i64->ptr', base_p], idx]], 64]
                        ],
                        [progn, ['set!', qsym, sym_unqs], ['set!', idx, ['+', idx, 1]]]
                    ],
                    ['set!', cur_q, [call, "rt_b_cons", qsym, cur_q]],
                    [continue]
                ]
            ],
            [
                'let',
                [
                    [
                        is_vec_open,
                        b1,
                        [
                            'and',
                            ['==', c, 35],
                            ['<', ['+', idx, 1], slen],
                            ['==', [zext, i64, [load, i8, ['i64->ptr', base_p], ['+', idx, 1]]], 40]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', c, 40], is_vec_open],
                    [
                        progn,
                        ['set!', idx, ['+', idx, ['if', is_vec_open, 2, 1]]],
                        ['set!', stk, [call, "rt_b_cons", cur_items, stk]],
                        ['set!', cur_items, [nil]],
                        [
                            'if',
                            ['<', depth, 512],
                            [storex, i64, ['i64->ptr', kbuf_i], depth, 8, 0, cur_k],
                            ['set!', kstk_ovf, [call, "rt_b_cons", ['fix-word', [shl, cur_k, 3]], kstk_ovf]]
                        ],
                        ['set!', depth, ['+', depth, 1]],
                        ['set!', cur_k, ['if', is_vec_open, 2, 1]],
                        ['set!', qstk, [call, "rt_b_cons", cur_q, qstk]],
                        ['set!', cur_q, [nil]],
                        [continue]
                    ]
                ]
            ],
            [
                'let',
                [[item, val, [nil]], [is_dot, i64, 0], [have_item, i64, 0]],
                ['if', ['==', c, 41], xa_air_rt_w1s_rt_w1s_parse_lisp_core_close_paren_body()],
                [
                    'if',
                    ['and', ['==', have_item, 0], ['or', ['==', c, 34], ['==', c, 124]]],
                    xa_air_rt_w1s_rt_w1s_parse_lisp_core_string_body()
                ],
                ['if', ['==', have_item, 0], xa_air_rt_w1s_rt_w1s_parse_lisp_core_atom_body()],
                [
                    'if',
                    ['!=', ['val->i64', cur_q], 7],
                    [
                        'let',
                        [[qc, val, cur_q]],
                        ['set!', is_dot, 0],
                        [
                            while,
                            ['==', ['and', ['val->i64', qc], 7], 1],
                            [
                                'let',
                                [[qhead, val, [call, "rt_b_car", qc]], [wrap, val, [call, "rt_b_cons", item, [nil]]]],
                                ['set!', item, [call, "rt_b_cons", qhead, wrap]],
                                ['set!', qc, [call, "rt_b_cdr", qc]]
                            ]
                        ],
                        ['set!', cur_q, [nil]]
                    ]
                ],
                [
                    'let*',
                    [
                        [b8, i64, ['if', ['!=', ['and', cur_k, 4], 0], 8, 0]],
                        [b4, i64, ['if', ['and', ['!=', is_dot, 0], ['!=', ['and', cur_k, 64], 0]], 4, 0]]
                    ],
                    ['set!', cur_k, ['or', ['and', cur_k, 67], b8, b4, 64]]
                ],
                ['set!', cur_items, [call, "rt_b_cons", item, cur_items]]
            ]
        ]
    ].

%% Close-paren (`)`) handler body of the parse-lisp scanner: pops one list frame, validates dangling quote state, reverses the accumulated items, and materialises vectors / dotted / proper lists before marking have_item.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_close_paren_body() ->
    [
        progn,
        ['set!', idx, ['+', idx, 1]],
        [
            'if',
            ['==', depth, 0],
            [
                progn,
                ['call-void', "rt_w1s_pl_err_suffix", src, idx, slen, [data, "rt_d_w1s_pl_unexp"]],
                [ret, [nil]]
            ]
        ],
        [
            'if',
            ['!=', ['val->i64', cur_q], 7],
            [
                progn,
                ['call-void', "rt_w1s_pl_err_suffix", src, idx, slen, [data, "rt_d_w1s_pl_dang"]],
                [ret, [nil]]
            ]
        ],
        [
            'let*',
            [
                [fl, i64, cur_k],
                [fkind, i64, ['and', fl, 3]],
                [dot_penult, b1, ['!=', ['and', fl, 8], 0]],
                [ritems, val, cur_items]
            ],
            [
                'let',
                [[stk_p, ptr, ['i64->ptr', ['-', ['val->i64', stk], 1]]]],
                ['set!', cur_items, [load, val, stk_p, 8]],
                ['set!', stk, [load, val, stk_p, 16]]
            ],
            ['set!', depth, ['-', depth, 1]],
            [
                'if',
                ['<', depth, 512],
                ['set!', cur_k, [loadx, i64, ['i64->ptr', kbuf_i], depth, 8, 0]],
                [
                    'let',
                    [[kp, ptr, ['i64->ptr', ['-', ['val->i64', kstk_ovf], 1]]]],
                    ['set!', cur_k, [sar, ['val->i64', [load, val, kp, 8]], 3]],
                    ['set!', kstk_ovf, [load, val, kp, 16]]
                ]
            ],
            [
                'let',
                [[qstk_p, ptr, ['i64->ptr', ['-', ['val->i64', qstk], 1]]]],
                ['set!', cur_q, [load, val, qstk_p, 8]],
                ['set!', qstk, [load, val, qstk_p, 16]]
            ],
            [
                'if',
                ['==', fkind, 2],
                [
                    progn,
                    [
                        'if',
                        dot_penult,
                        [
                            progn,
                            ['call-void', "rt_w1s_pl_err_suffix", src, idx, slen, [data, "rt_d_w1s_pl_vdot"]],
                            [ret, [nil]]
                        ]
                    ],
                    [
                        'if',
                        ['==', as_val, 0],
                        [
                            'let',
                            [[rev, val, [call, "rt_fbip_reverse", ritems]]],
                            ['set!', item, [call, "rt_b_cons", sym_veclit, rev]]
                        ],
                        [
                            'let',
                            [[vcnt, i64, 0], [vc, val, ritems]],
                            [
                                while,
                                ['==', ['and', ['val->i64', vc], 7], 1],
                                ['set!', vcnt, ['+', vcnt, 1]],
                                ['set!', vc, [load, val, ['i64->ptr', ['-', ['val->i64', vc], 1]], 16]]
                            ],
                            [
                                'let*',
                                [
                                    [totb, i64, ['+', 16, ['*', vcnt, 8]]],
                                    [vp, i64, [call, "rt_alloc", totb]],
                                    [vi, i64, ['-', vcnt, 1]],
                                    [vr, val, ritems]
                                ],
                                [store, i64, ['i64->ptr', vp], 0, ['or', [shl, totb, 8], 104]],
                                [store, i64, ['i64->ptr', vp], 8, vcnt],
                                [
                                    while,
                                    ['>=', vi, 0],
                                    [
                                        storex,
                                        val,
                                        ['i64->ptr', ['+', vp, 16]],
                                        vi,
                                        8,
                                        0,
                                        [load, val, ['i64->ptr', ['-', ['val->i64', vr], 1]], 8]
                                    ],
                                    ['set!', vr, [load, val, ['i64->ptr', ['-', ['val->i64', vr], 1]], 16]],
                                    ['set!', vi, ['-', vi, 1]]
                                ],
                                ['set!', item, ['i64->val', ['or', vp, 5]]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        dot_penult,
                        ['==', ['and', ['val->i64', ritems], 7], 1],
                        ['==', ['and', ['val->i64', [call, "rt_b_cdr", ritems]], 7], 1],
                        ['==', ['and', ['val->i64', [call, "rt_b_cddr", ritems]], 7], 1],
                        ['==', ['val->i64', [call, "rt_b_cadr", ritems]], ['val->i64', sym_dot]]
                    ],
                    [
                        'let',
                        [[acc, val, [call, "rt_b_car", ritems]], [rc, val, [call, "rt_b_cddr", ritems]]],
                        [
                            while,
                            ['==', ['and', ['val->i64', rc], 7], 1],
                            ['set!', acc, [call, "rt_b_cons", [call, "rt_b_car", rc], acc]],
                            ['set!', rc, [call, "rt_b_cdr", rc]]
                        ],
                        ['set!', item, acc]
                    ],
                    ['set!', item, [call, "rt_fbip_reverse", ritems]]
                ]
            ],
            ['set!', have_item, 1]
        ]
    ].

%% String / `|symbol|` handler body of the parse-lisp scanner: scans the terminator (escape aware), interns the token (zero-alloc short-bar fast path) or decodes a copy / unescape, and marks have_item.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_string_body() ->
    [
        'let',
        [[term, i64, c], [has_esc, i64, 0], [beg, i64, ['+', idx, 1]], [j, i64, ['+', idx, 1]]],
        [
            while,
            ['<', j, slen],
            [
                'let',
                [[ch, i64, [zext, i64, [load, i8, ['i64->ptr', base_p], j]]]],
                ['if', ['==', ch, term], [break]],
                [
                    'if',
                    ['==', ch, 92],
                    [progn, ['set!', has_esc, 1], ['set!', j, ['+', j, 2]]],
                    ['set!', j, ['+', j, 1]]
                ]
            ]
        ],
        [
            'if',
            ['>=', j, slen],
            [
                progn,
                [
                    'if',
                    ['==', term, 34],
                    ['call-void', "rt_w1s_pl_err", [data, "rt_d_w1s_pl_ustr"]],
                    ['call-void', "rt_w1s_pl_err", [data, "rt_d_w1s_pl_ubar"]]
                ],
                [ret, [nil]]
            ]
        ],
        ['set!', idx, ['+', j, 1]],
        [
            'if',
            ['and', ['==', term, 124], ['==', has_esc, 0], ['<=', ['-', j, beg], 512]],
            ['set!', item, [call, "rt_intern_buf_ptr", ['+', base_p, beg], ['-', j, beg]]],
            [
                'let',
                [
                    [
                        sv,
                        val,
                        [
                            'if',
                            ['==', has_esc, 0],
                            [call, "rt_b_substring", src, ['fix-word', [shl, beg, 3]], ['fix-word', [shl, j, 3]]],
                            [call, "rt_w1s_pl_unesc", src, beg, j]
                        ]
                    ]
                ],
                ['if', ['==', term, 34], ['set!', item, sv], ['set!', item, [call, "rt_b_string_to_symbol", sv]]]
            ]
        ],
        ['set!', have_item, 1]
    ].

%% Atom handler body of the parse-lisp scanner: scans the token to the next delimiter and classifies it as `t` / `nil` / `.` / integer / BigInt / f64 / symbol before marking have_item.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_atom_body() ->
    [
        'let',
        [[beg, i64, idx], [j, i64, ['+', idx, 1]]],
        [
            while,
            ['<', j, slen],
            [
                'let',
                [[ch, i64, [zext, i64, [load, i8, ['i64->ptr', base_p], j]]]],
                ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', delim_p], ch]], 0], [break]],
                ['set!', j, ['+', j, 1]]
            ]
        ],
        ['set!', idx, j],
        [
            'let*',
            [[alen, i64, ['-', j, beg]], [ap, i64, ['+', base_p, beg]], [c0, i64, c]],
            [
                'if',
                ['and', ['==', alen, 1], ['==', ['or', c0, 32], 116]],
                [progn, ['set!', item, ['$alien:sym:true']], ['set!', have_item, 1]]
            ],
            [
                'if',
                [
                    'and',
                    ['==', have_item, 0],
                    ['==', alen, 3],
                    ['==', ['or', c0, 32], 110],
                    ['==', ['or', [zext, i64, [load, i8, ['i64->ptr', ap], 1]], 32], 105],
                    ['==', ['or', [zext, i64, [load, i8, ['i64->ptr', ap], 2]], 32], 108]
                ],
                [progn, ['set!', item, [nil]], ['set!', have_item, 1]]
            ],
            [
                'if',
                ['and', ['==', have_item, 0], ['==', alen, 1], ['==', c0, 46]],
                [progn, ['set!', item, sym_dot], ['set!', is_dot, 1], ['set!', have_item, 1]]
            ],
            [
                'if',
                ['==', have_item, 0],
                [
                    'let',
                    [[ni, i64, 0], [neg, i64, 0], [is_int, i64, 1]],
                    [
                        'if',
                        ['==', c0, 45],
                        ['if', ['<=', alen, 1], ['set!', is_int, 0], [progn, ['set!', neg, 1], ['set!', ni, 1]]]
                    ],
                    [
                        'if',
                        ['!=', is_int, 0],
                        [
                            'let',
                            [[acc, i64, 0]],
                            [
                                while,
                                ['<', ni, alen],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', ap], ni]], 48]]],
                                    ['if', ['or', ['<', d, 0], ['>', d, 9]], [progn, ['set!', is_int, 0], [break]]],
                                    ['set!', acc, ['+', ['*', acc, 10], d]],
                                    ['set!', ni, ['+', ni, 1]]
                                ]
                            ],
                            [
                                'if',
                                ['!=', is_int, 0],
                                [
                                    'if',
                                    ['<=', alen, 18],
                                    [
                                        progn,
                                        ['if', ['!=', neg, 0], ['set!', acc, ['-', 0, acc]]],
                                        ['set!', item, ['fix-word', [shl, acc, 3]]],
                                        ['set!', have_item, 1]
                                    ],
                                    [
                                        'let',
                                        [[sub, val, [call, "rt_b_substring", src, ['fix-word', [shl, beg, 3]], ['fix-word', [shl, j, 3]]]]],
                                        ['set!', item, [call, "rt_b_string_to_number", sub]],
                                        ['set!', have_item, 1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', have_item, 0],
                            ['or', ['u<=', ['-', c0, 48], 9], ['==', c0, 45], ['==', c0, 43], ['==', c0, 46]],
                            ['!=', [call, "rt_w1s_pl_is_fl", ap, alen], 0]
                        ],
                        [
                            'let',
                            [[sub, val, [call, "rt_b_substring", src, ['fix-word', [shl, beg, 3]], ['fix-word', [shl, j, 3]]]]],
                            ['set!', item, ['call-rt', "rt_b_f64", sub]],
                            ['set!', have_item, 1]
                        ]
                    ],
                    [
                        'if',
                        ['==', have_item, 0],
                        [
                            progn,
                            [
                                'if',
                                ['<=', alen, 512],
                                ['set!', item, [call, "rt_intern_buf_ptr", ap, alen]],
                                [
                                    'let',
                                    [[sub, val, [call, "rt_b_substring", src, ['fix-word', [shl, beg, 3]], ['fix-word', [shl, j, 3]]]]],
                                    ['set!', item, [call, "rt_b_string_to_symbol", sub]]
                                ]
                            ],
                            ['set!', have_item, 1]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Rebuilds the oversized `rt_w1s_parse_lisp_core` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
% local
xa_air_rt_w1s_rt_w1s_parse_lisp_core_form() ->
    append(
        [routine, "rt_w1s_parse_lisp_core", [[src, val], [as_val, i64]], '->', [val]],
        xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_1(),
        xa_air_rt_w1s_rt_w1s_parse_lisp_core_piece_2()
    ).

%% Part 1 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: call-free sbin major scanner + static-quoted driver and rt_w1s_gc_scan_obj_2gen.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_01() ->
    al_cons(xa_air_rt_w1s_gc_wrap_major_fast(
    "rt_w1s_gc_scan_major_sbin_fast",
    xa_air_rt_w1s_gc_major_sbin_generic(),
    xa_air_rt_w1s_gc_major_sbin_pair()
), [
    [
        routine,
        "rt_w1s_gc_scan_major_loop_sbin",
        [[scan_s, i64], [to_p_in, i64], [ns, i64], [nsz, i64], [os, i64], [osz, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [
                [scan, i64, scan_s],
                [to_p, i64, to_p_in],
                [tc, i64, ['tc-load', base]],
                [scan_i, i64, 0],
                [tmp, ptr, [alloca, 8]]
            ],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69648]], 0]]],
                    ['if', ['==', tab, 0], [tailcall, "rt_w1s_gc_scan_major_loop", scan, to_p, ns, nsz, os, osz]],
                    [
                        'let',
                        [[len, i64, [load, i64, ['i64->ptr', tab], 8]], [ep, ptr, ['i64->ptr', ['+', tab, 16]]]],
                        [
                            while,
                            ['and', ['<', scan_i, len], ['!=', ['and', [loadx, i64, ep, scan_i, 8, 0], 1], 0]],
                            ['set!', scan_i, ['+', scan_i, 1]]
                        ],
                        ['if', ['>=', scan_i, len], [tailcall, "rt_w1s_gc_scan_major_loop", scan, to_p, ns, nsz, os, osz]]
                    ]
                ],
                [
                    'let-mv',
                    [[tp, i64], [pause, i64]],
                    [call, "rt_w1s_gc_scan_major_sbin_fast", scan, to_p, ns, nsz, os, osz],
                    ['if', ['==', pause, 0], [ret, tp]],
                    [store, i64, tmp, 0, tp],
                    [
                        'set!',
                        scan,
                        [
                            call,
                            "rt_w1s_gc_scan_obj_2gen",
                            pause,
                            ns,
                            ['+', ns, nsz],
                            os,
                            ['+', os, osz],
                            ['ptr->i64', tmp],
                            1
                        ]
                    ],
                    ['set!', to_p, [load, i64, tmp, 0]]
                ]
            ],
            [ret, to_p]
        ]
    ],
    [
        routine,
        "rt_w1s_gc_scan_obj_2gen",
        [[p, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [to_slot, i64], [is_maj, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [
                [hdr, i64, [load, i64, ['i64->ptr', p], 0]],
                [sub, i64, ['and', hdr, 248]],
                [totb, i64, [shr, hdr, 8]]
            ],
            [
                'if',
                ['==', sub, 8],
                [
                    progn,
                    [
                        'call-void',
                        "rt_w1s_gc_scan_range_2gen",
                        ['+', p, 8],
                        ['+', p, 24],
                        ns,
                        ne,
                        os,
                        oe,
                        to_slot,
                        is_maj
                    ],
                    [ret, ['+', p, 24]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', sub, 24],
                        ['==', sub, 40],
                        ['==', sub, 64],
                        ['==', sub, 120],
                        ['==', sub, 152],
                        ['==', sub, 176],
                        ['==', sub, 200]
                    ],
                    [
                        'call-void',
                        "rt_w1s_gc_scan_range_2gen",
                        ['+', p, 8],
                        ['+', p, 16],
                        ns,
                        ne,
                        os,
                        oe,
                        to_slot,
                        is_maj
                    ],
                    [
                        'if',
                        ['==', sub, 32],
                        [
                            'call-void',
                            "rt_w1s_gc_scan_range_2gen",
                            ['+', p, 32],
                            ['+', p, totb],
                            ns,
                            ne,
                            os,
                            oe,
                            to_slot,
                            is_maj
                        ],
                        [
                            'if',
                            ['==', sub, 104],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', ['+', p, 8]], 0]]],
                                [
                                    'call-void',
                                    "rt_w1s_gc_scan_range_2gen",
                                    ['+', p, 16],
                                    ['+', p, ['+', 16, ['*', n, 8]]],
                                    ns,
                                    ne,
                                    os,
                                    oe,
                                    to_slot,
                                    is_maj
                                ]
                            ],
                            [
                                'if',
                                ['==', sub, 168],
                                [
                                    'call-void',
                                    "rt_w1s_gc_scan_range_2gen",
                                    ['+', p, 16],
                                    ['+', p, 24],
                                    ns,
                                    ne,
                                    os,
                                    oe,
                                    to_slot,
                                    is_maj
                                ],
                                [
                                    'if',
                                    ['==', sub, 232],
                                    [
                                        'call-void',
                                        "rt_w1s_gc_scan_range_2gen",
                                        ['+', p, 16],
                                        ['+', p, totb],
                                        ns,
                                        ne,
                                        os,
                                        oe,
                                        to_slot,
                                        is_maj
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, ['+', p, totb]]
        ]
    ]
]).

%% Part 2a of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted rt_w1s_gc_copy_nursery and rt_w1s_gc_scan_range_minor (>= 128 cells).
% local
xa_air_rt_w1s_gc_arena_routines_b_part_02a() ->
    [
        [
            routine,
            "rt_w1s_gc_copy_nursery",
            [[obj, i64], [tg, i64], [to_slot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[op, ptr, ['i64->ptr', obj]], [hdr, i64, [load, i64, op, 0]]],
                ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg]]],
                [
                    'let*',
                    [
                        [totb, i64, [shr, hdr, 8]],
                        [dst, i64, [load, i64, ['i64->ptr', to_slot], 0]],
                        [dp, ptr, ['i64->ptr', dst]]
                    ],
                    [store, i64, ['i64->ptr', to_slot], 0, ['+', dst, totb]],
                    [store, i64, dp, 0, hdr],
                    [
                        'if',
                        ['u>=', totb, 56],
                        [
                            'let',
                            [[off, i64, ['-', totb, 32]]],
                            [
                                while,
                                ['>', off, 8],
                                [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], op, off]],
                                [vstore, [vec, i8, 16], dp, ['+', off, 16], [vload, [vec, i8, 16], op, ['+', off, 16]]],
                                ['set!', off, ['-', off, 32]]
                            ],
                            [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                            [vstore, [vec, i8, 16], dp, 24, [vload, [vec, i8, 16], op, 24]]
                        ],
                        [
                            'if',
                            ['==', totb, 24],
                            [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                            [
                                'if',
                                ['==', totb, 32],
                                [
                                    progn,
                                    [store, i64, dp, 8, [load, i64, op, 8]],
                                    [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], op, 16]]
                                ],
                                [
                                    'if',
                                    ['==', totb, 40],
                                    [
                                        progn,
                                        [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                        [vstore, [vec, i8, 16], dp, 24, [vload, [vec, i8, 16], op, 24]]
                                    ],
                                    [
                                        'if',
                                        ['==', totb, 48],
                                        [
                                            progn,
                                            [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                            [vstore, [vec, i8, 16], dp, 24, [vload, [vec, i8, 16], op, 24]],
                                            [store, i64, dp, 40, [load, i64, op, 40]]
                                        ],
                                        ['if', ['==', totb, 16], [store, i64, dp, 8, [load, i64, op, 8]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, op, 0, ['or', dst, 1]],
                    [ret, ['or', dst, tg]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_gc_scan_range_minor",
            [[s_i, i64], [e_i, i64], [ns, i64], [nsz, i64], [to_slot, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [cur, i64, s_i],
                    [tagged_span, i64, ['and', ['+', nsz, 7], -8]],
                    [to_p, ptr, ['i64->ptr', [load, i64, ['i64->ptr', to_slot], 0]]]
                ],
                [
                    while,
                    ['u<', cur, e_i],
                    [
                        'let',
                        [[ov, i64, [load, i64, ['i64->ptr', cur], 0]]],
                        [
                            'if',
                            ['u<', ['-', ov, ns], tagged_span],
                            [
                                'let',
                                [[tg, i64, ['and', ov, 7]]],
                                [
                                    'if',
                                    ['u<', ['-', tg, 1], 6],
                                    [
                                        'let*',
                                        [[op, ptr, ['i64->ptr', ['and', ov, -8]]], [chdr, i64, [load, i64, op, 0]]],
                                        [
                                            'if',
                                            ['!=', chdr, 6152],
                                            [
                                                'if',
                                                ['!=', ['and', chdr, 1], 0],
                                                [store, i64, ['i64->ptr', cur], 0, ['or', ['-', chdr, 1], tg]],
                                                [
                                                    progn,
                                                    [store, i64, to_p, 0, chdr],
                                                    [
                                                        'let',
                                                        [[ctot, i64, [shr, chdr, 8]]],
                                                        [
                                                            'if',
                                                            ['u>=', ctot, 56],
                                                            [
                                                                'let',
                                                                [[off, i64, ['-', ctot, 32]]],
                                                                [
                                                                    while,
                                                                    ['>', off, 8],
                                                                    [vstore, [vec, i8, 16], to_p, off, [vload, [vec, i8, 16], op, off]],
                                                                    [vstore, [vec, i8, 16], to_p, ['+', off, 16], [vload, [vec, i8, 16], op, ['+', off, 16]]],
                                                                    ['set!', off, ['-', off, 32]]
                                                                ],
                                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                [vstore, [vec, i8, 16], to_p, 24, [vload, [vec, i8, 16], op, 24]]
                                                            ],
                                                            [
                                                                'if',
                                                                ['==', ctot, 24],
                                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                [
                                                                    'if',
                                                                    ['==', ctot, 32],
                                                                    [
                                                                        progn,
                                                                        [store, i64, to_p, 8, [load, i64, op, 8]],
                                                                        [vstore, [vec, i8, 16], to_p, 16, [vload, [vec, i8, 16], op, 16]]
                                                                    ],
                                                                    [
                                                                        'if',
                                                                        ['==', ctot, 40],
                                                                        [
                                                                            progn,
                                                                            [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                            [vstore, [vec, i8, 16], to_p, 24, [vload, [vec, i8, 16], op, 24]]
                                                                        ],
                                                                        [
                                                                            'if',
                                                                            ['==', ctot, 48],
                                                                            [
                                                                                progn,
                                                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                                [vstore, [vec, i8, 16], to_p, 24, [vload, [vec, i8, 16], op, 24]],
                                                                                [store, i64, to_p, 40, [load, i64, op, 40]]
                                                                            ],
                                                                            ['if', ['==', ctot, 16], [store, i64, to_p, 8, [load, i64, op, 8]]]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [store, i64, op, 0, ['or', ['ptr->i64', to_p], 1]],
                                                        [store, i64, ['i64->ptr', cur], 0, ['or', ['ptr->i64', to_p], tg]],
                                                        ['set!', to_p, ['ptr+', to_p, ctot]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [[np, i64, ['ptr->i64', to_p]]],
                                                [store, i64, to_p, 0, 6152],
                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                [store, i64, op, 0, ['or', np, 1]],
                                                [store, i64, ['i64->ptr', cur], 0, ['or', np, tg]],
                                                ['set!', to_p, ['ptr+', to_p, 24]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', cur, ['+', cur, 8]]
                ],
                [store, i64, ['i64->ptr', to_slot], 0, ['ptr->i64', to_p]]
            ]
        ]
    ].

%% Part 2b of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted leaf frame-chain and remset minor scanners (>= 128 cells).
% local
xa_air_rt_w1s_gc_arena_routines_b_part_02b() ->
    [
        [
            routine,
            "rt_w1s_gc_scan_frames_minor",
            [[start_fp, i64], [ns, i64], [nsz, i64], [to_slot, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [cur_fp, i64, start_fp],
                    [tagged_span, i64, ['and', ['+', nsz, 7], -8]],
                    [to_p, ptr, ['i64->ptr', [load, i64, ['i64->ptr', to_slot], 0]]]
                ],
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
                                [[cur, i64, ['-', cur_fp, [shl, ['+', nslots, 1], 3]]], [e_i, i64, ['-', cur_fp, 8]]],
                                [
                                    while,
                                    ['u<', cur, e_i],
                                    [
                                        'let',
                                        [[ov, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                        [
                                            'if',
                                            ['u<', ['-', ov, ns], tagged_span],
                                            [
                                                'let',
                                                [[tg, i64, ['and', ov, 7]]],
                                                [
                                                    'if',
                                                    ['u<', ['-', tg, 1], 6],
                                                    [
                                                        'let*',
                                                        [[op, ptr, ['i64->ptr', ['and', ov, -8]]], [chdr, i64, [load, i64, op, 0]]],
                                                        [
                                                            'if',
                                                            ['!=', chdr, 6152],
                                                            [
                                                                'if',
                                                                ['!=', ['and', chdr, 1], 0],
                                                                [store, i64, ['i64->ptr', cur], 0, ['or', ['-', chdr, 1], tg]],
                                                                [
                                                                    progn,
                                                                    [store, i64, to_p, 0, chdr],
                                                                    [
                                                                        'let',
                                                                        [[ctot, i64, [shr, chdr, 8]]],
                                                                        [
                                                                            'if',
                                                                            ['u>=', ctot, 56],
                                                                            [
                                                                                'let',
                                                                                [[off, i64, ['-', ctot, 32]]],
                                                                                [
                                                                                    while,
                                                                                    ['>', off, 8],
                                                                                    [vstore, [vec, i8, 16], to_p, off, [vload, [vec, i8, 16], op, off]],
                                                                                    [vstore, [vec, i8, 16], to_p, ['+', off, 16], [vload, [vec, i8, 16], op, ['+', off, 16]]],
                                                                                    ['set!', off, ['-', off, 32]]
                                                                                ],
                                                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                                [vstore, [vec, i8, 16], to_p, 24, [vload, [vec, i8, 16], op, 24]]
                                                                            ],
                                                                            [
                                                                                'if',
                                                                                ['==', ctot, 24],
                                                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                                [
                                                                                    'if',
                                                                                    ['==', ctot, 32],
                                                                                    [
                                                                                        progn,
                                                                                        [store, i64, to_p, 8, [load, i64, op, 8]],
                                                                                        [vstore, [vec, i8, 16], to_p, 16, [vload, [vec, i8, 16], op, 16]]
                                                                                    ],
                                                                                    [
                                                                                        'if',
                                                                                        ['==', ctot, 40],
                                                                                        [
                                                                                            progn,
                                                                                            [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                                            [vstore, [vec, i8, 16], to_p, 24, [vload, [vec, i8, 16], op, 24]]
                                                                                        ],
                                                                                        [
                                                                                            'if',
                                                                                            ['==', ctot, 48],
                                                                                            [
                                                                                                progn,
                                                                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                                                [vstore, [vec, i8, 16], to_p, 24, [vload, [vec, i8, 16], op, 24]],
                                                                                                [store, i64, to_p, 40, [load, i64, op, 40]]
                                                                                            ],
                                                                                            ['if', ['==', ctot, 16], [store, i64, to_p, 8, [load, i64, op, 8]]]
                                                                                        ]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        [store, i64, op, 0, ['or', ['ptr->i64', to_p], 1]],
                                                                        [store, i64, ['i64->ptr', cur], 0, ['or', ['ptr->i64', to_p], tg]],
                                                                        ['set!', to_p, ['ptr+', to_p, ctot]]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                'let',
                                                                [[np, i64, ['ptr->i64', to_p]]],
                                                                [store, i64, to_p, 0, 6152],
                                                                [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], op, 8]],
                                                                [store, i64, op, 0, ['or', np, 1]],
                                                                [store, i64, ['i64->ptr', cur], 0, ['or', np, tg]],
                                                                ['set!', to_p, ['ptr+', to_p, 24]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', cur, ['+', cur, 8]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', cur_fp, [load, i64, ['i64->ptr', cur_fp], 0]]
                ],
                [store, i64, ['i64->ptr', to_slot], 0, ['ptr->i64', to_p]]
            ]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 4 leaf minor-GC root/remset/copy scanners.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_02() ->
    (xa_air_rt_w1s_gc_arena_routines_b_part_02a() ++ (xa_air_rt_w1s_gc_arena_routines_b_part_02b() ++ [xa_air_rt_w1s_gc_scan_remset_minor_form()])).

%% Part 3 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_w1s_gc_scan_minor_loop` factored via xa-air-rt-w1s-rt-w1s-gc-scan-minor-loop-form.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_03() ->
    [xa_air_rt_w1s_rt_w1s_gc_scan_minor_loop_form()].

%% Part 4 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_04() ->
    [
        [
            routine,
            "rt_w1s_gc_scan_obj_minor",
            [[p, i64], [ns, i64], [nsz, i64], [to_slot, i64]],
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
                        'let*',
                        [[ov0, i64, [load, i64, pp, 8]], [tg0, i64, ['and', ov0, 7]]],
                        [
                            'if',
                            ['and', ['!=', tg0, 0], ['!=', ov0, 7]],
                            [
                                'let',
                                [[obj0, i64, ['-', ov0, tg0]]],
                                [
                                    'if',
                                    ['u<', ['-', obj0, ns], nsz],
                                    [store, i64, pp, 8, [call, "rt_w1s_gc_copy_nursery", obj0, tg0, to_slot]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[ov1, i64, [load, i64, pp, 16]], [tg1, i64, ['and', ov1, 7]]],
                            [
                                'if',
                                ['and', ['!=', tg1, 0], ['!=', ov1, 7]],
                                [
                                    'let',
                                    [[obj1, i64, ['-', ov1, tg1]]],
                                    [
                                        'if',
                                        ['u<', ['-', obj1, ns], nsz],
                                        [store, i64, pp, 16, [call, "rt_w1s_gc_copy_nursery", obj1, tg1, to_slot]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['+', p, 24]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['==', sub, 24],
                            ['==', sub, 40],
                            ['==', sub, 64],
                            ['==', sub, 120],
                            ['==', sub, 152],
                            ['==', sub, 176],
                            ['==', sub, 200]
                        ],
                        [
                            'let*',
                            [[ov, i64, [load, i64, pp, 8]], [tg, i64, ['and', ov, 7]]],
                            [
                                'if',
                                ['and', ['!=', tg, 0], ['!=', ov, 7]],
                                [
                                    'let',
                                    [[obj, i64, ['-', ov, tg]]],
                                    [
                                        'if',
                                        ['u<', ['-', obj, ns], nsz],
                                        [store, i64, pp, 8, [call, "rt_w1s_gc_copy_nursery", obj, tg, to_slot]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 32],
                            ['call-void', "rt_w1s_gc_scan_range_minor", ['+', p, 32], ['+', p, totb], ns, nsz, to_slot],
                            [
                                'if',
                                ['==', sub, 104],
                                [
                                    'let',
                                    [[n, i64, [load, i64, pp, 8]]],
                                    [
                                        'call-void',
                                        "rt_w1s_gc_scan_range_minor",
                                        ['+', p, 16],
                                        ['+', p, ['+', 16, ['*', n, 8]]],
                                        ns,
                                        nsz,
                                        to_slot
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', sub, 168],
                                    [
                                        'let*',
                                        [[ov, i64, [load, i64, pp, 16]], [tg, i64, ['and', ov, 7]]],
                                        [
                                            'if',
                                            ['and', ['!=', tg, 0], ['!=', ov, 7]],
                                            [
                                                'let',
                                                [[obj, i64, ['-', ov, tg]]],
                                                [
                                                    'if',
                                                    ['u<', ['-', obj, ns], nsz],
                                                    [store, i64, pp, 16, [call, "rt_w1s_gc_copy_nursery", obj, tg, to_slot]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', sub, 232],
                                        ['call-void', "rt_w1s_gc_scan_range_minor", ['+', p, 16], ['+', p, totb], ns, nsz, to_slot]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [ret, ['+', p, totb]]
            ]
        ]
    ].

%% Part 5 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_05() ->
    [
        [
            routine,
            "rt_w1s_gc_scan_all_roots_minor",
            [[tc, i64], [ns, i64], [nsz, i64], [to_slot, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w1s_gc_scan_frames_minor", ['fp-get'], ns, nsz, to_slot],
            [
                'let',
                [[seg, i64, ['tc-load', 'ffi-saved-fp']]],
                [
                    while,
                    ['and', ['!=', seg, 0], ['==', ['and', seg, 7], 0]],
                    ['call-void', "rt_w1s_gc_scan_frames_minor", [load, i64, ['i64->ptr', seg], 8], ns, nsz, to_slot],
                    ['set!', seg, [load, i64, ['i64->ptr', seg], 0]]
                ]
            ],
            ['call-void', "rt_w1s_gc_scan_range_minor", ['+', tc, 232], ['+', tc, 264], ns, nsz, to_slot],
            ['call-void', "rt_w1s_gc_scan_range_minor", ['+', tc, 65480], ['+', tc, 65488], ns, nsz, to_slot],
            ['call-void', "rt_w1s_gc_scan_range_minor", ['+', tc, 69744], ['+', tc, 69800], ns, nsz, to_slot],
            [
                'let',
                [
                    [jrs, i64, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
                    [jre, i64, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]],
                    [jrs2, i64, [load, i64, ['i64->ptr', ['+', tc, 480]], 0]],
                    [jre2, i64, [load, i64, ['i64->ptr', ['+', tc, 488]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', jrs, 0], ['u<', jrs, jre]],
                    ['call-void', "rt_w1s_gc_scan_range_minor", jrs, jre, ns, nsz, to_slot]
                ],
                [
                    'if',
                    ['and', ['!=', jrs2, 0], ['u<', jrs2, jre2]],
                    ['call-void', "rt_w1s_gc_scan_range_minor", jrs2, jre2, ns, nsz, to_slot]
                ],
                [
                    'let',
                    [[jnode, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                    [
                        while,
                        ['!=', jnode, 0],
                        [
                            'let',
                            [
                                [cs, i64, [load, i64, ['i64->ptr', ['+', jnode, 33554408]], 0]],
                                [ce, i64, [load, i64, ['i64->ptr', ['+', jnode, 33554416]], 0]]
                            ],
                            [
                                'if',
                                ['and', ['u<', cs, ce], ['!=', cs, jrs], ['!=', cs, jrs2]],
                                ['call-void', "rt_w1s_gc_scan_range_minor", cs, ce, ns, nsz, to_slot]
                            ]
                        ],
                        ['set!', jnode, [load, i64, ['i64->ptr', ['+', jnode, 33554424]], 0]]
                    ]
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
                        "rt_w1s_gc_scan_range_minor",
                        ['+', tc, 512],
                        ['+', tc, ['+', 512, ['*', eargc, 8]]],
                        ns,
                        nsz,
                        to_slot
                    ]
                ]
            ],
            [
                'if',
                ['==', ['tc-load', 'non-main'], 0],
                [
                    progn,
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
                            ['call-void', "rt_w1s_gc_scan_range_minor", sr_s, sr_e, ns, nsz, to_slot]
                        ],
                        [
                            'if',
                            ['u<', mg_s, mg_e],
                            ['call-void', "rt_w1s_gc_scan_range_minor", mg_s, mg_e, ns, nsz, to_slot]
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
                                ['call-void', "rt_w1s_gc_scan_range_minor", cg_s, cg_e, ns, nsz, to_slot]
                            ]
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
                                    [[hslot, i64, ['+', ['+', tc, 72704], [shl, hi, 4]]]],
                                    ['call-void', "rt_w1s_gc_scan_range_minor", hslot, ['+', hslot, 8], ns, nsz, to_slot]
                                ]
                            ],
                            ['set!', hi, ['+', hi, 1]]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[rcnt, i64, ['tc-load', 'remset-count']], [rbuf, i64, ['tc-load', 'remset-buf']], [ri, i64, 0]],
                [
                    'if',
                    ['and', ['!=', rbuf, 0], ['>', rcnt, 0]],
                    [
                        while,
                        ['<', ri, rcnt],
                        ['set!', ri, [call, "rt_w1s_gc_scan_remset_minor", rbuf, ri, rcnt, ns, nsz, to_slot]],
                        [
                            'if',
                            ['<', ri, rcnt],
                            [
                                'let',
                                [[wob, i64, ['-', [loadx, i64, ['i64->ptr', rbuf], ri, 8, 0], 1]]],
                                [
                                    'if',
                                    ['==', ['and', [load, i64, ['i64->ptr', wob], 0], 1], 0],
                                    [
                                        'let',
                                        [['_wnx', i64, [call, "rt_w1s_gc_scan_obj_minor", wob, ns, nsz, to_slot]]],
                                        ['set!', '_wnx', 0]
                                    ]
                                ],
                                ['set!', ri, ['+', ri, 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 6 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_06() ->
    [
        [
            routine,
            "rt_w1s_gc_sweep_syms_2gen",
            [[tc, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [is_maj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', 'weak-sym-head'], 0],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                        ['==', ['and', ['tc-load', 'weak-sym-dirty'], [select, ['!=', is_maj, 0], 3, 1]], 0]
                    ],
                    [ret]
                ]
            ],
            [tailcall, "rt_w1s_gc_sweep_syms_slow", tc, ns, ne, os, oe, is_maj]
        ],
        [
            routine,
            "rt_w1s_gc_sweep_syms_slow",
            [[tc, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [is_maj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [prev_addr, i64, ['+', tc, 104]],
                    [cur, i64, ['tc-load', 'weak-sym-head']],
                    [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                    [osz, i64, ['if', ['and', ['!=', is_maj, 0], ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]]
                ],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', ['+', cur, 24]], 0]]],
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
                                        [[moved, i64, ['-', hdr, 1]]],
                                        [store, i64, ['i64->ptr', prev_addr], 0, moved],
                                        [store, i64, ['i64->ptr', ['+', moved, 24]], 0, nxt],
                                        ['set!', prev_addr, ['+', moved, 24]]
                                    ],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', prev_addr], 0, nxt],
                                        [
                                            'let',
                                            [[wsp, ptr, ['i64->ptr', ['sym-addr', "rt_weak_swept"]]]],
                                            [store, i64, wsp, 0, ['+', [load, i64, wsp, 0], 1]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', prev_addr, ['+', cur, 24]]
                        ],
                        ['set!', cur, nxt]
                    ]
                ],
                [
                    'if',
                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                    [
                        'let',
                        [[dirty, i64, ['tc-load', 'weak-sym-dirty']]],
                        [
                            'if',
                            ['or', ['!=', ['and', dirty, 1], 0], ['and', ['!=', is_maj, 0], ['!=', ['and', dirty, 2], 0]]],
                            [
                                'let*',
                                [
                                    [bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]],
                                    [bend, i64, ['if', ['!=', is_maj, 0], ['+', bkts, 131072], bkts]],
                                    [bp, i64, bkts],
                                    [any_surv, i64, [call, "rt_w2p_sym_sweep_table", ns, nsz, os, osz, is_maj]]
                                ],
                                [
                                    while,
                                    ['u<', bp, bend],
                                    [
                                        'let',
                                        [[scur, i64, [load, i64, ['i64->ptr', bp], 0]]],
                                        [
                                            'if',
                                            ['!=', scur, 0],
                                            [
                                                'let',
                                                [[pa, i64, bp]],
                                                [
                                                    while,
                                                    ['!=', scur, 0],
                                                    [
                                                        'let',
                                                        [[snxt, i64, [load, i64, ['i64->ptr', ['+', scur, 24]], 0]]],
                                                        [
                                                            'if',
                                                            ['or', ['u<', ['-', scur, ns], nsz], ['u<', ['-', scur, os], osz]],
                                                            [
                                                                'let',
                                                                [[hdr, i64, [load, i64, ['i64->ptr', scur], 0]]],
                                                                [
                                                                    'if',
                                                                    ['!=', ['and', hdr, 1], 0],
                                                                    [
                                                                        'let',
                                                                        [[moved, i64, ['-', hdr, 1]]],
                                                                        [store, i64, ['i64->ptr', pa], 0, moved],
                                                                        [store, i64, ['i64->ptr', ['+', moved, 24]], 0, snxt],
                                                                        ['set!', pa, ['+', moved, 24]],
                                                                        ['set!', any_surv, 1]
                                                                    ],
                                                                    [
                                                                        progn,
                                                                        [store, i64, ['i64->ptr', pa], 0, snxt],
                                                                        [
                                                                            'let',
                                                                            [[wsp, ptr, ['i64->ptr', ['sym-addr', "rt_weak_swept"]]]],
                                                                            [store, i64, wsp, 0, ['+', [load, i64, wsp, 0], 1]]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['set!', pa, ['+', scur, 24]]
                                                        ],
                                                        ['set!', scur, snxt]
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
            [tailcall, "rt_w1s_gc_scan_obj_2gen", p, from_s, from_e, 0, 0, to_ptr_slot, 0]
        ]
    ].

%% Part 7 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_07() ->
    [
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
                                ['call-void', "rt_w1s_gc_scan_range_2gen", s_beg, s_end, ns, ne, os, oe, to_slot, is_maj]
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
                                        ['call-void', "rt_w1s_gc_scan_range_2gen", s_beg, s_end, ns, ne, os, oe, to_slot, is_maj]
                                    ]
                                ]
                            ],
                            ['set!', sfp, [load, i64, ['i64->ptr', sfp], 0]]
                        ]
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
                [
                    [jrs, i64, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
                    [jre, i64, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]],
                    [jrs2, i64, [load, i64, ['i64->ptr', ['+', tc, 480]], 0]],
                    [jre2, i64, [load, i64, ['i64->ptr', ['+', tc, 488]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', jrs, 0], ['u<', jrs, jre]],
                    ['call-void', "rt_w1s_gc_scan_range_2gen", jrs, jre, ns, ne, os, oe, to_slot, is_maj]
                ],
                [
                    'if',
                    ['and', ['!=', jrs2, 0], ['u<', jrs2, jre2]],
                    ['call-void', "rt_w1s_gc_scan_range_2gen", jrs2, jre2, ns, ne, os, oe, to_slot, is_maj]
                ],
                [
                    'let',
                    [[jnode, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                    [
                        while,
                        ['!=', jnode, 0],
                        [
                            'let',
                            [
                                [cs, i64, [load, i64, ['i64->ptr', ['+', jnode, 33554408]], 0]],
                                [ce, i64, [load, i64, ['i64->ptr', ['+', jnode, 33554416]], 0]]
                            ],
                            [
                                'if',
                                ['and', ['u<', cs, ce], ['!=', cs, jrs], ['!=', cs, jrs2]],
                                ['call-void', "rt_w1s_gc_scan_range_2gen", cs, ce, ns, ne, os, oe, to_slot, is_maj]
                            ]
                        ],
                        ['set!', jnode, [load, i64, ['i64->ptr', ['+', jnode, 33554424]], 0]]
                    ]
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
                        "rt_w1s_gc_scan_range_2gen",
                        ['+', tc, 512],
                        ['+', tc, ['+', 512, ['*', eargc, 8]]],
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
                'if',
                ['==', ['tc-load', 'non-main'], 0],
                [
                    progn,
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
                                [[slot_addr, i64, [loadx, i64, ['i64->ptr', rbuf], ri, 8, 0]]],
                                [
                                    'if',
                                    ['!=', ['and', slot_addr, 1], 0],
                                    [
                                        'let',
                                        [[wob, i64, ['-', slot_addr, 1]]],
                                        [
                                            'if',
                                            ['and', ['==', is_maj, 0], ['==', ['and', [load, i64, ['i64->ptr', wob], 0], 1], 0]],
                                            [
                                                'let',
                                                [['_wnx', i64, [call, "rt_w1s_gc_scan_obj_2gen", wob, ns, ne, os, oe, to_slot, is_maj]]],
                                                ['set!', '_wnx', 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[ov, i64, [load, i64, ['i64->ptr', slot_addr], 0]]],
                                        [
                                            'if',
                                            ['and', ['!=', ['and', ov, 7], 0], ['!=', ov, 7]],
                                            [
                                                'let',
                                                [[nv, i64, [call, "rt_w1s_gc_copy_2gen", ov, ns, ne, os, oe, to_slot, is_maj]]],
                                                ['if', ['!=', nv, ov], [store, i64, ['i64->ptr', slot_addr], 0, nv]]
                                            ]
                                        ]
                                    ]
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
                                    [[hslot, i64, ['+', ['+', tc, 72704], [shl, hi, 4]]]],
                                    ['call-void', "rt_w1s_gc_scan_range_2gen", hslot, ['+', hslot, 8], ns, ne, os, oe, to_slot, is_maj]
                                ]
                            ],
                            ['set!', hi, ['+', hi, 1]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 8 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_gc_run` factored via xa-air-rt-w1s-rt-gc-run-form.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_08() ->
    [xa_air_rt_w1s_rt_gc_run_form()].

%% Part 9 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_09() ->
    [
        [
            routine,
            "rt_w1s_req_room",
            [[req, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', req, 0], [ret, 0]],
            [
                'let',
                [[r4, i64, [shl, req, 2]]],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 320]], 0], 2],
                    [
                        'let',
                        [[cap, i64, ['+', req, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 336]], 0]]]],
                        [ret, ['if', ['u<', cap, r4], cap, r4]]
                    ]
                ],
                [ret, r4]
            ]
        ],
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
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [req_eff, i64, ['if', ['and', ['>', mcap, 0], ['u>', ['+', live_o, req], mcap]], 0, req]],
                    [nsz, i64, ['tc-load', 'nursery-size']],
                    [yz, i64, ['if', ['u>', young, nsz], young, nsz]],
                    [live_k, i64, ['if', ['==', ['tc-load', sandbox], 2], live_o, [shl, live_o, 1]]],
                    [k0, i64, ['+', ['+', live_k, [call, "rt_w1s_req_room", req_eff]], 4096]],
                    [semi, i64, ['tc-load', 'semi-size']],
                    [k1, i64, ['+', ['if', ['u>', semi, k0], semi, k0], yz]],
                    [
                        keep0,
                        i64,
                        ['if', ['==', ['arch-id'], 1], ['and', ['+', k1, 16383], -16384], ['and', ['+', k1, 4095], -4096]]
                    ],
                    [min_raw, i64, ['+', live_o, req_eff]],
                    [
                        min_k,
                        i64,
                        [
                            'if',
                            ['==', ['arch-id'], 1],
                            ['and', ['+', min_raw, 16383], -16384],
                            ['and', ['+', min_raw, 4095], -4096]
                        ]
                    ],
                    [
                        cap_raw,
                        i64,
                        ['if', ['u>', 4294967296, ['+', yz, 16384]], ['-', 4294967296, ['+', yz, 16384]], 4294967296]
                    ],
                    [cap0, i64, ['if', ['==', ['arch-id'], 1], ['and', cap_raw, -16384], ['and', cap_raw, -4096]]],
                    [cap1, i64, ['if', ['and', ['>', mcap, 0], ['u<', mcap, cap0]], mcap, cap0]],
                    [cap, i64, ['if', ['u>', min_k, cap1], min_k, cap1]],
                    [keep1, i64, ['if', ['u<', keep0, cap], keep0, cap]],
                    [keep, i64, ['if', ['u<', keep1, min_k], min_k, keep1]]
                ],
                [ret, ['if', ['u<', keep, new_sz], keep, new_sz]]
            ]
        ],
        [
            routine,
            "rt_w1s_old_trim",
            [[new_old, i64], [new_sz, i64], [live_o, i64], [req, i64], [young, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[keep, i64, [call, "rt_w1s_old_keep", new_sz, live_o, req, young]]],
                [
                    'if',
                    ['u<', keep, new_sz],
                    [
                        progn,
                        ['sys-void', munmap, ['+', new_old, keep], ['-', new_sz, keep]],
                        ['tc-store', 'old-end', ['+', new_old, keep]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_ring_ok",
            [[ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['==', ns, 0], ['!=', ['tc-load', 'non-main'], 0]], [ret, 0]],
            [
                'let',
                [[rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]]],
                [ret, ['if', ['and', ['!=', rb, 0], ['==', rb, ns]], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1s_pfree_large_alloc",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[nsz, i64, ['tc-load', 'nursery-size']]],
                [
                    'if',
                    [
                        'or',
                        ['u<', sz, 65536],
                        ['u<', nsz, 4194304],
                        ['u>', sz, [shl, nsz, 1]],
                        ['!=', ['tc-load', sandbox], 0],
                        ['!=', ['tc-load', 'arena-depth'], 0],
                        ['!=', ['tc-load', 'gc-major-cnt'], 0],
                        ['!=', ['tc-load', 'old-alt-start'], 0],
                        ['==', [call, "rt_w1s_ring_ok", ['tc-load', 'nursery-start']], 0]
                    ],
                    [tailcall, "rt_alloc", sz]
                ],
                [
                    'if',
                    ['==', ['tc-load', 'old-start'], 0],
                    [
                        'let',
                        [[isz, i64, ['if', ['u<=', nsz, 12582912], ['+', [shl, nsz, 2], nsz], 67108864]]],
                        ['if', ['==', [call, "rt_w1s_old_try_init", isz], 0], [tailcall, "rt_alloc", sz]]
                    ]
                ],
                [
                    'let*',
                    [
                        [ob, i64, ['tc-load', 'old-bump']],
                        [next, i64, ['+', ob, sz]],
                        [budget, i64, ['if', ['u<=', nsz, 12582912], [shl, nsz, 2], 50331648]]
                    ],
                    [
                        'if',
                        ['or', ['u>', ['-', next, ['tc-load', 'old-start']], budget], ['u>', next, ['tc-load', 'old-end']]],
                        [tailcall, "rt_alloc", sz]
                    ],
                    ['tc-store', 'old-bump', next],
                    ['tc-store', 'gc-bytes-alloc', ['+', ['tc-load', 'gc-bytes-alloc'], sz]],
                    [ret, ob]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_ring_leave",
            [[os, i64], [oe, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [rs, i64, ['tc-load', 'old-alt-start']],
                    [sb, i64, ['and', rs, -2]],
                    [rr, i64, ['-', ['tc-load', 'old-alt-end'], sb]]
                ],
                ['if', ['==', ['and', rs, 1], 0], [ret]],
                ['tc-store', 'old-alt-start', 0],
                ['tc-store', 'old-alt-end', 0],
                ['sys-void', munmap, sb, rr],
                [
                    'if',
                    ['!=', os, 0],
                    [
                        'let',
                        [
                            [
                                te,
                                i64,
                                [
                                    '+',
                                    os,
                                    [
                                        'if',
                                        ['==', ['arch-id'], 1],
                                        ['and', ['+', ['-', oe, os], 16383], -16384],
                                        ['and', ['+', ['-', oe, os], 4095], -4096]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['u<', te, ['+', os, rr]], ['sys-void', munmap, te, ['-', ['+', os, rr], te]]]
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
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [new_sz, i64, ['if', ['u<', cur_sz, 65536], 65536, cur_sz]]
                ],
                ['if', ['and', ['>', mcap, 0], ['u>', need, mcap]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                [
                    while,
                    ['u<', new_sz, need],
                    ['if', ['u>=', new_sz, 2147483648], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                    ['set!', new_sz, [shl, new_sz, 1]]
                ],
                ['if', ['and', ['>', mcap, 0], ['u>', new_sz, mcap]], ['set!', new_sz, mcap]],
                [
                    'if',
                    ['!=', ['and', ['tc-load', 'old-alt-start'], 1], 0],
                    ['call-void', "rt_w1s_ring_leave", ['tc-load', 'old-start'], ['tc-load', 'old-end']]
                ],
                [
                    'let',
                    [
                        [alt_s, i64, ['tc-load', 'old-alt-start']],
                        [alt_e, i64, ['tc-load', 'old-alt-end']],
                        [os, i64, ['tc-load', 'old-start']]
                    ],
                    [
                        'if',
                        ['and', ['!=', alt_s, 0], ['u>', alt_e, alt_s], ['!=', alt_s, os]],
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
                            ['hl-set', ['+', m, new_sz]],
                            [
                                'if',
                                ['==', ['tc-load', sandbox], 2],
                                [
                                    'let',
                                    [[tc, i64, ['tc-load', base]]],
                                    [store, i64, ['i64->ptr', ['+', tc, 368]], 0, ['+', m, new_sz]],
                                    [store, i64, ['i64->ptr', ['+', tc, 408]], 0, m],
                                    [store, i64, ['i64->ptr', ['+', tc, 416]], 0, m]
                                ]
                            ]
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

%% Part 10 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_10() ->
    [
        [
            routine,
            "rt_w1s_perm_alloc",
            [[nbytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', nbytes, 536870912], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
            [
                'let',
                [
                    [sz, i64, ['if', ['<=', nbytes, 0], 8, ['and', ['+', nbytes, 7], -8]]],
                    [lp, ptr, ['i64->ptr', ['sym-addr', "rt_perm_lock"]]],
                    [lkp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [break]]],
                    ['spin-hint']
                ],
                [store, i64, lkp, 0, ['or', [load, i64, lkp, 0], 1]],
                [
                    'let*',
                    [
                        [pp_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_ptr"]]],
                        [pe_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_end"]]],
                        [p, i64, [load, i64, pp_addr, 0]],
                        [pend, i64, [load, i64, pe_addr, 0]]
                    ],
                    [
                        'if',
                        ['u>', ['+', p, sz], pend],
                        [
                            'let*',
                            [
                                [need, i64, ['+', sz, 16]],
                                [chunk, i64, ['if', ['u<', need, 8388608], 8388608, ['and', ['+', need, 4095], -4096]]],
                                [m, i64, [sys, mmap, 0, chunk, 3, 34, -1, 0]]
                            ],
                            [
                                'if',
                                ['or', ['<=', m, 0], ['u>', m, -4096]],
                                [
                                    progn,
                                    [store, i64, lkp, 0, ['and', [load, i64, lkp, 0], -2]],
                                    ['store-rel', i64, lp, 0, 0],
                                    ['call-void', "rt_gc_oom"],
                                    [ret, 0]
                                ]
                            ],
                            [
                                impl,
                                [static, ['set!', p, m], ['set!', pend, ['+', m, chunk]], [store, i64, pe_addr, 0, pend]],
                                [
                                    portable,
                                    [
                                        'let',
                                        [[hp_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_chunk_head"]]]],
                                        [store, i64, ['i64->ptr', m], 0, [load, i64, hp_addr, 0]],
                                        [store, i64, ['i64->ptr', m], 8, chunk],
                                        [store, i64, hp_addr, 0, m]
                                    ],
                                    ['set!', p, ['+', m, 16]],
                                    ['set!', pend, ['+', m, chunk]],
                                    [store, i64, pe_addr, 0, pend]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, pp_addr, 0, ['+', p, sz]],
                    [store, i64, lkp, 0, ['and', [load, i64, lkp, 0], -2]],
                    ['store-rel', i64, lp, 0, 0],
                    [ret, p]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_perm_alloc_grow_try_nolock",
            [[nbytes, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            ['if', ['u>', nbytes, 536870912], [ret, 0, 1]],
            [
                'let*',
                [
                    [sz, i64, ['if', ['<=', nbytes, 0], 8, ['and', ['+', nbytes, 7], -8]]],
                    [need, i64, ['+', sz, 16]],
                    [chunk, i64, ['if', ['u<', need, 8388608], 8388608, ['and', ['+', need, 4095], -4096]]],
                    [m, i64, [sys, mmap, 0, chunk, 3, 34, -1, 0]]
                ],
                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0, 2]],
                [
                    impl,
                    [
                        static,
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_perm_end"]], 0, ['+', m, chunk]],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_perm_ptr"]], 0, ['+', m, sz]],
                        [ret, m, 0]
                    ],
                    [
                        portable,
                        [
                            'let',
                            [[hp_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_chunk_head"]]]],
                            [store, i64, ['i64->ptr', m], 0, [load, i64, hp_addr, 0]],
                            [store, i64, ['i64->ptr', m], 8, chunk],
                            [store, i64, hp_addr, 0, m]
                        ],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_perm_end"]], 0, ['+', m, chunk]],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_perm_ptr"]], 0, ['+', ['+', m, 16], sz]],
                        [ret, ['+', m, 16], 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_perm_alloc_grow_nolock",
            [[nbytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[p, i64], [err, i64]],
                [call, "rt_w1s_perm_alloc_grow_try_nolock", nbytes],
                ['if', ['==', err, 0], [ret, p]],
                [
                    'let',
                    [[lkp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]],
                    [store, i64, lkp, 0, ['and', [load, i64, lkp, 0], -2]],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_perm_lock"]], 0, 0],
                    ['if', ['==', err, 1], ['call-void', "rt_prim_oob"], ['call-void', "rt_gc_oom"]],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Part 11 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_11() ->
    [
        [
            routine,
            "rt_w1s_freeze_xf_leaf",
            [[v, i64], [obj, i64], [hdr, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [sz, i64, [shr, hdr, 8]],
                    [saved, i64, ['+', obj, sz]],
                    [existing, i64, [load, i64, ['i64->ptr', saved], 0]]
                ],
                ['if', ['!=', existing, 0], [ret, existing, 0]],
                [
                    'let-mv',
                    [[dst, i64], [err, i64]],
                    [call, "rt_w1s_perm_alloc_grow_try_nolock", sz],
                    ['if', ['!=', err, 0], [ret, v, err]],
                    [memcpy, ['i64->ptr', dst], ['i64->ptr', obj], sz],
                    [store, i64, ['i64->ptr', dst], 0, ['and', hdr, -5]],
                    [
                        'let',
                        [[out, i64, ['or', dst, ['and', v, 7]]]],
                        [store, i64, ['i64->ptr', saved], 0, out],
                        [ret, out, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_freeze_copy_nolock",
            [[v, i64], [ns, i64], [nsz, i64], [os, i64], [osz, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', v, 7]]],
                ['if', ['u>=', ['-', tg, 1], 6], [ret, v, 0]],
                [
                    'let',
                    [[obj, i64, ['-', v, tg]]],
                    [
                        'if',
                        ['not', ['or', ['u<', ['-', obj, ns], nsz], ['u<', ['-', obj, os], osz]]],
                        [
                            progn,
                            [
                                'if',
                                ['or', ['==', tg, 2], ['==', tg, 5]],
                                [
                                    'let',
                                    [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                                    ['if', ['!=', ['and', hdr, 4], 0], [tailcall, "rt_w1s_freeze_xf_leaf", v, obj, hdr]],
                                    ['if', ['==', ['and', hdr, 248], 144], [xadd, i64, ['i64->ptr', ['-', obj, 16]], 8, 1]]
                                ]
                            ],
                            [ret, v, 0]
                        ]
                    ],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                        ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg], 0]],
                        [
                            'let*',
                            [
                                [sub, i64, ['and', hdr, 248]],
                                [totb, i64, [shr, hdr, 8]],
                                [sz, i64, ['if', ['<=', totb, 0], 8, ['and', ['+', totb, 7], -8]]],
                                [pp_i, i64, ['sym-addr', "rt_perm_ptr"]],
                                [pe_i, i64, ['sym-addr', "rt_perm_end"]],
                                [p0, i64, [load, i64, ['i64->ptr', pp_i], 0]],
                                [pend, i64, [load, i64, ['i64->ptr', pe_i], 0]],
                                [dst, i64, 0]
                            ],
                            ['if', ['==', sub, 96], [ret, v, 1]],
                            [
                                'if',
                                ['u<=', sz, ['-', pend, p0]],
                                [progn, [store, i64, ['i64->ptr', pp_i], 0, ['+', p0, sz]], ['set!', dst, p0]],
                                [
                                    'let-mv',
                                    [[gdst, i64], [gerr, i64]],
                                    [call, "rt_w1s_perm_alloc_grow_try_nolock", sz],
                                    ['if', ['!=', gerr, 0], [ret, v, gerr]],
                                    ['set!', dst, gdst]
                                ]
                            ],
                            [
                                'let',
                                [[dp, ptr, ['i64->ptr', dst]], [op, ptr, ['i64->ptr', obj]]],
                                [store, i64, dp, 0, hdr],
                                [
                                    'if',
                                    ['==', totb, 24],
                                    [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                    [
                                        'if',
                                        ['==', totb, 16],
                                        [store, i64, dp, 8, [load, i64, op, 8]],
                                        [
                                            'if',
                                            ['==', totb, 32],
                                            [
                                                progn,
                                                [store, i64, dp, 8, [load, i64, op, 8]],
                                                [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], op, 16]]
                                            ],
                                            [
                                                'if',
                                                ['==', totb, 40],
                                                [
                                                    progn,
                                                    [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                                    [vstore, [vec, i8, 16], dp, 24, [vload, [vec, i8, 16], op, 24]]
                                                ],
                                                [
                                                    'if',
                                                    ['==', totb, 48],
                                                    [
                                                        progn,
                                                        [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                                        [vstore, [vec, i8, 16], dp, 24, [vload, [vec, i8, 16], op, 24]],
                                                        [store, i64, dp, 40, [load, i64, op, 40]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['u>=', totb, 56],
                                                        [
                                                            'let',
                                                            [[off, i64, ['-', totb, 16]]],
                                                            [
                                                                while,
                                                                ['>=', off, 8],
                                                                [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], op, off]],
                                                                ['set!', off, ['-', off, 16]]
                                                            ],
                                                            [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [store, i64, op, 0, ['or', dst, 1]]
                            ],
                            ['if', ['!=', ['and', [shr, 577282362, [shr, sub, 3]], 1], 0], [ret, ['or', dst, tg], dst]],
                            [ret, ['or', dst, tg], 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_freeze_wl_grow",
            [[wl_ptr, i64], [wl_cap, i64], [wl_len, i64], [wl_is_mmap, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            ['if', ['u>=', wl_cap, 67108864], [ret, 0, 0]],
            [
                'let*',
                [
                    [ncap, i64, ['if', ['==', wl_is_mmap, 0], 1024, [shl, wl_cap, 1]]],
                    [nbytes, i64, [shl, ncap, 3]],
                    [m, i64, [sys, mmap, 0, nbytes, 3, 34, -1, 0]]
                ],
                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0, 0]],
                [memcpy, ['i64->ptr', m], ['i64->ptr', wl_ptr], [shl, wl_len, 3]],
                ['if', ['!=', wl_is_mmap, 0], ['sys-void', munmap, wl_ptr, [shl, wl_cap, 3]]],
                [ret, m, ncap]
            ]
        ]
    ].

%% Part 12 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_12() ->
    [
        [
            routine,
            "rt_w1s_freeze_val_nolock",
            [[v, i64], [depth, i64], [ns, i64], [nsz, i64], [os, i64], [osz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[root_v, i64], [root_st, i64]],
                [call, "rt_w1s_freeze_copy_nolock", v, ns, nsz, os, osz],
                ['if', ['==', root_st, 0], [ret, root_v]],
                [
                    'if',
                    ['u<=', root_st, 2],
                    [
                        'let',
                        [[lkp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]],
                        [store, i64, lkp, 0, ['and', [load, i64, lkp, 0], -2]],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_perm_lock"]], 0, 0],
                        ['if', ['==', root_st, 1], ['call-void', "rt_prim_oob"], ['call-void', "rt_gc_oom"]],
                        [ret, v]
                    ]
                ],
                [
                    'let',
                    [
                        [wl_ptr, i64, ['ptr->i64', [alloca, 1024]]],
                        [wl_cap, i64, 128],
                        [wl_len, i64, 0],
                        [wl_mmap, i64, 0],
                        [cur, i64, root_st],
                        [err, i64, 0]
                    ],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let*',
                            [
                                [hdr, i64, [load, i64, ['i64->ptr', cur], 0]],
                                [sub, i64, ['and', hdr, 248]],
                                [totb, i64, [shr, hdr, 8]],
                                [sb, i64, 0],
                                [se, i64, 0]
                            ],
                            [
                                'if',
                                ['==', sub, 8],
                                [progn, ['set!', sb, ['+', cur, 8]], ['set!', se, ['+', cur, 24]]],
                                [
                                    'if',
                                    ['==', sub, 232],
                                    [progn, ['set!', sb, ['+', cur, 16]], ['set!', se, ['+', cur, totb]]],
                                    [
                                        'if',
                                        ['==', sub, 104],
                                        [
                                            'let',
                                            [[n, i64, [load, i64, ['i64->ptr', cur], 8]]],
                                            ['set!', sb, ['+', cur, 16]],
                                            ['set!', se, ['+', ['+', cur, 16], [shl, n, 3]]]
                                        ],
                                        [
                                            'if',
                                            ['==', sub, 32],
                                            [progn, ['set!', sb, ['+', cur, 32]], ['set!', se, ['+', cur, totb]]],
                                            [
                                                'if',
                                                ['==', sub, 168],
                                                [progn, ['set!', sb, ['+', cur, 16]], ['set!', se, ['+', cur, 24]]],
                                                [
                                                    'if',
                                                    ['!=', ['and', [shr, 38306088, [shr, sub, 3]], 1], 0],
                                                    [progn, ['set!', sb, ['+', cur, 8]], ['set!', se, ['+', cur, 16]]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[next_cur, i64, 0]],
                                [
                                    while,
                                    ['u<', sb, se],
                                    [
                                        'let*',
                                        [[ev, i64, [load, i64, ['i64->ptr', sb], 0]], [etg, i64, ['and', ev, 7]]],
                                        [
                                            'if',
                                            ['u<', ['-', etg, 1], 6],
                                            [
                                                'let-mv',
                                                [[fev, i64], [est, i64]],
                                                [call, "rt_w1s_freeze_copy_nolock", ev, ns, nsz, os, osz],
                                                ['if', ['and', ['!=', est, 0], ['u<=', est, 2]], [progn, ['set!', err, est], [break]]],
                                                ['if', ['!=', fev, ev], [store, i64, ['i64->ptr', sb], 0, fev]],
                                                [
                                                    'if',
                                                    ['!=', est, 0],
                                                    [
                                                        'if',
                                                        ['==', next_cur, 0],
                                                        ['set!', next_cur, est],
                                                        [
                                                            progn,
                                                            [
                                                                'if',
                                                                ['>=', wl_len, wl_cap],
                                                                [
                                                                    'let-mv',
                                                                    [[np, i64], [nc, i64]],
                                                                    [call, "rt_w1s_freeze_wl_grow", wl_ptr, wl_cap, wl_len, wl_mmap],
                                                                    ['if', ['==', np, 0], [progn, ['set!', err, 2], [break]]],
                                                                    ['set!', wl_ptr, np],
                                                                    ['set!', wl_cap, nc],
                                                                    ['set!', wl_mmap, 1]
                                                                ]
                                                            ],
                                                            [storex, i64, ['i64->ptr', wl_ptr], wl_len, 8, 0, est],
                                                            ['set!', wl_len, ['+', wl_len, 1]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', sb, ['+', sb, 8]]
                                ],
                                ['if', ['!=', err, 0], [break]],
                                [
                                    'if',
                                    ['!=', next_cur, 0],
                                    ['set!', cur, next_cur],
                                    [
                                        'if',
                                        ['>', wl_len, 0],
                                        [
                                            progn,
                                            ['set!', wl_len, ['-', wl_len, 1]],
                                            ['set!', cur, [loadx, i64, ['i64->ptr', wl_ptr], wl_len, 8, 0]]
                                        ],
                                        [break]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['!=', wl_mmap, 0], ['sys-void', munmap, wl_ptr, [shl, wl_cap, 3]]],
                    [
                        'if',
                        ['!=', err, 0],
                        [
                            'let',
                            [[lkp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]],
                            [store, i64, lkp, 0, ['and', [load, i64, lkp, 0], -2]],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_perm_lock"]], 0, 0],
                            ['if', ['==', err, 1], ['call-void', "rt_prim_oob"], ['call-void', "rt_gc_oom"]]
                        ]
                    ],
                    [ret, root_v]
                ]
            ]
        ]
    ].

%% Part 13 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_13() ->
    [
        [
            routine,
            "rt_w1s_freeze_val",
            [[v, i64]],
            '->',
            [i64],
            [
                'let',
                [[tg, i64, ['and', v, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', v, 7]], [ret, v]],
                [impl, [wasm32, [progn]], [portable, ['call-void', "rt_ext_bytes_prescan_no_host", v]]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', v, tg]],
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [ne, i64, ['tc-load', 'nursery-end']],
                        [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                        [os, i64, ['tc-load', 'old-start']],
                        [oe, i64, ['tc-load', 'old-end']],
                        [osz, i64, ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]]
                    ],
                    [
                        'if',
                        ['not', ['or', ['u<', ['-', obj, ns], nsz], ['u<', ['-', obj, os], osz]]],
                        [
                            'let',
                            [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                            [
                                'if',
                                ['not', ['and', ['or', ['==', tg, 2], ['==', tg, 5]], ['!=', ['and', hdr, 4], 0]]],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['and', ['==', tg, 2], ['==', ['and', hdr, 248], 144]],
                                        [xadd, i64, ['i64->ptr', ['-', obj, 16]], 8, 1]
                                    ],
                                    [ret, v]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                        ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg]]]
                    ],
                    [
                        'let',
                        [[lp_i, i64, ['sym-addr', "rt_perm_lock"]], [lkp_i, i64, ['+', ['tc-load', base], 432]]],
                        [
                            while,
                            ['==', 1, 1],
                            ['let-mv', [[old, i64], [ok, b1]], [cas, i64, ['i64->ptr', lp_i], 0, 0, 1], ['if', ok, [break]]],
                            ['spin-hint']
                        ],
                        [store, i64, ['i64->ptr', lkp_i], 0, ['or', [load, i64, ['i64->ptr', lkp_i], 0], 1]],
                        [
                            'let',
                            [[res, i64, [call, "rt_w1s_freeze_val_nolock", v, 0, ns, nsz, os, osz]]],
                            [store, i64, ['i64->ptr', lkp_i], 0, ['and', [load, i64, ['i64->ptr', lkp_i], 0], -2]],
                            ['store-rel', i64, ['i64->ptr', lp_i], 0, 0],
                            [ret, res]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fwd_range",
            [[s, i64], [e, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                    [os, i64, ['tc-load', 'old-start']],
                    [oe, i64, ['tc-load', 'old-end']],
                    [osz, i64, ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]],
                    [cur, i64, s]
                ],
                [
                    while,
                    ['u<', cur, e],
                    [
                        'let*',
                        [[v, i64, [load, i64, ['i64->ptr', cur], 0]], [tg, i64, ['and', v, 7]]],
                        [
                            'if',
                            ['and', ['!=', tg, 0], ['!=', v, 7]],
                            [
                                'let',
                                [[obj, i64, ['-', v, tg]]],
                                [
                                    'if',
                                    ['or', ['u<', ['-', obj, ns], nsz], ['u<', ['-', obj, os], osz]],
                                    [
                                        'let',
                                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                                        ['if', ['!=', ['and', hdr, 1], 0], [store, i64, ['i64->ptr', cur], 0, ['or', ['-', hdr, 1], tg]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', cur, ['+', cur, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fwd_all_roots",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]], [cur_fp, i64, ['fp-get']]],
                [
                    while,
                    ['and', ['!=', cur_fp, 0], ['==', ['and', cur_fp, 7], 0]],
                    [
                        'let',
                        [[nslots, i64, [load, i64, ['i64->ptr', ['-', cur_fp, 8]], 0]]],
                        [
                            'if',
                            ['and', ['>', nslots, 0], ['<', nslots, 65536]],
                            ['call-void', "rt_w1s_fwd_range", ['-', cur_fp, ['*', ['+', nslots, 1], 8]], ['-', cur_fp, 8]]
                        ]
                    ],
                    ['set!', cur_fp, [load, i64, ['i64->ptr', cur_fp], 0]]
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
                                        ['call-void', "rt_w1s_fwd_range", ['-', sfp, ['*', ['+', nslots, 1], 8]], ['-', sfp, 8]]
                                    ]
                                ],
                                ['set!', sfp, [load, i64, ['i64->ptr', sfp], 0]]
                            ]
                        ],
                        ['set!', seg, [load, i64, ['i64->ptr', seg], 0]]
                    ]
                ],
                ['call-void', "rt_w1s_fwd_range", ['+', tc, 232], ['+', tc, 264]],
                ['call-void', "rt_w1s_fwd_range", ['+', tc, 65480], ['+', tc, 65488]],
                ['call-void', "rt_w1s_fwd_range", ['+', tc, 69744], ['+', tc, 69800]],
                [
                    'let',
                    [
                        [jrs, i64, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
                        [jre, i64, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]],
                        [jrs2, i64, [load, i64, ['i64->ptr', ['+', tc, 480]], 0]],
                        [jre2, i64, [load, i64, ['i64->ptr', ['+', tc, 488]], 0]]
                    ],
                    ['if', ['and', ['!=', jrs, 0], ['u<', jrs, jre]], ['call-void', "rt_w1s_fwd_range", jrs, jre]],
                    ['if', ['and', ['!=', jrs2, 0], ['u<', jrs2, jre2]], ['call-void', "rt_w1s_fwd_range", jrs2, jre2]],
                    [
                        'let',
                        [[jnode, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                        [
                            while,
                            ['!=', jnode, 0],
                            [
                                'let',
                                [
                                    [cs, i64, [load, i64, ['i64->ptr', ['+', jnode, 33554408]], 0]],
                                    [ce, i64, [load, i64, ['i64->ptr', ['+', jnode, 33554416]], 0]]
                                ],
                                [
                                    'if',
                                    ['and', ['u<', cs, ce], ['!=', cs, jrs], ['!=', cs, jrs2]],
                                    ['call-void', "rt_w1s_fwd_range", cs, ce]
                                ]
                            ],
                            ['set!', jnode, [load, i64, ['i64->ptr', ['+', jnode, 33554424]], 0]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[eargc, i64, ['tc-load', 'extra-argc']]],
                    [
                        'if',
                        ['>', eargc, 0],
                        ['call-void', "rt_w1s_fwd_range", ['+', tc, 512], ['+', tc, ['+', 512, ['*', eargc, 8]]]]
                    ]
                ],
                [
                    'if',
                    ['==', ['tc-load', 'non-main'], 0],
                    [
                        'let',
                        [
                            [sr_s, i64, ['sym-addr', "rt_static_roots_start"]],
                            [sr_e, i64, ['sym-addr', "rt_static_roots_end"]],
                            [mg_s, i64, ['sym-addr', "xa_mut_globals_start"]],
                            [mg_e, i64, ['sym-addr', "xa_mut_globals_end"]]
                        ],
                        ['if', ['u<', sr_s, sr_e], ['call-void', "rt_w1s_fwd_range", sr_s, sr_e]],
                        ['if', ['u<', mg_s, mg_e], ['call-void', "rt_w1s_fwd_range", mg_s, mg_e]]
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
                                        [[hslot, i64, ['+', ['+', tc, 72704], [shl, hi, 4]]]],
                                        ['call-void', "rt_w1s_fwd_range", hslot, ['+', hslot, 8]]
                                    ]
                                ],
                                ['set!', hi, ['+', hi, 1]]
                            ]
                        ]
                    ]
                ],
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
                                [[slot_addr, i64, [loadx, i64, ['i64->ptr', rbuf], ri, 8, 0]]],
                                [
                                    'if',
                                    ['!=', ['and', slot_addr, 1], 0],
                                    ['call-void', "rt_w1s_fwd_obj", ['-', slot_addr, 1]],
                                    ['call-void', "rt_w1s_fwd_range", slot_addr, ['+', slot_addr, 8]]
                                ]
                            ],
                            ['set!', ri, ['+', ri, 1]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 14 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_14() ->
    [
        [
            routine,
            "rt_w1s_fwd_obj",
            [[p, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [hdr, i64, [load, i64, ['i64->ptr', p], 0]],
                    [sub, i64, ['and', hdr, 248]],
                    [totb, i64, [shr, hdr, 8]]
                ],
                ['if', ['!=', ['and', hdr, 1], 0], [ret]],
                [
                    'if',
                    ['==', sub, 8],
                    ['call-void', "rt_w1s_fwd_range", ['+', p, 8], ['+', p, 24]],
                    [
                        'if',
                        ['!=', ['and', [shr, 38306088, [shr, sub, 3]], 1], 0],
                        ['call-void', "rt_w1s_fwd_range", ['+', p, 8], ['+', p, 16]],
                        [
                            'if',
                            ['==', sub, 32],
                            ['call-void', "rt_w1s_fwd_range", ['+', p, 32], ['+', p, totb]],
                            [
                                'if',
                                ['==', sub, 104],
                                [
                                    'call-void',
                                    "rt_w1s_fwd_range",
                                    ['+', p, 16],
                                    ['+', p, ['+', 16, [shl, [load, i64, ['i64->ptr', p], 8], 3]]]
                                ],
                                [
                                    'if',
                                    ['==', sub, 168],
                                    ['call-void', "rt_w1s_fwd_range", ['+', p, 16], ['+', p, 24]],
                                    ['if', ['==', sub, 232], ['call-void', "rt_w1s_fwd_range", ['+', p, 16], ['+', p, totb]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_promote_init_prefix",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [nsz, i64, ['tc-load', 'nursery-size']],
                    [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]],
                    [re, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_end"]], 0]],
                    [cur, i64, ['hp-get']],
                    [
                        nb,
                        i64,
                        [
                            '+',
                            ns,
                            [
                                'if',
                                ['u<', cur, ns],
                                0,
                                [
                                    'if',
                                    ['==', ['arch-id'], 1],
                                    ['and', ['+', ['-', cur, ns], 16383], -16384],
                                    ['and', ['+', ['-', cur, ns], 4095], -4096]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', rb, 0],
                        ['!=', ns, rb],
                        ['<', nsz, 65536],
                        ['!=', ['tc-load', 'nursery-end'], ['+', ns, nsz]],
                        ['!=', ['hl-get'], ['+', ns, nsz]],
                        ['u<', cur, ns],
                        ['u>', ['+', nb, nsz], re],
                        ['u<', ['+', nb, nsz], nb]
                    ],
                    [ret, 0]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['tc-load', 'old-start'], 0],
                        ['!=', ['tc-load', 'remset-count'], 0],
                        ['!=', ['tc-load', 'gc-minor-cnt'], 0],
                        ['!=', ['tc-load', 'gc-major-cnt'], 0],
                        ['!=', ['tc-load', 'arena-depth'], 0],
                        ['==', ['tc-load', sandbox], 2],
                        ['!=', ['tc-load', 'non-main'], 0],
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0]
                    ],
                    [ret, 0]
                ],
                ['tc-store', 'gc-bytes-alloc', ['+', ['tc-load', 'gc-bytes-alloc'], ['-', cur, ns]]],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0, nb],
                ['tc-store', 'nursery-start', nb],
                ['tc-store', 'nursery-end', [call, "rt_w2s_nursery_soft_init", ns, nb, nsz]],
                ['hp-set', nb],
                ['hl-set', ['tc-load', 'nursery-end']],
                ['call-void', "rt_w2p_sym_young_clear"],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_freeze_soft_init",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0], 0], [ret]],
            [
                'if',
                ['!=', [call, "rt_w1s_promote_init_prefix"], 0],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0, 1]
            ],
            [ret]
        ]
    ].

%% Part 15 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_15() ->
    [
        [
            routine,
            "rt_freeze_const_globals",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0], 0], [ret]],
            [
                'if',
                ['!=', [call, "rt_w1s_promote_init_prefix"], 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0, 1],
                    ['call-void', "rt_w1s_prefault_nursery"],
                    [ret]
                ]
            ],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                    [os, i64, ['tc-load', 'old-start']],
                    [oe, i64, ['tc-load', 'old-end']],
                    [osz, i64, ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]],
                    [cur, i64, ['sym-addr', "xa_const_globals_start"]],
                    ['end', i64, ['sym-addr', "xa_const_globals_end"]],
                    [sr_cur, i64, ['sym-addr', "rt_static_roots_start"]],
                    [sr_end, i64, ['sym-addr', "rt_static_roots_end"]],
                    [tv_addr, i64, ['sym-addr', "rt_val_t"]],
                    [tv, i64, [load, i64, ['i64->ptr', tv_addr], 0]],
                    [has_tv, b1, ['and', ['!=', tv, 0], ['!=', tv, 7]]],
                    [bkts0, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]]
                ],
                [
                    'if',
                    ['or', ['u<', cur, 'end'], ['u<', sr_cur, sr_end], has_tv, ['!=', bkts0, 0]],
                    [
                        'let',
                        [[lp_i, i64, ['sym-addr', "rt_perm_lock"]], [lkp_i, i64, ['+', tc, 432]]],
                        [
                            while,
                            ['==', 1, 1],
                            ['let-mv', [[old, i64], [ok, b1]], [cas, i64, ['i64->ptr', lp_i], 0, 0, 1], ['if', ok, [break]]],
                            ['spin-hint']
                        ],
                        [store, i64, ['i64->ptr', lkp_i], 0, ['or', [load, i64, ['i64->ptr', lkp_i], 0], 1]],
                        [
                            while,
                            ['u<', cur, 'end'],
                            [
                                'let*',
                                [[v, i64, [load, i64, ['i64->ptr', cur], 0]], [tg, i64, ['and', v, 7]]],
                                [
                                    'if',
                                    ['and', ['!=', tg, 0], ['!=', v, 7]],
                                    [
                                        'let',
                                        [[fv, i64, [call, "rt_w1s_freeze_val_nolock", v, 0, ns, nsz, os, osz]]],
                                        ['if', ['!=', fv, v], [store, i64, ['i64->ptr', cur], 0, fv]]
                                    ]
                                ]
                            ],
                            ['set!', cur, ['+', cur, 8]]
                        ],
                        [
                            while,
                            ['u<', sr_cur, sr_end],
                            [
                                'let*',
                                [[sv, i64, [load, i64, ['i64->ptr', sr_cur], 0]], [stg, i64, ['and', sv, 7]]],
                                [
                                    'if',
                                    ['and', ['!=', stg, 0], ['!=', sv, 7]],
                                    [
                                        'let',
                                        [[fsv, i64, [call, "rt_w1s_freeze_val_nolock", sv, 0, ns, nsz, os, osz]]],
                                        ['if', ['!=', fsv, sv], [store, i64, ['i64->ptr', sr_cur], 0, fsv]]
                                    ]
                                ]
                            ],
                            ['set!', sr_cur, ['+', sr_cur, 8]]
                        ],
                        [
                            'if',
                            has_tv,
                            [
                                'let',
                                [[ftv, i64, [call, "rt_w1s_freeze_val_nolock", tv, 0, ns, nsz, os, osz]]],
                                ['if', ['!=', ftv, tv], [store, i64, ['i64->ptr', tv_addr], 0, ftv]]
                            ]
                        ],
                        [
                            'if',
                            ['!=', bkts0, 0],
                            [
                                'let',
                                [[bend0, i64, ['+', bkts0, 131072]], [bp0, i64, bkts0]],
                                [
                                    while,
                                    ['u<', bp0, bend0],
                                    [
                                        'let',
                                        [[sc0, i64, [load, i64, ['i64->ptr', bp0], 0]]],
                                        [
                                            'if',
                                            ['!=', sc0, 0],
                                            [
                                                'let',
                                                [[pa0, i64, bp0]],
                                                [
                                                    while,
                                                    ['!=', sc0, 0],
                                                    [
                                                        'let',
                                                        [[snxt0, i64, [load, i64, ['i64->ptr', ['+', sc0, 24]], 0]]],
                                                        [
                                                            'if',
                                                            ['or', ['u<', ['-', sc0, ns], nsz], ['u<', ['-', sc0, os], osz]],
                                                            [
                                                                'let*',
                                                                [
                                                                    [fv0, i64, [call, "rt_w1s_freeze_val_nolock", ['or', sc0, 5], 0, ns, nsz, os, osz]],
                                                                    [mv0, i64, ['and', fv0, -8]]
                                                                ],
                                                                [store, i64, ['i64->ptr', pa0], 0, mv0],
                                                                [store, i64, ['i64->ptr', ['+', mv0, 24]], 0, snxt0],
                                                                ['set!', pa0, ['+', mv0, 24]]
                                                            ],
                                                            ['set!', pa0, ['+', sc0, 24]]
                                                        ],
                                                        ['set!', sc0, snxt0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', bp0, ['+', bp0, 8]]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', lkp_i], 0, ['and', [load, i64, ['i64->ptr', lkp_i], 0], -2]],
                        ['store-rel', i64, ['i64->ptr', lp_i], 0, 0]
                    ]
                ],
                ['call-void', "rt_w1s_fwd_all_roots"],
                [
                    'let',
                    [
                        [has_heap_sym, i64, 0],
                        [prev_addr, i64, ['+', tc, 104]],
                        [sym_cur, i64, ['tc-load', 'weak-sym-head']]
                    ],
                    [
                        while,
                        ['!=', sym_cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', ['+', sym_cur, 24]], 0]]],
                            [
                                'if',
                                ['or', ['u<', ['-', sym_cur, ns], nsz], ['u<', ['-', sym_cur, os], osz]],
                                [
                                    'let',
                                    [[hdr, i64, [load, i64, ['i64->ptr', sym_cur], 0]]],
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
                                        [progn, ['set!', has_heap_sym, 1], ['set!', prev_addr, ['+', sym_cur, 24]]]
                                    ]
                                ],
                                ['set!', prev_addr, ['+', sym_cur, 24]]
                            ],
                            ['set!', sym_cur, nxt]
                        ]
                    ],
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                        [
                            'let*',
                            [
                                [bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]],
                                [bend, i64, ['+', bkts, 131072]],
                                [bp, i64, bkts]
                            ],
                            [
                                while,
                                ['u<', bp, bend],
                                [
                                    'let',
                                    [[sc, i64, [load, i64, ['i64->ptr', bp], 0]]],
                                    [
                                        'if',
                                        ['!=', sc, 0],
                                        [
                                            'let',
                                            [[pa, i64, bp]],
                                            [
                                                while,
                                                ['!=', sc, 0],
                                                [
                                                    'let',
                                                    [[snxt, i64, [load, i64, ['i64->ptr', ['+', sc, 24]], 0]]],
                                                    [
                                                        'if',
                                                        ['or', ['u<', ['-', sc, ns], nsz], ['u<', ['-', sc, os], osz]],
                                                        [
                                                            'let',
                                                            [[hdr, i64, [load, i64, ['i64->ptr', sc], 0]]],
                                                            [
                                                                'if',
                                                                ['!=', ['and', hdr, 1], 0],
                                                                [
                                                                    'let',
                                                                    [[moved, i64, ['-', hdr, 1]]],
                                                                    [store, i64, ['i64->ptr', pa], 0, moved],
                                                                    [store, i64, ['i64->ptr', ['+', moved, 24]], 0, snxt],
                                                                    ['set!', pa, ['+', moved, 24]]
                                                                ],
                                                                [progn, ['set!', has_heap_sym, 1], ['set!', pa, ['+', sc, 24]]]
                                                            ]
                                                        ],
                                                        ['set!', pa, ['+', sc, 24]]
                                                    ],
                                                    ['set!', sc, snxt]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', bp, ['+', bp, 8]]
                            ],
                            ['if', ['==', has_heap_sym, 0], ['call-void', "rt_w2p_sym_young_clear"]]
                        ]
                    ]
                ],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0, 1]
            ]
        ]
    ].

%% Part 16 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_16() ->
    [
        [
            routine,
            "rt_sigaction_ign_pipe",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[sa, ptr, [alloca, 32]]],
                [memset, sa, 0, 32],
                [store, i64, sa, 0, 1],
                ['sys-void', rt_sigaction, 13, ['ptr->i64', sa], 0, 8]
            ]
        ],
        [
            routine,
            "rt_w1s_sig_dfl_child",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [apple, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[sa, ptr, [alloca, 32]]],
                        [memset, sa, 0, 32],
                        ['sys-void', rt_sigaction, 13, ['ptr->i64', sa], 0, 8],
                        ['sys-void', rt_sigaction, 25, ['ptr->i64', sa], 0, 8]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_init_main_stk",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[lim, i64, [call, "rt_pal_stack_limit"]]],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_main_stk_limit"]], 0, lim],
                        ['tc-store', 'stack-limit', lim],
                        [ret]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [[rlim, ptr, [alloca, 16]], [rc, i64, [sys, getrlimit, 3, ['ptr->i64', rlim]]]],
                        ['if', ['!=', rc, 0], [ret]],
                        [
                            'let*',
                            [
                                [slim0, i64, [load, i64, rlim, 0]],
                                [slim, i64, ['if', ['u>', slim0, 1073741824], 1073741824, slim0]],
                                [envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]]
                            ],
                            [while, ['!=', [load, i64, ['i64->ptr', envp], 0], 0], ['set!', envp, ['+', envp, 8]]],
                            ['set!', envp, ['+', envp, 8]],
                            [
                                'let',
                                [[execfn, i64, 0]],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let',
                                        [[atype, i64, [load, i64, ['i64->ptr', envp], 0]], [aval, i64, [load, i64, ['i64->ptr', envp], 8]]],
                                        ['set!', envp, ['+', envp, 16]],
                                        ['if', ['==', atype, 31], [progn, ['set!', execfn, aval], [break]]],
                                        ['if', ['==', atype, 0], [break]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[top, i64, 0]],
                                    [
                                        'if',
                                        ['!=', execfn, 0],
                                        [
                                            progn,
                                            [
                                                'let',
                                                [[p, i64, execfn]],
                                                [while, ['!=', [zext, i64, [load, i8, ['i64->ptr', p], 0]], 0], ['set!', p, ['+', p, 1]]],
                                                ['set!', top, ['+', p, 1]]
                                            ]
                                        ],
                                        [
                                            'set!',
                                            top,
                                            ['+', [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0], ['+', [shr, slim, 2], 16384]]
                                        ]
                                    ],
                                    ['set!', top, ['and', ['+', top, 4103], -4096]],
                                    [
                                        'let*',
                                        [
                                            [bot, i64, ['-', top, slim]],
                                            [rsv, i64, ['if', ['u<', slim, 1048576], [shr, slim, 2], 262144]],
                                            [lim, i64, ['+', bot, rsv]],
                                            [argv0, i64, ['-', [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0], 8]]
                                        ],
                                        [
                                            'if',
                                            ['u<', lim, argv0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['sym-addr', "rt_main_stk_limit"]], 0, lim],
                                                ['tc-store', 'stack-limit', lim]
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
            "rt_b_cli_args",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_user_cli_list"]], 0]]
        ],
        [
            routine,
            "rt_b_sys_argv",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let*',
                [
                    [argc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argc"]], 0]],
                    [argv_base, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0]],
                    [i, i64, ['-', argc, 1]],
                    [acc, val, [nil]]
                ],
                [
                    while,
                    ['>=', i, 0],
                    [
                        'let*',
                        [
                            [cstr, i64, [loadx, i64, ['i64->ptr', argv_base], i, 8, 0]],
                            [s, val, [call, "rt_w1s_str_from_cstr", cstr]]
                        ],
                        ['set!', acc, [call, "rt_b_cons", s, acc]],
                        ['set!', i, ['-', i, 1]]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_b_sys_time_ns",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[tot, i64, [call, "rt_pal_clock_ns"]]],
                        [
                            'if',
                            ['and', ['>=', tot, 0], ['==', [sar, [shl, tot, 3], 3], tot]],
                            [ret, ['fix-word', [shl, tot, 3]]]
                        ],
                        [ret, ['call-rt', "rt_u64_to_val", tot]]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [
                            [ts, ptr, [alloca, 16]],
                            [rc, i64, [sys, clock_gettime, 1, ['ptr->i64', ts]]],
                            [sec, i64, [load, i64, ts, 0]],
                            [nsec, i64, [load, i64, ts, 8]],
                            [tot, i64, ['+', ['*', sec, 1000000000], nsec]]
                        ],
                        [
                            'if',
                            ['and', ['>=', tot, 0], ['==', [sar, [shl, tot, 3], 3], tot]],
                            [ret, ['fix-word', [shl, tot, 3]]]
                        ],
                        [ret, ['call-rt', "rt_u64_to_val", tot]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_wall_seconds",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[ts, ptr, [alloca, 16]]],
                [store, i64, ts, 0, 0],
                [store, i64, ts, 8, 0],
                [
                    'let',
                    [[rc, i64, [sys, clock_gettime, 0, ['ptr->i64', ts]]]],
                    ['if', ['<', rc, 0], [ret, ['fix-word', -8]]],
                    [
                        'let',
                        [[sec, i64, [load, i64, ts, 0]]],
                        [
                            'if',
                            ['and', ['>=', sec, 0], ['==', [sar, [shl, sec, 3], 3], sec]],
                            [ret, ['fix-word', [shl, sec, 3]]]
                        ],
                        [ret, ['fix-word', -8]]
                    ]
                ]
            ]
        ]
    ].

%% Part 17 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: bounded old-gen VA ring cap helpers.
% local
xa_air_rt_w1s_gc_arena_routines_b_part_17() ->
    [
        [
            routine,
            "rt_w1s_env_old_va_cap",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]], [idx, i64, 0]],
                ['if', ['==', envp, 0], [ret, -1]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[ent, i64, [loadx, i64, ['i64->ptr', envp], idx, 8, 0]]],
                        ['if', ['==', ent, 0], [ret, -1]],
                        [
                            'let',
                            [[ep, ptr, ['i64->ptr', ent]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', [zext, i64, [load, i8, ep, 0]], 65],
                                    ['==', [zext, i64, [load, i8, ep, 1]], 76],
                                    ['==', [zext, i64, [load, i8, ep, 2]], 73],
                                    ['==', [zext, i64, [load, i8, ep, 3]], 69],
                                    ['==', [zext, i64, [load, i8, ep, 4]], 78],
                                    ['==', [zext, i64, [load, i8, ep, 5]], 95],
                                    ['==', [zext, i64, [load, i8, ep, 6]], 79],
                                    ['==', [zext, i64, [load, i8, ep, 7]], 76],
                                    ['==', [zext, i64, [load, i8, ep, 8]], 68],
                                    ['==', [zext, i64, [load, i8, ep, 9]], 95],
                                    ['==', [zext, i64, [load, i8, ep, 10]], 86],
                                    ['==', [zext, i64, [load, i8, ep, 11]], 65],
                                    ['==', [zext, i64, [load, i8, ep, 12]], 95],
                                    ['==', [zext, i64, [load, i8, ep, 13]], 67],
                                    ['==', [zext, i64, [load, i8, ep, 14]], 65],
                                    ['==', [zext, i64, [load, i8, ep, 15]], 80],
                                    ['==', [zext, i64, [load, i8, ep, 16]], 61]
                                ],
                                [
                                    'let',
                                    [[k, i64, 17], [v, i64, 0], [ndig, i64, 0]],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        [
                                            'let',
                                            [[ch, i64, [zext, i64, [load, i8, ep, k]]]],
                                            ['if', ['==', ch, 0], [break]],
                                            ['if', ['or', ['<', ch, 48], ['>', ch, 57]], [progn, ['set!', ndig, 0], [break]]],
                                            ['set!', ndig, ['+', ndig, 1]],
                                            [
                                                'if',
                                                ['u<', v, 1073741824],
                                                [
                                                    'let',
                                                    [[nv, i64, ['+', ['+', [shl, v, 3], [shl, v, 1]], ['-', ch, 48]]]],
                                                    ['set!', v, ['if', ['u>', nv, 1073741824], 1073741824, nv]]
                                                ]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>', ndig, 0],
                                        [
                                            'if',
                                            ['==', v, 0],
                                            [ret, 0],
                                            [
                                                'let*',
                                                [
                                                    [v0, i64, ['if', ['u<', v, 65536], 65536, v]],
                                                    [
                                                        v1,
                                                        i64,
                                                        ['if', ['==', ['arch-id'], 1], ['and', ['+', v0, 16383], -16384], ['and', ['+', v0, 4095], -4096]]
                                                    ]
                                                ],
                                                [ret, ['if', ['u>', v1, 1073741824], 1073741824, v1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', idx, ['+', idx, 1]]
                    ]
                ],
                [ret, -1]
            ]
        ],
        [
            routine,
            "rt_w1s_ring_cap",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['>', [call, "rt_w1s_max_heap_cap"], 0], [ret, 0]],
            [
                'let*',
                [
                    [rl, ptr, [alloca, 16]],
                    [
                        as_inf,
                        i64,
                        [
                            'if',
                            ['==', [sys, prlimit64, 0, 9, 0, ['ptr->i64', rl]], 0],
                            ['if', ['==', [load, i64, rl, 0], -1], 1, 0],
                            0
                        ]
                    ],
                    [
                        da_inf,
                        i64,
                        [
                            'if',
                            ['and', ['!=', as_inf, 0], ['==', [sys, prlimit64, 0, 2, 0, ['ptr->i64', rl]], 0]],
                            ['if', ['==', [load, i64, rl, 0], -1], 1, 0],
                            0
                        ]
                    ]
                ],
                ['if', ['==', da_inf, 0], [ret, 0]]
            ],
            ['let', [[ev, i64, [call, "rt_w1s_env_old_va_cap"]]], ['if', ['>=', ev, 0], [ret, ev]]],
            [
                'let',
                [[semi, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_semi_size"]], 0]]],
                ['if', ['or', ['<=', semi, 0], ['u>=', semi, 33554432]], [ret, 1073741824]],
                [
                    'let*',
                    [
                        [scaled, i64, [shl, semi, 4]],
                        [c0, i64, ['if', ['u<', scaled, 4194304], 4194304, scaled]],
                        [
                            c1,
                            i64,
                            ['if', ['==', ['arch-id'], 1], ['and', ['+', c0, 16383], -16384], ['and', ['+', c0, 4095], -4096]]
                        ]
                    ],
                    [ret, ['if', ['u>', c1, 1073741824], 1073741824, c1]]
                ]
            ]
        ]
    ].

%% Assembles the gc-arena-routines-b Alien-S v2 routine bundle by appending its 17 decomposed parts.
xa_air_rt_w1s_gc_arena_routines_b() ->
    append(
        xa_air_rt_w1s_gc_arena_routines_b_part_01(),
        xa_air_rt_w1s_gc_arena_routines_b_part_02(),
        xa_air_rt_w1s_gc_arena_routines_b_part_03(),
        xa_air_rt_w1s_gc_arena_routines_b_part_04(),
        xa_air_rt_w1s_gc_arena_routines_b_part_05(),
        xa_air_rt_w1s_gc_arena_routines_b_part_06(),
        xa_air_rt_w1s_gc_arena_routines_b_part_07(),
        xa_air_rt_w1s_gc_arena_routines_b_part_08(),
        xa_air_rt_w1s_gc_arena_routines_b_part_09(),
        xa_air_rt_w1s_gc_arena_routines_b_part_10(),
        xa_air_rt_w1s_gc_arena_routines_b_part_11(),
        xa_air_rt_w1s_gc_arena_routines_b_part_12(),
        xa_air_rt_w1s_gc_arena_routines_b_part_13(),
        xa_air_rt_w1s_gc_arena_routines_b_part_14(),
        xa_air_rt_w1s_gc_arena_routines_b_part_15(),
        xa_air_rt_w1s_gc_arena_routines_b_part_16(),
        xa_air_rt_w1s_gc_arena_routines_b_part_17()
    ).

%% Part 1 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 5 routines.
% local
xa_air_rt_w1s_lisp_io_routines_part_01() ->
    [
        [
            routine,
            "rt_w1s_str_join_rev",
            [[rchunks, val]],
            '->',
            [val],
            ['if', ['==', ['val->i64', rchunks], 7], [ret, [data, "rt_d_empty"]]],
            [
                'let',
                [[tot, i64, 0], [cnt, i64, 0], [cur, val, rchunks]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let',
                        [[s, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                        ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', s], 2]], 8]]],
                        ['set!', cnt, ['+', cnt, 1]],
                        ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                    ]
                ],
                ['if', ['==', cnt, 1], [ret, [load, val, ['i64->ptr', ['-', ['val->i64', rchunks], 1]], 8]]],
                ['if', ['<=', tot, 0], [ret, [data, "rt_d_empty"]]],
                [
                    'let',
                    [[out, val, [call, "rt_str_alloc", tot]], [wp, i64, tot], [c2, val, rchunks]],
                    [
                        while,
                        ['==', ['and', ['val->i64', c2], 7], 1],
                        [
                            'let*',
                            [
                                [s, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 8]],
                                [so, i64, ['-', ['val->i64', s], 2]],
                                [slen, i64, [load, i64, ['i64->ptr', so], 8]]
                            ],
                            ['set!', wp, ['-', wp, slen]],
                            [
                                'if',
                                ['>', slen, 0],
                                [
                                    memcpy,
                                    ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16, wp]],
                                    ['i64->ptr', ['+', so, 16]],
                                    slen
                                ]
                            ],
                            ['set!', c2, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 16]]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_pl_unesc",
            [[src, val], [beg, i64], [end_i, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [raw_len, i64, ['-', end_i, beg]],
                    [out, val, [call, "rt_str_alloc", raw_len]],
                    [si, i64, ['+', ['-', ['val->i64', src], 2], 16]],
                    [di, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                    [i, i64, beg],
                    [wp, i64, 0]
                ],
                [
                    while,
                    ['<', i, end_i],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', si], i]]]],
                        ['set!', i, ['+', i, 1]],
                        [
                            'if',
                            ['and', ['==', c, 92], ['<', i, end_i]],
                            [
                                'let',
                                [[ec, i64, [zext, i64, [load, i8, ['i64->ptr', si], i]]]],
                                ['set!', i, ['+', i, 1]],
                                [
                                    'if',
                                    ['==', ec, 110],
                                    ['set!', c, 10],
                                    ['if', ['==', ec, 116], ['set!', c, 9], ['if', ['==', ec, 114], ['set!', c, 13], ['set!', c, ec]]]
                                ]
                            ]
                        ],
                        [store, i8, ['i64->ptr', di], wp, [trunc, i8, c]],
                        ['set!', wp, ['+', wp, 1]]
                    ]
                ],
                [
                    'let',
                    [[oo, i64, ['-', ['val->i64', out], 2]]],
                    [store, i64, ['i64->ptr', oo], 8, wp],
                    [store, i8, ['i64->ptr', ['+', oo, 16]], wp, [trunc, i8, 0]]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1s_pl_is_fl",
            [[buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', n, 0], [ret, 0]],
            [
                'let',
                [[i, i64, 0], [c0, i64, [zext, i64, [load, i8, ['i64->ptr', buf], 0]]], [has_dot_exp, i64, 0]],
                ['if', ['or', ['==', c0, 45], ['==', c0, 43]], ['set!', i, 1]],
                [
                    'let',
                    [[d0, i64, i]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let',
                            [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', buf], i]], 48]]],
                            ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    ['if', ['==', i, d0], [ret, 0]],
                    [
                        'if',
                        ['and', ['<', i, n], ['==', [zext, i64, [load, i8, ['i64->ptr', buf], i]], 46]],
                        [
                            progn,
                            ['set!', i, ['+', i, 1]],
                            [
                                'let',
                                [[d1, i64, i]],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'let',
                                        [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', buf], i]], 48]]],
                                        ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                ['if', ['==', i, d1], [ret, 0]],
                                ['set!', has_dot_exp, 1]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['<', i, n], ['==', ['or', [zext, i64, [load, i8, ['i64->ptr', buf], i]], 32], 101]],
                        [
                            progn,
                            ['set!', i, ['+', i, 1]],
                            ['if', ['>=', i, n], [ret, 0]],
                            [
                                'let',
                                [[ec, i64, [zext, i64, [load, i8, ['i64->ptr', buf], i]]]],
                                ['if', ['or', ['==', ec, 45], ['==', ec, 43]], ['set!', i, ['+', i, 1]]]
                            ],
                            [
                                'let',
                                [[d2, i64, i]],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'let',
                                        [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', buf], i]], 48]]],
                                        ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                ['if', ['==', i, d2], [ret, 0]],
                                ['set!', has_dot_exp, 1]
                            ]
                        ]
                    ],
                    ['if', ['and', ['==', i, n], ['!=', has_dot_exp, 0]], [ret, 1], [ret, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_pl_cache_syms",
            [[tc, i64]],
            '->',
            nil,
            [
                'let*',
                [
                    [s0, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_quote"]]],
                    [s1, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_qq"]]],
                    [s2, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_unq"]]],
                    [s3, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_unqs"]]],
                    [s4, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_dot"]]],
                    [s5, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_veclit"]]]
                ],
                [store, val, ['i64->ptr', ['+', tc, 69752]], 0, s0],
                [store, val, ['i64->ptr', ['+', tc, 69760]], 0, s1],
                [store, val, ['i64->ptr', ['+', tc, 69768]], 0, s2],
                [store, val, ['i64->ptr', ['+', tc, 69776]], 0, s3],
                [store, val, ['i64->ptr', ['+', tc, 69784]], 0, s4],
                [store, val, ['i64->ptr', ['+', tc, 69792]], 0, s5]
            ]
        ],
        [
            routine,
            "rt_w1s_pl_err",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let',
                [[av, ptr, [alloca, 8]]],
                [store, val, av, 0, msg],
                ['call-void', "rt_b_error", 1, av],
                [ret]
            ]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_lisp_io_routines_part_02() ->
    [
        [
            routine,
            "rt_w1s_pl_err_suffix",
            [[src, val], [idx_in, i64], [slen, i64], [msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let',
                [
                    [idx, i64, idx_in],
                    [delim_p, i64, ['val->i64', [data, "rt_d_w1s_pl_delim"]]],
                    [is_sb, b1, ['==', ['tc-load', sandbox], 2]]
                ],
                [
                    while,
                    ['<', idx, slen],
                    ['if', is_sb, ['call-void', "rt_w1s_sb_tick"]],
                    [
                        'let*',
                        [
                            [base_p, i64, ['+', ['-', ['val->i64', src], 2], 16]],
                            [c, i64, [zext, i64, [load, i8, ['i64->ptr', base_p], idx]]]
                        ],
                        [
                            'if',
                            ['==', c, 59],
                            [
                                'let',
                                [
                                    [
                                        nl,
                                        i64,
                                        [
                                            sar,
                                            ['val->i64', [call, "rt_w1d_find_byte_short", ['i64->ptr', base_p], ['+', idx, 1], slen, 10]],
                                            3
                                        ]
                                    ]
                                ],
                                ['set!', idx, ['if', ['<', nl, 0], slen, ['+', nl, 1]]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', c, 34], ['==', c, 124]],
                            [
                                'let',
                                [[term, i64, c], [j, i64, ['+', idx, 1]]],
                                [
                                    while,
                                    ['<', j, slen],
                                    [
                                        'let',
                                        [[ch, i64, [zext, i64, [load, i8, ['i64->ptr', base_p], j]]]],
                                        ['if', ['==', ch, term], [break]],
                                        ['if', ['==', ch, 92], ['set!', j, ['+', j, 2]], ['set!', j, ['+', j, 1]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', j, slen],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['==', term, 34],
                                            ['call-void', "rt_w1s_pl_err", [data, "rt_d_w1s_pl_ustr"]],
                                            ['call-void', "rt_w1s_pl_err", [data, "rt_d_w1s_pl_ubar"]]
                                        ],
                                        [ret]
                                    ]
                                ],
                                ['set!', idx, ['+', j, 1]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['==', c, 44],
                                ['<', ['+', idx, 1], slen],
                                ['==', [zext, i64, [load, i8, ['i64->ptr', base_p], ['+', idx, 1]]], 64]
                            ],
                            [progn, ['set!', idx, ['+', idx, 2]], [continue]]
                        ],
                        [
                            'if',
                            ['!=', [zext, i64, [load, i8, ['i64->ptr', delim_p], c]], 0],
                            [progn, ['set!', idx, ['+', idx, 1]], [continue]]
                        ],
                        ['set!', idx, ['+', idx, 1]],
                        [
                            while,
                            ['<', idx, slen],
                            [
                                'let',
                                [[ch, i64, [zext, i64, [load, i8, ['i64->ptr', base_p], idx]]]],
                                ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', delim_p], ch]], 0], [break]],
                                ['set!', idx, ['+', idx, 1]]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_w1s_pl_err", msg],
                [ret]
            ]
        ]
    ].

%% Part 3 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: oversized `rt_w1s_parse_lisp_core` factored via xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
% local
xa_air_rt_w1s_lisp_io_routines_part_03() ->
    [xa_air_rt_w1s_rt_w1s_parse_lisp_core_form()].

%% Part 4 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 8 routines.
% local
xa_air_rt_w1s_lisp_io_routines_part_04() ->
    [
        [
            routine,
            "rt_b_parse_lisp",
            [[s, val]],
            '->',
            [val],
            [attrs, [entry, "rt_parse_lisp_val"]],
            [tailcall, "rt_w1s_parse_lisp_core", s, 1]
        ],
        [routine, "rt_parse_lisp", [[s, val]], '->', [val], [tailcall, "rt_w1s_parse_lisp_core", s, 0]],
        [
            routine,
            "rt_w1s_spaces",
            [[n, i64]],
            '->',
            [val],
            ['if', ['<=', n, 0], [ret, [data, "rt_d_empty"]]],
            [
                'let',
                [[s, val, [call, "rt_str_alloc", n]]],
                [memset, ['i64->ptr', ['+', ['-', ['val->i64', s], 2], 16]], 32, n],
                [ret, s]
            ]
        ],
        [
            routine,
            "rt_w1s_list_len",
            [[v, val]],
            '->',
            [i64],
            [
                'let',
                [[cur, i64, ['val->i64', v]], [n, i64, 0]],
                [
                    while,
                    ['==', ['and', cur, 7], 1],
                    ['set!', n, ['+', n, 1]],
                    ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]]
                ],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_w1s_proper_list_p",
            [[v, val]],
            '->',
            [i64],
            [
                'let',
                [[cur, i64, ['val->i64', v]]],
                [
                    while,
                    ['==', ['and', cur, 7], 1],
                    ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]]
                ],
                [ret, ['if', ['==', cur, 7], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_cli_args_list",
            [[forms, val]],
            '->',
            [val],
            ['if', ['==', ['val->i64', forms], 7], [ret, [nil]]],
            [
                'let',
                [[args, val, [call, "rt_b_car", forms]], [rest, val, [call, "rt_b_cdr", forms]]],
                [
                    'if',
                    ['or', ['!=', ['val->i64', rest], 7], ['==', [call, "rt_w1s_proper_list_p", args], 0]],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_cli_args"]], [ret, [nil]]]
                ],
                [ret, args]
            ]
        ],
        [
            routine,
            "rt_w1s_fmt_prog_push_rev",
            [[items, val], [ind, i64], [sep, val], [stk, val]],
            '->',
            [val],
            [
                'let',
                [[r, val, [call, "rt_b_reverse", items]], [acc, val, stk]],
                [
                    while,
                    ['==', ['and', ['val->i64', r], 7], 1],
                    [
                        'let*',
                        [
                            [itm, val, [call, "rt_b_car", r]],
                            [job_val, val, [call, "rt_b_cons", itm, ['fix-word', [shl, ind, 3]]]],
                            [job, val, [call, "rt_b_cons", ['i64->val', 8], job_val]],
                            [sep_val, val, [call, "rt_b_cons", sep, ['i64->val', 0]]],
                            [sep_job, val, [call, "rt_b_cons", ['i64->val', 0], sep_val]]
                        ],
                        ['set!', acc, [call, "rt_b_cons", sep_job, [call, "rt_b_cons", job, acc]]],
                        ['set!', r, [call, "rt_b_cdr", r]]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_w1s_fmt_flat_list",
            [[xs, val]],
            '->',
            [val],
            [
                'let',
                [[acc, val, [nil]], [cur, val, xs]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let*',
                        [
                            [el, val, [call, "rt_b_car", cur]],
                            [s, val, ['call-rt', "rt_b_format_sexp", el]],
                            [nxt, val, [call, "rt_b_cdr", cur]]
                        ],
                        ['set!', acc, [call, "rt_b_cons", s, acc]],
                        [
                            'if',
                            ['==', ['and', ['val->i64', nxt], 7], 1],
                            ['set!', acc, [call, "rt_b_cons", [data, "rt_d_sp"], acc]]
                        ],
                        ['set!', cur, nxt]
                    ]
                ],
                [tailcall, "rt_w1s_str_join_rev", acc]
            ]
        ]
    ].

%% Part 5 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_lisp_io_routines_part_05() ->
    [
        [
            routine,
            "rt_w1s_fmt_one_form",
            [[form, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [k_defun, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_defun_k"]]],
                    [k_let, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_let_k"]]],
                    [k_if, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_if_k"]]],
                    [k_list, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_list_k"]]],
                    [k_catch, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_catch_k"]]],
                    [k_while, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_while_k"]]],
                    [k_progn, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_progn_k"]]],
                    [k_and, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_and_k"]]],
                    [k_or, val, [call, "rt_b_string_to_symbol", [data, "rt_d_w1s_or_k"]]],
                    [init_pair, val, [call, "rt_b_cons", form, ['i64->val', 0]]],
                    [init_job, val, [call, "rt_b_cons", ['i64->val', 8], init_pair]],
                    [stk, val, [call, "rt_b_cons", init_job, [nil]]],
                    [out, val, [nil]]
                ],
                [
                    while,
                    ['==', ['and', ['val->i64', stk], 7], 1],
                    ['call-void', "rt_w1s_sb_tick"],
                    [
                        'let*',
                        [
                            [top, val, [call, "rt_b_car", stk]],
                            ['rem', val, [call, "rt_b_cdr", stk]],
                            [tag, i64, [sar, ['val->i64', [call, "rt_b_car", top]], 3]],
                            [payload, val, [call, "rt_b_cdr", top]],
                            [v, val, [call, "rt_b_car", payload]],
                            [ind, i64, [sar, ['val->i64', [call, "rt_b_cdr", payload]], 3]]
                        ],
                        ['set!', stk, 'rem'],
                        [
                            'if',
                            ['==', tag, 0],
                            ['set!', out, [call, "rt_b_cons", v, out]],
                            [
                                'if',
                                ['or', ['!=', ['and', ['val->i64', v], 7], 1], ['==', [call, "rt_w1s_proper_list_p", v], 0]],
                                ['set!', out, [call, "rt_b_cons", ['call-rt', "rt_b_format_sexp", v], out]],
                                [
                                    'let*',
                                    [[hd, val, [call, "rt_b_car", v]], [n, i64, [call, "rt_w1s_list_len", v]], [handled, i64, 0]],
                                    [
                                        'if',
                                        ['and', ['==', ['val->i64', hd], ['val->i64', k_defun]], ['>=', n, 4]],
                                        [
                                            'let*',
                                            [
                                                [nm, val, ['call-rt', "rt_b_format_sexp", [call, "rt_b_cadr", v]]],
                                                [ps, val, [call, "rt_b_cadr", [call, "rt_b_cdr", v]]],
                                                [body, val, [call, "rt_b_cddr", [call, "rt_b_cdr", v]]],
                                                [
                                                    pstr,
                                                    val,
                                                    [
                                                        'if',
                                                        ['==', ['val->i64', ps], 7],
                                                        [data, "rt_d_w1s_fp_empty_p"],
                                                        ['call-rt', "rt_b_format_sexp", ps]
                                                    ]
                                                ],
                                                [
                                                    hdr,
                                                    val,
                                                    [
                                                        call,
                                                        "rt_str_append2",
                                                        [call, "rt_str_append2", [data, "rt_d_lparen"], [data, "rt_d_w1s_fp_defun_p"]],
                                                        [call, "rt_str_append2", nm, [call, "rt_str_append2", [data, "rt_d_sp"], pstr]]
                                                    ]
                                                ],
                                                [bflat, val, [call, "rt_w1s_fmt_flat_list", body]],
                                                [
                                                    flat,
                                                    val,
                                                    [
                                                        call,
                                                        "rt_str_append2",
                                                        hdr,
                                                        [call, "rt_str_append2", [data, "rt_d_sp"], [call, "rt_str_append2", bflat, [data, "rt_d_rparen"]]]
                                                    ]
                                                ],
                                                [flen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', flat], 2]], 8]]
                                            ],
                                            [
                                                'if',
                                                ['<=', ['+', flen, ind], 88],
                                                ['set!', out, [call, "rt_b_cons", flat, out]],
                                                [
                                                    'let*',
                                                    [
                                                        [nind, i64, ['+', ind, 2]],
                                                        [pad, val, [call, "rt_str_append2", [data, "rt_d_nl"], [call, "rt_w1s_spaces", nind]]],
                                                        [
                                                            rp_job,
                                                            val,
                                                            [call, "rt_b_cons", ['i64->val', 0], [call, "rt_b_cons", [data, "rt_d_rparen"], ['i64->val', 0]]]
                                                        ]
                                                    ],
                                                    ['set!', stk, [call, "rt_w1s_fmt_prog_push_rev", body, nind, pad, [call, "rt_b_cons", rp_job, stk]]],
                                                    ['set!', out, [call, "rt_b_cons", hdr, out]]
                                                ]
                                            ],
                                            ['set!', handled, 1]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', handled, 0],
                                        [
                                            'let*',
                                            [
                                                [flat, val, ['call-rt', "rt_b_format_sexp", v]],
                                                [flen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', flat], 2]], 8]]
                                            ],
                                            [
                                                'if',
                                                ['<=', ['+', flen, ind], 88],
                                                ['set!', out, [call, "rt_b_cons", flat, out]],
                                                [
                                                    'let',
                                                    [
                                                        [
                                                            rp_job,
                                                            val,
                                                            [call, "rt_b_cons", ['i64->val', 0], [call, "rt_b_cons", [data, "rt_d_rparen"], ['i64->val', 0]]]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        [
                                                            'and',
                                                            ['==', ['val->i64', hd], ['val->i64', k_let]],
                                                            ['>=', n, 3],
                                                            ['==', ['and', ['val->i64', [call, "rt_b_cadr", v]], 7], 1]
                                                        ],
                                                        [
                                                            'let*',
                                                            [
                                                                [bnds, val, [call, "rt_b_cadr", v]],
                                                                [body, val, [call, "rt_b_cddr", v]],
                                                                [bindind, i64, ['+', ind, 6]],
                                                                [bodyind, i64, ['+', ind, 2]],
                                                                [bpad, val, [call, "rt_str_append2", [data, "rt_d_nl"], [call, "rt_w1s_spaces", bindind]]],
                                                                [pad, val, [call, "rt_str_append2", [data, "rt_d_nl"], [call, "rt_w1s_spaces", bodyind]]],
                                                                [s1, val, [call, "rt_b_cons", rp_job, stk]],
                                                                [s2, val, [call, "rt_w1s_fmt_prog_push_rev", body, bodyind, pad, s1]],
                                                                [s3, val, [call, "rt_b_cons", rp_job, s2]],
                                                                [s4, val, [call, "rt_w1s_fmt_prog_push_rev", [call, "rt_b_cdr", bnds], bindind, bpad, s3]],
                                                                [b0, val, [call, "rt_b_cons", [call, "rt_b_car", bnds], ['fix-word', [shl, bindind, 3]]]],
                                                                [b0_job, val, [call, "rt_b_cons", ['i64->val', 8], b0]]
                                                            ],
                                                            ['set!', stk, [call, "rt_b_cons", b0_job, s4]],
                                                            [
                                                                'set!',
                                                                out,
                                                                [
                                                                    call,
                                                                    "rt_b_cons",
                                                                    [call, "rt_str_append2", [data, "rt_d_lparen"], [data, "rt_d_w1s_fp_let_p"]],
                                                                    out
                                                                ]
                                                            ],
                                                            ['set!', handled, 1]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        [
                                                            'and',
                                                            ['==', handled, 0],
                                                            ['==', ['val->i64', hd], ['val->i64', k_if]],
                                                            ['or', ['==', n, 3], ['==', n, 4]]
                                                        ],
                                                        [
                                                            'let*',
                                                            [
                                                                [tst, val, [call, "rt_b_cadr", v]],
                                                                [thn, val, [call, "rt_b_cadr", [call, "rt_b_cdr", v]]],
                                                                [r3, val, [call, "rt_b_cddr", [call, "rt_b_cdr", v]]],
                                                                [pad, val, [call, "rt_str_append2", [data, "rt_d_nl"], [call, "rt_w1s_spaces", ['+', ind, 2]]]],
                                                                [s1, val, [call, "rt_b_cons", rp_job, stk]],
                                                                [s2, val, s1]
                                                            ],
                                                            [
                                                                'if',
                                                                ['==', ['and', ['val->i64', r3], 7], 1],
                                                                [
                                                                    'let*',
                                                                    [
                                                                        [
                                                                            alt_job,
                                                                            val,
                                                                            [
                                                                                call,
                                                                                "rt_b_cons",
                                                                                ['i64->val', 8],
                                                                                [call, "rt_b_cons", [call, "rt_b_car", r3], ['fix-word', [shl, ['+', ind, 2], 3]]]
                                                                            ]
                                                                        ],
                                                                        [pad_job, val, [call, "rt_b_cons", ['i64->val', 0], [call, "rt_b_cons", pad, ['i64->val', 0]]]]
                                                                    ],
                                                                    ['set!', s2, [call, "rt_b_cons", pad_job, [call, "rt_b_cons", alt_job, s1]]]
                                                                ]
                                                            ],
                                                            [
                                                                'let*',
                                                                [
                                                                    [
                                                                        thn_job,
                                                                        val,
                                                                        [
                                                                            call,
                                                                            "rt_b_cons",
                                                                            ['i64->val', 8],
                                                                            [call, "rt_b_cons", thn, ['fix-word', [shl, ['+', ind, 2], 3]]]
                                                                        ]
                                                                    ],
                                                                    [pad_job, val, [call, "rt_b_cons", ['i64->val', 0], [call, "rt_b_cons", pad, ['i64->val', 0]]]],
                                                                    [
                                                                        tst_job,
                                                                        val,
                                                                        [
                                                                            call,
                                                                            "rt_b_cons",
                                                                            ['i64->val', 8],
                                                                            [call, "rt_b_cons", tst, ['fix-word', [shl, ['+', ind, 4], 3]]]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    'set!',
                                                                    stk,
                                                                    [call, "rt_b_cons", tst_job, [call, "rt_b_cons", pad_job, [call, "rt_b_cons", thn_job, s2]]]
                                                                ],
                                                                [
                                                                    'set!',
                                                                    out,
                                                                    [
                                                                        call,
                                                                        "rt_b_cons",
                                                                        [call, "rt_str_append2", [data, "rt_d_lparen"], [data, "rt_d_w1s_fp_if_p"]],
                                                                        out
                                                                    ]
                                                                ],
                                                                ['set!', handled, 1]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', handled, 0], ['==', ['val->i64', hd], ['val->i64', k_while]], ['>=', n, 3]],
                                                        [
                                                            'let*',
                                                            [
                                                                [wcond, val, [call, "rt_b_cadr", v]],
                                                                [body, val, [call, "rt_b_cddr", v]],
                                                                [nind, i64, ['+', ind, 2]],
                                                                [pad, val, [call, "rt_str_append2", [data, "rt_d_nl"], [call, "rt_w1s_spaces", nind]]],
                                                                [s1, val, [call, "rt_b_cons", rp_job, stk]],
                                                                [s2, val, [call, "rt_w1s_fmt_prog_push_rev", body, nind, pad, s1]],
                                                                [
                                                                    cjob,
                                                                    val,
                                                                    [
                                                                        call,
                                                                        "rt_b_cons",
                                                                        ['i64->val', 8],
                                                                        [call, "rt_b_cons", wcond, ['fix-word', [shl, ['+', ind, 7], 3]]]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['set!', stk, [call, "rt_b_cons", cjob, s2]],
                                                            [
                                                                'set!',
                                                                out,
                                                                [
                                                                    call,
                                                                    "rt_b_cons",
                                                                    [call, "rt_str_append2", [data, "rt_d_lparen"], [data, "rt_d_w1s_fp_while_p"]],
                                                                    out
                                                                ]
                                                            ],
                                                            ['set!', handled, 1]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['==', handled, 0],
                                                        [
                                                            'let',
                                                            [[is_blk, i64, 0]],
                                                            [
                                                                'if',
                                                                [
                                                                    'or',
                                                                    ['and', ['==', ['val->i64', hd], ['val->i64', k_list]], ['>=', n, 4]],
                                                                    ['and', ['==', ['val->i64', hd], ['val->i64', k_catch]], ['>=', n, 2]],
                                                                    ['and', ['==', ['val->i64', hd], ['val->i64', k_progn]], ['>=', n, 2]],
                                                                    ['and', ['==', ['val->i64', hd], ['val->i64', k_and]], ['>=', n, 3]],
                                                                    ['and', ['==', ['val->i64', hd], ['val->i64', k_or]], ['>=', n, 3]]
                                                                ],
                                                                ['set!', is_blk, 1]
                                                            ],
                                                            [
                                                                'if',
                                                                ['!=', is_blk, 0],
                                                                [
                                                                    'let*',
                                                                    [
                                                                        [nind, i64, ['+', ind, 2]],
                                                                        [pad, val, [call, "rt_str_append2", [data, "rt_d_nl"], [call, "rt_w1s_spaces", nind]]],
                                                                        [s1, val, [call, "rt_b_cons", rp_job, stk]],
                                                                        [bname, val, [call, "rt_b_symbol_to_string", hd]]
                                                                    ],
                                                                    ['set!', stk, [call, "rt_w1s_fmt_prog_push_rev", [call, "rt_b_cdr", v], nind, pad, s1]],
                                                                    ['set!', out, [call, "rt_b_cons", [call, "rt_str_append2", [data, "rt_d_lparen"], bname], out]]
                                                                ],
                                                                ['set!', out, [call, "rt_b_cons", flat, out]]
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
                [tailcall, "rt_w1s_str_join_rev", out]
            ]
        ]
    ].

%% Part 6 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_lisp_io_routines_part_06() ->
    [
        [
            routine,
            "rt_b_format_program",
            [[forms, val]],
            '->',
            [val],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'let',
                    [[slim, i64, ['tc-load', 'stack-limit']]],
                    ['if', ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]], ['call-void', "rt_sb_stack_err"]]
                ]
            ],
            ['call-void', "rt_w1s_sb_tick"],
            ['if', ['==', ['val->i64', forms], 7], [ret, [data, "rt_d_empty"]]],
            [
                'let',
                [[cur, val, forms], [acc, val, [nil]]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['call-void', "rt_w1s_sb_tick"],
                    [
                        'let*',
                        [
                            [f, val, [call, "rt_b_car", cur]],
                            [nxt, val, [call, "rt_b_cdr", cur]],
                            [fstr, val, [call, "rt_w1s_fmt_one_form", f]]
                        ],
                        ['set!', acc, [call, "rt_b_cons", fstr, acc]],
                        [
                            'if',
                            ['==', ['and', ['val->i64', nxt], 7], 1],
                            ['set!', acc, [call, "rt_b_cons", [data, "rt_d_w1s_fp_nl2"], acc]]
                        ],
                        ['set!', cur, nxt]
                    ]
                ],
                ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                ['set!', acc, [call, "rt_b_cons", [data, "rt_d_w1s_fp_nl"], acc]],
                [tailcall, "rt_w1s_str_join_rev", acc]
            ]
        ]
    ].

%% Assembles the lisp-io-routines Alien-S v2 routine bundle by appending its 6 decomposed parts.
xa_air_rt_w1s_lisp_io_routines() ->
    append(
        xa_air_rt_w1s_lisp_io_routines_part_01(),
        xa_air_rt_w1s_lisp_io_routines_part_02(),
        xa_air_rt_w1s_lisp_io_routines_part_03(),
        xa_air_rt_w1s_lisp_io_routines_part_04(),
        xa_air_rt_w1s_lisp_io_routines_part_05(),
        xa_air_rt_w1s_lisp_io_routines_part_06()
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

