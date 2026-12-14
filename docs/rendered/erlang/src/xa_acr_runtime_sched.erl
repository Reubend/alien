% [Alien pure view (erlang) | 36 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_rt_data_sleep_ir/1, xa_acr_rt_sched_routines/0]).

%% Emit worker-local pooling and initial actor context setup.
% local
xa_acr_rt_sched_init_tc() ->
    [
        [
            routine,
            "rt_acr_pool_pop",
            [[w, i64], [ssz, i64]],
            '->',
            [i64, i64, i64, i64],
            [attrs, noguard],
            ['call-void', "rt_spin_lock", w],
            [
                'let',
                [[phead, i64, ['@l', w, 128]]],
                [
                    'if',
                    ['and', ['!=', phead, 0], ['==', ['@l', ['+', phead, 122960], 0], ssz]],
                    [
                        'let',
                        [[pcnt, i64, ['@l', w, 136]]],
                        ['@s', w, 128, ['@l', ['+', phead, 122944], 0]],
                        ['if', ['>', pcnt, 0], ['@s', w, 136, ['-', pcnt, 1]]],
                        ['call-void', "rt_spin_unlock", w],
                        [
                            ret,
                            phead,
                            ['@l', ['+', phead, 122952], 0],
                            ['@l', ['+', phead, 122968], 0],
                            ['@l', ['+', phead, 122976], 0]
                        ]
                    ]
                ]
            ],
            ['call-void', "rt_spin_unlock", w],
            [ret, 0, 0, 0, 0]
        ],
        [
            routine,
            "rt_acr_init_tc",
            [[act, i64], [w, i64], [ns, i64], [rb, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [tc, i64, ['@l', act, 32]],
                    [stk, i64, ['@l', act, 40]],
                    [ssz, i64, ['@l', act, 48]],
                    [slab_on, i64, ['@gla', "acr_slab_enabled"]],
                    [top, i64, ['if', ['==', slab_on, 0], tc, ['+', ['+', stk, ssz], 2560]]],
                    [tp, ptr, ['i64->ptr', tc]],
                    [nsz, i64, ['@gla', "acr_nursery_bytes"]],
                    [guard_off, i64, ['@gla', "acr_guard_bytes"]],
                    [nid, i64, ['@gla', "rt_node_id"]]
                ],
                ['@s', ['+', tc, 63392], 0, 0],
                [store, i64, tp, 0, tc],
                [store, i64, tp, 8, ['or', [shl, nid, 32], ['and', ['@l', act, 0], 4294967295]]],
                [store, i64, tp, 16, ns],
                [store, i64, tp, 24, ['+', ns, nsz]],
                [store, i64, tp, 32, nsz],
                [store, i64, tp, 80, nsz],
                [store, i64, tp, 120, rb],
                [store, i64, tp, 136, 512],
                [store, val, tp, 232, [nil]],
                [store, val, tp, 240, [nil]],
                [store, val, tp, 248, [nil]],
                [store, val, tp, 256, [nil]],
                [store, i64, tp, 272, 1],
                [store, i64, tp, 504, ['+', stk, guard_off]],
                ['@s', ['+', tc, 122880], 0, ['@gla', "acr_slice_budget"]],
                ['@s', ['+', tc, 122888], 0, act],
                ['@s', ['+', tc, 122896], 0, w],
                ['@s', ['+', tc, 122904], 0, 0],
                ['@s', ['+', tc, 122912], 0, 0],
                ['@s', ['+', tc, 122920], 0, 0],
                ['@s', ['+', tc, 122928], 0, 0],
                ['@s', ['+', tc, 122936], 0, 0],
                ['@s', ['+', tc, 122944], 0, 0],
                ['@s', ['+', tc, 122952], 0, 0],
                ['@s', ['+', tc, 122960], 0, 0],
                ['@s', ['+', tc, 122968], 0, 0],
                ['@s', ['+', tc, 122976], 0, 0],
                ['@s', ['+', tc, 184], 0, 0],
                [
                    'let',
                    [[pol, i64, ['@gla', "acr_nursery_max"]]],
                    ['@s', ['+', tc, 122992], 0, ['if', ['<', pol, 0], ['-', 0, pol], pol]]
                ],
                ['@s', ['+', tc, 123000], 0, 0],
                [ret, [call, "rt_acr_ctx_init_frame", top, ['sym-addr', "rt_acr_actor_entry"], ns, ['+', ns, nsz]]]
            ]
        ]
    ].

%% Build locked mailbox admission, inline publication, and enqueue forms.
% local
xa_acr_rt_sched_delivery_mailbox() ->
    ['let*', [[mlen, i64, ['@l', act, 168]], [plen, i64, ['if', ['==', ['@la', act, 112], 0], ['@la', act, 224], 0]], [mcap, i64, ['@gla', "acr_max_mbox"]], [tot, i64, ['+', mlen, plen]]], ['if', ['>=', ['+', tot, 1], mcap], ['let', [[dlen, i64, 0]], ['if', ['<', tot, mcap], ['let', [[btc0, i64, ['@la', act, 32]]], ['if', ['and', ['!=', btc0, 0], ['!=', ['@la', ['+', btc0, 122960], 0], 0]], ['set!', dlen, 1]]]], ['if', ['>=', ['+', tot, dlen], mcap], [progn, ['@unspin', mlk], [ret, -1]]]]], ['if', ['and', ['==', immediate, 1], ['==', mlen, 0], ['==', plen, 0], ['>', mcap, 1], ['==', ['@la', act, 16], 4], ['==', ['@l', act, 144], 0], ['!=', ['@l', act, 128], -2]], ['let*', [[cur_tc, i64, ['tc-load', base]], [cur_act, i64, ['@l', ['+', cur_tc, 122888], 0]], [cur_w, i64, ['@l', ['+', cur_tc, 122896], 0]]], ['if', ['and', ['!=', cur_act, 0], ['!=', cur_w, 0], ['==', ['@la', act, 8], ['@l', cur_w, 72]], ['==', ['@l', cur_w, 80], 0], ['==', ['@la', cur_w, 8], 0], ['==', ['@gla', "acr_sim_seed"], 0]], ['let', [[cl_em0, i64, 0]], xa_acr_cl_owner_empty_form(cur_w, cl_em0), ['if', ['!=', cl_em0, 0], ['let', [[btc, i64, ['@l', act, 32]]], ['if', ['and', ['!=', btc, 0], ['!=', ['@l', act, 24], 0], ['==', ['@l', act, 248], 0], ['==', ['@l', ['+', btc, 122960], 0], 0]], [progn, ['@s', act, 16, 0], ['@s', ['+', btc, 122960], 0, ['xor', payload, 3]], ['let', [[old_rn, i64, [xchg, i64, ['i64->ptr', cur_w], 80, act]]], ['if', ['!=', old_rn, 0], xa_acr_cl_push_pub_form(cur_w, old_rn, nil)], ['let', [[wake_i, i64, ['if', ['and', ['==', ['@gla', "acr_idle_nappers"], 0], ['!=', ['@gla', "acr_idle_sleepers"], 0]], 1, 0]]], ['@unspin', mlk], ['if', ['!=', old_rn, 0], ['call-void', "rt_acr_wake_sleeping_peer", cur_w], ['if', ['!=', wake_i, 0], ['call-void', "rt_acr_signal_sleeping_peer", cur_w]]], [ret, 1]]]]]]]]]]], ['if', ['and', ['==', immediate, 1], ['==', mlen, 0]], [progn, ['@s', act, 200, ['xor', payload, 3]], ['if', ['and', ['==', plen, 0], ['>', mcap, 1]], ['set!', can_direct, 1]]], ['let', [[tl, i64, ['@l', act, 80]], [msg, i64, payload], [append_node, i64, 1]], ['if', ['==', immediate, 1], ['let', [[wi, i64, ['if', ['and', ['!=', tl, 0], ['!=', ['and', ['@l', tl, 16], [shl, 1, 59]], 0]], ['@l', tl, 32], 256]]], ['if', ['<', wi, 256], [progn, [storex, i64, ['i64->ptr', tl], wi, 8, 40, payload], ['@s', tl, 32, ['+', wi, 1]], ['set!', append_node, 0]], [progn, ['set!', msg, [call, "rt_acr_msg_alloc"]], ['if', ['==', msg, 0], [progn, ['call-void', "rt_spin_unlock", mlk], [ret, -2]]], ['@s', msg, 16, [shl, 1, 59]], ['@s', msg, 24, 0], ['@s', msg, 32, 1], ['@s', msg, 40, payload]]]], ['if', ['==', immediate, 2], ['let', [[c0, i64, ['@l', payload, 0]], [c1, i64, ['@l', payload, 8]], [wi, i64, ['if', ['and', ['!=', tl, 0], ['!=', ['and', ['@l', tl, 16], [shl, 1, 59]], 0]], ['@l', tl, 32], 256]]], ['if', ['<=', wi, 253], [progn, [storex, i64, ['i64->ptr', tl], wi, 8, 40, 4], [storex, i64, ['i64->ptr', tl], ['+', wi, 1], 8, 40, c0], [storex, i64, ['i64->ptr', tl], ['+', wi, 2], 8, 40, c1], ['@s', tl, 32, ['+', wi, 3]], ['set!', append_node, 0]], [progn, ['set!', msg, [call, "rt_acr_msg_alloc"]], ['if', ['==', msg, 0], [progn, ['call-void', "rt_spin_unlock", mlk], [ret, -2]]], ['@s', msg, 16, [shl, 1, 59]], ['@s', msg, 24, 0], ['@s', msg, 32, 3], ['@s', msg, 40, 4], ['@s', msg, 48, c0], ['@s', msg, 56, c1]]]]]], ['if', ['!=', append_node, 0], [progn, ['@s', msg, 0, 0], ['if', ['==', tl, 0], ['@s', act, 72, msg], ['@s', tl, 0, msg]], ['@s', act, 80, msg]]]]], ['set!', notify, ['if', ['==', mlen, 0], 1, 0]], ['@s', act, 168, ['+', mlen, 1]]].

%% Build the worker-locked wake and handoff retry loop.
% local
xa_acr_rt_sched_delivery_wake_loop() ->
    [while, ['==', 1, 1], ['set!', w, ['+', warr, ['*', widx, 192]]], ['@spin', w], ['let', [[widx2, i64, ['@l', act, 8]]], ['if', ['==', widx2, widx], ['let', [[timed, i64, ['if', ['or', ['!=', ['@l', act, 144], 0], ['==', ['@l', act, 128], -2]], 1, 0]], [sim_d, i64, ['@gla', "acr_sim_seed"]]], ['if', ['and', ['!=', timed, 0], ['==', ['@l', act, 16], 4]], ['call-void', "rt_acr_timer_remove_locked", w, act]], ['if', ['==', ['@l', act, 16], 4], [progn, ['@s', act, 16, 0], ['if', ['and', ['!=', can_direct, 0], ['==', timed, 0]], ['let', [[btc, i64, ['@l', act, 32]]], ['if', ['and', ['!=', btc, 0], ['!=', ['@l', act, 24], 0], ['==', ['@l', act, 248], 0], ['==', ['@l', ['+', btc, 122960], 0], 0]], [progn, ['@s', ['+', btc, 122960], 0, ['xor', payload, 3]], ['@s', act, 200, 0], ['@s', act, 168, 0]]]]], ['let', [[cw_cl, i64, 0]], ['if', ['!=', cur_w, 0], xa_acr_cl_len_set_form(cur_w, cw_cl)], ['if', ['and', ['!=', cur_act, 0], ['!=', cur_w, 0], ['==', sim_d, 0], ['or', ['==', timed, 0], ['and', ['==', ['@l', w, 8], 0], ['==', ['@la', cur_w, 8], 0], ['==', cw_cl, 0]]], ['==', ['@l', cur_w, 80], 0]], [progn, ['@s', act, 128, 0], ['if', ['!=', w, cur_w], [progn, ['@sr', act, 8, ['@l', cur_w, 72]], ['@s', w, 56, ['-', ['@l', w, 56], 1]], ['@unspin', w], ['set!', w, cur_w], ['@spin', w], ['@s', w, 56, ['+', ['@l', w, 56], 1]]]], ['@s', act, 56, 0], ['let', [[old_next, i64, [xchg, i64, ['i64->ptr', w], 80, act]], [w_cl0, i64, 0]], ['if', ['!=', old_next, 0], xa_acr_cl_push_pub_form(w, old_next, true)], xa_acr_cl_len_set_form(w, w_cl0), ['if', ['or', ['!=', ['@l', w, 8], 0], ['!=', w_cl0, 0]], ['set!', wake_peer, 1], ['if', ['and', ['!=', ['@gla', "acr_idle_sleepers"], 0], ['==', ['@gla', "acr_idle_nappers"], 0]], ['set!', wake_idle, 1]]]], ['@unspin', w], ['set!', handoff, 1]], [progn, ['@s', act, 128, 0], ['let', [[cdep, i64, ['if', ['!=', cur_w, 0], ['+', ['@la', cur_w, 152], cw_cl], 0]]], ['if', ['and', ['!=', w, cur_w], ['!=', cur_act, 0], ['!=', cur_w, 0], ['==', timed, 0], ['<', cdep, 64], ['==', sim_d, 0]], [progn, ['@sr', act, 8, ['@l', cur_w, 72]], ['@s', w, 56, ['-', ['@l', w, 56], 1]], ['@unspin', w], ['set!', w, cur_w], ['@spin', w], ['@s', w, 56, ['+', ['@l', w, 56], 1]]]], ['let', [[nwk, i64, ['@gla', "acr_nworkers"]]], ['if', ['and', ['==', w, cur_w], ['!=', cur_act, 0], ['>', nwk, 1], ['==', timed, 0], ['>=', cdep, 64]], ['let*', [[cidx, i64, ['@l', cur_w, 72]], [aid, i64, ['@l', act, 0]], [nmask, i64, ['-', nwk, 1]], [r, i64, ['and', aid, nmask]], [oidx, i64, ['if', ['==', ['and', nwk, nmask], 0], ['if', ['==', r, cidx], ['and', ['+', r, 1], nmask], r], [urem, ['+', ['+', cidx, 1], [urem, aid, nmask]], nwk]]], [ow, i64, ['+', warr, ['*', oidx, 192]]]], ['@sr', act, 8, oidx], ['@s', w, 56, ['-', ['@l', w, 56], 1]], ['@unspin', w], ['set!', w, ow], ['@spin', w], ['@s', w, 56, ['+', ['@l', w, 56], 1]]]]]], ['if', ['and', ['==', w, cur_w], ['==', sim_d, 0], ['==', timed, 0]], xa_acr_cl_push_pub_form(w, act, true), ['call-void', "rt_acr_runq_push_locked", w, act]], ['let', [[w_cl1, i64, 0]], ['if', ['==', w, cur_w], xa_acr_cl_len_set_form(w, w_cl1)], ['let', [[ql, i64, ['+', ['@l', w, 152], w_cl1]]], ['if', ['or', ['<=', ql, 2], ['==', ['and', ql, 255], 0], ['!=', ['@gla', "acr_idle_sleepers"], 0], ['<=', ['@gl', "acr_live_actors"], 256]], ['set!', wake_peer, 1]]]], ['if', ['and', ['!=', w, cur_w], ['!=', ['@la', w, 176], 0]], ['set!', need_wake, [call, "rt_acr_claim_worker_wake_ex", w]]]]]]]], ['if', ['==', handoff, 0], ['@unspin', w]], [break]], [progn, ['@unspin', w], ['set!', widx, widx2]]]]].

%% Build lock-free cur_w local wake fast paths (empty-queue runnext handoff OR shallow Chase-Lev push, zero cur_w.lock).
% local
xa_acr_rt_sched_delivery_local_fast() ->
    ['if', ['and', ['!=', cur_act, 0], ['!=', cur_w, 0], ['==', widx, ['@l', cur_w, 72]], ['==', ['@l', act, 144], 0], ['!=', ['@l', act, 128], -2], ['==', ['@gla', "acr_sim_seed"], 0]], ['let', [[cl_em1, i64, 0]], xa_acr_cl_owner_empty_form(cur_w, cl_em1), ['if', ['and', ['==', ['@l', cur_w, 80], 0], ['==', ['@la', cur_w, 8], 0], ['!=', cl_em1, 0]], [progn, ['@s', act, 16, 0], ['if', ['!=', can_direct, 0], ['let', [[btc, i64, ['@l', act, 32]]], ['if', ['and', ['!=', btc, 0], ['!=', ['@l', act, 24], 0], ['==', ['@l', act, 248], 0], ['==', ['@l', ['+', btc, 122960], 0], 0]], [progn, ['@s', ['+', btc, 122960], 0, ['xor', payload, 3]], ['@s', act, 200, 0], ['@s', act, 168, 0]]]]], ['@s', act, 128, 0], ['@s', act, 56, 0], ['let', [[old_rn, i64, [xchg, i64, ['i64->ptr', cur_w], 80, act]]], ['if', ['!=', old_rn, 0], xa_acr_cl_push_pub_form(cur_w, old_rn, nil)], ['let', [[wake_i, i64, ['if', ['and', ['==', ['@gla', "acr_idle_nappers"], 0], ['!=', ['@gla', "acr_idle_sleepers"], 0]], 1, 0]]], ['@unspin', mlk], ['if', ['!=', old_rn, 0], ['call-void', "rt_acr_wake_sleeping_peer", cur_w], ['if', ['!=', wake_i, 0], ['call-void', "rt_acr_signal_sleeping_peer", cur_w]]], [ret, 1]]]], ['let', [[cw_cl1, i64, 0]], xa_acr_cl_owner_depth_form(cur_w, cw_cl1), ['let', [[cdep1, i64, ['+', ['@la', cur_w, 152], cw_cl1]]], ['if', ['or', ['<', cdep1, 128], ['<=', ['@gla', "acr_nworkers"], 1]], [progn, ['@s', act, 16, 0], ['if', ['!=', can_direct, 0], ['let', [[btc, i64, ['@l', act, 32]]], ['if', ['and', ['!=', btc, 0], ['!=', ['@l', act, 24], 0], ['==', ['@l', act, 248], 0], ['==', ['@l', ['+', btc, 122960], 0], 0]], [progn, ['@s', ['+', btc, 122960], 0, ['xor', payload, 3]], ['@s', act, 200, 0], ['@s', act, 168, 0]]]]], ['@s', act, 128, 0], ['@s', act, 56, 0], xa_acr_cl_push_pub_form(cur_w, act, nil), ['@unspin', mlk], ['if', ['and', ['!=', ['@gla', "acr_steal_enabled"], 0], ['>', ['@gla', "acr_nworkers"], 1]], [progn, [fence], ['if', ['and', ['==', ['@gla', "acr_idle_nappers"], 0], ['!=', ['@gla', "acr_idle_sleepers"], 0]], ['call-void', "rt_acr_signal_sleeping_peer", cur_w]]]], [ret, 1]]]]]]]].

