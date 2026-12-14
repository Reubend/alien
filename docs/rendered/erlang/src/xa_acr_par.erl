% [Alien pure view (erlang) | 21 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_par_data_ir/0, xa_acr_par_data_labels/0, xa_acr_par_reloc_targets/0, xa_acr_par_forms/0, xa_acr_par_expected_sigs/0, xa_acr_par_bclo_fn_lbls/1]).

%% Tail-recursively reverse-prepend elements of rxs onto acc.
% local
xa_acr_par_rev_prepend(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xa_acr_par_rev_prepend(al_cdr(Rxs), al_cons(al_car(Rxs), Acc))
    end.

%% Tail-recursively fold a list of form groups into a single reversed accumulator.
% local
xa_acr_par_concat_rev(Groups, Acc) ->
    case (Groups =:= nil orelse Groups =:= []) of
        true -> Acc;
        false -> xa_acr_par_concat_rev(al_cdr(Groups), xa_acr_par_rev_prepend(al_car(Groups), Acc))
    end.

%% Flatten a list of Alien-S v2 form groups preserving declaration order.
% local
xa_acr_par_concat(Groups) ->
    lists:reverse(xa_acr_par_concat_rev(Groups, nil)).

%% Emit forward normalized x86-64 .data IR for the 6 ACR parallel builtin closures.
xa_acr_par_data_ir() ->
    lists:reverse(begin
    _Th1 = xa_asm(nil, align8()),
    _Th2 = xa_rt_data_bclo("rt_acr_clo_future", "rt_acr_future", 1, _Th1),
    _Th3 = xa_rt_data_bclo("rt_acr_clo_force", "rt_acr_force", 1, _Th2),
    _Th4 = xa_rt_data_bclo("rt_acr_clo_pmap", "rt_acr_pmap", 2, _Th3),
    _Th5 = xa_rt_data_bclo("rt_acr_clo_pmap_vec", "rt_acr_pmap_vec", 2, _Th4),
    _Th6 = xa_rt_data_bclo("rt_acr_clo_pfold", "rt_acr_pfold", 4, _Th5),
    xa_rt_data_bclo("rt_acr_clo_par_run", "rt_acr_par_run", 1, _Th6)
end).

%% Return the exact list of static .data labels defined by xa-acr-par-data-ir.
xa_acr_par_data_labels() ->
    [
        "rt_acr_clo_future",
        "rt_acr_clo_force",
        "rt_acr_clo_pmap",
        "rt_acr_clo_pmap_vec",
        "rt_acr_clo_pfold",
        "rt_acr_clo_par_run"
    ].

%% Return the exact quad-label relocation targets referenced by xa-acr-par-data-ir.
xa_acr_par_reloc_targets() ->
    [
        "rt_acr_future",
        "rt_acr_force",
        "rt_acr_pmap",
        "rt_acr_pmap_vec",
        "rt_acr_pfold",
        "rt_acr_par_run"
    ].

%% Return Alien-S v2 static string data forms for ACR parallel error messages.
% local
xa_acr_par_data_forms() ->
    [
        [data, "acr_d_par_msg_not_fut", "string", "Expected future\n"],
        [data, "acr_d_par_msg_sb_fut", "string", "Cannot force pending future inside sandbox"],
        [
            data,
            "acr_d_par_msg_xfer_cell",
            "string",
            "Task value holds a mutable cell and cannot be transferred between threads\n"
        ]
    ].

%% Provide green-worker startup without requiring the public actor capability.
% local
xa_acr_par_spawn_routines() ->
    [
        [
            routine,
            "rt_acr_par_spawn_green",
            [[fn, val]],
            '->',
            [i64],
            [
                'let*',
                [[fn_keep, val, fn], [lid, i64, [call, "rt_w2p_alloc_local_id"]]],
                ['if', ['or', ['<=', lid, 0], ['u>=', lid, 4294967295]], [ret, 0]],
                [
                    'let',
                    [[max_l, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_max_live"]], 0]]],
                    ['if', ['<', [call, "rt_acr_live_take", 0, max_l], 0], [ret, 0]],
                    [
                        'let',
                        [[act, i64, [call, "rt_acr_desc_alloc"]]],
                        [
                            'if',
                            ['==', act, 0],
                            [progn, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1], [ret, 0]]
                        ],
                        [
                            'let*',
                            [
                                [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                                [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                                [widx, i64, 0]
                            ],
                            [
                                'if',
                                ['>', nw, 1],
                                [
                                    'let*',
                                    [
                                        [s, i64, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_rr_seed"]], 0, 1]],
                                        [i1, i64, [urem, s, nw]],
                                        [h, i64, [shr, ['*', s, 2654435761], 16]],
                                        [i2, i64, [urem, ['+', ['+', i1, 1], [urem, h, ['-', nw, 1]]], nw]],
                                        [l1, i64, ['load-acq', i64, ['i64->ptr', ['+', warr, ['*', i1, 192]]], 56]],
                                        [l2, i64, ['load-acq', i64, ['i64->ptr', ['+', warr, ['*', i2, 192]]], 56]]
                                    ],
                                    ['set!', widx, ['if', ['<=', l1, l2], i1, i2]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [w, i64, ['+', warr, ['*', widx, 192]]],
                                    [stk_bytes, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_stack_bytes"]], 0]],
                                    [nur_bytes, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]],
                                    [slab, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0]],
                                    [stk, i64, 0],
                                    [tc, i64, 0],
                                    [ns0, i64, 0],
                                    [rb0, i64, 0]
                                ],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', slab, 0],
                                        ['>', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0], 0],
                                        ['>', ['load-acq', i64, ['i64->ptr', w], 136], 0]
                                    ],
                                    [
                                        'let-mv',
                                        [[ptc, i64], [psb, i64], [pns, i64], [prb, i64]],
                                        [call, "rt_acr_pool_pop", w, stk_bytes],
                                        [
                                            'if',
                                            ['!=', ptc, 0],
                                            [progn, ['set!', tc, ptc], ['set!', stk, psb], ['set!', ns0, pns], ['set!', rb0, prb]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', tc, 0],
                                    [
                                        'let-mv',
                                        [[astk, i64], [atc, i64], [ans, i64], [arb, i64]],
                                        [call, "rt_acr_alloc_actor_region"],
                                        ['set!', stk, astk],
                                        ['set!', tc, atc],
                                        ['set!', ns0, ans],
                                        ['set!', rb0, arb],
                                        [
                                            'if',
                                            ['==', stk, 0],
                                            [
                                                progn,
                                                ['call-void', "rt_acr_desc_release", act],
                                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1],
                                                [ret, 0]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', slab, 0],
                                    [progn, ['set!', ns0, ['+', tc, 123008]], ['set!', rb0, ['+', ns0, nur_bytes]]],
                                    [
                                        'if',
                                        ['!=', [call, "rt_acr_fn_needs_tc", fn_keep], 0],
                                        [
                                            progn,
                                            ['set!', tc, [call, "rt_acr_tc_fresh"]],
                                            [
                                                'if',
                                                ['==', tc, 0],
                                                [
                                                    progn,
                                                    ['call-void', "rt_acr_free_actor_region", stk, 0, ns0, rb0, stk_bytes],
                                                    ['call-void', "rt_acr_desc_release", act],
                                                    [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1],
                                                    [ret, 0]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let-mv',
                                    [[c_fn, val], [cap_b, i64], [cap_bump, i64], [cap_e, i64]],
                                    [call, "rt_acr_copy_capture", fn_keep, tc],
                                    [
                                        'if',
                                        ['<', cap_b, 0],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['!=', tc, 0],
                                                [
                                                    progn,
                                                    ['call-void', "rt_w2p_sbin_release_all_tc", tc, 1],
                                                    ['call-void', "rt_w1s_fut_weak_release_all", tc, 0],
                                                    ['call-void', "rt_w2p_fut_drain_dead", tc],
                                                    ['call-void', "rt_w1s_fut_weak_unmap_tab", tc],
                                                    ['if', ['!=', slab, 0], ['call-void', "rt_acr_tc_put", tc]]
                                                ]
                                            ],
                                            ['call-void', "rt_acr_free_actor_region", stk, tc, ns0, rb0, stk_bytes],
                                            ['call-void', "rt_acr_desc_release", act],
                                            [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1],
                                            [ret, ['if', ['==', cap_b, -3], 0, -2]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>', cap_b, 0],
                                        [
                                            'let',
                                            [[tp, ptr, ['i64->ptr', tc]]],
                                            [store, i64, tp, 40, cap_b],
                                            [store, i64, tp, 48, cap_e],
                                            [store, i64, tp, 56, cap_bump],
                                            [store, i64, tp, 64, 0],
                                            [store, i64, tp, 72, 0]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[ap, ptr, ['i64->ptr', act]]],
                                        [store, i64, ap, 0, lid],
                                        [store, i64, ap, 8, widx],
                                        [store, i64, ap, 16, 0],
                                        [store, i64, ap, 32, tc],
                                        [store, i64, ap, 40, stk],
                                        [store, i64, ap, 48, stk_bytes],
                                        ['store-rel', i64, ap, 88, 1],
                                        [store, val, ap, 104, c_fn],
                                        [store, i64, ap, 112, 0],
                                        [
                                            'if',
                                            ['!=', slab, 0],
                                            [store, i64, ap, 24, 0],
                                            [
                                                'let',
                                                [[srsp, i64, [call, "rt_acr_init_tc", act, w, ns0, rb0]]],
                                                [store, i64, ['i64->ptr', act], 24, srsp]
                                            ]
                                        ],
                                        ['call-void', "rt_acr_tbl_insert", act],
                                        [
                                            'let',
                                            [[wake_peer, i64, 0], [need_wake, i64, 0]],
                                            ['call-void', "rt_spin_lock", w],
                                            [store, i64, ['i64->ptr', w], 56, ['+', [load, i64, ['i64->ptr', w], 56], 1]],
                                            ['call-void', "rt_acr_runq_push_locked", w, act],
                                            [
                                                'if',
                                                ['!=', [load, i64, ['i64->ptr', w], 8], [load, i64, ['i64->ptr', w], 16]],
                                                ['set!', wake_peer, 1]
                                            ],
                                            ['set!', need_wake, [call, "rt_acr_claim_worker_wake_ex", w]],
                                            ['call-void', "rt_spin_unlock", w],
                                            ['if', ['!=', need_wake, 0], ['call-void', "rt_acr_signal_worker", w, need_wake]],
                                            [
                                                'if',
                                                ['or', ['!=', wake_peer, 0], ['==', need_wake, 0]],
                                                ['call-void', "rt_acr_wake_sleeping_peer", w]
                                            ]
                                        ],
                                        [ret, 1]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Collect future completion, ownership and result-caching helpers.
% local
xa_acr_par_worker_routines() ->
    [
        [
            routine,
            "rt_acr_par_fut_worker",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', self], 4]]],
                    [thunk, val, [load, val, sp, 40]],
                    [lo32, i64, [shr, ['val->i64', [load, val, sp, 48]], 3]],
                    [hi32, i64, [shr, ['val->i64', [load, val, sp, 56]], 3]],
                    [cell, i64, ['or', ['and', lo32, 4294967295], [shl, hi32, 32]]],
                    [res, val, ['call-rt', "rt_b_xa_try", thunk]],
                    [rp, ptr, ['i64->ptr', ['-', ['val->i64', res], 5]]],
                    [tag, val, [load, val, rp, 16]],
                    [payload, val, [load, val, rp, 24]],
                    [is_err, i64, ['if', ['!=', [call, "rt_w2p_is_ok_sym", tag], 0], 0, 1]]
                ],
                [
                    'let-mv',
                    [[enc, i64], [eok, i64]],
                    [call, "rt_w2p_pool_try_enc", payload, is_err],
                    [
                        'let',
                        [
                            [final_st, i64, ['if', ['and', ['==', is_err, 0], ['!=', eok, 0]], 1, 2]],
                            [lk, i64, ['+', cell, 8]],
                            [whead, i64, 0]
                        ],
                        ['call-void', "rt_spin_lock", lk],
                        ['store-rel', i64, ['i64->ptr', cell], 40, enc],
                        ['store-rel', i64, ['i64->ptr', cell], 0, final_st],
                        ['set!', whead, [load, i64, ['i64->ptr', cell], 16]],
                        [store, i64, ['i64->ptr', cell], 16, 0],
                        ['call-void', "rt_spin_unlock", lk],
                        [
                            'let',
                            [[cur, i64, whead]],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [[wact, i64, [load, i64, ['i64->ptr', cur], 0]], [nxt, i64, [load, i64, ['i64->ptr', cur], 8]]],
                                    ['store-rel', i64, ['i64->ptr', cur], 16, 1],
                                    ['call-void', "rt_acr_wake_from_io", wact],
                                    ['call-void', "rt_acr_desc_release", wact],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ],
                        ['call-void', "rt_w2p_fut_release_blk", cell],
                        [ret, [nil]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_par_owner_key",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [act, i64, [load, i64, ['i64->ptr', ['+', tc, 122888]], 0]]],
                [ret, ['if', ['==', act, 0], tc, ['or', [shl, [load, i64, ['i64->ptr', act], 0], 1], 1]]]
            ]
        ],
        [
            routine,
            "rt_acr_par_can_cache",
            [[fobj, i64], [cell, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                progn,
                ['if', ['!=', ['tc-load', 'arena-depth'], 0], [ret, 0]],
                [
                    'if',
                    [
                        'and',
                        ['!=', cell, 0],
                        [
                            'or',
                            ['!=', [load, i64, ['i64->ptr', cell], 24], [call, "rt_acr_par_owner_key"]],
                            ['!=', ['load-acq', i64, ['i64->ptr', ['+', cell, 64]], 0], 0]
                        ]
                    ],
                    [ret, 0]
                ],
                [
                    'let',
                    [
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [ne, i64, ['tc-load', 'nursery-end']],
                        [os, i64, ['tc-load', 'old-start']],
                        [oe, i64, ['tc-load', 'old-end']]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['and', ['!=', ns, 0], ['u>=', fobj, ns], ['u<', fobj, ne]],
                            ['and', ['!=', os, 0], ['u>=', fobj, os], ['u<', fobj, oe]]
                        ],
                        [ret, 1]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_par_cache_and_free",
            [[fut, val], [res, val], [cell, i64], [is_err, i64]],
            '->',
            [val],
            [
                'let',
                [[fobj0, i64, ['-', ['val->i64', fut], 5]]],
                ['if', ['==', [call, "rt_acr_par_can_cache", fobj0, cell], 0], [ret, res]],
                [
                    'let',
                    [[flk, i64, ['sym-addr', "rt_pool_fut_lock"]], [freed, i64, 0]],
                    ['call-void', "rt_spin_lock", flk],
                    ['call-void', "rt_w2p_tc_lock_set", 32],
                    [
                        'let',
                        [[fobj, i64, ['-', ['val->i64', fut], 5]]],
                        [
                            'if',
                            [
                                'and',
                                ['==', ['load-acq', i64, ['i64->ptr', fobj], 16], cell],
                                ['==', ['load-acq', i64, ['i64->ptr', ['+', cell, 64]], 0], 0]
                            ],
                            [
                                progn,
                                ['call-void', "rt_rem_slot", ['+', fobj, 8], ['val->i64', res]],
                                ['store-rel', i64, ['i64->ptr', fobj], 16, ['if', ['==', is_err, 0], 0, 2]],
                                ['set!', freed, 1]
                            ]
                        ]
                    ],
                    ['call-void', "rt_w2p_tc_lock_clr", 32],
                    ['call-void', "rt_spin_unlock", flk],
                    [
                        'if',
                        ['!=', freed, 0],
                        [progn, ['call-void', "rt_w1s_fut_weak_unreg", cell], ['call-void', "rt_w2p_fut_release_blk", cell]]
                    ],
                    [ret, res]
                ]
            ]
        ]
    ].

%% Collect the chunk entry and vector slicing helpers for parallel thunk execution.
% local
xa_acr_par_chunk_routines() ->
    [
        [
            routine,
            "rt_acr_par_run_chunk_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [subv, val, [load, val, ['i64->ptr', ['-', ['val->i64', self], 4]], 40]],
                    [cnt, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', subv], 5]], 8]],
                    [out, val, [call, "rt_w2p_alloc_vec_nil", cnt]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let*',
                        [
                            [th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', subv], 5]], i, 8, 16]],
                            [rv, val, ['call-clo', th]]
                        ],
                        [
                            'call-void',
                            "rt_rem_slot",
                            ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', i, 8]]],
                            ['val->i64', rv]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_acr_par_slice_vec",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            [
                'let*',
                [[cnt, i64, ['-', hi, lo]], [out, val, [call, "rt_w2p_alloc_vec_nil", cnt]], [i, i64, 0]],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], ['+', lo, i], 8, 16]]],
                        [
                            'call-void',
                            "rt_rem_slot",
                            ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', i, 8]]],
                            ['val->i64', el]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, out]
            ]
        ]
    ].

%% Return the internal parallel worker and future support routines in manifest order.
% local
xa_acr_par_helper_routines() ->
    xa_append_fast(
        xa_acr_par_spawn_routines(),
        xa_append_fast(xa_acr_par_worker_routines(), xa_acr_par_chunk_routines())
    ).

%% Collect the public future creation and force routines.
% local
xa_acr_par_future_abi() ->
    [
        [
            routine,
            "rt_acr_future",
            [[thunk, val]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', ['val->i64', thunk], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', thunk]],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'let',
                    [[fp, i64, [call, "rt_alloc", 24]]],
                    [store, i64, ['i64->ptr', fp], 0, 6320],
                    [store, i64, ['i64->ptr', fp], 16, 1],
                    ['call-void', "rt_rem_slot", ['+', fp, 8], ['val->i64', thunk]],
                    [ret, ['i64->val', ['or', fp, 5]]]
                ]
            ],
            ['call-void', "rt_acr_ensure_sched"],
            ['call-void', "rt_w2p_fut_gc_pressure"],
            [
                'let*',
                [[fp0, i64, [call, "rt_alloc", 24]], [fval, val, ['i64->val', ['or', fp0, 5]]]],
                [store, i64, ['i64->ptr', fp0], 0, 6320],
                [store, val, ['i64->ptr', fp0], 8, [nil]],
                [store, i64, ['i64->ptr', fp0], 16, 1],
                [
                    'let',
                    [[cell, i64, [call, "rt_w2p_msg_alloc", 0]]],
                    ['if', ['==', cell, 0], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                    [
                        'let*',
                        [[owner, i64, [call, "rt_acr_par_owner_key"]], [cp, ptr, ['i64->ptr', cell]]],
                        [store, i64, cp, 0, 0],
                        [store, i64, cp, 8, 0],
                        [store, i64, cp, 16, 0],
                        [store, i64, cp, 24, owner],
                        [store, i64, cp, 32, 0],
                        [store, i64, cp, 40, 0],
                        [store, i64, cp, 48, 0],
                        [store, i64, cp, 56, 2],
                        [store, i64, cp, 64, 0]
                    ],
                    [
                        'let',
                        [[wreg, i64, [call, "rt_w1s_fut_weak_reg", ['-', ['val->i64', fval], 5], cell, 0]]],
                        [
                            'if',
                            ['!=', wreg, 0],
                            [
                                'let',
                                [[wclo, val, [call, "rt_alloc_clo", ['sym-addr', "rt_acr_par_fut_worker"], 0, 3, [nil]]]],
                                [
                                    store,
                                    val,
                                    ['i64->ptr', ['-', ['val->i64', wclo], 4]],
                                    48,
                                    ['fix-word', [shl, ['and', cell, 4294967295], 3]]
                                ],
                                [
                                    store,
                                    val,
                                    ['i64->ptr', ['-', ['val->i64', wclo], 4]],
                                    56,
                                    ['fix-word', [shl, [shr, cell, 32], 3]]
                                ],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', wclo], 4], 40], ['val->i64', thunk]],
                                [
                                    'let',
                                    [[sp_rc, i64, [call, "rt_acr_par_spawn_green", wclo]]],
                                    [
                                        'if',
                                        ['==', sp_rc, 1],
                                        [progn, ['store-rel', i64, ['i64->ptr', ['-', ['val->i64', fval], 5]], 16, cell], [ret, fval]]
                                    ],
                                    ['call-void', "rt_w1s_fut_weak_unreg", cell],
                                    [store, i64, ['i64->ptr', cell], 8, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                                    [store, i64, ['i64->ptr', cell], 16, 0],
                                    ['call-void', "rt_w2p_msg_free", cell],
                                    [
                                        'if',
                                        ['==', sp_rc, -2],
                                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_par_msg_xfer_cell"]], [ret, [nil]]]
                                    ]
                                ]
                            ],
                            [
                                progn,
                                [store, i64, ['i64->ptr', cell], 8, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                                [store, i64, ['i64->ptr', cell], 16, 0],
                                ['call-void', "rt_w2p_msg_free", cell]
                            ]
                        ],
                        [
                            'let',
                            [[fp, i64, ['-', ['val->i64', fval], 5]]],
                            ['call-void', "rt_rem_slot", ['+', fp, 8], ['val->i64', thunk]],
                            ['store-rel', i64, ['i64->ptr', fp], 16, 1],
                            [ret, fval]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_force",
            [[fut, val]],
            '->',
            [val],
            ['call-void', "rt_w2p_fut_drain_dead", ['tc-load', base]],
            [
                'let',
                [[w, i64, ['val->i64', fut]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', w, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 176]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_par_msg_not_fut"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[st, i64, ['load-acq', i64, ['i64->ptr', ['-', w, 5]], 16]]],
                    ['if', ['==', st, 0], [ret, [load, val, ['i64->ptr', ['-', w, 5]], 8]]],
                    [
                        'if',
                        ['==', st, 2],
                        [
                            'let',
                            [[emsg, val, [load, val, ['i64->ptr', ['-', w, 5]], 8]]],
                            ['call-void', "rt_fatal_str", emsg],
                            [ret, [nil]]
                        ]
                    ],
                    [
                        'if',
                        ['==', st, 1],
                        [
                            'let*',
                            [
                                [th, val, [load, val, ['i64->ptr', ['-', w, 5]], 8]],
                                [rv, val, [call, "rt_call_clo_task", th, 0, 0]],
                                [fobj0, i64, ['-', ['val->i64', fut], 5]]
                            ],
                            [
                                'if',
                                ['!=', [call, "rt_acr_par_can_cache", fobj0, 0], 0],
                                [
                                    'let',
                                    [[flk, i64, ['sym-addr', "rt_pool_fut_lock"]]],
                                    ['call-void', "rt_spin_lock", flk],
                                    ['call-void', "rt_w2p_tc_lock_set", 32],
                                    [
                                        'let',
                                        [[fobj, i64, ['-', ['val->i64', fut], 5]]],
                                        [
                                            'if',
                                            ['==', ['load-acq', i64, ['i64->ptr', fobj], 16], 1],
                                            [
                                                progn,
                                                ['call-void', "rt_rem_slot", ['+', fobj, 8], ['val->i64', rv]],
                                                ['store-rel', i64, ['i64->ptr', fobj], 16, 0]
                                            ]
                                        ]
                                    ],
                                    ['call-void', "rt_w2p_tc_lock_clr", 32],
                                    ['call-void', "rt_spin_unlock", flk]
                                ]
                            ],
                            [ret, rv]
                        ]
                    ],
                    [
                        'let*',
                        [[cell, i64, st], [cst, i64, ['load-acq', i64, ['i64->ptr', cell], 0]]],
                        [
                            'if',
                            ['==', cst, 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', ['tc-load', sandbox], 2],
                                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_par_msg_sb_fut"]], [ret, [nil]]]
                                ],
                                [
                                    'let',
                                    [
                                        [act, i64, [call, "rt_acr_current_actor"]],
                                        [wnode, i64, ['ptr->i64', [alloca, 24]]],
                                        [lk, i64, ['+', cell, 8]],
                                        [enqueued, i64, 0]
                                    ],
                                    ['call-void', "rt_spin_lock", lk],
                                    ['set!', cst, ['load-acq', i64, ['i64->ptr', cell], 0]],
                                    [
                                        'if',
                                        ['==', cst, 0],
                                        [
                                            progn,
                                            ['store-rel', i64, ['i64->ptr', act], 216, 0],
                                            [xadd, i64, ['i64->ptr', act], 208, 1],
                                            [store, i64, ['i64->ptr', wnode], 0, act],
                                            [store, i64, ['i64->ptr', wnode], 8, [load, i64, ['i64->ptr', cell], 16]],
                                            [store, i64, ['i64->ptr', wnode], 16, 0],
                                            [store, i64, ['i64->ptr', cell], 16, wnode],
                                            ['set!', enqueued, 1]
                                        ]
                                    ],
                                    ['call-void', "rt_spin_unlock", lk],
                                    [
                                        'if',
                                        ['!=', enqueued, 0],
                                        [
                                            progn,
                                            [
                                                while,
                                                ['==', ['load-acq', i64, ['i64->ptr', wnode], 16], 0],
                                                ['call-void', "rt_acr_park_wait_io", act]
                                            ],
                                            ['set!', cst, ['load-acq', i64, ['i64->ptr', cell], 0]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[enc, i64, ['load-acq', i64, ['i64->ptr', cell], 40]]],
                            [
                                'if',
                                ['==', cst, 1],
                                [
                                    'let',
                                    [[dv, val, [call, "rt_w2p_pool_dec_out", enc, 1]]],
                                    [tailcall, "rt_acr_par_cache_and_free", fut, dv, cell, 0]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [err_msg, val, [call, "rt_w2p_pool_dec_out", enc, 1]],
                                    [
                                        emsg,
                                        val,
                                        ['if', ['==', ['and', ['val->i64', err_msg], 7], 2], err_msg, [call, "rt_b_format_sexp", err_msg]]
                                    ]
                                ],
                                [call, "rt_acr_par_cache_and_free", fut, emsg, cell, 1],
                                ['call-void', "rt_fatal_str", emsg],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Collect the vector and list parallel mapping entry points.
% local
xa_acr_par_map_abi() ->
    [
        [
            routine,
            "rt_acr_pmap_vec",
            [[fn, val], [v, val]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', ['val->i64', fn], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            [
                'let',
                [[wv, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wv, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248], 104]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                ],
                ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', fn]],
                ['call-void', "rt_ext_bytes_prescan_no_host", wv],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', ['-', wv, 5]], 8]]],
                    ['if', ['==', n, 0], [ret, [call, "rt_w2p_alloc_vec_nil", 0]]],
                    [
                        'if',
                        ['or', ['==', ['tc-load', sandbox], 2], ['<', n, 4]],
                        [
                            'let',
                            [
                                [out, val, [call, "rt_w2p_alloc_vec_nil", n]],
                                [av, val, [call, "rt_w2p_alloc_vec_nil", 1]],
                                [i, i64, 0]
                            ],
                            [
                                while,
                                ['<', i, n],
                                ['call-void', "rt_w1s_sb_tick"],
                                [
                                    'let',
                                    [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16]]],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av], 5], 16], ['val->i64', el]],
                                    [
                                        'let',
                                        [[rv, val, [call, "rt_call_clo_task_vec", fn, av]]],
                                        [
                                            'call-void',
                                            "rt_rem_slot",
                                            ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', i, 8]]],
                                            ['val->i64', rv]
                                        ]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [ret, out]
                        ]
                    ],
                    ['call-void', "rt_acr_ensure_sched"],
                    [
                        'let*',
                        [
                            [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                            [nc0, i64, [shl, nw, 2]],
                            [nc1, i64, ['if', ['<', nc0, 2], 2, ['if', ['>', nc0, 256], 256, nc0]]],
                            [nchunks, i64, ['if', ['>', nc1, n], n, nc1]],
                            [cfuts, val, [call, "rt_w2p_alloc_vec_nil", nchunks]],
                            [c, i64, 1]
                        ],
                        [
                            while,
                            ['<', c, nchunks],
                            [
                                'let*',
                                [
                                    [lo, i64, [udiv, ['*', c, n], nchunks]],
                                    [hi, i64, [udiv, ['*', ['+', c, 1], n], nchunks]],
                                    [subv, val, [call, "rt_acr_par_slice_vec", v, lo, hi]],
                                    [cclo, val, [call, "rt_alloc_clo", ['sym-addr', "rt_w2p_pmap_chunk_entry"], 0, 4, [nil]]]
                                ],
                                [store, val, ['i64->ptr', ['-', ['val->i64', cclo], 4]], 56, ['fix-word', 0]],
                                [store, val, ['i64->ptr', ['-', ['val->i64', cclo], 4]], 64, ['fix-word', [shl, ['-', hi, lo], 3]]],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', cclo], 4], 40], ['val->i64', fn]],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', cclo], 4], 48], ['val->i64', subv]],
                                [
                                    'let',
                                    [[f, val, [call, "rt_acr_future", cclo]]],
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['-', ['val->i64', cfuts], 5], ['+', 16, ['*', c, 8]]],
                                        ['val->i64', f]
                                    ]
                                ]
                            ],
                            ['set!', c, ['+', c, 1]]
                        ],
                        [
                            'let*',
                            [
                                [hi0, i64, [udiv, n, nchunks]],
                                [out, val, [call, "rt_w2p_alloc_vec_nil", n]],
                                [av, val, [call, "rt_w2p_alloc_vec_nil", 1]],
                                [i, i64, 0]
                            ],
                            [
                                while,
                                ['<', i, hi0],
                                [
                                    'let',
                                    [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16]]],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av], 5], 16], ['val->i64', el]],
                                    [
                                        'let',
                                        [[rv, val, [call, "rt_call_clo_task_vec", fn, av]]],
                                        [
                                            'call-void',
                                            "rt_rem_slot",
                                            ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', i, 8]]],
                                            ['val->i64', rv]
                                        ]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [
                                'let',
                                [[wp, i64, hi0], [ci, i64, 1]],
                                [
                                    while,
                                    ['<', ci, nchunks],
                                    [
                                        'let*',
                                        [
                                            [f, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', cfuts], 5]], ci, 8, 16]],
                                            [subres, val, [call, "rt_acr_force", f]],
                                            [sn, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', subres], 5]], 8]],
                                            [si, i64, 0]
                                        ],
                                        [
                                            while,
                                            ['<', si, sn],
                                            [
                                                'let',
                                                [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', subres], 5]], si, 8, 16]]],
                                                [
                                                    'call-void',
                                                    "rt_rem_slot",
                                                    ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', wp, 8]]],
                                                    ['val->i64', el]
                                                ]
                                            ],
                                            ['set!', wp, ['+', wp, 1]],
                                            ['set!', si, ['+', si, 1]]
                                        ]
                                    ],
                                    ['set!', ci, ['+', ci, 1]]
                                ]
                            ],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_pmap",
            [[fn, val], [xs, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], [progn, ['call-void', "rt_sb_cap_err"], [ret, [nil]]]],
            [
                'if',
                ['!=', ['and', ['val->i64', fn], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', fn]],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', xs]],
            ['if', ['==', ['val->i64', xs], 7], [ret, [nil]]],
            [
                'let',
                [[cur, val, xs], [cnt, i64, 0]],
                [
                    while,
                    ['!=', ['val->i64', cur], 7],
                    [
                        'if',
                        ['!=', ['and', ['val->i64', cur], 7], 1],
                        [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]
                    ],
                    ['set!', cnt, ['+', cnt, 1]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                [
                    'if',
                    ['<', cnt, 4],
                    [
                        'let',
                        [[racc, val, [nil]], [c3, val, xs], [av, val, [call, "rt_w2p_alloc_vec_nil", 1]]],
                        [
                            while,
                            ['==', ['and', ['val->i64', c3], 7], 1],
                            [
                                'let',
                                [
                                    [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', c3], 1]], 8]],
                                    [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', c3], 1]], 16]]
                                ],
                                ['set!', c3, tl],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av], 5], 16], ['val->i64', hd]],
                                [
                                    'let',
                                    [[rv, val, [call, "rt_call_clo_task_vec", fn, av]]],
                                    ['set!', racc, [call, "rt_b_cons", rv, racc]]
                                ]
                            ]
                        ],
                        [ret, [call, "rt_b_reverse", racc]]
                    ]
                ],
                [
                    'let',
                    [[v, val, [call, "rt_w2p_alloc_vec_nil", cnt]], [c2, val, xs], [i, i64, 0]],
                    [
                        while,
                        ['<', i, cnt],
                        [
                            'let',
                            [
                                [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 8]],
                                [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 16]]
                            ],
                            [
                                'call-void',
                                "rt_rem_slot",
                                ['+', ['-', ['val->i64', v], 5], ['+', 16, ['*', i, 8]]],
                                ['val->i64', hd]
                            ],
                            ['set!', c2, tl]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'let',
                        [[rv, val, [call, "rt_acr_pmap_vec", fn, v]], [acc, val, [nil]], [k, i64, ['-', cnt, 1]]],
                        [
                            while,
                            ['>=', k, 0],
                            [
                                'let',
                                [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', rv], 5]], k, 8, 16]]],
                                ['set!', acc, [call, "rt_b_cons", el, acc]]
                            ],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ]
            ]
        ]
    ].

%% Provide the parallel map-reduce entry point.
% local
xa_acr_par_fold_abi() ->
    [
        [
            routine,
            "rt_acr_pfold",
            [[map_fn, val], [combine, val], [init, val], [xs, val]],
            '->',
            [val],
            [
                'if',
                ['or', ['!=', ['and', ['val->i64', map_fn], 7], 4], ['!=', ['and', ['val->i64', combine], 7], 4]],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', map_fn]],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', combine]],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', init]],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', xs]],
            ['if', ['==', ['val->i64', xs], 7], [ret, init]],
            [
                'let',
                [[is_list, i64, 0], [sub, i64, 0], [n, i64, 0], [wx, i64, ['val->i64', xs]]],
                [
                    'if',
                    ['==', ['and', wx, 7], 1],
                    [
                        'let',
                        [[cur, val, xs]],
                        ['set!', is_list, 1],
                        [
                            while,
                            ['!=', ['val->i64', cur], 7],
                            [
                                'if',
                                ['!=', ['and', ['val->i64', cur], 7], 1],
                                [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]
                            ],
                            ['set!', n, ['+', n, 1]],
                            ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                        ]
                    ],
                    [
                        'if',
                        ['==', ['and', wx, 7], 5],
                        [
                            progn,
                            ['set!', sub, ['and', [load, i64, ['i64->ptr', ['-', wx, 5]], 0], 248]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', sub, 104],
                                    ['==', sub, 136],
                                    ['==', sub, 56],
                                    ['==', sub, 88],
                                    ['==', sub, 184],
                                    ['==', sub, 248]
                                ],
                                ['set!', n, [load, i64, ['i64->ptr', ['-', wx, 5]], 8]],
                                [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                            ]
                        ],
                        [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                    ]
                ],
                ['if', ['==', n, 0], [ret, init]],
                [
                    'if',
                    ['or', ['==', ['tc-load', sandbox], 2], ['<', n, 64]],
                    [
                        'let*',
                        [
                            [k0, i64, [shr, n, 5]],
                            [nchunks, i64, ['if', ['<', k0, 1], 1, ['if', ['>', k0, 4096], 4096, k0]]],
                            [c, i64, 0],
                            [idx, i64, 0],
                            [cur, val, xs],
                            [total, val, init],
                            [av1, val, [call, "rt_w2p_alloc_vec_nil", 1]],
                            [av2, val, [call, "rt_w2p_alloc_vec_nil", 2]]
                        ],
                        [
                            while,
                            ['<', c, nchunks],
                            [
                                'let',
                                [[hi, i64, [udiv, ['*', ['+', c, 1], n], nchunks]], [cacc, val, init]],
                                [
                                    while,
                                    ['<', idx, hi],
                                    ['call-void', "rt_w1s_sb_tick"],
                                    [
                                        'let',
                                        [[el, val, [nil]]],
                                        [
                                            'if',
                                            ['!=', is_list, 0],
                                            [
                                                progn,
                                                ['set!', el, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                                ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                                            ],
                                            ['set!', el, [call, "rt_w2p_coll_elem", xs, idx]]
                                        ],
                                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av1], 5], 16], ['val->i64', el]],
                                        [
                                            'let',
                                            [[mv, val, [call, "rt_call_clo_task_vec", map_fn, av1]]],
                                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', cacc]],
                                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 24], ['val->i64', mv]],
                                            ['set!', cacc, [call, "rt_call_clo_task_vec", combine, av2]]
                                        ]
                                    ],
                                    ['set!', idx, ['+', idx, 1]]
                                ],
                                [
                                    'if',
                                    ['==', c, 0],
                                    ['set!', total, cacc],
                                    [
                                        progn,
                                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', total]],
                                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 24], ['val->i64', cacc]],
                                        ['set!', total, [call, "rt_call_clo_task_vec", combine, av2]]
                                    ]
                                ]
                            ],
                            ['set!', c, ['+', c, 1]]
                        ],
                        [ret, total]
                    ]
                ],
                ['call-void', "rt_acr_ensure_sched"],
                [
                    'let',
                    [[coll, val, xs]],
                    [
                        'if',
                        ['!=', is_list, 0],
                        [
                            'let',
                            [[v, val, [call, "rt_w2p_alloc_vec_nil", n]], [c2, val, xs], [i, i64, 0]],
                            [
                                while,
                                ['<', i, n],
                                [
                                    'let',
                                    [
                                        [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 8]],
                                        [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 16]]
                                    ],
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['-', ['val->i64', v], 5], ['+', 16, ['*', i, 8]]],
                                        ['val->i64', hd]
                                    ],
                                    ['set!', c2, tl]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            ['set!', coll, v],
                            ['set!', sub, 104]
                        ]
                    ],
                    [tailcall, "rt_acr_pfold_par", map_fn, combine, init, coll, n, sub]
                ]
            ]
        ]
    ].

%% Provide the chunk-group distribution of a large pfold.
% local
xa_acr_par_fold_par() ->
    [
        [
            routine,
            "rt_acr_pfold_par",
            [[map_fn, val], [combine, val], [init, val], [coll, val], [n, i64], [sub, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                    [max_g0, i64, [shl, nw, 2]],
                    [max_g, i64, ['if', ['<', max_g0, 2], 2, ['if', ['>', max_g0, 256], 256, max_g0]]],
                    [k0, i64, [shr, n, 5]],
                    [nchunks, i64, ['if', ['<', k0, 1], 1, ['if', ['>', k0, 4096], 4096, k0]]],
                    [ngroups, i64, ['if', ['>', nchunks, max_g], max_g, nchunks]],
                    [gfuts, val, [call, "rt_w2p_alloc_vec_nil", ngroups]],
                    [g, i64, 1]
                ],
                [
                    while,
                    ['<', g, ngroups],
                    [
                        'let*',
                        [
                            [c_lo, i64, [udiv, ['*', g, nchunks], ngroups]],
                            [c_hi, i64, [udiv, ['*', ['+', g, 1], nchunks], ngroups]],
                            [e_lo, i64, [udiv, ['*', c_lo, n], nchunks]],
                            [g_coll, val, coll],
                            [base, i64, 0]
                        ],
                        [
                            'if',
                            ['==', sub, 104],
                            [
                                progn,
                                ['set!', g_coll, [call, "rt_acr_par_slice_vec", coll, e_lo, [udiv, ['*', c_hi, n], nchunks]]],
                                ['set!', base, e_lo]
                            ]
                        ],
                        [
                            'let',
                            [[gclo, val, [call, "rt_alloc_clo", ['sym-addr', "rt_acr_pfold_group_entry"], 0, 9, [nil]]]],
                            [store, val, ['i64->ptr', ['-', ['val->i64', gclo], 4]], 72, ['fix-word', [shl, c_lo, 3]]],
                            [store, val, ['i64->ptr', ['-', ['val->i64', gclo], 4]], 80, ['fix-word', [shl, c_hi, 3]]],
                            [store, val, ['i64->ptr', ['-', ['val->i64', gclo], 4]], 88, ['fix-word', [shl, n, 3]]],
                            [store, val, ['i64->ptr', ['-', ['val->i64', gclo], 4]], 96, ['fix-word', [shl, nchunks, 3]]],
                            [store, val, ['i64->ptr', ['-', ['val->i64', gclo], 4]], 104, ['fix-word', [shl, base, 3]]],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', gclo], 4], 40], ['val->i64', map_fn]],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', gclo], 4], 48], ['val->i64', combine]],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', gclo], 4], 56], ['val->i64', init]],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', gclo], 4], 64], ['val->i64', g_coll]],
                            [
                                'let',
                                [[f, val, [call, "rt_acr_future", gclo]]],
                                [
                                    'call-void',
                                    "rt_rem_slot",
                                    ['+', ['-', ['val->i64', gfuts], 5], ['+', 16, ['*', g, 8]]],
                                    ['val->i64', f]
                                ]
                            ]
                        ]
                    ],
                    ['set!', g, ['+', g, 1]]
                ],
                [
                    'let',
                    [
                        [acc, val, init],
                        [av2, val, [call, "rt_w2p_alloc_vec_nil", 2]],
                        [c, i64, 0],
                        [c0_hi, i64, [udiv, nchunks, ngroups]]
                    ],
                    [
                        while,
                        ['<', c, c0_hi],
                        [
                            'let',
                            [
                                [
                                    r,
                                    val,
                                    [
                                        call,
                                        "rt_acr_pfold_chunk_inline",
                                        map_fn,
                                        combine,
                                        init,
                                        coll,
                                        sub,
                                        [udiv, ['*', c, n], nchunks],
                                        [udiv, ['*', ['+', c, 1], n], nchunks]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', c, 0],
                                ['set!', acc, r],
                                [
                                    progn,
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', acc]],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 24], ['val->i64', r]],
                                    ['set!', acc, [call, "rt_call_clo_task_vec", combine, av2]]
                                ]
                            ]
                        ],
                        ['set!', c, ['+', c, 1]]
                    ],
                    [
                        'let',
                        [[gi, i64, 1]],
                        [
                            while,
                            ['<', gi, ngroups],
                            [
                                'let*',
                                [
                                    [
                                        rv,
                                        val,
                                        [call, "rt_acr_force", [loadx, val, ['i64->ptr', ['-', ['val->i64', gfuts], 5]], gi, 8, 16]]
                                    ],
                                    [k, i64, [sar, ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', rv], 5]], 16]], 3]],
                                    [m, i64, ['-', [udiv, ['*', ['+', gi, 1], nchunks], ngroups], [udiv, ['*', gi, nchunks], ngroups]]],
                                    [j, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', j, k],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', acc]],
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['-', ['val->i64', av2], 5], 24],
                                        ['val->i64', [loadx, val, ['i64->ptr', ['-', ['val->i64', rv], 5]], ['+', j, 2], 8, 16]]
                                    ],
                                    ['set!', acc, [call, "rt_call_clo_task_vec", combine, av2]],
                                    ['set!', j, ['+', j, 1]]
                                ],
                                [
                                    'if',
                                    ['<', k, m],
                                    [
                                        'let*',
                                        [
                                            [err, val, [load, val, ['i64->ptr', ['-', ['val->i64', rv], 5]], 24]],
                                            [emsg, val, ['if', ['==', ['and', ['val->i64', err], 7], 2], err, [call, "rt_b_format_sexp", err]]]
                                        ],
                                        ['call-void', "rt_fatal_str", emsg],
                                        [ret, [nil]]
                                    ]
                                ]
                            ],
                            ['set!', gi, ['+', gi, 1]]
                        ]
                    ],
                    [ret, acc]
                ]
            ]
        ]
    ].

%% Provide the per-chunk folds of a large pfold.
% local
xa_acr_par_fold_chunks() ->
    [
        [
            routine,
            "rt_acr_pfold_group_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', self], 4]]],
                    [map_fn, val, [load, val, sp, 40]],
                    [comb, val, [load, val, sp, 48]],
                    [init, val, [load, val, sp, 56]],
                    [coll, val, [load, val, sp, 64]],
                    [c_lo, i64, [sar, ['val->i64', [load, val, sp, 72]], 3]],
                    [c_hi, i64, [sar, ['val->i64', [load, val, sp, 80]], 3]],
                    [n, i64, [sar, ['val->i64', [load, val, sp, 88]], 3]],
                    [nchunks, i64, [sar, ['val->i64', [load, val, sp, 96]], 3]],
                    [base, i64, [sar, ['val->i64', [load, val, sp, 104]], 3]],
                    [out, val, [call, "rt_w2p_alloc_vec_nil", ['+', ['-', c_hi, c_lo], 2]]],
                    [c, i64, c_lo],
                    [k, i64, 0]
                ],
                [
                    while,
                    ['<', c, c_hi],
                    [
                        'let',
                        [[cclo, val, [call, "rt_alloc_clo", ['sym-addr', "rt_w2p_pfold_chunk_entry"], 0, 6, [nil]]]],
                        [
                            store,
                            val,
                            ['i64->ptr', ['-', ['val->i64', cclo], 4]],
                            72,
                            ['fix-word', [shl, ['-', [udiv, ['*', c, n], nchunks], base], 3]]
                        ],
                        [
                            store,
                            val,
                            ['i64->ptr', ['-', ['val->i64', cclo], 4]],
                            80,
                            ['fix-word', [shl, ['-', [udiv, ['*', ['+', c, 1], n], nchunks], base], 3]]
                        ],
                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', cclo], 4], 40], ['val->i64', map_fn]],
                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', cclo], 4], 48], ['val->i64', comb]],
                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', cclo], 4], 56], ['val->i64', init]],
                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', cclo], 4], 64], ['val->i64', coll]],
                        [
                            'let*',
                            [
                                [res, val, ['call-rt', "rt_b_xa_try", cclo]],
                                [tag, val, [load, val, ['i64->ptr', ['-', ['val->i64', res], 5]], 16]],
                                [payload, val, [load, val, ['i64->ptr', ['-', ['val->i64', res], 5]], 24]]
                            ],
                            [
                                'if',
                                ['==', [call, "rt_w2p_is_ok_sym", tag], 0],
                                [
                                    progn,
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', out], 5], 24], ['val->i64', payload]],
                                    ['set!', c, c_hi]
                                ],
                                [
                                    progn,
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['-', ['val->i64', out], 5], ['+', 32, ['*', k, 8]]],
                                        ['val->i64', payload]
                                    ],
                                    ['set!', k, ['+', k, 1]],
                                    ['set!', c, ['+', c, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [store, val, ['i64->ptr', ['-', ['val->i64', out], 5]], 16, ['fix-word', [shl, k, 3]]],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_acr_pfold_chunk_inline",
            [[map_fn, val], [combine, val], [init, val], [coll, val], [sub, i64], [lo, i64], [hi, i64]],
            '->',
            [val],
            [
                'let',
                [
                    [acc, val, init],
                    [av1, val, [call, "rt_w2p_alloc_vec_nil", 1]],
                    [av2, val, [call, "rt_w2p_alloc_vec_nil", 2]],
                    [i, i64, lo]
                ],
                [
                    while,
                    ['<', i, hi],
                    [
                        'let',
                        [
                            [
                                el,
                                val,
                                [
                                    'if',
                                    ['==', sub, 104],
                                    [loadx, val, ['i64->ptr', ['-', ['val->i64', coll], 5]], i, 8, 16],
                                    [call, "rt_w2p_coll_elem", coll, i]
                                ]
                            ]
                        ],
                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av1], 5], 16], ['val->i64', el]],
                        [
                            'let',
                            [[mv, val, [call, "rt_call_clo_task_vec", map_fn, av1]]],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', acc]],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 24], ['val->i64', mv]],
                            ['set!', acc, [call, "rt_call_clo_task_vec", combine, av2]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, acc]
            ]
        ]
    ].

%% Provide the parallel thunk-vector entry point.
% local
xa_acr_par_run_abi() ->
    [
        [
            routine,
            "rt_acr_par_run",
            [[thunks, val]],
            '->',
            [val],
            [
                'let',
                [[wt, i64, ['val->i64', thunks]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wt, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wt, 5]], 0], 248], 104]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                ],
                ['call-void', "rt_ext_bytes_prescan_no_host", wt],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', ['-', wt, 5]], 8]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let',
                            [[th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], i, 8, 16]]],
                            [
                                'if',
                                ['!=', ['and', ['val->i64', th], 7], 4],
                                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['if', ['==', n, 0], [ret, [call, "rt_w2p_alloc_vec_nil", 0]]],
                    [
                        'if',
                        ['or', ['==', ['tc-load', sandbox], 2], ['==', n, 1]],
                        [
                            'let',
                            [[out, val, [call, "rt_w2p_alloc_vec_nil", n]], [k, i64, 0]],
                            [
                                while,
                                ['<', k, n],
                                ['call-void', "rt_w1s_sb_tick"],
                                [
                                    'let*',
                                    [
                                        [th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], k, 8, 16]],
                                        [rv, val, [call, "rt_call_clo_task", th, 0, 0]]
                                    ],
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', k, 8]]],
                                        ['val->i64', rv]
                                    ]
                                ],
                                ['set!', k, ['+', k, 1]]
                            ],
                            [ret, out]
                        ]
                    ],
                    ['call-void', "rt_acr_ensure_sched"],
                    [
                        'let*',
                        [
                            [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                            [max_dir0, i64, [shl, nw, 2]],
                            [max_dir, i64, ['if', ['<', max_dir0, 16], 16, ['if', ['>', max_dir0, 256], 256, max_dir0]]]
                        ],
                        [
                            'if',
                            ['<=', n, max_dir],
                            [
                                'let',
                                [[out, val, [call, "rt_w2p_alloc_vec_nil", n]], [k, i64, 1]],
                                [
                                    while,
                                    ['<', k, n],
                                    [
                                        'let*',
                                        [
                                            [th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], k, 8, 16]],
                                            [f, val, [call, "rt_acr_future", th]]
                                        ],
                                        [
                                            'call-void',
                                            "rt_rem_slot",
                                            ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', k, 8]]],
                                            ['val->i64', f]
                                        ]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [
                                    'let*',
                                    [
                                        [th0, val, [load, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], 16]],
                                        [r0, val, [call, "rt_call_clo_task", th0, 0, 0]]
                                    ],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', out], 5], 16], ['val->i64', r0]]
                                ],
                                [
                                    'let',
                                    [[m, i64, 1]],
                                    [
                                        while,
                                        ['<', m, n],
                                        [
                                            'let*',
                                            [
                                                [f, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', out], 5]], m, 8, 16]],
                                                [rm, val, [call, "rt_acr_force", f]]
                                            ],
                                            [
                                                'call-void',
                                                "rt_rem_slot",
                                                ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', m, 8]]],
                                                ['val->i64', rm]
                                            ]
                                        ],
                                        ['set!', m, ['+', m, 1]]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ],
                        [
                            'let*',
                            [[nchunks, i64, max_dir], [cfuts, val, [call, "rt_w2p_alloc_vec_nil", nchunks]], [c, i64, 1]],
                            [
                                while,
                                ['<', c, nchunks],
                                [
                                    'let*',
                                    [
                                        [lo, i64, [udiv, ['*', c, n], nchunks]],
                                        [hi, i64, [udiv, ['*', ['+', c, 1], n], nchunks]],
                                        [subv, val, [call, "rt_acr_par_slice_vec", thunks, lo, hi]],
                                        [cclo, val, [call, "rt_alloc_clo", ['sym-addr', "rt_acr_par_run_chunk_entry"], 0, 1, [nil]]]
                                    ],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', cclo], 4], 40], ['val->i64', subv]],
                                    [
                                        'let',
                                        [[f, val, [call, "rt_acr_future", cclo]]],
                                        [
                                            'call-void',
                                            "rt_rem_slot",
                                            ['+', ['-', ['val->i64', cfuts], 5], ['+', 16, ['*', c, 8]]],
                                            ['val->i64', f]
                                        ]
                                    ]
                                ],
                                ['set!', c, ['+', c, 1]]
                            ],
                            [
                                'let*',
                                [[hi0, i64, [udiv, n, nchunks]], [out, val, [call, "rt_w2p_alloc_vec_nil", n]], [k, i64, 0]],
                                [
                                    while,
                                    ['<', k, hi0],
                                    [
                                        'let*',
                                        [
                                            [th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], k, 8, 16]],
                                            [rv, val, [call, "rt_call_clo_task", th, 0, 0]]
                                        ],
                                        [
                                            'call-void',
                                            "rt_rem_slot",
                                            ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', k, 8]]],
                                            ['val->i64', rv]
                                        ]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [
                                    'let',
                                    [[wp, i64, hi0], [ci, i64, 1]],
                                    [
                                        while,
                                        ['<', ci, nchunks],
                                        [
                                            'let*',
                                            [
                                                [f, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', cfuts], 5]], ci, 8, 16]],
                                                [subres, val, [call, "rt_acr_force", f]],
                                                [sn, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', subres], 5]], 8]],
                                                [si, i64, 0]
                                            ],
                                            [
                                                while,
                                                ['<', si, sn],
                                                [
                                                    'let',
                                                    [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', subres], 5]], si, 8, 16]]],
                                                    [
                                                        'call-void',
                                                        "rt_rem_slot",
                                                        ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', wp, 8]]],
                                                        ['val->i64', el]
                                                    ]
                                                ],
                                                ['set!', wp, ['+', wp, 1]],
                                                ['set!', si, ['+', si, 1]]
                                            ]
                                        ],
                                        ['set!', ci, ['+', ci, 1]]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Return the public structured-parallelism ABI routines in manifest order.
% local
xa_acr_par_abi_routines() ->
    xa_append_fast(
        xa_acr_par_future_abi(),
        xa_append_fast(
            xa_acr_par_map_abi(),
            xa_append_fast(
                xa_acr_par_fold_abi(),
                xa_append_fast(
                    xa_acr_par_fold_par(),
                    xa_append_fast(xa_acr_par_fold_chunks(), xa_acr_par_run_abi())
                )
            )
        )
    ).

%% Return the complete list of trusted Alien-S v2 forms for the ACR structured parallelism module.
xa_acr_par_forms() ->
    xa_acr_par_concat([xa_acr_par_data_forms(), xa_acr_par_helper_routines(), xa_acr_par_abi_routines()]).

%% Return the exact signature allowlist matching every (routine ...) in xa-acr-par-forms.
xa_acr_par_expected_sigs() ->
    [
        ["rt_acr_par_spawn_green", ["val"], ["i64"]],
        ["rt_acr_par_fut_worker", nil, ["val"]],
        ["rt_acr_par_owner_key", nil, ["i64"]],
        ["rt_acr_par_can_cache", ["i64", "i64"], ["i64"]],
        ["rt_acr_par_cache_and_free", ["val", "val", "i64", "i64"], ["val"]],
        ["rt_acr_par_run_chunk_entry", nil, ["val"]],
        ["rt_acr_par_slice_vec", ["val", "i64", "i64"], ["val"]],
        ["rt_acr_future", ["val"], ["val"]],
        ["rt_acr_force", ["val"], ["val"]],
        ["rt_acr_pmap_vec", ["val", "val"], ["val"]],
        ["rt_acr_pmap", ["val", "val"], ["val"]],
        ["rt_acr_pfold", ["val", "val", "val", "val"], ["val"]],
        ["rt_acr_pfold_par", ["val", "val", "val", "val", "i64", "i64"], ["val"]],
        ["rt_acr_pfold_group_entry", nil, ["val"]],
        ["rt_acr_pfold_chunk_inline", ["val", "val", "val", "val", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_par_run", ["val"], ["val"]]
    ].

%% Extend fn-lbl-map with first-class ACR parallel builtin closure mappings.
xa_acr_par_bclo_fn_lbls(FnLblMap) ->
    _Th1 = FnLblMap,
    _Th2 = xa_sb_put("__acr_b_future", ["rt_acr_future", "rt_acr_clo_future", 1], _Th1),
    _Th3 = xa_sb_put("__acr_b_force", ["rt_acr_force", "rt_acr_clo_force", 1], _Th2),
    _Th4 = xa_sb_put("__acr_b_pmap", ["rt_acr_pmap", "rt_acr_clo_pmap", 2], _Th3),
    _Th5 = xa_sb_put("__acr_b_pmap_vec", ["rt_acr_pmap_vec", "rt_acr_clo_pmap_vec", 2], _Th4),
    _Th6 = xa_sb_put("__acr_b_pfold", ["rt_acr_pfold", "rt_acr_clo_pfold", 4], _Th5),
    xa_sb_put("__acr_b_par_run", ["rt_acr_par_run", "rt_acr_clo_par_run", 1], _Th6).

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

