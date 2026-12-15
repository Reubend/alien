% [Alien pure view (erlang) | 53 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_rt_data_ir/0, xa_acr_rt_data_labels/0, xa_acr_rt_reloc_targets/0, xa_acr_x64_poll_ir/0, xa_acr_rt_asm_ir/0, xa_acr_rt_asm_ir_r15/0, xa_acr_rt_asm_roots/0, xa_acr_rt_stock_asm_refs/0, xa_acr_rt_old_pool_maint/0, xa_acr_rt_old_pool_drain/0, xa_acr_rt_forms/0, xa_acr_rt_expected_sigs/0, xa_acr_rt_bclo_fn_lbls/1]).

%% Flatten a list of Alien-S v2 form groups preserving declaration order.
% local
xa_acr_rt_concat(Groups) ->
    lists:reverse(xa_air_rt_w2p_concat_rev(Groups, nil)).

%% Emit scheduler configuration, allocator state, and the pooled TC globals.
% local
xa_acr_rt_data_config_ir(Acc) ->
    xa_asm(
        Acc,
        align8(),
        label("acr_inited"),
        quad_data(0),
        label("acr_sched_lock"),
        quad_data(0),
        label("acr_nworkers"),
        quad_data(0),
        label("acr_slice_budget"),
        quad_data(2000),
        label("acr_stack_bytes"),
        quad_data(262144),
        label("acr_max_frame"),
        quad_data(0),
        label("acr_guard_bytes"),
        quad_data(36864),
        label("acr_max_live"),
        quad_data(100000),
        label("acr_max_mbox"),
        quad_data(1000000),
        label("acr_workers_ptr"),
        quad_data(0),
        label("acr_tbl_lock"),
        quad_data(0),
        label("acr_tbl_ptr"),
        quad_data(0),
        label("acr_desc_lock"),
        quad_data(0),
        label("acr_desc_ptr"),
        quad_data(0),
        label("acr_desc_end"),
        quad_data(0),
        label("acr_desc_free"),
        quad_data(0),
        label("acr_rr_seed"),
        quad_data(0),
        label("acr_lib_thr_lock"),
        quad_data(0),
        label("acr_lib_thr_tab"),
        quad_data(0),
        label("acr_lib_thr_n"),
        quad_data(0),
        label("acr_lib_map_tab"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_main_lock"),
        quad_data(0),
        label("acr_main_act"),
        quad_data(0),
        label("acr_use_fsgsbase"),
        quad_data(0),
        label("acr_tc_pgsz"),
        quad_data(0),
        label("acr_pool_cap"),
        quad_data(64),
        label("acr_steal_enabled"),
        quad_data(1),
        label("acr_slab_enabled"),
        quad_data(1),
        label("acr_nursery_bytes"),
        quad_data(16384),
        label("acr_nursery_max"),
        quad_data(0),
        label("acr_slab_free"),
        quad_data(0),
        label("acr_slab_lock"),
        quad_data(0),
        label("acr_slab_cur"),
        quad_data(0),
        label("acr_slab_end"),
        quad_data(0),
        label("acr_sarg_lock"),
        quad_data(0),
        label("acr_sarg_free"),
        quad_data(0),
        label("acr_sarg_ptr"),
        quad_data(0),
        label("acr_sarg_end"),
        quad_data(0),
        label("acr_desc_batches"),
        quad_data(0),
        label("acr_sarg_batches"),
        quad_data(0),
        label("acr_slab_batches"),
        quad_data(0),
        label("acr_tcp_lock"),
        quad_data(0),
        label("acr_tcp_free"),
        quad_data(0),
        label("acr_tcp_cur"),
        quad_data(0),
        label("acr_tcp_batches"),
        quad_data(0),
        label("acr_tc_cache"),
        quad_data(1024),
        label("acr_tc_eff_cap"),
        quad_data(1024),
        label("acr_glane_any"),
        quad_data(0)
    ).

%% Emit the remaining shared state and counters in their original cache-line layout.
% local
xa_acr_rt_data_shared_ir(Acc) ->
    xa_asm(
        Acc,
        label("acr_cblk_lock"),
        quad_data(0),
        label("acr_cblk_ptr"),
        quad_data(0),
        label("acr_cblk_end"),
        quad_data(0),
        label("acr_cblk_free"),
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
        quad_data(0),
        label("acr_cblk_batches"),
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
        quad_data(0),
        label("acr_msg_lock"),
        quad_data(0),
        label("acr_msg_head"),
        quad_data(0),
        label("acr_msg_cnt"),
        quad_data(0),
        label("acr_msg_cap"),
        quad_data(0),
        label("acr_msg_batches"),
        quad_data(0),
        label("acr_msg_gact"),
        quad_data(0),
        label("acr_msg_trim_act"),
        quad_data(0),
        label("acr_msg_trim_ns"),
        quad_data(0),
        label("acr_sim_seed"),
        quad_data(0),
        label("acr_sim_rng"),
        quad_data(0),
        label("acr_sim_started"),
        quad_data(0),
        label("acr_sim_tc_oom"),
        quad_data(0),
        label("acr_rmon_lock"),
        quad_data(0),
        label("acr_rmon_head"),
        quad_data(0),
        label("acr_rmon_next_ref"),
        quad_data(1),
        label("acr_next_ref"),
        quad_data(1),
        label("acr_rmon_fl_lock"),
        quad_data(0),
        label("acr_rmon_fl_head"),
        quad_data(0),
        label("acr_rwatch_lock"),
        quad_data(0),
        label("acr_rwatch_head"),
        quad_data(0),
        label("acr_rwatch_cnt"),
        quad_data(0),
        label("acr_rwatch_fl_lock"),
        quad_data(0),
        label("acr_rwatch_fl_head"),
        quad_data(0),
        label("acr_conn_fl_lock"),
        quad_data(0),
        label("acr_conn_fl_head"),
        quad_data(0),
        label("acr_sym_ok"),
        quad_data(0),
        label("acr_sym_down"),
        quad_data(0),
        label("acr_sym_normal"),
        quad_data(0),
        label("acr_sym_error"),
        quad_data(0),
        label("acr_mv_pin_budget"),
        quad_data(4096),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_tc_attached"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_live_actors"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_slab_cold_pages"),
        quad_data(0),
        label("acr_slab_warm_count"),
        quad_data(0),
        label("acr_reactor_wshards"),
        quad_data(0),
        label("acr_reactor_nwshards"),
        quad_data(0),
        label("acr_idle_sleepers"),
        quad_data(0),
        label("acr_idle_nappers"),
        quad_data(0),
        label("acr_idle_spinner"),
        quad_data(0),
        label("acr_lib_stopping"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_cap_lock"),
        quad_data(0),
        label("acr_cap_free"),
        quad_data(0),
        label("acr_cap_cnt"),
        quad_data(0),
        label("acr_old_pool_lock"),
        quad_data(0),
        label("acr_old_pool_free"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_old_pool_cnt"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_old_pool_cap"),
        quad_data(0),
        label("acr_old_pool_bytes"),
        quad_data(0),
        label("acr_old_pool_hits"),
        quad_data(0),
        label("acr_old_pool_misses"),
        quad_data(0),
        label("acr_old_pool_dnz"),
        quad_data(0),
        label("acr_old_bkt_act"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_old_bkt_seen"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_old_bkt_ns"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_grown"),
        quad_data(0),
        label("acr_nur_budget"),
        quad_data(0),
        label("acr_wake_stats"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_vdso_clock_fn"),
        quad_data(0),
        label("acr_vdso_clock_clo"),
        quad_data(8224),
        quad_data(0),
        quad_data(2),
        quad_data(0)
    ).

%% Emit the Wave 12D parked-image template arena and class hints and native main's fan-in lane state.
% local
xa_acr_rt_data_w12d_ir(Acc) ->
    xa_asm(
        Acc,
        label("acr_stpl_lock"),
        quad_data(0),
        label("acr_stpl_ptr"),
        quad_data(0),
        label("acr_stpl_end"),
        quad_data(0),
        label("acr_stpl_bytes"),
        quad_data(0),
        label("acr_dimg_hints"),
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
        label("acr_mlane_head"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_mlane_free"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_mlane_ovf"),
        quad_data(0),
        label("acr_mlane_pfirst"),
        quad_data(0),
        label("acr_mlane_pcur"),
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

%% Emit forward x86-64 .data IR, ending with the apply-list and actor builtin closures.
xa_acr_rt_data_ir() ->
    lists:reverse(begin
    _Th1 = nil,
    _Th2 = xa_acr_rt_data_config_ir(_Th1),
    _Th3 = xa_acr_rt_data_shared_ir(_Th2),
    _Th4 = xa_acr_rt_data_w12d_ir(_Th3),
    _Th5 = xa_acr_links_data_ir(_Th4),
    _Th6 = xa_acr_rt_data_sleep_ir(_Th5),
    _Th7 = xa_rt_data_bclo("acr_apply_list_clo", "rt_acr_apply_list_entry", 0, _Th6),
    _Th8 = xa_rt_data_bclo("rt_acr_clo_self", "rt_acr_self", 0, _Th7),
    _Th9 = xa_rt_data_bclo("rt_acr_clo_spawn", "rt_acr_spawn", 2, _Th8),
    _Th10 = xa_rt_data_bclo("rt_acr_clo_send", "rt_acr_send", 2, _Th9),
    _Th11 = xa_rt_data_bclo("rt_acr_clo_recv", "rt_acr_recv", 0, _Th10),
    _Th12 = xa_rt_data_bclo("rt_acr_clo_recv_timeout", "rt_acr_recv_timeout", 1, _Th11),
    _Th13 = xa_rt_data_bclo("rt_acr_clo_recv_mbox_raw", "rt_acr_recv_mbox_raw", 1, _Th12),
    xa_rt_data_bclo("rt_acr_clo_monitor", "rt_acr_monitor", 1, _Th13)
end).

%% Return the exact list of static .data labels defined by xa-acr-rt-data-ir.
xa_acr_rt_data_labels() ->
    xa_append_fast(
        xa_acr_links_data_labels(),
        [
            "acr_inited",
            "acr_sched_lock",
            "acr_nworkers",
            "acr_slice_budget",
            "acr_stack_bytes",
            "acr_max_frame",
            "acr_guard_bytes",
            "acr_max_live",
            "acr_max_mbox",
            "acr_workers_ptr",
            "acr_tbl_lock",
            "acr_tbl_ptr",
            "acr_desc_lock",
            "acr_desc_ptr",
            "acr_desc_end",
            "acr_desc_free",
            "acr_live_actors",
            "acr_rr_seed",
            "acr_main_lock",
            "acr_main_act",
            "acr_lib_thr_lock",
            "acr_lib_thr_tab",
            "acr_lib_thr_n",
            "acr_lib_map_tab",
            "acr_lib_stopping",
            "acr_use_fsgsbase",
            "acr_tc_pgsz",
            "acr_pool_cap",
            "acr_steal_enabled",
            "acr_slab_enabled",
            "acr_nursery_bytes",
            "acr_nursery_max",
            "acr_slab_free",
            "acr_slab_lock",
            "acr_slab_cur",
            "acr_slab_end",
            "acr_slab_cold_pages",
            "acr_slab_warm_count",
            "acr_reactor_wshards",
            "acr_reactor_nwshards",
            "acr_sarg_lock",
            "acr_sarg_free",
            "acr_sarg_ptr",
            "acr_sarg_end",
            "acr_desc_batches",
            "acr_sarg_batches",
            "acr_slab_batches",
            "acr_tcp_lock",
            "acr_tcp_free",
            "acr_tcp_cur",
            "acr_tcp_batches",
            "acr_tc_attached",
            "acr_tc_cache",
            "acr_tc_eff_cap",
            "acr_glane_any",
            "acr_cblk_lock",
            "acr_cblk_ptr",
            "acr_cblk_end",
            "acr_cblk_free",
            "acr_cblk_batches",
            "acr_msg_lock",
            "acr_msg_head",
            "acr_msg_cnt",
            "acr_msg_cap",
            "acr_msg_batches",
            "acr_msg_gact",
            "acr_msg_trim_act",
            "acr_msg_trim_ns",
            "acr_sim_seed",
            "acr_sim_rng",
            "acr_sim_started",
            "acr_sim_tc_oom",
            "acr_idle_sleepers",
            "acr_idle_nappers",
            "acr_sleep_bits",
            "acr_idle_spinner",
            "acr_rmon_lock",
            "acr_rmon_head",
            "acr_rmon_next_ref",
            "acr_next_ref",
            "acr_rmon_fl_lock",
            "acr_rmon_fl_head",
            "acr_rwatch_lock",
            "acr_rwatch_head",
            "acr_rwatch_cnt",
            "acr_rwatch_fl_lock",
            "acr_rwatch_fl_head",
            "acr_conn_fl_lock",
            "acr_conn_fl_head",
            "acr_sym_ok",
            "acr_sym_down",
            "acr_sym_normal",
            "acr_sym_error",
            "acr_mv_pin_budget",
            "acr_cap_lock",
            "acr_cap_free",
            "acr_cap_cnt",
            "acr_old_pool_lock",
            "acr_old_pool_free",
            "acr_old_pool_cnt",
            "acr_old_pool_cap",
            "acr_old_pool_bytes",
            "acr_old_pool_hits",
            "acr_old_pool_misses",
            "acr_old_pool_dnz",
            "acr_old_bkt_act",
            "acr_old_bkt_seen",
            "acr_old_bkt_ns",
            "acr_nur_grown",
            "acr_nur_budget",
            "acr_wake_stats",
            "acr_vdso_clock_fn",
            "acr_vdso_clock_clo",
            "acr_stpl_lock",
            "acr_stpl_ptr",
            "acr_stpl_end",
            "acr_stpl_bytes",
            "acr_dimg_hints",
            "acr_mlane_head",
            "acr_mlane_free",
            "acr_mlane_ovf",
            "acr_mlane_pfirst",
            "acr_mlane_pcur",
            "acr_apply_list_clo",
            "rt_acr_clo_self",
            "rt_acr_clo_spawn",
            "rt_acr_clo_send",
            "rt_acr_clo_recv",
            "rt_acr_clo_recv_timeout",
            "rt_acr_clo_recv_mbox_raw",
            "rt_acr_clo_monitor"
        ]
    ).

%% Return the exact quad-label relocation targets referenced by xa-acr-rt-data-ir.
xa_acr_rt_reloc_targets() ->
    [
        "rt_acr_self",
        "rt_acr_spawn",
        "rt_acr_send",
        "rt_acr_recv",
        "rt_acr_recv_timeout",
        "rt_acr_recv_mbox_raw",
        "rt_acr_monitor",
        "rt_acr_apply_list_entry"
    ].

%% Subtract one reduction directly in GS-relative memory without clobbering a register.
% local
xa_acr_x64_decrement_reds(Acc) ->
    xa_op1(
        "ascii",
        bytes_concat([bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(1)]),
        Acc
    ).

%% Emit the three-instruction poll, preserving the signed <= 0 slow-path check.
xa_acr_x64_poll_ir() ->
    lists:reverse(xa_asm(
    nil,
    label("rt_acr_poll"),
    fun xa_acr_x64_decrement_reds/1,
    jcc("le", "rt_acr_poll_slow"),
    ret()
)).

%% Subtract one reduction from the r15-pinned TC (tc-r15 x86-64 Android) without touching %gs or a register.
% local
xa_acr_x64_decrement_reds_r15(Acc) ->
    xa_op1(
        "ascii",
        bytes_concat([bytes_byte(73), bytes_byte(131), bytes_byte(175), bytes_u32(122880), bytes_byte(1)]),
        Acc
    ).

%% Emit the tc-r15 poll fast path (x86-64 Android), with the same signed <= 0 slow-path check.
% local
xa_acr_x64_poll_ir_r15() ->
    lists:reverse(xa_asm(
    nil,
    label("rt_acr_poll"),
    fun xa_acr_x64_decrement_reds_r15/1,
    jcc("le", "rt_acr_poll_slow"),
    ret()
)).

%% Drop a lookup/owner reference; only the last reference takes the freelist lock.
% local
xa_acr_x64_desc_release_ir() ->
    lists:reverse(xa_asm(
    nil,
    label("rt_acr_desc_release"),
    mov_ri(0, -1),
    lock_xadd_mr(7, 208, 0),
    cmp_ri(0, 1),
    jcc("e", "rt_acr_desc_recycle"),
    ret()
)).

%% Raw Linux mremap (x86-64 syscall 25; the SysV 4th argument moves from rcx to r10) for the page-table moves of
%% linear packed-vector sends (rt_acr_mv_detach / rt_acr_mv_adopt), and madvise (28) for their copy fallback.
% local
xa_acr_x64_mremap_ir() ->
    lists:reverse(xa_asm(
    nil,
    label("rt_acr_sys_mremap"),
    mov_rr(10, 1),
    mov_ri(0, 25),
    syscall(),
    ret(),
    label("rt_acr_madvise"),
    mov_ri(0, 28),
    syscall(),
    ret()
)).

%% Prepend n zero qwords at [rdi+off..] using 16-byte SSE2 movdqu-mx stores of xmm0 (and rax for an odd tail).
% local
xa_acr_x64_zero_qwords(Off, N, Acc) ->
    case (N >= 2) of
        true -> xa_acr_x64_zero_qwords(al_wrap((Off + 16)), al_wrap((N - 2)), xa_op3("movdqu-mx", 7, Off, 0, Acc));
        false -> case (N =:= 1) of
            true -> xa_op3("mov-mr", 7, Off, 0, Acc);
            false -> Acc
        end
    end.

%% Clear a retired descriptor (32 qwords) or the five control/root regions of an off-stack TC (as xa-acr-a64-clear-ir
%% does) with straight-line 16-byte SSE2 stores of a zeroed xmm0 (and one trailing 8-byte rax store for TC+69792).
% local
xa_acr_x64_clear_ir() ->
    lists:reverse(xa_asm(
    nil,
    label("rt_acr_clear_desc"),
    pxor_xx(0, 0),
    xa_acr_x64_zero_qwords(0, 32),
    ret(),
    label("rt_acr_clear_tc"),
    pxor_xx(0, 0),
    xor_rr(0, 0),
    xa_acr_x64_zero_qwords(0, 64),
    xa_acr_x64_zero_qwords(63392, 4),
    xa_acr_x64_zero_qwords(65472, 8),
    xa_acr_x64_zero_qwords(69632, 21),
    xa_acr_x64_zero_qwords(122880, 16),
    ret()
)).

%% Combine the context switch, scheduler fast paths, and the off-stack reset helper.
xa_acr_rt_asm_ir() ->
    xa_acr_rt_concat(
        [
            xa_acr_x64_switch_ir(),
            xa_acr_x64_trampoline_ir(),
            xa_acr_x64_init_frame_ir(),
            xa_acr_x64_poll_ir(),
            xa_acr_x64_desc_release_ir(),
            xa_acr_x64_clear_ir(),
            xa_acr_x64_mremap_ir()
        ]
    ).

%% Combine the tc-r15 (x86-64 Android) context switch and poll with the shared x86-64 ACR stubs: zero %gs access,
%% FSGSBASE or arch_prctl.
xa_acr_rt_asm_ir_r15() ->
    xa_acr_rt_concat(
        [
            xa_acr_x64_switch_ir_r15(),
            xa_acr_x64_trampoline_ir(),
            xa_acr_x64_init_frame_ir(),
            xa_acr_x64_poll_ir_r15(),
            xa_acr_x64_desc_release_ir(),
            xa_acr_x64_clear_ir(),
            xa_acr_x64_mremap_ir()
        ]
    ).

%% Declare handwritten ASM root signatures checked by xa-acr-check-asm-calls.
xa_acr_rt_asm_roots() ->
    [
        ["rt_acr_ctx_switch", ["i64", "i64", "i64"], nil],
        ["rt_acr_ctx_init_frame", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_poll", nil, nil],
        ["rt_acr_desc_release", ["i64"], nil],
        ["rt_acr_clear_tc", ["i64"], nil],
        ["rt_acr_clear_desc", ["i64"], nil],
        ["rt_acr_sys_mremap", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_madvise", ["i64", "i64", "i64"], ["i64"]]
    ].

%% Return any stock runtime routines referenced directly from handwritten ASM IR.
xa_acr_rt_stock_asm_refs() ->
    nil.

%% Return static AIR (data ...) forms for ACR env keys, symbols, and diagnostics.
% local
xa_acr_rt_data_forms() ->
    [[data, "acr_d_env_workers", "raw", "ALIEN_ACR_WORKERS="], [data, "acr_d_env_budget", "raw", "ALIEN_ACR_BUDGET="], [data, "acr_d_env_stack_kb", "raw", "ALIEN_ACR_STACK_KB="], [data, "acr_d_env_max_live", "raw", "ALIEN_ACR_MAX_LIVE="], [data, "acr_d_env_max_mbox", "raw", "ALIEN_ACR_MAX_MBOX="], [data, "acr_d_env_fsgsbase", "raw", "ALIEN_ACR_FSGSBASE="], [data, "acr_d_env_pool_cap", "raw", "ALIEN_ACR_POOL_CAP="], [data, "acr_d_env_work_steal", "raw", "ALIEN_ACR_WORK_STEAL="], [data, "acr_d_env_slab", "raw", "ALIEN_ACR_SLAB="], [data, "acr_d_env_guard_pages", "raw", "ALIEN_ACR_GUARD_PAGES="], [data, "acr_d_env_nursery_kb", "raw", "ALIEN_ACR_NURSERY_KB="], [data, "acr_d_env_nursery_max", "raw", "ALIEN_ACR_NURSERY_MAX="], [data, "acr_d_env_sim_seed", "raw", "ALIEN_ACR_SIM_SEED="], [data, "acr_d_env_sim_tc_oom", "raw", "ALIEN_ACR_SIM_TC_OOM="], [data, "acr_d_env_tc_cache", "raw", "ALIEN_ACR_TC_CACHE="], [data, "acr_d_env_msg_pool_cap", "raw", "ALIEN_ACR_MSG_POOL_CAP="], [data, "acr_d_env_old_pool_cap", "raw", "ALIEN_ACR_OLD_POOL_CAP="], [data, "acr_d_env_no_vdso", "raw", "ALIEN_ACR_NO_VDSO="], [data, "acr_d_env_wake_stats", "raw", "ALIEN_ACR_WAKE_STATS="], [data, "acr_d_wake_stat_names", "raw", ("ACR-WAKE-STAT direct_ok  \nACR-WAKE-STAT direct_pair\nACR-WAKE-STAT direct_root\nACR-WAKE-STAT fallback_gc\n" ++ "ACR-WAKE-STAT delta_img  \nACR-WAKE-STAT delta_wake \nACR-WAKE-STAT lane_push  \n")], [data, "acr_d_auxv_path", "raw", "/proc/self/auxv"], [data, "acr_d_vdso_sym_x64", "raw", "__vdso_clock_gettime"], [data, "acr_d_vdso_sym_a64", "raw", "__kernel_clock_gettime"], [data, "acr_d_down_normal", "raw", [5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 6, 0, 0, 0, 110, 111, 114, 109, 97, 108]], [data, "acr_d_down_error", "raw", [5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 5, 0, 0, 0, 101, 114, 114, 111, 114, 0]], [data, "acr_d_sym_ok", "string", "ok"], [data, "acr_d_sym_err", "string", "err"], [data, "acr_d_sym_down", "string", "down"], [data, "acr_d_sym_normal", "string", "normal"], [data, "acr_d_sym_error", "string", "error"], [data, "acr_d_sym_noproc", "string", "noproc"], [data, "acr_d_msg_not_pid", "string", "Expected pid\n"], [data, "acr_d_msg_sched_err", "string", "ACR scheduler initialization error\n"], [data, "acr_d_msg_spawn_err", "string", "ACR actor spawn error\n"], [data, "acr_d_spawn_list", "string", "spawn: expected proper list, got "], [data, "acr_d_msg_max_live", "string", "ACR max live actors limit exceeded\n"], [data, "acr_d_msg_cap_err", "string", "ACR actor capture copy error\n"], [data, "acr_d_msg_net_err", "string", "Remote actor send is not supported in ACR mode\n"], [data, "acr_d_msg_not_actor", "string", "Actor operation called from non-actor native thread\n"], [data, "acr_d_msg_id_ovf", "string", "ACR local actor ID space exhausted\n"], [data, "acr_d_msg_ref_ovf", "string", "ACR request reference space exhausted\n"], [data, "acr_d_msg_mbox_full", "string", "ACR actor mailbox capacity exceeded\n"], [data, "acr_d_msg_mv_timeout", "string", "recv-i64-vec/recv-f64-vec: timed out waiting for a packed vector\n"], [data, "acr_d_msg_mv_kind", "string", "recv-i64-vec/recv-f64-vec: message is not the expected packed vector\n"], [data, "acr_d_msg_mv_remap", "string", "ACR linear send: heap pages could not be restored after a failed remap"], [data, "acr_d_msg_unser", "string", "Unserializable message value\n"], [data, "acr_d_err_pfx", "string", "Error: "], [data, "acr_d_nl", "string", "\n"]].

%% Emit minor-GC block transfer helper used by rt_acr_park_evac.
% local
xa_acr_rt_abi_park_gc_move() ->
    [
        [
            routine,
            "rt_acr_park_gc_move",
            [[tc, i64], [cns, i64], [nsz, i64], [nsz0, i64], [src, i64], [slen, i64], [dst, i64], [dlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [g0, i64, [load, i64, ['i64->ptr', tc], 144]],
                    [g1, i64, [load, i64, ['i64->ptr', tc], 152]],
                    [g2, i64, [load, i64, ['i64->ptr', tc], 160]],
                    [g3, i64, [load, i64, ['i64->ptr', tc], 168]]
                ],
                [store, i64, ['i64->ptr', tc], 40, dst],
                [store, i64, ['i64->ptr', tc], 56, dst],
                [store, i64, ['i64->ptr', tc], 48, ['+', dst, dlen]],
                [store, i64, ['i64->ptr', tc], 16, src],
                [store, i64, ['i64->ptr', tc], 24, ['+', src, slen]],
                [store, i64, ['i64->ptr', tc], 32, slen],
                ['hp-set', ['+', src, slen]],
                ['hl-set', ['+', src, slen]],
                ['call-void', "rt_gc_entry"],
                [
                    'let',
                    [[written, i64, ['-', [load, i64, ['i64->ptr', tc], 56], dst]]],
                    [store, i64, ['i64->ptr', tc], 16, cns],
                    [store, i64, ['i64->ptr', tc], 24, ['+', cns, nsz]],
                    [store, i64, ['i64->ptr', tc], 32, nsz0],
                    [store, i64, ['i64->ptr', tc], 40, 0],
                    [store, i64, ['i64->ptr', tc], 48, 0],
                    [store, i64, ['i64->ptr', tc], 56, 0],
                    [store, i64, ['i64->ptr', tc], 144, g0],
                    [store, i64, ['i64->ptr', tc], 152, g1],
                    [store, i64, ['i64->ptr', tc], 160, g2],
                    [store, i64, ['i64->ptr', tc], 168, g3],
                    [ret, written]
                ]
            ]
        ]
    ].

%% Emit nursery resizing for exhausted and cleanly parked slab actors.
% local
xa_acr_rt_nursery_routines() ->
    [
        [
            routine,
            "rt_acr_nursery_grow",
            [[ns, i64], [size, i64], [want, i64], [surv, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [policy, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_max"]], 0]],
                    [cap, i64, ['if', ['<', policy, 0], ['-', 0, policy], policy]],
                    [base_size, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', [load, i64, ['i64->ptr', tc], 122904], 0],
                        ['==', ns, 0],
                        ['u<', size, base_size],
                        ['u>=', size, cap],
                        ['and', ['==', want, 0], ['u<', ['tc-load', 'gc-bytes-alloc'], [shl, size, 2]]],
                        ['and', ['!=', sb, 0], ['!=', sb, 3]],
                        ['==', [load, i64, ['i64->ptr', tc], 122896], 0]
                    ],
                    [ret, 0]
                ],
                [
                    'let*',
                    [[need2, i64, [shl, want, 1]], [target, i64, [shl, size, 1]]],
                    [while, ['and', ['u<', target, need2], ['u<', target, cap]], ['set!', target, [shl, target, 1]]],
                    ['if', ['u>', target, cap], ['set!', target, cap]],
                    [
                        'let*',
                        [
                            [act, i64, [load, i64, ['i64->ptr', tc], 122888]],
                            [stk, i64, ['if', ['==', act, 0], 0, [load, i64, ['i64->ptr', act], 40]]]
                        ],
                        ['if', ['==', stk, 0], [ret, 0]],
                        [
                            'let*',
                            [
                                [cns, i64, ['+', ['+', stk, [load, i64, ['i64->ptr', act], 48]], 3456]],
                                [held, i64, ['if', ['==', ns, cns], 0, size]],
                                [
                                    next,
                                    i64,
                                    [
                                        'if',
                                        ['<', policy, 0],
                                        [
                                            'if',
                                            ['!=', want, 0],
                                            [call, "rt_acr_nursery_auto_want", target, held],
                                            ['if', ['u>', target, 65536], [call, "rt_acr_nursery_auto", target, held, surv, size], target]
                                        ],
                                        target
                                    ]
                                ]
                            ],
                            ['if', ['u>=', size, next], [ret, 0]],
                            [
                                'let',
                                [[mem, i64, [call, "rt_acr_nur_alloc", next]]],
                                ['if', ['or', ['<=', mem, 0], ['u>', mem, -4096]], [ret, 0]],
                                [
                                    'if',
                                    ['==', ns, cns],
                                    ['call-void', "rt_acr_madvise_inward", ns, ['+', ns, size]],
                                    ['call-void', "rt_acr_nur_free", ns, size]
                                ],
                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0, ['-', next, held]],
                                ['tc-store', 'nursery-start', mem],
                                ['tc-store', 'nursery-end', ['+', mem, next]],
                                ['tc-store', 'nursery-size', next],
                                [ret, mem]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_nursery_auto_want",
            [[target, i64], [held, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [live, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0]],
                    [grown, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0]],
                    [bud, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_budget"]], 0]]
                ],
                [
                    'if',
                    ['or', ['u<=', ['*', live, target], 4194304], ['<=', ['+', ['-', grown, held], target], bud]],
                    [ret, target]
                ],
                [
                    'if',
                    [
                        'and',
                        ['u>', target, 65536],
                        ['or', ['u<=', ['*', live, 65536], 4194304], ['<=', ['+', ['-', grown, held], 65536], bud]]
                    ],
                    [ret, 65536]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_nursery_auto",
            [[target, i64], [held, i64], [surv, i64], [size, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['u<=', ['*', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0], target], 4194304],
                [ret, target]
            ],
            ['if', ['u<', [shl, surv, 4], size], [ret, 65536]],
            [
                'let',
                [
                    [
                        need,
                        i64,
                        ['+', ['-', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0], held], target]
                    ]
                ],
                [
                    ret,
                    [
                        'if',
                        ['<=', need, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_budget"]], 0]],
                        target,
                        65536
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_nursery_unspill",
            [[cns, i64], [base_size, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[ns, i64, ['tc-load', 'nursery-start']]],
                ['if', ['or', ['==', ns, 0], ['==', ns, cns]], [ret]],
                [
                    'if',
                    ['or', ['!=', ['hp-get'], ns], ['!=', ['tc-load', 'remset-count'], 0]],
                    [
                        'let',
                        [[tc, i64, ['tc-load', base]]],
                        [store, i64, ['i64->ptr', tc], 122904, 1],
                        ['call-void', "rt_gc_entry"],
                        [store, i64, ['i64->ptr', tc], 122904, 0]
                    ]
                ],
                ['set!', ns, ['tc-load', 'nursery-start']],
                [
                    'if',
                    ['or', ['==', ns, cns], ['!=', ['hp-get'], ns], ['!=', ['tc-load', 'remset-count'], 0]],
                    [ret]
                ],
                [
                    'let',
                    [[gsz, i64, ['tc-load', 'nursery-size']]],
                    ['call-void', "rt_acr_nur_free", ns, gsz],
                    [xadd, i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0, ['-', 0, gsz]]
                ],
                ['tc-store', 'nursery-start', cns],
                ['tc-store', 'nursery-end', ['+', cns, base_size]],
                ['tc-store', 'nursery-size', base_size],
                ['hp-set', cns],
                ['hl-set', ['+', cns, base_size]]
            ]
        ]
    ].

%% Emit ACR old-gen slab pool idle trimmer and its per-bucket hysteresis; listed with the pool itself in
%% xa-acr-rt-core-routines.
xa_acr_rt_old_pool_maint() ->
    [
        [
            routine,
            "rt_acr_old_keep_floor",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [pcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0]],
                    [cap, i64, [call, "rt_acr_old_pool_cap"]]
                ],
                [
                    ret,
                    [
                        'if',
                        ['<=', pcap, 16],
                        0,
                        ['if', ['<=', cap, 1048576], 0, ['if', ['<', cap, 4194304], 1048576, 4194304]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_old_pool_trim_idle",
            [[w, i64], [wseq_s, i64], [dl, i64], [epfd, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [keep_b, i64, [call, "rt_acr_old_keep_floor"]],
                    [ba, i64, ['sym-addr', "acr_old_pool_bytes"]],
                    [lk, i64, ['sym-addr', "acr_old_pool_lock"]],
                    [now, i64, 0],
                    [done, i64, 0]
                ],
                ['if', ['and', ['!=', keep_b, 0], ['<=', ['load-acq', i64, ['i64->ptr', ba], 0], keep_b]], [ret]],
                ['if', ['!=', keep_b, 0], ['set!', now, [call, "rt_acr_now_ns"]]],
                [
                    'if',
                    ['and', ['!=', w, 0], ['==', keep_b, 0]],
                    [
                        'let',
                        [[b, i64, 0]],
                        [
                            while,
                            ['<', b, 6],
                            [
                                'let',
                                [
                                    [mslot, i64, ['+', [load, i64, ['i64->ptr', w], 48], ['+', 127792, [shl, b, 4]]]],
                                    [sz, i64, [shl, 65536, b]]
                                ],
                                [
                                    while,
                                    [
                                        'and',
                                        ['!=', [load, i64, ['i64->ptr', mslot], 0], 0],
                                        ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]
                                    ],
                                    [
                                        'let*',
                                        [[hd, i64, [load, i64, ['i64->ptr', mslot], 0]], [nx, i64, [load, i64, ['i64->ptr', hd], 0]]],
                                        [store, i64, ['i64->ptr', mslot], 0, nx],
                                        [store, i64, ['i64->ptr', mslot], 8, ['-', [load, i64, ['i64->ptr', mslot], 8], 1]],
                                        [xadd, i64, ['i64->ptr', ba], 0, ['-', 0, sz]],
                                        ['sys-void', munmap, hd, sz]
                                    ]
                                ]
                            ],
                            ['set!', b, ['+', b, 1]]
                        ]
                    ]
                ],
                [
                    while,
                    ['>', ['load-acq', i64, ['i64->ptr', ba], 0], keep_b],
                    ['if', ['and', ['==', w, 0], ['>=', done, 16]], [ret]],
                    [
                        'if',
                        ['and', ['!=', w, 0], ['!=', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]],
                        [ret]
                    ],
                    [
                        'let',
                        [[b, i64, 5], [popped, i64, 0]],
                        [
                            while,
                            ['>=', b, 0],
                            [
                                'let*',
                                [
                                    [sz, i64, [shl, 65536, b]],
                                    [fp, i64, ['+', ['sym-addr', "acr_old_pool_free"], [shl, b, 3]]],
                                    [cp, i64, ['+', ['sym-addr', "acr_old_pool_cnt"], [shl, b, 3]]],
                                    [batch, i64, 0],
                                    [n, i64, 0]
                                ],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', ['load-acq', i64, ['i64->ptr', fp], 0], 0],
                                        ['or', ['==', keep_b, 0], ['!=', [call, "rt_acr_old_bkt_idle", b, now], 0]]
                                    ],
                                    [
                                        progn,
                                        ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                                        [
                                            'let',
                                            [
                                                [cur_b, i64, ['load-acq', i64, ['i64->ptr', ba], 0]],
                                                [cur, i64, [load, i64, ['i64->ptr', fp], 0]],
                                                [cnt, i64, [load, i64, ['i64->ptr', cp], 0]]
                                            ],
                                            [
                                                'if',
                                                ['or', ['==', w, 0], ['==', ['load-acq', i64, ['i64->ptr', w], 32], wseq_s]],
                                                [
                                                    while,
                                                    ['and', ['>', cur_b, keep_b], ['!=', cur, 0], ['<', n, 4]],
                                                    [
                                                        'let',
                                                        [[nx, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                                        [store, i64, ['i64->ptr', cur], 0, batch],
                                                        ['set!', batch, cur],
                                                        ['set!', cur, nx],
                                                        ['set!', cnt, ['-', cnt, 1]],
                                                        ['set!', cur_b, ['-', cur_b, sz]],
                                                        ['set!', n, ['+', n, 1]]
                                                    ]
                                                ]
                                            ],
                                            [store, i64, ['i64->ptr', fp], 0, cur],
                                            [store, i64, ['i64->ptr', cp], 0, cnt]
                                        ],
                                        ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                                        [
                                            'if',
                                            ['>', n, 0],
                                            [
                                                progn,
                                                [xadd, i64, ['i64->ptr', ba], 0, ['-', 0, ['*', n, sz]]],
                                                ['set!', done, ['+', done, n]],
                                                ['set!', popped, ['+', popped, n]],
                                                [
                                                    while,
                                                    ['!=', batch, 0],
                                                    [
                                                        'let',
                                                        [[nx, i64, [load, i64, ['i64->ptr', batch], 0]]],
                                                        ['sys-void', munmap, batch, sz],
                                                        ['set!', batch, nx]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', b, ['-', b, 1]]
                        ],
                        ['if', ['==', popped, 0], [ret]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_old_bkt_idle",
            [[b, i64], [now, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [o, i64, [shl, b, 3]],
                    [act, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_old_bkt_act"], o]], 0]],
                    [sp, i64, ['+', ['sym-addr', "acr_old_bkt_seen"], o]],
                    [tp, i64, ['+', ['sym-addr', "acr_old_bkt_ns"], o]],
                    [ts, i64, ['load-acq', i64, ['i64->ptr', tp], 0]]
                ],
                ['if', ['<=', now, 0], [ret, 1]],
                [
                    'if',
                    ['or', ['==', ts, 0], ['!=', act, ['load-acq', i64, ['i64->ptr', sp], 0]]],
                    [
                        progn,
                        ['store-rel', i64, ['i64->ptr', sp], 0, act],
                        ['store-rel', i64, ['i64->ptr', tp], 0, now],
                        [ret, 0]
                    ]
                ],
                [
                    ret,
                    [
                        'if',
                        [
                            '>=',
                            ['-', now, ts],
                            [
                                'if',
                                [
                                    'u>',
                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]], 0],
                                    [call, "rt_acr_old_warm_cap"]
                                ],
                                10000000,
                                250000000
                            ]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_old_warm_cap",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]]],
                [ret, ['if', ['<', nw, 4], 33554432, ['if', ['>', nw, 64], 536870912, [shl, nw, 23]]]]
            ]
        ],
        [
            routine,
            "rt_acr_old_trim_due",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [keep_b, i64, [call, "rt_acr_old_keep_floor"]],
                    [bytes, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]], 0]]
                ],
                ['if', ['or', ['==', keep_b, 0], ['<=', bytes, keep_b]], [ret, 0]],
                [
                    'let',
                    [[b, i64, 0], [ts, i64, 0]],
                    [
                        while,
                        ['<', b, 6],
                        [
                            'let',
                            [[bt, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_old_bkt_ns"], [shl, b, 3]]], 0]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', bt, 0],
                                    ['!=', ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_old_pool_cnt"], [shl, b, 3]]], 0], 0],
                                    ['or', ['==', ts, 0], ['<', bt, ts]]
                                ],
                                ['set!', ts, bt]
                            ]
                        ],
                        ['set!', b, ['+', b, 1]]
                    ],
                    ['if', ['==', ts, 0], [ret, 0]],
                    [
                        'let',
                        [
                            [now, i64, [call, "rt_acr_now_ns"]],
                            [due, i64, ['+', ts, ['if', ['u>', bytes, [call, "rt_acr_old_warm_cap"]], 11000000, 251000000]]]
                        ],
                        ['if', ['<=', now, 0], [ret, 0]],
                        [ret, ['if', ['>', due, now], due, ['+', now, 10000000]]]
                    ]
                ]
            ]
        ]
    ].

%% Emit the no-TC shutdown drain of the old-gen slab pool (for --acr --lib 0-byte teardown).
xa_acr_rt_old_pool_drain() ->
    [
        [
            routine,
            "rt_acr_old_pool_drain",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [lp, i64, ['sym-addr', "acr_old_pool_lock"]],
                    [fbase, i64, ['sym-addr', "acr_old_pool_free"]],
                    [cbase, i64, ['sym-addr', "acr_old_pool_cnt"]],
                    [hds, i64, ['ptr->i64', [alloca, 48]]],
                    [b, i64, 0]
                ],
                [
                    while,
                    ['!=', [xchg, i64, ['i64->ptr', lp], 0, 1], 0],
                    [while, ['!=', ['load-acq', i64, ['i64->ptr', lp], 0], 0], ['spin-hint']]
                ],
                [
                    while,
                    ['<', b, 6],
                    [storex, i64, ['i64->ptr', hds], b, 8, 0, [load, i64, ['i64->ptr', ['+', fbase, [shl, b, 3]]], 0]],
                    [store, i64, ['i64->ptr', ['+', fbase, [shl, b, 3]]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', cbase, [shl, b, 3]]], 0, 0],
                    [
                        'store-rel',
                        i64,
                        ['i64->ptr', ['+', ['sym-addr', "acr_old_bkt_seen"], [shl, b, 3]]],
                        0,
                        ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_old_bkt_act"], [shl, b, 3]]], 0]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['+', ['sym-addr', "acr_old_bkt_ns"], [shl, b, 3]]], 0, 0],
                    ['set!', b, ['+', b, 1]]
                ],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_cap"]], 0, -1],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_hits"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_misses"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', lp], 0, 0],
                ['set!', b, 0],
                [
                    while,
                    ['<', b, 6],
                    [
                        'let',
                        [[cur, i64, [loadx, i64, ['i64->ptr', hds], b, 8, 0]], [sz, i64, [shl, 65536, b]]],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'let',
                                [[nx, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                ['call-void', "rt_pal_munmap_raw", cur, sz],
                                ['set!', cur, nx]
                            ]
                        ]
                    ],
                    ['set!', b, ['+', b, 1]]
                ],
                [ret]
            ]
        ]
    ].

%% Emit heap evacuation before a receiver detaches its parked stack.
% local
xa_acr_rt_abi_park_evac() ->
    [
        [
            routine,
            "rt_acr_park_snap_bytes",
            [[tc, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [nnz0, i64, [call, "rt_acr_snap_nnz", tc]],
                    [
                        sc_drop,
                        i64,
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', ['+', tc, 122944]], 0], 0],
                            ['+', 1, ['if', ['!=', [load, i64, ['i64->ptr', ['+', tc, 122952]], 0], 0], 1, 0]],
                            0
                        ]
                    ],
                    [b0, i64, ['and', ['+', ['+', 16, [shl, ['+', ['-', nnz0, sc_drop], 2], 3]], 15], -16]]
                ],
                [ret, ['if', ['<', b0, 32], 32, b0]]
            ]
        ],
        [
            routine,
            "rt_acr_park_evac",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [act, i64, [load, i64, ['i64->ptr', ['+', tc, 122888]], 0]]],
                ['if', ['or', ['==', act, 0], ['!=', [load, i64, ['i64->ptr', act], 248], 0]], [ret]],
                ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0], 0], [ret]],
                [
                    'if',
                    [
                        '<=',
                        [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0],
                        [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0]
                    ],
                    [ret]
                ],
                [
                    'let*',
                    [
                        [stk, i64, [load, i64, ['i64->ptr', act], 40]],
                        [ssz, i64, [load, i64, ['i64->ptr', act], 48]],
                        [top, i64, ['+', ['+', stk, ssz], 2560]],
                        [cns, i64, ['+', top, 896]],
                        [nsz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]]
                    ],
                    ['if', ['or', ['==', stk, 0], ['==', tc, ['+', stk, ssz]]], [ret]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['load-acq', i64, ['i64->ptr', act], 168], 0],
                            ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2]
                        ],
                        [ret]
                    ],
                    ['if', ['==', [call, "rt_acr_tc_clean", tc], 0], [ret]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', [load, i64, ['i64->ptr', tc], 120], ['+', cns, nsz]],
                            ['!=', [load, i64, ['i64->ptr', tc], 136], 512],
                            ['!=', [load, i64, ['i64->ptr', tc], 64], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 96], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 280], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 480], 0],
                            ['!=', [load, i64, ['i64->ptr', ['+', tc, 69648]], 0], 0],
                            ['!=', [load, i64, ['i64->ptr', ['+', tc, 69720]], 0], 0]
                        ],
                        [ret]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', [load, i64, ['i64->ptr', tc], 344], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 352], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 360], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 376], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 384], 0],
                            ['!=', [load, i64, ['i64->ptr', tc], 392], 0]
                        ],
                        [ret]
                    ],
                    [
                        'let',
                        [[sv, i64, [load, i64, ['i64->ptr', ['+', tc, 122920]], 0]]],
                        ['if', ['or', ['u<', sv, stk], ['u>', ['+', sv, 48], top]], [ret]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', [load, i64, ['i64->ptr', sv], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', sv], 8], 0],
                                ['!=', [load, i64, ['i64->ptr', sv], 16], 0],
                                ['!=', [load, i64, ['i64->ptr', sv], 24], 0],
                                ['!=', [load, i64, ['i64->ptr', sv], 32], 0],
                                ['!=', [load, i64, ['i64->ptr', sv], 40], 0]
                            ],
                            [ret]
                        ]
                    ],
                    [
                        'if',
                        ['!=', ['tc-load', 'nursery-start'], cns],
                        [
                            progn,
                            [
                                'if',
                                [
                                    '<=',
                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0],
                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_budget"]], 0]
                                ],
                                [ret]
                            ],
                            ['call-void', "rt_acr_nursery_unspill", cns, nsz]
                        ]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['tc-load', 'nursery-start'], cns],
                            ['!=', ['tc-load', 'nursery-end'], ['+', cns, nsz]]
                        ],
                        [ret]
                    ],
                    [
                        'let',
                        [
                            [used, i64, ['-', ['hp-get'], cns]],
                            [fpv, i64, ['fp-get']],
                            [os, i64, [load, i64, ['i64->ptr', tc], 40]],
                            [remcnt, i64, [load, i64, ['i64->ptr', tc], 128]],
                            [nsz0, i64, [load, i64, ['i64->ptr', tc], 32]],
                            [sw_sz, i64, ['if', ['==', ['arch-id'], 1], 144, 40]],
                            [tmp, i64, ['ptr->i64', [alloca, 1024]]],
                            [hlen, i64, 0]
                        ],
                        ['if', ['or', ['<', used, 0], ['>', used, nsz], ['u<=', fpv, stk], ['u>=', fpv, top]], [ret]],
                        ['if', ['>', ['+', ['+', 96, ['-', top, fpv]], sw_sz], 2048], [ret]],
                        ['if', ['and', ['==', os, 0], ['!=', [call, "rt_acr_nursery_direct_p", tc, cns, used], 0]], [ret]],
                        [
                            'if',
                            ['==', os, 0],
                            [
                                'if',
                                [
                                    'or',
                                    ['>', used, 1024],
                                    ['!=', [load, i64, ['i64->ptr', tc], 104], 0],
                                    ['!=', [load, i64, ['i64->ptr', tc], 112], 0],
                                    ['!=', remcnt, 0]
                                ],
                                [ret]
                            ],
                            [
                                'if',
                                ['u>', ['+', [load, i64, ['i64->ptr', tc], 56], used], [load, i64, ['i64->ptr', tc], 48]],
                                [ret]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['>', used, 0], ['!=', remcnt, 0]],
                            [
                                'if',
                                ['!=', os, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', tc], 122904, 1],
                                    ['call-void', "rt_gc_entry"],
                                    [store, i64, ['i64->ptr', tc], 122904, 0]
                                ],
                                [
                                    'let',
                                    [
                                        [g0, i64, [load, i64, ['i64->ptr', tc], 144]],
                                        [g1, i64, [load, i64, ['i64->ptr', tc], 152]],
                                        [g2, i64, [load, i64, ['i64->ptr', tc], 160]],
                                        [g3, i64, [load, i64, ['i64->ptr', tc], 168]]
                                    ],
                                    [store, i64, ['i64->ptr', tc], 40, tmp],
                                    [store, i64, ['i64->ptr', tc], 56, tmp],
                                    [store, i64, ['i64->ptr', tc], 48, ['+', tmp, used]],
                                    ['call-void', "rt_gc_entry"],
                                    ['set!', hlen, ['-', [load, i64, ['i64->ptr', tc], 56], tmp]],
                                    [store, i64, ['i64->ptr', tc], 40, 0],
                                    [store, i64, ['i64->ptr', tc], 48, 0],
                                    [store, i64, ['i64->ptr', tc], 56, 0],
                                    [store, i64, ['i64->ptr', tc], 144, g0],
                                    [store, i64, ['i64->ptr', tc], 152, g1],
                                    [store, i64, ['i64->ptr', tc], 160, g2],
                                    [store, i64, ['i64->ptr', tc], 168, g3]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [soff, i64, ['+', 64, ['and', ['+', hlen, 15], -16]]],
                                [stk_est, i64, ['+', ['-', top, fpv], sw_sz]],
                                [hkey, i64, ['+', [shl, stk_est, 16], hlen]],
                                [hc, i64, [call, "rt_acr_dimg_hint", hkey, 32]],
                                [
                                    cls,
                                    i64,
                                    [
                                        'if',
                                        ['<', hc, 32],
                                        hc,
                                        [shr, ['-', ['+', ['+', soff, [call, "rt_acr_park_snap_bytes", tc]], stk_est], 1], 6]
                                    ]
                                ],
                                [blk, i64, ['if', ['<=', cls, 31], [call, "rt_acr_cblk_alloc", cls], 0]]
                            ],
                            [
                                'if',
                                ['==', blk, 0],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['>', hlen, 0],
                                        [
                                            'let',
                                            [[nb, i64, [call, "rt_acr_park_gc_move", tc, cns, nsz, nsz0, tmp, hlen, cns, nsz]]],
                                            ['hp-set', ['+', cns, nb]],
                                            ['hl-set', ['+', cns, nsz]]
                                        ]
                                    ],
                                    [ret]
                                ]
                            ],
                            [
                                'if',
                                ['>', hlen, 0],
                                [
                                    progn,
                                    ['set!', hlen, [call, "rt_acr_park_gc_move", tc, cns, nsz, nsz0, tmp, hlen, ['+', blk, 64], hlen]],
                                    ['hp-set', cns],
                                    ['hl-set', ['+', cns, nsz]]
                                ]
                            ],
                            [store, i64, ['i64->ptr', blk], 0, cls],
                            [store, i64, ['i64->ptr', blk], 8, 0],
                            [store, i64, ['i64->ptr', blk], 16, hlen],
                            [store, i64, ['i64->ptr', blk], 24, 0],
                            [store, i64, ['i64->ptr', blk], 56, ['or', hkey, ['if', ['<', hc, 32], [shl, 1, 40], 0]]],
                            [
                                'if',
                                ['or', ['!=', ['hp-get'], cns], ['!=', [load, i64, ['i64->ptr', tc], 128], 0]],
                                [store, i64, ['i64->ptr', blk], 24, 2]
                            ],
                            [store, i64, ['i64->ptr', act], 248, blk]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit parked heap restoration and deadline clock helpers.
% local
xa_acr_rt_abi_park_restore() ->
    [
        [
            routine,
            "rt_acr_park_restore",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [act, i64, [load, i64, ['i64->ptr', ['+', tc, 122888]], 0]]],
                ['if', ['==', act, 0], [ret]],
                [
                    'let',
                    [[blk, i64, [load, i64, ['i64->ptr', act], 248]]],
                    ['if', ['==', blk, 0], [ret]],
                    [
                        'let',
                        [
                            [hlen, i64, [load, i64, ['i64->ptr', blk], 16]],
                            [fl, i64, [load, i64, ['i64->ptr', blk], 24]],
                            [ns, i64, [load, i64, ['i64->ptr', tc], 16]],
                            [ne, i64, [load, i64, ['i64->ptr', tc], 24]],
                            [nb, i64, [load, i64, ['i64->ptr', tc], 16]]
                        ],
                        [
                            'if',
                            ['>', hlen, 0],
                            [
                                'let',
                                [
                                    [g0, i64, [load, i64, ['i64->ptr', tc], 144]],
                                    [g1, i64, [load, i64, ['i64->ptr', tc], 152]],
                                    [g2, i64, [load, i64, ['i64->ptr', tc], 160]],
                                    [g3, i64, [load, i64, ['i64->ptr', tc], 168]],
                                    [nsz0, i64, [load, i64, ['i64->ptr', tc], 32]],
                                    [hb, i64, ['+', blk, 64]]
                                ],
                                [store, i64, ['i64->ptr', tc], 40, ns],
                                [store, i64, ['i64->ptr', tc], 56, ns],
                                [store, i64, ['i64->ptr', tc], 48, ne],
                                [store, i64, ['i64->ptr', tc], 16, hb],
                                [store, i64, ['i64->ptr', tc], 24, ['+', hb, hlen]],
                                [store, i64, ['i64->ptr', tc], 32, hlen],
                                ['hp-set', ['+', hb, hlen]],
                                ['hl-set', ['+', hb, hlen]],
                                ['call-void', "rt_gc_entry"],
                                ['set!', nb, [load, i64, ['i64->ptr', tc], 56]],
                                [store, i64, ['i64->ptr', tc], 16, ns],
                                [store, i64, ['i64->ptr', tc], 24, ne],
                                [store, i64, ['i64->ptr', tc], 32, nsz0],
                                [store, i64, ['i64->ptr', tc], 40, 0],
                                [store, i64, ['i64->ptr', tc], 48, 0],
                                [store, i64, ['i64->ptr', tc], 56, 0],
                                [store, i64, ['i64->ptr', tc], 144, g0],
                                [store, i64, ['i64->ptr', tc], 152, g1],
                                [store, i64, ['i64->ptr', tc], 160, g2],
                                [store, i64, ['i64->ptr', tc], 168, g3]
                            ]
                        ],
                        ['if', ['or', ['>', hlen, 0], ['==', ['and', fl, 2], 0]], [progn, ['hp-set', nb], ['hl-set', ne]]],
                        [store, i64, ['i64->ptr', act], 248, 0],
                        ['call-void', "rt_acr_cblk_free", blk]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_clock_now",
            [[stc, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[now, i64, [call, "rt_acr_now_ns"]]],
                [
                    'if',
                    ['>', now, [load, i64, ['i64->ptr', ['+', stc, 126464]], 0]],
                    [store, i64, ['i64->ptr', ['+', stc, 126464]], 0, now]
                ],
                [ret, now]
            ]
        ],
        [
            routine,
            "rt_acr_dl_after",
            [[now, i64], [rel_ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', now, 0], [ret, 1]],
            ['if', ['>', rel_ns, ['-', 9223372036854775807, now]], [ret, 9223372036854775807]],
            [ret, ['+', now, rel_ns]]
        ]
    ].

%% Emit parked deadline queue and timer arming routines.
% local
xa_acr_rt_abi_park_timers() ->
    [
        [
            routine,
            "rt_acr_park_timer_locked",
            [[w, i64], [act, i64], [park_dl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['>', park_dl, 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', act], 128, park_dl],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', act], 144], 0],
                        [ret, [call, "rt_acr_timer_insert_locked", w, act, park_dl]]
                    ],
                    ['call-void', "rt_acr_timer_update_locked", w, act, park_dl],
                    [ret, 1]
                ]
            ],
            ['call-void', "rt_acr_timer_remove_locked", w, act],
            [store, i64, ['i64->ptr', act], 128, 0],
            ['if', ['>', park_dl, -2], [ret, 1]],
            [
                'let*',
                [
                    [stc, i64, [load, i64, ['i64->ptr', w], 48]],
                    [n, i64, [load, i64, ['i64->ptr', ['+', stc, 126472]], 0]],
                    [rel, i64, ['-', -2, park_dl]],
                    [tk, i64, [load, i64, ['i64->ptr', w], 144]]
                ],
                [
                    'if',
                    ['>=', n, 32],
                    [
                        'let',
                        [[dl, i64, [call, "rt_acr_dl_after", [call, "rt_acr_clock_now", stc], rel]]],
                        [store, i64, ['i64->ptr', act], 128, dl],
                        [ret, [call, "rt_acr_timer_insert_locked", w, act, dl]]
                    ]
                ],
                [
                    'let',
                    [[e, i64, ['+', ['+', stc, 126488], [shl, n, 5]]]],
                    [store, i64, ['i64->ptr', act], 128, -2],
                    ['if', ['==', n, 0], [store, i64, ['i64->ptr', ['+', stc, 126480]], 0, tk]],
                    [store, i64, ['i64->ptr', e], 0, act],
                    [store, i64, ['i64->ptr', e], 8, [call, "rt_acr_park_key", act]],
                    [store, i64, ['i64->ptr', e], 16, rel],
                    [store, i64, ['i64->ptr', e], 24, tk],
                    [store, i64, ['i64->ptr', ['+', stc, 126472]], 0, ['+', n, 1]],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_park_key",
            [[act, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    'or',
                    [shl, [load, i64, ['i64->ptr', act], 0], 32],
                    ['and', [load, i64, ['i64->ptr', act], 120], 4294967295]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_arm_pending_locked",
            [[w, i64], [stc, i64], [tk, i64], [all_p, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['+', stc, 126472]], 0]],
                    [i, i64, 0],
                    [kept, i64, 0],
                    [now, i64, 0],
                    [requeued, i64, 0]
                ],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [[e, i64, ['+', ['+', stc, 126488], [shl, i, 5]]], [act, i64, [load, i64, ['i64->ptr', e], 0]]],
                        [
                            'if',
                            [
                                'and',
                                ['==', ['load-acq', i64, ['i64->ptr', act], 16], 4],
                                ['==', [call, "rt_acr_park_key", act], [load, i64, ['i64->ptr', e], 8]],
                                ['==', [load, i64, ['i64->ptr', act], 8], [load, i64, ['i64->ptr', w], 72]],
                                ['==', [load, i64, ['i64->ptr', act], 128], -2],
                                ['==', [load, i64, ['i64->ptr', act], 144], 0]
                            ],
                            [
                                'if',
                                ['or', ['!=', all_p, 0], ['>=', ['-', tk, [load, i64, ['i64->ptr', ['+', e, 24]], 0]], 2]],
                                [
                                    progn,
                                    ['if', ['==', now, 0], ['set!', now, [call, "rt_acr_clock_now", stc]]],
                                    [
                                        'let',
                                        [[dl, i64, [call, "rt_acr_dl_after", now, [load, i64, ['i64->ptr', e], 16]]]],
                                        [store, i64, ['i64->ptr', act], 128, dl],
                                        [
                                            'if',
                                            ['==', [call, "rt_acr_timer_insert_locked", w, act, dl], 0],
                                            [
                                                progn,
                                                ['store-rel', i64, ['i64->ptr', act], 16, 0],
                                                [fence],
                                                ['store-rel', i64, ['i64->ptr', act], 128, 0],
                                                ['call-void', "rt_acr_runq_push_locked", w, act],
                                                ['set!', requeued, 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[ke, i64, ['+', ['+', stc, 126488], [shl, kept, 5]]]],
                                    [
                                        'if',
                                        ['!=', ke, e],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', ke], 0, act],
                                            [store, i64, ['i64->ptr', ke], 8, [load, i64, ['i64->ptr', e], 8]],
                                            [store, i64, ['i64->ptr', ke], 16, [load, i64, ['i64->ptr', e], 16]],
                                            [store, i64, ['i64->ptr', ke], 24, [load, i64, ['i64->ptr', e], 24]]
                                        ]
                                    ],
                                    ['set!', kept, ['+', kept, 1]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [store, i64, ['i64->ptr', ['+', stc, 126472]], 0, kept],
                [
                    'if',
                    ['!=', kept, 0],
                    [store, i64, ['i64->ptr', ['+', stc, 126480]], 0, [load, i64, ['i64->ptr', ['+', stc, 126512]], 0]]
                ],
                [ret, requeued, now]
            ]
        ]
    ].

%% Build the empty-mailbox park and timeout branch.
% local
xa_acr_rt_abi_mailbox_empty() ->
    [
        'if',
        ['==', m, 0],
        [
            progn,
            [
                'if',
                ['==', is_green, 0],
                [
                    'if',
                    ['!=', [call, "rt_acr_mlane_take_locked", act], 0],
                    [progn, ['call-void', "rt_spin_unlock", mlk], [continue]]
                ]
            ],
            [
                'if',
                ['==', skip_lk, 0],
                [
                    'if',
                    ['and', ['!=', is_green, 0], ['==', dl_ns, -1]],
                    ['if', ['!=', [call, "rt_acr_try_recv_handoff", act], 0], [continue]],
                    ['store-rel', i64, ['i64->ptr', mlk], 0, 0]
                ]
            ],
            ['if', ['==', dl_ns, 0], [ret, [nil], 0]],
            [
                'let',
                [[now, i64, 0]],
                [
                    'if',
                    ['!=', is_green, 0],
                    [
                        'if',
                        ['!=', dl_ns, -1],
                        [
                            'let',
                            [
                                [
                                    stc,
                                    i64,
                                    [
                                        load,
                                        i64,
                                        ['i64->ptr', ['+', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0], 48]],
                                        0
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['==', is_green, 2], ['==', [load, i64, ['i64->ptr', act], 128], -1]],
                                [progn, [store, i64, ['i64->ptr', act], 128, 0], [ret, [nil], 0]]
                            ],
                            [
                                'if',
                                ['<', dl_ns, -1],
                                [
                                    'if',
                                    ['==', is_green, 2],
                                    ['set!', dl_ns, [call, "rt_acr_dl_after", [call, "rt_acr_clock_now", stc], ['-', -2, dl_ns]]]
                                ],
                                [
                                    progn,
                                    ['if', ['>=', [load, i64, ['i64->ptr', ['+', stc, 126464]], 0], dl_ns], [ret, [nil], 0]],
                                    ['set!', now, [call, "rt_acr_clock_now", stc]],
                                    ['if', ['or', ['<', now, 0], ['>=', now, dl_ns]], [ret, [nil], 0]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['>', dl_ns, 0],
                        [
                            progn,
                            ['set!', now, [call, "rt_acr_now_ns"]],
                            ['if', ['or', ['<', now, 0], ['>=', now, dl_ns]], [ret, [nil], 0]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', is_green, 0],
                    [
                        'let*',
                        [
                            [tc, i64, ['tc-load', base]],
                            [w, i64, [load, i64, ['i64->ptr', ['+', tc, 122896]], 0]],
                            [sched_rsp, i64, [load, i64, ['i64->ptr', w], 40]],
                            [sched_tc, i64, [load, i64, ['i64->ptr', w], 48]]
                        ],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', ['+', tc, 69720]], 0], 0],
                            ['call-void', "rt_w2p_fut_drain_dead", tc]
                        ],
                        [
                            'if',
                            [
                                '>',
                                [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0],
                                [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0]
                            ],
                            ['call-void', "rt_acr_park_evac"]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 122928]], 0, 6],
                        [store, i64, ['i64->ptr', ['+', tc, 122936]], 0, dl_ns],
                        ['call-void', "rt_acr_ctx_switch", ['+', act, 24], sched_rsp, sched_tc],
                        ['call-void', "rt_acr_finish_handoff"],
                        ['if', ['!=', [load, i64, ['i64->ptr', act], 248], 0], ['call-void', "rt_acr_park_restore"]],
                        ['set!', tc0, ['tc-load', base]],
                        ['set!', is_green, 2]
                    ],
                    [
                        progn,
                        ['call-void', "rt_acr_sim_release"],
                        [
                            'let',
                            [[sp, i64, 0]],
                            [
                                while,
                                [
                                    'and',
                                    ['<', sp, 4096],
                                    ['==', ['load-acq', i64, ['i64->ptr', act], 168], 0],
                                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_mlane_head"]], 0], 0],
                                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_mlane_ovf"]], 0], 0]
                                ],
                                ['spin-hint'],
                                ['set!', sp, ['+', sp, 1]]
                            ],
                            [
                                'if',
                                ['>=', sp, 4096],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['or', ['<', dl_ns, 0], ['>=', ['-', dl_ns, now], 50000000]],
                                        [
                                            progn,
                                            ['call-void', "rt_acr_msg_pool_trim_idle", 0, 0, 0, -1],
                                            ['call-void', "rt_acr_old_pool_trim_idle", 0, 0, 0, -1]
                                        ]
                                    ],
                                    [xchg, i64, ['i64->ptr', act], 120, 1],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_mlane_head"]], 0], 0],
                                            ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_mlane_ovf"]], 0], 0]
                                        ],
                                        [
                                            'if',
                                            ['>', dl_ns, 0],
                                            [
                                                'let*',
                                                [
                                                    ['rem', i64, ['-', dl_ns, now]],
                                                    [sec, i64, [udiv, 'rem', 1000000000]],
                                                    [nsec, i64, ['-', 'rem', ['*', sec, 1000000000]]],
                                                    [tsp, ptr, ['i64->ptr', ts_i]]
                                                ],
                                                [store, i64, tsp, 0, sec],
                                                [store, i64, tsp, 8, nsec],
                                                ['sys-void', futex, ['+', act, 152], 128, mseq, ts_i, 0, 0]
                                            ],
                                            ['sys-void', futex, ['+', act, 152], 128, mseq, 0, 0, 0]
                                        ]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', act], 120, 0]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [continue]
        ]
    ].

%% Build the lock-free private mailbox batch pop (4 KiB immediate page or odd-tagged glane chain).
% local
xa_acr_rt_abi_mailbox_pop_batch() ->
    [progn, xa_acr_links_recv_pbatch_form(true), ['let', [[sp, i64, [load, i64, ['i64->ptr', act], 232]]], ['if', ['and', ['!=', sp, 0], ['==', ['and', sp, 1], 0]], ['let*', [[ri, i64, [load, i64, ['i64->ptr', sp], 24]], [word, i64, [loadx, i64, ['i64->ptr', sp], ri, 8, 40]], [next_i, i64, ['+', ri, 1]], [p_car, i64, 0], [p_cdr, i64, 0]], ['if', ['==', word, 4], [progn, ['set!', p_car, [loadx, i64, ['i64->ptr', sp], ['+', ri, 1], 8, 40]], ['set!', p_cdr, [loadx, i64, ['i64->ptr', sp], ['+', ri, 2], 8, 40]], ['set!', next_i, ['+', ri, 3]]]], ['if', ['<', next_i, [load, i64, ['i64->ptr', sp], 32]], [progn, [store, i64, ['i64->ptr', sp], 24, next_i], ['store-rel', i64, ['i64->ptr', act], 224, ['-', [load, i64, ['i64->ptr', act], 224], 1]]], [progn, ['store-rel', i64, ['i64->ptr', act], 224, 0], [store, i64, ['i64->ptr', act], 232, 0], ['call-void', "rt_acr_msg_free", sp]]], ['if', ['==', word, 4], ['let', [[vc, val, ['if', ['==', p_car, 6], ['$alien:sym:true'], ['i64->val', p_car]]], [vd, val, ['if', ['==', p_cdr, 6], ['$alien:sym:true'], ['i64->val', p_cdr]]]], [ret, [call, "rt_b_cons", vc, vd], 1]]], ['if', ['==', ['and', word, 7], 2], [ret, [call, "rt_acr_decode_local_down", word], 1]], [ret, ['if', ['==', word, 6], ['$alien:sym:true'], ['i64->val', word]], 1]]]]].

%% Emit the non-parking wire-decode unwind helper for detached ACR mailbox nodes.
%% Allocating the 1-slot unwind entry in its own frame guarantees the slot lives on the current
%% stack even when rt_acr_recv_mbox_impl previously parked and relocated its green-actor stack.
% local
xa_acr_rt_abi_recv_decode_wire() ->
    [
        [
            routine,
            "rt_acr_recv_decode_wire",
            [[m, i64]],
            '->',
            [val, i64],
            [attrs, noguard],
            [
                'let',
                [[slot, i64, ['ptr->i64', [alloca, 8]]], [tcr, i64, ['tc-load', base]]],
                [store, i64, ['i64->ptr', slot], 0, ['or', m, 1]],
                [store, i64, ['i64->ptr', ['+', tcr, 69656]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tcr, 69664]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tcr, 69672]], 0, slot],
                [store, i64, ['i64->ptr', ['+', tcr, 69680]], 0, 1],
                [store, i64, ['i64->ptr', ['+', tcr, 69688]], 0, 0],
                [
                    'let-mv',
                    [[mv, val], [ok, i64]],
                    [call, "rt_wire_decode", m],
                    [call, "rt_w2p_pool_rec_clear"],
                    ['call-void', "rt_acr_msg_free", m],
                    [
                        'let',
                        [[tc1, i64, ['tc-load', base]]],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', ['+', tc1, 69720]], 0], 0],
                            ['call-void', "rt_w2p_fut_drain_dead", tc1]
                        ]
                    ],
                    [ret, mv, ok]
                ]
            ]
        ]
    ].

%% Assemble the mailbox receive loop with its original lock and retry scopes.
% local
xa_acr_rt_abi_mailbox_recv() ->
    [[routine, "rt_acr_recv_mbox_impl", [[dl_ns, i64]], '->', [val, i64], ['let', [[tc0, i64, ['tc-load', base]]], ['let*', [[act0, i64, [load, i64, ['i64->ptr', ['+', tc0, 122888]], 0]], [is_green, i64, ['if', ['!=', act0, 0], 1, 0]], [act, i64, ['if', ['!=', act0, 0], act0, [call, "rt_acr_current_actor"]]], [ts_i, i64, ['ptr->i64', [alloca, 16]]]], [while, ['==', 1, 1], ['if', ['and', ['!=', is_green, 0], ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2]], [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_killed"]], [ret, [nil], 0]]], ['if', ['!=', is_green, 0], ['let', [[hw, i64, [load, i64, ['i64->ptr', ['+', tc0, 122960]], 0]]], ['if', ['!=', hw, 0], ['let', [[word, i64, ['xor', hw, 3]]], ['store-rel', i64, ['i64->ptr', ['+', tc0, 122960]], 0, 0], ['if', ['==', ['and', word, 7], 0], [ret, ['i64->val', word], 1]], ['if', ['==', ['and', word, 7], 2], [ret, [call, "rt_acr_decode_local_down", word], 1]], [ret, ['if', ['==', word, 6], ['$alien:sym:true'], ['i64->val', word]], 1]]]]], xa_acr_rt_abi_mailbox_pop_batch(), ['if', ['==', is_green, 0], ['let-mv', [[lw, i64], [lok, i64]], [call, "rt_acr_mlane_pop", act], ['if', ['!=', lok, 0], [ret, ['if', ['==', lw, 6], ['$alien:sym:true'], ['i64->val', lw]], 1]]]], ['let', [[mlk, i64, ['+', act, 64]], [m, i64, 0], [mseq, i64, 0], [skip_lk, i64, 0]], ['if', ['and', ['!=', is_green, 0], ['!=', dl_ns, 0], ['>', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0], [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0]], ['==', ['load-acq', i64, ['i64->ptr', act], 200], 0], ['==', ['load-acq', i64, ['i64->ptr', act], 72], 0], ['==', [shr, ['load-acq', i64, ['i64->ptr', act], 152], 48], 0]], ['set!', skip_lk, 1]], ['if', ['==', skip_lk, 0], [progn, ['if', ['!=', [xchg, i64, ['i64->ptr', mlk], 0, 1], 0], ['call-void', "rt_spin_lock", mlk]], ['let', [[inline_word, i64, [load, i64, ['i64->ptr', act], 200]]], ['if', ['!=', inline_word, 0], ['let', [[word, i64, ['xor', inline_word, 3]]], [store, i64, ['i64->ptr', act], 200, 0], [store, i64, ['i64->ptr', act], 168, ['-', [load, i64, ['i64->ptr', act], 168], 1]], ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['if', ['==', ['and', word, 7], 0], [ret, ['i64->val', word], 1]], ['if', ['==', ['and', word, 7], 2], [ret, [call, "rt_acr_decode_local_down", word], 1]], [ret, ['if', ['==', word, 6], ['$alien:sym:true'], ['i64->val', word]], 1]]]], ['set!', m, [load, i64, ['i64->ptr', act], 72]], ['if', ['!=', m, 0], ['let', [[detach, i64, 1], [immediate, i64, ['and', [load, i64, ['i64->ptr', m], 16], [shl, 1, 59]]], [word, i64, 0], [p_car, i64, 0], [p_cdr, i64, 0]], [store, i64, ['i64->ptr', act], 168, ['-', [load, i64, ['i64->ptr', act], 168], 1]], ['if', ['!=', immediate, 0], ['let*', [[ri, i64, [load, i64, ['i64->ptr', m], 24]], [next_i, i64, ['+', ri, 1]]], ['set!', word, [loadx, i64, ['i64->ptr', m], ri, 8, 40]], ['if', ['==', word, 4], [progn, ['set!', p_car, [loadx, i64, ['i64->ptr', m], ['+', ri, 1], 8, 40]], ['set!', p_cdr, [loadx, i64, ['i64->ptr', m], ['+', ri, 2], 8, 40]], ['set!', next_i, ['+', ri, 3]]]], ['if', ['<', next_i, [load, i64, ['i64->ptr', m], 32]], ['let', [['end', i64, [load, i64, ['i64->ptr', m], 32]], [j, i64, next_i], [k, i64, 0]], [while, ['<', j, 'end'], ['set!', j, ['+', j, ['if', ['==', [loadx, i64, ['i64->ptr', m], j, 8, 40], 4], 3, 1]]], ['set!', k, ['+', k, 1]]], [store, i64, ['i64->ptr', act], 168, ['-', [load, i64, ['i64->ptr', act], 168], k]], ['store-rel', i64, ['i64->ptr', act], 224, k], [store, i64, ['i64->ptr', m], 24, next_i], ['set!', detach, 2]]]]], ['if', ['!=', detach, 0], ['let', [[nxt, i64, [load, i64, ['i64->ptr', m], 0]]], [store, i64, ['i64->ptr', act], 72, nxt], ['if', ['==', nxt, 0], [store, i64, ['i64->ptr', act], 80, 0]]]], ['if', ['!=', immediate, 0], [progn, ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['if', ['==', detach, 2], [store, i64, ['i64->ptr', act], 232, m]], ['if', ['==', detach, 1], ['call-void', "rt_acr_msg_free", m]], ['if', ['==', word, 4], ['let', [[vc, val, ['if', ['==', p_car, 6], ['$alien:sym:true'], ['i64->val', p_car]]], [vd, val, ['if', ['==', p_cdr, 6], ['$alien:sym:true'], ['i64->val', p_cdr]]]], [ret, [call, "rt_b_cons", vc, vd], 1]]], ['if', ['==', ['and', word, 7], 2], [ret, [call, "rt_acr_decode_local_down", word], 1]], [ret, ['if', ['==', word, 6], ['$alien:sym:true'], ['i64->val', word]], 1]]]], ['if', ['!=', is_green, 0], ['let', [[gh, i64, ['load-acq', i64, ['i64->ptr', act], 152]]], ['if', ['and', ['!=', [shr, gh, 48], 0], ['==', ['and', gh, 1], 0]], ['let', [[c, i64, [xchg, i64, ['i64->ptr', act], 152, 2]]], ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['let', [[cnt, i64, [shr, c, 48]], [f, i64, [call, "rt_acr_mlane_reverse", ['and', c, 281474976710652]]]], ['if', ['!=', f, 0], ['let', [[word, i64, [load, i64, ['i64->ptr', f], 8]], [nx, i64, [load, i64, ['i64->ptr', f], 0]]], ['if', ['!=', nx, 0], [progn, ['store-rel', i64, ['i64->ptr', act], 224, ['-', cnt, 1]], [store, i64, ['i64->ptr', act], 232, ['or', nx, 1]]]], ['call-void', "rt_acr_mlane_ret_one", f], ['if', ['==', ['and', word, 7], 0], [ret, ['i64->val', word], 1]], ['if', ['==', ['and', word, 7], 2], [ret, [call, "rt_acr_decode_local_down", word], 1]], [ret, ['if', ['==', word, 6], ['$alien:sym:true'], ['i64->val', word]], 1]]], [continue]]]]], ['set!', mseq, [load, i64, ['i64->ptr', act], 152]]]]]], xa_acr_rt_abi_mailbox_empty(), ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['if', ['!=', ['and', [load, i64, ['i64->ptr', m], 16], [shl, 1, 57]], 0], ['let', [[av, val, [call, "rt_acr_mv_adopt", m]]], [ret, av, 1]]], ['let-mv', [[mv, val], [ok, i64]], [call, "rt_acr_recv_decode_wire", m], ['if', ['!=', ok, 0], [ret, mv, 1]]]]], [ret, [nil], 0]]]]].

%% Emit the current actor PID builtin.
% local
xa_acr_rt_abi_self() ->
    [
        [
            routine,
            "rt_acr_self",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [nid, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]],
                    [lid, i64, ['and', [load, i64, ['i64->ptr', act], 0], 4294967295]],
                    [raw, i64, ['or', [shl, nid, 32], lid]],
                    [p, i64, [call, "rt_alloc", 16]]
                ],
                ['if', ['==', p, 0], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                [store, i64, ['i64->ptr', p], 0, 4168],
                [store, i64, ['i64->ptr', p], 8, raw],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ]
    ].

%% Emit a process-wide correlation reference allocator that saturates rather than recycling ids.
% local
xa_acr_rt_abi_make_ref() ->
    [
        [
            routine,
            "rt_acr_make_ref",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let*',
                [[word, i64, ['sym-addr', "acr_next_ref"]], [next, i64, ['load-acq', i64, ['i64->ptr', word], 0]]],
                [
                    while,
                    ['<=', next, 1152921504606846975],
                    [
                        'let-mv',
                        [[old, i64], [ok, b1]],
                        [cas, i64, ['i64->ptr', word], 0, next, ['+', next, 1]],
                        ['if', ok, [ret, ['fix-word', [shl, next, 3]]]],
                        ['set!', next, old]
                    ]
                ],
                ['call-void', "rt_fatal_str", [data, "acr_d_msg_ref_ovf"]],
                [ret, [nil]]
            ]
        ]
    ].

%% Build descriptor initialization, publication, and failure cleanup.
% local
xa_acr_rt_abi_spawn_publish() ->
    [
        'let',
        [[c_fn, val, fn_keep], [cap_b, i64, 0], [cap_bump, i64, 0], [cap_e, i64, 0]],
        [
            'if',
            ['or', ['==', slab, 0], ['!=', tc, 0]],
            [
                'let-mv',
                [[cf, val], [cb, i64], [cbump, i64], [ce, i64]],
                [call, "rt_acr_copy_capture", fn_keep, tc],
                ['set!', c_fn, cf],
                ['set!', cap_b, cb],
                ['set!', cap_bump, cbump],
                ['set!', cap_e, ce]
            ]
        ],
        [
            'let',
            [[act, i64, ['if', ['<', cap_b, 0], 0, [call, "rt_acr_desc_alloc"]]]],
            [
                'if',
                ['==', act, 0],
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
                    ['if', ['>', cap_b, 0], ['call-void', "rt_acr_cap_release", cap_b, ['-', cap_e, cap_b]]],
                    ['call-void', "rt_acr_free_actor_region", stk, tc, ns0, rb0, stk_bytes],
                    [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1],
                    ['if', ['u>', amsg, 15], ['call-void', "rt_w2p_msg_free", amsg]],
                    [
                        'if',
                        ['and', ['<', cap_b, 0], ['!=', cap_b, -3]],
                        ['call-void', "rt_fatal_str", [data, "acr_d_msg_cap_err"]],
                        ['call-void', "rt_gc_oom"]
                    ],
                    [ret, [nil]]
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
            ['if', ['u>', amsg, 15], ['set!', amsg, [call, "rt_acr_sarg_compact", amsg]]],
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
                [store, i64, ap, 112, amsg],
                [
                    'if',
                    ['and', ['!=', amsg, 0], ['u<=', amsg, 15]],
                    [progn, [store, i64, ap, 224, sw0], [store, i64, ap, 232, sw1]]
                ],
                [
                    'if',
                    ['!=', slab, 0],
                    [store, i64, ap, 24, 0],
                    [
                        'let',
                        [[srsp, i64, [call, "rt_acr_init_tc", act, w, ns0, rb0]]],
                        [store, i64, ['i64->ptr', act], 24, srsp]
                    ]
                ]
            ],
            [
                'if',
                ['and', ['!=', cur_w, 0], ['==', w, cur_w]],
                [
                    'let',
                    [[old_cached, i64, [load, i64, ['i64->ptr', cur_w], 104]]],
                    [xadd, i64, ['i64->ptr', act], 208, 1],
                    [store, i64, ['i64->ptr', cur_w], 104, act],
                    [store, i64, ['i64->ptr', cur_w], 112, lid],
                    ['if', ['!=', old_cached, 0], ['call-void', "rt_acr_desc_release", old_cached]]
                ]
            ],
            ['call-void', "rt_acr_tbl_insert", act],
            ['call-void', "rt_acr_spawn_enqueue", w, cur_w, act],
            [ret, pid_val]
        ]
    ].

%% Emit worker-local live-actor credit reservation, cold reclaim, and sticky peer placement helpers for rt_acr_spawn.
% local
xa_acr_rt_abi_spawn_helpers() ->
    [
        [
            routine,
            "rt_acr_live_reclaim_all",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                    [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                    [lp, ptr, ['i64->ptr', ['sym-addr', "acr_live_actors"]]],
                    [tot, i64, 0],
                    [k, i64, 0]
                ],
                ['if', ['==', warr, 0], [ret, 0]],
                [
                    while,
                    ['<', k, nw],
                    [
                        'let',
                        [[stc, i64, ['load-acq', i64, ['i64->ptr', ['+', warr, ['*', k, 192]]], 48]]],
                        [
                            'if',
                            ['!=', stc, 0],
                            [
                                'let',
                                [[tk, i64, [xchg, i64, ['i64->ptr', ['+', stc, 127592]], 0, 0]]],
                                ['if', ['>', tk, 0], [progn, [xadd, i64, lp, 0, ['-', 0, tk]], ['set!', tot, ['+', tot, tk]]]]
                            ]
                        ]
                    ],
                    ['set!', k, ['+', k, 1]]
                ],
                [
                    'if',
                    ['>', tot, 0],
                    [
                        'let',
                        [[tc_c, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0]]],
                        [
                            'if',
                            [
                                'and',
                                ['<=', [load, i64, lp, 0], [shr, tc_c, 1]],
                                ['!=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0], tc_c]
                            ],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, tc_c]
                        ]
                    ]
                ],
                [ret, tot]
            ]
        ],
        [
            routine,
            "rt_acr_live_take",
            [[cur_w, i64], [max_l, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lp, ptr, ['i64->ptr', ['sym-addr', "acr_live_actors"]]]],
                [
                    'if',
                    ['!=', cur_w, 0],
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', cur_w], 48], 127592]]],
                            [cr, i64, ['load-acq', i64, cp, 0]]
                        ],
                        [
                            while,
                            ['>', cr, 0],
                            [
                                'let-mv',
                                [[seen, i64], [ok, b1]],
                                [cas, i64, cp, 0, cr, ['-', cr, 1]],
                                [
                                    'if',
                                    ok,
                                    ['let', [[v, i64, [load, i64, lp, 0]]], [ret, ['if', ['<', v, max_l], v, ['-', max_l, 1]]]],
                                    ['set!', cr, seen]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[cur0, i64, ['load-acq', i64, lp, 0]]],
                            [
                                'if',
                                ['and', ['>', cur0, 256], ['>=', max_l, 1024]],
                                [
                                    'let*',
                                    [
                                        [nw_l, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                                        [guard, i64, ['*', nw_l, 96]],
                                        [efl, i64, ['if', ['>', nw_l, 32], [shl, nw_l, 1], 64]]
                                    ],
                                    [
                                        while,
                                        ['and', ['>', cur0, 256], ['>', ['-', max_l, cur0], guard], ['<=', ['+', cur0, 32], max_l]],
                                        [
                                            'let-mv',
                                            [[seen, i64], [ok, b1]],
                                            [cas, i64, lp, 0, cur0, ['+', cur0, 32]],
                                            [
                                                'if',
                                                ok,
                                                [
                                                    'let',
                                                    [[tc_c, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0]]],
                                                    [xadd, i64, cp, 0, 31],
                                                    [
                                                        'if',
                                                        [
                                                            'and',
                                                            ['>', tc_c, efl],
                                                            ['>', ['+', cur0, 32], ['+', tc_c, 128]],
                                                            ['>', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0], efl]
                                                        ],
                                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, efl]
                                                    ],
                                                    [ret, cur0]
                                                ],
                                                ['set!', cur0, seen]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [tc_c, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0]],
                        [nw_s, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                        [efl, i64, ['if', ['>', nw_s, 32], [shl, nw_s, 1], 64]]
                    ],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[cur, i64, ['load-acq', i64, lp, 0]]],
                            [
                                while,
                                ['<', cur, max_l],
                                [
                                    'let-mv',
                                    [[seen, i64], [ok, b1]],
                                    [cas, i64, lp, 0, cur, ['+', cur, 1]],
                                    [
                                        'if',
                                        ok,
                                        [
                                            progn,
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['>', cur, ['+', tc_c, 128]],
                                                    ['>', tc_c, efl],
                                                    ['>', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0], efl]
                                                ],
                                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, efl]
                                            ],
                                            [ret, cur]
                                        ],
                                        ['set!', cur, seen]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['==', [call, "rt_acr_live_reclaim_all"], 0], ['>=', ['load-acq', i64, lp, 0], max_l]],
                                [ret, -1]
                            ]
                        ]
                    ]
                ],
                [ret, -1]
            ]
        ],
        [
            routine,
            "rt_acr_live_put",
            [[stc, i64], [flush_all, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [cp, ptr, ['i64->ptr', ['+', stc, 127592]]],
                    [lp, ptr, ['i64->ptr', ['sym-addr', "acr_live_actors"]]]
                ],
                [
                    'if',
                    ['!=', flush_all, 0],
                    [
                        'let',
                        [[tk, i64, [xchg, i64, cp, 0, 0]]],
                        [
                            'if',
                            ['>', tk, 0],
                            [
                                'let*',
                                [
                                    [prev_r, i64, [xadd, i64, lp, 0, ['-', 0, tk]]],
                                    [tc_c, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0]]
                                ],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['<=', ['-', prev_r, tk], [shr, tc_c, 1]],
                                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0], tc_c]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, tc_c]
                                ]
                            ]
                        ],
                        [ret]
                    ]
                ],
                [
                    'let*',
                    [
                        [max_l, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_max_live"]], 0]],
                        [guard, i64, ['*', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0], 96]],
                        [cur, i64, [load, i64, lp, 0]]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', ['load-acq', i64, cp, 0], 0],
                            ['or', ['<=', cur, 256], ['<=', ['-', max_l, cur], guard]]
                        ],
                        [
                            'let*',
                            [
                                [prev_r, i64, [xadd, i64, lp, 0, -1]],
                                [tc_c, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['<=', ['-', prev_r, 1], [shr, tc_c, 1]],
                                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0], tc_c]
                                ],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, tc_c]
                            ],
                            [ret]
                        ]
                    ],
                    [
                        'let',
                        [[cr, i64, ['+', [xadd, i64, cp, 0, 1], 1]]],
                        [
                            'if',
                            ['or', ['<', max_l, 1024], ['<=', ['-', max_l, [load, i64, lp, 0]], guard]],
                            [
                                'let',
                                [[tk, i64, [xchg, i64, cp, 0, 0]]],
                                [
                                    'if',
                                    ['>', tk, 0],
                                    [
                                        'let*',
                                        [
                                            [prev_r, i64, [xadd, i64, lp, 0, ['-', 0, tk]]],
                                            [tc_c, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0]]
                                        ],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['<=', ['-', prev_r, tk], [shr, tc_c, 1]],
                                                ['!=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0], tc_c]
                                            ],
                                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, tc_c]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['>=', cr, 64],
                                [
                                    'let-mv',
                                    [['_old', i64], [ok, b1]],
                                    [cas, i64, cp, 0, cr, ['-', cr, 32]],
                                    [
                                        'if',
                                        ok,
                                        [
                                            'let*',
                                            [
                                                [prev_r, i64, [xadd, i64, lp, 0, -32]],
                                                [tc_c, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0]]
                                            ],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['<=', ['-', prev_r, 32], [shr, tc_c, 1]],
                                                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0], tc_c]
                                                ],
                                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, tc_c]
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
    ].

%% Emit sticky peer worker selection helper for deep green spawners (kept under 150 LOC per def-).
% local
xa_acr_rt_abi_spawn_pick() ->
    [
        [
            routine,
            "rt_acr_spawn_pick_w",
            [[cur_w, i64], [nw, i64], [warr, i64], [my_idx, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[moff, i64, ['if', ['!=', cur_w, 0], 152, 56]], [s, i64, 0], [rp, i64, 0]],
                [
                    'if',
                    ['!=', cur_w, 0],
                    [
                        progn,
                        ['set!', rp, ['+', [load, i64, ['i64->ptr', cur_w], 48], 127568]],
                        [
                            'let*',
                            [
                                [st, i64, [load, i64, ['i64->ptr', rp], 0]],
                                ['rem', i64, ['and', st, 15]],
                                [sw, i64, ['and', [shr, st, 4], 255]]
                            ],
                            [
                                'if',
                                ['and', ['>', 'rem', 0], ['<', sw, nw], ['!=', sw, my_idx]],
                                [progn, [store, i64, ['i64->ptr', rp], 0, ['-', st, 1]], [ret, sw]]
                            ],
                            ['set!', s, [shr, st, 12]]
                        ]
                    ],
                    ['set!', s, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_rr_seed"]], 0, 1]]
                ],
                [
                    'let*',
                    [
                        [p2, b1, ['==', ['and', nw, ['-', nw, 1]], 0]],
                        [i1, i64, ['if', p2, ['and', s, ['-', nw, 1]], [urem, s, nw]]],
                        [h, i64, [shr, ['*', s, 2654435761], 16]],
                        [d, i64, ['+', 1, [urem, h, ['-', nw, 1]]]],
                        [i2, i64, ['if', p2, ['and', ['+', i1, d], ['-', nw, 1]], [urem, ['+', i1, d], nw]]],
                        [l1, i64, ['load-acq', i64, ['i64->ptr', ['+', warr, ['*', i1, 192]]], moff]],
                        [l2, i64, ['load-acq', i64, ['i64->ptr', ['+', warr, ['*', i2, 192]]], moff]],
                        [pick0, i64, ['if', ['<=', l1, l2], i1, i2]],
                        [
                            pick,
                            i64,
                            [
                                'if',
                                ['and', ['!=', cur_w, 0], ['==', pick0, my_idx]],
                                ['if', p2, ['and', ['+', pick0, 1], ['-', nw, 1]], [urem, ['+', pick0, 1], nw]],
                                pick0
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', rp, 0],
                        [store, i64, ['i64->ptr', rp], 0, ['or', [shl, ['+', s, 1], 12], ['or', [shl, pick, 4], 15]]]
                    ],
                    [ret, pick]
                ]
            ]
        ]
    ].

%% Assemble the actor spawn builtin with unchanged allocation and cleanup scopes.
% local
xa_acr_rt_abi_spawn() ->
    [[routine, "rt_acr_spawn", [[fn, val], [args, val]], '->', [val], ['if', ['==', ['tc-load', sandbox], 2], [progn, ['if', ['==', ['and', ['tc-load', 'caps-mask'], 32], 0], [tailcall, "rt_w2p_sb_cap_err_val"]], ['call-void', "rt_fatal_str", [data, "acr_d_msg_spawn_err"]], [ret, [nil]]]], ['if', ['!=', ['and', ['val->i64', fn], 7], 4], [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]], ['let', [[cur, i64, ['val->i64', args]]], [while, ['==', ['and', cur, 7], 1], ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]]], ['if', ['!=', cur, 7], [progn, ['call-void', "rt_err_expects", [data, "acr_d_spawn_list"], cur], [ret, [nil]]]]], ['if', ['!=', ['and', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0], 2], 0], [progn, ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', fn]], ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', args]]]], ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_inited"]], 0], 0], ['call-void', "rt_acr_ensure_sched"]], ['let*', [[fn_keep, val, fn], [args_keep, val, args], [live0, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0]], [lid, i64, ['if', ['>', live0, 256], [call, "rt_acr_alloc_lid"], [call, "rt_w2p_alloc_local_id"]]]], ['if', ['or', ['<=', lid, 0], ['u>=', lid, 4294967295]], [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_id_ovf"]], [ret, [nil]]]], ['let*', [[nid, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]], [raw_pid, i64, ['or', [shl, nid, 32], ['and', lid, 4294967295]]], [pid_p, i64, [call, "rt_alloc", 16]]], ['if', ['==', pid_p, 0], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]], [store, i64, ['i64->ptr', pid_p], 0, 4168], [store, i64, ['i64->ptr', pid_p], 8, raw_pid], ['let', [[pid_val, val, ['i64->val', ['or', pid_p, 5]]]], ['let-mv', [[stag, i64], [sw0, i64], [sw1, i64]], [call, "rt_acr_sarg_try_inline", args_keep], ['let*', [[amsg, i64, ['if', ['>=', stag, 0], stag, [call, "rt_acr_wire_encode", args_keep, 256]]], [cur_w, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]], [max_l, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_max_live"]], 0]], [prev_l, i64, 0]], ['if', ['and', ['<=', live0, 256], ['>', max_l, 384], ['>=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0], 256]], [progn, ['set!', prev_l, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, 1]], ['if', ['>=', prev_l, max_l], [progn, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1], ['set!', prev_l, [call, "rt_acr_live_take", cur_w, max_l]]]]], ['set!', prev_l, [call, "rt_acr_live_take", cur_w, max_l]]], ['if', ['<', prev_l, 0], [progn, ['if', ['u>', amsg, 15], ['call-void', "rt_acr_msg_free", amsg]], ['call-void', "rt_fatal_str", [data, "acr_d_msg_max_live"]], [ret, [nil]]]], ['let*', [[nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]], [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]], [widx, i64, ['if', ['!=', cur_w, 0], [load, i64, ['i64->ptr', cur_w], 72], 0]]], ['let', [[cdep_s, i64, 0]], ['if', ['!=', cur_w, 0], ['let', [[cl_ds0, i64, 0]], xa_acr_cl_owner_depth_form(cur_w, cl_ds0), ['set!', cdep_s, ['+', ['load-acq', i64, ['i64->ptr', cur_w], 152], cl_ds0]]]], ['if', ['and', ['>', nw, 1], ['or', ['==', cur_w, 0], ['>=', cdep_s, 64]]], ['set!', widx, [call, "rt_acr_spawn_pick_w", cur_w, nw, warr, widx]]]], ['let*', [[w, i64, ['+', warr, ['*', widx, 192]]], [stk_bytes, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_stack_bytes"]], 0]], [nur_bytes, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]], [slab, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0]], [stk, i64, 0], [tc, i64, 0], [ns0, i64, 0], [rb0, i64, 0]], ['if', ['and', ['==', slab, 0], ['>', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0], 0]], ['let', [[pk, i64, 0]], [while, ['<', pk, nw], ['let', [[pw, i64, ['+', warr, ['*', [urem, ['+', widx, pk], nw], 192]]]], ['if', ['>', ['load-acq', i64, ['i64->ptr', pw], 136], 0], ['let-mv', [[ptc, i64], [psb, i64], [pns, i64], [prb, i64]], [call, "rt_acr_pool_pop", pw, stk_bytes], ['if', ['!=', ptc, 0], [progn, ['set!', tc, ptc], ['set!', stk, psb], ['set!', ns0, pns], ['set!', rb0, prb], [break]]]]]], ['set!', pk, ['+', pk, 1]]]]], ['if', ['and', ['==', tc, 0], ['or', ['==', slab, 0], ['<=', prev_l, [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0]]]], ['let-mv', [[astk, i64], [atc, i64], [ans, i64], [arb, i64]], [call, "rt_acr_alloc_actor_region"], ['set!', stk, astk], ['set!', tc, atc], ['set!', ns0, ans], ['set!', rb0, arb], ['if', ['==', stk, 0], [progn, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1], ['if', ['u>', amsg, 15], ['call-void', "rt_acr_msg_free", amsg]], ['call-void', "rt_fatal_str", [data, "acr_d_msg_spawn_err"]], [ret, [nil]]]]]], ['if', ['==', slab, 0], [progn, ['set!', ns0, ['+', tc, 123008]], ['set!', rb0, ['+', ns0, nur_bytes]]], ['if', ['!=', [call, "rt_acr_fn_needs_tc", fn_keep], 0], [progn, ['set!', tc, [call, "rt_acr_tc_fresh"]], ['if', ['==', tc, 0], [progn, ['call-void', "rt_acr_free_actor_region", stk, 0, ns0, rb0, stk_bytes], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0, -1], ['if', ['u>', amsg, 15], ['call-void', "rt_acr_msg_free", amsg]], ['call-void', "rt_fatal_str", [data, "acr_d_msg_spawn_err"]], [ret, [nil]]]]]]], xa_acr_rt_abi_spawn_publish()]]]]]]]]].