%% Assemble the mailbox delivery routine without introducing runtime calls.
% local
xa_acr_rt_sched_delivery() ->
    [[routine, "rt_acr_deliver_msg", [[act, i64], [payload, i64], [immediate, i64]], '->', [i64], [attrs, noguard], ['if', ['!=', ['@gla', "acr_glane_any"], 0], ['if', ['and', ['==', immediate, 1], ['>=', ['@l', act, 8], 0]], ['let', [[gh0, i64, ['@la', act, 152]]], ['if', ['!=', ['and', gh0, 1], 0], [ret, 0]], ['if', ['and', ['!=', ['and', gh0, 2], 0], ['!=', ['@la', act, 16], 4]], ['let', [[gr, i64, [call, "rt_acr_glane_push", act, payload]]], ['if', ['>', gr, 0], [ret, 1]], ['if', ['==', gr, -3], [ret, 0]]]]]]], ['let', [[mlk, i64, ['+', act, 64]], [notify, i64, 0], [can_direct, i64, 0]], ['if', ['!=', [xchg, i64, ['i64->ptr', mlk], 0, 1], 0], [progn, ['if', ['and', ['!=', ['@gla', "acr_glane_any"], 0], ['==', immediate, 1], ['>=', ['@l', act, 8], 0], ['!=', ['and', ['@la', act, 152], 2], 0]], ['let', [[gr, i64, [call, "rt_acr_glane_push", act, payload]]], ['if', ['>', gr, 0], [ret, 1]], ['if', ['==', gr, -3], [ret, 0]]]], ['call-void', "rt_spin_lock", mlk], [impl, ['acr-lib', [progn]], [portable, ['if', ['and', ['==', immediate, 1], ['!=', ['@l', act, 88], 0], ['>=', ['@l', act, 8], 0], ['!=', ['@la', act, 16], 4], ['==', ['@l', act, 152], 0], ['>=', ['@gl', "acr_live_actors"], 256], ['>=', ['@gla', "acr_max_mbox"], 65536], ['==', ['@gla', "acr_sim_seed"], 0]], [progn, ['@gsr', "acr_glane_any", 1], ['@sr', act, 152, 2]]]]]]], ['if', ['==', ['@l', act, 88], 0], [progn, ['@unspin', mlk], [ret, 0]]], ['if', ['<', ['@l', act, 8], 0], [progn, ['if', ['or', ['!=', ['@gla', "acr_mlane_head"], 0], ['!=', ['@gl', "acr_mlane_ovf"], 0]], ['if', ['<', [call, "rt_acr_mlane_spill_locked", act], 0], [progn, ['@unspin', mlk], [ret, -2]]]], xa_acr_rt_sched_delivery_mailbox(), ['if', ['!=', notify, 0], [xadd, i64, ['i64->ptr', act], 152, 1]], ['call-void', "rt_spin_unlock", mlk], ['if', ['and', ['!=', notify, 0], ['!=', ['@la', act, 120], 0]], ['sys-void', futex, ['+', act, 152], 129, 1, 0, 0, 0]], [ret, 1]]], ['if', ['!=', ['@gla', "acr_glane_any"], 0], ['let', [[gh, i64, ['@la', act, 152]]], ['if', ['and', ['!=', [shr, gh, 48], 0], ['==', ['and', gh, 1], 0]], ['if', ['<', [call, "rt_acr_glane_spill_locked", act], 0], [progn, ['@unspin', mlk], [ret, -2]]]]]], xa_acr_rt_sched_delivery_mailbox(), ['if', ['!=', ['@la', act, 16], 4], [progn, [impl, ['acr-lib', [progn]], [portable, ['if', ['and', ['==', immediate, 1], ['>=', ['@l', act, 168], 128], ['==', ['@l', act, 152], 0], ['>=', ['@gla', "acr_max_mbox"], 65536], ['==', ['@gla', "acr_sim_seed"], 0]], [progn, ['@gsr', "acr_glane_any", 1], ['@sr', act, 152, 2]]]]], ['@unspin', mlk], [ret, 1]]], ['let*', [[widx, i64, ['@la', act, 8]], [warr, i64, ['@gla', "acr_workers_ptr"]], [cur_tc, i64, ['tc-load', base]], [cur_act, i64, ['@l', ['+', cur_tc, 122888], 0]], [cur_w, i64, ['@l', ['+', cur_tc, 122896], 0]], [w, i64, 0], [need_wake, i64, 0], [wake_peer, i64, 0], [wake_idle, i64, 0], [handoff, i64, 0]], xa_acr_rt_sched_delivery_local_fast(), ['if', ['and', ['==', ['@la', act, 128], 0], ['==', ['@la', act, 144], 0], ['==', ['@la', act, 16], 4], ['or', ['==', cur_w, 0], ['!=', widx, ['@l', cur_w, 72]], ['!=', cur_act, 0]], ['==', ['@gla', "acr_sim_seed"], 0]], ['if', ['!=', [call, "rt_acr_deliver_remote_lf", act, mlk, ['+', warr, ['*', widx, 192]], cur_w, cur_act, can_direct, payload, ['if', ['and', ['!=', cur_w, 0], ['==', widx, ['@l', cur_w, 72]]], 1, 0]], 0], [ret, 1]]], xa_acr_rt_sched_delivery_wake_loop(), ['@unspin', mlk], ['if', ['!=', need_wake, 0], ['call-void', "rt_acr_signal_worker", w, need_wake]], ['if', ['and', ['!=', wake_peer, 0], ['==', need_wake, 0]], ['call-void', "rt_acr_wake_sleeping_peer", w]], ['if', ['!=', wake_idle, 0], ['call-void', "rt_acr_signal_sleeping_peer", w]], [ret, 1]]]]].

