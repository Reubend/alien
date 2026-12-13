% [Alien pure view (erlang) | 30 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1s_gc_copy_slot/6, xa_air_rt_w1s_gc_major_sbin_pair/0, xa_air_rt_w1s_gc_major_sbin_generic/0, xa_air_rt_w1s_gc_wrap_major_fast/3, xa_air_rt_w1s_gc_arena_routines/0, xa_air_rt_w1s_nursery_routines/0]).

%% Shared inline Cheney copy-or-forward AST form for a moving heap pointer `op` (header `chdr`, tag `tg`) stored
%% into `[dst-base + dst-off]`. When `maj-p` is non-nil, >= 256 KiB LOS-eligible leaves pause inside the `>= 40` arm.
xa_air_rt_w1s_gc_copy_slot(Op, Chdr, Tg, DstBase, DstOff, MajP) ->
    [
        'if',
        ['!=', Chdr, 6152],
        [
            'if',
            ['!=', ['and', Chdr, 1], 0],
            [store, i64, ['i64->ptr', DstBase], DstOff, ['or', ['-', Chdr, 1], Tg]],
            [
                'let',
                [[ctot, i64, [shr, Chdr, 8]]],
                [
                    'if',
                    ['u>=', ctot, 40],
                    al_cons(progn, (case al_truthy(MajP) of
                        true ->
                            [
                                [
                                    'if',
                                    ['u>=', ctot, 262144],
                                    [
                                        'if',
                                        ['!=', ['and', [shr, 2156005508, [shr, ['and', Chdr, 248], 3]], 1], 0],
                                        [ret, ['ptr->i64', to_p], scan]
                                    ]
                                ]
                            ];
                        false -> nil
                    end ++ [
                        [store, i64, to_p, 0, Chdr],
                        [
                            'let',
                            [[off, i64, ['-', ctot, 32]]],
                            [
                                while,
                                ['>', off, 8],
                                [vstore, [vec, i8, 16], to_p, off, [vload, [vec, i8, 16], Op, off]],
                                [vstore, [vec, i8, 16], to_p, ['+', off, 16], [vload, [vec, i8, 16], Op, ['+', off, 16]]],
                                ['set!', off, ['-', off, 32]]
                            ],
                            [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], Op, 8]],
                            [vstore, [vec, i8, 16], to_p, 24, [vload, [vec, i8, 16], Op, 24]]
                        ]
                    ])),
                    [
                        progn,
                        [store, i64, to_p, 0, Chdr],
                        [
                            'if',
                            ['==', ctot, 24],
                            [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], Op, 8]],
                            [
                                'if',
                                ['==', ctot, 32],
                                [
                                    progn,
                                    [store, i64, to_p, 8, [load, i64, Op, 8]],
                                    [vstore, [vec, i8, 16], to_p, 16, [vload, [vec, i8, 16], Op, 16]]
                                ],
                                ['if', ['==', ctot, 16], [store, i64, to_p, 8, [load, i64, Op, 8]]]
                            ]
                        ]
                    ]
                ],
                [store, i64, Op, 0, ['or', ['ptr->i64', to_p], 1]],
                [store, i64, ['i64->ptr', DstBase], DstOff, ['or', ['ptr->i64', to_p], Tg]],
                ['set!', to_p, ['ptr+', to_p, ctot]]
            ]
        ],
        [
            'let',
            [[np, i64, ['ptr->i64', to_p]]],
            [store, i64, to_p, 0, 6152],
            [vstore, [vec, i8, 16], to_p, 8, [vload, [vec, i8, 16], Op, 8]],
            [store, i64, Op, 0, ['or', np, 1]],
            [store, i64, ['i64->ptr', DstBase], DstOff, ['or', np, Tg]],
            ['set!', to_p, ['ptr+', to_p, 24]]
        ]
    ].

%% Single-slot moving-pointer copy helper for zero-spill major Cheney scans (no sbin).
% local
xa_air_rt_w1s_gc_major_fast_slot(OvExpr, DstBase, DstOff) ->
    [
        'let',
        [[ov, i64, OvExpr]],
        [
            'if',
            ['or', ['u<', ['-', ov, os], tosz], ['u<', ['-', ov, ns], tnsz]],
            [
                'let',
                [[tg, i64, ['and', ov, 7]]],
                [
                    'if',
                    ['u<', ['-', tg, 1], 6],
                    [
                        'let*',
                        [[op, ptr, ['i64->ptr', ['and', ov, -8]]], [chdr, i64, [load, i64, op, 0]]],
                        xa_air_rt_w1s_gc_copy_slot(op, chdr, tg, DstBase, DstOff, true)
                    ]
                ]
            ]
        ]
    ].

%% Pair (hdr == 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies),
%% reloading cdr from L1 after copying car, checking car/cdr aliasing, and keeping `scan` unchanged for LOS pause.
% local
xa_air_rt_w1s_gc_major_fast_pair() ->
    [
        progn,
        [
            'let',
            [[ov0, i64, [load, i64, ['i64->ptr', scan], 8]]],
            [
                'if',
                [
                    'and',
                    ['or', ['u<', ['-', ov0, os], tosz], ['u<', ['-', ov0, ns], tnsz]],
                    ['u<', ['-', ['and', ov0, 7], 1], 6]
                ],
                [
                    'let*',
                    [
                        [tg0, i64, ['and', ov0, 7]],
                        [op0, ptr, ['i64->ptr', ['and', ov0, -8]]],
                        [chdr0, i64, [load, i64, op0, 0]],
                        [chdr1, i64, 0]
                    ],
                    [
                        'let',
                        [[ov1p, i64, [load, i64, ['i64->ptr', scan], 16]]],
                        [
                            'if',
                            ['or', ['u<', ['-', ov1p, os], tosz], ['u<', ['-', ov1p, ns], tnsz]],
                            [
                                'if',
                                ['u<', ['-', ['and', ov1p, 7], 1], 6],
                                ['set!', chdr1, [load, i64, ['i64->ptr', ['and', ov1p, -8]], 0]]
                            ]
                        ]
                    ],
                    xa_air_rt_w1s_gc_copy_slot(op0, chdr0, tg0, scan, 8, true),
                    [
                        'if',
                        ['!=', chdr1, 0],
                        [
                            'let*',
                            [
                                [ov1, i64, [load, i64, ['i64->ptr', scan], 16]],
                                [tg1, i64, ['and', ov1, 7]],
                                [op1, ptr, ['i64->ptr', ['and', ov1, -8]]]
                            ],
                            ['if', ['==', ['ptr->i64', op1], ['ptr->i64', op0]], ['set!', chdr1, [load, i64, op1, 0]]],
                            xa_air_rt_w1s_gc_copy_slot(op1, chdr1, tg1, scan, 16, true)
                        ]
                    ]
                ],
                xa_air_rt_w1s_gc_major_fast_slot([load, i64, ['i64->ptr', scan], 16], scan, 16)
            ]
        ],
        ['set!', scan, ['+', scan, 24]]
    ].