%% Emit local and remote actor message delivery.
% local
xa_acr_rt_abi_send() ->
    [
        [
            routine,
            "rt_acr_send",
            [[pid, val], [msg, val]],
            '->',
            [val],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 32], 0]],
                [tailcall, "rt_w2p_sb_cap_err_val"]
            ],
            [
                'let',
                [[wp, i64, ['val->i64', pid]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wp, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wp, 5]], 0], 248], 72]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_not_pid"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [raw_pid, i64, [load, i64, ['i64->ptr', ['-', wp, 5]], 8]],
                        [dst_node, i64, [shr, raw_pid, 32]],
                        [dst_local, i64, ['and', raw_pid, 4294967295]],
                        [cur_tc, i64, ['tc-load', base]],
                        [cur_act, i64, [load, i64, ['i64->ptr', ['+', cur_tc, 122888]], 0]],
                        [mw, i64, ['val->i64', msg]]
                    ],
                    [
                        'if',
                        ['and', ['!=', cur_act, 0], ['==', dst_node, 0], ['==', ['and', mw, 7], 0], ['!=', dst_local, 1]],
                        [
                            'let*',
                            [
                                [cw0, i64, [load, i64, ['i64->ptr', ['+', cur_tc, 122896]], 0]],
                                [ac0, i64, [load, i64, ['i64->ptr', ['+', cur_tc, 122944]], 0]],
                                [
                                    ac0_ok,
                                    b1,
                                    [
                                        'and',
                                        ['!=', ac0, 0],
                                        ['==', [load, i64, ['i64->ptr', ['+', cur_tc, 122952]], 0], dst_local],
                                        ['!=', ['load-acq', i64, ['i64->ptr', ac0], 88], 0]
                                    ]
                                ],
                                [wc0, i64, ['if', ['and', ['not', ac0_ok], ['!=', cw0, 0]], [load, i64, ['i64->ptr', cw0], 104], 0]],
                                [
                                    hit,
                                    i64,
                                    [
                                        'if',
                                        ac0_ok,
                                        ac0,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', wc0, 0],
                                                ['==', [load, i64, ['i64->ptr', cw0], 112], dst_local],
                                                ['!=', ['load-acq', i64, ['i64->ptr', wc0], 88], 0]
                                            ],
                                            wc0,
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', hit, 0],
                                [
                                    'let',
                                    [[d0, i64, [call, "rt_acr_deliver_imm_fast", hit, mw, cw0]]],
                                    ['if', ['==', d0, -2], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                                    [
                                        'if',
                                        ['<', d0, 0],
                                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_mbox_full"]], [ret, [nil]]]
                                    ],
                                    [ret, msg]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', cur_act, 0],
                        [
                            progn,
                            [
                                'if',
                                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                                ['call-void', "rt_w2p_enter_multicore"]
                            ],
                            [call, "rt_acr_current_actor"]
                        ]
                    ],
                    [
                        'if',
                        ['!=', dst_node, 0],
                        [
                            'if',
                            ['!=', dst_node, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]],
                            [
                                impl,
                                ['acr-no-node', ['call-void', "rt_fatal_str", [data, "acr_d_node_msg_no_peer"]], [ret, [nil]]],
                                [portable, [tailcall, "rt_acr_node_send_remote", raw_pid, dst_node, msg]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[pair_buf, i64, ['ptr->i64', [alloca, 16]]], [imm, i64, 1], [enc, i64, 0]],
                        [
                            'if',
                            ['==', ['and', mw, 7], 0],
                            ['set!', enc, mw],
                            [
                                'let',
                                [[true_w, i64, ['val->i64', ['$alien:sym:true']]]],
                                [
                                    'if',
                                    ['or', ['==', ['and', mw, 7], 3], ['==', mw, 7], ['==', mw, true_w]],
                                    ['set!', enc, ['if', ['==', mw, true_w], 6, mw]],
                                    [
                                        progn,
                                        ['set!', imm, 0],
                                        [
                                            'if',
                                            ['==', ['and', mw, 7], 1],
                                            [
                                                'let',
                                                [
                                                    [cw, i64, [load, i64, ['i64->ptr', ['-', mw, 1]], 8]],
                                                    [dw, i64, [load, i64, ['i64->ptr', ['-', mw, 1]], 16]]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        'and',
                                                        ['or', ['==', ['and', cw, 7], 0], ['==', ['and', cw, 7], 3], ['==', cw, 7], ['==', cw, true_w]],
                                                        ['or', ['==', ['and', dw, 7], 0], ['==', ['and', dw, 7], 3], ['==', dw, 7], ['==', dw, true_w]]
                                                    ],
                                                    [
                                                        progn,
                                                        [store, i64, ['i64->ptr', pair_buf], 0, ['if', ['==', cw, true_w], 6, cw]],
                                                        [store, i64, ['i64->ptr', pair_buf], 8, ['if', ['==', dw, true_w], 6, dw]],
                                                        ['set!', imm, 2],
                                                        ['set!', enc, pair_buf]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['if', ['==', imm, 0], ['set!', enc, [call, "rt_acr_wire_encode", msg, 256]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[is_main, b1, ['==', dst_local, 1]]],
                            [
                                'if',
                                ['and', ['not', is_main], ['!=', cur_act, 0]],
                                [
                                    'let',
                                    [[ac0, i64, [load, i64, ['i64->ptr', ['+', cur_tc, 122944]], 0]]],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', ac0, 0],
                                            ['==', [load, i64, ['i64->ptr', ['+', cur_tc, 122952]], 0], dst_local],
                                            ['!=', ['load-acq', i64, ['i64->ptr', ac0], 88], 0]
                                        ],
                                        [
                                            'let',
                                            [
                                                [
                                                    d0,
                                                    i64,
                                                    [
                                                        'if',
                                                        ['==', imm, 1],
                                                        [call, "rt_acr_deliver_imm_fast", ac0, enc, [load, i64, ['i64->ptr', ['+', cur_tc, 122896]], 0]],
                                                        [call, "rt_acr_deliver_msg", ac0, enc, imm]
                                                    ]
                                                ]
                                            ],
                                            ['if', ['and', ['<=', d0, 0], ['==', imm, 0]], ['call-void', "rt_acr_msg_free", enc]],
                                            ['if', ['==', d0, -2], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                                            [
                                                'if',
                                                ['<', d0, 0],
                                                [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_mbox_full"]], [ret, [nil]]]
                                            ],
                                            [ret, msg]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [
                                        cur_w,
                                        i64,
                                        [
                                            'if',
                                            ['and', ['not', is_main], ['!=', cur_act, 0]],
                                            [load, i64, ['i64->ptr', ['+', cur_tc, 122896]], 0],
                                            0
                                        ]
                                    ],
                                    [wc, i64, ['if', ['!=', cur_w, 0], [load, i64, ['i64->ptr', cur_w], 104], 0]],
                                    [
                                        wc_hit,
                                        b1,
                                        [
                                            'and',
                                            ['!=', wc, 0],
                                            ['==', [load, i64, ['i64->ptr', cur_w], 112], dst_local],
                                            ['!=', ['load-acq', i64, ['i64->ptr', wc], 88], 0]
                                        ]
                                    ],
                                    [
                                        stc,
                                        i64,
                                        ['if', ['and', ['!=', cur_w, 0], ['not', wc_hit]], [load, i64, ['i64->ptr', cur_w], 48], 0]
                                    ],
                                    [sc, i64, ['if', ['!=', stc, 0], [load, i64, ['i64->ptr', ['+', stc, 127536]], 0], 0]],
                                    [
                                        sc_hit,
                                        b1,
                                        [
                                            'and',
                                            ['!=', sc, 0],
                                            ['==', [load, i64, ['i64->ptr', ['+', stc, 127544]], 0], dst_local],
                                            ['!=', ['load-acq', i64, ['i64->ptr', sc], 88], 0]
                                        ]
                                    ],
                                    [cache_hit, b1, ['or', wc_hit, sc_hit]],
                                    [
                                        act,
                                        i64,
                                        [
                                            'if',
                                            is_main,
                                            ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_main_act"]], 0],
                                            ['if', wc_hit, wc, ['if', sc_hit, sc, [call, "rt_acr_tbl_lookup", dst_local]]]
                                        ]
                                    ],
                                    [dres, i64, 0]
                                ],
                                [
                                    'if',
                                    ['!=', act, 0],
                                    [
                                        progn,
                                        [
                                            'if',
                                            is_main,
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['and', ['==', imm, 1], ['!=', cur_act, 0]],
                                                    ['set!', dres, [call, "rt_acr_mlane_push", act, enc]]
                                                ],
                                                ['if', ['==', dres, 0], ['set!', dres, [call, "rt_acr_deliver_msg", act, enc, imm]]]
                                            ],
                                            ['set!', dres, [call, "rt_acr_deliver_msg", act, enc, imm]]
                                        ],
                                        [
                                            'if',
                                            ['and', ['not', is_main], ['not', cache_hit]],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['!=', cur_w, 0],
                                                    ['==', [load, i64, ['i64->ptr', ['+', cur_tc, 122944]], 0], 0],
                                                    [
                                                        '>',
                                                        [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0],
                                                        [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0]
                                                    ]
                                                ],
                                                [
                                                    'let',
                                                    [[lmp, i64, ['+', [load, i64, ['i64->ptr', cur_w], 48], 127584]]],
                                                    [
                                                        'if',
                                                        ['==', [load, i64, ['i64->ptr', lmp], 0], dst_local],
                                                        ['call-void', "rt_acr_wsc_set", cur_w, act, dst_local],
                                                        [progn, [store, i64, ['i64->ptr', lmp], 0, dst_local], ['call-void', "rt_acr_desc_release", act]]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', cur_act, 0],
                                                    [
                                                        'let',
                                                        [[old_ac, i64, [load, i64, ['i64->ptr', ['+', cur_tc, 122944]], 0]]],
                                                        [store, i64, ['i64->ptr', ['+', cur_tc, 122944]], 0, act],
                                                        [store, i64, ['i64->ptr', ['+', cur_tc, 122952]], 0, dst_local],
                                                        ['if', ['!=', old_ac, 0], ['call-void', "rt_acr_desc_release", old_ac]]
                                                    ],
                                                    ['call-void', "rt_acr_desc_release", act]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', ['and', ['<=', dres, 0], ['==', imm, 0]], ['call-void', "rt_acr_msg_free", enc]],
                                ['if', ['==', dres, -2], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                                [
                                    'if',
                                    ['<', dres, 0],
                                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_mbox_full"]], [ret, [nil]]]
                                ],
                                [ret, msg]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit packed-vector detachment and page-move accounting.
% local
xa_acr_rt_abi_move_detach() ->
    [
        [
            routine,
            "rt_acr_mv_detach",
            [[msg, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[mw, i64, ['val->i64', msg]]],
                ['if', ['!=', ['and', mw, 7], 5], [ret, 0]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', mw, 5]],
                        [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                        [sub, i64, ['and', hdr, 255]],
                        [totb, i64, [shr, hdr, 8]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['and', ['!=', sub, 136], ['!=', sub, 56]],
                            ['u<', totb, 65536],
                            ['u>', totb, 268435472],
                            ['!=', totb, ['+', 16, [shl, [load, i64, ['i64->ptr', obj], 8], 3]]]
                        ],
                        [ret, 0]
                    ],
                    [
                        'let',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [os, i64, ['tc-load', 'old-start']],
                            [ob, i64, ['tc-load', 'old-bump']]
                        ],
                        [
                            'if',
                            [
                                'not',
                                [
                                    'or',
                                    ['and', ['!=', ns, 0], ['u>=', obj, ns], ['u<=', ['+', obj, totb], ne]],
                                    ['and', ['!=', os, 0], ['u>=', obj, os], ['u<=', ['+', obj, totb], ob]]
                                ]
                            ],
                            [ret, 0]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [
                                a,
                                i64,
                                ['if', ['==', ['arch-id'], 1], ['and', ['+', obj, 16399], -16384], ['and', ['+', obj, 4111], -4096]]
                            ],
                            [
                                b,
                                i64,
                                ['if', ['==', ['arch-id'], 1], ['and', ['+', obj, totb], -16384], ['and', ['+', obj, totb], -4096]]
                            ],
                            [len, i64, ['-', b, a]],
                            [h, i64, ['-', a, obj]],
                            [tl, i64, ['-', ['+', obj, totb], b]],
                            [tok, i64, [call, "rt_w2p_msg_alloc", ['+', 40, ['+', h, tl]]]],
                            [os, i64, ['tc-load', 'old-start']],
                            [
                                pinned,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', os, 0],
                                        ['u>=', obj, os],
                                        ['u<=', ['+', obj, totb], ['tc-load', 'old-bump']],
                                        ['==', ['and', ['tc-load', 'old-alt-start'], 1], 0]
                                    ],
                                    0,
                                    1
                                ]
                            ]
                        ],
                        ['if', ['==', tok, 0], [ret, 0]],
                        [
                            'let',
                            [[pg, i64, -1]],
                            [
                                impl,
                                [
                                    'x86-64',
                                    [
                                        'if',
                                        ['==', [call, "rt_acr_pagesz"], 4096],
                                        [
                                            'if',
                                            ['!=', [call, "rt_acr_mv_pin_ok", pinned], 0],
                                            ['set!', pg, [call, "rt_acr_sys_mremap", a, len, len, 5, 0]]
                                        ]
                                    ]
                                ],
                                [portable, ['set!', pg, -1]]
                            ],
                            [
                                'if',
                                ['or', ['<=', pg, 0], ['u>', pg, -4096], ['!=', ['and', pg, 4095], 0]],
                                [
                                    progn,
                                    ['set!', pg, [sys, mmap, 0, len, 3, 34, -1, 0]],
                                    [
                                        'if',
                                        ['or', ['<=', pg, 0], ['u>', pg, -4096]],
                                        [progn, ['call-void', "rt_w2p_msg_free", tok], [ret, 0]]
                                    ],
                                    [memcpy, ['i64->ptr', pg], ['i64->ptr', a], len],
                                    ['call-void', "rt_acr_madvise_inward", a, b]
                                ],
                                [
                                    'if',
                                    ['and', ['!=', os, 0], ['u>=', obj, os], ['u<=', ['+', obj, totb], ['tc-load', 'old-bump']]],
                                    [store, i64, ['i64->ptr', ['+', ['tc-load', base], 184]], 0, 1]
                                ]
                            ],
                            [memcpy, ['i64->ptr', ['+', tok, 64]], ['i64->ptr', obj], h],
                            [memcpy, ['i64->ptr', ['+', ['+', tok, 64], h]], ['i64->ptr', b], tl],
                            [store, i64, ['i64->ptr', obj], 0, ['or', 4096, sub]],
                            [store, i64, ['i64->ptr', obj], 8, 0],
                            [store, i64, ['i64->ptr', obj], 16, ['or', [shl, ['-', totb, 16], 8], 16]],
                            [store, i64, ['i64->ptr', tok], 16, [shl, 1, 57]],
                            [store, i64, ['i64->ptr', tok], 24, pg],
                            [store, i64, ['i64->ptr', tok], 32, len],
                            [store, i64, ['i64->ptr', tok], 40, h],
                            [store, i64, ['i64->ptr', tok], 48, tl],
                            [store, i64, ['i64->ptr', tok], 56, totb],
                            [ret, tok]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_mv_drop",
            [[m, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[pg, i64, [load, i64, ['i64->ptr', m], 24]]],
                ['if', ['!=', pg, 0], ['sys-void', munmap, pg, [load, i64, ['i64->ptr', m], 32]]]
            ],
            [tailcall, "rt_w2p_msg_free", m]
        ],
        [
            routine,
            "rt_acr_mv_pin_ok",
            [[pinned, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', pinned, 0], [ret, 1]],
            ['if', ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_mv_pin_budget"]], 0], 0], [ret, 0]],
            [ret, ['if', ['>', [xadd, i64, ['i64->ptr', ['sym-addr', "acr_mv_pin_budget"]], 0, -1], 0], 1, 0]]
        ]
    ].

%% Emit the old-generation allocation path for adopting packed vectors.
% local
xa_acr_rt_abi_move_old_space() ->
    [
        [
            routine,
            "rt_acr_mv_old_bump",
            [[sz0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', sz0, 536870912], [ret, 0]],
            [
                'let*',
                [
                    [sz, i64, ['if', ['<=', sz0, 0], 8, ['and', ['+', sz0, 7], -8]]],
                    [mcap, i64, [call, "rt_w1s_max_heap_cap"]],
                    [os, i64, ['tc-load', 'old-start']]
                ],
                ['if', ['and', ['>', mcap, 0], ['u>', sz, mcap]], [ret, 0]],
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
                            ['if', ['==', [call, "rt_w1s_old_try_init", isz], 0], [ret, 0]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[ob, i64, ['tc-load', 'old-bump']], [oe, i64, ['tc-load', 'old-end']]],
                    [
                        'if',
                        ['u>', ['+', ob, sz], oe],
                        [
                            'let*',
                            [
                                [tc, i64, ['tc-load', base]],
                                [os1, i64, ['tc-load', 'old-start']],
                                [ns, i64, ['tc-load', 'nursery-start']],
                                [cur_hp, i64, ['hp-get']],
                                [used_n, i64, ['if', ['and', ['!=', ns, 0], ['u>=', cur_hp, ns]], ['-', cur_hp, ns], 0]],
                                [old_used, i64, ['if', ['u>=', ob, os1], ['-', ob, os1], 0]],
                                [need0, i64, ['+', ['+', ['+', old_used, used_n], sz], 4096]],
                                [min_sz, i64, ['and', ['+', need0, 4095], -4096]]
                            ],
                            ['if', ['u>', min_sz, 4294967296], [ret, 0]],
                            [
                                'if',
                                ['or', ['==', ['and', ['tc-load', 'old-alt-start'], 1], 0], ['u>', min_sz, 1073741824]],
                                [
                                    'let',
                                    [[pm, i64, [sys, mmap, 0, min_sz, 3, 34, -1, 0]]],
                                    ['if', ['or', ['<=', pm, 0], ['u>', pm, -4096]], [ret, 0]],
                                    ['sys-void', munmap, pm, min_sz]
                                ]
                            ],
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
                                            ['if', ['u>', used, mlft], [progn, [store, i64, ['i64->ptr', ['+', tc, 336]], 0, 0], [ret, 0]]],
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
                            ['if', ['or', ['==', ['tc-load', 'old-start'], 0], ['u>', ['+', ob, sz], oe]], [ret, 0]]
                        ]
                    ],
                    ['tc-store', 'old-bump', ['+', ob, sz]],
                    ['tc-store', 'gc-bytes-alloc', ['+', ['tc-load', 'gc-bytes-alloc'], sz]],
                    [ret, ob]
                ]
            ]
        ]
    ].

%% Emit packed-vector adoption and linear send.
% local
xa_acr_rt_abi_move_adopt() ->
    [
        [
            routine,
            "rt_acr_mv_adopt",
            [[m, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [pg, i64, [load, i64, ['i64->ptr', m], 24]],
                    [len, i64, [load, i64, ['i64->ptr', m], 32]],
                    [h, i64, [load, i64, ['i64->ptr', m], 40]],
                    [tl, i64, [load, i64, ['i64->ptr', m], 48]],
                    [totb, i64, [load, i64, ['i64->ptr', m], 56]],
                    [al, i64, ['if', ['u>=', totb, 4194304], 2097152, ['if', ['==', ['arch-id'], 1], 16384, 4096]]],
                    [sz, i64, ['+', totb, al]]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, pg],
                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, len],
                [store, i64, ['i64->ptr', ['+', tc, 65504]], 0, m],
                [store, i64, ['i64->ptr', ['+', tc, 65512]], 0, [load, i64, ['i64->ptr', m], 8]],
                [
                    'let',
                    [[p, i64, [call, "rt_acr_mv_old_bump", sz]]],
                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 65504]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 65512]], 0, 0],
                    [
                        'if',
                        ['==', p, 0],
                        [progn, ['call-void', "rt_acr_mv_drop", m], ['call-void', "rt_gc_oom"], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [
                            [q2, i64, ['+', p, ['and', ['-', ['-', pg, h], p], ['-', al, 1]]]],
                            [dst, i64, ['+', q2, h]],
                            [gap, i64, ['-', q2, p]],
                            [tail, i64, ['-', ['+', p, sz], ['+', q2, totb]]]
                        ],
                        ['if', ['!=', gap, 0], [store, i64, ['i64->ptr', p], 0, ['or', [shl, gap, 8], 16]]],
                        ['if', ['!=', tail, 0], [store, i64, ['i64->ptr', ['+', q2, totb]], 0, ['or', [shl, tail, 8], 16]]],
                        [
                            'let*',
                            [
                                [psz, i64, [call, "rt_acr_pagesz"]],
                                [
                                    rc,
                                    i64,
                                    [
                                        'if',
                                        ['or', ['==', psz, 0], ['!=', ['and', ['or', dst, len], ['-', psz, 1]], 0]],
                                        -22,
                                        [
                                            'if',
                                            ['==', [call, "rt_acr_mv_pin_ok", ['and', ['tc-load', 'old-alt-start'], 1]], 0],
                                            -22,
                                            [call, "rt_acr_sys_mremap", pg, len, len, 3, dst]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', rc, dst],
                                [progn, [store, i64, ['i64->ptr', ['+', tc, 184]], 0, 1], [store, i64, ['i64->ptr', m], 24, 0]],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['and', ['!=', rc, -22], ['!=', rc, -1], ['!=', rc, -38], ['!=', rc, -13]],
                                        [
                                            'let',
                                            [[rr, i64, [sys, mmap, dst, len, 3, 1048610, -1, 0]]],
                                            [store, i64, ['i64->ptr', ['+', tc, 184]], 0, 1],
                                            [
                                                'if',
                                                ['!=', rr, dst],
                                                [
                                                    progn,
                                                    ['if', ['and', ['>', rr, 0], ['u<=', rr, -4096]], ['sys-void', munmap, rr, len]],
                                                    [
                                                        'if',
                                                        ['!=', ['and', ['tc-load', 'old-alt-start'], 1], 0],
                                                        ['call-void', "rt_w1s_ring_leave", ['tc-load', 'old-start'], ['tc-load', 'old-end']]
                                                    ],
                                                    ['call-void', "rt_acr_mv_drop", m],
                                                    [
                                                        'if',
                                                        ['or', ['==', rc, -12], ['==', rr, -12]],
                                                        ['call-void', "rt_gc_oom"],
                                                        ['call-void', "rt_fatal_str", [data, "acr_d_msg_mv_remap"]]
                                                    ],
                                                    [ret, [nil]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [memcpy, ['i64->ptr', dst], ['i64->ptr', pg], len]
                                ]
                            ]
                        ],
                        [memcpy, ['i64->ptr', q2], ['i64->ptr', ['+', m, 64]], h],
                        [memcpy, ['i64->ptr', ['+', dst, len]], ['i64->ptr', ['+', ['+', m, 64], h]], tl],
                        ['call-void', "rt_acr_mv_drop", m],
                        [ret, ['i64->val', ['or', q2, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_send_move",
            [[pid, val], [msg, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[wp, i64, ['val->i64', pid]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wp, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wp, 5]], 0], 248], 72]
                    ],
                    [tailcall, "rt_acr_send", pid, msg]
                ],
                [
                    'let*',
                    [
                        [raw_pid, i64, [load, i64, ['i64->ptr', ['-', wp, 5]], 8]],
                        [dst_node, i64, [shr, raw_pid, 32]],
                        [my_node, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                    ],
                    ['if', ['and', ['!=', dst_node, my_node], ['!=', dst_node, 0]], [tailcall, "rt_acr_send", pid, msg]],
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                        ['call-void', "rt_w2p_enter_multicore"]
                    ],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['tc-load', base]], 122888], 0],
                        [call, "rt_acr_current_actor"]
                    ],
                    [
                        'let',
                        [[tok, i64, [call, "rt_acr_mv_detach", msg]]],
                        ['if', ['==', tok, 0], [tailcall, "rt_acr_send", pid, msg]],
                        [
                            'let*',
                            [
                                [dst_local, i64, ['and', raw_pid, 4294967295]],
                                [is_main, b1, ['==', dst_local, 1]],
                                [
                                    act,
                                    i64,
                                    [
                                        'if',
                                        is_main,
                                        ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_main_act"]], 0],
                                        [call, "rt_acr_tbl_lookup", dst_local]
                                    ]
                                ],
                                [dres, i64, 0]
                            ],
                            [
                                'if',
                                ['!=', act, 0],
                                [
                                    progn,
                                    ['set!', dres, [call, "rt_acr_deliver_msg", act, tok, 0]],
                                    ['if', ['not', is_main], ['call-void', "rt_acr_desc_release", act]]
                                ]
                            ],
                            ['if', ['<=', dres, 0], ['call-void', "rt_acr_mv_drop", tok]],
                            ['if', ['==', dres, -2], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                            [
                                'if',
                                ['<', dres, 0],
                                [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_mbox_full"]], [ret, [nil]]]
                            ],
                            [ret, msg]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit packed-vector receive wrappers and the plain receive fast path.
% local
xa_acr_rt_abi_recv() ->
    [[routine, "rt_acr_recv_vec_kind", [[ms, val], [sub, i64]], '->', [val], ['call-void', "rt_w1s_chk_cap", 32], ['let', [[wm, i64, ['val->i64', ms]], [v, val, [nil]]], ['if', ['!=', ['and', wm, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]], ['if', ['<', wm, 0], ['set!', v, [call, "rt_acr_recv"]], ['let', [[r, val, [call, "rt_acr_recv_timeout", ms]]], ['if', ['==', ['val->i64', r], 7], [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_mv_timeout"]], [ret, [nil]]]], ['set!', v, [load, val, ['i64->ptr', ['-', ['val->i64', r], 1]], 16]]]], ['let', [[vw, i64, ['val->i64', v]]], ['if', ['or', ['!=', ['and', vw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ['-', vw, 5]], 0], 255], sub]], [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_mv_kind"]], [ret, [nil]]]], [ret, v]]]], [routine, "rt_acr_recv_i64_vec", [[ms, val]], '->', [val], [tailcall, "rt_acr_recv_vec_kind", ms, 136]], [routine, "rt_acr_recv_f64_vec", [[ms, val]], '->', [val], [tailcall, "rt_acr_recv_vec_kind", ms, 56]], [routine, "rt_acr_recv_slow", nil, '->', [val], ['let-mv', [[mv, val], [ok, i64]], [call, "rt_acr_recv_mbox_impl", -1], [ret, mv]]], [routine, "rt_acr_recv_pbatch", nil, '->', [val], ['let', [[act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]], xa_acr_links_recv_pbatch_form(nil), [tailcall, "rt_acr_recv_slow"]]], [routine, "rt_acr_recv", nil, '->', [val], ['if', ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 32], 0]], [tailcall, "rt_w2p_sb_cap_err_val"]], ['let', [[tc, i64, ['tc-load', base]]], [impl, ['acr-no-recv-stash', [progn]], [portable, ['let', [[chk_st, i64, 0]], [impl, ['acr-open-stash', ['set!', chk_st, 1]], [portable, ['set!', chk_st, [load, i64, ['i64->ptr', ['+', tc, 122968]], 0]]]], ['if', ['!=', chk_st, 0], ['let', [[st, val, ['tc-load', 'root-stash']]], ['if', ['==', ['and', ['val->i64', st], 7], 1], ['let', [[hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', st], 1]], 8]], [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', st], 1]], 16]]], ['if', ['!=', ['and', ['val->i64', hd], 7], 1], [tailcall, "rt_w2p_err_type_val"]], ['tc-store', 'root-stash', tl], [ret, [load, val, ['i64->ptr', ['-', ['val->i64', hd], 1]], 8]]]]]]]]], ['let', [[act, i64, [load, i64, ['i64->ptr', ['+', tc, 122888]], 0]]], ['if', ['and', ['!=', act, 0], ['!=', ['load-acq', i64, ['i64->ptr', act], 192], 2]], [progn, ['let', [[hw, i64, [load, i64, ['i64->ptr', ['+', tc, 122960]], 0]]], ['if', ['!=', hw, 0], ['let', [[word, i64, ['xor', hw, 3]]], ['store-rel', i64, ['i64->ptr', ['+', tc, 122960]], 0, 0], ['if', ['==', ['and', word, 7], 0], [ret, ['i64->val', word]]], ['if', ['==', ['and', word, 7], 2], [ret, [call, "rt_acr_decode_local_down", word]]], [ret, ['if', ['==', word, 6], ['$alien:sym:true'], ['i64->val', word]]]]]], ['if', ['!=', [load, i64, ['i64->ptr', act], 232], 0], [tailcall, "rt_acr_recv_pbatch"]], ['if', ['<=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0], [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0]], ['let', [[mlk, i64, ['+', act, 64]]], ['if', ['!=', [xchg, i64, ['i64->ptr', mlk], 0, 1], 0], ['call-void', "rt_spin_lock", mlk]], ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2], [progn, ['store-rel', i64, ['i64->ptr', mlk], 0, 0], [tailcall, "rt_acr_recv_slow"]]], ['let', [[iw, i64, [load, i64, ['i64->ptr', act], 200]]], ['if', ['!=', iw, 0], ['let', [[word, i64, ['xor', iw, 3]]], [store, i64, ['i64->ptr', act], 200, 0], [store, i64, ['i64->ptr', act], 168, ['-', [load, i64, ['i64->ptr', act], 168], 1]], ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['if', ['==', ['and', word, 7], 0], [ret, ['i64->val', word]]], ['if', ['==', ['and', word, 7], 2], [ret, [call, "rt_acr_decode_local_down", word]]], [ret, ['if', ['==', word, 6], ['$alien:sym:true'], ['i64->val', word]]]]]], ['if', ['and', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_glane_any"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', act], 152], 0]], [progn, ['store-rel', i64, ['i64->ptr', mlk], 0, 0], [tailcall, "rt_acr_recv_slow"]]], ['if', ['==', [load, i64, ['i64->ptr', act], 72], 0], ['let', [[w, i64, [load, i64, ['i64->ptr', ['+', tc, 122896]], 0]]], ['if', ['and', ['!=', w, 0], ['<', [load, i64, ['i64->ptr', w], 120], 64], ['!=', ['load-acq', i64, ['i64->ptr', w], 80], 0]], ['let', [[next, i64, [xchg, i64, ['i64->ptr', w], 80, 0]]], ['if', ['!=', next, 0], ['let', [[nsp, i64, [load, i64, ['i64->ptr', next], 24]], [ntc, i64, [load, i64, ['i64->ptr', next], 32]]], ['if', ['and', ['!=', nsp, 0], ['!=', ntc, 0]], ['let', [[streak, i64, [load, i64, ['i64->ptr', w], 120]]], ['store-rel', i64, ['i64->ptr', act], 16, 4], [store, i64, ['i64->ptr', ['+', ntc, 122896]], 0, w], [store, i64, ['i64->ptr', next], 16, 1], [store, i64, ['i64->ptr', ['+', ntc, 122912]], 0, 0], [store, i64, ['i64->ptr', ['+', ntc, 122928]], 0, 0], ['if', ['==', ['load-acq', i64, ['i64->ptr', next], 192], 2], [store, i64, ['i64->ptr', ['+', ntc, 122880]], 0, 0]], [store, i64, ['i64->ptr', w], 88, next], [store, i64, ['i64->ptr', w], 96, act], [store, i64, ['i64->ptr', w], 120, ['+', streak, 1]], ['call-void', "rt_acr_ctx_switch", ['+', act, 24], nsp, ntc], ['let*', [[tc2, i64, ['tc-load', base]], [w2, i64, [load, i64, ['i64->ptr', ['+', tc2, 122896]], 0]]], ['if', ['!=', w2, 0], ['let', [[prev, i64, [load, i64, ['i64->ptr', w2], 96]]], ['if', ['!=', prev, 0], [progn, [store, i64, ['i64->ptr', w2], 96, 0], ['store-rel', i64, ['i64->ptr', prev], 64, 0]]]]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', act], 192], 2], ['let', [[hw2, i64, [load, i64, ['i64->ptr', ['+', tc2, 122960]], 0]]], ['if', ['!=', hw2, 0], ['let', [[word2, i64, ['xor', hw2, 3]]], ['store-rel', i64, ['i64->ptr', ['+', tc2, 122960]], 0, 0], ['if', ['==', ['and', word2, 7], 0], [ret, ['i64->val', word2]]], ['if', ['==', ['and', word2, 7], 2], [ret, [call, "rt_acr_decode_local_down", word2]]], [ret, ['if', ['==', word2, 6], ['$alien:sym:true'], ['i64->val', word2]]]]]]]], [tailcall, "rt_acr_recv_slow"]], ['store-rel', i64, ['i64->ptr', w], 80, next]]]]]]]], ['store-rel', i64, ['i64->ptr', mlk], 0, 0]]]]]], [tailcall, "rt_acr_recv_slow"]]]].

%% Emit timed receive and raw mailbox receive entrypoints.
% local
xa_acr_rt_abi_recv_timeout() ->
    [
        [
            routine,
            "rt_acr_recv_timeout",
            [[ms, val]],
            '->',
            [val],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 32], 0]],
                [tailcall, "rt_w2p_sb_cap_err_val"]
            ],
            [
                'let',
                [[wm, i64, ['val->i64', ms]]],
                ['if', ['!=', ['and', wm, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    impl,
                    ['acr-no-recv-stash', [progn]],
                    [
                        portable,
                        [
                            'let',
                            [[chk_st, i64, 0]],
                            [
                                impl,
                                ['acr-open-stash', ['set!', chk_st, 1]],
                                [portable, ['set!', chk_st, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122968]], 0]]]
                            ],
                            [
                                'if',
                                ['!=', chk_st, 0],
                                [
                                    'let',
                                    [[st, val, ['tc-load', 'root-stash']]],
                                    [
                                        'if',
                                        ['==', ['and', ['val->i64', st], 7], 1],
                                        [
                                            'let*',
                                            [
                                                [env, val, [load, val, ['i64->ptr', ['-', ['val->i64', st], 1]], 8]],
                                                [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', st], 1]], 16]]
                                            ],
                                            ['if', ['!=', ['and', ['val->i64', env], 7], 1], [tailcall, "rt_w2p_err_type_val"]],
                                            ['tc-store', 'root-stash', tl],
                                            [
                                                'let*',
                                                [
                                                    [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', env], 1]], 8]],
                                                    [ok_s, val, [call, "rt_b_string_to_symbol", [data, "acr_d_sym_ok"]]]
                                                ],
                                                [ret, [call, "rt_b_cons", ok_s, hd]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [[m, i64, [sar, wm, 3]], [mc, i64, ['if', ['>', m, 4611686018427], 4611686018427, m]], [dl, i64, 0]],
                    [
                        'if',
                        ['>', m, 0],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0], 0],
                            ['set!', dl, ['-', -2, ['*', mc, 1000000]]],
                            [
                                'let-mv',
                                [[mv0, val], [ok0, i64]],
                                [call, "rt_acr_recv_mbox_impl", 0],
                                ['if', ['!=', ok0, 0], [tailcall, "rt_acr_ok_cons", mv0]],
                                [
                                    'let',
                                    [[now, i64, [call, "rt_acr_now_ns"]]],
                                    ['if', ['>=', now, 0], ['set!', dl, [call, "rt_acr_dl_after", now, ['*', mc, 1000000]]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let-mv',
                        [[mv, val], [ok, i64]],
                        [call, "rt_acr_recv_mbox_impl", dl],
                        ['if', ['==', ok, 0], [ret, [nil]]],
                        [tailcall, "rt_acr_ok_cons", mv]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_ok_cons",
            [[msg, val]],
            '->',
            [val],
            [
                'let',
                [[msg_keep, val, msg], [ok_w, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sym_ok"]], 0]]],
                [
                    'if',
                    ['==', ok_w, 0],
                    [
                        progn,
                        ['set!', ok_w, ['val->i64', [call, "rt_b_string_to_symbol", [data, "acr_d_sym_ok"]]]],
                        [
                            'if',
                            ['==', ['and', ok_w, 7], 3],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_sym_ok"]], 0, ok_w]
                        ]
                    ]
                ],
                [ret, [call, "rt_b_cons", ['i64->val', ok_w], msg_keep]]
            ]
        ],
        [
            routine,
            "rt_acr_recv_deadline",
            [[ms, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 32], 0]],
                [tailcall, "rt_w2p_sb_cap_err_val"]
            ],
            [
                'let',
                [[wm, i64, ['val->i64', ms]]],
                ['if', ['==', wm, 7], [ret, ['i64->val', -8]]],
                ['if', ['!=', ['and', wm, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[m, i64, [sar, wm, 3]]],
                    ['if', ['<=', m, 0], [ret, ['i64->val', 0]]],
                    [
                        'let',
                        [[mc, i64, ['if', ['>', m, 1000000000], 1000000000, m]], [now, i64, [call, "rt_acr_now_ns"]]],
                        ['if', ['<', now, 0], [ret, ['i64->val', 0]]],
                        [
                            'let*',
                            [[dl, i64, ['+', now, ['*', mc, 1000000]]], [mx, i64, 1152921504606846975]],
                            [ret, ['fix-word', [shl, ['if', ['u>', dl, mx], mx, dl], 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_recv_mbox_raw",
            [[dl, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[wd, i64, ['val->i64', dl]]],
                ['if', ['!=', ['and', wd, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[mv, val], [ok, i64]],
                    [call, "rt_acr_recv_mbox_impl", ['if', ['<', wd, 0], -1, [sar, wd, 3]]],
                    ['if', ['==', ok, 0], [ret, [nil]]],
                    [tailcall, "rt_acr_ok_cons", mv]
                ]
            ]
        ]
    ].

%% Emit local and remote actor monitoring.
% local
xa_acr_rt_abi_monitor() ->
    [
        [
            routine,
            "rt_acr_monitor",
            [[pid, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[wp, i64, ['val->i64', pid]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wp, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wp, 5]], 0], 248], 72]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_not_pid"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                    ['call-void', "rt_w2p_enter_multicore"]
                ],
                [
                    'let*',
                    [
                        [tc0, i64, ['tc-load', base]],
                        [self_act0, i64, [load, i64, ['i64->ptr', ['+', tc0, 122888]], 0]],
                        [self_act, i64, ['if', ['!=', self_act0, 0], self_act0, [call, "rt_acr_current_actor"]]],
                        [raw_pid, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', pid], 5]], 8]],
                        [dst_node, i64, [shr, raw_pid, 32]],
                        [dst_local, i64, ['and', raw_pid, 4294967295]],
                        [my_node, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                    ],
                    [
                        'if',
                        ['or', ['==', dst_node, my_node], ['==', dst_node, 0]],
                        [
                            progn,
                            [
                                'let*',
                                [
                                    [cur_w, i64, [load, i64, ['i64->ptr', ['+', tc0, 122896]], 0]],
                                    [cached, i64, ['if', ['!=', cur_w, 0], [load, i64, ['i64->ptr', cur_w], 104], 0]],
                                    [
                                        cache_hit,
                                        b1,
                                        [
                                            'and',
                                            ['!=', cached, 0],
                                            ['==', [load, i64, ['i64->ptr', cur_w], 112], dst_local],
                                            ['!=', ['load-acq', i64, ['i64->ptr', cached], 88], 0]
                                        ]
                                    ],
                                    [target, i64, ['if', cache_hit, cached, [call, "rt_acr_tbl_lookup", dst_local]]]
                                ],
                                [
                                    'if',
                                    ['!=', target, 0],
                                    [
                                        'let',
                                        [[mlk, i64, ['+', target, 64]], [wid, i64, [load, i64, ['i64->ptr', self_act], 0]], [spill, i64, 0]],
                                        ['call-void', "rt_spin_lock", mlk],
                                        [
                                            'if',
                                            ['!=', ['load-acq', i64, ['i64->ptr', target], 88], 0],
                                            [
                                                'if',
                                                ['==', [load, i64, ['i64->ptr', target], 240], 0],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', target], 240, wid],
                                                    ['call-void', "rt_spin_unlock", mlk],
                                                    ['if', ['not', cache_hit], ['call-void', "rt_acr_desc_release", target]],
                                                    [ret, ['$alien:sym:true']]
                                                ],
                                                ['set!', spill, 1]
                                            ]
                                        ],
                                        ['call-void', "rt_spin_unlock", mlk],
                                        [
                                            'if',
                                            ['!=', spill, 0],
                                            [
                                                'let',
                                                [[mn, i64, [call, "rt_w2p_mon_alloc"]]],
                                                [
                                                    'if',
                                                    ['==', mn, 0],
                                                    [
                                                        progn,
                                                        ['if', ['not', cache_hit], ['call-void', "rt_acr_desc_release", target]],
                                                        ['call-void', "rt_gc_oom"],
                                                        [ret, [nil]]
                                                    ]
                                                ],
                                                ['call-void', "rt_spin_lock", mlk],
                                                [
                                                    'if',
                                                    ['!=', ['load-acq', i64, ['i64->ptr', target], 88], 0],
                                                    [
                                                        progn,
                                                        [store, i64, ['i64->ptr', mn], 0, wid],
                                                        [store, i64, ['i64->ptr', mn], 8, [load, i64, ['i64->ptr', target], 96]],
                                                        [store, i64, ['i64->ptr', target], 96, mn],
                                                        ['call-void', "rt_spin_unlock", mlk],
                                                        ['if', ['not', cache_hit], ['call-void', "rt_acr_desc_release", target]],
                                                        [ret, ['$alien:sym:true']]
                                                    ]
                                                ],
                                                ['call-void', "rt_spin_unlock", mlk],
                                                ['call-void', "rt_w2p_mon_free", mn]
                                            ]
                                        ],
                                        ['if', ['not', cache_hit], ['call-void', "rt_acr_desc_release", target]]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [pid_keep, val, pid],
                                    [np, val, [call, "rt_b_string_to_symbol", [data, "acr_d_sym_noproc"]]],
                                    [dn, val, [call, "rt_b_string_to_symbol", [data, "acr_d_sym_down"]]],
                                    [tail1, val, [call, "rt_b_cons", np, [nil]]],
                                    [tail2, val, [call, "rt_b_cons", pid_keep, tail1]],
                                    [msg_val, val, [call, "rt_b_cons", dn, tail2]],
                                    [enc, i64, [call, "rt_acr_wire_encode", msg_val, 0]]
                                ],
                                [
                                    'if',
                                    ['<=', [call, "rt_acr_deliver_msg", self_act, enc, 0], 0],
                                    ['call-void', "rt_acr_msg_free", enc]
                                ],
                                [ret, ['$alien:sym:true']]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[ref, i64, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_rmon_next_ref"]], 0, 1]]],
                        [
                            impl,
                            ['acr-no-node', ['call-void', "rt_acr_deliver_rmon_down", self_act, ref, raw_pid, 3]],
                            [
                                portable,
                                [
                                    'let*',
                                    [
                                        [my_lid, i64, ['and', [load, i64, ['i64->ptr', self_act], 0], 4294967295]],
                                        [peer, i64, [call, "rt_w2p_peer_lookup", dst_node]]
                                    ],
                                    [
                                        'if',
                                        ['or', ['==', peer, 0], ['<', ['load-acq', i64, ['i64->ptr', peer], 8], 0]],
                                        [
                                            progn,
                                            ['call-void', "rt_acr_deliver_rmon_down", self_act, ref, raw_pid, 3],
                                            [ret, ['fix-word', [shl, ref, 3]]]
                                        ]
                                    ],
                                    ['call-void', "rt_acr_reactor_ensure"],
                                    [
                                        'let',
                                        [[rc, i64, [call, "rt_acr_node_send_mon_req", raw_pid, dst_node, peer, my_node, my_lid, ref]]],
                                        ['if', ['<', rc, 0], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
                                        ['if', ['==', rc, 0], ['call-void', "rt_acr_deliver_rmon_down", self_act, ref, raw_pid, 3]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['fix-word', [shl, ref, 3]]]
                    ]
                ]
            ]
        ]
    ].

%% Return Alien-S v2 routines implementing the 7 ACR actor ABI entries and mailbox recv engine.
% local
xa_acr_rt_abi_routines() ->
    (xa_acr_rt_abi_park_gc_move() ++ xa_acr_rt_abi_park_evac() ++ xa_acr_rt_abi_park_restore() ++ xa_acr_rt_abi_park_timers() ++ xa_acr_rt_abi_recv_decode_wire() ++ xa_acr_rt_abi_mailbox_recv() ++ xa_acr_rt_abi_self() ++ xa_acr_rt_abi_make_ref() ++ xa_acr_rt_abi_spawn_helpers() ++ xa_acr_rt_abi_spawn_pick() ++ xa_acr_rt_abi_spawn() ++ xa_acr_rt_abi_send() ++ xa_acr_rt_abi_move_detach() ++ xa_acr_rt_abi_move_old_space() ++ xa_acr_rt_abi_move_adopt() ++ xa_acr_rt_abi_recv() ++ xa_acr_rt_abi_recv_timeout() ++ xa_acr_rt_abi_monitor()).

%% Wrap the exit-signal cancellation site, which can only have work once the reactor is reachable.
%% Each pending cell is a singleton visit task or nil to join two rebuilt children.
% local
xa_acr_rt_gate_cancel(Pending, Done, Hits) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true ->
            case (Hits =:= 1) of
                true -> al_car(Done);
                false -> error("ACR force-exit reactor hook changed")
            end;
        false ->
            Task = al_car(Pending),
            Rest = al_cdr(Pending),
            X = al_car(Task),
            case (Task =:= nil orelse Task =:= []) of
                true -> xa_acr_rt_gate_cancel(
                    Rest,
                    al_cons(al_cons(al_car(al_cdr(Done)), al_car(Done)), al_cdr(al_cdr(Done))),
                    Hits
                );
                false -> case (X =:= ['if', ['!=', marked, 0], ['call-void', "rt_acr_reactor_cancel_actor", target]]) of
                    true -> xa_acr_rt_gate_cancel(
                        Rest,
                        al_cons([impl, ['acr-no-reactor', [progn]], [portable, X]], Done),
                        al_wrap((Hits + 1))
                    );
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_acr_rt_gate_cancel([[al_car(X)] | [[al_cdr(X)] | al_cons(nil, Rest)]], Done, Hits);
                        false -> xa_acr_rt_gate_cancel(Rest, al_cons(X, Done), Hits)
                    end
                end
            end
    end.

%% Preserve the demonitor header and capability check; without a transport no remote registration can exist.
% local
xa_acr_rt_gate_demonitor(Xs, N, Head) ->
    case (N =:= 0) of
        true -> xa_rev_prepend(Head, [[impl, ['acr-no-node', [ret, ['$alien:sym:true']]], al_cons(portable, Xs)]]);
        false -> xa_acr_rt_gate_demonitor(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Head))
    end.

%% Attach compile-time gates to the two passive observers supplied by the supervision runtime.
% local
xa_acr_rt_gate_links(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            Nm = xa_air_rt_routine_name(F),
            xa_acr_rt_gate_links(
                al_cdr(Fs),
                al_cons(case (Nm =:= "rt_acr_otp_force_exit") of
                    true -> xa_acr_rt_gate_cancel([[F]], nil, 0);
                    false -> case (Nm =:= "rt_acr_demonitor") of
                        true -> case (al_nth(5, F) =:= ['call-void', "rt_w1s_chk_cap", 32]) of
                            true -> xa_acr_rt_gate_demonitor(F, 6, nil);
                            false -> error("ACR demonitor capability guard changed")
                        end;
                        false -> F
                    end
                end, Acc)
            )
    end.

%% Return the complete list of trusted Alien-S v2 (data ...) and (routine ...) forms for the ACR runtime.
xa_acr_rt_forms() ->
    xa_acr_rt_concat(
        [
            xa_acr_rt_data_forms(),
            xa_acr_links_data_forms(),
            xa_acr_rt_core_routines(),
            xa_acr_rt_sched_routines(),
            xa_acr_rt_abi_routines(),
            xa_acr_rt_nursery_routines(),
            xa_acr_rt_gate_links(xa_acr_links_routines(), nil),
            [xa_air_rt_w1s_rt_gc_run_form_for(true)]
        ]
    ).

%% Return signature allowlist entries for fresh-TC, capture-pool, old-gen slab pool, and Linux vDSO helpers.
% local
xa_acr_rt_expected_sigs_w9b() ->
    [
        ["rt_acr_tc_bump", ["i64"], ["i64"]],
        ["rt_acr_tc_get_ex", nil, ["i64", "i64"]],
        ["rt_acr_tc_alloc_ex", nil, ["i64", "i64"]],
        ["rt_acr_cap_pgz", nil, ["i64"]],
        ["rt_acr_cap_alloc", nil, ["i64"]],
        ["rt_acr_cap_release", ["i64", "i64"], nil],
        ["rt_acr_cap_reclaim_idle", ["i64", "i64", "i64"], nil],
        [
            "rt_acr_cap_copy_one_small",
            ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
            ["i64"]
        ],
        ["rt_acr_copy_capture", ["val", "i64"], ["val", "i64", "i64", "i64"]],
        ["rt_acr_old_bucket", ["i64"], ["i64"]],
        ["rt_acr_old_soft_end", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_old_pool_reserve", ["i64", "i64"], ["i64"]],
        ["rt_acr_old_pool_cap", nil, ["i64"]],
        ["rt_acr_old_alloc", ["i64"], ["i64"]],
        ["rt_acr_old_dn_zero", ["i64", "i64"], ["i64"]],
        ["rt_acr_old_zero", ["i64", "i64", "i64"], nil],
        ["rt_acr_old_free", ["i64", "i64", "i64"], nil],
        ["rt_acr_old_keep_floor", nil, ["i64"]],
        ["rt_acr_old_pool_trim_idle", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_old_bkt_idle", ["i64", "i64"], ["i64"]],
        ["rt_acr_old_warm_cap", nil, ["i64"]],
        ["rt_acr_old_trim_due", nil, ["i64"]],
        ["rt_acr_old_pool_drain", nil, nil],
        ["rt_acr_gc_run", nil, nil],
        ["rt_acr_nursery_grow", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_nursery_auto_want", ["i64", "i64"], ["i64"]],
        ["rt_acr_nursery_auto", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_nursery_unspill", ["i64", "i64"], nil],
        ["rt_acr_auxv_ehdr", nil, ["i64"]],
        ["rt_acr_vdso_cstr_eq", ["i64", "i64"], ["i64"]],
        ["rt_acr_vdso_gnu_nsyms", ["i64"], ["i64"]],
        ["rt_acr_vdso_lookup", ["i64", "i64"], ["i64"]],
        ["rt_acr_vdso_init", nil, nil],
        ["rt_acr_now_ns", nil, ["i64"]],
        ["rt_acr_sys_time_ns", nil, ["val"]],
        ["rt_acr_wall_sec", nil, ["i64"]],
        ["rt_acr_sys_wall_seconds", nil, ["val"]]
    ].

%% Return signature allowlist entries for the zero-GC stack-detached wake restore and its ALIEN_ACR_WAKE_STATS counters.
% local
xa_acr_rt_expected_sigs_wake() ->
    [
        ["rt_acr_rebase_range", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_count_range", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_rebase_pairs", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_park_heap_direct", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_wake_stats_probe", nil, ["i64"]],
        ["rt_acr_wake_stat", ["i64"], nil],
        ["rt_acr_wake_stat_fb", nil, nil],
        ["rt_acr_wake_stat_ok", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_wake_stat_k", ["i64"], nil],
        ["rt_acr_stpl_alloc", ["i64"], ["i64"]],
        ["rt_acr_stpl_fill", ["i64", "i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_stpl_new", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dimg_pack", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dimg_unpack", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dimg_try", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dimg_store", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        [
            "rt_acr_dimg_scan",
            ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
            ["i64"]
        ],
        ["rt_acr_dimg_free_slot", ["i64"], ["i64"]],
        ["rt_acr_dimg_restore", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_dimg_word", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dimg_hint", ["i64", "i64"], ["i64"]],
        ["rt_acr_park_snap_bytes", ["i64"], ["i64"]],
        ["rt_acr_dimg_learn", ["i64", "i64"], nil],
        ["rt_acr_mlane_node", nil, ["i64"]],
        ["rt_acr_mlane_free_chain", ["i64", "i64"], nil],
        ["rt_acr_mlane_push", ["i64", "i64"], ["i64"]],
        ["rt_acr_mbox_append_imm_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_mlane_append_chain", ["i64", "i64"], ["i64"]],
        ["rt_acr_mlane_reverse", ["i64"], ["i64"]],
        ["rt_acr_mlane_spill_locked", ["i64"], ["i64"]],
        ["rt_acr_mlane_take_locked", ["i64"], ["i64"]],
        ["rt_acr_mlane_pop", ["i64"], ["i64", "i64"]],
        ["rt_acr_live_reclaim_all", nil, ["i64"]],
        ["rt_acr_live_take", ["i64", "i64"], ["i64"]],
        ["rt_acr_live_put", ["i64", "i64"], nil],
        ["rt_acr_spawn_pick_w", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_recv_decode_wire", ["i64"], ["val", "i64"]]
    ].

%% Return the exact signature allowlist matching every (routine ...) in xa-acr-rt-forms.
xa_acr_rt_expected_sigs() ->
    xa_append_fast(
        xa_append_fast(
            xa_append_fast(xa_acr_rt_expected_sigs_w9b(), xa_acr_rt_expected_sigs_wake()),
            [
                ["rt_acr_parse_env_u64", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_parse_sim_seed", nil, ["i64"]],
                ["rt_acr_sim_rand", nil, ["i64"]],
                ["rt_acr_scrub_qwords", ["i64", "i64"], nil],
                ["rt_acr_scrub_tc", ["i64"], nil],
                ["rt_acr_tc_ffi_release", ["i64"], nil],
                ["rt_acr_slab_cold_push_locked", ["i64"], nil],
                ["rt_acr_slab_cold_pop_locked", nil, ["i64"]],
                ["rt_acr_alloc_actor_region", nil, ["i64", "i64", "i64", "i64"]],
                ["rt_acr_free_actor_region", ["i64", "i64", "i64", "i64", "i64"], nil],
                ["rt_acr_slab_warm_add_locked", ["i64"], nil],
                ["rt_acr_slab_detach_excess", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_slab_reclaim_yield", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_slab_reclaim_idle", ["i64", "i64", "i64"], nil],
                ["rt_acr_tc_get", nil, ["i64"]],
                ["rt_acr_tc_alloc", nil, ["i64"]],
                ["rt_acr_madvise_pages", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_pagesz", nil, ["i64"]],
                ["rt_acr_madvise_inward", ["i64", "i64"], ["i64"]],
                ["rt_acr_tc_drop_cold_pages", ["i64"], nil],
                ["rt_acr_tc_put", ["i64"], nil],
                ["rt_acr_tc_fresh", nil, ["i64"]],
                ["rt_acr_fn_needs_tc", ["val"], ["i64"]],
                ["rt_acr_tc_clean", ["i64"], ["i64"]],
                ["rt_acr_tc_snapshot", ["i64", "i64", "i64"], nil],
                ["rt_acr_cblk_alloc", ["i64"], ["i64"]],
                ["rt_acr_cblk_pop_free", ["i64"], ["i64"]],
                ["rt_acr_cblk_shrink", ["i64", "i64", "i64", "i64"], nil],
                ["rt_acr_cblk_free", ["i64"], nil],
                ["rt_acr_msg_mag", ["i64"], ["i64"]],
                ["rt_acr_msg_node_init", ["i64", "i64"], ["i64"]],
                ["rt_acr_msg_refill", ["i64", "i64"], ["i64"]],
                ["rt_acr_msg_spill", ["i64", "i64", "i64"], nil],
                ["rt_acr_msg_alloc", nil, ["i64"]],
                ["rt_acr_msg_alloc_fresh", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_msg_free", ["i64"], nil],
                ["rt_acr_msg_pool_drain", nil, nil],
                ["rt_acr_msg_trim_ready", nil, ["i64"]],
                ["rt_acr_msg_trim_due", nil, ["i64"]],
                ["rt_acr_msg_trim_detach", ["i64"], ["i64"]],
                ["rt_acr_msg_pool_trim_idle", ["i64", "i64", "i64", "i64"], nil],
                ["rt_acr_wire_encode", ["val", "i64"], ["i64"]],
                ["rt_acr_nz_range", ["i64", "i64"], ["i64"]],
                ["rt_acr_snap_nnz", ["i64"], ["i64"]],
                ["rt_acr_spk_pack", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_spk_unpack", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_snap_sparse", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_stk_detach", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_snap_word", ["i64", "i64"], ["i64"]],
                ["rt_acr_stk_drop", ["i64"], nil],
                ["rt_acr_stk_attach", ["i64"], ["i64"]],
                ["rt_acr_glob_pop", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_sarg_try_inline", ["val"], ["i64", "i64", "i64"]],
                ["rt_acr_sarg_compact", ["i64"], ["i64"]],
                ["rt_acr_sarg_free", ["i64"], nil],
                ["rt_acr_mag_slot", ["i64"], ["i64"]],
                ["rt_acr_mag_pop", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_mag_push", ["i64", "i64", "i64", "i64", "i64", "i64"], nil],
                ["rt_acr_desc_alloc", nil, ["i64"]],
                ["rt_acr_desc_recycle", ["i64"], nil],
                ["rt_acr_tbl_ensure", nil, ["i64"]],
                ["rt_acr_tbl_insert", ["i64"], nil],
                ["rt_acr_tbl_lookup", ["i64"], ["i64"]],
                ["rt_acr_tbl_alive_lf", ["i64"], ["i64"]],
                ["rt_acr_tbl_unlink", ["i64"], nil],
                ["rt_acr_theap_up", ["i64", "i64", "i64", "i64"], nil],
                ["rt_acr_theap_down", ["i64", "i64", "i64", "i64"], nil],
                ["rt_acr_theap_delete", ["i64", "i64"], nil],
                ["rt_acr_timer_insert_locked", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_timer_update_locked", ["i64", "i64", "i64"], nil],
                ["rt_acr_timer_remove_locked", ["i64", "i64"], nil],
                ["rt_acr_runq_push_locked", ["i64", "i64"], nil],
                ["rt_acr_runq_dec_locked", ["i64", "i64"], nil],
                ["rt_acr_pop_ready", ["i64"], ["i64"]],
                ["rt_acr_wake_sleeping_peer", ["i64"], nil],
                ["rt_acr_wake_sleeping_peer_io", ["i64"], nil],
                ["rt_acr_sleep_bit", ["i64", "i64"], nil],
                ["rt_acr_signal_sleeping_peer", ["i64"], nil],
                ["rt_acr_peer_runnext_locked", ["i64"], ["i64"]],
                ["rt_acr_rn_tag", ["i64"], ["i64"]],
                ["rt_acr_try_steal", ["i64", "i64"], ["i64"]],
                ["rt_acr_no_thp_main", nil, nil],
                ["rt_acr_ensure_main", nil, ["i64"]],
                ["rt_acr_current_actor", nil, ["i64"]],
                ["rt_acr_claim_worker_wake_ex", ["i64"], ["i64"]],
                ["rt_acr_claim_worker_wake", ["i64"], ["i64"]],
                ["rt_acr_reactor_shard_has_waiters", ["i64"], ["i64"]],
                ["rt_acr_reactor_kick_worker", ["i64"], nil],
                ["rt_acr_signal_worker", ["i64", "i64"], nil],
                ["rt_acr_wake_local_io", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_wake_batch_on_worker", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_pool_pop", ["i64", "i64"], ["i64", "i64", "i64", "i64"]],
                ["rt_acr_init_tc", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_deliver_msg", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_finish_handoff", nil, nil],
                ["rt_acr_try_recv_handoff", ["i64"], ["i64"]],
                ["rt_acr_decode_local_down", ["i64"], ["val"]],
                ["rt_acr_deliver_local_down", ["i64", "i64", "i64", "i64"], nil],
                ["rt_acr_reap_actor", ["i64", "i64", "i64"], nil],
                ["rt_acr_slot_oom", ["i64", "i64"], nil],
                ["rt_acr_worker_entry", ["i64"], nil],
                ["rt_acr_sim_release", nil, nil],
                ["rt_acr_park_wait_io", ["i64"], nil],
                ["rt_acr_wake_from_io", ["i64"], nil],
                ["rt_acr_probe_fsgsbase", nil, ["i64"]],
                ["rt_acr_probe_pagesz", nil, ["i64"]],
                ["rt_acr_auxv_pagesz", nil, ["i64"]],
                ["rt_acr_ensure_sched", nil, nil],
                ["rt_acr_reclaim_heap_keep_rb", ["i64"], nil],
                ["rt_acr_actor_catch", ["val"], nil],
                ["rt_acr_apply_list_entry", nil, ["val"]],
                ["rt_acr_actor_entry", nil, nil],
                ["rt_acr_actor_finish", ["i64"], nil],
                ["rt_acr_poll_slow", nil, nil],
                ["rt_acr_park_gc_move", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_park_evac", nil, nil],
                ["rt_acr_park_restore", nil, nil],
                ["rt_acr_clock_now", ["i64"], ["i64"]],
                ["rt_acr_dl_after", ["i64", "i64"], ["i64"]],
                ["rt_acr_park_timer_locked", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_park_key", ["i64"], ["i64"]],
                ["rt_acr_arm_pending_locked", ["i64", "i64", "i64", "i64"], ["i64", "i64"]],
                ["rt_acr_recv_mbox_impl", ["i64"], ["val", "i64"]],
                ["rt_acr_self", nil, ["val"]],
                ["rt_acr_make_ref", nil, ["val"]],
                ["rt_acr_spawn", ["val", "val"], ["val"]],
                ["rt_acr_send", ["val", "val"], ["val"]],
                ["rt_acr_mv_detach", ["val"], ["i64"]],
                ["rt_acr_mv_drop", ["i64"], nil],
                ["rt_acr_mv_pin_ok", ["i64"], ["i64"]],
                ["rt_acr_mv_old_bump", ["i64"], ["i64"]],
                ["rt_acr_mv_adopt", ["i64"], ["val"]],
                ["rt_acr_send_move", ["val", "val"], ["val"]],
                ["rt_acr_recv_vec_kind", ["val", "i64"], ["val"]],
                ["rt_acr_recv_i64_vec", ["val"], ["val"]],
                ["rt_acr_recv_f64_vec", ["val"], ["val"]],
                ["rt_acr_recv_slow", nil, ["val"]],
                ["rt_acr_recv_pbatch", nil, ["val"]],
                ["rt_acr_recv", nil, ["val"]],
                ["rt_acr_recv_timeout", ["val"], ["val"]],
                ["rt_acr_ok_cons", ["val"], ["val"]],
                ["rt_acr_recv_deadline", ["val"], ["val"]],
                ["rt_acr_recv_mbox_raw", ["val"], ["val"]],
                ["rt_acr_monitor", ["val"], ["val"]]
            ]
        ),
        xa_acr_links_expected_sigs()
    ).

%% Extend fn-lbl-map with first-class ACR builtin closure mappings (__acr_b_*).
xa_acr_rt_bclo_fn_lbls(FnLblMap) ->
    _Th1 = FnLblMap,
    _Th2 = xa_sb_put("__acr_b_self", ["rt_acr_self", "rt_acr_clo_self", 0], _Th1),
    _Th3 = xa_sb_put("__acr_b_spawn", ["rt_acr_spawn", "rt_acr_clo_spawn", 2], _Th2),
    _Th4 = xa_sb_put("__acr_b_send", ["rt_acr_send", "rt_acr_clo_send", 2], _Th3),
    _Th5 = xa_sb_put("__acr_b_recv", ["rt_acr_recv", "rt_acr_clo_recv", 0], _Th4),
    _Th6 = xa_sb_put("__acr_b_recv_timeout", ["rt_acr_recv_timeout", "rt_acr_clo_recv_timeout", 1], _Th5),
    _Th7 = xa_sb_put("__acr_b_recv_mbox_raw", ["rt_acr_recv_mbox_raw", "rt_acr_clo_recv_mbox_raw", 1], _Th6),
    xa_sb_put("__acr_b_monitor", ["rt_acr_monitor", "rt_acr_clo_monitor", 1], _Th7).

%% Alien semantics helpers

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