%% Emit receiver handoff and local monitor delivery routines.
% local
xa_acr_rt_sched_handoff() ->
    [
        [
            routine,
            "rt_acr_finish_handoff",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['@l', ['+', ['tc-load', base], 122896], 0]]],
                [
                    'if',
                    ['!=', w, 0],
                    [
                        'let',
                        [[prev, i64, ['@l', w, 96]]],
                        ['if', ['!=', prev, 0], [progn, ['@s', w, 96, 0], ['@sr', prev, 64, 0]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_try_recv_handoff",
            [[act, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [w, i64, ['@l', ['+', tc, 122896], 0]], [mlk, i64, ['+', act, 64]]],
                ['if', ['==', w, 0], [progn, ['call-void', "rt_spin_unlock", mlk], [ret, 0]]],
                [
                    'let',
                    [[streak, i64, ['@l', w, 120]]],
                    [
                        'if',
                        [
                            'or',
                            ['>=', streak, 64],
                            ['==', ['@la', w, 80], 0],
                            ['==', ['@la', act, 192], 2],
                            ['!=', [shr, ['@la', act, 152], 48], 0],
                            ['>', ['@gl', "acr_tc_attached"], ['@gl', "acr_tc_eff_cap"]]
                        ],
                        [progn, ['@unspin', mlk], [ret, 0]]
                    ],
                    [
                        'let',
                        [[next, i64, [xchg, i64, ['i64->ptr', w], 80, 0]]],
                        ['if', ['==', next, 0], [progn, ['@unspin', mlk], [ret, 0]]],
                        [
                            'if',
                            ['or', ['==', ['@l', next, 24], 0], ['==', ['@l', next, 32], 0]],
                            [progn, ['@sr', w, 80, next], ['@unspin', mlk], [ret, 0]]
                        ],
                        [
                            'if',
                            ['==', ['@la', act, 152], 0],
                            ['@sr', act, 16, 4],
                            [
                                progn,
                                [xchg, i64, ['i64->ptr', act], 16, 4],
                                [
                                    'if',
                                    ['!=', [shr, ['@la', act, 152], 48], 0],
                                    [progn, ['@s', act, 16, 1], ['@sr', w, 80, next], ['@unspin', mlk], [ret, 0]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[ntc, i64, ['@l', next, 32]]],
                            ['@s', ['+', ntc, 122896], 0, w],
                            ['@s', act, 120, ['+', ['@l', act, 120], 1]],
                            ['@s', act, 128, 0],
                            ['@s', next, 16, 1],
                            ['@s', ['+', ntc, 122912], 0, 0],
                            ['@s', ['+', ntc, 122928], 0, 0],
                            ['if', ['==', ['@la', next, 192], 2], ['@s', ['+', ntc, 122880], 0, 0]],
                            ['@s', w, 88, next],
                            ['@s', w, 96, act],
                            ['@sr', w, 120, ['+', streak, 1]],
                            ['call-void', "rt_acr_ctx_switch", ['+', act, 24], ['@l', next, 24], ntc],
                            [
                                'let',
                                [[w2, i64, ['@l', ['+', ['tc-load', base], 122896], 0]]],
                                [
                                    'if',
                                    ['!=', w2, 0],
                                    [
                                        'let',
                                        [[prev, i64, ['@l', w2, 96]]],
                                        ['if', ['!=', prev, 0], [progn, ['@s', w2, 96, 0], ['@sr', prev, 64, 0]]]
                                    ]
                                ]
                            ],
                            [ret, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_decode_local_down",
            [[word, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [lid, i64, [shr, word, 4]],
                    [err_bit, i64, ['and', [shr, word, 3], 1]],
                    [p, i64, [call, "rt_alloc", 16]]
                ],
                ['if', ['==', p, 0], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                ['@s', p, 0, 4168],
                ['@s', p, 8, lid],
                [
                    'let',
                    [
                        [pid_val, val, ['i64->val', ['or', p, 5]]],
                        [dn_w, i64, ['@gla', "acr_sym_down"]],
                        [
                            rsn_addr,
                            i64,
                            ['if', ['==', err_bit, 0], ['sym-addr', "acr_sym_normal"], ['sym-addr', "acr_sym_error"]]
                        ],
                        [rsn_w, i64, 0]
                    ],
                    [
                        'if',
                        ['==', dn_w, 0],
                        [
                            progn,
                            ['set!', dn_w, ['val->i64', [call, "rt_b_string_to_symbol", [data, "acr_d_sym_down"]]]],
                            ['if', ['==', ['and', dn_w, 7], 3], ['@gsr', "acr_sym_down", dn_w]]
                        ]
                    ],
                    ['set!', rsn_w, ['@la', rsn_addr, 0]],
                    [
                        'if',
                        ['==', rsn_w, 0],
                        [
                            progn,
                            [
                                'set!',
                                rsn_w,
                                [
                                    'val->i64',
                                    [
                                        call,
                                        "rt_b_string_to_symbol",
                                        ['if', ['==', err_bit, 0], [data, "acr_d_sym_normal"], [data, "acr_d_sym_error"]]
                                    ]
                                ]
                            ],
                            ['if', ['==', ['and', rsn_w, 7], 3], ['@sr', rsn_addr, 0, rsn_w]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [tail1, val, [call, "rt_b_cons", ['i64->val', rsn_w], [nil]]],
                            [tail2, val, [call, "rt_b_cons", pid_val, tail1]]
                        ],
                        [ret, [call, "rt_b_cons", ['i64->val', dn_w], tail2]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_deliver_local_down",
            [[w, i64], [wid, i64], [raw_pid, i64], [is_err, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [cached, i64, ['@l', w, 104]],
                    [
                        borrowed,
                        b1,
                        ['and', ['!=', cached, 0], ['==', ['@l', w, 112], wid], ['!=', ['@la', cached, 88], 0]]
                    ],
                    [wact, i64, ['if', borrowed, cached, [call, "rt_acr_tbl_lookup", wid]]]
                ],
                [
                    'if',
                    ['!=', wact, 0],
                    [
                        progn,
                        [
                            'if',
                            ['!=', ['@la', wact, 88], 0],
                            [
                                'if',
                                ['==', [shr, raw_pid, 32], 0],
                                [
                                    'let',
                                    [[packed, i64, ['or', [shl, raw_pid, 4], ['or', ['if', ['==', is_err, 0], 0, 8], 2]]]],
                                    [call, "rt_acr_deliver_msg", wact, packed, 1]
                                ],
                                [
                                    'let',
                                    [[enc, i64, [call, "rt_acr_msg_alloc"]]],
                                    [
                                        'if',
                                        ['!=', enc, 0],
                                        [
                                            'let',
                                            [
                                                [p, ptr, ['i64->ptr', ['+', enc, 24]]],
                                                [
                                                    msg,
                                                    i64,
                                                    ['val->i64', ['if', ['==', is_err, 0], [data, "acr_d_down_normal"], [data, "acr_d_down_error"]]]
                                                ]
                                            ],
                                            [memcpy, p, ['i64->ptr', msg], 32],
                                            [store, i64, p, 12, raw_pid],
                                            ['if', ['==', is_err, 0], [store, i8, p, 32, [trunc, i8, 0]]],
                                            ['@s', enc, 16, ['if', ['==', is_err, 0], 33, 32]],
                                            ['if', ['<=', [call, "rt_acr_deliver_msg", wact, enc, 0], 0], ['call-void', "rt_acr_msg_free", enc]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['not', borrowed], ['call-void', "rt_acr_desc_release", wact]]
                    ]
                ]
            ]
        ]
    ].

%% Emit off-stack actor cleanup and descriptor retirement.
% local
xa_acr_rt_sched_reap() ->
    [
        [
            routine,
            "rt_acr_reap_actor",
            [[w, i64], [act, i64], [is_err, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [sb, i64, ['@l', act, 40]],
                    [ssz, i64, ['@l', act, 48]],
                    [atc, i64, ['@l', act, 32]],
                    [saved_ns, i64, ['if', ['!=', atc, 0], ['@l', ['+', atc, 122968], 0], 0]],
                    [saved_rb, i64, ['if', ['!=', atc, 0], ['@l', ['+', atc, 122976], 0], 0]],
                    [pcap, i64, ['@gla', "acr_pool_cap"]],
                    [cur_stk_sz, i64, ['@gla', "acr_stack_bytes"]],
                    [pooled, i64, 0],
                    [mlk, i64, ['+', act, 64]],
                    [mons, i64, 0],
                    [imon, i64, 0],
                    [mhead, i64, 0],
                    [ghead, i64, 0],
                    [amsg, i64, 0]
                ],
                ['@s', act, 24, 0],
                [
                    'let',
                    [[pblk, i64, ['@l', act, 248]]],
                    ['if', ['!=', pblk, 0], [progn, ['@s', act, 248, 0], ['call-void', "rt_acr_cblk_free", pblk]]]
                ],
                ['@spin', mlk],
                ['@s', act, 32, 0],
                ['@sr', act, 88, 0],
                [
                    'if',
                    ['!=', ['@l', act, 152], 0],
                    ['set!', ghead, ['and', [xchg, i64, ['i64->ptr', act], 152, 1], 281474976710652]]
                ],
                ['set!', mons, ['@l', act, 96]],
                ['@s', act, 96, 0],
                ['set!', imon, ['@l', act, 240]],
                ['@s', act, 240, 0],
                ['set!', mhead, ['@l', act, 72]],
                ['@s', act, 72, 0],
                ['@s', act, 80, 0],
                ['@s', act, 168, 0],
                ['@s', act, 200, 0],
                ['set!', amsg, ['@l', act, 112]],
                ['@s', act, 112, 0],
                [store, val, ['i64->ptr', act], 104, [nil]],
                ['@unspin', mlk],
                ['@s', act, 40, 0],
                ['@s', act, 48, 0],
                [
                    'if',
                    ['!=', atc, 0],
                    [
                        'let',
                        [[sc_act, i64, ['@l', ['+', atc, 122944], 0]], [sc_lid, i64, ['@l', ['+', atc, 122952], 0]]],
                        [
                            'if',
                            ['!=', sc_act, 0],
                            [
                                progn,
                                ['@s', ['+', atc, 122944], 0, 0],
                                ['@s', ['+', atc, 122952], 0, 0],
                                [
                                    'let',
                                    [[old_wc, i64, ['@l', w, 104]]],
                                    [
                                        'if',
                                        ['or', ['==', sc_act, act], ['==', old_wc, sc_act], ['==', ['@la', sc_act, 88], 0]],
                                        ['call-void', "rt_acr_desc_release", sc_act],
                                        [
                                            progn,
                                            ['@s', w, 104, sc_act],
                                            ['@s', w, 112, sc_lid],
                                            ['if', ['!=', old_wc, 0], ['call-void', "rt_acr_desc_release", old_wc]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                ['if', ['!=', atc, 0], ['call-void', "rt_acr_tc_ffi_release", atc]],
                [
                    'if',
                    ['!=', atc, 0],
                    [
                        'let*',
                        [
                            [slab_r, i64, ['@gla', "acr_slab_enabled"]],
                            [cns, i64, ['if', ['==', slab_r, 0], ['+', atc, 123008], ['+', ['+', sb, ssz], 3456]]],
                            [bnsz, i64, ['@gla', "acr_nursery_bytes"]]
                        ],
                        [
                            'if',
                            ['and', ['!=', saved_ns, 0], ['!=', saved_ns, cns]],
                            [progn, ['call-void', "rt_acr_nur_free", saved_ns, bnsz], ['set!', saved_ns, 0]]
                        ],
                        [
                            'if',
                            ['and', ['!=', saved_rb, 0], ['!=', saved_rb, ['+', cns, bnsz]]],
                            [progn, ['sys-void', munmap, saved_rb, 4096], ['set!', saved_rb, 0]]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['>', pcap, 0],
                        ['!=', sb, 0],
                        ['!=', atc, 0],
                        ['==', ssz, cur_stk_sz],
                        ['>', ssz, 4096],
                        ['==', ['@gla', "acr_slab_enabled"], 0],
                        ['<', ['@la', w, 136], pcap]
                    ],
                    [
                        progn,
                        ['call-void', "rt_acr_scrub_tc", atc],
                        ['call-void', "rt_spin_lock", w],
                        [
                            'let',
                            [[pcnt, i64, ['@l', w, 136]]],
                            [
                                'if',
                                ['<', pcnt, pcap],
                                [
                                    'let',
                                    [[phead, i64, ['@l', w, 128]]],
                                    ['@s', ['+', atc, 122944], 0, phead],
                                    ['@s', ['+', atc, 122952], 0, sb],
                                    ['@s', ['+', atc, 122960], 0, ssz],
                                    ['@s', ['+', atc, 122968], 0, saved_ns],
                                    ['@s', ['+', atc, 122976], 0, saved_rb],
                                    ['@s', w, 128, atc],
                                    ['@s', w, 136, ['+', pcnt, 1]],
                                    ['set!', pooled, 1]
                                ]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", w]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', ['@gla', "acr_slab_enabled"], 0], ['!=', atc, 0]],
                    ['if', ['!=', atc, ['@l', ['@l', w, 48], 124104]], ['call-void', "rt_acr_tc_put", atc]]
                ],
                [
                    'if',
                    ['==', pooled, 0],
                    ['call-void', "rt_acr_free_actor_region", sb, atc, saved_ns, saved_rb, ssz]
                ],
                ['call-void', "rt_acr_tbl_unlink", act],
                [
                    'let*',
                    [[stc_r, i64, ['@l', w, 48]], [ldp, i64, ['+', stc_r, 127576]]],
                    ['@s', ldp, 0, ['-', ['@l', ldp, 0], 1]],
                    [
                        'if',
                        [
                            'and',
                            ['==', ['@l', ['+', stc_r, 127592], 0], 0],
                            ['<=', ['@gl', "acr_live_actors"], 256],
                            ['==', ['@gl', "acr_tc_eff_cap"], ['@gl', "acr_tc_cache"]]
                        ],
                        [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1],
                        ['call-void', "rt_acr_live_put", stc_r, 0]
                    ]
                ],
                ['if', ['!=', ghead, 0], ['call-void', "rt_acr_mlane_free_list", ghead]],
                ['if', ['u>', amsg, 15], ['call-void', "rt_acr_sarg_free", amsg]],
                [
                    'let',
                    [[cur, i64, mhead]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, ['@l', cur, 0]]],
                            [
                                'if',
                                ['!=', ['and', ['@l', cur, 16], [shl, 1, 57]], 0],
                                ['call-void', "rt_acr_mv_drop", cur],
                                ['call-void', "rt_acr_msg_free", cur]
                            ],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                ['if', ['!=', ['@la', act, 176], 0], ['call-void', "rt_acr_propagate_links", act, is_err]],
                [
                    impl,
                    ['acr-no-node', [progn]],
                    [
                        portable,
                        [
                            'let',
                            [[lid_r, i64, ['and', ['@l', act, 0], 4294967295]]],
                            ['if', ['!=', ['@gla', "acr_rwatch_cnt"], 0], ['call-void', "rt_acr_rwatch_on_exit", lid_r, is_err]],
                            ['if', ['!=', ['@gla', "acr_rmon_head"], 0], ['call-void', "rt_acr_rmon_purge_watcher", lid_r]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['!=', imon, 0], ['!=', mons, 0]],
                    [
                        'let*',
                        [
                            [nid, i64, ['@gla', "rt_node_id"]],
                            [lid, i64, ['and', ['@l', act, 0], 4294967295]],
                            [raw_pid, i64, ['or', [shl, nid, 32], lid]]
                        ],
                        ['if', ['!=', imon, 0], ['call-void', "rt_acr_deliver_local_down", w, imon, raw_pid, is_err]],
                        [
                            'let',
                            [[mc, i64, mons]],
                            [
                                while,
                                ['!=', mc, 0],
                                [
                                    'let',
                                    [[wid, i64, ['@l', mc, 0]], [nxt, i64, ['@l', mc, 8]]],
                                    ['call-void', "rt_w2p_mon_free", mc],
                                    ['call-void', "rt_acr_deliver_local_down", w, wid, raw_pid, is_err],
                                    ['set!', mc, nxt]
                                ]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_desc_release", act]
            ]
        ]
    ].

%% Emit the allocation failure path for an actor without a slab slot.
% local
xa_acr_rt_sched_slot_oom() ->
    [
        [
            routine,
            "rt_acr_slot_oom",
            [[w, i64], [act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['@l', act, 32]]],
                [
                    'if',
                    ['!=', tc, 0],
                    [
                        'let',
                        [[os, i64, ['@l', tc, 40]], [oe, i64, ['@l', tc, 48]], [ob, i64, ['@l', tc, 56]]],
                        ['call-void', "rt_w2p_sbin_release_all_tc", tc, 1],
                        ['call-void', "rt_w1s_fut_weak_release_all", tc, 0],
                        ['call-void', "rt_w2p_fut_drain_dead", tc],
                        ['call-void', "rt_w1s_fut_weak_unmap_tab", tc],
                        [
                            'let',
                            [[os_split, i64, ['@l', ['+', tc, 184], 0]]],
                            ['if', ['!=', os_split, 0], ['@s', ['+', tc, 184], 0, 0]],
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
                        ],
                        ['@s', tc, 40, 0],
                        ['@s', tc, 48, 0],
                        ['@s', tc, 56, 0]
                    ]
                ],
                ['call-void', "rt_acr_reap_actor", w, act, 1]
            ]
        ]
    ].

%% Build the locked timer-scan, seeded-simulator, and fallback actor selection branch.
% local
xa_acr_rt_sched_worker_select_locked() ->
    ['let', [[preempt_hog, i64, ['if', ['==', w_locked, 2], 1, 0]]], ['if', ['==', w_locked, 0], ['@spin', w], ['set!', w_locked, 0]], xa_acr_cl_flush_load_locked_form(w, tc), ['let', [[th, i64, ['@l', w, 24]], [now, i64, 0], [cl_em, i64, 0]], xa_acr_cl_owner_empty_form(w, cl_em), ['if', ['!=', ['@l', ['+', tc, 126472], 0], 0], ['let', [[all_p, i64, ['if', ['or', ['==', ['and', tk, 15], 0], ['and', ['==', ['@l', w, 80], 0], ['==', ['@l', w, 8], 0], ['!=', cl_em, 0], ['==', ['@la', ['+', tc, 130304], 0], 0]]], 1, 0]]], ['if', ['or', ['!=', all_p, 0], ['>=', ['-', tk, ['@l', ['+', tc, 126480], 0]], 2]], ['let-mv', [[rq, i64], [anow, i64]], [call, "rt_acr_arm_pending_locked", w, tc, tk, all_p], ['if', ['!=', rq, 0], ['set!', pushed_timer, 1]], ['set!', now, anow], ['set!', th, ['@l', w, 24]]]]]], ['if', ['and', ['!=', th, 0], ['!=', ['@l', th, 0], 0], ['or', ['==', ['and', tk, 15], 0], ['and', ['==', ['@l', w, 80], 0], ['==', ['@l', w, 8], 0], ['!=', cl_em, 0], ['==', ['@la', ['+', tc, 130304], 0], 0]]]], ['let', [[fired, i64, 0]], ['if', ['==', now, 0], ['set!', now, [call, "rt_acr_clock_now", tc]]], [while, ['and', ['!=', th, 0], ['!=', ['@l', th, 0], 0], ['<', fired, 1024], ['or', ['<', now, 0], ['>=', now, ['@l', th, 16]]]], ['let', [[cur, i64, ['@l', th, 24]], [dl, i64, ['@l', th, 16]]], ['call-void', "rt_acr_theap_delete", th, 0], ['@s', cur, 136, 0], ['@s', cur, 144, 0], ['if', ['and', ['==', ['@l', cur, 16], 4], ['==', ['@l', cur, 128], dl]], ['let-mv', [['_old_tm', i64], [tm_ok, b1]], [cas, i64, ['i64->ptr', cur], 16, 4, 0], ['if', tm_ok, [progn, ['@s', cur, 128, -1], ['call-void', "rt_acr_runq_push_locked", w, cur], ['set!', pushed_timer, 1]]]]], ['call-void', "rt_acr_desc_release", cur], ['set!', fired, ['+', fired, 1]]]], ['if', ['and', ['!=', th, 0], ['!=', ['@l', th, 0], 0]], ['set!', min_dl, ['@l', th, 16]]]]]], ['let', [[unlocked, i64, 0]], ['if', ['!=', sim, 0], ['if', ['!=', ['@gla', "acr_sim_started"], 0], ['set!', act, [call, "rt_acr_pop_ready", w]]], [progn, ['if', ['and', ['!=', preempt_hog, 0], ['==', ['@l', w, 8], ['@l', w, 16]]], [progn, xa_acr_cl_pop_top_form(w, act), ['if', ['!=', act, 0], ['@s', act, 16, 1]]]], ['if', ['and', ['==', act, 0], ['==', pushed_timer, 0], ['or', ['>=', streak, 64], ['==', ['and', tk, 127], 64]], ['!=', ['@la', ['+', tc, 130304], 0], 0]], [progn, ['@unspin', w], ['set!', unlocked, 1], ['set!', act, [call, "rt_acr_inbox_drain", w, tc]]]], ['if', ['==', act, 0], ['if', ['and', ['!=', ['@l', w, 8], 0], ['or', ['!=', pushed_timer, 0], ['>=', streak, 64], ['==', ['and', tk, 63], 0]]], ['let', [[rn, i64, ['if', ['and', ['==', preempt_hog, 0], ['!=', ['@la', w, 80], 0]], [xchg, i64, ['i64->ptr', w], 80, 0], 0]]], ['if', ['!=', rn, 0], ['call-void', "rt_acr_runq_push_locked", w, rn]], xa_acr_cl_drain_ovf_unlock_form(w, tc, act), ['set!', unlocked, 1]], [progn, ['if', ['and', ['==', ['and', tk, 15], 0], ['==', preempt_hog, 0]], [progn, xa_acr_cl_pop_top_form(w, act), ['if', ['!=', act, 0], ['@s', act, 16, 1]]]], ['if', ['==', act, 0], [progn, ['set!', act, ['if', ['!=', ['@la', w, 80], 0], [xchg, i64, ['i64->ptr', w], 80, 0], 0]], ['if', ['!=', act, 0], ['@s', act, 16, 1], [progn, xa_acr_cl_pop_bottom_form(w, act), ['if', ['!=', act, 0], ['@s', act, 16, 1], ['if', ['!=', ['@l', w, 8], 0], [progn, xa_acr_cl_drain_ovf_unlock_form(w, tc, act), ['set!', unlocked, 1]]]]]]]]]]]]], ['if', ['==', unlocked, 0], ['@unspin', w]], ['if', ['and', ['==', act, 0], ['==', sim, 0], ['!=', ['@la', ['+', tc, 130304], 0], 0]], ['set!', act, [call, "rt_acr_inbox_drain", w, tc]]], ['if', ['and', ['!=', pushed_timer, 0], ['or', ['!=', ['@la', w, 8], 0], ['>', ['@l', ['+', tc, 128064], 0], ['@l', ['+', tc, 128072], 0]]]], ['set!', wake_peer_t, 1]], ['if', ['!=', wake_peer_t, 0], ['call-void', "rt_acr_wake_sleeping_peer", w]]]].

%% Build lock-free Split Chase-Lev actor selection with fallback to the locked timer/inbox path.
% local
xa_acr_rt_sched_worker_select() ->
    ['let*', [[tk, i64, ['+', ['@l', w, 144], 1]], [streak, i64, ['@l', w, 120]], [th0, i64, ['@la', w, 24]], [has_arm, i64, ['if', ['!=', ['@l', ['+', tc, 126472], 0], 0], 1, 0]], [has_th, i64, ['if', ['and', ['!=', th0, 0], ['!=', ['@la', th0, 0], 0]], 1, 0]], [cl_has, i64, ['if', ['>', ['@l', ['+', tc, 128064], 0], ['@l', ['+', tc, 128072], 0]], 1, 0]], [rn_has, i64, ['if', ['!=', ['@la', w, 80], 0], 1, 0]], [ovf_has, i64, ['if', ['!=', ['@la', w, 8], 0], 1, 0]], [inb_chk, i64, ['if', ['or', ['==', ['and', tk, 15], 8], ['and', ['==', rn_has, 0], ['==', cl_has, 0], ['==', ovf_has, 0]]], 1, 0]], [inb_has, i64, ['if', ['and', ['!=', inb_chk, 0], ['!=', ['@la', ['+', tc, 130304], 0], 0]], 1, 0]], [need_tm, i64, ['if', ['or', ['!=', has_arm, 0], ['and', ['!=', has_th, 0], ['or', ['==', ['and', tk, 15], 0], ['and', ['==', rn_has, 0], ['==', cl_has, 0], ['==', ovf_has, 0], ['==', inb_has, 0]]]]], 1, 0]]], ['@sr', w, 144, tk], ['@s', w, 120, 0], ['if', ['and', ['==', sim, 0], ['==', w_locked, 0], ['==', need_tm, 0]], [progn, ['if', ['and', ['<', streak, 64], ['!=', ['and', tk, 15], 0], ['!=', ['and', tk, 15], 8], ['!=', rn_has, 0]], [progn, ['set!', act, [xchg, i64, ['i64->ptr', w], 80, 0]], ['if', ['!=', act, 0], ['@s', act, 16, 1]]]], ['if', ['and', ['==', act, 0], ['or', ['>=', streak, 64], ['==', ['and', tk, 15], 8]], ['!=', inb_has, 0]], ['set!', act, [call, "rt_acr_inbox_drain", w, tc]]], ['if', ['and', ['==', act, 0], ['or', ['>=', streak, 64], ['==', ['and', tk, 15], 0]]], ['if', ['or', ['==', ovf_has, 0], ['and', ['<', streak, 64], ['!=', ['and', tk, 63], 0]]], [progn, xa_acr_cl_pop_top_form(w, act), ['if', ['!=', act, 0], ['@s', act, 16, 1]]]]], ['if', ['and', ['==', act, 0], ['<', streak, 64], ['!=', ['and', tk, 15], 0]], [progn, xa_acr_cl_pop_bottom_form(w, act), ['if', ['!=', act, 0], ['@s', act, 16, 1]]]], ['if', ['and', ['==', act, 0], ['!=', ['@la', ['+', tc, 130304], 0], 0]], ['set!', act, [call, "rt_acr_inbox_drain", w, tc]]], ['if', ['and', ['==', act, 0], ['!=', ['@la', w, 8], 0]], [progn, ['@spin', w], xa_acr_cl_flush_load_locked_form(w, tc), ['if', ['and', ['or', ['>=', streak, 64], ['==', ['and', tk, 15], 0]], ['!=', ['@la', w, 80], 0]], ['let', [[rn, i64, [xchg, i64, ['i64->ptr', w], 80, 0]]], ['if', ['!=', rn, 0], ['call-void', "rt_acr_runq_push_locked", w, rn]]]], xa_acr_cl_drain_ovf_unlock_form(w, tc, act)]], ['if', ['and', ['==', act, 0], ['!=', ['@la', w, 80], 0]], [progn, ['set!', act, [xchg, i64, ['i64->ptr', w], 80, 0]], ['if', ['!=', act, 0], ['@s', act, 16, 1]]]], ['if', ['==', act, 0], [progn, xa_acr_cl_pop_bottom_form(w, act), ['if', ['!=', act, 0], ['@s', act, 16, 1]]]], ['if', ['and', ['==', act, 0], ['!=', ['@la', ['+', tc, 130304], 0], 0]], ['set!', act, [call, "rt_acr_inbox_drain", w, tc]]]], xa_acr_rt_sched_worker_select_locked()], [impl, ['acr-no-reactor', [progn]], [portable, ['if', ['and', ['!=', act, 0], ['==', sim, 0], ['or', ['==', ['and', tk, 7], 0], ['and', ['>=', streak, 32], ['==', ['@la', w, 8], 0]]], ['!=', ['@gla', "acr_reactor_wshards"], 0]], [progn, ['if', ['!=', [call, "rt_acr_reactor_shard_has_waiters", w], 0], ['call-void', "rt_acr_reactor_poll_shard", w, 0, 0, 0, 0]], ['if', ['==', ['and', tk, 63], 0], ['call-void', "rt_acr_reactor_steal_poll_peers", w, 0, 0, 0]]]]]]].

%% Build the epoll/futex blocking sleep tail for xa-acr-rt-sched-worker-idle (keeps each helper under 150 LOC).
% local
xa_acr_rt_sched_worker_sleep() ->
    [
        'if',
        ['==', smode, 2],
        [
            impl,
            ['acr-no-reactor', [progn]],
            [
                portable,
                ['@s', oa_i, 0, 0],
                ['call-void', "rt_acr_reactor_poll_shard", w, 1, min_dl, 1, oa_i],
                [
                    'if',
                    ['!=', cand, 0],
                    [progn, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0, -1], ['@s', lg_p, 0, 4]]
                ],
                ['@sr', w, 176, 0],
                ['call-void', "rt_acr_sleep_bit", ['@l', w, 72], 0],
                ['set!', act, ['@l', oa_i, 0]],
                ['if', ['==', act, 0], [continue]]
            ]
        ],
        [
            progn,
            [
                'if',
                ['>', min_dl, 0],
                [
                    'let*',
                    [
                        [sec, i64, [udiv, min_dl, 1000000000]],
                        [nsec, i64, ['-', min_dl, ['*', sec, 1000000000]]],
                        [tsp, ptr, ['i64->ptr', ts_i]]
                    ],
                    [store, i64, tsp, 0, sec],
                    [store, i64, tsp, 8, nsec],
                    ['sys-void', futex, ['+', w, 32], 137, wseq_s, ts_i, 0, -1]
                ],
                ['sys-void', futex, ['+', w, 32], 128, wseq_s, 0, 0, 0]
            ],
            [
                'if',
                ['!=', cand, 0],
                [progn, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0, -1], ['@s', lg_p, 0, 4]]
            ],
            ['@sr', w, 176, 0],
            ['call-void', "rt_acr_sleep_bit", ['@l', w, 72], 0],
            [continue]
        ]
    ].

%% Build the idle recheck and sleep path.
% local
xa_acr_rt_sched_worker_idle() ->
    ['if', ['==', act, 0], ['let', [[wseq_s, i64, ['@la', w, 32]], [smode, i64, 1]], ['set!', ran, 0], [impl, ['acr-no-reactor', [progn]], [portable, ['if', ['and', ['==', sim, 0], ['!=', [call, "rt_acr_reactor_shard_has_waiters", w], 0]], ['set!', smode, 2]]]], ['if', ['!=', ['@l', ['+', tc, 127536], 0], 0], ['call-void', "rt_acr_wsc_clear", tc]], ['if', ['!=', ['@l', ['+', tc, 127592], 0], 0], ['call-void', "rt_acr_live_put", tc, 1]], [impl, ['acr-lib', ['if', ['!=', ['@gla', "acr_lib_stopping"], 0], [break]]]], ['let*', [[tdp, ptr, ['i64->ptr', ['+', ['@l', w, 48], 124112]]], [td, i64, [load, i64, tdp, 0]]], ['if', ['!=', td, 0], [progn, [store, i64, tdp, 0, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0, td]]]], ['call-void', "rt_acr_sleep_bit", ['@l', w, 72], 1], ['let-mv', [['_sf_old', i64], ['_sf_ok', b1]], [cas, i64, ['i64->ptr', w], 176, 0, smode], ['call-void', "rt_spin_lock", w], xa_acr_cl_flush_load_locked_form(w, tc), ['let*', [[local_head, i64, ['@l', w, 8]], [local_next, i64, ['@l', w, 80]], [local_cl, i64, ['if', ['>', ['@l', ['+', tc, 128064], 0], ['@la', ['+', tc, 127936], 0]], 1, 0]], [local_inb, i64, ['@la', ['+', tc, 130304], 0]], [thx, i64, ['@l', w, 24]], [local_tm, i64, ['if', ['or', ['!=', ['@l', ['+', tc, 126472], 0], 0], ['and', ['!=', thx, 0], ['!=', ['@l', thx, 0], 0], ['or', ['==', min_dl, 0], ['<', ['@l', thx, 16], min_dl]]]], 1, 0]]], ['call-void', "rt_spin_unlock", w], ['if', ['and', ['or', ['!=', local_head, 0], ['!=', local_next, 0], ['!=', local_cl, 0], ['!=', local_inb, 0], ['!=', local_tm, 0]], ['or', ['==', sim, 0], ['!=', ['@gla', "acr_sim_started"], 0]]], [progn, ['@sr', w, 176, 0], ['call-void', "rt_acr_sleep_bit", ['@l', w, 72], 0], [continue]]]], [impl, ['acr-no-reactor', [progn]], [portable, ['if', ['and', ['==', smode, 1], ['==', sim, 0], ['!=', [call, "rt_acr_reactor_shard_has_waiters", w], 0]], [progn, ['@sr', w, 176, 0], ['call-void', "rt_acr_sleep_bit", ['@l', w, 72], 0], [continue]]]]], ['let*', [[lg_p, i64, ['+', ['@l', w, 48], 124080]], [lg, i64, ['@l', lg_p, 0]], [mw, i64, ['if', ['and', ['!=', ['@gla', "acr_steal_enabled"], 0], ['>', ['@gla', "acr_nworkers"], 1]], 1, 0]], [cand, i64, ['if', ['and', ['!=', mw, 0], ['==', lg, 0]], 1, 0]]], ['if', ['!=', cand, 0], [progn, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0, 1], [fence]]], ['set!', act, [call, "rt_acr_try_steal", w, 1]], [impl, ['acr-no-reactor', [progn]], [portable, ['if', ['and', ['==', act, 0], ['==', sim, 0]], [progn, ['@s', oa_i, 0, 0], ['call-void', "rt_acr_reactor_steal_poll_peers", w, 1, oa_i, pdl_i], ['set!', act, ['@l', oa_i, 0]]]]]], ['if', ['!=', act, 0], [progn, ['if', ['!=', cand, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0, -1]], ['@sr', w, 176, 0], ['call-void', "rt_acr_sleep_bit", ['@l', w, 72], 0]], ['let*', [[seen, i64, ['@l', w, 168]], [short, i64, ['if', ['or', ['!=', ['and', seen, 1], 0], ['and', ['!=', mw, 0], ['==', cand, 0]]], 1, 0]], [watch, i64, ['if', ['and', ['==', short, 0], ['!=', ['and', seen, 2], 0], ['!=', cand, 0], ['==', ['-', ['@gla', "acr_idle_nappers"], probing], 0]], 1, 0]]], [impl, ['acr-no-reactor', [progn]], [portable, ['let', [[pdl, i64, ['@l', pdl_i, 0]]], ['if', ['and', ['>', pdl, 0], ['or', ['==', min_dl, 0], ['<', pdl, min_dl]]], ['set!', min_dl, pdl]]]]], ['if', ['and', ['==', short, 0], ['==', watch, 0], ['!=', cand, 0]], [progn, ['if', ['!=', probing, 0], [progn, ['set!', probing, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0, -1]]], ['if', ['!=', [call, "rt_acr_peer_runnext_locked", w], 0], ['set!', watch, 1]]]], ['if', ['or', ['!=', short, 0], ['!=', watch, 0]], ['let', [[bd, i64, ['+', [call, "rt_acr_clock_now", tc], ['if', ['!=', short, 0], 250000, 2000000]]]], ['if', ['==', probing, 0], [progn, ['set!', probing, 1], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0, 1]]], ['if', ['!=', cand, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0, -1]], ['@s', lg_p, 0, ['if', ['!=', ['and', seen, 1], 0], 4, ['if', ['>', lg, 0], ['-', lg, 1], 0]]], ['set!', cand, 0], ['if', ['or', ['==', min_dl, 0], ['<', bd, min_dl]], ['set!', min_dl, bd]]]], ['if', ['and', ['==', sim, 0], ['==', ['and', seen, 1], 0], ['==', lg, 0]], [progn, ['if', ['and', ['==', short, 0], ['==', watch, 0]], ['call-void', "rt_acr_cap_reclaim_idle", w, wseq_s, min_dl]], ['call-void', "rt_acr_slab_reclaim_idle", w, wseq_s, min_dl], ['let', [[td, i64, [call, "rt_acr_all_trim_due"]]], ['if', ['and', ['>', td, 0], ['or', ['==', min_dl, 0], ['<', td, min_dl]]], ['set!', min_dl, td]]]]], xa_acr_rt_sched_worker_sleep()]]]]]].

%% Build the YIELD_PARK / YIELD_PARK_RECV commit, TC/stack detachment, and Dekker lane recheck.
% local
xa_acr_rt_sched_worker_park() ->
    ['let*', [[park_dl, i64, ['@l', ['+', atc, 122936], 0]], [stk_c, i64, ['@l', act, 40]], [ssz_c, i64, ['@l', act, 48]], [detach, i64, ['if', ['and', ['==', yk, 6], ['!=', ['@gla', "acr_slab_enabled"], 0], ['!=', stk_c, 0]], ['if', ['and', ['>', ['@gl', "acr_tc_attached"], ['@gl', "acr_tc_eff_cap"]], ['==', ['@la', act, 168], 0], ['==', [shr, ['@la', act, 152], 48], 0], ['!=', ['@la', act, 192], 2], ['!=', [call, "rt_acr_tc_clean", atc], 0]], 1, 0], 0]], [b, i64, ['+', ['+', stk_c, ['@l', act, 48]], 2560]], [blk_c, i64, ['@l', act, 248]], [sdet, i64, 0]], ['if', ['!=', detach, 0], ['let', [[sc_act, i64, ['@l', ['+', atc, 122944], 0]], [sc_lid, i64, ['@l', ['+', atc, 122952], 0]]], ['if', ['!=', sc_act, 0], [progn, ['@s', ['+', atc, 122944], 0, 0], ['@s', ['+', atc, 122952], 0, 0], ['if', ['and', ['!=', sc_act, act], ['!=', ['@la', sc_act, 88], 0]], ['call-void', "rt_acr_wsc_set", w, sc_act, sc_lid], ['call-void', "rt_acr_desc_release", sc_act]]]]]], ['if', ['and', ['!=', detach, 0], ['==', blk_c, 0]], ['set!', blk_c, [call, "rt_acr_park_evac_direct", act, atc]]], ['if', ['and', ['!=', detach, 0], ['!=', blk_c, 0]], ['set!', sdet, [call, "rt_acr_stk_detach", act, atc, blk_c]]], ['if', ['and', ['!=', detach, 0], ['==', sdet, 0]], ['call-void', "rt_acr_tc_snapshot", atc, b, 0]], ['let', [[mlk, i64, ['+', act, 64]], [wake_p, i64, 0]], ['@spin', mlk], ['if', ['!=', detach, 0], ['@s', act, 32, 0]], ['if', ['!=', sdet, 0], ['@s', act, 40, 0]], ['let*', [[gh, i64, ['@la', act, 152]], [ready, i64, ['if', ['or', ['!=', ['@l', act, 168], 0], ['!=', [shr, gh, 48], 0], ['==', ['@la', act, 192], 2]], 1, 0]]], ['if', ['and', ['>', park_dl, -2], ['<=', park_dl, 0], ['==', ready, 0], ['==', ['@l', act, 144], 0]], [progn, ['@s', act, 128, 0], ['@s', act, 120, ['+', ['@l', act, 120], 1]], ['if', ['==', gh, 0], ['@sr', act, 16, 4], [progn, [xchg, i64, ['i64->ptr', act], 16, 4], ['if', ['!=', [shr, ['@la', act, 152], 48], 0], ['if', ['==', sim, 0], [progn, ['@s', act, 16, 0], xa_acr_cl_push_form(w, act, nil), ['set!', wake_p, 1]], [progn, ['@spin', w], ['@s', act, 16, 0], ['call-void', "rt_acr_runq_push_locked", w, act], ['if', ['!=', ['@l', w, 8], ['@l', w, 16]], ['set!', wake_p, 1]], ['@unspin', w]]]]]]], ['if', ['and', ['!=', ready, 0], ['==', ['@l', act, 144], 0], ['==', sim, 0]], [progn, ['@s', act, 16, 0], ['@s', act, 128, 0], xa_acr_cl_push_form(w, act, nil), ['set!', wake_p, 1]], [progn, ['@spin', w], ['if', ['!=', ready, 0], [progn, ['call-void', "rt_acr_timer_remove_locked", w, act], ['@s', act, 16, 0], ['@s', act, 128, 0], ['if', ['==', sim, 0], xa_acr_cl_push_form(w, act, true), ['call-void', "rt_acr_runq_push_locked", w, act]], ['let', [[wp_cl, i64, 0]], xa_acr_cl_len_set_form(w, wp_cl), ['if', ['or', ['!=', ['@l', w, 8], ['@l', w, 16]], ['>', wp_cl, 1]], ['set!', wake_p, 1]]]], [progn, ['@s', act, 120, ['+', ['@l', act, 120], 1]], ['let', [[gl_hit, i64, 0]], ['if', ['==', gh, 0], ['@sr', act, 16, 4], [progn, [xchg, i64, ['i64->ptr', act], 16, 4], ['if', ['!=', [shr, ['@la', act, 152], 48], 0], ['set!', gl_hit, 1]]]], ['if', ['or', ['!=', gl_hit, 0], ['==', [call, "rt_acr_park_timer_locked", w, act, park_dl], 0]], [progn, ['call-void', "rt_acr_timer_remove_locked", w, act], ['@s', act, 16, 0], ['@s', act, 128, 0], ['if', ['==', sim, 0], xa_acr_cl_push_form(w, act, true), ['call-void', "rt_acr_runq_push_locked", w, act]], ['let', [[wp_cl2, i64, 0]], xa_acr_cl_len_set_form(w, wp_cl2), ['if', ['or', ['!=', ['@l', w, 8], ['@l', w, 16]], ['>', wp_cl2, 1]], ['set!', wake_p, 1]]]]]]]], ['@unspin', w]]]]], ['@unspin', mlk], ['if', ['!=', detach, 0], ['call-void', "rt_acr_tc_put", atc]], ['if', ['!=', sdet, 0], ['let', [[cn, i64, ['+', b, 896]]], ['call-void', "rt_acr_free_actor_region", stk_c, 0, cn, ['+', cn, ['@gla', "acr_nursery_bytes"]], ssz_c]]], ['if', ['!=', wake_p, 0], ['call-void', "rt_acr_wake_sleeping_peer", w]]]].

%% Build the context switch and post-switch yield handling.
% local
xa_acr_rt_sched_worker_dispatch() ->
    ['let*', [[atc, i64, ['@l', act, 32]], [budget, i64, ['@gla', "acr_slice_budget"]], [slice, i64, ['if', ['==', ['@l', w, 184], 0], budget, ['+', 1, [urem, [call, "rt_acr_sim_rand"], budget]]]]], ['@s', ['+', atc, 122880], 0, slice], ['@s', ['+', atc, 122896], 0, w], ['@s', ['+', atc, 122912], 0, 0], ['@s', ['+', atc, 122928], 0, 0], ['@s', w, 88, act], ['call-void', "rt_acr_ctx_switch", ['+', w, 40], ['@l', act, 24], atc], ['let', [[hprev, i64, ['@l', w, 96]]], ['if', ['!=', hprev, 0], [progn, ['@s', w, 96, 0], ['call-void', "rt_spin_unlock", ['+', hprev, 64]]]]], ['set!', act, ['@l', w, 88]], ['set!', atc, ['@l', act, 32]], ['let', [[yk, i64, ['@l', ['+', atc, 122928], 0]]], ['if', ['==', yk, 1], ['let', [[wake_p, i64, 0]], ['let', [[cl_pb, i64, ['@l', ['+', tc, 128064], 0]]], ['if', ['>', cl_pb, ['@l', ['+', tc, 128000], 0]], ['@sr', ['+', tc, 128000], 0, cl_pb]]], ['call-void', "rt_spin_lock", w], ['@s', act, 16, 0], ['call-void', "rt_acr_runq_push_locked", w, act], ['if', ['or', ['!=', ['@l', w, 8], ['@l', w, 16]], ['>', ['@l', ['+', tc, 128064], 0], ['@l', ['+', tc, 128072], 0]], ['!=', ['@la', ['+', tc, 130304], 0], 0]], ['set!', wake_p, 1]], ['if', ['!=', wake_p, 0], [progn, ['call-void', "rt_spin_unlock", w], ['call-void', "rt_acr_wake_sleeping_peer", w]], ['set!', w_locked, 2]]], ['if', ['or', ['==', yk, 2], ['==', yk, 6]], xa_acr_rt_sched_worker_park(), ['if', ['or', ['==', yk, 3], ['==', yk, 4]], ['call-void', "rt_acr_reap_actor", w, act, ['if', ['==', yk, 3], 0, 1]], ['if', ['==', yk, 5], ['let', [[wake_p, i64, 0]], ['call-void', "rt_spin_lock", w], ['if', ['!=', ['@l', act, 144], 0], ['call-void', "rt_acr_timer_remove_locked", w, act]], ['if', ['!=', ['@la', act, 216], 0], [progn, ['@s', act, 16, 0], ['@s', act, 128, 0], ['call-void', "rt_acr_runq_push_locked", w, act], ['if', ['!=', ['@l', w, 8], ['@l', w, 16]], ['set!', wake_p, 1]]], [progn, ['@s', act, 16, 5], ['@s', act, 120, ['+', ['@l', act, 120], 1]], ['@s', act, 128, 0]]], ['if', ['!=', wake_p, 0], [progn, ['call-void', "rt_spin_unlock", w], ['call-void', "rt_acr_wake_sleeping_peer", w]], ['set!', w_locked, 1]]], ['sys-void', exit_group, 125]]]]]]].

%% Build the adaptive post-run spin of an idle worker (delegated to xa-acr-links-worker-spin).
% local
xa_acr_rt_sched_worker_spin() ->
    xa_acr_links_worker_spin().

%% Assemble the worker loop with the original lexical scopes.
% local
xa_acr_rt_sched_worker_loop() ->
    [[routine, "rt_acr_worker_entry", [[w, i64]], '->', nil, [attrs, noguard], ['let', [[tc, i64, ['tc-load', base]], [ts_i, i64, ['ptr->i64', [alloca, 16]]], [oa_i, i64, 0], [pdl_i, i64, 0], [probing, i64, 0], [ran, i64, 0], [w_locked, i64, 0]], [impl, ['acr-no-reactor', [progn]], [portable, ['set!', oa_i, ['ptr->i64', [alloca, 8]]], ['set!', pdl_i, ['ptr->i64', [alloca, 8]]]]], ['@s', w, 48, tc], ['@s', ['+', tc, 122888], 0, 0], ['@s', ['+', tc, 122896], 0, w], ['@s', ['+', tc, 114688], 0, 0], ['@s', ['+', tc, 118784], 0, 0], ['@sr', w, 64, 1], ['sys-void', futex, ['+', w, 64], 129, 2147483647, 0, 0, 0], [while, ['==', 1, 1], ['let', [[act, i64, 0], [min_dl, i64, 0], [pushed_timer, i64, 0], [wake_peer_t, i64, 0], [sim, i64, ['@l', w, 184]]], xa_acr_rt_sched_worker_select(), xa_acr_rt_sched_worker_poll(), ['if', ['==', act, 0], ['set!', act, [call, "rt_acr_try_steal", w, 0]]], xa_acr_rt_sched_worker_spin(), xa_acr_rt_sched_worker_idle(), ['if', ['or', ['==', ran, 0], ['!=', probing, 0]], ['let*', [[np, ptr, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]]], [left, i64, ['if', ['!=', probing, 0], ['-', [xadd, i64, np, 0, -1], 1], ['load-acq', i64, np, 0]]]], ['set!', probing, 0], ['if', ['and', ['==', left, 0], ['!=', ['@gla', "acr_idle_sleepers"], 0], ['!=', [call, "rt_acr_peer_runnext_locked", w], 0]], ['call-void', "rt_acr_signal_sleeping_peer", w]]]], ['set!', ran, 1], ['if', ['and', ['==', ['@l', act, 32], 0], ['==', ['@l', act, 40], 0], ['!=', ['@l', act, 24], 0], ['!=', ['@l', act, 248], 0]], ['if', ['==', [call, "rt_acr_stk_attach", act], 0], [progn, ['call-void', "rt_acr_reap_actor", w, act, 1], [continue]]]], ['if', ['==', ['@l', act, 32], 0], ['let*', [[started, i64, ['@l', act, 24]], [ntc, i64, ['if', ['==', started, 0], [call, "rt_acr_tc_fresh"], ['if', ['==', ['@gl', "acr_sim_tc_oom"], 0], [call, "rt_acr_tc_alloc"], 0]]]], ['if', ['==', ntc, 0], [progn, ['set!', ntc, ['@l', ['@l', w, 48], 124104]], ['call-void', "rt_acr_clear_tc", ntc], ['@s', ntc, 0, ntc], [store, val, ['i64->ptr', ntc], 65480, [nil]], ['@sr', act, 192, 2]]], ['if', ['!=', started, 0], [progn, ['call-void', "rt_acr_tc_snapshot", ntc, ['+', ['+', ['@l', act, 40], ['@l', act, 48]], 2560], 1], ['let', [[pol, i64, ['@gla', "acr_nursery_max"]]], ['@s', ['+', ntc, 122992], 0, ['if', ['<', pol, 0], ['-', 0, pol], pol]]], ['@s', ['+', ntc, 123000], 0, 0]]], ['@sr', act, 32, ntc]]], ['if', ['and', ['==', ['@l', act, 24], 0], ['==', ['@l', act, 40], 0]], ['let-mv', [[fstk, i64], ['_ftc', i64], ['_fns', i64], ['_frb', i64]], [call, "rt_acr_alloc_actor_region"], ['if', ['==', fstk, 0], [progn, ['call-void', "rt_acr_slot_oom", w, act], [continue]]], ['@s', act, 40, fstk]]], ['if', ['==', ['@l', act, 24], 0], ['let*', [[lns, i64, ['+', ['+', ['@l', act, 40], ['@l', act, 48]], 3456]], [srsp, i64, [call, "rt_acr_init_tc", act, w, lns, ['+', lns, ['@gla', "acr_nursery_bytes"]]]]], ['@s', act, 24, srsp]]], xa_acr_rt_sched_worker_dispatch()]]]]].

%% Emit simulator release and scheduler I/O parking/wake paths.
% local
xa_acr_rt_sched_io_and_sim() ->
    [[routine, "rt_acr_sim_release", nil, '->', nil, [attrs, noguard], ['if', ['==', ['@gla', "acr_sim_seed"], 0], [ret]], ['let', [[sw, i64, ['@gla', "acr_workers_ptr"]]], ['if', ['==', sw, 0], [ret]], ['if', ['==', ['@gla', "acr_sim_started"], 0], [progn, ['@gsr', "acr_sim_started", 1], [fence]]], ['let', [[wk, i64, [call, "rt_acr_claim_worker_wake_ex", sw]]], ['if', ['!=', wk, 0], ['call-void', "rt_acr_signal_worker", sw, wk]]]]], [routine, "rt_acr_park_wait_io", [[act, i64]], '->', nil, [attrs, noguard], ['let', [[oa_p, i64, ['ptr->i64', [alloca, 8]]]], [while, ['==', ['if', ['==', ['@la', act, 216], 0], 0, [xchg, i64, ['i64->ptr', act], 216, 0]], 0], ['if', ['<', ['@l', act, 8], 0], [progn, ['call-void', "rt_acr_sim_release"], ['sys-void', futex, ['+', act, 216], 128, 0, 0, 0, 0]], ['let*', [[tc, i64, ['tc-load', base]], [w, i64, ['@l', ['+', tc, 122896], 0]], [streak, i64, ['@l', w, 120]], [handed, i64, 0]], xa_acr_cl_park_io_handoff_form(), ['if', ['==', handed, 0], ['let', [[sched_rsp, i64, ['@l', w, 40]], [sched_tc, i64, ['@l', w, 48]]], ['@s', ['+', tc, 122928], 0, 5], ['call-void', "rt_acr_ctx_switch", ['+', act, 24], sched_rsp, sched_tc], ['let', [[w2, i64, ['@l', ['+', ['tc-load', base], 122896], 0]]], ['if', ['!=', w2, 0], ['let', [[prev, i64, ['@l', w2, 96]]], ['if', ['!=', prev, 0], [progn, ['@s', w2, 96, 0], ['@sr', prev, 64, 0]]]]]]]], ['if', ['!=', ['@l', act, 128], 0], [progn, ['@s', act, 128, 0], [break]]]]]]], ['if', ['and', ['>=', ['@l', act, 8], 0], ['==', ['@la', act, 192], 2]], ['@s', ['+', ['tc-load', base], 122880], 0, 0]]]].

%% Emit cross-thread I/O wake helper.
% local
xa_acr_rt_sched_io_wake() ->
    [
        [
            routine,
            "rt_acr_wake_from_io",
            [[act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[mlk, i64, ['+', act, 64]]],
                ['call-void', "rt_spin_lock", mlk],
                ['@sr', act, 216, 1],
                [
                    'let',
                    [[widx, i64, ['@la', act, 8]]],
                    [
                        'if',
                        ['<', widx, 0],
                        [
                            progn,
                            ['call-void', "rt_spin_unlock", mlk],
                            ['sys-void', futex, ['+', act, 216], 129, 1, 0, 0, 0],
                            [ret]
                        ],
                        [
                            'let',
                            [[warr, i64, ['@gla', "acr_workers_ptr"]], [w, i64, 0], [need_wake, i64, 0], [wake_peer, i64, 0]],
                            [
                                while,
                                ['==', 1, 1],
                                ['set!', w, ['+', warr, ['*', widx, 192]]],
                                ['call-void', "rt_spin_lock", w],
                                [
                                    'let',
                                    [[widx2, i64, ['@la', act, 8]]],
                                    [
                                        'if',
                                        ['==', widx2, widx],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['==', ['@l', act, 16], 5],
                                                [
                                                    progn,
                                                    ['@s', act, 16, 0],
                                                    ['@s', act, 128, 0],
                                                    ['call-void', "rt_acr_runq_push_locked", w, act],
                                                    ['set!', wake_peer, 1],
                                                    ['set!', need_wake, [call, "rt_acr_claim_worker_wake_ex", w]],
                                                    ['if', ['and', ['!=', need_wake, 0], ['==', ['@l', w, 8], ['@l', w, 16]]], ['set!', wake_peer, 0]]
                                                ]
                                            ],
                                            ['call-void', "rt_spin_unlock", w],
                                            [break]
                                        ],
                                        [progn, ['call-void', "rt_spin_unlock", w], ['set!', widx, widx2], ['if', ['<', widx, 0], [break]]]
                                    ]
                                ]
                            ],
                            ['call-void', "rt_spin_unlock", mlk],
                            ['if', ['!=', need_wake, 0], ['call-void', "rt_acr_signal_worker", w, need_wake]],
                            ['if', ['!=', wake_peer, 0], ['call-void', "rt_acr_wake_sleeping_peer", w]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit hardware and kernel probes used during initialization.
% local
xa_acr_rt_sched_platform_probes() ->
    [
        [
            routine,
            "rt_acr_probe_fsgsbase",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['arch-id'], 0], [ret, 0]],
            [
                'let',
                [[afd, i64, [sys, openat, -100, ['val->i64', [data, "acr_d_auxv_path"]], 524288, 0]]],
                ['if', ['<', afd, 0], [ret, 0]],
                [
                    'let',
                    [[abuf, ptr, [alloca, 1024]], ['rem', i64, 0], [use_fsgs, i64, 0], [done_aux, i64, 0]],
                    [
                        while,
                        ['==', done_aux, 0],
                        [
                            'let',
                            [[nr, i64, [sys, read, afd, ['+', ['ptr->i64', abuf], 'rem'], ['-', 1024, 'rem']]]],
                            ['if', ['==', nr, -4], [continue]],
                            ['if', ['<=', nr, 0], [break]],
                            [
                                'let',
                                [[tot, i64, ['+', 'rem', nr]], [off, i64, 0]],
                                [
                                    while,
                                    ['<=', ['+', off, 16], tot],
                                    [
                                        'let',
                                        [[at, i64, [load, i64, abuf, off]], [av, i64, [load, i64, abuf, ['+', off, 8]]]],
                                        ['if', ['==', at, 0], [progn, ['set!', done_aux, 1], [break]]],
                                        [
                                            'if',
                                            ['and', ['==', at, 26], ['!=', ['and', av, 2], 0]],
                                            [progn, ['set!', use_fsgs, 1], ['set!', done_aux, 1], [break]]
                                        ]
                                    ],
                                    ['set!', off, ['+', off, 16]]
                                ],
                                [
                                    'if',
                                    ['==', done_aux, 0],
                                    [
                                        'let',
                                        [[new_rem, i64, ['-', tot, off]]],
                                        [
                                            'if',
                                            ['>', off, 0],
                                            [
                                                'let',
                                                [[j, i64, 0]],
                                                [
                                                    while,
                                                    ['<', j, new_rem],
                                                    [store, i8, abuf, j, [load, i8, abuf, ['+', off, j]]],
                                                    ['set!', j, ['+', j, 1]]
                                                ]
                                            ]
                                        ],
                                        ['set!', 'rem', new_rem]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['sys-void', close, afd],
                    [ret, use_fsgs]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_probe_pagesz",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [ret, 16384]],
                [android, [tailcall, "rt_acr_auxv_pagesz"]],
                [portable, ['if', ['==', ['arch-id'], 0], [ret, 4096]], [tailcall, "rt_acr_auxv_pagesz"]]
            ]
        ],
        [
            routine,
            "rt_acr_auxv_pagesz",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [ret, 0]],
                [
                    portable,
                    [
                        'let',
                        [[afd, i64, [sys, openat, -100, ['val->i64', [data, "acr_d_auxv_path"]], 524288, 0]]],
                        ['if', ['<', afd, 0], [ret, 65536]],
                        [
                            'let',
                            [[ent, ptr, [alloca, 16]], [got, i64, 0], [pg, i64, 65536]],
                            [
                                while,
                                ['<', got, 16],
                                [
                                    'let',
                                    [[nr, i64, [sys, read, afd, ['+', ['ptr->i64', ent], got], ['-', 16, got]]]],
                                    ['if', ['==', nr, -4], [continue]],
                                    ['if', ['<=', nr, 0], [break]],
                                    ['set!', got, ['+', got, nr]],
                                    [
                                        'if',
                                        ['==', got, 16],
                                        [
                                            'let',
                                            [[at, i64, [load, i64, ent, 0]]],
                                            ['if', ['==', at, 6], ['set!', pg, [load, i64, ent, 8]]],
                                            ['if', ['and', ['!=', at, 0], ['!=', at, 6]], ['set!', got, 0]]
                                        ]
                                    ]
                                ]
                            ],
                            ['sys-void', close, afd],
                            ['if', ['or', ['==', pg, 4096], ['==', pg, 16384], ['==', pg, 65536]], [ret, pg]],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Build allocation and platform-specific worker launch, including lib teardown tracking.
% local
xa_acr_rt_sched_startup_workers() ->
    [
        'let*',
        [
            [wbytes, i64, ['and', ['+', ['*', nw, 192], 4095], -4096]],
            [warr, i64, [sys, mmap, 0, wbytes, 3, 34, -1, 0]]
        ],
        [
            'if',
            ['or', ['<=', warr, 0], ['u>', warr, -4096]],
            [
                progn,
                ['call-void', "rt_spin_unlock", slk],
                ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                [ret]
            ]
        ],
        ['@gsr', "acr_workers_ptr", warr],
        [
            'let',
            [[i, i64, 0]],
            [
                while,
                ['<', i, nw],
                [
                    impl,
                    [
                        apple,
                        [
                            'let',
                            [
                                [w, i64, ['+', warr, ['*', i, 192]]],
                                [tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [tid_out, i64, ['ptr->i64', [alloca, 8]]]
                            ],
                            [
                                'if',
                                ['==', tc, 0],
                                [
                                    progn,
                                    ['call-void', "rt_spin_unlock", slk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                    [ret]
                                ]
                            ],
                            [
                                'if',
                                ['!=', slab_en, 0],
                                [
                                    'let',
                                    [[etc, i64, [sys, mmap, 0, 131072, 3, 34, -1, 0]]],
                                    [
                                        'if',
                                        ['or', ['<=', etc, 0], ['u>', etc, -4096]],
                                        [
                                            progn,
                                            ['sys-void', munmap, tc, 131072],
                                            ['call-void', "rt_spin_unlock", slk],
                                            ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                            [ret]
                                        ]
                                    ],
                                    ['@s', tc, 124104, etc]
                                ]
                            ],
                            ['@s', w, 72, i],
                            ['@s', w, 184, sim_seed],
                            ['@s', w, 48, tc],
                            ['@s', ['+', tc, 122880], 0, 1125899906842624],
                            ['@s', ['+', tc, 122888], 0, 0],
                            ['@s', ['+', tc, 122896], 0, w],
                            [
                                'if',
                                ['<', [call, "rt_pal_thread_spawn_tc", ['sym-addr', "rt_acr_worker_entry"], w, tc, tid_out], 0],
                                [
                                    progn,
                                    ['if', ['!=', slab_en, 0], ['sys-void', munmap, ['@l', tc, 124104], 131072]],
                                    ['sys-void', munmap, tc, 131072],
                                    ['call-void', "rt_spin_unlock", slk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                    [ret]
                                ]
                            ]
                        ]
                    ],
                    [
                        android,
                        [
                            'let',
                            [
                                [w, i64, ['+', warr, ['*', i, 192]]],
                                [tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [tid_out, i64, ['ptr->i64', [alloca, 8]]]
                            ],
                            [
                                'if',
                                ['==', tc, 0],
                                [
                                    progn,
                                    ['call-void', "rt_spin_unlock", slk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                    [ret]
                                ]
                            ],
                            [
                                'if',
                                ['!=', slab_en, 0],
                                [
                                    'let',
                                    [[etc, i64, [sys, mmap, 0, 131072, 3, 34, -1, 0]]],
                                    [
                                        'if',
                                        ['or', ['<=', etc, 0], ['u>', etc, -4096]],
                                        [
                                            progn,
                                            ['sys-void', munmap, tc, 131072],
                                            ['call-void', "rt_spin_unlock", slk],
                                            ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                            [ret]
                                        ]
                                    ],
                                    ['@s', tc, 124104, etc]
                                ]
                            ],
                            ['@s', w, 72, i],
                            ['@s', w, 184, sim_seed],
                            ['@s', w, 48, tc],
                            ['@s', ['+', tc, 122880], 0, 1125899906842624],
                            ['@s', ['+', tc, 122888], 0, 0],
                            ['@s', ['+', tc, 122896], 0, w],
                            [
                                'if',
                                ['<', [call, "rt_pal_thread_spawn_tc", ['sym-addr', "rt_acr_worker_entry"], w, tc, tid_out], 0],
                                [
                                    progn,
                                    ['if', ['!=', slab_en, 0], ['sys-void', munmap, ['@l', tc, 124104], 131072]],
                                    ['sys-void', munmap, tc, 131072],
                                    ['call-void', "rt_spin_unlock", slk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                    [ret]
                                ]
                            ]
                        ]
                    ],
                    [
                        portable,
                        [
                            'let*',
                            [
                                [w, i64, ['+', warr, ['*', i, 192]]],
                                [map_sz, i64, ['if', ['==', slab_en, 0], 2097152, 2228224]],
                                [stk, i64, [sys, mmap, 0, map_sz, 3, 34, -1, 0]]
                            ],
                            [
                                'if',
                                ['or', ['<=', stk, 0], ['u>', stk, -4096]],
                                [
                                    progn,
                                    ['call-void', "rt_spin_unlock", slk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                    [ret]
                                ]
                            ],
                            [
                                'if',
                                ['<', [sys, mprotect, stk, 4096, 0], 0],
                                [
                                    progn,
                                    ['sys-void', munmap, stk, map_sz],
                                    ['call-void', "rt_spin_unlock", slk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                    [ret]
                                ]
                            ],
                            [
                                'let',
                                [[tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, ['+', stk, 131072], 0, 0, 0]]],
                                [
                                    'if',
                                    ['==', tc, 0],
                                    [
                                        progn,
                                        ['sys-void', munmap, stk, map_sz],
                                        ['call-void', "rt_spin_unlock", slk],
                                        ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                        [ret]
                                    ]
                                ],
                                ['if', ['!=', slab_en, 0], ['@s', tc, 124104, ['+', stk, 2097152]]],
                                ['@s', w, 72, i],
                                ['@s', w, 184, sim_seed],
                                ['@s', w, 48, tc],
                                ['@s', ['+', tc, 122880], 0, 1125899906842624],
                                ['@s', ['+', tc, 122888], 0, 0],
                                ['@s', ['+', tc, 122896], 0, w],
                                [
                                    'let',
                                    [
                                        [
                                            tid,
                                            i64,
                                            [call, "rt_clone_thread", ['sym-addr', "rt_acr_worker_entry"], w, ['+', stk, 2097136], tc]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['<', tid, 0],
                                        [
                                            progn,
                                            ['sys-void', munmap, tc, 131072],
                                            ['sys-void', munmap, stk, map_sz],
                                            ['call-void', "rt_spin_unlock", slk],
                                            ['call-void', "rt_fatal_str", [data, "acr_d_msg_sched_err"]],
                                            [ret]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                ['set!', i, ['+', i, 1]]
            ]
        ],
        [
            'let',
            [[j, i64, 0]],
            [
                while,
                ['<', j, nw],
                [
                    'let',
                    [[w, i64, ['+', warr, ['*', j, 192]]]],
                    [while, ['==', ['@la', w, 64], 0], ['sys-void', futex, ['+', w, 64], 128, 0, 0, 0, 0]]
                ],
                ['set!', j, ['+', j, 1]]
            ]
        ],
        ['@gsr', "acr_inited", 1],
        ['call-void', "rt_spin_unlock", slk]
    ].

%% Assemble scheduler initialization, including joinable library workers.
% local
xa_acr_rt_sched_startup() ->
    [[routine, "rt_acr_ensure_sched", nil, '->', nil, ['if', ['!=', ['@gla', "acr_inited"], 0], [ret]], ['call-void', "rt_w2p_enter_multicore"], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_ok"]], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_err"]], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_down"]], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_normal"]], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_error"]], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_noproc"]], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_exit"]], [call, "rt_b_string_to_symbol", [data, "acr_d_sym_kill"]], [call, "rt_acr_tbl_ensure"], [call, "rt_acr_ensure_main"], ['let', [[slk, i64, ['sym-addr', "acr_sched_lock"]]], ['call-void', "rt_spin_lock", slk], ['if', ['!=', ['@gla', "acr_inited"], 0], [progn, ['call-void', "rt_spin_unlock", slk], [ret]]], ['let', [[tfd, i64, [sys, fcntl, 0, 1030, 512]]], ['if', ['>=', tfd, 0], ['sys-void', close, tfd]]], ['let*', [[ncpu, i64, [call, "rt_w2p_count_online_cpus"]], [def_w, i64, ['if', ['<=', ncpu, 0], 1, ['if', ['>', ncpu, 4], 4, ncpu]]], [sim_seed, i64, [call, "rt_acr_parse_sim_seed"]], [nw_env, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_workers"]], 18, def_w, 1, 256]], [nw, i64, ['if', ['!=', sim_seed, 0], 1, nw_env]], [nur_budget, i64, ['if', ['<', nw, 8], 33554432, ['*', nw, 4194304]]], [budget, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_budget"]], 17, 2000, 1, 100000000]], [stk_kb, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_stack_kb"]], 19, 256, 64, 2048]], [mframe, i64, ['@gla', "acr_max_frame"]], [guard_bytes, i64, ['if', ['==', ['arch-id'], 1], ['+', 278528, ['and', ['+', mframe, 16383], -16384]], ['+', 266240, ['and', ['+', mframe, 4095], -4096]]]], [stk_bytes, i64, ['+', ['if', ['==', ['arch-id'], 1], ['and', ['+', ['*', stk_kb, 1024], 16383], -16384], ['and', ['+', ['*', stk_kb, 1024], 4095], -4096]], guard_bytes]], [max_live, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_max_live"]], 19, 100000, 1, 1000000]], [max_mbox, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_max_mbox"]], 19, 1000000, 1, 100000000]], [pool_cap_def, i64, ['if', ['>', nw, 32], ['if', ['>', [shl, nw, 3], 1024], 1024, [shl, nw, 3]], 256]], [pool_cap, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_pool_cap"]], 19, pool_cap_def, 0, 1024]], [steal_env, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_work_steal"]], 21, 1, 0, 1]], [steal_en, i64, ['if', ['!=', sim_seed, 0], 0, steal_env]], [guard_pg, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_guard_pages"]], 22, 0, 0, 1]], [slab_en, i64, ['if', ['!=', guard_pg, 0], 0, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_slab"]], 15, 1, 0, 1]]], [nur_kb, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_nursery_kb"]], 21, 16, 16, 256]], [nur_bytes, i64, ['if', ['==', ['arch-id'], 1], ['and', ['+', ['*', nur_kb, 1024], 16383], -16384], ['and', ['+', ['*', nur_kb, 1024], 4095], -4096]]], [tc_cache_def, i64, ['if', ['>', nw, 128], [shl, nw, 3], 1024]], [tc_cache, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_tc_cache"]], 19, tc_cache_def, 0, 1000000]], [msg_cap_base, i64, ['if', ['==', ['arch-id'], 1], 1024, 4096]], [msg_cap_s, i64, ['if', ['>', nw, 8], ['*', msg_cap_base, [shr, ['+', nw, 7], 3]], msg_cap_base]], [msg_cap_def, i64, ['if', ['>', msg_cap_s, 65536], 65536, msg_cap_s]], [msg_cap, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_msg_pool_cap"]], 23, msg_cap_def, 0, 65536]], [old_cap_def, i64, ['if', ['>', nw, 8], ['if', ['>', [shl, nw, 23], 536870912], 536870912, [shl, nw, 23]], 67108864]], [old_cap, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_old_pool_cap"]], 23, old_cap_def, 0, 1073741824]], [fsgs_env, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_fsgsbase"]], 19, 1, 0, 1]], [use_fsgs, i64, ['if', ['!=', fsgs_env, 0], [call, "rt_acr_probe_fsgsbase"], 0]]], ['@gsr', "acr_use_fsgsbase", use_fsgs], [call, "rt_acr_pagesz"], ['call-void', "rt_acr_vdso_init"], ['@gsr', "acr_sim_seed", sim_seed], ['@gs', "acr_sim_rng", sim_seed], ['@gs', "acr_sim_started", 0], ['if', ['!=', sim_seed, 0], ['let', [[fail_reattach, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_sim_tc_oom"]], 21, 0, 0, 1]]], ['@gs', "acr_sim_tc_oom", fail_reattach]]], ['@gsr', "acr_slab_enabled", slab_en], ['@gsr', "acr_nursery_bytes", nur_bytes], ['let*', [[raw_nur, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_nursery_max"]], 22, -1, 0, 262144]], [max_nur, i64, ['if', ['<', raw_nur, 0], 262144, raw_nur]], [main_nur, i64, ['tc-load', 'nursery-size']], [cap, i64, ['if', ['and', ['>', main_nur, 0], ['<', main_nur, max_nur]], main_nur, max_nur]], [aligned, i64, ['and', cap, -16384]]], ['@gsr', "acr_nursery_max", ['if', ['==', slab_en, 0], 0, ['if', ['<', raw_nur, 0], ['-', 0, aligned], aligned]]]], ['@gsr', "acr_tc_cache", tc_cache], ['@gsr', "acr_tc_eff_cap", tc_cache], ['@gsr', "acr_msg_cap", ['+', msg_cap, 1]], ['@gsr', "acr_old_pool_cap", ['+', old_cap, 1]], ['@gsr', "acr_nur_pool_cap", 0], ['@gsr', "acr_pool_cap", pool_cap], ['@gsr', "acr_steal_enabled", steal_en], ['@gsr', "acr_nworkers", nw], ['@gsr', "acr_nur_budget", nur_budget], ['@gsr', "acr_slice_budget", budget], ['@gsr', "acr_stack_bytes", stk_bytes], ['@gsr', "acr_guard_bytes", guard_bytes], ['@gsr', "acr_max_live", max_live], ['@gsr', "acr_max_mbox", max_mbox], xa_acr_rt_sched_startup_workers()]]]].

%% Emit heap reclamation and actor exception handling.
% local
xa_acr_rt_sched_actor_catch() ->
    [
        [
            routine,
            "rt_acr_reclaim_heap_keep_rb",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w2p_pool_reset_scratch"],
            ['tc-store', 'is-major', 0],
            [
                'if',
                ['==', ['@l', ['+', tc, 69632], 0], 0],
                [
                    'let',
                    [
                        [os, i64, ['tc-load', 'old-start']],
                        [oe, i64, ['tc-load', 'old-end']],
                        [alt_s, i64, ['tc-load', 'old-alt-start']],
                        [alt_e, i64, ['tc-load', 'old-alt-end']],
                        [rb, i64, ['tc-load', 'remset-buf']],
                        [rc, i64, ['tc-load', 'remset-cap']],
                        [ns, i64, ['tc-load', 'nursery-start']]
                    ],
                    [
                        'let',
                        [[os_split, i64, ['@l', ['+', tc, 184], 0]]],
                        ['if', ['!=', os_split, 0], ['@s', ['+', tc, 184], 0, 0]],
                        [
                            'if',
                            ['and', ['!=', os, 0], ['u>', oe, os]],
                            [
                                'if',
                                ['!=', os_split, 0],
                                ['sys-void', munmap, os, ['-', oe, os]],
                                ['call-void', "rt_acr_old_free", os, ['-', oe, os], -1]
                            ]
                        ]
                    ],
                    ['tc-store', 'old-start', 0],
                    ['tc-store', 'old-end', 0],
                    ['tc-store', 'old-bump', 0],
                    [
                        'if',
                        ['and', ['!=', alt_s, 0], ['!=', alt_s, os], ['!=', alt_s, ns], ['u>', alt_e, alt_s]],
                        ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]]
                    ],
                    ['tc-store', 'old-alt-start', 0],
                    ['tc-store', 'old-alt-end', 0],
                    ['tc-store', 'remset-count', 0],
                    [
                        'if',
                        ['and', ['!=', rb, 0], ['!=', rc, 512]],
                        [
                            progn,
                            ['if', ['>', rc, 0], ['sys-void', munmap, rb, [shl, rc, 3]]],
                            ['tc-store', 'remset-buf', 0],
                            ['tc-store', 'remset-cap', 0]
                        ]
                    ],
                    ['tc-store', 'semi-size', ['@gla', "acr_nursery_bytes"]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_actor_catch",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [sv, i64, ['@l', ['+', tc, 122920], 0]]],
                ['@s', ['+', tc, 122904], 0, ['+', ['@l', ['+', tc, 122904], 0], 1]],
                ['@s', ['+', tc, 63392], 0, 0],
                ['@s', ['+', tc, 504], 0, 0],
                ['if', ['!=', ['@l', ['+', tc, 69632], 0], 0], [progn, ['sys-void', exit_group, 125], [ret]]],
                [
                    'if',
                    ['==', sv, 0],
                    [
                        progn,
                        ['call-void', "rt_write_cstr", 2, [data, "acr_d_err_pfx"]],
                        ['call-void', "rt_write_cstr", 2, msg],
                        ['call-void', "rt_write_cstr", 2, [data, "acr_d_nl"]],
                        ['sys-void', exit_group, 1],
                        [ret]
                    ]
                ],
                ['@s', ['+', tc, 344], 0, ['@l', sv, 0]],
                ['@s', ['+', tc, 352], 0, ['@l', sv, 8]],
                ['@s', ['+', tc, 360], 0, ['@l', sv, 16]],
                ['@s', ['+', tc, 376], 0, ['@l', sv, 24]],
                ['@s', ['+', tc, 384], 0, ['@l', sv, 32]],
                ['@s', ['+', tc, 392], 0, ['@l', sv, 40]],
                ['call-void', "rt_sb_unlock_locks", msg],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[node, i64, ['@l', ['+', tc, 400], 0]]],
                        ['if', ['==', node, 0], [break]],
                        ['@s', ['+', tc, 400], 0, ['@l', ['+', node, 33554424], 0]],
                        ['sys-void', munmap, node, 33554432]
                    ]
                ],
                ['@s', ['+', tc, 280], 0, 0],
                ['@s', ['+', tc, 288], 0, 0],
                ['@s', ['+', tc, 296], 0, 0],
                ['@s', ['+', tc, 304], 0, 0],
                ['@s', ['+', tc, 480], 0, 0],
                ['@s', ['+', tc, 488], 0, 0],
                [
                    'let',
                    [[sblim, i64, ['tc-load', 'sb-stack-limit']]],
                    [
                        'if',
                        ['!=', sblim, 0],
                        [progn, ['tc-store', 'sb-stack-limit', 0], ['sys-void', munmap, ['-', sblim, 131072], 16777216]]
                    ]
                ],
                ['call-void', "rt_acr_reclaim_heap_keep_rb", tc],
                ['hp-set', ['tc-load', 'nursery-start']],
                ['hl-set', ['tc-load', 'nursery-end']],
                ['@s', ['+', tc, 122904], 0, 0],
                ['call-void', "rt_acr_actor_finish", 1],
                [ret]
            ]
        ]
    ].

%% Emit green-actor entry and apply-list dispatch.
% local
xa_acr_rt_sched_actor_start() ->
    [
        [
            routine,
            "rt_acr_apply_list_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [tc0, i64, ['tc-load', base]],
                    [act, i64, ['@l', ['+', tc0, 122888], 0]],
                    [sv, ptr, [alloca, 48]],
                    [ab, i64, ['ptr->i64', [alloca, 16]]],
                    [sw0, i64, ['@l', act, 224]],
                    [sw1, i64, ['@l', act, 232]]
                ],
                ['@s', act, 232, 0],
                ['@sr', act, 224, 0],
                [store, i64, sv, 0, ['@l', ['+', tc0, 344], 0]],
                [store, i64, sv, 8, ['@l', ['+', tc0, 352], 0]],
                [store, i64, sv, 16, ['@l', ['+', tc0, 360], 0]],
                [store, i64, sv, 24, ['@l', ['+', tc0, 376], 0]],
                [store, i64, sv, 32, ['@l', ['+', tc0, 384], 0]],
                [store, i64, sv, 40, ['@l', ['+', tc0, 392], 0]],
                ['@s', ['+', tc0, 122920], 0, ['ptr->i64', sv]],
                [
                    'if',
                    ['==', ['@la', act, 192], 2],
                    [
                        'let',
                        [[kmsg, i64, ['@l', act, 112]]],
                        [store, val, ['i64->ptr', act], 104, [nil]],
                        ['@sr', act, 112, 0],
                        ['call-void', "rt_acr_sarg_free", kmsg],
                        ['call-void', "rt_acr_actor_finish", 1]
                    ]
                ],
                ['@s', ['+', tc0, 63392], 0, ['sym-addr', "rt_acr_actor_catch"]],
                ['tc-store', sandbox, 0],
                [
                    'let*',
                    [[fn, val, [load, val, ['i64->ptr', act], 104]], [amsg, i64, ['@l', act, 112]]],
                    [store, val, ['i64->ptr', act], 104, [nil]],
                    [
                        'let',
                        [[args, val, [nil]]],
                        [
                            'if',
                            ['!=', amsg, 0],
                            [
                                'if',
                                ['u<=', amsg, 15],
                                [
                                    'let',
                                    [[w0, i64, sw0], [w1, i64, sw1], [argc, i64, ['and', amsg, 3]], [v0, val, [nil]]],
                                    ['@sr', act, 112, 0],
                                    [
                                        'if',
                                        ['!=', ['and', amsg, 4], 0],
                                        [
                                            'let',
                                            [[p0, i64, [call, "rt_alloc", 16]]],
                                            [
                                                'if',
                                                ['==', p0, 0],
                                                ['call-void', "rt_gc_oom"],
                                                [progn, ['@s', p0, 0, 4168], ['@s', p0, 8, w0], ['set!', v0, ['i64->val', ['or', p0, 5]]]]
                                            ]
                                        ],
                                        ['set!', v0, ['if', ['==', w0, 6], ['$alien:sym:true'], ['i64->val', w0]]]
                                    ],
                                    [
                                        'let',
                                        [[v1, val, [nil]], [n, i64, ['if', ['==', argc, 1], 1, 2]]],
                                        [
                                            'if',
                                            ['==', n, 2],
                                            [
                                                'if',
                                                ['!=', ['and', amsg, 8], 0],
                                                [
                                                    'let',
                                                    [[p1, i64, [call, "rt_alloc", 16]]],
                                                    [
                                                        'if',
                                                        ['==', p1, 0],
                                                        ['call-void', "rt_gc_oom"],
                                                        [progn, ['@s', p1, 0, 4168], ['@s', p1, 8, w1], ['set!', v1, ['i64->val', ['or', p1, 5]]]]
                                                    ]
                                                ],
                                                ['set!', v1, ['if', ['==', w1, 6], ['$alien:sym:true'], ['i64->val', w1]]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['and', ['==', ['and', ['val->i64', fn], 7], 4], ['==', ['@l', ['-', ['val->i64', fn], 4], 16], n]],
                                            [
                                                progn,
                                                [store, val, ['i64->ptr', ab], 0, v0],
                                                [store, val, ['i64->ptr', ab], 8, v1],
                                                ['let', [['_r', val, ['call-rt', "rt_call_clo", fn, n, ab]]], [ret, [nil]]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', n, 1],
                                            ['set!', args, [call, "rt_b_cons", v0, [nil]]],
                                            [
                                                'let',
                                                [[tail1, val, [call, "rt_b_cons", v1, [nil]]]],
                                                ['set!', args, [call, "rt_b_cons", v0, tail1]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let-mv',
                                    [[dec, val], [ok, i64]],
                                    [call, "rt_wire_decode", amsg],
                                    ['@sr', act, 112, 0],
                                    ['call-void', "rt_acr_sarg_free", amsg],
                                    ['if', ['!=', ok, 0], ['set!', args, dec]]
                                ]
                            ]
                        ],
                        ['let', [['_ign', val, ['call-rt', "rt_apply_list", fn, args]]], [ret, [nil]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_actor_entry",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_acr_finish_handoff"],
            [
                'let',
                [['_res', val, [call, "rt_acr_apply_list_entry"]]],
                ['call-void', "rt_acr_actor_finish", 0],
                [ret]
            ]
        ]
    ].

%% Emit actor termination and deferred preemption.
% local
xa_acr_rt_sched_actor_exit() ->
    [
        [
            routine,
            "rt_acr_actor_finish",
            [[err_in, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let*',
                [[tc1, i64, ['tc-load', base]], [act, i64, ['@l', ['+', tc1, 122888], 0]]],
                [
                    'let',
                    [
                        [is_err, i64, ['if', ['and', ['==', err_in, 0], ['!=', ['@la', act, 192], 2]], 0, 1]],
                        [pbatch, i64, ['@l', act, 232]]
                    ],
                    [
                        'if',
                        ['!=', pbatch, 0],
                        [
                            progn,
                            ['@sr', act, 224, 0],
                            ['@s', act, 232, 0],
                            [
                                'if',
                                ['!=', ['and', pbatch, 1], 0],
                                ['call-void', "rt_acr_mlane_free_list", ['-', pbatch, 1]],
                                ['call-void', "rt_acr_msg_free", pbatch]
                            ]
                        ]
                    ],
                    ['if', ['!=', ['@l', ['+', tc1, 63392], 0], 0], ['@s', ['+', tc1, 63392], 0, 0]],
                    ['@s', ['+', tc1, 122920], 0, 0],
                    ['@s', ['+', tc1, 122904], 0, 1],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[node, i64, ['@l', ['+', tc1, 400], 0]]],
                            ['if', ['==', node, 0], [break]],
                            ['@s', ['+', tc1, 400], 0, ['@l', ['+', node, 33554424], 0]],
                            ['sys-void', munmap, node, 33554432]
                        ]
                    ],
                    [
                        'let',
                        [[sblim, i64, ['tc-load', 'sb-stack-limit']]],
                        [
                            'if',
                            ['!=', sblim, 0],
                            [progn, ['tc-store', 'sb-stack-limit', 0], ['sys-void', munmap, ['-', sblim, 131072], 16777216]]
                        ]
                    ],
                    [
                        'if',
                        ['!=', ['@l', ['+', tc1, 69648], 0], 0],
                        ['call-void', "rt_w2p_sbin_release_all", 1],
                        [
                            progn,
                            ['if', ['!=', ['@l', ['+', tc1, 69704], 0], 0], ['@s', ['+', tc1, 69704], 0, 0]],
                            ['if', ['!=', ['@l', ['+', tc1, 69712], 0], 0], ['@s', ['+', tc1, 69712], 0, 0]]
                        ]
                    ],
                    [
                        'if',
                        ['!=', ['@l', ['+', tc1, 69720], 0], 0],
                        [
                            progn,
                            ['call-void', "rt_w1s_fut_weak_release_all", tc1, 0],
                            ['call-void', "rt_w2p_fut_drain_dead", tc1],
                            ['call-void', "rt_w1s_fut_weak_unmap_tab", tc1]
                        ]
                    ],
                    [
                        'let',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [nsz, i64, ['tc-load', 'nursery-size']],
                            [os, i64, ['tc-load', 'old-start']],
                            [oe, i64, ['tc-load', 'old-end']],
                            [ob, i64, ['tc-load', 'old-bump']],
                            [alt_s, i64, ['tc-load', 'old-alt-start']],
                            [alt_e, i64, ['tc-load', 'old-alt-end']],
                            [rb, i64, ['tc-load', 'remset-buf']],
                            [rc, i64, ['tc-load', 'remset-cap']]
                        ],
                        ['hp-set', 0],
                        ['hl-set', 0],
                        ['tc-store', 'nursery-start', 0],
                        ['tc-store', 'nursery-end', 0],
                        ['tc-store', 'nursery-size', 0],
                        ['tc-store', 'old-start', 0],
                        ['tc-store', 'old-end', 0],
                        ['tc-store', 'old-bump', 0],
                        ['tc-store', 'old-alt-start', 0],
                        ['tc-store', 'old-alt-end', 0],
                        ['tc-store', 'remset-buf', 0],
                        ['tc-store', 'remset-count', 0],
                        ['tc-store', 'remset-cap', 0],
                        [
                            'let*',
                            [
                                [base_nsz, i64, ['@gla', "acr_nursery_bytes"]],
                                [stk1, i64, ['@l', act, 40]],
                                [ssz1, i64, ['@l', act, 48]],
                                [slab1, i64, ['if', ['and', ['!=', stk1, 0], ['!=', ['@gla', "acr_slab_enabled"], 0]], 1, 0]],
                                [cns, i64, ['if', ['!=', slab1, 0], ['+', ['+', stk1, ssz1], 3456], ['+', tc1, 123008]]],
                                [keep_ns, i64, ['if', ['==', ns, cns], 1, 0]],
                                [keep_rb, i64, ['if', ['==', rb, ['+', cns, base_nsz]], 1, 0]]
                            ],
                            [
                                'if',
                                ['!=', keep_ns, 0],
                                ['@s', ['+', tc1, 122968], 0, ns],
                                [
                                    progn,
                                    ['@s', ['+', tc1, 122968], 0, 0],
                                    [
                                        'if',
                                        ['and', ['!=', ns, 0], ['>', nsz, 0]],
                                        [
                                            'if',
                                            ['!=', slab1, 0],
                                            [
                                                progn,
                                                ['call-void', "rt_acr_nur_free", ns, nsz],
                                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0, ['-', 0, nsz]]
                                            ],
                                            ['sys-void', munmap, ns, nsz]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', keep_rb, 0],
                                ['@s', ['+', tc1, 122976], 0, rb],
                                [
                                    progn,
                                    ['@s', ['+', tc1, 122976], 0, 0],
                                    ['if', ['and', ['!=', rb, 0], ['>', rc, 0]], ['sys-void', munmap, rb, [shl, rc, 3]]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[os_split, i64, ['@l', ['+', tc1, 184], 0]]],
                            ['if', ['!=', os_split, 0], ['@s', ['+', tc1, 184], 0, 0]],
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
                        ],
                        [
                            'if',
                            ['and', ['!=', alt_s, 0], ['!=', alt_s, os], ['!=', alt_s, ns], ['u>', alt_e, alt_s]],
                            ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]]
                        ]
                    ],
                    ['if', ['and', ['==', is_err, 0], ['==', ['@la', act, 192], 2]], ['set!', is_err, 1]],
                    ['@s', ['+', tc1, 122928], 0, ['if', ['==', is_err, 0], 3, 4]],
                    [
                        'let*',
                        [
                            [w1, i64, ['@l', ['+', tc1, 122896], 0]],
                            [sched_rsp, i64, ['@l', w1, 40]],
                            [sched_tc, i64, ['@l', w1, 48]]
                        ],
                        ['call-void', "rt_acr_ctx_switch", ['+', act, 24], sched_rsp, sched_tc]
                    ],
                    ['sys-void', exit_group, 124],
                    [ret]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_poll_slow",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [act, i64, ['@l', ['+', tc, 122888], 0]]],
                ['if', ['==', act, 0], [progn, ['@s', ['+', tc, 122880], 0, 1125899906842624], [ret]]],
                ['if', ['>', ['@l', ['+', tc, 122904], 0], 0], [progn, ['@s', ['+', tc, 122912], 0, 1], [ret]]],
                [
                    'if',
                    ['==', ['@la', act, 192], 2],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_killed"]], [ret]]
                ],
                [
                    'let*',
                    [
                        [w, i64, ['@l', ['+', tc, 122896], 0]],
                        [sched_rsp, i64, ['@l', w, 40]],
                        [sched_tc, i64, ['@l', w, 48]]
                    ],
                    ['@s', ['+', tc, 122912], 0, 0],
                    ['@s', ['+', tc, 122928], 0, 1],
                    ['call-void', "rt_acr_ctx_switch", ['+', act, 24], sched_rsp, sched_tc],
                    ['call-void', "rt_acr_finish_handoff"],
                    [ret]
                ]
            ]
        ]
    ].

%% Emit Linux ELF64 vDSO auxv reader and symbol resolver.
% local
xa_acr_rt_sched_vdso_elf() ->
    [
        [
            routine,
            "rt_acr_auxv_ehdr",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [ret, 0]],
                [android, [ret, 0]],
                [
                    portable,
                    [
                        'let',
                        [[afd, i64, [sys, openat, -100, ['val->i64', [data, "acr_d_auxv_path"]], 524288, 0]]],
                        ['if', ['<', afd, 0], [ret, 0]],
                        [
                            'let',
                            [[ent, ptr, [alloca, 16]], [got, i64, 0], [ehdr, i64, 0]],
                            [
                                while,
                                ['<', got, 16],
                                [
                                    'let',
                                    [[nr, i64, [sys, read, afd, ['+', ['ptr->i64', ent], got], ['-', 16, got]]]],
                                    ['if', ['==', nr, -4], [continue]],
                                    ['if', ['<=', nr, 0], [break]],
                                    ['set!', got, ['+', got, nr]],
                                    [
                                        'if',
                                        ['==', got, 16],
                                        [
                                            'let',
                                            [[at, i64, [load, i64, ent, 0]]],
                                            ['if', ['==', at, 33], ['set!', ehdr, [load, i64, ent, 8]]],
                                            ['if', ['and', ['!=', at, 0], ['!=', at, 33]], ['set!', got, 0]]
                                        ]
                                    ]
                                ]
                            ],
                            ['sys-void', close, afd],
                            [ret, ehdr]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_vdso_cstr_eq",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, 64],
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
            "rt_acr_vdso_gnu_nsyms",
            [[gh, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [gp, ptr, ['i64->ptr', gh]],
                    [nb, i64, ['and', [zext, i64, [load, i32, gp, 0]], 4294967295]],
                    [symoff, i64, ['and', [zext, i64, [load, i32, gp, 4]], 4294967295]],
                    [bsz, i64, ['and', [zext, i64, [load, i32, gp, 8]], 4294967295]]
                ],
                ['if', ['or', ['==', nb, 0], ['>', nb, 4096], ['>', bsz, 4096]], [ret, 0]],
                [
                    'let',
                    [[buckets, i64, ['+', ['+', gh, 16], [shl, bsz, 3]]], [max_s, i64, 0], [i, i64, 0]],
                    [
                        while,
                        ['<', i, nb],
                        [
                            'let',
                            [[b, i64, ['and', [zext, i64, [load, i32, ['i64->ptr', buckets], [shl, i, 2]]], 4294967295]]],
                            ['if', ['>', b, max_s], ['set!', max_s, b]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['if', ['<', max_s, symoff], [ret, symoff]],
                    [
                        'let',
                        [[chains, i64, ['+', buckets, [shl, nb, 2]]], [cur, i64, max_s], [guard, i64, 0]],
                        [
                            while,
                            ['<', guard, 1024],
                            [
                                'let',
                                [
                                    [
                                        cv,
                                        i64,
                                        ['and', [zext, i64, [load, i32, ['i64->ptr', chains], [shl, ['-', cur, symoff], 2]]], 4294967295]
                                    ]
                                ],
                                ['if', ['!=', ['and', cv, 1], 0], [ret, ['+', cur, 1]]],
                                ['set!', cur, ['+', cur, 1]],
                                ['set!', guard, ['+', guard, 1]]
                            ]
                        ],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_vdso_lookup",
            [[base, i64], [target, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', base, 0], [ret, 0]],
            [
                'let',
                [[bp, ptr, ['i64->ptr', base]]],
                ['if', ['!=', ['and', [zext, i64, [load, i32, bp, 0]], 4294967295], 1179403647], [ret, 0]],
                [
                    'if',
                    ['or', ['!=', [zext, i64, [load, i8, bp, 4]], 2], ['!=', [zext, i64, [load, i8, bp, 5]], 1]],
                    [ret, 0]
                ],
                [
                    'let',
                    [
                        [phoff, i64, [load, i64, bp, 32]],
                        [phent, i64, ['and', [zext, i64, [load, i16, bp, 54]], 65535]],
                        [phnum, i64, ['and', [zext, i64, [load, i16, bp, 56]], 65535]]
                    ],
                    ['if', ['or', ['==', phoff, 0], ['<', phent, 56], ['==', phnum, 0], ['>', phnum, 64]], [ret, 0]],
                    [
                        'let',
                        [[load_bias, i64, 0], [has_load, i64, 0], [dyn_va, i64, 0], [has_dyn, i64, 0], [i, i64, 0]],
                        [
                            while,
                            ['<', i, phnum],
                            [
                                'let*',
                                [
                                    [ph, ptr, ['i64->ptr', ['+', ['+', base, phoff], ['*', i, phent]]]],
                                    [pt, i64, ['and', [zext, i64, [load, i32, ph, 0]], 4294967295]],
                                    [po, i64, [load, i64, ph, 8]],
                                    [pva, i64, [load, i64, ph, 16]]
                                ],
                                [
                                    'if',
                                    ['and', ['==', pt, 1], ['==', has_load, 0]],
                                    [progn, ['set!', load_bias, ['-', ['+', base, po], pva]], ['set!', has_load, 1]]
                                ],
                                ['if', ['==', pt, 2], [progn, ['set!', dyn_va, pva], ['set!', has_dyn, 1]]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['if', ['or', ['==', has_load, 0], ['==', has_dyn, 0]], [ret, 0]],
                        [
                            'let',
                            [
                                [dyn, i64, ['+', load_bias, dyn_va]],
                                [strtab, i64, 0],
                                [symtab, i64, 0],
                                [sysv_h, i64, 0],
                                [gnu_h, i64, 0],
                                [di, i64, 0]
                            ],
                            [
                                while,
                                ['<', di, 256],
                                [
                                    'let',
                                    [[tag, i64, ['@l', ['+', dyn, [shl, di, 4]], 0]], [dv, i64, ['@l', ['+', dyn, [shl, di, 4]], 8]]],
                                    ['if', ['==', tag, 0], [break]],
                                    ['if', ['==', tag, 5], ['set!', strtab, ['+', load_bias, dv]]],
                                    ['if', ['==', tag, 6], ['set!', symtab, ['+', load_bias, dv]]],
                                    ['if', ['==', tag, 4], ['set!', sysv_h, ['+', load_bias, dv]]],
                                    ['if', ['==', tag, 1879047925], ['set!', gnu_h, ['+', load_bias, dv]]]
                                ],
                                ['set!', di, ['+', di, 1]]
                            ],
                            ['if', ['or', ['==', strtab, 0], ['==', symtab, 0]], [ret, 0]],
                            [
                                'let',
                                [
                                    [
                                        nsyms,
                                        i64,
                                        [
                                            'if',
                                            ['!=', sysv_h, 0],
                                            ['and', [zext, i64, [load, i32, ['i64->ptr', sysv_h], 4]], 4294967295],
                                            ['if', ['!=', gnu_h, 0], [call, "rt_acr_vdso_gnu_nsyms", gnu_h], 0]
                                        ]
                                    ],
                                    [si, i64, 1]
                                ],
                                ['if', ['or', ['<=', nsyms, 1], ['>', nsyms, 1024]], [ret, 0]],
                                [
                                    while,
                                    ['<', si, nsyms],
                                    [
                                        'let*',
                                        [
                                            [sp, ptr, ['i64->ptr', ['+', symtab, ['*', si, 24]]]],
                                            [sname, i64, ['and', [zext, i64, [load, i32, sp, 0]], 4294967295]],
                                            [sinfo, i64, [zext, i64, [load, i8, sp, 4]]],
                                            [shndx, i64, ['and', [zext, i64, [load, i16, sp, 6]], 65535]],
                                            [sval, i64, [load, i64, sp, 8]],
                                            [stype, i64, ['and', sinfo, 15]]
                                        ],
                                        [
                                            'if',
                                            ['and', ['!=', shndx, 0], ['!=', sval, 0], ['or', ['==', stype, 2], ['==', stype, 0]]],
                                            [
                                                'if',
                                                ['!=', [call, "rt_acr_vdso_cstr_eq", ['+', strtab, sname], target], 0],
                                                [ret, ['+', load_bias, sval]]
                                            ]
                                        ]
                                    ],
                                    ['set!', si, ['+', si, 1]]
                                ],
                                [ret, 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit Linux vDSO clock_gettime initialization and fast monotonic nanosecond reader.
% local
xa_acr_rt_sched_vdso_clock() ->
    [
        [
            routine,
            "rt_acr_vdso_init",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [apple, [ret]],
                [android, [ret]],
                [
                    portable,
                    [
                        'if',
                        ['!=', [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_no_vdso"]], 18, 0, 0, 1], 0],
                        [ret]
                    ],
                    [
                        'let',
                        [[ehdr, i64, [call, "rt_acr_auxv_ehdr"]]],
                        ['if', ['==', ehdr, 0], [ret]],
                        [
                            'let*',
                            [
                                [
                                    tname,
                                    i64,
                                    [
                                        'if',
                                        ['==', ['arch-id'], 1],
                                        ['val->i64', [data, "acr_d_vdso_sym_a64"]],
                                        ['val->i64', [data, "acr_d_vdso_sym_x64"]]
                                    ]
                                ],
                                [fn, i64, [call, "rt_acr_vdso_lookup", ehdr, tname]]
                            ],
                            [
                                'if',
                                ['!=', fn, 0],
                                [
                                    'let',
                                    [[clo, i64, ['sym-addr', "acr_vdso_clock_clo"]]],
                                    ['@s', clo, 0, 8224],
                                    ['@s', clo, 16, 2],
                                    ['@s', clo, 24, 0],
                                    ['@sr', clo, 8, fn],
                                    ['@gsr', "acr_vdso_clock_fn", fn]
                                ]
                            ]
                        ]
                    ],
                    [ret]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_now_ns",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [tailcall, "rt_w1s_now_ns"]],
                [android, [tailcall, "rt_w1s_now_ns"]],
                [
                    portable,
                    [
                        'let',
                        [[fn, i64, ['@gla', "acr_vdso_clock_fn"]]],
                        [
                            'if',
                            ['!=', fn, 0],
                            [
                                'let*',
                                [
                                    [ts_i, i64, ['ptr->i64', [alloca, 16]]],
                                    [
                                        rc,
                                        i64,
                                        [
                                            'val->i64',
                                            [
                                                'call-clo',
                                                ['i64->val', ['or', ['sym-addr', "acr_vdso_clock_clo"], 4]],
                                                ['i64->val', 1],
                                                ['i64->val', ts_i]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', ['and', rc, 4294967295], 0],
                                    [ret, ['+', ['*', ['@l', ts_i, 0], 1000000000], ['@l', ts_i, 8]]]
                                ]
                            ]
                        ],
                        [tailcall, "rt_w1s_now_ns"]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_sys_time_ns",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[now, i64, [call, "rt_acr_now_ns"]]],
                ['if', ['<', now, 0], [ret, ['fix-word', 0]]],
                ['if', ['==', [sar, [shl, now, 3], 3], now], [ret, ['fix-word', [shl, now, 3]]]],
                [ret, ['call-rt', "rt_u64_to_val", now]]
            ]
        ],
        [
            routine,
            "rt_acr_wall_sec",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[ts_i, i64, ['ptr->i64', [alloca, 16]]]],
                        ['@s', ts_i, 0, 0],
                        ['@s', ts_i, 8, 0],
                        ['if', ['<', [sys, clock_gettime, 0, ts_i], 0], [ret, -1]],
                        [ret, ['@l', ts_i, 0]]
                    ]
                ],
                [
                    android,
                    [
                        'let',
                        [[ts_i, i64, ['ptr->i64', [alloca, 16]]]],
                        ['@s', ts_i, 0, 0],
                        ['@s', ts_i, 8, 0],
                        ['if', ['<', [sys, clock_gettime, 0, ts_i], 0], [ret, -1]],
                        [ret, ['@l', ts_i, 0]]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[fn, i64, ['@gla', "acr_vdso_clock_fn"]], [ts_i, i64, ['ptr->i64', [alloca, 16]]]],
                        ['@s', ts_i, 0, 0],
                        ['@s', ts_i, 8, 0],
                        [
                            'if',
                            ['!=', fn, 0],
                            [
                                'let',
                                [
                                    [
                                        rc,
                                        i64,
                                        [
                                            'val->i64',
                                            [
                                                'call-clo',
                                                ['i64->val', ['or', ['sym-addr', "acr_vdso_clock_clo"], 4]],
                                                ['i64->val', 0],
                                                ['i64->val', ts_i]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', ['==', ['and', rc, 4294967295], 0], [ret, ['@l', ts_i, 0]]]
                            ]
                        ],
                        ['if', ['<', [sys, clock_gettime, 0, ts_i], 0], [ret, -1]],
                        [ret, ['@l', ts_i, 0]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_sys_wall_seconds",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[sec, i64, [call, "rt_acr_wall_sec"]]],
                [
                    'if',
                    ['and', ['>=', sec, 0], ['==', [sar, [shl, sec, 3], 3], sec]],
                    [ret, ['fix-word', [shl, sec, 3]]]
                ],
                [ret, ['fix-word', -8]]
            ]
        ]
    ].

%% Emit the GC-free restore of a stack-detached actor's pid/pair-only parked heap (a copy plus a linear root rebase).
% local
xa_acr_rt_sched_park_direct() ->
    [
        [
            routine,
            "rt_acr_rebase_range",
            [[s, i64], [e, i64], [hb, i64], [hlen, i64], [delta, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[p, i64, s]],
                [
                    while,
                    ['u<', p, e],
                    [
                        'let',
                        [[v, i64, ['@l', p, 0]]],
                        [
                            'if',
                            ['and', ['u<', ['-', v, hb], hlen], ['u<', ['-', ['and', v, 7], 1], 6]],
                            ['@s', p, 0, ['+', v, delta]]
                        ]
                    ],
                    ['set!', p, ['+', p, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_count_range",
            [[s, i64], [e, i64], [hb, i64], [hlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, s], [n, i64, 0]],
                [
                    while,
                    ['u<', p, e],
                    [
                        'let',
                        [[v, i64, ['@l', p, 0]]],
                        [
                            'if',
                            ['and', ['u<', ['-', v, hb], hlen], ['u<', ['-', ['and', v, 7], 1], 6]],
                            ['set!', n, ['+', n, 1]]
                        ]
                    ],
                    ['set!', p, ['+', p, 8]]
                ],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_acr_rebase_pairs",
            [[q, i64], [e, i64], [hb, i64], [hlen, i64], [delta, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                while,
                ['u<', q, e],
                [
                    'if',
                    ['==', ['@l', q, 0], 6152],
                    [
                        'let',
                        [[a, i64, ['@l', q, 8]], [d, i64, ['@l', q, 16]]],
                        [
                            'if',
                            ['and', ['u<', ['-', a, hb], hlen], ['u<', ['-', ['and', a, 7], 1], 6]],
                            ['@s', q, 8, ['+', a, delta]]
                        ],
                        [
                            'if',
                            ['and', ['u<', ['-', d, hb], hlen], ['u<', ['-', ['and', d, 7], 1], 6]],
                            ['@s', q, 16, ['+', d, delta]]
                        ],
                        ['set!', q, ['+', q, 24]]
                    ],
                    ['set!', q, ['+', q, 16]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_park_heap_direct",
            [[tc, i64], [blk, i64], [srsp, i64], [ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[hlen, i64, ['@l', blk, 16]], [hb, i64, ['+', blk, 64]], [pairs, i64, 0]],
                ['if', ['or', ['<=', hlen, 0], ['>', hlen, 1024], ['!=', ['and', hlen, 7], 0]], [ret, 0]],
                [
                    'let',
                    [[p, i64, hb]],
                    [
                        while,
                        ['u<', p, ['+', hb, hlen]],
                        [
                            'let',
                            [[h, i64, ['@l', p, 0]]],
                            [
                                'if',
                                ['==', h, 4168],
                                ['set!', p, ['+', p, 16]],
                                [
                                    'if',
                                    ['==', h, 6152],
                                    [progn, ['set!', p, ['+', p, 24]], ['set!', pairs, 1]],
                                    [
                                        progn,
                                        ['if', ['!=', ['@gl', "acr_wake_stats"], 1], ['call-void', "rt_acr_wake_stat_fb"]],
                                        [ret, 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['!=', p, ['+', hb, hlen]], [ret, 0]]
                ],
                [
                    'let',
                    [[tp, ptr, ['i64->ptr', tc]]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', [load, i64, tp, 40], 0],
                            ['!=', [load, i64, tp, 64], 0],
                            ['!=', [load, i64, tp, 72], 0],
                            ['!=', [load, i64, tp, 96], 0],
                            ['!=', [load, i64, tp, 104], 0],
                            ['!=', [load, i64, tp, 112], 0],
                            ['!=', [load, i64, tp, 128], 0],
                            ['!=', [load, i64, tp, 200], 0],
                            ['==', [load, i64, tp, 272], 0],
                            ['!=', [load, i64, tp, 280], 0],
                            ['!=', [load, i64, tp, 320], 0],
                            ['!=', [load, i64, tp, 400], 0],
                            ['!=', [load, i64, tp, 480], 0],
                            ['!=', [load, i64, tp, 65496], 0],
                            ['!=', [load, i64, tp, 69648], 0],
                            ['!=', [load, i64, tp, 69720], 0],
                            ['!=', [load, i64, tp, 70056], 0],
                            ['!=', [load, i64, tp, 73696], 0],
                            ['!=', [load, i64, tp, 73704], 0]
                        ],
                        [ret, 0]
                    ]
                ],
                [memcpy, ['i64->ptr', ns], ['i64->ptr', hb], hlen],
                [
                    'let*',
                    [
                        [delta, i64, ['-', ns, hb]],
                        [x64, i64, ['if', ['==', ['arch-id'], 0], 1, 0]],
                        [rs, i64, ['+', srsp, ['if', ['!=', x64, 0], 0, 16]]],
                        [fp, i64, ['@l', ['+', srsp, ['if', ['!=', x64, 0], 40, 0]], 0]]
                    ],
                    [
                        'if',
                        ['!=', ['@gl', "acr_wake_stats"], 1],
                        ['call-void', "rt_acr_wake_stat_ok", tc, srsp, hb, hlen, pairs]
                    ],
                    ['call-void', "rt_acr_rebase_range", rs, ['+', rs, ['if', ['!=', x64, 0], 16, 32]], hb, hlen, delta],
                    [
                        'if',
                        ['!=', x64, 0],
                        ['call-void', "rt_acr_rebase_range", ['+', srsp, 32], ['+', srsp, 40], hb, hlen, delta]
                    ],
                    [
                        while,
                        ['and', ['!=', fp, 0], ['==', ['and', fp, 7], 0]],
                        [
                            'let',
                            [[n, i64, ['@l', ['-', fp, 8], 0]]],
                            [
                                'if',
                                ['and', ['>', n, 0], ['<', n, 65536]],
                                [
                                    'call-void',
                                    "rt_acr_rebase_range",
                                    ['-', fp, [shl, ['+', n, 1], 3]],
                                    ['-', fp, 8],
                                    hb,
                                    hlen,
                                    delta
                                ]
                            ]
                        ],
                        ['set!', fp, ['@l', fp, 0]]
                    ],
                    ['call-void', "rt_acr_rebase_range", ['+', tc, 232], ['+', tc, 264], hb, hlen, delta],
                    ['call-void', "rt_acr_rebase_range", ['+', tc, 65480], ['+', tc, 65488], hb, hlen, delta],
                    ['call-void', "rt_acr_rebase_range", ['+', tc, 69744], ['+', tc, 69800], hb, hlen, delta],
                    ['if', ['!=', pairs, 0], ['call-void', "rt_acr_rebase_pairs", ns, ['+', ns, hlen], hb, hlen, delta]],
                    [memset, ['i64->ptr', hb], [trunc, i8, 0], hlen],
                    [ret, 1]
                ]
            ]
        ]
    ].

%% Emit the locked spill of native main's fan-in lane into its queue and main's own lane batch.
% local
xa_acr_rt_sched_mlane_drain() ->
    [
        [
            routine,
            "rt_acr_mbox_append_imm_locked",
            [[act, i64], [w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [tl, i64, ['@l', act, 80]],
                    [
                        wi,
                        i64,
                        [
                            'if',
                            ['and', ['!=', tl, 0], ['!=', ['and', ['@l', tl, 16], [shl, 1, 59]], 0]],
                            ['@l', tl, 32],
                            256
                        ]
                    ]
                ],
                [
                    'if',
                    ['<', wi, 256],
                    [progn, [storex, i64, ['i64->ptr', tl], wi, 8, 40, w], ['@s', tl, 32, ['+', wi, 1]], [ret, 1]]
                ],
                [
                    'let',
                    [[msg, i64, [call, "rt_acr_msg_alloc"]]],
                    ['if', ['==', msg, 0], [ret, 0]],
                    ['@s', msg, 0, 0],
                    ['@s', msg, 16, [shl, 1, 59]],
                    ['@s', msg, 24, 0],
                    ['@s', msg, 32, 1],
                    ['@s', msg, 40, w],
                    ['if', ['==', tl, 0], ['@s', act, 72, msg], ['@s', tl, 0, msg]],
                    ['@s', act, 80, msg],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_append_chain",
            [[act, i64], [first, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, first], [last, i64, 0], [k, i64, 0]],
                [
                    while,
                    ['!=', p, 0],
                    ['if', ['==', [call, "rt_acr_mbox_append_imm_locked", act, ['@l', p, 8]], 0], [break]],
                    ['set!', k, ['+', k, 1]],
                    ['set!', last, p],
                    ['set!', p, ['@l', p, 0]]
                ],
                ['@s', act, 168, ['+', ['@l', act, 168], k]],
                ['if', ['!=', last, 0], ['call-void', "rt_acr_mlane_free_chain", first, last]],
                [ret, p]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_reverse",
            [[c, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[prev, i64, 0], [p, i64, ['and', c, 281474976710655]]],
                [
                    while,
                    ['!=', p, 0],
                    ['let', [[nx, i64, ['@l', p, 0]]], ['@s', p, 0, prev], ['set!', prev, p], ['set!', p, nx]]
                ],
                [ret, prev]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_spill_locked",
            [[act, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ovp, i64, ['sym-addr', "acr_mlane_ovf"]],
                    [mlen0, i64, ['@l', act, 168]],
                    [r, i64, [call, "rt_acr_mlane_append_chain", act, ['@l', ovp, 0]]]
                ],
                ['@sr', ovp, 0, r],
                [
                    'if',
                    ['==', r, 0],
                    [
                        'let',
                        [[c, i64, [xchg, i64, ['i64->ptr', ['sym-addr', "acr_mlane_head"]], 0, 0]]],
                        [
                            'if',
                            ['!=', c, 0],
                            [
                                'let',
                                [[r2, i64, [call, "rt_acr_mlane_append_chain", act, [call, "rt_acr_mlane_reverse", c]]]],
                                ['@sr', ovp, 0, r2]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', mlen0, 0], ['or', ['!=', ['@l', act, 168], 0], ['!=', ['@la', ovp, 0], 0]]],
                    [
                        progn,
                        [xadd, i64, ['i64->ptr', act], 152, 1],
                        ['if', ['!=', ['@la', act, 120], 0], ['sys-void', futex, ['+', act, 152], 129, 1, 0, 0, 0]]
                    ]
                ],
                [ret, ['if', ['!=', ['@l', ovp, 0], 0], -2, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_take_locked",
            [[act, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[ovp, i64, ['sym-addr', "acr_mlane_ovf"]], [f, i64, ['@l', ovp, 0]], [cnt, i64, 0]],
                [
                    'if',
                    ['==', f, 0],
                    [
                        'let',
                        [[hp, i64, ['sym-addr', "acr_mlane_head"]]],
                        ['if', ['==', ['@la', hp, 0], 0], [ret, 0]],
                        [
                            'let',
                            [[c, i64, [xchg, i64, ['i64->ptr', hp], 0, 0]]],
                            ['set!', cnt, [shr, c, 48]],
                            ['set!', f, [call, "rt_acr_mlane_reverse", c]]
                        ]
                    ],
                    [
                        'let',
                        [[p, i64, f]],
                        ['@unspin', ovp],
                        [while, ['!=', p, 0], ['set!', cnt, ['+', cnt, 1]], ['set!', p, ['@l', p, 0]]]
                    ]
                ],
                ['@sr', act, 224, cnt],
                ['@gs', "acr_mlane_pfirst", f],
                ['@gs', "acr_mlane_pcur", f],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_pop",
            [[act, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, i64, ['sym-addr', "acr_mlane_pcur"]], [c, i64, ['@l', cp, 0]]],
                ['if', ['==', c, 0], [ret, 0, 0]],
                [
                    'let',
                    [[w, i64, ['@l', c, 8]], [nx, i64, ['@l', c, 0]]],
                    ['@s', cp, 0, nx],
                    [
                        'if',
                        ['==', nx, 0],
                        [
                            'let',
                            [[fp, i64, ['sym-addr', "acr_mlane_pfirst"]]],
                            ['@sr', act, 224, 0],
                            ['call-void', "rt_acr_mlane_free_chain", ['@l', fp, 0], c],
                            ['@s', fp, 0, 0]
                        ],
                        ['@sr', act, 224, ['-', ['@l', act, 224], 1]]
                    ],
                    [ret, w, 1]
                ]
            ]
        ]
    ].

%% Emit the template-delta codec of stack-detached parked images: actors parked at one code point share almost every
%% TC and stack word, so a block keeps only the words that differ from a per-worker template of the same shape.
% local
xa_acr_rt_sched_dimg() ->
    (xa_acr_links_stpl_alloc() ++ [[routine, "rt_acr_stpl_fill", [[true, i64], [p, i64], [n, i64], [bit0, i64], [otop, i64], [act, i64]], '->', nil, [attrs, noguard], ['let', [[i, i64, 0]], [while, ['<', i, n], ['let*', [[idx, i64, ['+', bit0, i]], [wo, i64, ['+', true, [shl, [shr, idx, 6], 3]]], [bit, i64, [shl, 1, ['and', idx, 63]]], [v, i64, [loadx, i64, ['i64->ptr', p], i, 8, 0]], [dt, i64, ['-', v, otop]]], ['if', ['u<', ['+', dt, 1048576], 2097152], [progn, ['@s', wo, 32, ['or', ['@l', wo, 32], bit]], [storex, i64, ['i64->ptr', true], idx, 8, 176, dt]], ['if', ['u<', ['-', v, act], 256], [progn, ['@s', wo, 80, ['or', ['@l', wo, 80], bit]], [storex, i64, ['i64->ptr', true], idx, 8, 176, ['-', v, act]]], [progn, ['if', ['!=', v, 0], ['@s', wo, 128, ['or', ['@l', wo, 128], bit]]], [storex, i64, ['i64->ptr', true], idx, 8, 176, v]]]]], ['set!', i, ['+', i, 1]]]]]] ++ [[routine, "rt_acr_stpl_new", [[tc, i64], [srsp, i64], [used, i64], [otop, i64], [act, i64]], '->', [i64], [attrs, noguard], ['let*', [[nw, i64, ['+', 110, [shr, used, 3]]], [true, i64, [call, "rt_acr_stpl_alloc", ['+', 176, [shl, nw, 3]]]]], ['if', ['==', true, 0], [ret, 0]], ['@s', true, 0, used], ['@s', true, 8, nw], ['call-void', "rt_acr_stpl_fill", true, ['+', tc, 122880], 14, 0, otop, act], ['call-void', "rt_acr_stpl_fill", true, ['+', tc, 8], 63, 14, otop, act], ['call-void', "rt_acr_stpl_fill", true, ['+', tc, 63392], 4, 77, otop, act], ['call-void', "rt_acr_stpl_fill", true, ['+', tc, 65472], 8, 81, otop, act], ['call-void', "rt_acr_stpl_fill", true, ['+', tc, 69632], 21, 89, otop, act], ['call-void', "rt_acr_stpl_fill", true, srsp, [shr, used, 3], 110, otop, act], [ret, true]]]]).

%% Emit the per-worker template choice of a detaching image and the shared block-class hints.
% local
xa_acr_rt_sched_dimg_store() ->
    [
        [
            routine,
            "rt_acr_dimg_store",
            [[act, i64], [tc, i64], [blk, i64], [off, i64], [srsp, i64], [used, i64], [otop, i64], [lim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['@s', blk, 8, 0],
            [
                'let*',
                [
                    [nw, i64, ['+', 110, [shr, used, 3]]],
                    [nbw, i64, [shr, ['+', nw, 63], 6]],
                    [bm, i64, ['+', blk, off]],
                    [mw, i64, ['@l', ['+', ['tc-load', base], 122896], 0]],
                    [slots, i64, ['if', ['!=', mw, 0], ['+', ['@l', mw, 48], 127616], 0]]
                ],
                ['if', ['or', ['==', slots, 0], ['>', nw, 384], ['u>', ['+', bm, [shl, nbw, 3]], lim]], [ret, 0]],
                [
                    'let',
                    [[q, i64, [call, "rt_acr_dimg_scan", slots, tc, srsp, used, bm, nbw, lim, otop, act, 1]]],
                    [
                        'if',
                        ['and', ['!=', q, 0], ['==', [shr, ['@l', blk, 56], 40], 0]],
                        [
                            'call-void',
                            "rt_acr_dimg_learn",
                            ['and', ['@l', blk, 56], 1099511627775],
                            [shr, ['+', ['-', q, blk], 31], 6]
                        ]
                    ],
                    [
                        'if',
                        ['==', q, 0],
                        [
                            'let',
                            [[nt, i64, [call, "rt_acr_stpl_new", tc, srsp, used, otop, act]]],
                            [
                                'if',
                                ['!=', nt, 0],
                                [
                                    'let',
                                    [[k, i64, [call, "rt_acr_dimg_free_slot", slots]]],
                                    ['@s', ['+', slots, [shl, k, 3]], 0, nt],
                                    ['@s', ['+', slots, [shl, k, 3]], 112, 0],
                                    ['@s', slots, 72, k],
                                    ['set!', q, [call, "rt_acr_dimg_try", nt, tc, srsp, used, bm, nbw, lim, otop, act]]
                                ],
                                ['set!', q, [call, "rt_acr_dimg_scan", slots, tc, srsp, used, bm, nbw, lim, otop, act, 0]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', q, 0],
                        [
                            progn,
                            ['@s', blk, 8, ['@l', ['+', slots, [shl, ['@l', slots, 72], 3]], 0]],
                            ['if', ['!=', ['@gl', "acr_wake_stats"], 1], ['call-void', "rt_acr_wake_stat_k", 4]]
                        ]
                    ],
                    [ret, q]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dimg_scan",
            [
                [slots, i64],
                [tc, i64],
                [srsp, i64],
                [used, i64],
                [bm, i64],
                [nbw, i64],
                [lim, i64],
                [otop, i64],
                [act, i64],
                [strict, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[mru, i64, ['and', ['@l', slots, 72], 7]], [q0, i64, ['+', bm, [shl, nbw, 3]]], [s, i64, 0]],
                [
                    while,
                    ['<', s, 8],
                    [
                        'let*',
                        [
                            [k, i64, ['and', ['+', mru, s], 7]],
                            [sp, i64, ['+', slots, [shl, k, 3]]],
                            [true, i64, ['@l', sp, 0]]
                        ],
                        [
                            'if',
                            ['and', ['!=', true, 0], ['==', ['@l', true, 0], used]],
                            [
                                'let*',
                                [
                                    [base, i64, ['@l', sp, 112]],
                                    [nw8, i64, [shr, ['+', 110, [shr, used, 3]], 3]],
                                    [
                                        allow,
                                        i64,
                                        [
                                            'if',
                                            ['and', ['!=', base, 0], ['>', ['+', base, 15], nw8]],
                                            ['+', base, 15],
                                            [shl, nw8, ['if', ['==', base, 0], 1, 0]]
                                        ]
                                    ],
                                    [cap, i64, ['+', q0, [shl, allow, 3]]],
                                    [
                                        q,
                                        i64,
                                        [
                                            call,
                                            "rt_acr_dimg_try",
                                            true,
                                            tc,
                                            srsp,
                                            used,
                                            bm,
                                            nbw,
                                            ['if', ['or', ['==', strict, 0], ['u<', lim, cap]], lim, cap],
                                            otop,
                                            act
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', q, 0],
                                    [
                                        progn,
                                        ['if', ['==', base, 0], ['@s', sp, 112, ['+', 1, [shr, ['-', q, q0], 3]]]],
                                        ['@s', slots, 72, k],
                                        [ret, q]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', s, ['+', s, 1]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_dimg_hint",
            [[key, i64], [cls, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [
                        ep,
                        i64,
                        ['+', ['sym-addr', "acr_dimg_hints"], [shl, [shr, ['*', key, -7046029254386353131], 58], 3]]
                    ],
                    [e, i64, ['@la', ep, 0]],
                    [hc, i64, ['-', ['and', e, 255], 1]]
                ],
                ['if', ['and', ['==', [shr, e, 8], key], ['>=', hc, 0], ['<', hc, cls]], [ret, hc]],
                [ret, cls]
            ]
        ],
        [
            routine,
            "rt_acr_dimg_learn",
            [[key, i64], [cls, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [
                        ep,
                        i64,
                        ['+', ['sym-addr', "acr_dimg_hints"], [shl, [shr, ['*', key, -7046029254386353131], 58], 3]]
                    ],
                    [e, i64, ['@la', ep, 0]],
                    [old, i64, ['-', ['and', e, 255], 1]],
                    [nc, i64, ['if', ['and', ['==', [shr, e, 8], key], ['>=', cls, 0], ['>', old, cls]], old, cls]]
                ],
                [
                    'if',
                    ['!=', e, ['or', [shl, key, 8], ['+', nc, 1]]],
                    ['@sr', ep, 0, ['or', [shl, key, 8], ['+', nc, 1]]]
                ]
            ]
        ]
    ].

%% Emit template slot replacement and the restore and word lookup of a delta-coded parked image.
% local
xa_acr_rt_sched_dimg_restore() ->
    [
        [
            routine,
            "rt_acr_dimg_free_slot",
            [[slots, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, 0]],
                [
                    while,
                    ['<', s, 8],
                    ['if', ['==', ['@l', ['+', slots, [shl, s, 3]], 0], 0], [ret, s]],
                    ['set!', s, ['+', s, 1]]
                ],
                ['let', [[c, i64, ['@l', slots, 64]]], ['@s', slots, 64, ['+', c, 1]], [ret, ['and', c, 7]]]
            ]
        ],
        [
            routine,
            "rt_acr_dimg_restore",
            [[act, i64], [blk, i64], [tc, i64], [top, i64], [fresh, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [true, i64, ['@l', blk, 8]],
                    [used, i64, ['@l', blk, 32]],
                    [otop, i64, ['@l', blk, 40]],
                    [bm, i64, ['+', blk, ['@l', blk, 48]]],
                    [nbw, i64, [shr, ['+', ['+', 110, [shr, used, 3]], 63], 6]],
                    [ctx, i64, ['ptr->i64', [alloca, 40]]]
                ],
                ['@s', ctx, 0, bm],
                ['@s', ctx, 8, 0],
                ['@s', ctx, 16, true],
                ['@s', ctx, 24, otop],
                ['@s', ctx, 32, act],
                [
                    'let*',
                    [
                        [
                            q0,
                            i64,
                            [call, "rt_acr_dimg_unpack", ['+', tc, 122880], 14, 0, ['+', bm, [shl, nbw, 3]], ctx, fresh]
                        ],
                        [q1, i64, [call, "rt_acr_dimg_unpack", ['+', tc, 8], 63, 14, q0, ctx, fresh]],
                        [q2, i64, [call, "rt_acr_dimg_unpack", ['+', tc, 63392], 4, 77, q1, ctx, fresh]],
                        [q3, i64, [call, "rt_acr_dimg_unpack", ['+', tc, 65472], 8, 81, q2, ctx, fresh]],
                        [q4, i64, [call, "rt_acr_dimg_unpack", ['+', tc, 69632], 21, 89, q3, ctx, fresh]]
                    ],
                    [call, "rt_acr_dimg_unpack", ['-', top, used], [shr, used, 3], 110, q4, ctx, 0],
                    ['@s', tc, 0, tc],
                    ['if', ['!=', ['@gl', "acr_wake_stats"], 1], ['call-void', "rt_acr_wake_stat_k", 5]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dimg_word",
            [[act, i64], [blk, i64], [idx, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[true, i64, ['@l', blk, 8]], [bm, i64, ['+', blk, ['@l', blk, 48]]]],
                ['if', ['==', true, 0], [ret, [call, "rt_acr_snap_word", bm, idx]]],
                [
                    'let',
                    [[q, i64, ['+', bm, [shl, [shr, ['+', ['@l', true, 8], 63], 6], 3]]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, idx],
                        [
                            'if',
                            ['!=', ['and', ['@l', ['+', bm, [shl, [shr, i, 6], 3]], 0], [shl, 1, ['and', i, 63]]], 0],
                            ['set!', q, ['+', q, 8]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'let*',
                        [
                            [wo, i64, [shl, [shr, idx, 6], 3]],
                            [bit, i64, [shl, 1, ['and', idx, 63]]],
                            [tv, i64, [loadx, i64, ['i64->ptr', true], idx, 8, 176]]
                        ],
                        ['if', ['!=', ['and', ['@l', ['+', bm, wo], 0], bit], 0], [ret, ['@l', q, 0]]],
                        ['if', ['!=', ['and', ['@l', ['+', true, wo], 32], bit], 0], [ret, ['+', tv, ['@l', blk, 40]]]],
                        ['if', ['!=', ['and', ['@l', ['+', true, wo], 80], bit], 0], [ret, ['+', tv, act]]],
                        [ret, tv]
                    ]
                ]
            ]
        ]
    ].

%% Emit the opt-in ALIEN_ACR_WAKE_STATS wake-restore counters: a one-shot env probe and a counter bump that reports
%% each counter's first event on stderr, so tests can prove which restore path ran; all counting runs only when on.
% local
xa_acr_rt_sched_wake_stats() ->
    [
        [
            routine,
            "rt_acr_wake_stats_probe",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [
                        st,
                        i64,
                        ['+', 1, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_wake_stats"]], 21, 0, 0, 1]]
                    ]
                ],
                ['@gsr', "acr_wake_stats", st],
                [ret, st]
            ]
        ],
        [
            routine,
            "rt_acr_wake_stat",
            [[k, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[old, i64, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_wake_stats"]], ['+', 8, [shl, k, 3]], 1]]],
                [
                    'if',
                    ['==', old, 0],
                    ['sys-void', write, 2, ['+', ['val->i64', [data, "acr_d_wake_stat_names"]], ['*', k, 26]], 26]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_wake_stat_k",
            [[k, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[st, i64, ['@gl', "acr_wake_stats"]]],
                ['if', ['==', st, 0], ['set!', st, [call, "rt_acr_wake_stats_probe"]]],
                ['if', ['==', st, 2], ['call-void', "rt_acr_wake_stat", k]]
            ]
        ],
        [
            routine,
            "rt_acr_wake_stat_fb",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[st, i64, ['@gl', "acr_wake_stats"]]],
                ['if', ['==', st, 0], ['set!', st, [call, "rt_acr_wake_stats_probe"]]],
                ['if', ['==', st, 2], ['call-void', "rt_acr_wake_stat", 3]]
            ]
        ],
        [
            routine,
            "rt_acr_wake_stat_ok",
            [[tc, i64], [srsp, i64], [hb, i64], [hlen, i64], [pairs, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[st, i64, ['@gl', "acr_wake_stats"]]],
                ['if', ['==', st, 0], ['set!', st, [call, "rt_acr_wake_stats_probe"]]],
                [
                    'if',
                    ['==', st, 2],
                    [
                        'let*',
                        [
                            [x64, i64, ['if', ['==', ['arch-id'], 0], 1, 0]],
                            [rs, i64, ['+', srsp, ['if', ['!=', x64, 0], 0, 16]]],
                            [rr, i64, [call, "rt_acr_count_range", rs, ['+', rs, ['if', ['!=', x64, 0], 16, 32]], hb, hlen]]
                        ],
                        [
                            'if',
                            ['!=', x64, 0],
                            ['set!', rr, ['+', rr, [call, "rt_acr_count_range", ['+', srsp, 32], ['+', srsp, 40], hb, hlen]]]
                        ],
                        ['set!', rr, ['+', rr, [call, "rt_acr_count_range", ['+', tc, 232], ['+', tc, 264], hb, hlen]]],
                        ['set!', rr, ['+', rr, [call, "rt_acr_count_range", ['+', tc, 65480], ['+', tc, 65488], hb, hlen]]],
                        ['set!', rr, ['+', rr, [call, "rt_acr_count_range", ['+', tc, 69744], ['+', tc, 69800], hb, hlen]]],
                        ['call-void', "rt_acr_wake_stat", 0],
                        ['if', ['!=', pairs, 0], ['call-void', "rt_acr_wake_stat", 1]],
                        ['if', ['!=', rr, 0], ['call-void', "rt_acr_wake_stat", 2]]
                    ]
                ]
            ]
        ]
    ].

%% Poll local and peer shards before stealing work; closed actor-only images have no shard deadlines.
% local
xa_acr_rt_sched_worker_poll() ->
    [
        impl,
        ['acr-no-reactor', [progn]],
        [
            portable,
            ['@s', pdl_i, 0, 0],
            [
                'let',
                [[skip_ep, i64, ['@l', ['+', tc, 128080], 0]]],
                ['if', ['!=', skip_ep, 0], ['@s', ['+', tc, 128080], 0, 0]],
                [
                    'if',
                    ['and', ['==', act, 0], ['==', sim, 0], ['==', skip_ep, 0]],
                    [
                        progn,
                        [
                            'if',
                            ['!=', [call, "rt_acr_reactor_shard_has_waiters", w], 0],
                            [
                                progn,
                                ['@s', oa_i, 0, 0],
                                ['call-void', "rt_acr_reactor_poll_shard", w, 0, 0, 1, oa_i],
                                ['set!', act, ['@l', oa_i, 0]]
                            ],
                            [
                                progn,
                                ['@s', oa_i, 0, 0],
                                ['call-void', "rt_acr_reactor_steal_poll_peers", w, 1, oa_i, pdl_i],
                                ['set!', act, ['@l', oa_i, 0]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the 4x64-bit cache-line-separated sleeping-worker bitset (256 workers max) into static .data.
xa_acr_rt_data_sleep_ir(Acc) ->
    xa_asm(
        Acc,
        label("acr_sleep_bits"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0)
    ).

%% Emit the 4x64-bit sleeping-worker bitset update and O(1)/O(4) ctz peer-wake scanner.
% local
xa_acr_rt_sched_sleep_bits() ->
    [
        [
            routine,
            "rt_acr_sleep_bit",
            [[wid, i64], [on, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['u>=', wid, 256], [ret]],
            [
                'let',
                [
                    [p, ptr, ['i64->ptr', ['+', ['sym-addr', "acr_sleep_bits"], [shl, [shr, wid, 6], 6]]]],
                    [bit, i64, [shl, 1, ['and', wid, 63]]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [
                            [old, i64, ['load-acq', i64, p, 0]],
                            [nxt, i64, ['if', ['!=', on, 0], ['or', old, bit], ['and', old, ['xor', bit, -1]]]]
                        ],
                        ['if', ['==', nxt, old], [ret]],
                        ['let-mv', [['_s', i64], [ok, b1]], [cas, i64, p, 0, old, nxt], ['if', ok, [ret]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_signal_sleeping_peer",
            [[skip_w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[nw, i64, ['@gla', "acr_nworkers"]]],
                ['if', ['<=', nw, 1], [ret]],
                [
                    'let',
                    [[warr, i64, ['@gla', "acr_workers_ptr"]]],
                    ['if', ['==', warr, 0], [ret]],
                    [fence],
                    [
                        'let*',
                        [
                            [base_id, i64, ['@l', skip_w, 72]],
                            [nwords, i64, ['+', [shr, ['-', nw, 1], 6], 1]],
                            [bits_base, i64, ['sym-addr', "acr_sleep_bits"]],
                            [start_w, i64, [shr, base_id, 6]],
                            [rot0, i64, ['and', ['+', base_id, 1], 63]],
                            [wi, i64, 0]
                        ],
                        [
                            while,
                            ['<', wi, nwords],
                            [
                                'let*',
                                [
                                    [widx, i64, ['+', start_w, wi]],
                                    [widx2, i64, ['if', ['>=', widx, nwords], ['-', widx, nwords], widx]],
                                    [m0, i64, ['@la', ['+', bits_base, [shl, widx2, 6]], 0]],
                                    [
                                        m,
                                        i64,
                                        ['if', ['==', widx2, start_w], ['and', m0, ['xor', [shl, 1, ['and', base_id, 63]], -1]], m0]
                                    ],
                                    [rot, i64, ['if', ['==', widx2, start_w], rot0, 0]],
                                    [rm, i64, ['if', ['==', rot, 0], m, ['or', [shr, m, rot], [shl, m, ['-', 64, rot]]]]]
                                ],
                                [
                                    while,
                                    ['!=', rm, 0],
                                    [
                                        'let*',
                                        [[b, i64, ['and', ['+', [ctz, rm], rot], 63]], [pid, i64, ['+', [shl, widx2, 6], b]]],
                                        ['set!', rm, ['and', rm, ['-', rm, 1]]],
                                        [
                                            'if',
                                            ['<', pid, nw],
                                            [
                                                'let*',
                                                [[peer, i64, ['+', warr, ['*', pid, 192]]], [wk, i64, [call, "rt_acr_claim_worker_wake_ex", peer]]],
                                                ['if', ['!=', wk, 0], [progn, ['call-void', "rt_acr_signal_worker", peer, wk], [ret]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', wi, ['+', wi, 1]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Return Alien-S v2 routines for message delivery, off-stack reaping, worker scheduling loop,
%% lazy scheduler startup, green-actor entry/catch, and preemption slow path.
xa_acr_rt_sched_routines() ->
    xa_acr_rt_core_expand((xa_acr_rt_sched_sleep_bits() ++ xa_acr_rt_sched_init_tc() ++ xa_acr_rt_sched_delivery() ++ xa_acr_rt_sched_handoff() ++ xa_acr_rt_sched_reap() ++ xa_acr_rt_sched_slot_oom() ++ xa_acr_rt_sched_worker_loop() ++ xa_acr_rt_sched_io_and_sim() ++ xa_acr_rt_sched_io_wake() ++ xa_acr_rt_sched_platform_probes() ++ xa_acr_rt_sched_vdso_elf() ++ xa_acr_rt_sched_vdso_clock() ++ xa_acr_rt_sched_startup() ++ xa_acr_rt_sched_actor_catch() ++ xa_acr_rt_sched_actor_start() ++ xa_acr_rt_sched_actor_exit() ++ xa_acr_rt_sched_park_direct() ++ xa_acr_rt_sched_dimg() ++ xa_acr_links_dimg_pack() ++ xa_acr_links_dimg_unpack() ++ xa_acr_rt_sched_dimg_store() ++ xa_acr_rt_sched_dimg_restore() ++ xa_acr_links_mlane() ++ xa_acr_rt_sched_mlane_drain() ++ xa_acr_rt_sched_wake_stats())).