%% Generic (hdr != 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 1-slot loop with fast paths for strings (16),
%% HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
% local
xa_air_rt_w1s_gc_major_fast_generic() ->
    [
        'let',
        [[sub, i64, ['and', hdr, 248]], [sb, i64, 0], [se, i64, 0]],
        ['if', ['==', sub, 16], [progn, ['set!', scan, ['+', scan, [shr, hdr, 8]]], [continue]]],
        [
            'if',
            ['==', sub, 232],
            [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, [shr, hdr, 8]]]],
            [
                'if',
                ['==', sub, 168],
                [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, 24]]],
                [
                    progn,
                    [
                        'if',
                        ['==', ['and', [shr, 577282360, [shr, sub, 3]], 1], 0],
                        [progn, ['set!', scan, ['+', scan, [shr, hdr, 8]]], [continue]]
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
                            [progn, ['set!', sb, ['+', scan, 32]], ['set!', se, ['+', scan, [shr, hdr, 8]]]],
                            [progn, ['set!', sb, ['+', scan, 8]], ['set!', se, ['+', scan, 16]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            while,
            ['u<', sb, se],
            xa_air_rt_w1s_gc_major_fast_slot([load, i64, ['i64->ptr', sb], 0], sb, 0),
            ['set!', sb, ['+', sb, 8]]
        ],
        ['set!', scan, ['+', scan, [shr, [load, i64, ['i64->ptr', scan], 0], 8]]]
    ].

%% Slot scanner for the sbin major Cheney scanner (zero stack spills): pauses on >= 256 KiB or sbin/LOS hits.
% local
xa_air_rt_w1s_gc_major_sbin_slot(OvExpr, DstBase, DstOff) ->
    [
        'let',
        [[ov, i64, OvExpr]],
        [
            'if',
            ['or', ['u<', ['-', ov, os], tosz], ['u<', ['-', ov, ns], tnsz]],
            [
                'let',
                [[tg, i64, ['and', ov, 7]]],
                [
                    'if',
                    ['u<', ['-', tg, 1], 6],
                    [
                        'let*',
                        [[op, ptr, ['i64->ptr', ['and', ov, -8]]], [chdr, i64, [load, i64, op, 0]]],
                        xa_air_rt_w1s_gc_copy_slot(op, chdr, tg, DstBase, DstOff, true)
                    ]
                ]
            ],
            [
                'let',
                [[tg, i64, ['and', ov, 7]]],
                [
                    'if',
                    ['or', ['==', tg, 2], ['==', tg, 5]],
                    [
                        'let',
                        [[ohdr, i64, [load, i64, ['i64->ptr', ['and', ov, -8]], 0]]],
                        [
                            'if',
                            ['or', ['!=', ['and', ohdr, 4], 0], ['==', ['and', ohdr, 248], 144]],
                            [ret, ['ptr->i64', to_p], scan]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Pair (hdr == 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
xa_air_rt_w1s_gc_major_sbin_pair() ->
    [
        progn,
        xa_air_rt_w1s_gc_major_sbin_slot([load, i64, ['i64->ptr', scan], 8], scan, 8),
        xa_air_rt_w1s_gc_major_sbin_slot([load, i64, ['i64->ptr', scan], 16], scan, 16),
        ['set!', scan, ['+', scan, 24]]
    ].

%% Generic (hdr != 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
xa_air_rt_w1s_gc_major_sbin_generic() ->
    [
        'let',
        [[sub, i64, ['and', hdr, 248]], [sb, i64, 0], [se, i64, 0]],
        ['if', ['==', sub, 16], [progn, ['set!', scan, ['+', scan, [shr, hdr, 8]]], [continue]]],
        [
            'if',
            ['==', sub, 232],
            [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, [shr, hdr, 8]]]],
            [
                progn,
                [
                    'if',
                    ['==', ['and', [shr, 577282360, [shr, sub, 3]], 1], 0],
                    [progn, ['set!', scan, ['+', scan, [shr, hdr, 8]]], [continue]]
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
                        ['==', sub, 168],
                        [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, 24]]],
                        [
                            'if',
                            ['==', sub, 32],
                            [progn, ['set!', sb, ['+', scan, 32]], ['set!', se, ['+', scan, [shr, hdr, 8]]]],
                            [progn, ['set!', sb, ['+', scan, 8]], ['set!', se, ['+', scan, 16]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            while,
            ['u<', sb, se],
            xa_air_rt_w1s_gc_major_sbin_slot([load, i64, ['i64->ptr', sb], 0], sb, 0),
            ['set!', sb, ['+', sb, 8]]
        ],
        ['set!', scan, ['+', scan, [shr, [load, i64, ['i64->ptr', scan], 0], 8]]]
    ].

%% Wraps static pair/generic branches into a call-free leaf major Cheney scanner returning (to_p, pause_obj).
%% Pause-protocol invariant: to-space never overlaps [os, os+osz) or [ns, ns+nsz), and rt_w1s_los_reg(is_maj=1)
%% registers newly promoted LOS objects already marked, so rescanning a paused object is 100% idempotent.
xa_air_rt_w1s_gc_wrap_major_fast(Name, GenBr, PairBr) ->
    [
        routine,
        Name,
        [[scan_s, i64], [to_p_in, i64], [ns, i64], [nsz, i64], [os, i64], [osz, i64]],
        '->',
        [i64, i64],
        [attrs, noguard],
        [
            'let',
            [
                [scan, i64, scan_s],
                [to_p, ptr, ['i64->ptr', to_p_in]],
                [tnsz, i64, ['and', ['+', nsz, 7], -8]],
                [tosz, i64, ['and', ['+', osz, 7], -8]]
            ],
            [
                while,
                ['u<', scan, ['ptr->i64', to_p]],
                ['let', [[hdr, i64, [load, i64, ['i64->ptr', scan], 0]]], ['if', ['!=', hdr, 6152], GenBr, PairBr]]
            ],
            [ret, ['ptr->i64', to_p], 0]
        ]
    ].

%% Builds `rt_w1s_gc_scan_major_fast` (zero-spill 2x-MLP pair + generic scanner) and its `rt_w1s_gc_scan_major_loop` driver.
% local
xa_air_rt_w1s_rt_w1s_gc_scan_major_loop_forms() ->
    [
        xa_air_rt_w1s_gc_wrap_major_fast(
            "rt_w1s_gc_scan_major_fast",
            xa_air_rt_w1s_gc_major_fast_generic(),
            xa_air_rt_w1s_gc_major_fast_pair()
        ),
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
                    ['==', 1, 1],
                    [
                        'let-mv',
                        [[tp, i64], [pause, i64]],
                        [call, "rt_w1s_gc_scan_major_fast", scan, to_p, ns, nsz, os, osz],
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
        ]
    ].

%% Part 1 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_01() ->
    [
        [
            routine,
            "rt_err_arena_depth",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_w1s_arena_depth"]]
        ],
        [
            routine,
            "rt_w1s_fatal_sb_mem",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [store, i64, ['i64->ptr', ['+', ['tc-load', base], 424]], 0, 1],
            [tailcall, "rt_fatal_str", [data, "rt_d_w1s_sb_mem"]]
        ],
        [
            routine,
            "rt_w1s_rem_try_grow",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [cnt, i64, ['tc-load', 'remset-count']],
                    [cap, i64, ['tc-load', 'remset-cap']],
                    [buf, i64, ['tc-load', 'remset-buf']],
                    [ncap, i64, ['if', ['<=', cap, 0], 512, [shl, cap, 1]]],
                    [nbytes, i64, [shl, ncap, 3]],
                    [m, i64, [sys, mmap, 0, nbytes, 3, 34, -1, 0]]
                ],
                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                [
                    'if',
                    ['and', ['!=', buf, 0], ['>', cnt, 0]],
                    [memcpy, ['i64->ptr', m], ['i64->ptr', buf], [shl, cnt, 3]]
                ],
                ['if', ['and', ['!=', buf, 0], ['>', cap, 0]], ['sys-void', munmap, buf, [shl, cap, 3]]],
                ['tc-store', 'remset-buf', m],
                ['tc-store', 'remset-cap', ncap],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1s_rem_grow_and_push",
            [[slot_addr, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', [call, "rt_w1s_rem_try_grow"], 0], [progn, ['call-void', "rt_gc_oom"], [ret]]],
            [
                'let',
                [[cnt, i64, ['tc-load', 'remset-count']]],
                [storex, i64, ['i64->ptr', ['tc-load', 'remset-buf']], cnt, 8, 0, slot_addr],
                ['tc-store', 'remset-count', ['+', cnt, 1]]
            ]
        ],
        [
            routine,
            "rt_rem_slot",
            [[slot_addr, i64], [vw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [store, i64, ['i64->ptr', slot_addr], 0, vw],
            [
                'let',
                [[tg, i64, ['and', vw, 7]]],
                ['if', ['u>=', ['-', tg, 1], 6], [ret]],
                [
                    'let*',
                    [
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [nsz, i64, ['-', ['tc-load', 'nursery-end'], ns]],
                        [adepth, i64, ['tc-load', 'arena-depth']]
                    ],
                    [
                        'if',
                        ['==', adepth, 0],
                        [
                            progn,
                            ['if', ['u<', ['-', slot_addr, ns], nsz], [ret]],
                            ['if', ['u>=', ['-', ['-', vw, tg], ns], nsz], [ret]]
                        ],
                        [
                            'let',
                            [[obj, i64, ['-', vw, tg]]],
                            ['if', ['u>=', ['-', obj, ns], nsz], [ret]],
                            [
                                'let*',
                                [
                                    [tc, i64, ['tc-load', base]],
                                    [a0_hp, i64, [load, i64, ['i64->ptr', ['+', tc, 63424]], 0]],
                                    [cur_hp, i64, ['hp-get']]
                                ],
                                [
                                    'if',
                                    ['and', ['u>=', obj, a0_hp], ['u<', obj, cur_hp]],
                                    [
                                        'let',
                                        [[abase, i64, ['tc-load', 'arena-base']]],
                                        [
                                            'if',
                                            ['or', ['u<', slot_addr, abase], ['u>=', slot_addr, cur_hp]],
                                            [
                                                'let*',
                                                [
                                                    [top_ent, i64, ['+', ['+', tc, 63424], [shl, ['-', adepth, 1], 5]]],
                                                    [fl, i64, [load, i64, ['i64->ptr', top_ent], 16]]
                                                ],
                                                [store, i64, ['i64->ptr', top_ent], 16, ['or', fl, 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['if', ['u<', ['-', slot_addr, ns], nsz], [ret]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [cnt, i64, ['tc-load', 'remset-count']],
                            [cap, i64, ['tc-load', 'remset-cap']],
                            [buf, i64, ['tc-load', 'remset-buf']]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['!=', buf, 0],
                                ['>', cnt, 0],
                                ['==', [loadx, i64, ['i64->ptr', buf], ['-', cnt, 1], 8, 0], slot_addr]
                            ],
                            [ret]
                        ],
                        ['if', ['or', ['==', buf, 0], ['>=', cnt, cap]], [tailcall, "rt_w1s_rem_grow_and_push", slot_addr]],
                        [storex, i64, ['i64->ptr', buf], cnt, 8, 0, slot_addr],
                        ['tc-store', 'remset-count', ['+', cnt, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_arena_enter",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[depth, i64, ['tc-load', 'arena-depth']]],
                [
                    'if',
                    ['!=', depth, 0],
                    [
                        progn,
                        ['if', ['u>=', depth, 64], [progn, ['call-void', "rt_err_arena_depth"], [ret]]],
                        [
                            'let*',
                            [
                                [tc, i64, ['tc-load', base]],
                                [ent, ptr, ['i64->ptr', ['+', ['+', tc, 63424], [shl, depth, 5]]]],
                                [cur_hp, i64, ['hp-get']],
                                [caller_fp, i64, [load, i64, ['i64->ptr', ['fp-get']], 0]]
                            ],
                            [store, i64, ent, 0, cur_hp],
                            [
                                store,
                                i64,
                                ent,
                                8,
                                [
                                    'or',
                                    ['and', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], 4294967295],
                                    [shl, ['tc-load', 'remset-count'], 32]
                                ]
                            ],
                            [store, i64, ent, 16, [shl, ['tc-load', 'catch-top'], 1]],
                            [store, i64, ent, 24, caller_fp],
                            ['tc-store', 'arena-base', cur_hp],
                            ['tc-store', 'arena-depth', ['+', depth, 1]],
                            [storex, i64, ['i64->ptr', ['+', tc, 72192]], depth, 8, 0, ['tc-load', 'arena-epoch']],
                            ['tc-store', 'arena-epoch', 0],
                            [ret]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [ent, ptr, ['i64->ptr', ['+', tc, 63424]]],
                        [cur_hp, i64, ['hp-get']],
                        [caller_fp, i64, [load, i64, ['i64->ptr', ['fp-get']], 0]]
                    ],
                    [store, i64, ent, 0, cur_hp],
                    [
                        store,
                        i64,
                        ent,
                        8,
                        [
                            'or',
                            ['and', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], 4294967295],
                            [shl, ['tc-load', 'remset-count'], 32]
                        ]
                    ],
                    [store, i64, ent, 16, [shl, ['tc-load', 'catch-top'], 1]],
                    [store, i64, ent, 24, caller_fp],
                    ['tc-store', 'arena-base', cur_hp],
                    ['tc-store', 'arena-depth', ['+', depth, 1]],
                    ['if', ['!=', ['tc-load', 'arena-epoch'], 0], ['tc-store', 'arena-epoch', depth]],
                    [ret]
                ]
            ]
        ],
        [
            routine,
            "rt_arena_unwind_to",
            [[fp, i64], [cb, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [orig_depth, i64, ['tc-load', 'arena-depth']],
                    [depth, i64, orig_depth],
                    [arr, i64, ['+', ['tc-load', base], 63424]],
                    [new_abase, i64, 0]
                ],
                [
                    while,
                    ['>', depth, 0],
                    [
                        'let*',
                        [[ent, i64, ['+', arr, [shl, ['-', depth, 1], 5]]], [efp, i64, [load, i64, ['i64->ptr', ent], 24]]],
                        [
                            'if',
                            ['u<', efp, fp],
                            ['set!', depth, ['-', depth, 1]],
                            [
                                'if',
                                ['and', ['==', efp, fp], ['!=', cb, 0], ['u>=', [shr, [load, i64, ['i64->ptr', ent], 16], 1], cb]],
                                ['set!', depth, ['-', depth, 1]],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ent], 16, ['or', [load, i64, ['i64->ptr', ent], 16], 1]],
                                    ['set!', new_abase, [load, i64, ['i64->ptr', ent], 0]],
                                    [break]
                                ]
                            ]
                        ]
                    ]
                ],
                ['tc-store', 'arena-depth', depth],
                ['tc-store', 'arena-base', new_abase],
                [
                    'if',
                    ['and', ['<', depth, orig_depth], ['>', depth, 0]],
                    ['tc-store', 'arena-epoch', [loadx, i64, ['i64->ptr', ['+', arr, 8768]], depth, 8, 0]]
                ]
            ]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_02() ->
    [
        [
            routine,
            "rt_arena_unwind_to_depth",
            [[target_depth, i64], [mark_dirty, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[depth, i64, ['tc-load', 'arena-depth']]],
                ['if', ['u<=', depth, target_depth], [ret]],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [arr, i64, ['+', tc, 63424]],
                        [dirty, i64, mark_dirty],
                        [k, i64, target_depth]
                    ],
                    [
                        while,
                        ['<', k, depth],
                        [
                            'let',
                            [[fl, i64, [load, i64, ['i64->ptr', ['+', arr, [shl, k, 5]]], 16]]],
                            ['if', ['!=', ['and', fl, 3], 0], ['set!', dirty, 1]]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['tc-store', 'arena-depth', target_depth],
                    ['if', ['==', target_depth, 0], [progn, ['tc-store', 'arena-base', 0], [ret]]],
                    [
                        'let',
                        [[ent, i64, ['+', arr, [shl, ['-', target_depth, 1], 5]]]],
                        ['tc-store', 'arena-base', [load, i64, ['i64->ptr', ent], 0]],
                        ['tc-store', 'arena-epoch', [loadx, i64, ['i64->ptr', ['+', tc, 72192]], target_depth, 8, 0]],
                        [
                            'if',
                            ['!=', dirty, 0],
                            [store, i64, ['i64->ptr', ent], 16, ['or', [load, i64, ['i64->ptr', ent], 16], 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_sync_arenas",
            [[tc, i64], [base_hp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[depth, i64, ['tc-load', 'arena-depth']]],
                ['if', ['==', depth, 0], [ret]],
                ['tc-store', 'arena-base', base_hp],
                [
                    'let',
                    [[ent, i64, ['+', tc, 63424]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, depth],
                        [store, i64, ['i64->ptr', ent], 0, base_hp],
                        ['set!', ent, ['+', ent, 32]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_rlim_inf",
            [[res, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[rl, ptr, [alloca, 16]]],
                ['if', ['!=', [sys, prlimit64, 0, res, 0, ['ptr->i64', rl]], 0], [ret, 0]],
                [ret, ['if', ['==', [load, i64, rl, 0], -1], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1s_thp_hint",
            [[base, i64], [sz, i64], [skip, i64]],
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
                                ['u>', sz, skip],
                                ['!=', ['tc-load', sandbox], 2],
                                ['==', [load, i64, ['i64->ptr', ['+', tcb, 122888]], 0], 0],
                                ['==', [load, i64, ['i64->ptr', ['+', tcb, 123000]], 0], 0],
                                ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0]
                            ],
                            ['sys-void', madvise, ['+', base, skip], ['-', sz, skip], 14]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_w1s_thp_hint_heap",
            [[base, i64], [sz, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                tailcall,
                "rt_w1s_thp_hint",
                base,
                sz,
                ['if', ['and', ['u>=', sz, 16777216], ['!=', ['tc-load', 'non-main'], 0]], 0, 2097152]
            ]
        ],
        [
            routine,
            "rt_w1s_map_nursery",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['>', sz, 0],
                    ['u<=', sz, 1073741824],
                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0]
                ],
                [
                    'if',
                    ['and', ['!=', [call, "rt_w1s_rlim_inf", 9], 0], ['!=', [call, "rt_w1s_rlim_inf", 2], 0]],
                    [
                        'let*',
                        [[rsz, i64, [shl, sz, 2]], [m, i64, [sys, mmap, 0, rsz, 3, 16418, -1, 0]]],
                        [
                            'if',
                            ['>', m, 0],
                            [
                                progn,
                                ['call-void', "rt_w1s_thp_hint", m, rsz, 2097152],
                                [store, i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0, m],
                                [store, i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_end"]], 0, ['+', m, rsz]],
                                [ret, m]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, [sys, mmap, 0, sz, 3, 34, -1, 0]]
        ],
        [
            routine,
            "rt_w1s_init_heap",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sbuf, ptr, [alloca, 8]]],
                [store, i64, sbuf, 0, -7046029254386353131],
                [
                    'let',
                    [[got, i64, [sys, getrandom, ['ptr->i64', sbuf], 8, 0]]],
                    [
                        store,
                        i64,
                        ['i64->ptr', ['sym-addr', "rt_hash_seed"]],
                        0,
                        ['if', ['==', got, 8], [load, i64, sbuf, 0], -7046029254386353131]
                    ]
                ]
            ],
            [
                'let',
                [[tab, i64, [sys, mmap, 0, 135168, 3, 34, -1, 0]]],
                ['if', ['<=', tab, 0], [ret, tab]],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0, tab],
                [
                    'let',
                    [[nb, i64, [call, "rt_w1s_map_nursery", sz]]],
                    ['if', ['>', nb, 0], ['call-void', "rt_w1s_prefault_init", nb, sz]],
                    [ret, nb]
                ]
            ]
        ]
    ].

%% Part 3 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 6 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_03() ->
    [
        [
            routine,
            "rt_w1s_arena_grow",
            [[need, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['==', ['tc-load', 'arena-depth'], 0], ['==', ['tc-load', sandbox], 2]], [ret, 0]],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [step, i64, ['tc-load', 'nursery-size']],
                    [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]],
                    [re0, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_end"]], 0]],
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [re, i64, ['if', ['and', ['>', mcap, 0], ['u>', ['-', re0, ns], mcap]], ['+', ns, mcap], re0]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', rb, 0],
                        ['!=', ns, rb],
                        ['!=', ['hl-get'], ne],
                        ['<=', step, 0],
                        ['u<=', need, ne],
                        ['u>', need, re]
                    ],
                    [ret, 0]
                ],
                [
                    'let',
                    [[nne, i64, ['+', ne, step]]],
                    [while, ['u<', nne, need], ['set!', nne, ['+', nne, step]]],
                    ['if', ['u>', nne, re], ['set!', nne, re]],
                    ['tc-store', 'nursery-end', nne],
                    ['hl-set', nne],
                    [
                        'let',
                        [[tcb, i64, ['tc-load', base]]],
                        [
                            'if',
                            [
                                'and',
                                ['u>=', ['-', nne, ne], 4194304],
                                ['==', ['tc-load', sandbox], 0],
                                ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                                ['==', ['tc-load', 'non-main'], 0],
                                ['==', [load, i64, ['i64->ptr', ['+', tcb, 122888]], 0], 0],
                                ['==', [load, i64, ['i64->ptr', ['+', tcb, 123000]], 0], 0],
                                ['==', [call, "rt_w1s_env_flag1", [data, "rt_d_w1s_env_noprefault"], 18], 0]
                            ],
                            [
                                'let*',
                                [
                                    [hwm, i64, [load, i64, ['i64->ptr', ['+', tcb, 73760]], 0]],
                                    [pf_lo0, i64, ['+', need, 262144]],
                                    [pf_lo, i64, ['if', ['u>', hwm, pf_lo0], hwm, pf_lo0]],
                                    [pf_hi, i64, ['if', ['u<', ['+', pf_lo, 67108864], nne], ['+', pf_lo, 67108864], nne]]
                                ],
                                [
                                    'if',
                                    ['and', ['u>', pf_lo0, need], ['u<', pf_lo, pf_hi]],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', tcb, 73760]], 0, pf_hi],
                                        ['let', [['_pid', i64, [call, "rt_w1s_helper_spawn", 1, pf_lo, pf_hi]]], [ret, 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_nursery_soft_end",
            [[ns, i64], [ne, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]],
                    [nsz, i64, ['tc-load', 'nursery-size']],
                    [eff, i64, ['if', ['and', ['>', mcap, 0], ['u<', mcap, nsz]], mcap, nsz]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], [ret, ne]],
                [
                    'if',
                    ['or', ['==', rb, 0], ['!=', ns, rb]],
                    [ret, ['if', ['and', ['>', mcap, 0], ['u>', ['-', ne, ns], mcap]], ['+', ns, mcap], ne]]
                ],
                ['let', [[se, i64, ['+', ns, eff]]], [ret, ['if', ['u<', se, ne], se, ne]]]
            ]
        ],
        [
            routine,
            "rt_w1s_nursery_shrink",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['tc-load', 'arena-depth'], 0], [ret]],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [se, i64, [call, "rt_w1s_nursery_soft_end", ns, ne]]
                ],
                [
                    'if',
                    ['and', ['u<', se, ne], ['u<=', ['hp-get'], se], ['==', ['hl-get'], ne]],
                    [progn, ['tc-store', 'nursery-end', se], ['hl-set', se]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_nursery_unmap",
            [[ns, i64], [ne, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [rbp_a, ptr, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]]],
                    [rep_a, ptr, ['i64->ptr', ['sym-addr', "rt_nur_rsv_end"]]],
                    [rb, i64, ['load-acq', i64, rbp_a, 0]],
                    [re, i64, ['load-acq', i64, rep_a, 0]]
                ],
                [
                    'if',
                    ['and', ['!=', rb, 0], ['==', ns, rb], ['u>', re, rb]],
                    [
                        progn,
                        ['store-rel', i64, rbp_a, 0, 0],
                        ['store-rel', i64, rep_a, 0, 0],
                        ['sys-void', munmap, rb, ['-', re, rb]]
                    ],
                    ['sys-void', munmap, ns, ['-', ne, ns]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_do_reset",
            [[tc, i64], [saved_hp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', ['+', tc, 69720]], 0], 0],
                ['call-void', "rt_w1s_fut_weak_sweep", tc, saved_hp, ['hp-get'], 0, 0, 0]
            ],
            [
                'let',
                [[mode, i64, [load, i64, ['i64->ptr', ['+', tc, 320]], 0]]],
                [
                    'if',
                    ['!=', mode, 2],
                    [progn, ['hp-set', saved_hp], ['call-void', "rt_w1s_nursery_shrink"], [ret]]
                ],
                [
                    'let',
                    [[cur_hp, i64, ['hp-get']], [sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                    [
                        'if',
                        ['u>', cur_hp, sbhp],
                        [
                            'let',
                            [[recl, i64, ['-', cur_hp, sbhp]], [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]],
                            [
                                'if',
                                ['u>', recl, mlft],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 336]], 0, 0],
                                    ['call-void', "rt_w1s_fatal_sb_mem"],
                                    [ret]
                                ]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 336]], 0, ['-', mlft, recl]]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 408]], 0, saved_hp],
                    ['hp-set', saved_hp],
                    [
                        'let*',
                        [
                            [sb_hl, i64, [load, i64, ['i64->ptr', ['+', tc, 368]], 0]],
                            [mlft2, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]],
                            [avail, i64, ['if', ['u>=', sb_hl, saved_hp], ['-', sb_hl, saved_hp], 0]]
                        ],
                        ['if', ['u<', mlft2, avail], ['hl-set', ['+', saved_hp, mlft2]], ['hl-set', sb_hl]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_old_try_init",
            [[isz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[mcap, i64, [call, "rt_w1s_max_heap_cap"]]],
                ['if', ['and', ['>', mcap, 0], ['u>', isz, mcap]], [ret, 0]]
            ],
            [
                'let',
                [[m, i64, [sys, mmap, 0, isz, 3, 34, -1, 0]]],
                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                ['call-void', "rt_w1s_thp_hint", m, isz, 2097152],
                ['tc-store', 'old-start', m],
                ['tc-store', 'old-bump', m],
                ['tc-store', 'old-end', ['+', m, isz]],
                [store, i64, ['i64->ptr', ['+', ['tc-load', base], 184]], 0, 0],
                ['if', ['==', ['tc-load', 'semi-size'], 0], ['tc-store', 'semi-size', isz]],
                [ret, 1]
            ]
        ]
    ].

%% Part 4 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_04() ->
    [
        [
            routine,
            "rt_old_alloc",
            [[nbytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', nbytes, 536870912], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
            [
                'let*',
                [
                    [sz, i64, ['if', ['<=', nbytes, 0], 8, ['and', ['+', nbytes, 7], -8]]],
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [os, i64, ['tc-load', 'old-start']]
                ],
                ['if', ['and', ['>', mcap, 0], ['u>', sz, mcap]], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]],
                [
                    'if',
                    ['==', os, 0],
                    [
                        'let*',
                        [[alt_s, i64, ['tc-load', 'old-alt-start']], [alt_e, i64, ['tc-load', 'old-alt-end']]],
                        [
                            'if',
                            ['!=', ['and', alt_s, 1], 0],
                            ['call-void', "rt_w1s_ring_leave", 0, 0],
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
                            [[isz, i64, [call, "rt_w1s_old_init_sz", sz, ['tc-load', 'nursery-size']]]],
                            ['if', ['==', [call, "rt_w1s_old_try_init", isz], 0], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [ob, i64, ['tc-load', 'old-bump']],
                        [oe, i64, ['tc-load', 'old-end']],
                        [
                            soft_oe,
                            i64,
                            [call, "rt_w1s_old_soft_oe", ['tc-load', base], ['tc-load', 'old-start'], oe, ob, sz]
                        ]
                    ],
                    [
                        'if',
                        ['u>', ['+', ob, sz], soft_oe],
                        [
                            'let',
                            [[tc, i64, ['tc-load', base]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                                [
                                    'let',
                                    [[cur_hp, i64, ['hp-get']], [sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                    [
                                        'if',
                                        ['u>', cur_hp, sbhp],
                                        [
                                            'let',
                                            [[used, i64, ['-', cur_hp, sbhp]], [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]],
                                            [
                                                'if',
                                                ['u>', used, mlft],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', ['+', tc, 336]], 0, 0],
                                                    ['call-void', "rt_w1s_fatal_sb_mem"],
                                                    [ret, 0]
                                                ]
                                            ],
                                            [store, i64, ['i64->ptr', ['+', tc, 336]], 0, ['-', mlft, used]],
                                            [store, i64, ['i64->ptr', ['+', tc, 408]], 0, cur_hp]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[orig_hl, i64, [load, i64, ['i64->ptr', ['+', tc, 368]], 0]]],
                                        ['if', ['!=', orig_hl, 0], ['hl-set', orig_hl]]
                                    ]
                                ]
                            ],
                            ['tc-store', 'is-major', sz],
                            ['call-void', "rt_gc_entry"],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                                [
                                    'let*',
                                    [
                                        [nhp, i64, ['hp-get']],
                                        [nhl, i64, ['hl-get']],
                                        [mlft2, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]],
                                        [avail2, i64, ['if', ['u>=', nhl, nhp], ['-', nhl, nhp], 0]]
                                    ],
                                    [store, i64, ['i64->ptr', ['+', tc, 368]], 0, nhl],
                                    [store, i64, ['i64->ptr', ['+', tc, 408]], 0, nhp],
                                    [store, i64, ['i64->ptr', ['+', tc, 416]], 0, nhp],
                                    ['if', ['u<', mlft2, avail2], ['hl-set', ['+', nhp, mlft2]]]
                                ]
                            ],
                            ['set!', ob, ['tc-load', 'old-bump']],
                            ['set!', oe, ['tc-load', 'old-end']],
                            ['if', ['u>', ['+', ob, sz], oe], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]]
                        ]
                    ],
                    ['tc-store', 'old-bump', ['+', ob, sz]],
                    ['tc-store', 'gc-bytes-alloc', ['+', ['tc-load', 'gc-bytes-alloc'], sz]],
                    [
                        'if',
                        ['!=', ['and', ['tc-load', 'old-alt-start'], 1], 0],
                        [memset, ['i64->ptr', ob], [trunc, i8, 0], sz]
                    ],
                    [ret, ob]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_evac_copy",
            [[v, i64], [a_s, i64], [a_e, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', v, 7]]],
                ['if', ['u>=', ['-', tg, 1], 6], [ret, v]],
                [
                    'let',
                    [[obj, i64, ['-', v, tg]]],
                    ['if', ['u>=', ['-', obj, a_s], ['-', a_e, a_s]], [ret, v]],
                    [
                        'let*',
                        [[op, ptr, ['i64->ptr', obj]], [hdr, i64, [load, i64, op, 0]]],
                        ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg]]],
                        [
                            'let*',
                            [[totb, i64, [shr, hdr, 8]], [dst, i64, ['tc-load', 'old-bump']], [dp, ptr, ['i64->ptr', dst]]],
                            ['tc-store', 'old-bump', ['+', dst, totb]],
                            [store, i64, dp, 0, hdr],
                            [
                                'if',
                                ['==', totb, 24],
                                [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                [
                                    'if',
                                    ['u>=', totb, 56],
                                    [
                                        'let',
                                        [['end', i64, ['-', totb, 32]], [off, i64, 8]],
                                        [
                                            while,
                                            ['<', off, 'end'],
                                            [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], op, off]],
                                            [vstore, [vec, i8, 16], dp, ['+', off, 16], [vload, [vec, i8, 16], op, ['+', off, 16]]],
                                            ['set!', off, ['+', off, 32]]
                                        ],
                                        [vstore, [vec, i8, 16], dp, 'end', [vload, [vec, i8, 16], op, 'end']],
                                        [vstore, [vec, i8, 16], dp, ['+', 'end', 16], [vload, [vec, i8, 16], op, ['+', 'end', 16]]]
                                    ],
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
                ]
            ]
        ]
    ].

%% Part 5 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_05() ->
    [
        [
            routine,
            "rt_w1s_arena_evac_val",
            [[v_i, i64], [a_s, i64], [a_e, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [ob0, i64, ['tc-load', 'old-bump']],
                    [root_i, i64, [call, "rt_w1s_arena_evac_copy", v_i, a_s, a_e]],
                    [asz, i64, ['-', a_e, a_s]],
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                    [scan, i64, ob0],
                    [to_p, i64, ['tc-load', 'old-bump']]
                ],
                [
                    while,
                    ['u<', scan, to_p],
                    [
                        'let*',
                        [
                            [hdr, i64, [load, i64, ['i64->ptr', scan], 0]],
                            [sub, i64, ['and', hdr, 248]],
                            [totb, i64, [shr, hdr, 8]],
                            [sb, i64, 0],
                            [se, i64, 0]
                        ],
                        [
                            'if',
                            ['==', sub, 8],
                            [progn, ['set!', sb, ['+', scan, 8]], ['set!', se, ['+', scan, 24]]],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', ['and', [shr, 577282360, [shr, sub, 3]], 1], 0],
                                    [progn, ['set!', scan, ['+', scan, totb]], [continue]]
                                ],
                                [
                                    'if',
                                    ['==', sub, 232],
                                    [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, totb]]],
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
                                            ['==', sub, 168],
                                            [progn, ['set!', sb, ['+', scan, 16]], ['set!', se, ['+', scan, 24]]],
                                            [
                                                'if',
                                                ['==', sub, 32],
                                                [progn, ['set!', sb, ['+', scan, 32]], ['set!', se, ['+', scan, totb]]],
                                                [progn, ['set!', sb, ['+', scan, 8]], ['set!', se, ['+', scan, 16]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', scan, ['+', scan, totb]],
                        [
                            while,
                            ['u<', sb, se],
                            [
                                'let*',
                                [[ov, i64, [load, i64, ['i64->ptr', sb], 0]], [tg, i64, ['and', ov, 7]]],
                                [
                                    'if',
                                    ['u<', ['-', tg, 1], 6],
                                    [
                                        'let',
                                        [[obj, i64, ['-', ov, tg]]],
                                        [
                                            'if',
                                            ['u<', ['-', obj, a_s], asz],
                                            [
                                                'let*',
                                                [[op, ptr, ['i64->ptr', obj]], [chdr, i64, [load, i64, op, 0]]],
                                                [
                                                    'if',
                                                    ['!=', ['and', chdr, 1], 0],
                                                    [store, i64, ['i64->ptr', sb], 0, ['or', ['-', chdr, 1], tg]],
                                                    [
                                                        'let',
                                                        [[dp, ptr, ['i64->ptr', to_p]], [ctot, i64, [shr, chdr, 8]]],
                                                        [store, i64, dp, 0, chdr],
                                                        [
                                                            'if',
                                                            ['==', ctot, 24],
                                                            [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                                            [
                                                                'if',
                                                                ['u>=', ctot, 56],
                                                                [
                                                                    'let',
                                                                    [['end', i64, ['-', ctot, 32]], [off, i64, 8]],
                                                                    [
                                                                        while,
                                                                        ['<', off, 'end'],
                                                                        [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], op, off]],
                                                                        [vstore, [vec, i8, 16], dp, ['+', off, 16], [vload, [vec, i8, 16], op, ['+', off, 16]]],
                                                                        ['set!', off, ['+', off, 32]]
                                                                    ],
                                                                    [vstore, [vec, i8, 16], dp, 'end', [vload, [vec, i8, 16], op, 'end']],
                                                                    [vstore, [vec, i8, 16], dp, ['+', 'end', 16], [vload, [vec, i8, 16], op, ['+', 'end', 16]]]
                                                                ],
                                                                [
                                                                    'if',
                                                                    ['==', ctot, 32],
                                                                    [
                                                                        progn,
                                                                        [store, i64, dp, 8, [load, i64, op, 8]],
                                                                        [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], op, 16]]
                                                                    ],
                                                                    [
                                                                        'if',
                                                                        ['==', ctot, 40],
                                                                        [
                                                                            progn,
                                                                            [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                                                            [vstore, [vec, i8, 16], dp, 24, [vload, [vec, i8, 16], op, 24]]
                                                                        ],
                                                                        [
                                                                            'if',
                                                                            ['==', ctot, 48],
                                                                            [
                                                                                progn,
                                                                                [vstore, [vec, i8, 16], dp, 8, [vload, [vec, i8, 16], op, 8]],
                                                                                [vstore, [vec, i8, 16], dp, 24, [vload, [vec, i8, 16], op, 24]],
                                                                                [store, i64, dp, 40, [load, i64, op, 40]]
                                                                            ],
                                                                            ['if', ['==', ctot, 16], [store, i64, dp, 8, [load, i64, op, 8]]]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [store, i64, op, 0, ['or', to_p, 1]],
                                                        [store, i64, ['i64->ptr', sb], 0, ['or', to_p, tg]],
                                                        ['set!', to_p, ['+', to_p, ctot]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['u<', ['-', obj, ns], nsz],
                                                [
                                                    progn,
                                                    [
                                                        'if',
                                                        [
                                                            'or',
                                                            ['==', ['tc-load', 'remset-buf'], 0],
                                                            ['>=', ['tc-load', 'remset-count'], ['tc-load', 'remset-cap']]
                                                        ],
                                                        [
                                                            'if',
                                                            ['==', [call, "rt_w1s_rem_try_grow"], 0],
                                                            [progn, ['call-void', "rt_w1s_arena_evac_abort", v_i, ob0, to_p, a_s, asz], [ret, root_i]]
                                                        ]
                                                    ],
                                                    ['call-void', "rt_rem_slot", sb, ov]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', sb, ['+', sb, 8]]
                        ]
                    ]
                ],
                ['tc-store', 'old-bump', to_p],
                [
                    'let',
                    [[evac_bytes, i64, ['-', to_p, ob0]]],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [
                            'let*',
                            [
                                [cur_hp, i64, ['hp-get']],
                                [sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]],
                                [used, i64, ['if', ['u>', cur_hp, sbhp], ['-', cur_hp, sbhp], 0]],
                                [charge, i64, ['if', ['u>', evac_bytes, used], evac_bytes, used]],
                                [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                            ],
                            [
                                'if',
                                ['u>', charge, mlft],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 336]], 0, 0],
                                    ['call-void', "rt_w1s_fatal_sb_mem"],
                                    [ret, root_i]
                                ]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 336]], 0, ['-', mlft, charge]],
                            [store, i64, ['i64->ptr', ['+', tc, 408]], 0, cur_hp]
                        ]
                    ]
                ],
                ['call-void', "rt_w1s_arena_do_reset", tc, a_s],
                [ret, root_i]
            ]
        ],
        [
            routine,
            "rt_w1s_evac_slots",
            [[p, i64], [hdr, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[sub, i64, ['and', hdr, 248]]],
                ['if', ['==', sub, 8], [ret, ['+', p, 8], ['+', p, 24]]],
                [
                    'if',
                    ['or', ['==', sub, 232], ['==', sub, 32]],
                    [ret, ['+', p, ['if', ['==', sub, 32], 32, 16]], ['+', p, [shr, hdr, 8]]]
                ],
                [
                    'if',
                    ['==', sub, 104],
                    [ret, ['+', p, 16], ['+', ['+', p, 16], [shl, [load, i64, ['i64->ptr', p], 8], 3]]]
                ],
                ['if', ['==', sub, 168], [ret, ['+', p, 16], ['+', p, 24]]],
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
                    [ret, ['+', p, 8], ['+', p, 16]]
                ],
                [ret, p, p]
            ]
        ]
    ].

%% Part 6 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_06() ->
    [
        [
            routine,
            "rt_w1s_evac_unfwd",
            [[w, i64], [a_s, i64], [asz, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['u>=', ['-', tg, 1], 6], [ret]],
                [
                    'let',
                    [[obj, i64, ['-', w, tg]]],
                    ['if', ['u>=', ['-', obj, a_s], asz], [ret]],
                    [
                        'let',
                        [[h, i64, [load, i64, ['i64->ptr', obj], 0]]],
                        ['if', ['==', ['and', h, 1], 0], [ret]],
                        [store, i64, ['i64->ptr', obj], 0, [load, i64, ['i64->ptr', ['-', h, 1]], 0]],
                        [store, i64, ['i64->ptr', ['-', h, 1]], 0, obj]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_evac_abort",
            [[v_i, i64], [ob0, i64], [to_p, i64], [a_s, i64], [asz, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_w1s_evac_unfwd", v_i, a_s, asz],
            [
                'let',
                [[scan, i64, ob0]],
                [
                    while,
                    ['u<', scan, to_p],
                    [
                        'let',
                        [[o, i64, [load, i64, ['i64->ptr', scan], 0]]],
                        ['if', ['u>=', ['-', o, a_s], asz], [break]],
                        [
                            'let',
                            [[hdr, i64, [load, i64, ['i64->ptr', o], 0]]],
                            [
                                'let-mv',
                                [[sb, i64], [se, i64]],
                                [call, "rt_w1s_evac_slots", o, hdr],
                                [
                                    'let',
                                    [[sp, i64, sb]],
                                    [
                                        while,
                                        ['u<', sp, se],
                                        ['call-void', "rt_w1s_evac_unfwd", [load, i64, ['i64->ptr', sp], 0], a_s, asz],
                                        ['set!', sp, ['+', sp, 8]]
                                    ]
                                ]
                            ],
                            ['set!', scan, ['+', scan, [shr, hdr, 8]]]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[cnt, i64, ['tc-load', 'remset-count']], [rbuf, i64, ['tc-load', 'remset-buf']]],
                [
                    while,
                    [
                        'and',
                        ['>', cnt, 0],
                        ['u<', ['-', [loadx, i64, ['i64->ptr', rbuf], ['-', cnt, 1], 8, 0], ob0], ['-', to_p, ob0]]
                    ],
                    ['set!', cnt, ['-', cnt, 1]]
                ],
                ['tc-store', 'remset-count', cnt]
            ],
            ['if', ['u>', to_p, ob0], [memset, ['i64->ptr', ob0], [trunc, i8, 0], ['-', to_p, ob0]]],
            ['tc-store', 'old-bump', ob0],
            [tailcall, "rt_gc_oom"]
        ],
        [
            routine,
            "rt_w1s_remset_ptr_obj_p",
            [[from, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [rcnt, i64, ['tc-load', 'remset-count']],
                    [rbuf, i64, ['tc-load', 'remset-buf']],
                    [ri, i64, from],
                    [wi, i64, from],
                    [found, i64, 0]
                ],
                ['if', ['or', ['==', rbuf, 0], ['>=', from, rcnt]], [ret, 0]],
                [
                    while,
                    ['<', ri, rcnt],
                    [
                        'let',
                        [[e, i64, [loadx, i64, ['i64->ptr', rbuf], ri, 8, 0]], [keep, i64, 1]],
                        [
                            'if',
                            ['!=', ['and', e, 1], 0],
                            [
                                'let*',
                                [[hdr, i64, [load, i64, ['i64->ptr', ['-', e, 1]], 0]], [sub, i64, ['and', hdr, 248]]],
                                [
                                    'if',
                                    ['==', ['and', hdr, 1], 0],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', sub, 8],
                                            ['==', sub, 24],
                                            ['==', sub, 32],
                                            ['==', sub, 40],
                                            ['==', sub, 64],
                                            ['==', sub, 104],
                                            ['==', sub, 120],
                                            ['==', sub, 152],
                                            ['==', sub, 168],
                                            ['==', sub, 176],
                                            ['==', sub, 200],
                                            ['==', sub, 232]
                                        ],
                                        ['set!', found, 1],
                                        ['set!', keep, 0]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', keep, 0],
                            [progn, [storex, i64, ['i64->ptr', rbuf], wi, 8, 0, e], ['set!', wi, ['+', wi, 1]]]
                        ]
                    ],
                    ['set!', ri, ['+', ri, 1]]
                ],
                ['tc-store', 'remset-count', wi],
                [ret, found]
            ]
        ],
        [
            routine,
            "rt_arena_exit_mv",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[depth, i64, ['tc-load', 'arena-depth']]],
                ['if', ['==', depth, 0], [ret]],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [new_depth, i64, ['-', depth, 1]],
                        [arr, i64, ['+', tc, 63424]],
                        [
                            new_abase,
                            i64,
                            [
                                'if',
                                ['==', new_depth, 0],
                                0,
                                [load, i64, ['i64->ptr', ['+', arr, [shl, ['-', new_depth, 1], 5]]], 0]
                            ]
                        ]
                    ],
                    ['tc-store', 'arena-depth', new_depth],
                    ['tc-store', 'arena-base', new_abase],
                    [
                        'if',
                        ['>', new_depth, 0],
                        [
                            'let',
                            [[outer, i64, ['+', arr, [shl, ['-', new_depth, 1], 5]]]],
                            ['tc-store', 'arena-epoch', [loadx, i64, ['i64->ptr', ['+', tc, 72192]], new_depth, 8, 0]],
                            [store, i64, ['i64->ptr', outer], 16, ['or', [load, i64, ['i64->ptr', outer], 16], 1]],
                            [ret]
                        ],
                        [tailcall, "rt_w1s_nursery_shrink"]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_reset_ret",
            [[v, val], [tc, i64], [saved_hp, i64]],
            '->',
            [val],
            ['call-void', "rt_w1s_arena_do_reset", tc, saved_hp],
            [
                'if',
                [
                    'and',
                    ['==', ['tc-load', 'arena-depth'], 0],
                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                    ['!=', ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 4611686018427387904], 0]
                ],
                [tailcall, "rt_w1s_arena_shrink_ret", v]
            ],
            [ret, v]
        ]
    ].

%% Part 7 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_07() ->
    [
        [
            routine,
            "rt_w1s_arena_exit_evac",
            [[v, val], [saved_hp, i64], [cur_hp, i64], [new_depth, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [arr, i64, ['+', tc, 63424]],
                    [max_need, i64, ['-', cur_hp, saved_hp]],
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [os, i64, ['tc-load', 'old-start']]
                ],
                [
                    'if',
                    ['==', os, 0],
                    [
                        'let*',
                        [[alt_s, i64, ['tc-load', 'old-alt-start']], [alt_e, i64, ['tc-load', 'old-alt-end']]],
                        [
                            'if',
                            ['!=', ['and', alt_s, 1], 0],
                            ['call-void', "rt_w1s_ring_leave", 0, 0],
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
                            'let*',
                            [
                                [init_need, i64, ['if', ['and', ['>', mcap, 0], ['u>', max_need, mcap]], mcap, max_need]],
                                [isz, i64, [call, "rt_w1s_old_init_sz", init_need, ['tc-load', 'nursery-size']]]
                            ],
                            ['if', ['==', [call, "rt_w1s_old_try_init", isz], 0], [progn, ['call-void', "rt_gc_oom"], [ret, v]]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [os2, i64, ['tc-load', 'old-start']],
                        [oe2, i64, ['tc-load', 'old-end']],
                        [lim_oe, i64, ['if', ['and', ['>', mcap, 0], ['u>', ['-', oe2, os2], mcap]], ['+', os2, mcap], oe2]]
                    ],
                    [
                        'if',
                        ['u>', ['+', ['tc-load', 'old-bump'], max_need], lim_oe],
                        [
                            'let',
                            [[kept, val, v]],
                            [
                                'if',
                                ['==', ['tc-load', sandbox], 2],
                                [
                                    'let',
                                    [[sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                    [
                                        'if',
                                        ['u>', cur_hp, sbhp],
                                        [
                                            'let',
                                            [[recl, i64, ['-', cur_hp, sbhp]], [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]],
                                            [
                                                'if',
                                                ['u>', recl, mlft],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', ['+', tc, 336]], 0, 0],
                                                    ['call-void', "rt_w1s_fatal_sb_mem"],
                                                    [ret, kept]
                                                ]
                                            ],
                                            [store, i64, ['i64->ptr', ['+', tc, 336]], 0, ['-', mlft, recl]],
                                            [store, i64, ['i64->ptr', ['+', tc, 408]], 0, cur_hp]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[orig_hl, i64, [load, i64, ['i64->ptr', ['+', tc, 368]], 0]]],
                                        ['if', ['!=', orig_hl, 0], ['hl-set', orig_hl]]
                                    ]
                                ]
                            ],
                            ['tc-store', 'is-major', 1],
                            ['call-void', "rt_gc_entry"],
                            [
                                'if',
                                ['==', ['tc-load', sandbox], 2],
                                [
                                    'let*',
                                    [
                                        [nhp, i64, ['hp-get']],
                                        [nhl, i64, ['hl-get']],
                                        [mlft2, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]],
                                        [avail2, i64, ['if', ['u>=', nhl, nhp], ['-', nhl, nhp], 0]]
                                    ],
                                    [store, i64, ['i64->ptr', ['+', tc, 368]], 0, nhl],
                                    [store, i64, ['i64->ptr', ['+', tc, 408]], 0, nhp],
                                    [store, i64, ['i64->ptr', ['+', tc, 416]], 0, nhp],
                                    ['if', ['u<', mlft2, avail2], ['hl-set', ['+', nhp, mlft2]]]
                                ]
                            ],
                            [ret, kept]
                        ]
                    ],
                    [
                        'let',
                        [[evac_v, i64, [call, "rt_w1s_arena_evac_val", ['val->i64', v], saved_hp, cur_hp]]],
                        [
                            'if',
                            ['>', new_depth, 0],
                            [
                                'let',
                                [[outer, i64, ['+', arr, [shl, ['-', new_depth, 1], 5]]]],
                                [store, i64, ['i64->ptr', outer], 16, ['or', [load, i64, ['i64->ptr', outer], 16], 1]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                    ['!=', ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 4611686018427387904], 0]
                                ],
                                [tailcall, "rt_w1s_arena_shrink_ret", ['i64->val', evac_v]]
                            ]
                        ],
                        [ret, ['i64->val', evac_v]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_exit_remchk",
            [[v, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [depth, i64, ['tc-load', 'arena-depth']],
                    [tc, i64, ['tc-load', base]],
                    [new_depth, i64, ['-', depth, 1]],
                    [arr, i64, ['+', tc, 63424]],
                    [ent, i64, ['+', arr, [shl, new_depth, 5]]],
                    [saved_hp, i64, [load, i64, ['i64->ptr', ent], 0]],
                    [saved_ep, i64, [load, i64, ['i64->ptr', ent], 8]],
                    [cur_hp, i64, ['hp-get']]
                ],
                [
                    'if',
                    ['!=', [call, "rt_w1s_remset_ptr_obj_p", [shr, saved_ep, 32]], 0],
                    [progn, ['call-void', "rt_arena_exit_mv"], [ret, v]]
                ],
                [
                    'let',
                    [
                        [
                            new_abase,
                            i64,
                            [
                                'if',
                                ['==', new_depth, 0],
                                0,
                                [load, i64, ['i64->ptr', ['+', arr, [shl, ['-', new_depth, 1], 5]]], 0]
                            ]
                        ]
                    ],
                    ['tc-store', 'arena-depth', new_depth],
                    ['tc-store', 'arena-base', new_abase],
                    [
                        'if',
                        ['>', new_depth, 0],
                        ['tc-store', 'arena-epoch', [loadx, i64, ['i64->ptr', ['+', tc, 72192]], new_depth, 8, 0]]
                    ]
                ],
                [
                    'let*',
                    [[vw, i64, ['val->i64', v]], [tg, i64, ['and', vw, 7]]],
                    [
                        'if',
                        ['and', ['u<', ['-', tg, 1], 6], ['u<', ['-', ['-', vw, tg], saved_hp], ['-', cur_hp, saved_hp]]],
                        [tailcall, "rt_w1s_arena_exit_evac", v, saved_hp, cur_hp, new_depth]
                    ]
                ],
                ['call-void', "rt_w1s_arena_do_reset", tc, saved_hp],
                [
                    'if',
                    [
                        'and',
                        ['==', new_depth, 0],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 4611686018427387904], 0]
                    ],
                    [tailcall, "rt_w1s_arena_shrink_ret", v]
                ],
                [ret, v]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_exit_dirty",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [depth, i64, ['tc-load', 'arena-depth']],
                    [tc, i64, ['tc-load', base]],
                    [new_depth, i64, ['-', depth, 1]],
                    [ent, i64, ['+', ['+', tc, 63424], [shl, new_depth, 5]]]
                ],
                ['tc-store', 'arena-depth', new_depth],
                [
                    'if',
                    ['>', new_depth, 0],
                    [
                        'let',
                        [[outer, i64, ['-', ent, 32]]],
                        ['tc-store', 'arena-base', [load, i64, ['i64->ptr', outer], 0]],
                        ['tc-store', 'arena-epoch', [loadx, i64, ['i64->ptr', ['+', tc, 72192]], new_depth, 8, 0]],
                        [store, i64, ['i64->ptr', outer], 16, ['or', [load, i64, ['i64->ptr', outer], 16], 1]],
                        [ret, v]
                    ]
                ],
                ['tc-store', 'arena-base', 0],
                [
                    'if',
                    [
                        'or',
                        [
                            'and',
                            ['!=', ['tc-load', sandbox], 2],
                            ['u<', ['+', ['tc-load', 'nursery-start'], ['tc-load', 'nursery-size']], ['tc-load', 'nursery-end']]
                        ],
                        [
                            'and',
                            ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                            ['!=', ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 4611686018427387904], 0]
                        ]
                    ],
                    [tailcall, "rt_w1s_arena_shrink_ret", v]
                ],
                [ret, v]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_shrink_ret",
            [[v, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_nursery_shrink"],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'and',
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 4611686018427387904], 0],
                        ['==', [load, i64, ['i64->ptr', ['+', tc, 122904]], 0], 0],
                        ['or', ['==', ['tc-load', sandbox], 0], ['==', ['tc-load', sandbox], 3]]
                    ],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 123000]], 0, -1],
                        ['call-void', "rt_gc_entry"],
                        [store, i64, ['i64->ptr', ['+', tc, 123000]], 0, 0]
                    ]
                ]
            ],
            [ret, v]
        ]
    ].

%% Part 8 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_08() ->
    [
        [
            routine,
            "rt_arena_exit",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[depth, i64, ['tc-load', 'arena-depth']]],
                ['if', ['!=', depth, 1], [tailcall, "rt_w1s_arena_exit_nest", v]],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [ent, i64, ['+', tc, 63424]],
                        [flags, i64, [load, i64, ['i64->ptr', ent], 16]]
                    ],
                    ['if', ['!=', ['and', flags, 1], 0], [tailcall, "rt_w1s_arena_exit_dirty", v]],
                    [
                        'if',
                        [
                            '!=',
                            ['and', [load, i64, ['i64->ptr', ent], 8], 4294967295],
                            ['and', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], 4294967295]
                        ],
                        [tailcall, "rt_w1s_arena_exit_dirty", v]
                    ],
                    [
                        'let',
                        [[saved_hp, i64, [load, i64, ['i64->ptr', ent], 0]], [cur_hp, i64, ['hp-get']]],
                        ['if', ['u<=', cur_hp, saved_hp], [tailcall, "rt_w1s_arena_exit_dirty", v]],
                        ['tc-store', 'mv-roots', 0, [nil]],
                        ['tc-store', 'mv-roots', 1, [nil]],
                        ['tc-store', 'mv-roots', 2, [nil]],
                        ['tc-store', 'mv-roots', 3, [nil]],
                        ['if', ['!=', ['and', flags, 2], 0], [tailcall, "rt_w1s_arena_exit_remchk", v]],
                        ['let', [[z, i64, ['-', depth, 1]]], ['tc-store', 'arena-depth', z], ['tc-store', 'arena-base', z]],
                        [
                            'let*',
                            [[vw, i64, ['val->i64', v]], [tg, i64, ['and', vw, 7]]],
                            [
                                'if',
                                ['and', ['u<', ['-', tg, 1], 6], ['u<', ['-', ['-', vw, tg], saved_hp], ['-', cur_hp, saved_hp]]],
                                [tailcall, "rt_w1s_arena_exit_evac", v, saved_hp, cur_hp, 0]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['!=', [load, i64, ['i64->ptr', ['+', tc, 69720]], 0], 0], ['==', ['tc-load', sandbox], 2]],
                            [tailcall, "rt_w1s_arena_reset_ret", v, tc, saved_hp]
                        ],
                        ['hp-set', saved_hp],
                        [
                            'if',
                            [
                                'or',
                                ['u<', ['+', ['tc-load', 'nursery-start'], ['tc-load', 'nursery-size']], ['tc-load', 'nursery-end']],
                                [
                                    'and',
                                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                    ['!=', ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 4611686018427387904], 0]
                                ]
                            ],
                            [tailcall, "rt_w1s_arena_shrink_ret", v]
                        ],
                        [ret, v]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_arena_exit_nest",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[depth, i64, ['tc-load', 'arena-depth']]],
                ['if', ['==', depth, 0], [ret, v]],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [new_depth, i64, ['-', depth, 1]],
                        [ent, i64, ['+', ['+', tc, 63424], [shl, new_depth, 5]]],
                        [flags, i64, [load, i64, ['i64->ptr', ent], 16]]
                    ],
                    ['if', ['!=', ['and', flags, 1], 0], [tailcall, "rt_w1s_arena_exit_dirty", v]],
                    [
                        'if',
                        [
                            '!=',
                            ['and', [load, i64, ['i64->ptr', ent], 8], 4294967295],
                            ['and', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], 4294967295]
                        ],
                        [tailcall, "rt_w1s_arena_exit_dirty", v]
                    ],
                    [
                        'let',
                        [[saved_hp, i64, [load, i64, ['i64->ptr', ent], 0]], [cur_hp, i64, ['hp-get']]],
                        ['if', ['u<=', cur_hp, saved_hp], [tailcall, "rt_w1s_arena_exit_dirty", v]],
                        ['tc-store', 'mv-roots', 0, [nil]],
                        ['tc-store', 'mv-roots', 1, [nil]],
                        ['tc-store', 'mv-roots', 2, [nil]],
                        ['tc-store', 'mv-roots', 3, [nil]],
                        ['if', ['!=', ['and', flags, 2], 0], [tailcall, "rt_w1s_arena_exit_remchk", v]],
                        ['tc-store', 'arena-depth', new_depth],
                        ['tc-store', 'arena-base', [load, i64, ['i64->ptr', ['-', ent, 32]], 0]],
                        ['tc-store', 'arena-epoch', [loadx, i64, ['i64->ptr', ['+', tc, 72192]], new_depth, 8, 0]],
                        [
                            'let*',
                            [[vw, i64, ['val->i64', v]], [tg, i64, ['and', vw, 7]]],
                            [
                                'if',
                                ['and', ['u<', ['-', tg, 1], 6], ['u<', ['-', ['-', vw, tg], saved_hp], ['-', cur_hp, saved_hp]]],
                                [tailcall, "rt_w1s_arena_exit_evac", v, saved_hp, cur_hp, new_depth]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['!=', [load, i64, ['i64->ptr', ['+', tc, 69720]], 0], 0], ['==', ['tc-load', sandbox], 2]],
                            [tailcall, "rt_w1s_arena_reset_ret", v, tc, saved_hp]
                        ],
                        ['hp-set', saved_hp],
                        [ret, v]
                    ]
                ]
            ]
        ]
    ].

%% Per-TC hold table: [capacity, length], dense [mapping | mark] words, then 2*capacity buckets.
%% Buckets are dense indices plus one, never addresses or owning references. Capacity is a power of two.
% local
xa_air_rt_w1s_sbin_routines() ->
    [
        [
            routine,
            "rt_w1s_sbin_bytes",
            [[cap, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[pgmask, i64, ['if', ['==', ['arch-id'], 1], 16383, 4095]]],
                [ret, ['and', ['+', ['+', 16, ['*', cap, 24]], pgmask], ['xor', pgmask, -1]]]
            ]
        ],
        [
            routine,
            "rt_w1s_sbin_slot",
            [[tab, i64], [m, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [cap, i64, [load, i64, ['i64->ptr', tab], 0]],
                    [ep, ptr, ['i64->ptr', ['+', tab, 16]]],
                    [buckets, i64, ['+', ['+', tab, 16], [shl, cap, 3]]],
                    [mask, i64, ['-', [shl, cap, 1], 1]],
                    [i, i64, ['and', [shr, ['*', [shr, m, 12], -7046029254386353131], 32], mask]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [[slot, i64, ['+', buckets, [shl, i, 3]]], [entry, i64, [load, i64, ['i64->ptr', slot], 0]]],
                        [
                            'if',
                            ['or', ['==', entry, 0], ['==', ['and', [loadx, i64, ep, ['-', entry, 1], 8, 0], -2], m]],
                            [ret, slot]
                        ]
                    ],
                    ['set!', i, ['and', ['+', i, 1], mask]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w1s_sbin_reindex",
            [[tab, i64], [len, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [[cap, i64, [load, i64, ['i64->ptr', tab], 0]], [ep, i64, ['+', tab, 16]], [i, i64, 0]],
                [memset, ['i64->ptr', ['+', ep, [shl, cap, 3]]], [trunc, i8, 0], [shl, cap, 4]],
                [
                    while,
                    ['<', i, len],
                    [
                        'let*',
                        [
                            [m, i64, ['and', [loadx, i64, ['i64->ptr', ep], i, 8, 0], -2]],
                            [slot, i64, [call, "rt_w1s_sbin_slot", tab, m]]
                        ],
                        [store, i64, ['i64->ptr', slot], 0, ['+', i, 1]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_sbin_mark_in",
            [[tab, i64], [m, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [[slot, i64, [call, "rt_w1s_sbin_slot", tab, m]], [entry, i64, [load, i64, ['i64->ptr', slot], 0]]],
                [
                    'if',
                    ['!=', entry, 0],
                    [storex, i64, ['i64->ptr', ['+', tab, 16]], ['-', entry, 1], 8, 0, ['or', m, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_sbin_mark",
            [[m, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 69648]], 0]]],
                ['if', ['!=', tab, 0], ['call-void', "rt_w1s_sbin_mark_in", tab, m]]
            ]
        ],
        [
            routine,
            "rt_w1s_sbin_sweep",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69648]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let*',
                    [
                        [len, i64, [load, i64, ['i64->ptr', tab], 8]],
                        [ep, i64, ['+', tab, 16]],
                        [sb, i64, ['tc-load', sandbox]],
                        [
                            can_pool,
                            b1,
                            [
                                'and',
                                ['==', [call, "rt_w1s_max_heap_cap"], 0],
                                ['!=', sb, 1],
                                ['!=', sb, 2],
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                ['u>=', ['tc-load', 'nursery-size'], 1048576]
                            ]
                        ],
                        [i, i64, 0],
                        [w, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, len],
                        [
                            'let',
                            [[marked, i64, [loadx, i64, ['i64->ptr', ep], i, 8, 0]]],
                            [
                                'if',
                                ['!=', ['and', marked, 1], 0],
                                [progn, [storex, i64, ['i64->ptr', ep], w, 8, 0, ['and', marked, -2]], ['set!', w, ['+', w, 1]]],
                                [
                                    'if',
                                    can_pool,
                                    [
                                        'if',
                                        ['==', [xadd, i64, ['i64->ptr', marked], 8, -1], 1],
                                        ['call-void', "rt_w1s_slab_pool_put", marked, [load, i64, ['i64->ptr', marked], 0]]
                                    ],
                                    ['call-void', "rt_w1s_los_drop", marked]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'if',
                        ['==', w, 0],
                        [
                            'let',
                            [[tbytes, i64, [call, "rt_w1s_sbin_bytes", [load, i64, ['i64->ptr', tab], 0]]]],
                            [store, i64, ['i64->ptr', ['+', tc, 69648]], 0, 0],
                            [
                                impl,
                                [apple, ['call-void', "rt_pal_munmap_raw", tab, tbytes]],
                                [portable, ['sys-void', munmap, tab, tbytes]]
                            ]
                        ],
                        [
                            progn,
                            [store, i64, ['i64->ptr', tab], 8, w],
                            ['if', ['!=', w, len], ['call-void', "rt_w1s_sbin_reindex", tab, w]]
                        ]
                    ]
                ]
            ],
            [store, i64, ['i64->ptr', ['+', tc, 69704]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69712]], 0, 0]
        ]
    ].

%% Bounded process-wide large-slab reuse pool (Part 1: TTAS lock, exact-size LIFO pop, and full drain).
%% Layout of rt_slab_pool (536 B): [0]=lock, [8]=cnt (0..32), [16]=total_bytes (<= 33816576), [24+16*i]={addr, bytes}.
% local
xa_air_rt_w1s_slab_pool_part_1() ->
    [
        [
            routine,
            "rt_w1s_slab_pool_lock",
            [[p, ptr]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    'linux-kernel',
                    [
                        while,
                        ['!=', [xchg, i64, p, 0, 1], 0],
                        [
                            'let',
                            [[s, i64, 0]],
                            [
                                while,
                                ['!=', ['load-acq', i64, p, 0], 0],
                                [
                                    'if',
                                    ['<', s, 64],
                                    [progn, ['spin-hint'], ['set!', s, ['+', s, 1]]],
                                    [progn, ['sys-void', sched_yield], ['set!', s, 0]]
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
            "rt_w1s_slab_pool_get",
            [[bytes, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    'linux-kernel',
                    ['if', ['or', ['u<', bytes, 262144], ['u>', bytes, 16793600]], [ret, 0]],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ['sym-addr', "rt_slab_pool"]]]],
                        ['if', ['==', ['load-acq', i64, p, 8], 0], [ret, 0]],
                        ['if', ['!=', [xchg, i64, p, 0, 1], 0], ['call-void', "rt_w1s_slab_pool_lock", p]],
                        [
                            'let*',
                            [[cnt, i64, [load, i64, p, 8]], [i, i64, ['-', cnt, 1]], [found, i64, 0]],
                            [
                                while,
                                ['>=', i, 0],
                                [
                                    'let',
                                    [[off, i64, ['+', 24, [shl, i, 4]]]],
                                    [
                                        'if',
                                        ['==', [load, i64, p, ['+', off, 8]], bytes],
                                        [
                                            'let',
                                            [[last, i64, ['-', cnt, 1]]],
                                            ['set!', found, [load, i64, p, off]],
                                            [
                                                'if',
                                                ['!=', i, last],
                                                [
                                                    'let',
                                                    [[loff, i64, ['+', 24, [shl, last, 4]]]],
                                                    [store, i64, p, off, [load, i64, p, loff]],
                                                    [store, i64, p, ['+', off, 8], [load, i64, p, ['+', loff, 8]]]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [[loff2, i64, ['+', 24, [shl, last, 4]]]],
                                                [store, i64, p, loff2, 0],
                                                [store, i64, p, ['+', loff2, 8], 0]
                                            ],
                                            [store, i64, p, 8, last],
                                            [store, i64, p, 16, ['-', [load, i64, p, 16], bytes]],
                                            [break]
                                        ]
                                    ]
                                ],
                                ['set!', i, ['-', i, 1]]
                            ],
                            ['store-rel', i64, p, 0, 0],
                            [ret, found]
                        ]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_w1s_slab_pool_drain",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    'linux-kernel',
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ['sym-addr', "rt_slab_pool"]]]],
                        ['if', ['==', ['load-acq', i64, p, 8], 0], [ret]],
                        [
                            'let',
                            [[ev, ptr, [alloca, 512]], [ev_n, i64, 0]],
                            ['if', ['!=', [xchg, i64, p, 0, 1], 0], ['call-void', "rt_w1s_slab_pool_lock", p]],
                            [
                                'let',
                                [[cnt, i64, [load, i64, p, 8]], [i, i64, 0]],
                                [
                                    while,
                                    ['<', i, cnt],
                                    [
                                        'let',
                                        [[off, i64, ['+', 24, [shl, i, 4]]], [eoff, i64, [shl, i, 4]]],
                                        [store, i64, ev, eoff, [load, i64, p, off]],
                                        [store, i64, ev, ['+', eoff, 8], [load, i64, p, ['+', off, 8]]],
                                        [store, i64, p, off, 0],
                                        [store, i64, p, ['+', off, 8], 0]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['set!', ev_n, cnt],
                                [store, i64, p, 8, 0],
                                [store, i64, p, 16, 0]
                            ],
                            ['store-rel', i64, p, 0, 0],
                            [
                                'let',
                                [[j, i64, 0]],
                                [
                                    while,
                                    ['<', j, ev_n],
                                    [
                                        'let',
                                        [[eoff, i64, [shl, j, 4]]],
                                        ['sys-void', munmap, [load, i64, ev, eoff], [load, i64, ev, ['+', eoff, 8]]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Bounded process-wide large-slab reuse pool (Part 2: metadata-scrubbing push with FIFO eviction outside the lock).
% local
xa_air_rt_w1s_slab_pool_part_2() ->
    [
        [
            routine,
            "rt_w1s_slab_pool_put",
            [[m, i64], [bytes, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    'linux-kernel',
                    [
                        'let*',
                        [
                            [mp, ptr, ['i64->ptr', m]],
                            [hdr, i64, [load, i64, mp, 16]],
                            [semi, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_semi_size"]], 0]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['u>=', bytes, 262144],
                                ['u<=', bytes, 16793600],
                                ['or', ['<=', semi, 0], ['u>=', semi, 1048576]],
                                ['!=', ['and', hdr, 4], 0]
                            ],
                            [
                                progn,
                                [
                                    'let',
                                    [[old_totb, i64, [shr, hdr, 8]]],
                                    [
                                        'if',
                                        ['and', ['u>=', old_totb, 16], ['u<=', old_totb, ['-', bytes, 24]]],
                                        [store, i64, mp, ['+', old_totb, 16], 0]
                                    ]
                                ],
                                [store, i64, mp, 0, 0],
                                [store, i64, mp, 8, 0],
                                [store, i64, mp, 16, 0],
                                [store, i64, mp, 24, 0],
                                [
                                    'let',
                                    [[p, ptr, ['i64->ptr', ['sym-addr', "rt_slab_pool"]]], [ev, ptr, [alloca, 512]], [ev_n, i64, 0]],
                                    ['if', ['!=', [xchg, i64, p, 0, 1], 0], ['call-void', "rt_w1s_slab_pool_lock", p]],
                                    [
                                        'let*',
                                        [
                                            [old_cnt, i64, [load, i64, p, 8]],
                                            [cnt, i64, old_cnt],
                                            [tot, i64, [load, i64, p, 16]],
                                            [drop, i64, 0]
                                        ],
                                        [
                                            while,
                                            ['and', ['<', drop, cnt], ['or', ['>=', ['-', cnt, drop], 32], ['u>', ['+', tot, bytes], 33816576]]],
                                            [
                                                'let*',
                                                [
                                                    [doff, i64, ['+', 24, [shl, drop, 4]]],
                                                    [ea, i64, [load, i64, p, doff]],
                                                    [eb, i64, [load, i64, p, ['+', doff, 8]]],
                                                    [eoff, i64, [shl, ev_n, 4]]
                                                ],
                                                [store, i64, ev, eoff, ea],
                                                [store, i64, ev, ['+', eoff, 8], eb],
                                                ['set!', tot, ['-', tot, eb]],
                                                ['set!', ev_n, ['+', ev_n, 1]],
                                                ['set!', drop, ['+', drop, 1]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['>', drop, 0],
                                            [
                                                'let',
                                                [['rem', i64, ['-', cnt, drop]], [k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, 'rem'],
                                                    [
                                                        'let',
                                                        [[src, i64, ['+', 24, [shl, ['+', k, drop], 4]]], [dst, i64, ['+', 24, [shl, k, 4]]]],
                                                        [store, i64, p, dst, [load, i64, p, src]],
                                                        [store, i64, p, ['+', dst, 8], [load, i64, p, ['+', src, 8]]]
                                                    ],
                                                    ['set!', k, ['+', k, 1]]
                                                ],
                                                ['set!', cnt, 'rem']
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[woff, i64, ['+', 24, [shl, cnt, 4]]]],
                                            [store, i64, p, woff, m],
                                            [store, i64, p, ['+', woff, 8], bytes]
                                        ],
                                        ['set!', cnt, ['+', cnt, 1]],
                                        [
                                            'if',
                                            ['>', drop, 0],
                                            [
                                                'let',
                                                [[z, i64, cnt]],
                                                [
                                                    while,
                                                    ['<', z, old_cnt],
                                                    [
                                                        'let',
                                                        [[zoff, i64, ['+', 24, [shl, z, 4]]]],
                                                        [store, i64, p, zoff, 0],
                                                        [store, i64, p, ['+', zoff, 8], 0]
                                                    ],
                                                    ['set!', z, ['+', z, 1]]
                                                ]
                                            ]
                                        ],
                                        [store, i64, p, 8, cnt],
                                        [store, i64, p, 16, ['+', tot, bytes]]
                                    ],
                                    ['store-rel', i64, p, 0, 0],
                                    [
                                        'let',
                                        [[j, i64, 0]],
                                        [
                                            while,
                                            ['<', j, ev_n],
                                            [
                                                'let',
                                                [[eoff, i64, [shl, j, 4]]],
                                                ['sys-void', munmap, [load, i64, ev, eoff], [load, i64, ev, ['+', eoff, 8]]]
                                            ],
                                            ['set!', j, ['+', j, 1]]
                                        ]
                                    ],
                                    [ret]
                                ]
                            ]
                        ]
                    ],
                    ['sys-void', munmap, m, bytes]
                ],
                [apple, ['call-void', "rt_pal_munmap_raw", m, bytes]],
                [portable, ['sys-void', munmap, m, bytes]]
            ]
        ],
        [
            routine,
            "rt_w1s_slab_leaf_bytes",
            [[need, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['u<=', need, 1064960], [ret, 1064960]],
            ['if', ['u<=', need, 2113536], [ret, 2113536]],
            ['if', ['u<=', need, 4210688], [ret, 4210688]],
            ['if', ['u<=', need, 8404992], [ret, 8404992]],
            ['if', ['u<=', need, 16793600], [ret, 16793600]],
            [tailcall, "rt_w1s_los_map_bytes", need]
        ],
        [
            routine,
            "rt_w1s_worker_slab_alloc",
            [[totb, i64], [sub, i64], [n, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                impl,
                [
                    'linux-kernel',
                    [
                        'let',
                        [[tc, i64, ['tc-load', base]], [sb, i64, ['tc-load', sandbox]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['tc-load', 'non-main'], 2],
                                ['u<', totb, 1048576],
                                ['u>', totb, 16777232],
                                ['!=', ['tc-load', 'arena-base'], 0],
                                ['!=', ['tc-load', 'arena-depth'], 0],
                                ['==', sb, 1],
                                ['==', sb, 2],
                                ['>', [call, "rt_w1s_max_heap_cap"], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                ['u<', ['tc-load', 'nursery-size'], 1048576],
                                ['u>=', [load, i64, ['i64->ptr', ['+', tc, 69704]], 0], 16777216]
                            ],
                            [ret, 0, 0]
                        ],
                        [
                            'let*',
                            [
                                [bytes, i64, [call, "rt_w1s_slab_leaf_bytes", ['+', totb, 24]]],
                                [cached, i64, [call, "rt_w1s_slab_pool_get", bytes]],
                                [fresh, i64, ['if', ['!=', cached, 0], 0, 1]],
                                [m, i64, ['if', ['!=', cached, 0], cached, [sys, mmap, 0, bytes, 3, 34, -1, 0]]]
                            ],
                            [
                                'if',
                                ['or', ['<=', m, 0], ['u>', m, -4096]],
                                [progn, ['call-void', "rt_w1s_slab_pool_drain"], ['set!', m, [sys, mmap, 0, bytes, 3, 34, -1, 0]]]
                            ],
                            ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0, 0]],
                            [
                                'let',
                                [[mp, ptr, ['i64->ptr', m]]],
                                [store, i64, mp, 0, bytes],
                                [store, i64, mp, 8, 1],
                                [store, i64, mp, 16, ['or', [shl, totb, 8], ['or', sub, 4]]],
                                [store, i64, mp, 24, n],
                                [store, i64, mp, ['+', totb, 16], 0],
                                [
                                    'if',
                                    ['==', [call, "rt_w1s_los_reg", tc, m, totb, 0], 0],
                                    [progn, ['sys-void', munmap, m, bytes], [ret, 0, 0]]
                                ],
                                [ret, ['+', m, 16], fresh]
                            ]
                        ]
                    ]
                ],
                [portable, [ret, 0, 0]]
            ]
        ]
    ].

%% Non-moving Large-Object Space (LOS) promotion helpers for pointer-free leaves (>= 256 KiB): slabs use the exact
%% xf-leaf layout ([bytes, refcnt, hdr|4, payload..., freeze_memo=0]) tracked in TC+69648 so major GC marks in O(1)
%% without copying, minor GC skips them, actor spawn/send shares them zero-copy, and actor/lib teardown frees them.
% local
xa_air_rt_w1s_los_routines() ->
    [
        [
            routine,
            "rt_w1s_los_map_bytes",
            [[need, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[mask, i64, ['if', ['==', ['arch-id'], 1], 16383, 4095]]],
                [ret, ['and', ['+', need, mask], ['xor', mask, -1]]]
            ]
        ],
        [
            routine,
            "rt_w1s_los_reg",
            [[tc, i64], [m, i64], [totb, i64], [is_maj, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69648]], 0]],
                    [cap, i64, ['if', ['==', tab, 0], 0, [load, i64, ['i64->ptr', tab], 0]]],
                    [len, i64, ['if', ['==', tab, 0], 0, [load, i64, ['i64->ptr', tab], 8]]]
                ],
                [
                    'if',
                    ['or', ['==', tab, 0], ['>=', len, cap]],
                    [
                        'let*',
                        [
                            [ncap, i64, ['if', ['==', cap, 0], 128, [shl, cap, 1]]],
                            [tsz, i64, [call, "rt_w1s_sbin_bytes", ncap]],
                            [ntab, i64, [sys, mmap, 0, tsz, 3, 34, -1, 0]]
                        ],
                        ['if', ['or', ['<=', ntab, 0], ['u>', ntab, -4096]], [ret, 0]],
                        [store, i64, ['i64->ptr', ntab], 0, ncap],
                        [store, i64, ['i64->ptr', ntab], 8, len],
                        [
                            'if',
                            ['!=', tab, 0],
                            [
                                progn,
                                [memcpy, ['i64->ptr', ['+', ntab, 16]], ['i64->ptr', ['+', tab, 16]], [shl, len, 3]],
                                ['call-void', "rt_w1s_sbin_reindex", ntab, len],
                                [
                                    impl,
                                    [apple, ['call-void', "rt_pal_munmap_raw", tab, [call, "rt_w1s_sbin_bytes", cap]]],
                                    [portable, ['sys-void', munmap, tab, [call, "rt_w1s_sbin_bytes", cap]]]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 69648]], 0, ntab],
                        ['set!', tab, ntab]
                    ]
                ],
                [
                    'let',
                    [[slot, i64, [call, "rt_w1s_sbin_slot", tab, m]]],
                    ['if', ['!=', [load, i64, ['i64->ptr', slot], 0], 0], [ret, 1]],
                    [storex, i64, ['i64->ptr', ['+', tab, 16]], len, 8, 0, ['if', ['!=', is_maj, 0], ['or', m, 1], m]],
                    [store, i64, ['i64->ptr', slot], 0, ['+', len, 1]],
                    [store, i64, ['i64->ptr', tab], 8, ['+', len, 1]],
                    [
                        'if',
                        ['==', is_maj, 0],
                        [
                            progn,
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 69704]],
                                0,
                                ['+', [load, i64, ['i64->ptr', ['+', tc, 69704]], 0], totb]
                            ],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 69712]],
                                0,
                                ['+', [load, i64, ['i64->ptr', ['+', tc, 69712]], 0], 1]
                            ]
                        ]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_los_try_promote",
            [[op_i, i64], [chdr, i64], [tg, i64], [is_maj, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret, 0]],
                [
                    portable,
                    ['if', ['or', ['==', is_maj, 0], ['>', [call, "rt_w1s_max_heap_cap"], 0]], [ret, 0]],
                    [
                        'let*',
                        [
                            [sub, i64, ['and', chdr, 248]],
                            [totb, i64, [shr, chdr, 8]],
                            [tc, i64, ['tc-load', base]],
                            [sb, i64, ['tc-load', sandbox]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['and', chdr, 7], 0],
                                ['u<', totb, 262144],
                                ['u>', totb, 536870912],
                                ['==', sb, 1],
                                ['==', sb, 2],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 122904]], 0], 0]
                            ],
                            [ret, 0]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                ['or', ['==', sub, 56], ['==', sub, 136]]
                            ],
                            [ret, 0]
                        ],
                        [
                            'if',
                            [
                                'not',
                                [
                                    'or',
                                    ['and', ['==', tg, 2], ['==', sub, 16]],
                                    [
                                        'and',
                                        ['==', tg, 5],
                                        ['or', ['==', sub, 56], ['==', sub, 88], ['==', sub, 136], ['==', sub, 184], ['==', sub, 248]]
                                    ]
                                ]
                            ],
                            [ret, 0]
                        ],
                        [
                            'let*',
                            [
                                [bytes, i64, [call, "rt_w1s_los_map_bytes", ['+', totb, 24]]],
                                [cached, i64, [call, "rt_w1s_slab_pool_get", bytes]],
                                [m, i64, ['if', ['!=', cached, 0], cached, [sys, mmap, 0, bytes, 3, 34, -1, 0]]]
                            ],
                            [
                                'if',
                                ['or', ['<=', m, 0], ['u>', m, -4096]],
                                [progn, ['call-void', "rt_w1s_slab_pool_drain"], ['set!', m, [sys, mmap, 0, bytes, 3, 34, -1, 0]]]
                            ],
                            ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                            [
                                'if',
                                ['==', [call, "rt_w1s_los_reg", tc, m, totb, 1], 0],
                                [
                                    progn,
                                    [
                                        impl,
                                        [apple, ['call-void', "rt_pal_munmap_raw", m, bytes]],
                                        [portable, ['sys-void', munmap, m, bytes]]
                                    ],
                                    [ret, 0]
                                ]
                            ],
                            [
                                'let',
                                [[mp, ptr, ['i64->ptr', m]], [nobj, i64, ['+', m, 16]]],
                                [store, i64, mp, 0, bytes],
                                [store, i64, mp, 8, 1],
                                [store, i64, mp, 16, ['or', chdr, 4]],
                                [memcpy, ['i64->ptr', ['+', m, 24]], ['i64->ptr', ['+', op_i, 8]], ['-', totb, 8]],
                                [store, i64, mp, ['+', totb, 16], 0],
                                [store, i64, ['i64->ptr', op_i], 0, ['or', nobj, 1]],
                                [ret, ['or', nobj, tg]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_los_drop",
            [[m, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['!=', [xadd, i64, ['i64->ptr', m], 8, -1], 1], [ret]],
            [
                'let',
                [[bytes, i64, [load, i64, ['i64->ptr', m], 0]]],
                [
                    impl,
                    [apple, ['call-void', "rt_pal_munmap_raw", m, bytes]],
                    [portable, ['sys-void', munmap, m, bytes]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_los_release_all_tc",
            [[tc, i64], [unmap_tab, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [store, i64, ['i64->ptr', ['+', tc, 69704]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69712]], 0, 0],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69648]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let',
                    [
                        [len, i64, [load, i64, ['i64->ptr', tab], 8]],
                        [cap, i64, [load, i64, ['i64->ptr', tab], 0]],
                        [ep, i64, ['+', tab, 16]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, len],
                        [
                            'let',
                            [[m, i64, ['and', [loadx, i64, ['i64->ptr', ep], i, 8, 0], -2]]],
                            ['call-void', "rt_w1s_los_drop", m]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, i64, ['i64->ptr', tab], 8, 0],
                    [
                        'if',
                        ['!=', unmap_tab, 0],
                        [
                            'let',
                            [[bytes, i64, [call, "rt_w1s_sbin_bytes", cap]]],
                            [store, i64, ['i64->ptr', ['+', tc, 69648]], 0, 0],
                            [
                                impl,
                                [apple, ['call-void', "rt_pal_munmap_raw", tab, bytes]],
                                [portable, ['sys-void', munmap, tab, bytes]]
                            ]
                        ],
                        ['if', ['!=', len, 0], ['call-void', "rt_w1s_sbin_reindex", tab, 0]]
                    ]
                ]
            ]
        ]
    ].

%% ACR-aware initial old-gen sizing and soft-end cap for rt_old_alloc so pooled 64 KiB..2 MiB ACR actor slabs stay in
%% their bucket instead of mapping 1 MiB up front or filling past 2 MiB and thrashing raw unpooled mmap/munmap pairs.
% local
xa_air_rt_w1s_old_sizing_routines() ->
    [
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
                    [pgmask, i64, ['if', ['==', ['arch-id'], 1], 16383, 4095]],
                    [need_sz, i64, ['and', ['+', sz, pgmask], ['xor', pgmask, -1]]],
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [tc, i64, ['tc-load', base]]
                ],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                    [
                        'let*',
                        [
                            [base0, i64, ['if', ['u>', nsz, 1048576], nsz, 1048576]],
                            [base_sz, i64, ['if', ['and', ['>', mcap, 0], ['u>', base0, mcap]], mcap, base0]]
                        ],
                        [ret, ['if', ['u<', base_sz, need_sz], need_sz, base_sz]]
                    ]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], [ret, ['if', ['u<', need_sz, 65536], 65536, need_sz]]],
                ['if', ['u>', need_sz, 2097152], [ret, need_sz]],
                [
                    'let*',
                    [
                        [want0, i64, ['+', ['+', [shl, sz, 2], nsz], 4096]],
                        [
                            want,
                            i64,
                            [
                                'if',
                                ['and', ['>', mcap, 0], ['u>', want0, mcap]],
                                ['if', ['u>', need_sz, mcap], need_sz, mcap],
                                want0
                            ]
                        ]
                    ],
                    ['if', ['u<=', want, 65536], [ret, 65536]],
                    ['if', ['u<=', want, 131072], [ret, 131072]],
                    ['if', ['u<=', want, 262144], [ret, 262144]],
                    ['if', ['u<=', want, 524288], [ret, 524288]],
                    ['if', ['u<=', want, 1048576], [ret, 1048576]],
                    [ret, 2097152]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_old_soft_oe",
            [[tc, i64], [os, i64], [oe, i64], [ob, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[mcap, i64, [call, "rt_w1s_max_heap_cap"]]],
                ['if', ['and', ['>', mcap, 0], ['u>', ['-', oe, os], mcap]], ['set!', oe, ['+', os, mcap]]]
            ],
            [
                'if',
                [
                    'or',
                    ['==', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                    ['==', ob, os],
                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 122904]], 0], 0]
                ],
                [ret, oe]
            ],
            [
                'let',
                [[osz, i64, ['-', oe, os]]],
                [
                    'if',
                    ['or', ['u<', osz, 65536], ['u>', osz, 2097152], ['!=', ['and', osz, ['-', osz, 1]], 0]],
                    [ret, oe]
                ],
                [
                    'let*',
                    [
                        [nsz, i64, ['tc-load', 'nursery-size']],
                        [semi, i64, ['tc-load', 'semi-size']],
                        [base, i64, ['if', ['u<', semi, 65536], 65536, semi]],
                        [r4, i64, [shl, sz, 2]],
                        [span, i64, ['if', ['u<', base, r4], r4, base]],
                        [lim1, i64, ['+', ['+', os, ['+', span, nsz]], 4096]],
                        [margin, i64, ['+', ['+', nsz, sz], 8192]],
                        [lim2, i64, ['if', ['u>', osz, margin], ['+', os, ['-', osz, margin]], oe]],
                        [lim, i64, ['if', ['u<', lim1, lim2], lim1, lim2]]
                    ],
                    [ret, ['if', ['u<', lim, oe], lim, oe]]
                ]
            ]
        ]
    ].

%% Drop future blocks during collection without requiring a current TC.
% local
xa_air_rt_w1s_gc_future_release() ->
    [
        [
            routine,
            "rt_w1s_fut_release_blk",
            [[blk, i64], [tab, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['<=', blk, 2], [ret]],
            [
                'let',
                [[old, i64, [xadd, i64, ['i64->ptr', ['+', blk, 56]], 0, -1]]],
                [
                    'if',
                    ['==', old, 1],
                    [
                        'let',
                        [[enc, i64, ['load-acq', i64, ['i64->ptr', ['+', blk, 40]], 0]]],
                        [
                            'if',
                            ['and', ['!=', ['and', enc, 7], 0], ['!=', enc, 7], ['!=', ['and', enc, -8], 0]],
                            [
                                'let*',
                                [
                                    [em, i64, ['and', enc, -8]],
                                    [fl, i64, [load, i64, ['i64->ptr', em], 16]],
                                    [eab, i64, [load, i64, ['i64->ptr', em], 8]],
                                    [
                                        need_w2p,
                                        b1,
                                        [
                                            'or',
                                            ['and', ['==', ['and', [shr, fl, 62], 1], 0], ['!=', ['and', [shr, fl, 60], 1], 0]],
                                            ['!=', ['and', [shr, fl, 61], 1], 0],
                                            ['!=', ['and', [shr, fl, 58], 1], 0]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['and', need_w2p, ['!=', tab, 0]],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', blk], 0, [load, i64, ['i64->ptr', tab], 16]],
                                        [store, i64, ['i64->ptr', tab], 16, blk],
                                        [ret]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>', eab, 0],
                                    [
                                        impl,
                                        [apple, ['call-void', "rt_pal_munmap_raw", em, eab]],
                                        [portable, ['sys-void', munmap, em, eab]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[bsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]]],
                            [
                                impl,
                                [apple, ['call-void', "rt_pal_munmap_raw", blk, bsz]],
                                [portable, ['sys-void', munmap, blk, bsz]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 9 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_09() ->
    [
        [
            routine,
            "rt_w1s_fut_weak_reg_tc",
            [[tc, i64], [fut_obj, i64], [blk, i64], [free_fn, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]]],
                [
                    'if',
                    ['!=', tab, 0],
                    [
                        'let',
                        [[len, i64, [load, i64, ['i64->ptr', tab], 8]], [cap, i64, [load, i64, ['i64->ptr', tab], 0]]],
                        [
                            'if',
                            ['>=', len, cap],
                            [
                                'let*',
                                [
                                    [old_bytes, i64, ['and', ['+', ['+', 32, ['*', cap, 24]], 4095], -4096]],
                                    [new_bytes, i64, [shl, old_bytes, 1]],
                                    [new_cap, i64, [udiv, ['-', new_bytes, 32], 24]],
                                    [ntab, i64, [sys, mmap, 0, new_bytes, 3, 34, -1, 0]]
                                ],
                                ['if', ['or', ['<=', ntab, 0], ['u>', ntab, -4096]], [ret, 0]],
                                [memcpy, ['i64->ptr', ntab], ['i64->ptr', tab], ['+', 32, ['*', len, 24]]],
                                ['sys-void', munmap, tab, old_bytes],
                                [store, i64, ['i64->ptr', ntab], 0, new_cap],
                                [store, i64, ['i64->ptr', ['+', tc, 69720]], 0, ntab],
                                ['set!', tab, ntab]
                            ]
                        ]
                    ],
                    [
                        progn,
                        ['set!', tab, [sys, mmap, 0, 4096, 3, 34, -1, 0]],
                        ['if', ['or', ['<=', tab, 0], ['u>', tab, -4096]], [ret, 0]],
                        [store, i64, ['i64->ptr', tab], 0, 169],
                        [store, i64, ['i64->ptr', tab], 8, 0],
                        [store, i64, ['i64->ptr', tab], 16, 0],
                        [store, i64, ['i64->ptr', tab], 24, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69720]], 0, tab]
                    ]
                ],
                [
                    'let*',
                    [
                        [len2, i64, [load, i64, ['i64->ptr', tab], 8]],
                        [ep, ptr, ['i64->ptr', ['+', ['+', tab, 32], ['*', len2, 24]]]]
                    ],
                    [store, i64, ep, 0, fut_obj],
                    [store, i64, ep, 8, blk],
                    [store, i64, ep, 16, 0],
                    [store, i64, ['i64->ptr', tab], 8, ['+', len2, 1]],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fut_weak_reg",
            [[fut_obj, i64], [blk, i64], [free_fn, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_w1s_fut_weak_reg_tc", ['tc-load', base], fut_obj, blk, free_fn]
        ],
        [
            routine,
            "rt_w1s_fut_weak_unreg",
            [[blk, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let',
                    [[len, i64, [load, i64, ['i64->ptr', tab], 8]], [ep, i64, ['+', tab, 32]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, len],
                        [
                            'let',
                            [[off, i64, ['*', i, 24]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', ep], ['+', off, 8]], blk],
                                [
                                    'let',
                                    [[last, i64, ['-', len, 1]]],
                                    [
                                        'if',
                                        ['!=', i, last],
                                        [
                                            'let',
                                            [[loff, i64, ['*', last, 24]]],
                                            [store, i64, ['i64->ptr', ep], off, [load, i64, ['i64->ptr', ep], loff]],
                                            [store, i64, ['i64->ptr', ep], ['+', off, 8], [load, i64, ['i64->ptr', ep], ['+', loff, 8]]],
                                            [store, i64, ['i64->ptr', ep], ['+', off, 16], [load, i64, ['i64->ptr', ep], ['+', loff, 16]]]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', tab], 8, last],
                                    [ret]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fut_weak_sweep",
            [[tc, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [is_maj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let',
                    [
                        [len, i64, [load, i64, ['i64->ptr', tab], 8]],
                        [ep, i64, ['+', tab, 32]],
                        [nsz, i64, ['-', ne, ns]],
                        [osz, i64, ['-', oe, os]],
                        [i, i64, 0],
                        [w, i64, 0],
                        [has_old, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, len],
                        [
                            'let*',
                            [
                                [off, i64, ['*', i, 24]],
                                [fobj, i64, [load, i64, ['i64->ptr', ep], off]],
                                [blk, i64, [load, i64, ['i64->ptr', ep], ['+', off, 8]]],
                                [in_n, b1, ['and', ['!=', ns, 0], ['u<', ['-', fobj, ns], nsz]]],
                                [in_o, b1, ['and', ['!=', is_maj, 0], ['!=', os, 0], ['u<', ['-', fobj, os], osz]]]
                            ],
                            [
                                'if',
                                ['or', in_n, in_o],
                                [
                                    'let',
                                    [[hdr, i64, [load, i64, ['i64->ptr', fobj], 0]]],
                                    [
                                        'if',
                                        ['!=', ['and', hdr, 1], 0],
                                        [
                                            'let',
                                            [[moved, i64, ['-', hdr, 1]], [woff, i64, ['*', w, 24]]],
                                            [store, i64, ['i64->ptr', ep], woff, moved],
                                            [store, i64, ['i64->ptr', ep], ['+', woff, 8], blk],
                                            ['set!', w, ['+', w, 1]]
                                        ],
                                        ['call-void', "rt_w1s_fut_release_blk", blk, tab]
                                    ]
                                ],
                                [
                                    'let',
                                    [[woff, i64, ['*', w, 24]]],
                                    [
                                        'if',
                                        ['!=', w, i],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', ep], woff, fobj],
                                            [store, i64, ['i64->ptr', ep], ['+', woff, 8], blk]
                                        ]
                                    ],
                                    ['set!', w, ['+', w, 1]],
                                    ['if', ['and', ['!=', os, 0], ['u<', ['-', fobj, os], osz]], ['set!', has_old, 1]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, i64, ['i64->ptr', tab], 8, w],
                    [
                        'if',
                        ['!=', is_maj, 0],
                        [store, i64, ['i64->ptr', tab], 24, [shl, w, 32]],
                        [
                            'if',
                            ['and', ['!=', os, 0], ['!=', has_old, 0]],
                            [store, i64, ['i64->ptr', tab], 24, ['+', [load, i64, ['i64->ptr', tab], 24], 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fut_drain_final",
            [[tab, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [
                    [tp, ptr, ['i64->ptr', tab]],
                    [bsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [blk, i64, [load, i64, ['i64->ptr', tab], 16]]
                ],
                [
                    while,
                    ['!=', blk, 0],
                    [store, i64, tp, 16, [load, i64, ['i64->ptr', blk], 0]],
                    [
                        'let',
                        [[m, i64, ['and', ['load-acq', i64, ['i64->ptr', blk], 40], -8]]],
                        [
                            'if',
                            ['!=', m, 0],
                            [
                                'let*',
                                [[mp, ptr, ['i64->ptr', m]], [bytes, i64, [load, i64, mp, 8]]],
                                [
                                    'if',
                                    ['!=', ['and', [load, i64, mp, 16], 288230376151711744], 0],
                                    [
                                        'let',
                                        [[rp, i64, ['+', m, ['+', 48, [load, i64, mp, 32]]]], [nr, i64, [load, i64, mp, 40]], [i, i64, 0]],
                                        [
                                            while,
                                            ['<', i, nr],
                                            [
                                                'let*',
                                                [[r, i64, [loadx, i64, ['i64->ptr', rp], i, 8, 0]], [k, i64, ['and', r, 7]]],
                                                [
                                                    'if',
                                                    ['or', ['==', k, 1], ['==', k, 3]],
                                                    ['call-void', "rt_w2p_sbin_drop", ['-', r, k]],
                                                    ['if', ['==', k, 2], ['call-void', "rt_w1s_fut_release_blk", ['-', r, 2], tab]]
                                                ]
                                            ],
                                            ['set!', i, ['+', i, 1]]
                                        ]
                                    ]
                                ],
                                [
                                    impl,
                                    [apple, ['call-void', "rt_pal_munmap_raw", m, bytes]],
                                    [portable, ['sys-void', munmap, m, bytes]]
                                ]
                            ]
                        ]
                    ],
                    [
                        impl,
                        [apple, ['call-void', "rt_pal_munmap_raw", blk, bsz]],
                        [portable, ['sys-void', munmap, blk, bsz]]
                    ],
                    ['set!', blk, [load, i64, ['i64->ptr', tab], 16]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fut_weak_release_all",
            [[tc, i64], [unmap_tab, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let',
                    [
                        [len, i64, [load, i64, ['i64->ptr', tab], 8]],
                        [cap, i64, [load, i64, ['i64->ptr', tab], 0]],
                        [ep, i64, ['+', tab, 32]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, len],
                        ['call-void', "rt_w1s_fut_release_blk", [load, i64, ['i64->ptr', ep], ['+', ['*', i, 24], 8]], tab],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, i64, ['i64->ptr', tab], 8, 0],
                    [store, i64, ['i64->ptr', tab], 24, 0],
                    [
                        'if',
                        ['!=', unmap_tab, 0],
                        [
                            'let',
                            [[bytes, i64, ['and', ['+', ['+', 32, ['*', cap, 24]], 4095], -4096]]],
                            ['call-void', "rt_w1s_fut_drain_final", tab],
                            [store, i64, ['i64->ptr', ['+', tc, 69720]], 0, 0],
                            [
                                impl,
                                [apple, ['call-void', "rt_pal_munmap_raw", tab, bytes]],
                                [portable, ['sys-void', munmap, tab, bytes]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 10 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_gc_arena_routines_part_10() ->
    [
        [
            routine,
            "rt_w1s_fut_weak_unmap_tab",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let*',
                    [
                        [cap, i64, [load, i64, ['i64->ptr', tab], 0]],
                        [bytes, i64, ['and', ['+', ['+', 32, ['*', cap, 24]], 4095], -4096]]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 69720]], 0, 0],
                    ['sys-void', munmap, tab, bytes]
                ]
            ]
        ],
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
                    [
                        'if',
                        ['not', ['or', ['u<', ['-', obj, os], osz], ['u<', ['-', obj, ns], nsz]]],
                        [
                            progn,
                            [
                                'if',
                                ['and', ['or', ['==', tg, 2], ['==', tg, 5]], ['or', ['!=', is_maj, 0], ['==', os, 0]]],
                                [
                                    'if',
                                    ['!=', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 69648]], 0], 0],
                                    [
                                        'let',
                                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                                        [
                                            'if',
                                            ['or', ['!=', ['and', hdr, 4], 0], ['==', ['and', hdr, 248], 144]],
                                            ['call-void', "rt_w1s_sbin_mark", ['-', obj, 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, v]
                        ]
                    ],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                        ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg]]],
                        [
                            'let',
                            [[totb, i64, [shr, hdr, 8]]],
                            [
                                'if',
                                ['and', ['!=', is_maj, 0], ['u>=', totb, 262144]],
                                [
                                    'let',
                                    [[lv, i64, [call, "rt_w1s_los_try_promote", obj, hdr, tg, 1]]],
                                    ['if', ['!=', lv, 0], [ret, lv]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [dst, i64, [load, i64, ['i64->ptr', to_slot], 0]],
                                    [op, ptr, ['i64->ptr', obj]],
                                    [dp, ptr, ['i64->ptr', dst]]
                                ],
                                [store, i64, ['i64->ptr', to_slot], 0, ['+', dst, totb]],
                                [store, i64, dp, 0, hdr],
                                [
                                    'if',
                                    ['==', totb, 24],
                                    [progn, [store, i64, dp, 8, [load, i64, op, 8]], [store, i64, dp, 16, [load, i64, op, 16]]],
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
                                                [store, i64, dp, 16, [load, i64, op, 16]],
                                                [store, i64, dp, 24, [load, i64, op, 24]]
                                            ],
                                            [
                                                'if',
                                                ['==', totb, 40],
                                                [
                                                    progn,
                                                    [store, i64, dp, 8, [load, i64, op, 8]],
                                                    [store, i64, dp, 16, [load, i64, op, 16]],
                                                    [store, i64, dp, 24, [load, i64, op, 24]],
                                                    [store, i64, dp, 32, [load, i64, op, 32]]
                                                ],
                                                [
                                                    'if',
                                                    ['==', totb, 48],
                                                    [
                                                        progn,
                                                        [store, i64, dp, 8, [load, i64, op, 8]],
                                                        [store, i64, dp, 16, [load, i64, op, 16]],
                                                        [store, i64, dp, 24, [load, i64, op, 24]],
                                                        [store, i64, dp, 32, [load, i64, op, 32]],
                                                        [store, i64, dp, 40, [load, i64, op, 40]]
                                                    ],
                                                    [
                                                        'let',
                                                        [[sp, i64, ['+', obj, 8]], [wp, i64, ['+', dst, 8]], [end_p, i64, ['+', dst, totb]]],
                                                        [
                                                            while,
                                                            ['u<=', ['+', wp, 16], end_p],
                                                            [store, i64, ['i64->ptr', wp], 0, [load, i64, ['i64->ptr', sp], 0]],
                                                            [store, i64, ['i64->ptr', wp], 8, [load, i64, ['i64->ptr', sp], 8]],
                                                            ['set!', sp, ['+', sp, 16]],
                                                            ['set!', wp, ['+', wp, 16]]
                                                        ],
                                                        ['if', ['u<', wp, end_p], [store, i64, ['i64->ptr', wp], 0, [load, i64, ['i64->ptr', sp], 0]]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [store, i64, op, 0, ['or', dst, 1]],
                                [ret, ['or', dst, tg]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 11 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: static-quoted rt_w1s_gc_scan_range_2gen (>= 128 cells).
% local
xa_air_rt_w1s_gc_arena_routines_part_11() ->
    [
        [
            routine,
            "rt_w1s_gc_scan_range_2gen",
            [[s_i, i64], [e_i, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [to_slot, i64], [is_maj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [cur, i64, s_i],
                    [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                    [osz, i64, ['if', ['and', ['!=', is_maj, 0], ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]],
                    [
                        sbin_tab,
                        i64,
                        [
                            'if',
                            ['or', ['!=', is_maj, 0], ['==', os, 0]],
                            [load, i64, ['i64->ptr', ['+', ['tc-load', base], 69648]], 0],
                            0
                        ]
                    ],
                    [to_p, ptr, ['i64->ptr', [load, i64, ['i64->ptr', to_slot], 0]]]
                ],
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
                                [[obj, i64, ['-', ov, tg]]],
                                [
                                    'if',
                                    ['or', ['u<', ['-', obj, os], osz], ['u<', ['-', obj, ns], nsz]],
                                    [
                                        'let*',
                                        [[op, ptr, ['i64->ptr', obj]], [chdr, i64, [load, i64, op, 0]]],
                                        [
                                            'if',
                                            ['!=', chdr, 6152],
                                            [
                                                'if',
                                                ['!=', ['and', chdr, 1], 0],
                                                [store, i64, ['i64->ptr', cur], 0, ['or', ['-', chdr, 1], tg]],
                                                [
                                                    'let',
                                                    [[ctot, i64, [shr, chdr, 8]], [lv, i64, 0]],
                                                    [
                                                        'if',
                                                        ['and', ['!=', is_maj, 0], ['u>=', ctot, 262144]],
                                                        ['set!', lv, [call, "rt_w1s_los_try_promote", obj, chdr, tg, 1]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['!=', lv, 0],
                                                        [
                                                            progn,
                                                            [store, i64, ['i64->ptr', cur], 0, lv],
                                                            [
                                                                'if',
                                                                ['or', ['!=', is_maj, 0], ['==', os, 0]],
                                                                ['set!', sbin_tab, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 69648]], 0]]
                                                            ]
                                                        ],
                                                        [
                                                            progn,
                                                            [store, i64, to_p, 0, chdr],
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
                                    ],
                                    [
                                        'if',
                                        ['and', ['!=', sbin_tab, 0], ['or', ['==', tg, 2], ['==', tg, 5]]],
                                        [
                                            'let',
                                            [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                                            [
                                                'if',
                                                ['or', ['!=', ['and', hdr, 4], 0], ['==', ['and', hdr, 248], 144]],
                                                ['call-void', "rt_w1s_sbin_mark_in", sbin_tab, ['-', obj, 16]]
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

%% Part 12 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: `rt_w1s_gc_scan_major_fast` and its `rt_w1s_gc_scan_major_loop` driver.
% local
xa_air_rt_w1s_gc_arena_routines_part_12() ->
    xa_air_rt_w1s_rt_w1s_gc_scan_major_loop_forms().

%% Assembles the gc-arena-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
xa_air_rt_w1s_gc_arena_routines() ->
    append(
        xa_air_rt_w1s_gc_arena_routines_part_01(),
        xa_air_rt_w1s_gc_arena_routines_part_02(),
        xa_air_rt_w1s_gc_arena_routines_part_03(),
        xa_air_rt_w1s_gc_arena_routines_part_04(),
        xa_air_rt_w1s_gc_arena_routines_part_05(),
        xa_air_rt_w1s_gc_arena_routines_part_06(),
        xa_air_rt_w1s_gc_arena_routines_part_07(),
        xa_air_rt_w1s_gc_arena_routines_part_08(),
        xa_air_rt_w1s_sbin_routines(),
        xa_air_rt_w1s_slab_pool_part_1(),
        xa_air_rt_w1s_slab_pool_part_2(),
        xa_air_rt_w1s_los_routines(),
        xa_air_rt_w1s_old_sizing_routines(),
        (xa_air_rt_w1s_gc_future_release() ++ xa_air_rt_w1s_max_heap_routines()),
        xa_air_rt_w1s_gc_arena_routines_part_09(),
        xa_air_rt_w1s_gc_arena_routines_part_10(),
        xa_air_rt_w1s_gc_arena_routines_part_11(),
        xa_air_rt_w1s_gc_arena_routines_part_12(),
        xa_air_rt_w1s_gc_arena_routines_b()
    ).

%% Returns the adaptive main-nursery routines: once the init prefix retires (rt_w1s_promote_init_prefix) the main
%% thread allocates in a soft prefix [ns, ns + soft) of its nursery that minor collections grow toward nursery-size
%% when they find enough survivors or stack roots, so a program that allocates little keeps a small resident set.
xa_air_rt_w1s_nursery_routines() ->
    [
        [
            routine,
            "rt_w1s_nursery_soft0",
            [[nsz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[mcap, i64, [call, "rt_w1s_max_heap_cap"]]],
                ['if', ['and', ['>', mcap, 0], ['u<', mcap, nsz]], [ret, mcap]]
            ],
            ['if', ['or', ['u<', nsz, 1048576], ['!=', [call, "rt_w1s_compile_run_p"], 0]], [ret, nsz]],
            [ret, 1048576]
        ],
        [
            routine,
            "rt_w1s_nursery_next_end",
            [[ns, i64], [ne, i64], [surv, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]],
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [nsz0, i64, ['tc-load', 'nursery-size']],
                    [nsz, i64, ['if', ['and', ['>', mcap, 0], ['u<', mcap, nsz0]], mcap, nsz0]],
                    [cur, i64, ['-', ne, ns]]
                ],
                [
                    'if',
                    ['or', ['==', rb, 0], ['!=', ns, rb], ['==', ['tc-load', sandbox], 2], ['u>=', cur, nsz]],
                    [tailcall, "rt_w1s_nursery_soft_end", ns, ne]
                ],
                [
                    'let*',
                    [
                        [top, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0]],
                        [fp, i64, ['fp-get']],
                        [s0, i64, ['if', ['u<', nsz, 1048576], nsz, 1048576]],
                        [work, i64, ['+', surv, ['if', ['u>', top, fp], [shr, ['-', top, fp], 3], 0]]],
                        [
                            nxt,
                            i64,
                            [
                                'if',
                                ['u>=', ['*', work, 6], cur],
                                nsz,
                                [
                                    'if',
                                    ['and', ['u>=', [shl, work, 4], cur], ['u>=', ['tc-load', 'gc-bytes-live'], cur]],
                                    [shl, cur, 1],
                                    cur
                                ]
                            ]
                        ]
                    ],
                    ['if', ['u>', nxt, nsz], ['set!', nxt, nsz]],
                    [
                        'if',
                        ['and', ['u<', cur, s0], ['u<', nxt, nsz]],
                        [
                            progn,
                            [
                                'call-void',
                                "rt_w2s_thp_advise",
                                ['+', ns, cur],
                                ['and', ['+', ['+', ns, s0], 2097151], -2097152],
                                15
                            ],
                            [ret, ['+', ns, s0]]
                        ]
                    ],
                    ['if', ['u>', nxt, cur], ['call-void', "rt_w1s_nursery_grow_pf", ['+', ns, cur], ['+', ns, nxt]]],
                    [ret, ['+', ns, nxt]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_nursery_lift",
            [[need, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [nsz0, i64, ['tc-load', 'nursery-size']],
                    [nsz, i64, ['if', ['and', ['>', mcap, 0], ['u<', mcap, nsz0]], mcap, nsz0]],
                    [full, i64, ['+', ns, nsz]],
                    [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]],
                    [tgt, i64, ['-', ne, ns]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', rb, 0],
                        ['!=', ns, rb],
                        ['==', ['tc-load', sandbox], 2],
                        ['!=', ['hl-get'], ne],
                        ['u>=', ne, full],
                        ['u<=', need, ne],
                        ['u>', need, full],
                        ['==', tgt, 0]
                    ],
                    [ret, 0]
                ],
                [while, ['u<', ['+', ns, tgt], need], ['set!', tgt, [shl, tgt, 1]]],
                ['if', ['u>', tgt, nsz], ['set!', tgt, nsz]],
                ['tc-store', 'nursery-end', ['+', ns, tgt]],
                ['hl-set', ['+', ns, tgt]],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1s_nursery_unsoft",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [full, i64, ['+', ns, ['tc-load', 'nursery-size']]],
                    [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]]
                ],
                [
                    'if',
                    [
                        'and',
                        ['!=', rb, 0],
                        ['==', ns, rb],
                        ['!=', ['tc-load', sandbox], 2],
                        ['==', ['hl-get'], ne],
                        ['u<', ne, full]
                    ],
                    [progn, ['tc-store', 'nursery-end', full], ['hl-set', full]]
                ],
                [ret, ['hl-get']]
            ]
        ],
        [
            routine,
            "rt_w1s_nursery_grow_pf",
            [[lo, i64], [hi, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tcb, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['u<', hi, ['+', lo, 4194304]],
                        ['==', [load, i64, ['i64->ptr', ['+', tcb, 176]], 0], 0],
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                        ['==', ['tc-load', sandbox], 2],
                        ['!=', ['tc-load', 'non-main'], 0],
                        ['!=', [load, i64, ['i64->ptr', ['+', tcb, 123000]], 0], 0]
                    ],
                    [ret]
                ]
            ],
            ['if', ['!=', [call, "rt_w1s_env_flag1", [data, "rt_d_w1s_env_noprefault"], 18], 0], [ret]],
            [
                'let*',
                [
                    ['end', i64, ['if', ['u<', ['+', lo, 67108864], hi], ['+', lo, 67108864], hi]],
                    ['_pid', i64, [call, "rt_w1s_helper_spawn", 1, lo, 'end']]
                ],
                [ret]
            ]
        ]
    ].

%% Opt-in hard old-gen heap cap helpers (compile-time `--gc-max-heap` baked constant + `ALIEN_MAX_HEAP=<bytes>` env).
% local
xa_air_rt_w1s_max_heap_routines() ->
    [
        [
            routine,
            "rt_w1s_baked_max_heap",
            [[probe, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [m, i64, ['if', ['==', probe, 1], 744023336510881794, 744023336510881793]],
                    [raw, i64, ['and', m, 4294967295]]
                ],
                ['if', ['u>', raw, 1048576], [ret, 0]],
                [ret, [shl, raw, 12]]
            ]
        ],
        [
            routine,
            "rt_w1s_env_max_heap",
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
                                    ['==', [zext, i64, [load, i8, ep, 6]], 77],
                                    ['==', [zext, i64, [load, i8, ep, 7]], 65],
                                    ['==', [zext, i64, [load, i8, ep, 8]], 88],
                                    ['==', [zext, i64, [load, i8, ep, 9]], 95],
                                    ['==', [zext, i64, [load, i8, ep, 10]], 72],
                                    ['==', [zext, i64, [load, i8, ep, 11]], 69],
                                    ['==', [zext, i64, [load, i8, ep, 12]], 65],
                                    ['==', [zext, i64, [load, i8, ep, 13]], 80],
                                    ['==', [zext, i64, [load, i8, ep, 14]], 61]
                                ],
                                [
                                    'let',
                                    [[k, i64, 15], [v, i64, 0], [ndig, i64, 0]],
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
                                                ['u<', v, 4294967296],
                                                [
                                                    'let',
                                                    [[nv, i64, ['+', ['+', [shl, v, 3], [shl, v, 1]], ['-', ch, 48]]]],
                                                    ['set!', v, ['if', ['u>', nv, 4294967296], 4294967296, nv]]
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
                                                [ret, ['if', ['u>', v1, 4294967296], 4294967296, v1]]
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
            "rt_w1s_max_heap_cap",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                ['if', ['==', tc, 0], [ret, 0]],
                [
                    'let',
                    [[cached, i64, [load, i64, ['i64->ptr', ['+', tc, 70128]], 0]]],
                    ['if', ['<', cached, 0], [ret, 0]],
                    ['if', ['>', cached, 0], [ret, cached]],
                    [
                        'let*',
                        [
                            [ev, i64, [call, "rt_w1s_env_max_heap"]],
                            [cap, i64, ['if', ['>=', ev, 0], ev, [call, "rt_w1s_baked_max_heap", tc]]]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 70128]], 0, ['if', ['>', cap, 0], cap, -1]],
                        [ret, cap]
                    ]
                ]
            ]
        ]
    ].

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

