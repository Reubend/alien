// [Alien pure view (rust) | 53 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Flatten a list of Alien-S v2 form groups preserving declaration order.
// local
fn xa_acr_rt_concat(groups: Val) -> Val {
    reverse(xa_air_rt_w2p_concat_rev(groups, None))
}

/// Emit scheduler configuration, allocator state, and the pooled TC globals.
// local
fn xa_acr_rt_data_config_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit the remaining shared state and counters in their original cache-line layout.
// local
fn xa_acr_rt_data_shared_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit the Wave 12D parked-image template arena and class hints and native main's fan-in lane state.
// local
fn xa_acr_rt_data_w12d_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit forward x86-64 .data IR, ending with the apply-list and actor builtin closures.
pub fn xa_acr_rt_data_ir() -> Val {
    reverse(
        {
            let __th_1 = None;
            let __th_2 = xa_acr_rt_data_config_ir(__th_1);
            let __th_3 = xa_acr_rt_data_shared_ir(__th_2);
            let __th_4 = xa_acr_rt_data_w12d_ir(__th_3);
            let __th_5 = xa_acr_links_data_ir(__th_4);
            let __th_6 = xa_acr_rt_data_sleep_ir(__th_5);
            let __th_7 = xa_rt_data_bclo("acr_apply_list_clo", "rt_acr_apply_list_entry", 0, __th_6);
            let __th_8 = xa_rt_data_bclo("rt_acr_clo_self", "rt_acr_self", 0, __th_7);
            let __th_9 = xa_rt_data_bclo("rt_acr_clo_spawn", "rt_acr_spawn", 2, __th_8);
            let __th_10 = xa_rt_data_bclo("rt_acr_clo_send", "rt_acr_send", 2, __th_9);
            let __th_11 = xa_rt_data_bclo("rt_acr_clo_recv", "rt_acr_recv", 0, __th_10);
            let __th_12 = xa_rt_data_bclo("rt_acr_clo_recv_timeout", "rt_acr_recv_timeout", 1, __th_11);
            let __th_13 = xa_rt_data_bclo("rt_acr_clo_recv_mbox_raw", "rt_acr_recv_mbox_raw", 1, __th_12);
            xa_rt_data_bclo("rt_acr_clo_monitor", "rt_acr_monitor", 1, __th_13)
        }
    )
}

/// Return the exact list of static .data labels defined by xa-acr-rt-data-ir.
pub fn xa_acr_rt_data_labels() -> Val {
    xa_append_fast(
        xa_acr_links_data_labels(),
        vec![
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
    )
}

/// Return the exact quad-label relocation targets referenced by xa-acr-rt-data-ir.
pub fn xa_acr_rt_reloc_targets() -> Val {
    vec![
        "rt_acr_self",
        "rt_acr_spawn",
        "rt_acr_send",
        "rt_acr_recv",
        "rt_acr_recv_timeout",
        "rt_acr_recv_mbox_raw",
        "rt_acr_monitor",
        "rt_acr_apply_list_entry"
    ]
}

/// Subtract one reduction directly in GS-relative memory without clobbering a register.
// local
fn xa_acr_x64_decrement_reds(acc: Val) -> Val {
    xa_op1(
        "ascii",
        bytes_concat(vec![bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(1)]),
        acc
    )
}

/// Emit the three-instruction poll, preserving the signed <= 0 slow-path check.
pub fn xa_acr_x64_poll_ir() -> Val {
    reverse(xa_asm(None, label("rt_acr_poll"), xa_acr_x64_decrement_reds, jcc("le", "rt_acr_poll_slow"), ret()))
}

/// Subtract one reduction from the r15-pinned TC (tc-r15 x86-64 Android) without touching %gs or a register.
// local
fn xa_acr_x64_decrement_reds_r15(acc: Val) -> Val {
    xa_op1(
        "ascii",
        bytes_concat(vec![bytes_byte(73), bytes_byte(131), bytes_byte(175), bytes_u32(122880), bytes_byte(1)]),
        acc
    )
}

/// Emit the tc-r15 poll fast path (x86-64 Android), with the same signed <= 0 slow-path check.
// local
fn xa_acr_x64_poll_ir_r15() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_poll"),
            xa_acr_x64_decrement_reds_r15,
            jcc("le", "rt_acr_poll_slow"),
            ret()
        )
    )
}

/// Drop a lookup/owner reference; only the last reference takes the freelist lock.
// local
fn xa_acr_x64_desc_release_ir() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_desc_release"),
            mov_ri(0, -1),
            lock_xadd_mr(7, 208, 0),
            cmp_ri(0, 1),
            jcc("e", "rt_acr_desc_recycle"),
            ret()
        )
    )
}

/// Raw Linux mremap (x86-64 syscall 25; the SysV 4th argument moves from rcx to r10) for the page-table moves of
/// linear packed-vector sends (rt_acr_mv_detach / rt_acr_mv_adopt), and madvise (28) for their copy fallback.
// local
fn xa_acr_x64_mremap_ir() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_sys_mremap"),
            mov_rr(10, 1),
            mov_ri(0, 25),
            syscall(),
            ret(),
            label("rt_acr_madvise"),
            mov_ri(0, 28),
            syscall(),
            ret()
        )
    )
}

/// Prepend n zero qwords at [rdi+off..] using 16-byte SSE2 movdqu-mx stores of xmm0 (and rax for an odd tail).
// local
fn xa_acr_x64_zero_qwords(off: Val, n: Val, acc: Val) -> Val {
    if (n >= 2) {
        xa_acr_x64_zero_qwords(al_wrap((off + 16)), al_wrap((n - 2)), xa_op3("movdqu-mx", 7, off, 0, acc))
    } else if (n == 1) {
        xa_op3("mov-mr", 7, off, 0, acc)
    } else {
        acc
    }
}

/// Clear a retired descriptor (32 qwords) or the five control/root regions of an off-stack TC (as xa-acr-a64-clear-ir
/// does) with straight-line 16-byte SSE2 stores of a zeroed xmm0 (and one trailing 8-byte rax store for TC+69792).
// local
fn xa_acr_x64_clear_ir() -> Val {
    reverse(
        xa_asm(
            None,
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
        )
    )
}

/// Combine the context switch, scheduler fast paths, and the off-stack reset helper.
pub fn xa_acr_rt_asm_ir() -> Val {
    xa_acr_rt_concat(vec![
        xa_acr_x64_switch_ir(),
        xa_acr_x64_trampoline_ir(),
        xa_acr_x64_init_frame_ir(),
        xa_acr_x64_poll_ir(),
        xa_acr_x64_desc_release_ir(),
        xa_acr_x64_clear_ir(),
        xa_acr_x64_mremap_ir()
    ])
}

/// Combine the tc-r15 (x86-64 Android) context switch and poll with the shared x86-64 ACR stubs: zero %gs access,
/// FSGSBASE or arch_prctl.
pub fn xa_acr_rt_asm_ir_r15() -> Val {
    xa_acr_rt_concat(vec![
        xa_acr_x64_switch_ir_r15(),
        xa_acr_x64_trampoline_ir(),
        xa_acr_x64_init_frame_ir(),
        xa_acr_x64_poll_ir_r15(),
        xa_acr_x64_desc_release_ir(),
        xa_acr_x64_clear_ir(),
        xa_acr_x64_mremap_ir()
    ])
}

/// Declare handwritten ASM root signatures checked by xa-acr-check-asm-calls.
pub fn xa_acr_rt_asm_roots() -> Val {
    vec![
        vec!["rt_acr_ctx_switch", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_ctx_init_frame", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_poll", None, None],
        vec!["rt_acr_desc_release", vec!["i64"], None],
        vec!["rt_acr_clear_tc", vec!["i64"], None],
        vec!["rt_acr_clear_desc", vec!["i64"], None],
        vec!["rt_acr_sys_mremap", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_madvise", vec!["i64", "i64", "i64"], vec!["i64"]]
    ]
}

/// Return any stock runtime routines referenced directly from handwritten ASM IR.
pub fn xa_acr_rt_stock_asm_refs() -> Val {
    None
}

/// Return static AIR (data ...) forms for ACR env keys, symbols, and diagnostics.
// local
fn xa_acr_rt_data_forms() -> Val {
    vec![vec![sym("data"), "acr_d_env_workers", "raw", "ALIEN_ACR_WORKERS="], vec![sym("data"), "acr_d_env_budget", "raw", "ALIEN_ACR_BUDGET="], vec![sym("data"), "acr_d_env_stack_kb", "raw", "ALIEN_ACR_STACK_KB="], vec![sym("data"), "acr_d_env_max_live", "raw", "ALIEN_ACR_MAX_LIVE="], vec![sym("data"), "acr_d_env_max_mbox", "raw", "ALIEN_ACR_MAX_MBOX="], vec![sym("data"), "acr_d_env_fsgsbase", "raw", "ALIEN_ACR_FSGSBASE="], vec![sym("data"), "acr_d_env_pool_cap", "raw", "ALIEN_ACR_POOL_CAP="], vec![sym("data"), "acr_d_env_work_steal", "raw", "ALIEN_ACR_WORK_STEAL="], vec![sym("data"), "acr_d_env_slab", "raw", "ALIEN_ACR_SLAB="], vec![sym("data"), "acr_d_env_guard_pages", "raw", "ALIEN_ACR_GUARD_PAGES="], vec![sym("data"), "acr_d_env_nursery_kb", "raw", "ALIEN_ACR_NURSERY_KB="], vec![sym("data"), "acr_d_env_nursery_max", "raw", "ALIEN_ACR_NURSERY_MAX="], vec![sym("data"), "acr_d_env_sim_seed", "raw", "ALIEN_ACR_SIM_SEED="], vec![sym("data"), "acr_d_env_sim_tc_oom", "raw", "ALIEN_ACR_SIM_TC_OOM="], vec![sym("data"), "acr_d_env_tc_cache", "raw", "ALIEN_ACR_TC_CACHE="], vec![sym("data"), "acr_d_env_msg_pool_cap", "raw", "ALIEN_ACR_MSG_POOL_CAP="], vec![sym("data"), "acr_d_env_old_pool_cap", "raw", "ALIEN_ACR_OLD_POOL_CAP="], vec![sym("data"), "acr_d_env_no_vdso", "raw", "ALIEN_ACR_NO_VDSO="], vec![sym("data"), "acr_d_env_wake_stats", "raw", "ALIEN_ACR_WAKE_STATS="], vec![sym("data"), "acr_d_wake_stat_names", "raw", concat("ACR-WAKE-STAT direct_ok  \nACR-WAKE-STAT direct_pair\nACR-WAKE-STAT direct_root\nACR-WAKE-STAT fallback_gc\n", "ACR-WAKE-STAT delta_img  \nACR-WAKE-STAT delta_wake \nACR-WAKE-STAT lane_push  \n")], vec![sym("data"), "acr_d_auxv_path", "raw", "/proc/self/auxv"], vec![sym("data"), "acr_d_vdso_sym_x64", "raw", "__vdso_clock_gettime"], vec![sym("data"), "acr_d_vdso_sym_a64", "raw", "__kernel_clock_gettime"], vec![sym("data"), "acr_d_down_normal", "raw", vec![5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 6, 0, 0, 0, 110, 111, 114, 109, 97, 108]], vec![sym("data"), "acr_d_down_error", "raw", vec![5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 5, 0, 0, 0, 101, 114, 114, 111, 114, 0]], vec![sym("data"), "acr_d_sym_ok", "string", "ok"], vec![sym("data"), "acr_d_sym_err", "string", "err"], vec![sym("data"), "acr_d_sym_down", "string", "down"], vec![sym("data"), "acr_d_sym_normal", "string", "normal"], vec![sym("data"), "acr_d_sym_error", "string", "error"], vec![sym("data"), "acr_d_sym_noproc", "string", "noproc"], vec![sym("data"), "acr_d_msg_not_pid", "string", "Expected pid\n"], vec![sym("data"), "acr_d_msg_sched_err", "string", "ACR scheduler initialization error\n"], vec![sym("data"), "acr_d_msg_spawn_err", "string", "ACR actor spawn error\n"], vec![sym("data"), "acr_d_spawn_list", "string", "spawn: expected proper list, got "], vec![sym("data"), "acr_d_msg_max_live", "string", "ACR max live actors limit exceeded\n"], vec![sym("data"), "acr_d_msg_cap_err", "string", "ACR actor capture copy error\n"], vec![sym("data"), "acr_d_msg_net_err", "string", "Remote actor send is not supported in ACR mode\n"], vec![sym("data"), "acr_d_msg_not_actor", "string", "Actor operation called from non-actor native thread\n"], vec![sym("data"), "acr_d_msg_id_ovf", "string", "ACR local actor ID space exhausted\n"], vec![sym("data"), "acr_d_msg_ref_ovf", "string", "ACR request reference space exhausted\n"], vec![sym("data"), "acr_d_msg_mbox_full", "string", "ACR actor mailbox capacity exceeded\n"], vec![sym("data"), "acr_d_msg_mv_timeout", "string", "recv-i64-vec/recv-f64-vec: timed out waiting for a packed vector\n"], vec![sym("data"), "acr_d_msg_mv_kind", "string", "recv-i64-vec/recv-f64-vec: message is not the expected packed vector\n"], vec![sym("data"), "acr_d_msg_mv_remap", "string", "ACR linear send: heap pages could not be restored after a failed remap"], vec![sym("data"), "acr_d_msg_unser", "string", "Unserializable message value\n"], vec![sym("data"), "acr_d_err_pfx", "string", "Error: "], vec![sym("data"), "acr_d_nl", "string", "\n"]]
}

/// Emit minor-GC block transfer helper used by rt_acr_park_evac.
// local
fn xa_acr_rt_abi_park_gc_move() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_park_gc_move",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("cns"), sym("i64")],
                vec![sym("nsz"), sym("i64")],
                vec![sym("nsz0"), sym("i64")],
                vec![sym("src"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("dst"), sym("i64")],
                vec![sym("dlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("g0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 144]],
                    vec![sym("g1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 152]],
                    vec![sym("g2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 160]],
                    vec![sym("g3"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 168]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 40, sym("dst")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56, sym("dst")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("tc")],
                    48,
                    vec![sym("+"), sym("dst"), sym("dlen")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 16, sym("src")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("tc")],
                    24,
                    vec![sym("+"), sym("src"), sym("slen")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 32, sym("slen")],
                vec![sym("hp-set"), vec![sym("+"), sym("src"), sym("slen")]],
                vec![sym("hl-set"), vec![sym("+"), sym("src"), sym("slen")]],
                vec![sym("call-void"), "rt_gc_entry"],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("written"),
                            sym("i64"),
                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56], sym("dst")]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 16, sym("cns")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("tc")],
                        24,
                        vec![sym("+"), sym("cns"), sym("nsz")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 32, sym("nsz0")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 40, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 48, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 144, sym("g0")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 152, sym("g1")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 160, sym("g2")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 168, sym("g3")],
                    vec![sym("ret"), sym("written")]
                ]
            ]
        ]
    ]
}

/// Emit nursery resizing for exhausted and cleanly parked slab actors.
// local
fn xa_acr_rt_nursery_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_nursery_grow",
            vec![
                vec![sym("ns"), sym("i64")],
                vec![sym("size"), sym("i64")],
                vec![sym("want"), sym("i64")],
                vec![sym("surv"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("policy"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_max"]],
                            0
                        ]
                    ],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("policy"), 0], vec![sym("-"), 0, sym("policy")], sym("policy")]
                    ],
                    vec![
                        sym("base_size"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                            0
                        ]
                    ],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122904], 0],
                        vec![sym("=="), sym("ns"), 0],
                        vec![sym("u<"), sym("size"), sym("base_size")],
                        vec![sym("u>="), sym("size"), sym("cap")],
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("want"), 0],
                            vec![sym("u<"), vec![sym("tc-load"), sym("gc-bytes-alloc")], vec![sym("shl"), sym("size"), 2]]
                        ],
                        vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym("!="), sym("sb"), 3]],
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122896], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("need2"), sym("i64"), vec![sym("shl"), sym("want"), 1]],
                        vec![sym("target"), sym("i64"), vec![sym("shl"), sym("size"), 1]]
                    ],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![sym("u<"), sym("target"), sym("need2")],
                            vec![sym("u<"), sym("target"), sym("cap")]
                        ],
                        vec![sym("set!"), sym("target"), vec![sym("shl"), sym("target"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("target"), sym("cap")],
                        vec![sym("set!"), sym("target"), sym("cap")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("act"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122888]
                            ],
                            vec![
                                sym("stk"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("act"), 0],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("stk"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cns"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), sym("stk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 48]],
                                        3456
                                    ]
                                ],
                                vec![
                                    sym("held"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("=="), sym("ns"), sym("cns")], 0, sym("size")]
                                ],
                                vec![
                                    sym("next"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("policy"), 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("want"), 0],
                                            vec![sym("call"), "rt_acr_nursery_auto_want", sym("target"), sym("held")],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("target"), 65536],
                                                vec![sym("call"), "rt_acr_nursery_auto", sym("target"), sym("held"), sym("surv"), sym("size")],
                                                sym("target")
                                            ]
                                        ],
                                        sym("target")
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("u>="), sym("size"), sym("next")], vec![sym("ret"), 0]],
                            vec![
                                sym("let"),
                                vec![vec![sym("mem"), sym("i64"), vec![sym("call"), "rt_acr_nur_alloc", sym("next")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("mem"), 0], vec![sym("u>"), sym("mem"), -4096]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("ns"), sym("cns")],
                                    vec![sym("call-void"), "rt_acr_madvise_inward", sym("ns"), vec![sym("+"), sym("ns"), sym("size")]],
                                    vec![sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("size")]
                                ],
                                vec![
                                    sym("xadd"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]],
                                    0,
                                    vec![sym("-"), sym("next"), sym("held")]
                                ],
                                vec![sym("tc-store"), sym("nursery-start"), sym("mem")],
                                vec![sym("tc-store"), sym("nursery-end"), vec![sym("+"), sym("mem"), sym("next")]],
                                vec![sym("tc-store"), sym("nursery-size"), sym("next")],
                                vec![sym("ret"), sym("mem")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_nursery_auto_want",
            vec![vec![sym("target"), sym("i64")], vec![sym("held"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("live"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                            0
                        ]
                    ],
                    vec![
                        sym("grown"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]], 0]
                    ],
                    vec![
                        sym("bud"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_budget"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<="), vec![sym("*"), sym("live"), sym("target")], 4194304],
                        vec![
                            sym("<="),
                            vec![sym("+"), vec![sym("-"), sym("grown"), sym("held")], sym("target")],
                            sym("bud")
                        ]
                    ],
                    vec![sym("ret"), sym("target")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>"), sym("target"), 65536],
                        vec![
                            sym("or"),
                            vec![sym("u<="), vec![sym("*"), sym("live"), 65536], 4194304],
                            vec![sym("<="), vec![sym("+"), vec![sym("-"), sym("grown"), sym("held")], 65536], sym("bud")]
                        ]
                    ],
                    vec![sym("ret"), 65536]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_nursery_auto",
            vec![
                vec![sym("target"), sym("i64")],
                vec![sym("held"), sym("i64")],
                vec![sym("surv"), sym("i64")],
                vec![sym("size"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("u<="),
                    vec![
                        sym("*"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                            0
                        ],
                        sym("target")
                    ],
                    4194304
                ],
                vec![sym("ret"), sym("target")]
            ],
            vec![
                sym("if"),
                vec![sym("u<"), vec![sym("shl"), sym("surv"), 4], sym("size")],
                vec![sym("ret"), 65536]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("need"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![
                                sym("-"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]], 0],
                                sym("held")
                            ],
                            sym("target")
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("<="),
                            sym("need"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_budget"]], 0]
                        ],
                        sym("target"),
                        65536
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_nursery_unspill",
            vec![vec![sym("cns"), sym("i64")], vec![sym("base_size"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("ns"), 0], vec![sym("=="), sym("ns"), sym("cns")]],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("hp-get")], sym("ns")],
                        vec![sym("!="), vec![sym("tc-load"), sym("remset-count")], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122904, 1],
                        vec![sym("call-void"), "rt_gc_entry"],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122904, 0]
                    ]
                ],
                vec![sym("set!"), sym("ns"), vec![sym("tc-load"), sym("nursery-start")]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ns"), sym("cns")],
                        vec![sym("!="), vec![sym("hp-get")], sym("ns")],
                        vec![sym("!="), vec![sym("tc-load"), sym("remset-count")], 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("gsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]]],
                    vec![sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("gsz")],
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]],
                        0,
                        vec![sym("-"), 0, sym("gsz")]
                    ]
                ],
                vec![sym("tc-store"), sym("nursery-start"), sym("cns")],
                vec![sym("tc-store"), sym("nursery-end"), vec![sym("+"), sym("cns"), sym("base_size")]],
                vec![sym("tc-store"), sym("nursery-size"), sym("base_size")],
                vec![sym("hp-set"), sym("cns")],
                vec![sym("hl-set"), vec![sym("+"), sym("cns"), sym("base_size")]]
            ]
        ]
    ]
}

/// Emit ACR old-gen slab pool idle trimmer and its per-bucket hysteresis; listed with the pool itself in
/// xa-acr-rt-core-routines.
pub fn xa_acr_rt_old_pool_maint() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_old_keep_floor",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pcap"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0]
                    ],
                    vec![sym("cap"), sym("i64"), vec![sym("call"), "rt_acr_old_pool_cap"]]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("pcap"), 16],
                        0,
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("cap"), 1048576],
                            0,
                            vec![sym("if"), vec![sym("<"), sym("cap"), 4194304], 1048576, 4194304]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_pool_trim_idle",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("wseq_s"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("epfd"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("keep_b"), sym("i64"), vec![sym("call"), "rt_acr_old_keep_floor"]],
                    vec![sym("ba"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_lock"]],
                    vec![sym("now"), sym("i64"), 0],
                    vec![sym("done"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("keep_b"), 0],
                        vec![
                            sym("<="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ba")], 0],
                            sym("keep_b")
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("keep_b"), 0],
                    vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_now_ns"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("w"), 0], vec![sym("=="), sym("keep_b"), 0]],
                    vec![
                        sym("let"),
                        vec![vec![sym("b"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("b"), 6],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("mslot"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48],
                                            vec![sym("+"), 127792, vec![sym("shl"), sym("b"), 4]]
                                        ]
                                    ],
                                    vec![sym("sz"), sym("i64"), vec![sym("shl"), 65536, sym("b")]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0], 0],
                                        vec![
                                            sym("=="),
                                            vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]],
                                            vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, sym("nx")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("mslot")],
                                            8,
                                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], 1]
                                        ],
                                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("ba")], 0, vec![sym("-"), 0, sym("sz")]],
                                        vec![sym("sys-void"), sym("munmap"), sym("hd"), sym("sz")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym(">"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ba")], 0],
                        sym("keep_b")
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("w"), 0], vec![sym(">="), sym("done"), 16]],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("w"), 0],
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                0
                            ]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("b"), sym("i64"), 5], vec![sym("popped"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym(">="), sym("b"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sz"), sym("i64"), vec![sym("shl"), 65536, sym("b")]],
                                    vec![
                                        sym("fp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_old_pool_free"], vec![sym("shl"), sym("b"), 3]]
                                    ],
                                    vec![
                                        sym("cp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_old_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                                    ],
                                    vec![sym("batch"), sym("i64"), 0],
                                    vec![sym("n"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0], 0],
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("keep_b"), 0],
                                            vec![sym("!="), vec![sym("call"), "rt_acr_old_bkt_idle", sym("b"), sym("now")], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                            vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("cur_b"),
                                                    sym("i64"),
                                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ba")], 0]
                                                ],
                                                vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]],
                                                vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("w"), 0],
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32],
                                                        sym("wseq_s")
                                                    ]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym(">"), sym("cur_b"), sym("keep_b")],
                                                        vec![sym("!="), sym("cur"), 0],
                                                        vec![sym("<"), sym("n"), 4]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("batch")],
                                                        vec![sym("set!"), sym("batch"), sym("cur")],
                                                        vec![sym("set!"), sym("cur"), sym("nx")],
                                                        vec![sym("set!"), sym("cnt"), vec![sym("-"), sym("cnt"), 1]],
                                                        vec![sym("set!"), sym("cur_b"), vec![sym("-"), sym("cur_b"), sym("sz")]],
                                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("cur")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, sym("cnt")]
                                        ],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("n"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("ba")],
                                                    0,
                                                    vec![sym("-"), 0, vec![sym("*"), sym("n"), sym("sz")]]
                                                ],
                                                vec![sym("set!"), sym("done"), vec![sym("+"), sym("done"), sym("n")]],
                                                vec![sym("set!"), sym("popped"), vec![sym("+"), sym("popped"), sym("n")]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("!="), sym("batch"), 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("batch")], 0]]],
                                                        vec![sym("sys-void"), sym("munmap"), sym("batch"), sym("sz")],
                                                        vec![sym("set!"), sym("batch"), sym("nx")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("b"), vec![sym("-"), sym("b"), 1]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("popped"), 0], vec![sym("ret")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_bkt_idle",
            vec![vec![sym("b"), sym("i64")], vec![sym("now"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("o"), sym("i64"), vec![sym("shl"), sym("b"), 3]],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_act"], sym("o")]],
                            0
                        ]
                    ],
                    vec![sym("sp"), sym("i64"), vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_seen"], sym("o")]],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_ns"], sym("o")]],
                    vec![sym("ts"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]]
                ],
                vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ts"), 0],
                        vec![sym("!="), sym("act"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, sym("act")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0, sym("now")],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym(">="),
                            vec![sym("-"), sym("now"), sym("ts")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("u>"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                                        0
                                    ],
                                    vec![sym("call"), "rt_acr_old_warm_cap"]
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
        vec![
            sym("routine"),
            "rt_acr_old_warm_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("nw"), 4],
                        33554432,
                        vec![sym("if"), vec![sym(">"), sym("nw"), 64], 536870912, vec![sym("shl"), sym("nw"), 23]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_trim_due",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("keep_b"), sym("i64"), vec![sym("call"), "rt_acr_old_keep_floor"]],
                    vec![
                        sym("bytes"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("keep_b"), 0], vec![sym("<="), sym("bytes"), sym("keep_b")]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("b"), sym("i64"), 0], vec![sym("ts"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("b"), 6],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("bt"),
                                    sym("i64"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_ns"], vec![sym("shl"), sym("b"), 3]]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("bt"), 0],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![
                                                sym("i64->ptr"),
                                                vec![sym("+"), vec![sym("sym-addr"), "acr_old_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                                            ],
                                            0
                                        ],
                                        0
                                    ],
                                    vec![sym("or"), vec![sym("=="), sym("ts"), 0], vec![sym("<"), sym("bt"), sym("ts")]]
                                ],
                                vec![sym("set!"), sym("ts"), sym("bt")]
                            ]
                        ],
                        vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("ts"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                            vec![
                                sym("due"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    sym("ts"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("bytes"), vec![sym("call"), "rt_acr_old_warm_cap"]],
                                        11000000,
                                        251000000
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("due"), sym("now")],
                                sym("due"),
                                vec![sym("+"), sym("now"), 10000000]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the no-TC shutdown drain of the old-gen slab pool (for --acr --lib 0-byte teardown).
pub fn xa_acr_rt_old_pool_drain() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_old_pool_drain",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lp"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_lock"]],
                    vec![sym("fbase"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_free"]],
                    vec![sym("cbase"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_cnt"]],
                    vec![sym("hds"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 48]]],
                    vec![sym("b"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lp")], 0, 1], 0],
                    vec![
                        sym("while"),
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("lp")], 0], 0],
                        vec![sym("spin-hint")]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 6],
                    vec![
                        sym("storex"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("hds")],
                        sym("b"),
                        8,
                        0,
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("fbase"), vec![sym("shl"), sym("b"), 3]]],
                            0
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("fbase"), vec![sym("shl"), sym("b"), 3]]],
                        0,
                        0
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("cbase"), vec![sym("shl"), sym("b"), 3]]],
                        0,
                        0
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_seen"], vec![sym("shl"), sym("b"), 3]]
                        ],
                        0,
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_act"], vec![sym("shl"), sym("b"), 3]]
                            ],
                            0
                        ]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_ns"], vec![sym("shl"), sym("b"), 3]]
                        ],
                        0,
                        0
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_cap"]],
                    0,
                    -1
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_hits"]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_misses"]],
                    0,
                    0
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lp")], 0, 0],
                vec![sym("set!"), sym("b"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("b"), 6],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("hds")], sym("b"), 8, 0]
                            ],
                            vec![sym("sz"), sym("i64"), vec![sym("shl"), 65536, sym("b")]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                                vec![sym("set!"), sym("cur"), sym("nx")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Emit heap evacuation before a receiver detaches its parked stack.
// local
fn xa_acr_rt_abi_park_evac() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_park_snap_bytes",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nnz0"), sym("i64"), vec![sym("call"), "rt_acr_snap_nnz", sym("tc")]],
                    vec![
                        sym("sc_drop"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122944]], 0],
                                0
                            ],
                            vec![
                                sym("+"),
                                1,
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122952]], 0],
                                        0
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            0
                        ]
                    ],
                    vec![
                        sym("b0"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("+"),
                                    16,
                                    vec![sym("shl"), vec![sym("+"), vec![sym("-"), sym("nnz0"), sym("sc_drop")], 2], 3]
                                ],
                                15
                            ],
                            -16
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("<"), sym("b0"), 32], 32, sym("b0")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_park_evac",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("act"), 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248], 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]], 0],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("stk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]],
                        vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 48]],
                        vec![sym("top"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("stk"), sym("ssz")], 2560]],
                        vec![sym("cns"), sym("i64"), vec![sym("+"), sym("top"), 896]],
                        vec![
                            sym("nsz"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("stk"), 0],
                            vec![sym("=="), sym("tc"), vec![sym("+"), sym("stk"), sym("ssz")]]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168], 0],
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_tc_clean", sym("tc")], 0],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 120],
                                vec![sym("+"), sym("cns"), sym("nsz")]
                            ],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 136], 512],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 64], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 96], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 280], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 480], 0],
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0],
                                0
                            ],
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0],
                                0
                            ]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 344], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 352], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 360], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 376], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 384], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 392], 0]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sv"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122920]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), sym("sv"), sym("stk")],
                                vec![sym("u>"), vec![sym("+"), sym("sv"), 48], sym("top")]
                            ],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 0], 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 8], 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 16], 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 24], 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 32], 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sv")], 40], 0]
                            ],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("tc-load"), sym("nursery-start")], sym("cns")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("<="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_grown"]], 0],
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nur_budget"]], 0]
                                ],
                                vec![sym("ret")]
                            ],
                            vec![sym("call-void"), "rt_acr_nursery_unspill", sym("cns"), sym("nsz")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("tc-load"), sym("nursery-start")], sym("cns")],
                            vec![sym("!="), vec![sym("tc-load"), sym("nursery-end")], vec![sym("+"), sym("cns"), sym("nsz")]]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("used"), sym("i64"), vec![sym("-"), vec![sym("hp-get")], sym("cns")]],
                            vec![sym("fpv"), sym("i64"), vec![sym("fp-get")]],
                            vec![sym("os"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 40]],
                            vec![
                                sym("remcnt"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 128]
                            ],
                            vec![sym("nsz0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 32]],
                            vec![sym("sw_sz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 144, 40]],
                            vec![sym("tmp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]],
                            vec![sym("hlen"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("used"), 0],
                                vec![sym(">"), sym("used"), sym("nsz")],
                                vec![sym("u<="), sym("fpv"), sym("stk")],
                                vec![sym("u>="), sym("fpv"), sym("top")]
                            ],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym(">"),
                                vec![sym("+"), vec![sym("+"), 96, vec![sym("-"), sym("top"), sym("fpv")]], sym("sw_sz")],
                                2048
                            ],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("os"), 0],
                                vec![sym("!="), vec![sym("call"), "rt_acr_nursery_direct_p", sym("tc"), sym("cns"), sym("used")], 0]
                            ],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("os"), 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym(">"), sym("used"), 1024],
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 104], 0],
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 112], 0],
                                    vec![sym("!="), sym("remcnt"), 0]
                                ],
                                vec![sym("ret")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("u>"),
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56], sym("used")],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 48]
                                ],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym(">"), sym("used"), 0], vec![sym("!="), sym("remcnt"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("os"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122904, 1],
                                    vec![sym("call-void"), "rt_gc_entry"],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122904, 0]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("g0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 144]],
                                        vec![sym("g1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 152]],
                                        vec![sym("g2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 160]],
                                        vec![sym("g3"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 168]]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 40, sym("tmp")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56, sym("tmp")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("tc")],
                                        48,
                                        vec![sym("+"), sym("tmp"), sym("used")]
                                    ],
                                    vec![sym("call-void"), "rt_gc_entry"],
                                    vec![
                                        sym("set!"),
                                        sym("hlen"),
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56], sym("tmp")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 40, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 48, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 144, sym("g0")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 152, sym("g1")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 160, sym("g2")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 168, sym("g3")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("soff"),
                                    sym("i64"),
                                    vec![sym("+"), 64, vec![sym("and"), vec![sym("+"), sym("hlen"), 15], -16]]
                                ],
                                vec![
                                    sym("stk_est"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), sym("top"), sym("fpv")], sym("sw_sz")]
                                ],
                                vec![sym("hkey"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("stk_est"), 16], sym("hlen")]],
                                vec![sym("hc"), sym("i64"), vec![sym("call"), "rt_acr_dimg_hint", sym("hkey"), 32]],
                                vec![
                                    sym("cls"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("hc"), 32],
                                        sym("hc"),
                                        vec![
                                            sym("shr"),
                                            vec![
                                                sym("-"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("+"), sym("soff"), vec![sym("call"), "rt_acr_park_snap_bytes", sym("tc")]],
                                                    sym("stk_est")
                                                ],
                                                1
                                            ],
                                            6
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("blk"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("cls"), 31],
                                        vec![sym("call"), "rt_acr_cblk_alloc", sym("cls")],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("blk"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("hlen"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("nb"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_acr_park_gc_move",
                                                        sym("tc"),
                                                        sym("cns"),
                                                        sym("nsz"),
                                                        sym("nsz0"),
                                                        sym("tmp"),
                                                        sym("hlen"),
                                                        sym("cns"),
                                                        sym("nsz")
                                                    ]
                                                ]
                                            ],
                                            vec![sym("hp-set"), vec![sym("+"), sym("cns"), sym("nb")]],
                                            vec![sym("hl-set"), vec![sym("+"), sym("cns"), sym("nsz")]]
                                        ]
                                    ],
                                    vec![sym("ret")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("hlen"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("hlen"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_park_gc_move",
                                            sym("tc"),
                                            sym("cns"),
                                            sym("nsz"),
                                            sym("nsz0"),
                                            sym("tmp"),
                                            sym("hlen"),
                                            vec![sym("+"), sym("blk"), 64],
                                            sym("hlen")
                                        ]
                                    ],
                                    vec![sym("hp-set"), sym("cns")],
                                    vec![sym("hl-set"), vec![sym("+"), sym("cns"), sym("nsz")]]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 0, sym("cls")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 8, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 16, sym("hlen")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24, 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("blk")],
                                56,
                                vec![
                                    sym("or"),
                                    sym("hkey"),
                                    vec![sym("if"), vec![sym("<"), sym("hc"), 32], vec![sym("shl"), 1, 40], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("hp-get")], sym("cns")],
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 128], 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24, 2]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248, sym("blk")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit parked heap restoration and deadline clock helpers.
// local
fn xa_acr_rt_abi_park_restore() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_park_restore",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("act"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![vec![sym("blk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248]]],
                    vec![sym("if"), vec![sym("=="), sym("blk"), 0], vec![sym("ret")]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 16]],
                            vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24]],
                            vec![sym("ns"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 16]],
                            vec![sym("ne"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 24]],
                            vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("hlen"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("g0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 144]],
                                    vec![sym("g1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 152]],
                                    vec![sym("g2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 160]],
                                    vec![sym("g3"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 168]],
                                    vec![sym("nsz0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 32]],
                                    vec![sym("hb"), sym("i64"), vec![sym("+"), sym("blk"), 64]]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 40, sym("ns")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56, sym("ns")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 48, sym("ne")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 16, sym("hb")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("tc")],
                                    24,
                                    vec![sym("+"), sym("hb"), sym("hlen")]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 32, sym("hlen")],
                                vec![sym("hp-set"), vec![sym("+"), sym("hb"), sym("hlen")]],
                                vec![sym("hl-set"), vec![sym("+"), sym("hb"), sym("hlen")]],
                                vec![sym("call-void"), "rt_gc_entry"],
                                vec![sym("set!"), sym("nb"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 16, sym("ns")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 24, sym("ne")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 32, sym("nsz0")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 40, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 48, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 56, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 144, sym("g0")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 152, sym("g1")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 160, sym("g2")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 168, sym("g3")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym(">"), sym("hlen"), 0], vec![sym("=="), vec![sym("and"), sym("fl"), 2], 0]],
                            vec![sym("progn"), vec![sym("hp-set"), sym("nb")], vec![sym("hl-set"), sym("ne")]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248, 0],
                        vec![sym("call-void"), "rt_acr_cblk_free", sym("blk")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_clock_now",
            vec![vec![sym("stc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![
                    sym("if"),
                    vec![
                        sym(">"),
                        sym("now"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]],
                        0,
                        sym("now")
                    ]
                ],
                vec![sym("ret"), sym("now")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_dl_after",
            vec![vec![sym("now"), sym("i64")], vec![sym("rel_ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), 1]],
            vec![
                sym("if"),
                vec![sym(">"), sym("rel_ns"), vec![sym("-"), 9223372036854775807, sym("now")]],
                vec![sym("ret"), 9223372036854775807]
            ],
            vec![sym("ret"), vec![sym("+"), sym("now"), sym("rel_ns")]]
        ]
    ]
}

/// Emit parked deadline queue and timer arming routines.
// local
fn xa_acr_rt_abi_park_timers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_park_timer_locked",
            vec![vec![sym("w"), sym("i64")], vec![sym("act"), sym("i64")], vec![sym("park_dl"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym(">"), sym("park_dl"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, sym("park_dl")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0],
                        vec![
                            sym("ret"),
                            vec![sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("park_dl")]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_timer_update_locked", sym("w"), sym("act"), sym("park_dl")],
                    vec![sym("ret"), 1]
                ]
            ],
            vec![sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0],
            vec![sym("if"), vec![sym(">"), sym("park_dl"), -2], vec![sym("ret"), 1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126472]], 0]
                    ],
                    vec![sym("rel"), sym("i64"), vec![sym("-"), -2, sym("park_dl")]],
                    vec![sym("tk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("n"), 32],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("dl"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_dl_after", vec![sym("call"), "rt_acr_clock_now", sym("stc")], sym("rel")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, sym("dl")],
                        vec![sym("ret"), vec![sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("dl")]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("e"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), sym("stc"), 126488], vec![sym("shl"), sym("n"), 5]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, -2],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("n"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126480]],
                            0,
                            sym("tk")
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0, sym("act")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("e")],
                        8,
                        vec![sym("call"), "rt_acr_park_key", sym("act")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16, sym("rel")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, sym("tk")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126472]],
                        0,
                        vec![sym("+"), sym("n"), 1]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_park_key",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("or"),
                    vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 0], 32],
                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 120], 4294967295]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_arm_pending_locked",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("stc"), sym("i64")],
                vec![sym("tk"), sym("i64")],
                vec![sym("all_p"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126472]], 0]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("kept"), sym("i64"), 0],
                    vec![sym("now"), sym("i64"), 0],
                    vec![sym("requeued"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("e"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("+"), sym("stc"), 126488], vec![sym("shl"), sym("i"), 5]]
                            ],
                            vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 4],
                                vec![
                                    sym("=="),
                                    vec![sym("call"), "rt_acr_park_key", sym("act")],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 8]
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]
                                ],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128], -2],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("all_p"), 0],
                                    vec![
                                        sym(">="),
                                        vec![
                                            sym("-"),
                                            sym("tk"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("e"), 24]], 0]
                                        ],
                                        2
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("now"), 0],
                                        vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_clock_now", sym("stc")]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("dl"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_acr_dl_after",
                                                    sym("now"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16]
                                                ]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, sym("dl")],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("dl")], 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 0],
                                                vec![sym("fence")],
                                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0],
                                                vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                                                vec![sym("set!"), sym("requeued"), 1]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ke"),
                                            sym("i64"),
                                            vec![sym("+"), vec![sym("+"), sym("stc"), 126488], vec![sym("shl"), sym("kept"), 5]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("ke"), sym("e")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ke")], 0, sym("act")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ke")],
                                                8,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 8]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ke")],
                                                16,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 16]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ke")],
                                                24,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("kept"), vec![sym("+"), sym("kept"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126472]],
                    0,
                    sym("kept")
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("kept"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126480]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126512]], 0]
                    ]
                ],
                vec![sym("ret"), sym("requeued"), sym("now")]
            ]
        ]
    ]
}

/// Build the empty-mailbox park and timeout branch.
// local
fn xa_acr_rt_abi_mailbox_empty() -> Val {
    vec![
        sym("if"),
        vec![sym("=="), sym("m"), 0],
        vec![
            sym("progn"),
            vec![
                sym("if"),
                vec![sym("=="), sym("is_green"), 0],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_acr_mlane_take_locked", sym("act")], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("mlk")], vec![sym("continue")]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("skip_lk"), 0],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("is_green"), 0], vec![sym("=="), sym("dl_ns"), -1]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_acr_try_recv_handoff", sym("act")], 0],
                        vec![sym("continue")]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("dl_ns"), 0], vec![sym("ret"), vec![None], 0]],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("is_green"), 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("dl_ns"), -1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("stc"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                                    0
                                                ],
                                                48
                                            ]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("is_green"), 2],
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128], -1]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0],
                                    vec![sym("ret"), vec![None], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("dl_ns"), -1],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("is_green"), 2],
                                    vec![
                                        sym("set!"),
                                        sym("dl_ns"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_dl_after",
                                            vec![sym("call"), "rt_acr_clock_now", sym("stc")],
                                            vec![sym("-"), -2, sym("dl_ns")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym(">="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0],
                                            sym("dl_ns")
                                        ],
                                        vec![sym("ret"), vec![None], 0]
                                    ],
                                    vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_clock_now", sym("stc")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl_ns")]],
                                        vec![sym("ret"), vec![None], 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("dl_ns"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_now_ns"]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl_ns")]],
                                vec![sym("ret"), vec![None], 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("is_green"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![
                                sym("w"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122896]], 0]
                            ],
                            vec![
                                sym("sched_rsp"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 40]
                            ],
                            vec![
                                sym("sched_tc"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0],
                                0
                            ],
                            vec![sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym(">"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]], 0],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0]
                            ],
                            vec![sym("call-void"), "rt_acr_park_evac"]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122928]], 0, 6],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122936]],
                            0,
                            sym("dl_ns")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_acr_ctx_switch",
                            vec![sym("+"), sym("act"), 24],
                            sym("sched_rsp"),
                            sym("sched_tc")
                        ],
                        vec![sym("call-void"), "rt_acr_finish_handoff"],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248], 0],
                            vec![sym("call-void"), "rt_acr_park_restore"]
                        ],
                        vec![sym("set!"), sym("tc0"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("set!"), sym("is_green"), 2]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_sim_release"],
                        vec![
                            sym("let"),
                            vec![vec![sym("sp"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("sp"), 4096],
                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168], 0],
                                    vec![
                                        sym("=="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_mlane_head"]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("=="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_mlane_ovf"]], 0],
                                        0
                                    ]
                                ],
                                vec![sym("spin-hint")],
                                vec![sym("set!"), sym("sp"), vec![sym("+"), sym("sp"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("sp"), 4096],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("<"), sym("dl_ns"), 0],
                                            vec![sym(">="), vec![sym("-"), sym("dl_ns"), sym("now")], 50000000]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_acr_msg_pool_trim_idle", 0, 0, 0, -1],
                                            vec![sym("call-void"), "rt_acr_old_pool_trim_idle", 0, 0, 0, -1]
                                        ]
                                    ],
                                    vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 120, 1],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("=="),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_mlane_head"]], 0],
                                                0
                                            ],
                                            vec![
                                                sym("=="),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_mlane_ovf"]], 0],
                                                0
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("dl_ns"), 0],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("rem"), sym("i64"), vec![sym("-"), sym("dl_ns"), sym("now")]],
                                                    vec![sym("sec"), sym("i64"), vec![sym("udiv"), sym("rem"), 1000000000]],
                                                    vec![sym("nsec"), sym("i64"), vec![sym("-"), sym("rem"), vec![sym("*"), sym("sec"), 1000000000]]],
                                                    vec![sym("tsp"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]]
                                                ],
                                                vec![sym("store"), sym("i64"), sym("tsp"), 0, sym("sec")],
                                                vec![sym("store"), sym("i64"), sym("tsp"), 8, sym("nsec")],
                                                vec![
                                                    sym("sys-void"),
                                                    sym("futex"),
                                                    vec![sym("+"), sym("act"), 152],
                                                    128,
                                                    sym("mseq"),
                                                    sym("ts_i"),
                                                    0,
                                                    0
                                                ]
                                            ],
                                            vec![sym("sys-void"), sym("futex"), vec![sym("+"), sym("act"), 152], 128, sym("mseq"), 0, 0, 0]
                                        ]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 120, 0]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("continue")]
        ]
    ]
}

/// Build the lock-free private mailbox batch pop (4 KiB immediate page or odd-tagged glane chain).
// local
fn xa_acr_rt_abi_mailbox_pop_batch() -> Val {
    vec![sym("progn"), xa_acr_links_recv_pbatch_form(true), vec![sym("let"), vec![vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("sp"), 0], vec![sym("=="), vec![sym("and"), sym("sp"), 1], 0]], vec![sym("let*"), vec![vec![sym("ri"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24]], vec![sym("word"), sym("i64"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], sym("ri"), 8, 40]], vec![sym("next_i"), sym("i64"), vec![sym("+"), sym("ri"), 1]], vec![sym("p_car"), sym("i64"), 0], vec![sym("p_cdr"), sym("i64"), 0]], vec![sym("if"), vec![sym("=="), sym("word"), 4], vec![sym("progn"), vec![sym("set!"), sym("p_car"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], vec![sym("+"), sym("ri"), 1], 8, 40]], vec![sym("set!"), sym("p_cdr"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], vec![sym("+"), sym("ri"), 2], 8, 40]], vec![sym("set!"), sym("next_i"), vec![sym("+"), sym("ri"), 3]]]], vec![sym("if"), vec![sym("<"), sym("next_i"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 32]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24, sym("next_i")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224], 1]]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232, 0], vec![sym("call-void"), "rt_acr_msg_free", sym("sp")]]], vec![sym("if"), vec![sym("=="), sym("word"), 4], vec![sym("let"), vec![vec![sym("vc"), sym("val"), vec![sym("if"), vec![sym("=="), sym("p_car"), 6], vec![sym("true")], vec![sym("i64->val"), sym("p_car")]]], vec![sym("vd"), sym("val"), vec![sym("if"), vec![sym("=="), sym("p_cdr"), 6], vec![sym("true")], vec![sym("i64->val"), sym("p_cdr")]]]], vec![sym("ret"), vec![sym("call"), "rt_b_cons", sym("vc"), sym("vd")], 1]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word")]], 1]]]]]
}

/// Emit the non-parking wire-decode unwind helper for detached ACR mailbox nodes.
/// Allocating the 1-slot unwind entry in its own frame guarantees the slot lives on the current
/// stack even when rt_acr_recv_mbox_impl previously parked and relocated its green-actor stack.
// local
fn xa_acr_rt_abi_recv_decode_wire() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_recv_decode_wire",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("val"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("slot"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("tcr"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, vec![sym("or"), sym("m"), 1]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69656]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69664]], 0, 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69672]],
                    0,
                    sym("slot")
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69680]], 0, 1],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69688]], 0, 0],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("mv"), sym("val")], vec![sym("ok"), sym("i64")]],
                    vec![sym("call"), "rt_wire_decode", sym("m")],
                    vec![sym("call"), "rt_w2p_pool_rec_clear"],
                    vec![sym("call-void"), "rt_acr_msg_free", sym("m")],
                    vec![
                        sym("let"),
                        vec![vec![sym("tc1"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc1"), 69720]], 0],
                                0
                            ],
                            vec![sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc1")]
                        ]
                    ],
                    vec![sym("ret"), sym("mv"), sym("ok")]
                ]
            ]
        ]
    ]
}

/// Assemble the mailbox receive loop with its original lock and retry scopes.
// local
fn xa_acr_rt_abi_mailbox_recv() -> Val {
    vec![vec![sym("routine"), "rt_acr_recv_mbox_impl", vec![vec![sym("dl_ns"), sym("i64")]], sym("->"), vec![sym("val"), sym("i64")], vec![sym("let"), vec![vec![sym("tc0"), sym("i64"), vec![sym("tc-load"), sym("base")]]], vec![sym("let*"), vec![vec![sym("act0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc0"), 122888]], 0]], vec![sym("is_green"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("act0"), 0], 1, 0]], vec![sym("act"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("act0"), 0], sym("act0"), vec![sym("call"), "rt_acr_current_actor"]]], vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("is_green"), 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2]], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_killed"]], vec![sym("ret"), vec![None], 0]]], vec![sym("if"), vec![sym("!="), sym("is_green"), 0], vec![sym("let"), vec![vec![sym("hw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc0"), 122960]], 0]]], vec![sym("if"), vec![sym("!="), sym("hw"), 0], vec![sym("let"), vec![vec![sym("word"), sym("i64"), vec![sym("xor"), sym("hw"), 3]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc0"), 122960]], 0, 0], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 0], vec![sym("ret"), vec![sym("i64->val"), sym("word")], 1]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word")]], 1]]]]], xa_acr_rt_abi_mailbox_pop_batch(), vec![sym("if"), vec![sym("=="), sym("is_green"), 0], vec![sym("let-mv"), vec![vec![sym("lw"), sym("i64")], vec![sym("lok"), sym("i64")]], vec![sym("call"), "rt_acr_mlane_pop", sym("act")], vec![sym("if"), vec![sym("!="), sym("lok"), 0], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("lw"), 6], vec![sym("true")], vec![sym("i64->val"), sym("lw")]], 1]]]], vec![sym("let"), vec![vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("act"), 64]], vec![sym("m"), sym("i64"), 0], vec![sym("mseq"), sym("i64"), 0], vec![sym("skip_lk"), sym("i64"), 0]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("is_green"), 0], vec![sym("!="), sym("dl_ns"), 0], vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]], 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0]], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 200], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 72], 0], vec![sym("=="), vec![sym("shr"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 152], 48], 0]], vec![sym("set!"), sym("skip_lk"), 1]], vec![sym("if"), vec![sym("=="), sym("skip_lk"), 0], vec![sym("progn"), vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("mlk")]], vec![sym("let"), vec![vec![sym("inline_word"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 200]]], vec![sym("if"), vec![sym("!="), sym("inline_word"), 0], vec![sym("let"), vec![vec![sym("word"), sym("i64"), vec![sym("xor"), sym("inline_word"), 3]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 200, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168], 1]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 0], vec![sym("ret"), vec![sym("i64->val"), sym("word")], 1]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word")]], 1]]]], vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 72]], vec![sym("if"), vec![sym("!="), sym("m"), 0], vec![sym("let"), vec![vec![sym("detach"), sym("i64"), 1], vec![sym("immediate"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16], vec![sym("shl"), 1, 59]]], vec![sym("word"), sym("i64"), 0], vec![sym("p_car"), sym("i64"), 0], vec![sym("p_cdr"), sym("i64"), 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168], 1]], vec![sym("if"), vec![sym("!="), sym("immediate"), 0], vec![sym("let*"), vec![vec![sym("ri"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 24]], vec![sym("next_i"), sym("i64"), vec![sym("+"), sym("ri"), 1]]], vec![sym("set!"), sym("word"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("m")], sym("ri"), 8, 40]], vec![sym("if"), vec![sym("=="), sym("word"), 4], vec![sym("progn"), vec![sym("set!"), sym("p_car"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("m")], vec![sym("+"), sym("ri"), 1], 8, 40]], vec![sym("set!"), sym("p_cdr"), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("m")], vec![sym("+"), sym("ri"), 2], 8, 40]], vec![sym("set!"), sym("next_i"), vec![sym("+"), sym("ri"), 3]]]], vec![sym("if"), vec![sym("<"), sym("next_i"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 32]], vec![sym("let"), vec![vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 32]], vec![sym("j"), sym("i64"), sym("next_i")], vec![sym("k"), sym("i64"), 0]], vec![sym("while"), vec![sym("<"), sym("j"), sym("end")], vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), vec![sym("if"), vec![sym("=="), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("m")], sym("j"), 8, 40], 4], 3, 1]]], vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168], sym("k")]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224, sym("k")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 24, sym("next_i")], vec![sym("set!"), sym("detach"), 2]]]]], vec![sym("if"), vec![sym("!="), sym("detach"), 0], vec![sym("let"), vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 72, sym("nxt")], vec![sym("if"), vec![sym("=="), sym("nxt"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 80, 0]]]], vec![sym("if"), vec![sym("!="), sym("immediate"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("if"), vec![sym("=="), sym("detach"), 2], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232, sym("m")]], vec![sym("if"), vec![sym("=="), sym("detach"), 1], vec![sym("call-void"), "rt_acr_msg_free", sym("m")]], vec![sym("if"), vec![sym("=="), sym("word"), 4], vec![sym("let"), vec![vec![sym("vc"), sym("val"), vec![sym("if"), vec![sym("=="), sym("p_car"), 6], vec![sym("true")], vec![sym("i64->val"), sym("p_car")]]], vec![sym("vd"), sym("val"), vec![sym("if"), vec![sym("=="), sym("p_cdr"), 6], vec![sym("true")], vec![sym("i64->val"), sym("p_cdr")]]]], vec![sym("ret"), vec![sym("call"), "rt_b_cons", sym("vc"), sym("vd")], 1]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word")]], 1]]]], vec![sym("if"), vec![sym("!="), sym("is_green"), 0], vec![sym("let"), vec![vec![sym("gh"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 152]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), vec![sym("shr"), sym("gh"), 48], 0], vec![sym("=="), vec![sym("and"), sym("gh"), 1], 0]], vec![sym("let"), vec![vec![sym("c"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 152, 2]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("let"), vec![vec![sym("cnt"), sym("i64"), vec![sym("shr"), sym("c"), 48]], vec![sym("f"), sym("i64"), vec![sym("call"), "rt_acr_mlane_reverse", vec![sym("and"), sym("c"), 281474976710652]]]], vec![sym("if"), vec![sym("!="), sym("f"), 0], vec![sym("let"), vec![vec![sym("word"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("f")], 8]], vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("f")], 0]]], vec![sym("if"), vec![sym("!="), sym("nx"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 224, vec![sym("-"), sym("cnt"), 1]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232, vec![sym("or"), sym("nx"), 1]]]], vec![sym("call-void"), "rt_acr_mlane_ret_one", sym("f")], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 0], vec![sym("ret"), vec![sym("i64->val"), sym("word")], 1]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word")]], 1]]], vec![sym("continue")]]]]], vec![sym("set!"), sym("mseq"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 152]]]]]], xa_acr_rt_abi_mailbox_empty(), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16], vec![sym("shl"), 1, 57]], 0], vec![sym("let"), vec![vec![sym("av"), sym("val"), vec![sym("call"), "rt_acr_mv_adopt", sym("m")]]], vec![sym("ret"), sym("av"), 1]]], vec![sym("let-mv"), vec![vec![sym("mv"), sym("val")], vec![sym("ok"), sym("i64")]], vec![sym("call"), "rt_acr_recv_decode_wire", sym("m")], vec![sym("if"), vec![sym("!="), sym("ok"), 0], vec![sym("ret"), sym("mv"), 1]]]]], vec![sym("ret"), vec![None], 0]]]]]
}

/// Emit the current actor PID builtin.
// local
fn xa_acr_rt_abi_self() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_self",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 32],
            vec![
                sym("let*"),
                vec![
                    vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                    vec![
                        sym("nid"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                    ],
                    vec![
                        sym("lid"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 0], 4294967295]
                    ],
                    vec![sym("raw"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("nid"), 32], sym("lid")]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, 4168],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8, sym("raw")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ]
    ]
}

/// Emit a process-wide correlation reference allocator that saturates rather than recycling ids.
// local
fn xa_acr_rt_abi_make_ref() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_make_ref",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 32],
            vec![
                sym("let*"),
                vec![
                    vec![sym("word"), sym("i64"), vec![sym("sym-addr"), "acr_next_ref"]],
                    vec![
                        sym("next"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("word")], 0]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), sym("next"), 1152921504606846975],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![
                            sym("cas"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("word")],
                            0,
                            sym("next"),
                            vec![sym("+"), sym("next"), 1]
                        ],
                        vec![
                            sym("if"),
                            sym("ok"),
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("next"), 3]]]
                        ],
                        vec![sym("set!"), sym("next"), sym("old")]
                    ]
                ],
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_ref_ovf"]],
                vec![sym("ret"), vec![None]]
            ]
        ]
    ]
}

/// Build descriptor initialization, publication, and failure cleanup.
// local
fn xa_acr_rt_abi_spawn_publish() -> Val {
    vec![
        sym("let"),
        vec![
            vec![sym("c_fn"), sym("val"), sym("fn_keep")],
            vec![sym("cap_b"), sym("i64"), 0],
            vec![sym("cap_bump"), sym("i64"), 0],
            vec![sym("cap_e"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("slab"), 0], vec![sym("!="), sym("tc"), 0]],
            vec![
                sym("let-mv"),
                vec![
                    vec![sym("cf"), sym("val")],
                    vec![sym("cb"), sym("i64")],
                    vec![sym("cbump"), sym("i64")],
                    vec![sym("ce"), sym("i64")]
                ],
                vec![sym("call"), "rt_acr_copy_capture", sym("fn_keep"), sym("tc")],
                vec![sym("set!"), sym("c_fn"), sym("cf")],
                vec![sym("set!"), sym("cap_b"), sym("cb")],
                vec![sym("set!"), sym("cap_bump"), sym("cbump")],
                vec![sym("set!"), sym("cap_e"), sym("ce")]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("act"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("<"), sym("cap_b"), 0], 0, vec![sym("call"), "rt_acr_desc_alloc"]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("act"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                            vec![sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                            vec![sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                            vec![sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                            vec![sym("if"), vec![sym("!="), sym("slab"), 0], vec![sym("call-void"), "rt_acr_tc_put", sym("tc")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("cap_b"), 0],
                        vec![
                            sym("call-void"),
                            "rt_acr_cap_release",
                            sym("cap_b"),
                            vec![sym("-"), sym("cap_e"), sym("cap_b")]
                        ]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_free_actor_region",
                        sym("stk"),
                        sym("tc"),
                        sym("ns0"),
                        sym("rb0"),
                        sym("stk_bytes")
                    ],
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                        0,
                        -1
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("amsg"), 15],
                        vec![sym("call-void"), "rt_w2p_msg_free", sym("amsg")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("<"), sym("cap_b"), 0], vec![sym("!="), sym("cap_b"), -3]],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_cap_err"]],
                        vec![sym("call-void"), "rt_gc_oom"]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("cap_b"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]]],
                    vec![sym("store"), sym("i64"), sym("tp"), 40, sym("cap_b")],
                    vec![sym("store"), sym("i64"), sym("tp"), 48, sym("cap_e")],
                    vec![sym("store"), sym("i64"), sym("tp"), 56, sym("cap_bump")],
                    vec![sym("store"), sym("i64"), sym("tp"), 64, 0],
                    vec![sym("store"), sym("i64"), sym("tp"), 72, 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("amsg"), 15],
                vec![sym("set!"), sym("amsg"), vec![sym("call"), "rt_acr_sarg_compact", sym("amsg")]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), sym("act")]]],
                vec![sym("store"), sym("i64"), sym("ap"), 0, sym("lid")],
                vec![sym("store"), sym("i64"), sym("ap"), 8, sym("widx")],
                vec![sym("store"), sym("i64"), sym("ap"), 16, 0],
                vec![sym("store"), sym("i64"), sym("ap"), 32, sym("tc")],
                vec![sym("store"), sym("i64"), sym("ap"), 40, sym("stk")],
                vec![sym("store"), sym("i64"), sym("ap"), 48, sym("stk_bytes")],
                vec![sym("store-rel"), sym("i64"), sym("ap"), 88, 1],
                vec![sym("store"), sym("val"), sym("ap"), 104, sym("c_fn")],
                vec![sym("store"), sym("i64"), sym("ap"), 112, sym("amsg")],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("amsg"), 0], vec![sym("u<="), sym("amsg"), 15]],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("ap"), 224, sym("sw0")],
                        vec![sym("store"), sym("i64"), sym("ap"), 232, sym("sw1")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("slab"), 0],
                    vec![sym("store"), sym("i64"), sym("ap"), 24, 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("srsp"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("ns0"), sym("rb0")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24, sym("srsp")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("cur_w"), 0], vec![sym("=="), sym("w"), sym("cur_w")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("old_cached"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 104]
                        ]
                    ],
                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 208, 1],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 104, sym("act")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 112, sym("lid")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("old_cached"), 0],
                        vec![sym("call-void"), "rt_acr_desc_release", sym("old_cached")]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_acr_tbl_insert", sym("act")],
            vec![sym("call-void"), "rt_acr_spawn_enqueue", sym("w"), sym("cur_w"), sym("act")],
            vec![sym("ret"), sym("pid_val")]
        ]
    ]
}

/// Emit worker-local live-actor credit reservation, cold reclaim, and sticky peer placement helpers for rt_acr_spawn.
// local
fn xa_acr_rt_abi_spawn_helpers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_live_reclaim_all",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    vec![
                        sym("warr"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                            0
                        ]
                    ],
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]]],
                    vec![sym("tot"), sym("i64"), 0],
                    vec![sym("k"), sym("i64"), 0]
                ],
                vec![sym("if"), vec![sym("=="), sym("warr"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("nw")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("stc"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("k"), 192]]],
                                    48
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("stc"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("tk"),
                                        sym("i64"),
                                        vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127592]], 0, 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tk"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("xadd"), sym("i64"), sym("lp"), 0, vec![sym("-"), 0, sym("tk")]],
                                        vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), sym("tk")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tot"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tc_c"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<="), vec![sym("load"), sym("i64"), sym("lp"), 0], vec![sym("shr"), sym("tc_c"), 1]],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                    sym("tc_c")
                                ]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                                0,
                                sym("tc_c")
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("tot")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_live_take",
            vec![vec![sym("cur_w"), sym("i64")], vec![sym("max_l"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("cur_w"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 48], 127592]
                                ]
                            ],
                            vec![sym("cr"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("cp"), 0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("cr"), 0],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), sym("cp"), 0, sym("cr"), vec![sym("-"), sym("cr"), 1]],
                                vec![
                                    sym("if"),
                                    sym("ok"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), sym("lp"), 0]]],
                                        vec![
                                            sym("ret"),
                                            vec![sym("if"), vec![sym("<"), sym("v"), sym("max_l")], sym("v"), vec![sym("-"), sym("max_l"), 1]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cr"), sym("seen")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur0"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("lp"), 0]]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("cur0"), 256], vec![sym(">="), sym("max_l"), 1024]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("nw_l"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                                        ],
                                        vec![sym("guard"), sym("i64"), vec![sym("*"), sym("nw_l"), 96]],
                                        vec![
                                            sym("efl"),
                                            sym("i64"),
                                            vec![sym("if"), vec![sym(">"), sym("nw_l"), 32], vec![sym("shl"), sym("nw_l"), 1], 64]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">"), sym("cur0"), 256],
                                            vec![sym(">"), vec![sym("-"), sym("max_l"), sym("cur0")], sym("guard")],
                                            vec![sym("<="), vec![sym("+"), sym("cur0"), 32], sym("max_l")]
                                        ],
                                        vec![
                                            sym("let-mv"),
                                            vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                            vec![sym("cas"), sym("i64"), sym("lp"), 0, sym("cur0"), vec![sym("+"), sym("cur0"), 32]],
                                            vec![
                                                sym("if"),
                                                sym("ok"),
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("tc_c"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0]
                                                        ]
                                                    ],
                                                    vec![sym("xadd"), sym("i64"), sym("cp"), 0, 31],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym(">"), sym("tc_c"), sym("efl")],
                                                            vec![sym(">"), vec![sym("+"), sym("cur0"), 32], vec![sym("+"), sym("tc_c"), 128]],
                                                            vec![
                                                                sym(">"),
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                                sym("efl")
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("store-rel"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                                                            0,
                                                            sym("efl")
                                                        ]
                                                    ],
                                                    vec![sym("ret"), sym("cur0")]
                                                ],
                                                vec![sym("set!"), sym("cur0"), sym("seen")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("tc_c"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0]
                        ],
                        vec![
                            sym("nw_s"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                        ],
                        vec![
                            sym("efl"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("nw_s"), 32], vec![sym("shl"), sym("nw_s"), 1], 64]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("lp"), 0]]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("cur"), sym("max_l")],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![sym("cas"), sym("i64"), sym("lp"), 0, sym("cur"), vec![sym("+"), sym("cur"), 1]],
                                    vec![
                                        sym("if"),
                                        sym("ok"),
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym(">"), sym("cur"), vec![sym("+"), sym("tc_c"), 128]],
                                                    vec![sym(">"), sym("tc_c"), sym("efl")],
                                                    vec![
                                                        sym(">"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                        sym("efl")
                                                    ]
                                                ],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                                                    0,
                                                    sym("efl")
                                                ]
                                            ],
                                            vec![sym("ret"), sym("cur")]
                                        ],
                                        vec![sym("set!"), sym("cur"), sym("seen")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("call"), "rt_acr_live_reclaim_all"], 0],
                                    vec![sym(">="), vec![sym("load-acq"), sym("i64"), sym("lp"), 0], sym("max_l")]
                                ],
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), -1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_live_put",
            vec![vec![sym("stc"), sym("i64")], vec![sym("flush_all"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127592]]],
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("flush_all"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("tk"), sym("i64"), vec![sym("xchg"), sym("i64"), sym("cp"), 0, 0]]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("tk"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("prev_r"),
                                        sym("i64"),
                                        vec![sym("xadd"), sym("i64"), sym("lp"), 0, vec![sym("-"), 0, sym("tk")]]
                                    ],
                                    vec![
                                        sym("tc_c"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<="), vec![sym("-"), sym("prev_r"), sym("tk")], vec![sym("shr"), sym("tc_c"), 1]],
                                        vec![
                                            sym("!="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                            sym("tc_c")
                                        ]
                                    ],
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                                        0,
                                        sym("tc_c")
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("max_l"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_max_live"]], 0]
                        ],
                        vec![
                            sym("guard"),
                            sym("i64"),
                            vec![
                                sym("*"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0],
                                96
                            ]
                        ],
                        vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("lp"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("cp"), 0], 0],
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("cur"), 256],
                                vec![sym("<="), vec![sym("-"), sym("max_l"), sym("cur")], sym("guard")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("prev_r"), sym("i64"), vec![sym("xadd"), sym("i64"), sym("lp"), 0, -1]],
                                vec![
                                    sym("tc_c"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<="), vec![sym("-"), sym("prev_r"), 1], vec![sym("shr"), sym("tc_c"), 1]],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                        sym("tc_c")
                                    ]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                                    0,
                                    sym("tc_c")
                                ]
                            ],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cr"), sym("i64"), vec![sym("+"), vec![sym("xadd"), sym("i64"), sym("cp"), 0, 1], 1]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("max_l"), 1024],
                                vec![
                                    sym("<="),
                                    vec![sym("-"), sym("max_l"), vec![sym("load"), sym("i64"), sym("lp"), 0]],
                                    sym("guard")
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("tk"), sym("i64"), vec![sym("xchg"), sym("i64"), sym("cp"), 0, 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tk"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("prev_r"),
                                                sym("i64"),
                                                vec![sym("xadd"), sym("i64"), sym("lp"), 0, vec![sym("-"), 0, sym("tk")]]
                                            ],
                                            vec![
                                                sym("tc_c"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("<="), vec![sym("-"), sym("prev_r"), sym("tk")], vec![sym("shr"), sym("tc_c"), 1]],
                                                vec![
                                                    sym("!="),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                    sym("tc_c")
                                                ]
                                            ],
                                            vec![
                                                sym("store-rel"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                                                0,
                                                sym("tc_c")
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("cr"), 64],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![sym("cas"), sym("i64"), sym("cp"), 0, sym("cr"), vec![sym("-"), sym("cr"), 32]],
                                    vec![
                                        sym("if"),
                                        sym("ok"),
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("prev_r"), sym("i64"), vec![sym("xadd"), sym("i64"), sym("lp"), 0, -32]],
                                                vec![
                                                    sym("tc_c"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("<="), vec![sym("-"), sym("prev_r"), 32], vec![sym("shr"), sym("tc_c"), 1]],
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                        sym("tc_c")
                                                    ]
                                                ],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]],
                                                    0,
                                                    sym("tc_c")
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
}

/// Emit sticky peer worker selection helper for deep green spawners (kept under 150 LOC per def-).
// local
fn xa_acr_rt_abi_spawn_pick() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_spawn_pick_w",
            vec![
                vec![sym("cur_w"), sym("i64")],
                vec![sym("nw"), sym("i64")],
                vec![sym("warr"), sym("i64")],
                vec![sym("my_idx"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("moff"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("cur_w"), 0], 152, 56]],
                    vec![sym("s"), sym("i64"), 0],
                    vec![sym("rp"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("cur_w"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("rp"),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 48], 127568]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("st"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rp")], 0]],
                                vec![sym("rem"), sym("i64"), vec![sym("and"), sym("st"), 15]],
                                vec![sym("sw"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("st"), 4], 255]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("rem"), 0],
                                    vec![sym("<"), sym("sw"), sym("nw")],
                                    vec![sym("!="), sym("sw"), sym("my_idx")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rp")], 0, vec![sym("-"), sym("st"), 1]],
                                    vec![sym("ret"), sym("sw")]
                                ]
                            ],
                            vec![sym("set!"), sym("s"), vec![sym("shr"), sym("st"), 12]]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("s"),
                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rr_seed"]], 0, 1]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("p2"),
                            sym("b1"),
                            vec![sym("=="), vec![sym("and"), sym("nw"), vec![sym("-"), sym("nw"), 1]], 0]
                        ],
                        vec![
                            sym("i1"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                sym("p2"),
                                vec![sym("and"), sym("s"), vec![sym("-"), sym("nw"), 1]],
                                vec![sym("urem"), sym("s"), sym("nw")]
                            ]
                        ],
                        vec![sym("h"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("s"), 2654435761], 16]],
                        vec![
                            sym("d"),
                            sym("i64"),
                            vec![sym("+"), 1, vec![sym("urem"), sym("h"), vec![sym("-"), sym("nw"), 1]]]
                        ],
                        vec![
                            sym("i2"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                sym("p2"),
                                vec![sym("and"), vec![sym("+"), sym("i1"), sym("d")], vec![sym("-"), sym("nw"), 1]],
                                vec![sym("urem"), vec![sym("+"), sym("i1"), sym("d")], sym("nw")]
                            ]
                        ],
                        vec![
                            sym("l1"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("i1"), 192]]],
                                sym("moff")
                            ]
                        ],
                        vec![
                            sym("l2"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("i2"), 192]]],
                                sym("moff")
                            ]
                        ],
                        vec![
                            sym("pick0"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<="), sym("l1"), sym("l2")], sym("i1"), sym("i2")]
                        ],
                        vec![
                            sym("pick"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("cur_w"), 0], vec![sym("=="), sym("pick0"), sym("my_idx")]],
                                vec![
                                    sym("if"),
                                    sym("p2"),
                                    vec![sym("and"), vec![sym("+"), sym("pick0"), 1], vec![sym("-"), sym("nw"), 1]],
                                    vec![sym("urem"), vec![sym("+"), sym("pick0"), 1], sym("nw")]
                                ],
                                sym("pick0")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("rp"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("rp")],
                            0,
                            vec![
                                sym("or"),
                                vec![sym("shl"), vec![sym("+"), sym("s"), 1], 12],
                                vec![sym("or"), vec![sym("shl"), sym("pick"), 4], 15]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("pick")]
                ]
            ]
        ]
    ]
}

/// Assemble the actor spawn builtin with unchanged allocation and cleanup scopes.
// local
fn xa_acr_rt_abi_spawn() -> Val {
    vec![vec![sym("routine"), "rt_acr_spawn", vec![vec![sym("fn"), sym("val")], vec![sym("args"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("progn"), vec![sym("if"), vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 32], 0], vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_spawn_err"]], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fn")], 7], 4], vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]], vec![sym("let"), vec![vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("args")]]], vec![sym("while"), vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1], vec![sym("set!"), sym("cur"), vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]]]], vec![sym("if"), vec![sym("!="), sym("cur"), 7], vec![sym("progn"), vec![sym("call-void"), "rt_err_expects", vec![sym("data"), "acr_d_spawn_list"], sym("cur")], vec![sym("ret"), vec![None]]]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]], 0], 2], 0], vec![sym("progn"), vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("fn")]], vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("args")]]]], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_inited"]], 0], 0], vec![sym("call-void"), "rt_acr_ensure_sched"]], vec![sym("let*"), vec![vec![sym("fn_keep"), sym("val"), sym("fn")], vec![sym("args_keep"), sym("val"), sym("args")], vec![sym("live0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0]], vec![sym("lid"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("live0"), 256], vec![sym("call"), "rt_acr_alloc_lid"], vec![sym("call"), "rt_w2p_alloc_local_id"]]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("lid"), 0], vec![sym("u>="), sym("lid"), 4294967295]], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_id_ovf"]], vec![sym("ret"), vec![None]]]], vec![sym("let*"), vec![vec![sym("nid"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]], vec![sym("raw_pid"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("nid"), 32], vec![sym("and"), sym("lid"), 4294967295]]], vec![sym("pid_p"), sym("i64"), vec![sym("call"), "rt_alloc", 16]]], vec![sym("if"), vec![sym("=="), sym("pid_p"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pid_p")], 0, 4168], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pid_p")], 8, sym("raw_pid")], vec![sym("let"), vec![vec![sym("pid_val"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("pid_p"), 5]]]], vec![sym("let-mv"), vec![vec![sym("stag"), sym("i64")], vec![sym("sw0"), sym("i64")], vec![sym("sw1"), sym("i64")]], vec![sym("call"), "rt_acr_sarg_try_inline", sym("args_keep")], vec![sym("let*"), vec![vec![sym("amsg"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("stag"), 0], sym("stag"), vec![sym("call"), "rt_acr_wire_encode", sym("args_keep"), 256]]], vec![sym("cur_w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]], 0]], vec![sym("max_l"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_max_live"]], 0]], vec![sym("prev_l"), sym("i64"), 0]], vec![sym("if"), vec![sym("and"), vec![sym("<="), sym("live0"), 256], vec![sym(">"), sym("max_l"), 384], vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0], 256]], vec![sym("progn"), vec![sym("set!"), sym("prev_l"), vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0, 1]], vec![sym("if"), vec![sym(">="), sym("prev_l"), sym("max_l")], vec![sym("progn"), vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0, -1], vec![sym("set!"), sym("prev_l"), vec![sym("call"), "rt_acr_live_take", sym("cur_w"), sym("max_l")]]]]], vec![sym("set!"), sym("prev_l"), vec![sym("call"), "rt_acr_live_take", sym("cur_w"), sym("max_l")]]], vec![sym("if"), vec![sym("<"), sym("prev_l"), 0], vec![sym("progn"), vec![sym("if"), vec![sym("u>"), sym("amsg"), 15], vec![sym("call-void"), "rt_acr_msg_free", sym("amsg")]], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_max_live"]], vec![sym("ret"), vec![None]]]], vec![sym("let*"), vec![vec![sym("nw"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]], vec![sym("warr"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]], 0]], vec![sym("widx"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("cur_w"), 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 72], 0]]], vec![sym("let"), vec![vec![sym("cdep_s"), sym("i64"), 0]], vec![sym("if"), vec![sym("!="), sym("cur_w"), 0], vec![sym("let"), vec![vec![sym("cl_ds0"), sym("i64"), 0]], xa_acr_cl_owner_depth_form(sym("cur_w"), sym("cl_ds0")), vec![sym("set!"), sym("cdep_s"), vec![sym("+"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 152], sym("cl_ds0")]]]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("nw"), 1], vec![sym("or"), vec![sym("=="), sym("cur_w"), 0], vec![sym(">="), sym("cdep_s"), 64]]], vec![sym("set!"), sym("widx"), vec![sym("call"), "rt_acr_spawn_pick_w", sym("cur_w"), sym("nw"), sym("warr"), sym("widx")]]]], vec![sym("let*"), vec![vec![sym("w"), sym("i64"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("widx"), 192]]], vec![sym("stk_bytes"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stack_bytes"]], 0]], vec![sym("nur_bytes"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]], 0]], vec![sym("slab"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]], 0]], vec![sym("stk"), sym("i64"), 0], vec![sym("tc"), sym("i64"), 0], vec![sym("ns0"), sym("i64"), 0], vec![sym("rb0"), sym("i64"), 0]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("slab"), 0], vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0], 0]], vec![sym("let"), vec![vec![sym("pk"), sym("i64"), 0]], vec![sym("while"), vec![sym("<"), sym("pk"), sym("nw")], vec![sym("let"), vec![vec![sym("pw"), sym("i64"), vec![sym("+"), sym("warr"), vec![sym("*"), vec![sym("urem"), vec![sym("+"), sym("widx"), sym("pk")], sym("nw")], 192]]]], vec![sym("if"), vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 136], 0], vec![sym("let-mv"), vec![vec![sym("ptc"), sym("i64")], vec![sym("psb"), sym("i64")], vec![sym("pns"), sym("i64")], vec![sym("prb"), sym("i64")]], vec![sym("call"), "rt_acr_pool_pop", sym("pw"), sym("stk_bytes")], vec![sym("if"), vec![sym("!="), sym("ptc"), 0], vec![sym("progn"), vec![sym("set!"), sym("tc"), sym("ptc")], vec![sym("set!"), sym("stk"), sym("psb")], vec![sym("set!"), sym("ns0"), sym("pns")], vec![sym("set!"), sym("rb0"), sym("prb")], vec![sym("break")]]]]]], vec![sym("set!"), sym("pk"), vec![sym("+"), sym("pk"), 1]]]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("tc"), 0], vec![sym("or"), vec![sym("=="), sym("slab"), 0], vec![sym("<="), sym("prev_l"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0]]]], vec![sym("let-mv"), vec![vec![sym("astk"), sym("i64")], vec![sym("atc"), sym("i64")], vec![sym("ans"), sym("i64")], vec![sym("arb"), sym("i64")]], vec![sym("call"), "rt_acr_alloc_actor_region"], vec![sym("set!"), sym("stk"), sym("astk")], vec![sym("set!"), sym("tc"), sym("atc")], vec![sym("set!"), sym("ns0"), sym("ans")], vec![sym("set!"), sym("rb0"), sym("arb")], vec![sym("if"), vec![sym("=="), sym("stk"), 0], vec![sym("progn"), vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0, -1], vec![sym("if"), vec![sym("u>"), sym("amsg"), 15], vec![sym("call-void"), "rt_acr_msg_free", sym("amsg")]], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_spawn_err"]], vec![sym("ret"), vec![None]]]]]], vec![sym("if"), vec![sym("=="), sym("slab"), 0], vec![sym("progn"), vec![sym("set!"), sym("ns0"), vec![sym("+"), sym("tc"), 123008]], vec![sym("set!"), sym("rb0"), vec![sym("+"), sym("ns0"), sym("nur_bytes")]]], vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_acr_fn_needs_tc", sym("fn_keep")], 0], vec![sym("progn"), vec![sym("set!"), sym("tc"), vec![sym("call"), "rt_acr_tc_fresh"]], vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_free_actor_region", sym("stk"), 0, sym("ns0"), sym("rb0"), sym("stk_bytes")], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]], 0, -1], vec![sym("if"), vec![sym("u>"), sym("amsg"), 15], vec![sym("call-void"), "rt_acr_msg_free", sym("amsg")]], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_spawn_err"]], vec![sym("ret"), vec![None]]]]]]], xa_acr_rt_abi_spawn_publish()]]]]]]]]]
}

/// Emit local and remote actor message delivery.
// local
fn xa_acr_rt_abi_send() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_send",
            vec![vec![sym("pid"), sym("val")], vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pid")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wp"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 0],
                                248
                            ],
                            72
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_not_pid"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("raw_pid"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 8]
                        ],
                        vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("raw_pid"), 32]],
                        vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("raw_pid"), 4294967295]],
                        vec![sym("cur_tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![
                            sym("cur_act"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122888]], 0]
                        ],
                        vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("msg")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("cur_act"), 0],
                            vec![sym("=="), sym("dst_node"), 0],
                            vec![sym("=="), vec![sym("and"), sym("mw"), 7], 0],
                            vec![sym("!="), sym("dst_local"), 1]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cw0"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122896]], 0]
                                ],
                                vec![
                                    sym("ac0"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122944]], 0]
                                ],
                                vec![
                                    sym("ac0_ok"),
                                    sym("b1"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ac0"), 0],
                                        vec![
                                            sym("=="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122952]], 0],
                                            sym("dst_local")
                                        ],
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ac0")], 88], 0]
                                    ]
                                ],
                                vec![
                                    sym("wc0"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("not"), sym("ac0_ok")], vec![sym("!="), sym("cw0"), 0]],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw0")], 104],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("hit"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        sym("ac0_ok"),
                                        sym("ac0"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("wc0"), 0],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw0")], 112],
                                                    sym("dst_local")
                                                ],
                                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("wc0")], 88], 0]
                                            ],
                                            sym("wc0"),
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("hit"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d0"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_acr_deliver_imm_fast", sym("hit"), sym("mw"), sym("cw0")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("d0"), -2],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("d0"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_mbox_full"]],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![sym("ret"), sym("msg")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cur_act"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                        0
                                    ],
                                    0
                                ],
                                vec![sym("call-void"), "rt_w2p_enter_multicore"]
                            ],
                            vec![sym("call"), "rt_acr_current_actor"]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("dst_node"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                sym("dst_node"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                            ],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("acr-no-node"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_no_peer"]],
                                    vec![sym("ret"), vec![None]]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![sym("tailcall"), "rt_acr_node_send_remote", sym("raw_pid"), sym("dst_node"), sym("msg")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pair_buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                            vec![sym("imm"), sym("i64"), 1],
                            vec![sym("enc"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("mw"), 7], 0],
                            vec![sym("set!"), sym("enc"), sym("mw")],
                            vec![
                                sym("let"),
                                vec![vec![sym("true_w"), sym("i64"), vec![sym("val->i64"), vec![sym("true")]]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), vec![sym("and"), sym("mw"), 7], 3],
                                        vec![sym("=="), sym("mw"), 7],
                                        vec![sym("=="), sym("mw"), sym("true_w")]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("enc"),
                                        vec![sym("if"), vec![sym("=="), sym("mw"), sym("true_w")], 6, sym("mw")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("imm"), 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("mw"), 7], 1],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("cw"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("mw"), 1]], 8]
                                                    ],
                                                    vec![
                                                        sym("dw"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("mw"), 1]], 16]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("=="), vec![sym("and"), sym("cw"), 7], 0],
                                                            vec![sym("=="), vec![sym("and"), sym("cw"), 7], 3],
                                                            vec![sym("=="), sym("cw"), 7],
                                                            vec![sym("=="), sym("cw"), sym("true_w")]
                                                        ],
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("=="), vec![sym("and"), sym("dw"), 7], 0],
                                                            vec![sym("=="), vec![sym("and"), sym("dw"), 7], 3],
                                                            vec![sym("=="), sym("dw"), 7],
                                                            vec![sym("=="), sym("dw"), sym("true_w")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("pair_buf")],
                                                            0,
                                                            vec![sym("if"), vec![sym("=="), sym("cw"), sym("true_w")], 6, sym("cw")]
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("pair_buf")],
                                                            8,
                                                            vec![sym("if"), vec![sym("=="), sym("dw"), sym("true_w")], 6, sym("dw")]
                                                        ],
                                                        vec![sym("set!"), sym("imm"), 2],
                                                        vec![sym("set!"), sym("enc"), sym("pair_buf")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("imm"), 0],
                                            vec![sym("set!"), sym("enc"), vec![sym("call"), "rt_acr_wire_encode", sym("msg"), 256]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("is_main"), sym("b1"), vec![sym("=="), sym("dst_local"), 1]]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("not"), sym("is_main")], vec![sym("!="), sym("cur_act"), 0]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ac0"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122944]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("ac0"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122952]], 0],
                                                sym("dst_local")
                                            ],
                                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ac0")], 88], 0]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("d0"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("imm"), 1],
                                                        vec![
                                                            sym("call"),
                                                            "rt_acr_deliver_imm_fast",
                                                            sym("ac0"),
                                                            sym("enc"),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122896]], 0]
                                                        ],
                                                        vec![sym("call"), "rt_acr_deliver_msg", sym("ac0"), sym("enc"), sym("imm")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("and"), vec![sym("<="), sym("d0"), 0], vec![sym("=="), sym("imm"), 0]],
                                                vec![sym("call-void"), "rt_acr_msg_free", sym("enc")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("d0"), -2],
                                                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("d0"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_mbox_full"]],
                                                    vec![sym("ret"), vec![None]]
                                                ]
                                            ],
                                            vec![sym("ret"), sym("msg")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("cur_w"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("not"), sym("is_main")], vec![sym("!="), sym("cur_act"), 0]],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122896]], 0],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("wc"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("cur_w"), 0],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 104],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("wc_hit"),
                                        sym("b1"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("wc"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 112],
                                                sym("dst_local")
                                            ],
                                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("wc")], 88], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("stc"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("!="), sym("cur_w"), 0], vec![sym("not"), sym("wc_hit")]],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 48],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("sc"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("stc"), 0],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127536]], 0],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("sc_hit"),
                                        sym("b1"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("sc"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127544]], 0],
                                                sym("dst_local")
                                            ],
                                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 88], 0]
                                        ]
                                    ],
                                    vec![sym("cache_hit"), sym("b1"), vec![sym("or"), sym("wc_hit"), sym("sc_hit")]],
                                    vec![
                                        sym("act"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            sym("is_main"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_main_act"]], 0],
                                            vec![
                                                sym("if"),
                                                sym("wc_hit"),
                                                sym("wc"),
                                                vec![sym("if"), sym("sc_hit"), sym("sc"), vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("dres"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("act"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            sym("is_main"),
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("=="), sym("imm"), 1], vec![sym("!="), sym("cur_act"), 0]],
                                                    vec![sym("set!"), sym("dres"), vec![sym("call"), "rt_acr_mlane_push", sym("act"), sym("enc")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("dres"), 0],
                                                    vec![
                                                        sym("set!"),
                                                        sym("dres"),
                                                        vec![sym("call"), "rt_acr_deliver_msg", sym("act"), sym("enc"), sym("imm")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("dres"),
                                                vec![sym("call"), "rt_acr_deliver_msg", sym("act"), sym("enc"), sym("imm")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("not"), sym("is_main")], vec![sym("not"), sym("cache_hit")]],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("!="), sym("cur_w"), 0],
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122944]], 0],
                                                        0
                                                    ],
                                                    vec![
                                                        sym(">"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]], 0],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("lmp"),
                                                            sym("i64"),
                                                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 48], 127584]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lmp")], 0],
                                                            sym("dst_local")
                                                        ],
                                                        vec![sym("call-void"), "rt_acr_wsc_set", sym("cur_w"), sym("act"), sym("dst_local")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("lmp")], 0, sym("dst_local")],
                                                            vec![sym("call-void"), "rt_acr_desc_release", sym("act")]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("cur_act"), 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("old_ac"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122944]], 0]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122944]],
                                                            0,
                                                            sym("act")
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("cur_tc"), 122952]],
                                                            0,
                                                            sym("dst_local")
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("old_ac"), 0],
                                                            vec![sym("call-void"), "rt_acr_desc_release", sym("old_ac")]
                                                        ]
                                                    ],
                                                    vec![sym("call-void"), "rt_acr_desc_release", sym("act")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("<="), sym("dres"), 0], vec![sym("=="), sym("imm"), 0]],
                                    vec![sym("call-void"), "rt_acr_msg_free", sym("enc")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("dres"), -2],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("dres"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_mbox_full"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![sym("ret"), sym("msg")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit packed-vector detachment and page-move accounting.
// local
fn xa_acr_rt_abi_move_detach() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_mv_detach",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("msg")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("mw"), 7], 5], vec![sym("ret"), 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("mw"), 5]],
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 255]],
                        vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("and"), vec![sym("!="), sym("sub"), 136], vec![sym("!="), sym("sub"), 56]],
                            vec![sym("u<"), sym("totb"), 65536],
                            vec![sym("u>"), sym("totb"), 268435472],
                            vec![
                                sym("!="),
                                sym("totb"),
                                vec![
                                    sym("+"),
                                    16,
                                    vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8], 3]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                            vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("not"),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("ns"), 0],
                                        vec![sym("u>="), sym("obj"), sym("ns")],
                                        vec![sym("u<="), vec![sym("+"), sym("obj"), sym("totb")], sym("ne")]
                                    ],
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("os"), 0],
                                        vec![sym("u>="), sym("obj"), sym("os")],
                                        vec![sym("u<="), vec![sym("+"), sym("obj"), sym("totb")], sym("ob")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("arch-id")], 1],
                                    vec![sym("and"), vec![sym("+"), sym("obj"), 16399], -16384],
                                    vec![sym("and"), vec![sym("+"), sym("obj"), 4111], -4096]
                                ]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("arch-id")], 1],
                                    vec![sym("and"), vec![sym("+"), sym("obj"), sym("totb")], -16384],
                                    vec![sym("and"), vec![sym("+"), sym("obj"), sym("totb")], -4096]
                                ]
                            ],
                            vec![sym("len"), sym("i64"), vec![sym("-"), sym("b"), sym("a")]],
                            vec![sym("h"), sym("i64"), vec![sym("-"), sym("a"), sym("obj")]],
                            vec![sym("tl"), sym("i64"), vec![sym("-"), vec![sym("+"), sym("obj"), sym("totb")], sym("b")]],
                            vec![
                                sym("tok"),
                                sym("i64"),
                                vec![sym("call"), "rt_w2p_msg_alloc", vec![sym("+"), 40, vec![sym("+"), sym("h"), sym("tl")]]]
                            ],
                            vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                            vec![
                                sym("pinned"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("os"), 0],
                                        vec![sym("u>="), sym("obj"), sym("os")],
                                        vec![sym("u<="), vec![sym("+"), sym("obj"), sym("totb")], vec![sym("tc-load"), sym("old-bump")]],
                                        vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], 1], 0]
                                    ],
                                    0,
                                    1
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tok"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![vec![sym("pg"), sym("i64"), -1]],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("x86-64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_acr_pagesz"], 4096],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("call"), "rt_acr_mv_pin_ok", sym("pinned")], 0],
                                            vec![
                                                sym("set!"),
                                                sym("pg"),
                                                vec![sym("call"), "rt_acr_sys_mremap", sym("a"), sym("len"), sym("len"), 5, 0]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("portable"), vec![sym("set!"), sym("pg"), -1]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<="), sym("pg"), 0],
                                    vec![sym("u>"), sym("pg"), -4096],
                                    vec![sym("!="), vec![sym("and"), sym("pg"), 4095], 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("pg"), vec![sym("sys"), sym("mmap"), 0, sym("len"), 3, 34, -1, 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("pg"), 0], vec![sym("u>"), sym("pg"), -4096]],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_w2p_msg_free", sym("tok")], vec![sym("ret"), 0]]
                                    ],
                                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("pg")], vec![sym("i64->ptr"), sym("a")], sym("len")],
                                    vec![sym("call-void"), "rt_acr_madvise_inward", sym("a"), sym("b")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("os"), 0],
                                        vec![sym("u>="), sym("obj"), sym("os")],
                                        vec![sym("u<="), vec![sym("+"), sym("obj"), sym("totb")], vec![sym("tc-load"), sym("old-bump")]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 184]],
                                        0,
                                        1
                                    ]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tok"), 64]],
                                vec![sym("i64->ptr"), sym("obj")],
                                sym("h")
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("tok"), 64], sym("h")]],
                                vec![sym("i64->ptr"), sym("b")],
                                sym("tl")
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("obj")],
                                0,
                                vec![sym("or"), 4096, sym("sub")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8, 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("obj")],
                                16,
                                vec![sym("or"), vec![sym("shl"), vec![sym("-"), sym("totb"), 16], 8], 16]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tok")], 16, vec![sym("shl"), 1, 57]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tok")], 24, sym("pg")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tok")], 32, sym("len")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tok")], 40, sym("h")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tok")], 48, sym("tl")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tok")], 56, sym("totb")],
                            vec![sym("ret"), sym("tok")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_mv_drop",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("pg"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 24]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("pg"), 0],
                    vec![
                        sym("sys-void"),
                        sym("munmap"),
                        sym("pg"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 32]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w2p_msg_free", sym("m")]
        ],
        vec![
            sym("routine"),
            "rt_acr_mv_pin_ok",
            vec![vec![sym("pinned"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("pinned"), 0], vec![sym("ret"), 1]],
            vec![
                sym("if"),
                vec![
                    sym("<="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_mv_pin_budget"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![
                        sym(">"),
                        vec![
                            sym("xadd"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_mv_pin_budget"]],
                            0,
                            -1
                        ],
                        0
                    ],
                    1,
                    0
                ]
            ]
        ]
    ]
}

/// Emit the old-generation allocation path for adopting packed vectors.
// local
fn xa_acr_rt_abi_move_old_space() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_mv_old_bump",
            vec![vec![sym("sz0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u>"), sym("sz0"), 536870912], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sz"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("sz0"), 0],
                            8,
                            vec![sym("and"), vec![sym("+"), sym("sz0"), 7], -8]
                        ]
                    ],
                    vec![sym("mcap"), sym("i64"), vec![sym("call"), "rt_w1s_max_heap_cap"]],
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("mcap"), 0], vec![sym("u>"), sym("sz"), sym("mcap")]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("os"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("alt_s"), sym("i64"), vec![sym("tc-load"), sym("old-alt-start")]],
                            vec![sym("alt_e"), sym("i64"), vec![sym("tc-load"), sym("old-alt-end")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("alt_s"), 1], 0],
                            vec![sym("call-void"), "rt_w1s_ring_leave", 0, 0],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("alt_s"), 0], vec![sym("u>"), sym("alt_e"), sym("alt_s")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("munmap"), sym("alt_s"), vec![sym("-"), sym("alt_e"), sym("alt_s")]],
                                    vec![sym("tc-store"), sym("old-alt-start"), 0],
                                    vec![sym("tc-store"), sym("old-alt-end"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("isz"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1s_old_init_sz", sym("sz"), vec![sym("tc-load"), sym("nursery-size")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1s_old_try_init", sym("isz")], 0],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                        vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), vec![sym("+"), sym("ob"), sym("sz")], sym("oe")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                vec![sym("os1"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                                vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                                vec![
                                    sym("used_n"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>="), sym("cur_hp"), sym("ns")]],
                                        vec![sym("-"), sym("cur_hp"), sym("ns")],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("old_used"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("u>="), sym("ob"), sym("os1")], vec![sym("-"), sym("ob"), sym("os1")], 0]
                                ],
                                vec![
                                    sym("need0"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), vec![sym("+"), sym("old_used"), sym("used_n")], sym("sz")], 4096]
                                ],
                                vec![sym("min_sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("need0"), 4095], -4096]]
                            ],
                            vec![sym("if"), vec![sym("u>"), sym("min_sz"), 4294967296], vec![sym("ret"), 0]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], 1], 0],
                                    vec![sym("u>"), sym("min_sz"), 1073741824]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pm"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("min_sz"), 3, 34, -1, 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("pm"), 0], vec![sym("u>"), sym("pm"), -4096]],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("sys-void"), sym("munmap"), sym("pm"), sym("min_sz")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                    2
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                                        vec![
                                            sym("sbhp"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("used"), sym("i64"), vec![sym("-"), sym("cur_hp"), sym("sbhp")]],
                                                vec![
                                                    sym("mlft"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("used"), sym("mlft")],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0, 0],
                                                    vec![sym("ret"), 0]
                                                ]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]],
                                                0,
                                                vec![sym("-"), sym("mlft"), sym("used")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                                                0,
                                                sym("cur_hp")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("orig_hl"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("!="), sym("orig_hl"), 0], vec![sym("hl-set"), sym("orig_hl")]]
                                    ]
                                ]
                            ],
                            vec![sym("tc-store"), sym("is-major"), sym("sz")],
                            vec![sym("call-void"), "rt_gc_entry"],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                    2
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("nhp"), sym("i64"), vec![sym("hp-get")]],
                                        vec![sym("nhl"), sym("i64"), vec![sym("hl-get")]],
                                        vec![
                                            sym("mlft2"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                        ],
                                        vec![
                                            sym("avail2"),
                                            sym("i64"),
                                            vec![sym("if"), vec![sym("u>="), sym("nhl"), sym("nhp")], vec![sym("-"), sym("nhl"), sym("nhp")], 0]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0, sym("nhl")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0, sym("nhp")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0, sym("nhp")],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("mlft2"), sym("avail2")],
                                        vec![sym("hl-set"), vec![sym("+"), sym("nhp"), sym("mlft2")]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ob"), vec![sym("tc-load"), sym("old-bump")]],
                            vec![sym("set!"), sym("oe"), vec![sym("tc-load"), sym("old-end")]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("old-start")], 0],
                                    vec![sym("u>"), vec![sym("+"), sym("ob"), sym("sz")], sym("oe")]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![sym("tc-store"), sym("old-bump"), vec![sym("+"), sym("ob"), sym("sz")]],
                    vec![
                        sym("tc-store"),
                        sym("gc-bytes-alloc"),
                        vec![sym("+"), vec![sym("tc-load"), sym("gc-bytes-alloc")], sym("sz")]
                    ],
                    vec![sym("ret"), sym("ob")]
                ]
            ]
        ]
    ]
}

/// Emit packed-vector adoption and linear send.
// local
fn xa_acr_rt_abi_move_adopt() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_mv_adopt",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("pg"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 24]],
                    vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 32]],
                    vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 40]],
                    vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 48]],
                    vec![sym("totb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 56]],
                    vec![
                        sym("al"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("totb"), 4194304],
                            2097152,
                            vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]
                        ]
                    ],
                    vec![sym("sz"), sym("i64"), vec![sym("+"), sym("totb"), sym("al")]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("pg")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, sym("len")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0, sym("m")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("p"), sym("i64"), vec![sym("call"), "rt_acr_mv_old_bump", sym("sz")]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0, 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("p"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_mv_drop", sym("m")],
                            vec![sym("call-void"), "rt_gc_oom"],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("q2"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    sym("p"),
                                    vec![
                                        sym("and"),
                                        vec![sym("-"), vec![sym("-"), sym("pg"), sym("h")], sym("p")],
                                        vec![sym("-"), sym("al"), 1]
                                    ]
                                ]
                            ],
                            vec![sym("dst"), sym("i64"), vec![sym("+"), sym("q2"), sym("h")]],
                            vec![sym("gap"), sym("i64"), vec![sym("-"), sym("q2"), sym("p")]],
                            vec![
                                sym("tail"),
                                sym("i64"),
                                vec![sym("-"), vec![sym("+"), sym("p"), sym("sz")], vec![sym("+"), sym("q2"), sym("totb")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("gap"), 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("p")],
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("gap"), 8], 16]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("tail"), 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("q2"), sym("totb")]],
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("tail"), 8], 16]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("psz"), sym("i64"), vec![sym("call"), "rt_acr_pagesz"]],
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("psz"), 0],
                                            vec![
                                                sym("!="),
                                                vec![sym("and"), vec![sym("or"), sym("dst"), sym("len")], vec![sym("-"), sym("psz"), 1]],
                                                0
                                            ]
                                        ],
                                        -22,
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("call"),
                                                    "rt_acr_mv_pin_ok",
                                                    vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], 1]
                                                ],
                                                0
                                            ],
                                            -22,
                                            vec![sym("call"), "rt_acr_sys_mremap", sym("pg"), sym("len"), sym("len"), 3, sym("dst")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rc"), sym("dst")],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 184]], 0, 1],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 24, 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("rc"), -22],
                                            vec![sym("!="), sym("rc"), -1],
                                            vec![sym("!="), sym("rc"), -38],
                                            vec![sym("!="), sym("rc"), -13]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("rr"),
                                                    sym("i64"),
                                                    vec![sym("sys"), sym("mmap"), sym("dst"), sym("len"), 3, 1048610, -1, 0]
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 184]], 0, 1],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("rr"), sym("dst")],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym(">"), sym("rr"), 0], vec![sym("u<="), sym("rr"), -4096]],
                                                        vec![sym("sys-void"), sym("munmap"), sym("rr"), sym("len")]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("old-alt-start")], 1], 0],
                                                        vec![
                                                            sym("call-void"),
                                                            "rt_w1s_ring_leave",
                                                            vec![sym("tc-load"), sym("old-start")],
                                                            vec![sym("tc-load"), sym("old-end")]
                                                        ]
                                                    ],
                                                    vec![sym("call-void"), "rt_acr_mv_drop", sym("m")],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("or"), vec![sym("=="), sym("rc"), -12], vec![sym("=="), sym("rr"), -12]],
                                                        vec![sym("call-void"), "rt_gc_oom"],
                                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_mv_remap"]]
                                                    ],
                                                    vec![sym("ret"), vec![None]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dst")], vec![sym("i64->ptr"), sym("pg")], sym("len")]
                                ]
                            ]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), sym("q2")],
                            vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 64]],
                            sym("h")
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("len")]],
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 64], sym("h")]],
                            sym("tl")
                        ],
                        vec![sym("call-void"), "rt_acr_mv_drop", sym("m")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("q2"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_send_move",
            vec![vec![sym("pid"), sym("val")], vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 32],
            vec![
                sym("let"),
                vec![vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pid")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wp"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 0],
                                248
                            ],
                            72
                        ]
                    ],
                    vec![sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("raw_pid"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 8]
                        ],
                        vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("raw_pid"), 32]],
                        vec![
                            sym("my_node"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("dst_node"), sym("my_node")],
                            vec![sym("!="), sym("dst_node"), 0]
                        ],
                        vec![sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                0
                            ],
                            0
                        ],
                        vec![sym("call-void"), "rt_w2p_enter_multicore"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]], 122888],
                            0
                        ],
                        vec![sym("call"), "rt_acr_current_actor"]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tok"), sym("i64"), vec![sym("call"), "rt_acr_mv_detach", sym("msg")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tok"), 0],
                            vec![sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("raw_pid"), 4294967295]],
                                vec![sym("is_main"), sym("b1"), vec![sym("=="), sym("dst_local"), 1]],
                                vec![
                                    sym("act"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        sym("is_main"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_main_act"]], 0],
                                        vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]
                                    ]
                                ],
                                vec![sym("dres"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("act"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("dres"), vec![sym("call"), "rt_acr_deliver_msg", sym("act"), sym("tok"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("not"), sym("is_main")],
                                        vec![sym("call-void"), "rt_acr_desc_release", sym("act")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("dres"), 0],
                                vec![sym("call-void"), "rt_acr_mv_drop", sym("tok")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("dres"), -2],
                                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("dres"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_mbox_full"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("ret"), sym("msg")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit packed-vector receive wrappers and the plain receive fast path.
// local
fn xa_acr_rt_abi_recv() -> Val {
    vec![vec![sym("routine"), "rt_acr_recv_vec_kind", vec![vec![sym("ms"), sym("val")], vec![sym("sub"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 32], vec![sym("let"), vec![vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("ms")]], vec![sym("v"), sym("val"), vec![None]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("wm"), 7], 0], vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("<"), sym("wm"), 0], vec![sym("set!"), sym("v"), vec![sym("call"), "rt_acr_recv"]], vec![sym("let"), vec![vec![sym("r"), sym("val"), vec![sym("call"), "rt_acr_recv_timeout", sym("ms")]]], vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("r")], 7], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_mv_timeout"]], vec![sym("ret"), vec![None]]]], vec![sym("set!"), sym("v"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("r")], 1]], 16]]]], vec![sym("let"), vec![vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("vw"), 7], 5], vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]], 0], 255], sym("sub")]], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_mv_kind"]], vec![sym("ret"), vec![None]]]], vec![sym("ret"), sym("v")]]]], vec![sym("routine"), "rt_acr_recv_i64_vec", vec![vec![sym("ms"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("tailcall"), "rt_acr_recv_vec_kind", sym("ms"), 136]], vec![sym("routine"), "rt_acr_recv_f64_vec", vec![vec![sym("ms"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("tailcall"), "rt_acr_recv_vec_kind", sym("ms"), 56]], vec![sym("routine"), "rt_acr_recv_slow", None, sym("->"), vec![sym("val")], vec![sym("let-mv"), vec![vec![sym("mv"), sym("val")], vec![sym("ok"), sym("i64")]], vec![sym("call"), "rt_acr_recv_mbox_impl", -1], vec![sym("ret"), sym("mv")]]], vec![sym("routine"), "rt_acr_recv_pbatch", None, sym("->"), vec![sym("val")], vec![sym("let"), vec![vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]], 0]]], xa_acr_links_recv_pbatch_form(None), vec![sym("tailcall"), "rt_acr_recv_slow"]]], vec![sym("routine"), "rt_acr_recv", None, sym("->"), vec![sym("val")], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 32], 0]], vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]], vec![sym("let"), vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]], vec![sym("impl"), vec![sym("acr-no-recv-stash"), vec![sym("progn")]], vec![sym("portable"), vec![sym("let"), vec![vec![sym("chk_st"), sym("i64"), 0]], vec![sym("impl"), vec![sym("acr-open-stash"), vec![sym("set!"), sym("chk_st"), 1]], vec![sym("portable"), vec![sym("set!"), sym("chk_st"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122968]], 0]]]], vec![sym("if"), vec![sym("!="), sym("chk_st"), 0], vec![sym("let"), vec![vec![sym("st"), sym("val"), vec![sym("tc-load"), sym("root-stash")]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("st")], 7], 1], vec![sym("let"), vec![vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("st")], 1]], 8]], vec![sym("tl"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("st")], 1]], 16]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("hd")], 7], 1], vec![sym("tailcall"), "rt_w2p_err_type_val"]], vec![sym("tc-store"), sym("root-stash"), sym("tl")], vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hd")], 1]], 8]]]]]]]]], vec![sym("let"), vec![vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("act"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2]], vec![sym("progn"), vec![sym("let"), vec![vec![sym("hw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122960]], 0]]], vec![sym("if"), vec![sym("!="), sym("hw"), 0], vec![sym("let"), vec![vec![sym("word"), sym("i64"), vec![sym("xor"), sym("hw"), 3]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122960]], 0, 0], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 0], vec![sym("ret"), vec![sym("i64->val"), sym("word")]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word")]]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word")]]]]]], vec![sym("if"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 232], 0], vec![sym("tailcall"), "rt_acr_recv_pbatch"]], vec![sym("if"), vec![sym("<="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]], 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_eff_cap"]], 0]], vec![sym("let"), vec![vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("act"), 64]]], vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("mlk")]], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("tailcall"), "rt_acr_recv_slow"]]], vec![sym("let"), vec![vec![sym("iw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 200]]], vec![sym("if"), vec![sym("!="), sym("iw"), 0], vec![sym("let"), vec![vec![sym("word"), sym("i64"), vec![sym("xor"), sym("iw"), 3]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 200, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 168], 1]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 0], vec![sym("ret"), vec![sym("i64->val"), sym("word")]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word")]]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word")]]]]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_glane_any"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 152], 0]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0], vec![sym("tailcall"), "rt_acr_recv_slow"]]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 72], 0], vec![sym("let"), vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122896]], 0]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("w"), 0], vec![sym("<"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120], 64], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0]], vec![sym("let"), vec![vec![sym("next"), sym("i64"), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80, 0]]], vec![sym("if"), vec![sym("!="), sym("next"), 0], vec![sym("let"), vec![vec![sym("nsp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 24]], vec![sym("ntc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 32]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("nsp"), 0], vec![sym("!="), sym("ntc"), 0]], vec![sym("let"), vec![vec![sym("streak"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 4], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122896]], 0, sym("w")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 16, 1], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122912]], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122928]], 0, 0], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("next")], 192], 2], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122880]], 0, 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88, sym("next")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 96, sym("act")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120, vec![sym("+"), sym("streak"), 1]], vec![sym("call-void"), "rt_acr_ctx_switch", vec![sym("+"), sym("act"), 24], sym("nsp"), sym("ntc")], vec![sym("let*"), vec![vec![sym("tc2"), sym("i64"), vec![sym("tc-load"), sym("base")]], vec![sym("w2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc2"), 122896]], 0]]], vec![sym("if"), vec![sym("!="), sym("w2"), 0], vec![sym("let"), vec![vec![sym("prev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w2")], 96]]], vec![sym("if"), vec![sym("!="), sym("prev"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w2")], 96, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 64, 0]]]]], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2], vec![sym("let"), vec![vec![sym("hw2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc2"), 122960]], 0]]], vec![sym("if"), vec![sym("!="), sym("hw2"), 0], vec![sym("let"), vec![vec![sym("word2"), sym("i64"), vec![sym("xor"), sym("hw2"), 3]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc2"), 122960]], 0, 0], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word2"), 7], 0], vec![sym("ret"), vec![sym("i64->val"), sym("word2")]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("word2"), 7], 2], vec![sym("ret"), vec![sym("call"), "rt_acr_decode_local_down", sym("word2")]]], vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("word2"), 6], vec![sym("true")], vec![sym("i64->val"), sym("word2")]]]]]]]], vec![sym("tailcall"), "rt_acr_recv_slow"]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80, sym("next")]]]]]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mlk")], 0, 0]]]]]], vec![sym("tailcall"), "rt_acr_recv_slow"]]]]
}

/// Emit timed receive and raw mailbox receive entrypoints.
// local
fn xa_acr_rt_abi_recv_timeout() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_recv_timeout",
            vec![vec![sym("ms"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("ms")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wm"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("impl"),
                    vec![sym("acr-no-recv-stash"), vec![sym("progn")]],
                    vec![
                        sym("portable"),
                        vec![
                            sym("let"),
                            vec![vec![sym("chk_st"), sym("i64"), 0]],
                            vec![
                                sym("impl"),
                                vec![sym("acr-open-stash"), vec![sym("set!"), sym("chk_st"), 1]],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("set!"),
                                        sym("chk_st"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122968]],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("chk_st"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("st"), sym("val"), vec![sym("tc-load"), sym("root-stash")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("st")], 7], 1],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("env"),
                                                    sym("val"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("st")], 1]],
                                                        8
                                                    ]
                                                ],
                                                vec![
                                                    sym("tl"),
                                                    sym("val"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("st")], 1]],
                                                        16
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("env")], 7], 1],
                                                vec![sym("tailcall"), "rt_w2p_err_type_val"]
                                            ],
                                            vec![sym("tc-store"), sym("root-stash"), sym("tl")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("hd"),
                                                        sym("val"),
                                                        vec![
                                                            sym("load"),
                                                            sym("val"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("env")], 1]],
                                                            8
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("ok_s"),
                                                        sym("val"),
                                                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "acr_d_sym_ok"]]
                                                    ]
                                                ],
                                                vec![sym("ret"), vec![sym("call"), "rt_b_cons", sym("ok_s"), sym("hd")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("m"), sym("i64"), vec![sym("sar"), sym("wm"), 3]],
                        vec![
                            sym("mc"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("m"), 4611686018427], 4611686018427, sym("m")]
                        ],
                        vec![sym("dl"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("m"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]],
                                    0
                                ],
                                0
                            ],
                            vec![sym("set!"), sym("dl"), vec![sym("-"), -2, vec![sym("*"), sym("mc"), 1000000]]],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("mv0"), sym("val")], vec![sym("ok0"), sym("i64")]],
                                vec![sym("call"), "rt_acr_recv_mbox_impl", 0],
                                vec![sym("if"), vec![sym("!="), sym("ok0"), 0], vec![sym("tailcall"), "rt_acr_ok_cons", sym("mv0")]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("now"), 0],
                                        vec![
                                            sym("set!"),
                                            sym("dl"),
                                            vec![sym("call"), "rt_acr_dl_after", sym("now"), vec![sym("*"), sym("mc"), 1000000]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("mv"), sym("val")], vec![sym("ok"), sym("i64")]],
                        vec![sym("call"), "rt_acr_recv_mbox_impl", sym("dl")],
                        vec![sym("if"), vec![sym("=="), sym("ok"), 0], vec![sym("ret"), vec![None]]],
                        vec![sym("tailcall"), "rt_acr_ok_cons", sym("mv")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_ok_cons",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("msg_keep"), sym("val"), sym("msg")],
                    vec![
                        sym("ok_w"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sym_ok"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ok_w"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("ok_w"),
                            vec![sym("val->i64"), vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "acr_d_sym_ok"]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ok_w"), 7], 3],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sym_ok"]],
                                0,
                                sym("ok_w")
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("call"), "rt_b_cons", vec![sym("i64->val"), sym("ok_w")], sym("msg_keep")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_recv_deadline",
            vec![vec![sym("ms"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("ms")]]],
                vec![sym("if"), vec![sym("=="), sym("wm"), 7], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wm"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sar"), sym("wm"), 3]]],
                    vec![sym("if"), vec![sym("<="), sym("m"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("mc"),
                                sym("i64"),
                                vec![sym("if"), vec![sym(">"), sym("m"), 1000000000], 1000000000, sym("m")]
                            ],
                            vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("dl"), sym("i64"), vec![sym("+"), sym("now"), vec![sym("*"), sym("mc"), 1000000]]],
                                vec![sym("mx"), sym("i64"), 1152921504606846975]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("fix-word"),
                                    vec![sym("shl"), vec![sym("if"), vec![sym("u>"), sym("dl"), sym("mx")], sym("mx"), sym("dl")], 3]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_recv_mbox_raw",
            vec![vec![sym("dl"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 32],
            vec![
                sym("let"),
                vec![vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dl")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wd"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("mv"), sym("val")], vec![sym("ok"), sym("i64")]],
                    vec![
                        sym("call"),
                        "rt_acr_recv_mbox_impl",
                        vec![sym("if"), vec![sym("<"), sym("wd"), 0], -1, vec![sym("sar"), sym("wd"), 3]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("ok"), 0], vec![sym("ret"), vec![None]]],
                    vec![sym("tailcall"), "rt_acr_ok_cons", sym("mv")]
                ]
            ]
        ]
    ]
}

/// Emit local and remote actor monitoring.
// local
fn xa_acr_rt_abi_monitor() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_monitor",
            vec![vec![sym("pid"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 32],
            vec![
                sym("let"),
                vec![vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pid")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wp"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 5]], 0],
                                248
                            ],
                            72
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_not_pid"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("call-void"), "rt_w2p_enter_multicore"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc0"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![
                            sym("self_act0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc0"), 122888]], 0]
                        ],
                        vec![
                            sym("self_act"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("self_act0"), 0],
                                sym("self_act0"),
                                vec![sym("call"), "rt_acr_current_actor"]
                            ]
                        ],
                        vec![
                            sym("raw_pid"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pid")], 5]],
                                8
                            ]
                        ],
                        vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("raw_pid"), 32]],
                        vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("raw_pid"), 4294967295]],
                        vec![
                            sym("my_node"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("dst_node"), sym("my_node")],
                            vec![sym("=="), sym("dst_node"), 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("cur_w"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc0"), 122896]], 0]
                                    ],
                                    vec![
                                        sym("cached"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("cur_w"), 0],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 104],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("cache_hit"),
                                        sym("b1"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("cached"), 0],
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 112],
                                                sym("dst_local")
                                            ],
                                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cached")], 88], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("target"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            sym("cache_hit"),
                                            sym("cached"),
                                            vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("target"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("target"), 64]],
                                            vec![
                                                sym("wid"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 0]
                                            ],
                                            vec![sym("spill"), sym("i64"), 0]
                                        ],
                                        vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 88], 0],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 240], 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 240, sym("wid")],
                                                    vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("not"), sym("cache_hit")],
                                                        vec![sym("call-void"), "rt_acr_desc_release", sym("target")]
                                                    ],
                                                    vec![sym("ret"), vec![sym("true")]]
                                                ],
                                                vec![sym("set!"), sym("spill"), 1]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("spill"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("mn"), sym("i64"), vec![sym("call"), "rt_w2p_mon_alloc"]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("mn"), 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("not"), sym("cache_hit")],
                                                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")]
                                                        ],
                                                        vec![sym("call-void"), "rt_gc_oom"],
                                                        vec![sym("ret"), vec![None]]
                                                    ]
                                                ],
                                                vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 88], 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mn")], 0, sym("wid")],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("mn")],
                                                            8,
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 96]
                                                        ],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 96, sym("mn")],
                                                        vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("not"), sym("cache_hit")],
                                                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")]
                                                        ],
                                                        vec![sym("ret"), vec![sym("true")]]
                                                    ]
                                                ],
                                                vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                                vec![sym("call-void"), "rt_w2p_mon_free", sym("mn")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("not"), sym("cache_hit")],
                                            vec![sym("call-void"), "rt_acr_desc_release", sym("target")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("pid_keep"), sym("val"), sym("pid")],
                                    vec![
                                        sym("np"),
                                        sym("val"),
                                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "acr_d_sym_noproc"]]
                                    ],
                                    vec![
                                        sym("dn"),
                                        sym("val"),
                                        vec![sym("call"), "rt_b_string_to_symbol", vec![sym("data"), "acr_d_sym_down"]]
                                    ],
                                    vec![sym("tail1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("np"), vec![None]]],
                                    vec![sym("tail2"), sym("val"), vec![sym("call"), "rt_b_cons", sym("pid_keep"), sym("tail1")]],
                                    vec![sym("msg_val"), sym("val"), vec![sym("call"), "rt_b_cons", sym("dn"), sym("tail2")]],
                                    vec![sym("enc"), sym("i64"), vec![sym("call"), "rt_acr_wire_encode", sym("msg_val"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("call"), "rt_acr_deliver_msg", sym("self_act"), sym("enc"), 0], 0],
                                    vec![sym("call-void"), "rt_acr_msg_free", sym("enc")]
                                ],
                                vec![sym("ret"), vec![sym("true")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ref"),
                                sym("i64"),
                                vec![
                                    sym("xadd"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rmon_next_ref"]],
                                    0,
                                    1
                                ]
                            ]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("acr-no-node"),
                                vec![sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("my_lid"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 0],
                                                4294967295
                                            ]
                                        ],
                                        vec![sym("peer"), sym("i64"), vec![sym("call"), "rt_w2p_peer_lookup", sym("dst_node")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("peer"), 0],
                                            vec![sym("<"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8], 0]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("ref"), 3]]]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_acr_reactor_ensure"],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("rc"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_acr_node_send_mon_req",
                                                    sym("raw_pid"),
                                                    sym("dst_node"),
                                                    sym("peer"),
                                                    sym("my_node"),
                                                    sym("my_lid"),
                                                    sym("ref")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("rc"), 0],
                                            vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("rc"), 0],
                                            vec![sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("ref"), 3]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Return Alien-S v2 routines implementing the 7 ACR actor ABI entries and mailbox recv engine.
// local
fn xa_acr_rt_abi_routines() -> Val {
    vec![unquote_splicing(xa_acr_rt_abi_park_gc_move()), unquote_splicing(xa_acr_rt_abi_park_evac()), unquote_splicing(xa_acr_rt_abi_park_restore()), unquote_splicing(xa_acr_rt_abi_park_timers()), unquote_splicing(xa_acr_rt_abi_recv_decode_wire()), unquote_splicing(xa_acr_rt_abi_mailbox_recv()), unquote_splicing(xa_acr_rt_abi_self()), unquote_splicing(xa_acr_rt_abi_make_ref()), unquote_splicing(xa_acr_rt_abi_spawn_helpers()), unquote_splicing(xa_acr_rt_abi_spawn_pick()), unquote_splicing(xa_acr_rt_abi_spawn()), unquote_splicing(xa_acr_rt_abi_send()), unquote_splicing(xa_acr_rt_abi_move_detach()), unquote_splicing(xa_acr_rt_abi_move_old_space()), unquote_splicing(xa_acr_rt_abi_move_adopt()), unquote_splicing(xa_acr_rt_abi_recv()), unquote_splicing(xa_acr_rt_abi_recv_timeout()), unquote_splicing(xa_acr_rt_abi_monitor())]
}

/// Wrap the exit-signal cancellation site, which can only have work once the reactor is reachable.
/// Each pending cell is a singleton visit task or nil to join two rebuilt children.
// local
fn xa_acr_rt_gate_cancel(pending: Val, done: Val, hits: Val) -> Val {
    if pending.is_none() {
        if (hits == 1) {
            head(done)
        } else {
            panic!("{}", "ACR force-exit reactor hook changed");
        }
    } else {
        let task = head(pending);
        let rest = tail(pending);
        let x = head(task);
        if task.is_none() {
            xa_acr_rt_gate_cancel(rest, cons(cons(head(tail(done)), head(done)), tail(tail(done))), hits)
        } else if (x == vec![
            sym("if"),
            vec![sym("!="), sym("marked"), 0],
            vec![sym("call-void"), "rt_acr_reactor_cancel_actor", sym("target")]
        ]) {
            xa_acr_rt_gate_cancel(rest, cons(
                vec![sym("impl"), vec![sym("acr-no-reactor"), vec![sym("progn")]], vec![sym("portable"), x]],
                done
            ), al_wrap((hits + 1)))
        } else if pairp(x) {
            xa_acr_rt_gate_cancel(cons(vec![head(x)], cons(vec![tail(x)], cons(None, rest))), done, hits)
        } else {
            xa_acr_rt_gate_cancel(rest, cons(x, done), hits)
        }
    }
}

/// Preserve the demonitor header and capability check; without a transport no remote registration can exist.
// local
fn xa_acr_rt_gate_demonitor(xs: Val, n: Val, head_2: Val) -> Val {
    if (n == 0) {
        xa_rev_prepend(
            head_2,
            vec![
                vec![
                    sym("impl"),
                    vec![sym("acr-no-node"), vec![sym("ret"), vec![sym("true")]]],
                    cons(sym("portable"), xs)
                ]
            ]
        )
    } else {
        xa_acr_rt_gate_demonitor(tail(xs), al_wrap((n - 1)), cons(head(xs), head_2))
    }
}

/// Attach compile-time gates to the two passive observers supplied by the supervision runtime.
// local
fn xa_acr_rt_gate_links(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        let nm = xa_air_rt_routine_name(f);
        xa_acr_rt_gate_links(tail(fs), cons(
            (if (nm == "rt_acr_otp_force_exit") { xa_acr_rt_gate_cancel(vec![vec![f]], None, 0) } else { (if (nm == "rt_acr_demonitor") { if (nth(5, f) == vec![sym("call-void"), "rt_w1s_chk_cap", 32]) {
                xa_acr_rt_gate_demonitor(f, 6, None)
            } else {
                panic!("{}", "ACR demonitor capability guard changed")
            } } else { f }) }),
            acc
        ))
    }
}

/// Return the complete list of trusted Alien-S v2 (data ...) and (routine ...) forms for the ACR runtime.
pub fn xa_acr_rt_forms() -> Val {
    xa_acr_rt_concat(vec![
        xa_acr_rt_data_forms(),
        xa_acr_links_data_forms(),
        xa_acr_rt_core_routines(),
        xa_acr_rt_sched_routines(),
        xa_acr_rt_abi_routines(),
        xa_acr_rt_nursery_routines(),
        xa_acr_rt_gate_links(xa_acr_links_routines(), None),
        vec![xa_air_rt_w1s_rt_gc_run_form_for(true)]
    ])
}

/// Return signature allowlist entries for fresh-TC, capture-pool, old-gen slab pool, and Linux vDSO helpers.
// local
fn xa_acr_rt_expected_sigs_w9b() -> Val {
    vec![
        vec!["rt_acr_tc_bump", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_tc_get_ex", None, vec!["i64", "i64"]],
        vec!["rt_acr_tc_alloc_ex", None, vec!["i64", "i64"]],
        vec!["rt_acr_cap_pgz", None, vec!["i64"]],
        vec!["rt_acr_cap_alloc", None, vec!["i64"]],
        vec!["rt_acr_cap_release", vec!["i64", "i64"], None],
        vec!["rt_acr_cap_reclaim_idle", vec!["i64", "i64", "i64"], None],
        vec![
            "rt_acr_cap_copy_one_small",
            vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
            vec!["i64"]
        ],
        vec!["rt_acr_copy_capture", vec!["val", "i64"], vec!["val", "i64", "i64", "i64"]],
        vec!["rt_acr_old_bucket", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_old_soft_end", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_old_pool_reserve", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_old_pool_cap", None, vec!["i64"]],
        vec!["rt_acr_old_alloc", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_old_dn_zero", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_old_zero", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_old_free", vec!["i64", "i64", "i64"], None],
        vec!["rt_acr_old_keep_floor", None, vec!["i64"]],
        vec!["rt_acr_old_pool_trim_idle", vec!["i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_old_bkt_idle", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_old_warm_cap", None, vec!["i64"]],
        vec!["rt_acr_old_trim_due", None, vec!["i64"]],
        vec!["rt_acr_old_pool_drain", None, None],
        vec!["rt_acr_gc_run", None, None],
        vec!["rt_acr_nursery_grow", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_nursery_auto_want", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_nursery_auto", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_nursery_unspill", vec!["i64", "i64"], None],
        vec!["rt_acr_auxv_ehdr", None, vec!["i64"]],
        vec!["rt_acr_vdso_cstr_eq", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_vdso_gnu_nsyms", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_vdso_lookup", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_vdso_init", None, None],
        vec!["rt_acr_now_ns", None, vec!["i64"]],
        vec!["rt_acr_sys_time_ns", None, vec!["val"]],
        vec!["rt_acr_wall_sec", None, vec!["i64"]],
        vec!["rt_acr_sys_wall_seconds", None, vec!["val"]]
    ]
}

/// Return signature allowlist entries for the zero-GC stack-detached wake restore and its ALIEN_ACR_WAKE_STATS counters.
// local
fn xa_acr_rt_expected_sigs_wake() -> Val {
    vec![
        vec!["rt_acr_rebase_range", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_count_range", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_rebase_pairs", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_park_heap_direct", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_wake_stats_probe", None, vec!["i64"]],
        vec!["rt_acr_wake_stat", vec!["i64"], None],
        vec!["rt_acr_wake_stat_fb", None, None],
        vec!["rt_acr_wake_stat_ok", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_wake_stat_k", vec!["i64"], None],
        vec!["rt_acr_stpl_alloc", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_stpl_fill", vec!["i64", "i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_stpl_new", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_dimg_pack", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_dimg_unpack", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec![
            "rt_acr_dimg_try",
            vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
            vec!["i64"]
        ],
        vec!["rt_acr_dimg_store", vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
        vec![
            "rt_acr_dimg_scan",
            vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
            vec!["i64"]
        ],
        vec!["rt_acr_dimg_free_slot", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_dimg_restore", vec!["i64", "i64", "i64", "i64", "i64"], None],
        vec!["rt_acr_dimg_word", vec!["i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_dimg_hint", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_park_snap_bytes", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_dimg_learn", vec!["i64", "i64"], None],
        vec!["rt_acr_mlane_node", None, vec!["i64"]],
        vec!["rt_acr_mlane_free_chain", vec!["i64", "i64"], None],
        vec!["rt_acr_mlane_push", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_mbox_append_imm_locked", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_mlane_append_chain", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_mlane_reverse", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_mlane_spill_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_mlane_take_locked", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_mlane_pop", vec!["i64"], vec!["i64", "i64"]],
        vec!["rt_acr_live_reclaim_all", None, vec!["i64"]],
        vec!["rt_acr_live_take", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_live_put", vec!["i64", "i64"], None],
        vec!["rt_acr_spawn_pick_w", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
        vec!["rt_acr_recv_decode_wire", vec!["i64"], vec!["val", "i64"]]
    ]
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-rt-forms.
pub fn xa_acr_rt_expected_sigs() -> Val {
    xa_append_fast(
        xa_append_fast(
            xa_append_fast(xa_acr_rt_expected_sigs_w9b(), xa_acr_rt_expected_sigs_wake()),
            vec![
                vec!["rt_acr_parse_env_u64", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_parse_sim_seed", None, vec!["i64"]],
                vec!["rt_acr_sim_rand", None, vec!["i64"]],
                vec!["rt_acr_scrub_qwords", vec!["i64", "i64"], None],
                vec!["rt_acr_scrub_tc", vec!["i64"], None],
                vec!["rt_acr_tc_ffi_release", vec!["i64"], None],
                vec!["rt_acr_slab_cold_push_locked", vec!["i64"], None],
                vec!["rt_acr_slab_cold_pop_locked", None, vec!["i64"]],
                vec!["rt_acr_alloc_actor_region", None, vec!["i64", "i64", "i64", "i64"]],
                vec!["rt_acr_free_actor_region", vec!["i64", "i64", "i64", "i64", "i64"], None],
                vec!["rt_acr_slab_warm_add_locked", vec!["i64"], None],
                vec!["rt_acr_slab_detach_excess", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_slab_reclaim_yield", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_slab_reclaim_idle", vec!["i64", "i64", "i64"], None],
                vec!["rt_acr_tc_get", None, vec!["i64"]],
                vec!["rt_acr_tc_alloc", None, vec!["i64"]],
                vec!["rt_acr_madvise_pages", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_pagesz", None, vec!["i64"]],
                vec!["rt_acr_madvise_inward", vec!["i64", "i64"], vec!["i64"]],
                vec!["rt_acr_tc_drop_cold_pages", vec!["i64"], None],
                vec!["rt_acr_tc_put", vec!["i64"], None],
                vec!["rt_acr_tc_fresh", None, vec!["i64"]],
                vec!["rt_acr_fn_needs_tc", vec!["val"], vec!["i64"]],
                vec!["rt_acr_tc_clean", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_tc_snapshot", vec!["i64", "i64", "i64"], None],
                vec!["rt_acr_cblk_alloc", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_cblk_pop_free", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_cblk_shrink", vec!["i64", "i64", "i64", "i64"], None],
                vec!["rt_acr_cblk_free", vec!["i64"], None],
                vec!["rt_acr_msg_mag", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_msg_node_init", vec!["i64", "i64"], vec!["i64"]],
                vec!["rt_acr_msg_refill", vec!["i64", "i64"], vec!["i64"]],
                vec!["rt_acr_msg_spill", vec!["i64", "i64", "i64"], None],
                vec!["rt_acr_msg_alloc", None, vec!["i64"]],
                vec!["rt_acr_msg_alloc_fresh", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_msg_free", vec!["i64"], None],
                vec!["rt_acr_msg_pool_drain", None, None],
                vec!["rt_acr_msg_trim_ready", None, vec!["i64"]],
                vec!["rt_acr_msg_trim_due", None, vec!["i64"]],
                vec!["rt_acr_msg_trim_detach", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_msg_pool_trim_idle", vec!["i64", "i64", "i64", "i64"], None],
                vec!["rt_acr_wire_encode", vec!["val", "i64"], vec!["i64"]],
                vec!["rt_acr_nz_range", vec!["i64", "i64"], vec!["i64"]],
                vec!["rt_acr_snap_nnz", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_spk_pack", vec!["i64", "i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_spk_unpack", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_snap_sparse", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_stk_detach", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_snap_word", vec!["i64", "i64"], vec!["i64"]],
                vec!["rt_acr_stk_drop", vec!["i64"], None],
                vec!["rt_acr_stk_attach", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_glob_pop", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_sarg_try_inline", vec!["val"], vec!["i64", "i64", "i64"]],
                vec!["rt_acr_sarg_compact", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_sarg_free", vec!["i64"], None],
                vec!["rt_acr_mag_slot", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_mag_pop", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_mag_push", vec!["i64", "i64", "i64", "i64", "i64", "i64"], None],
                vec!["rt_acr_desc_alloc", None, vec!["i64"]],
                vec!["rt_acr_desc_recycle", vec!["i64"], None],
                vec!["rt_acr_tbl_ensure", None, vec!["i64"]],
                vec!["rt_acr_tbl_insert", vec!["i64"], None],
                vec!["rt_acr_tbl_lookup", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_tbl_alive_lf", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_tbl_unlink", vec!["i64"], None],
                vec!["rt_acr_theap_up", vec!["i64", "i64", "i64", "i64"], None],
                vec!["rt_acr_theap_down", vec!["i64", "i64", "i64", "i64"], None],
                vec!["rt_acr_theap_delete", vec!["i64", "i64"], None],
                vec!["rt_acr_timer_insert_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_timer_update_locked", vec!["i64", "i64", "i64"], None],
                vec!["rt_acr_timer_remove_locked", vec!["i64", "i64"], None],
                vec!["rt_acr_runq_push_locked", vec!["i64", "i64"], None],
                vec!["rt_acr_runq_dec_locked", vec!["i64", "i64"], None],
                vec!["rt_acr_pop_ready", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_wake_sleeping_peer", vec!["i64"], None],
                vec!["rt_acr_wake_sleeping_peer_io", vec!["i64"], None],
                vec!["rt_acr_sleep_bit", vec!["i64", "i64"], None],
                vec!["rt_acr_signal_sleeping_peer", vec!["i64"], None],
                vec!["rt_acr_peer_runnext_locked", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_rn_tag", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_try_steal", vec!["i64", "i64"], vec!["i64"]],
                vec!["rt_acr_no_thp_main", None, None],
                vec!["rt_acr_ensure_main", None, vec!["i64"]],
                vec!["rt_acr_current_actor", None, vec!["i64"]],
                vec!["rt_acr_claim_worker_wake_ex", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_claim_worker_wake", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_reactor_shard_has_waiters", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_reactor_kick_worker", vec!["i64"], None],
                vec!["rt_acr_signal_worker", vec!["i64", "i64"], None],
                vec!["rt_acr_wake_local_io", vec!["i64", "i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_wake_batch_on_worker", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_pool_pop", vec!["i64", "i64"], vec!["i64", "i64", "i64", "i64"]],
                vec!["rt_acr_init_tc", vec!["i64", "i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_deliver_msg", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_finish_handoff", None, None],
                vec!["rt_acr_try_recv_handoff", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_decode_local_down", vec!["i64"], vec!["val"]],
                vec!["rt_acr_deliver_local_down", vec!["i64", "i64", "i64", "i64"], None],
                vec!["rt_acr_reap_actor", vec!["i64", "i64", "i64"], None],
                vec!["rt_acr_slot_oom", vec!["i64", "i64"], None],
                vec!["rt_acr_worker_entry", vec!["i64"], None],
                vec!["rt_acr_sim_release", None, None],
                vec!["rt_acr_park_wait_io", vec!["i64"], None],
                vec!["rt_acr_wake_from_io", vec!["i64"], None],
                vec!["rt_acr_probe_fsgsbase", None, vec!["i64"]],
                vec!["rt_acr_probe_pagesz", None, vec!["i64"]],
                vec!["rt_acr_auxv_pagesz", None, vec!["i64"]],
                vec!["rt_acr_ensure_sched", None, None],
                vec!["rt_acr_reclaim_heap_keep_rb", vec!["i64"], None],
                vec!["rt_acr_actor_catch", vec!["val"], None],
                vec!["rt_acr_apply_list_entry", None, vec!["val"]],
                vec!["rt_acr_actor_entry", None, None],
                vec!["rt_acr_actor_finish", vec!["i64"], None],
                vec!["rt_acr_poll_slow", None, None],
                vec![
                    "rt_acr_park_gc_move",
                    vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
                    vec!["i64"]
                ],
                vec!["rt_acr_park_evac", None, None],
                vec!["rt_acr_park_restore", None, None],
                vec!["rt_acr_clock_now", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_dl_after", vec!["i64", "i64"], vec!["i64"]],
                vec!["rt_acr_park_timer_locked", vec!["i64", "i64", "i64"], vec!["i64"]],
                vec!["rt_acr_park_key", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_arm_pending_locked", vec!["i64", "i64", "i64", "i64"], vec!["i64", "i64"]],
                vec!["rt_acr_recv_mbox_impl", vec!["i64"], vec!["val", "i64"]],
                vec!["rt_acr_self", None, vec!["val"]],
                vec!["rt_acr_make_ref", None, vec!["val"]],
                vec!["rt_acr_spawn", vec!["val", "val"], vec!["val"]],
                vec!["rt_acr_send", vec!["val", "val"], vec!["val"]],
                vec!["rt_acr_mv_detach", vec!["val"], vec!["i64"]],
                vec!["rt_acr_mv_drop", vec!["i64"], None],
                vec!["rt_acr_mv_pin_ok", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_mv_old_bump", vec!["i64"], vec!["i64"]],
                vec!["rt_acr_mv_adopt", vec!["i64"], vec!["val"]],
                vec!["rt_acr_send_move", vec!["val", "val"], vec!["val"]],
                vec!["rt_acr_recv_vec_kind", vec!["val", "i64"], vec!["val"]],
                vec!["rt_acr_recv_i64_vec", vec!["val"], vec!["val"]],
                vec!["rt_acr_recv_f64_vec", vec!["val"], vec!["val"]],
                vec!["rt_acr_recv_slow", None, vec!["val"]],
                vec!["rt_acr_recv_pbatch", None, vec!["val"]],
                vec!["rt_acr_recv", None, vec!["val"]],
                vec!["rt_acr_recv_timeout", vec!["val"], vec!["val"]],
                vec!["rt_acr_ok_cons", vec!["val"], vec!["val"]],
                vec!["rt_acr_recv_deadline", vec!["val"], vec!["val"]],
                vec!["rt_acr_recv_mbox_raw", vec!["val"], vec!["val"]],
                vec!["rt_acr_monitor", vec!["val"], vec!["val"]]
            ]
        ),
        xa_acr_links_expected_sigs()
    )
}

/// Extend fn-lbl-map with first-class ACR builtin closure mappings (__acr_b_*).
pub fn xa_acr_rt_bclo_fn_lbls(fn_lbl_map: Val) -> Val {
    let __th_1 = fn_lbl_map;
    let __th_2 = xa_sb_put("__acr_b_self", vec!["rt_acr_self", "rt_acr_clo_self", 0], __th_1);
    let __th_3 = xa_sb_put("__acr_b_spawn", vec!["rt_acr_spawn", "rt_acr_clo_spawn", 2], __th_2);
    let __th_4 = xa_sb_put("__acr_b_send", vec!["rt_acr_send", "rt_acr_clo_send", 2], __th_3);
    let __th_5 = xa_sb_put("__acr_b_recv", vec!["rt_acr_recv", "rt_acr_clo_recv", 0], __th_4);
    let __th_6 = xa_sb_put("__acr_b_recv_timeout", vec!["rt_acr_recv_timeout", "rt_acr_clo_recv_timeout", 1], __th_5);
    let __th_7 = xa_sb_put(
        "__acr_b_recv_mbox_raw",
        vec!["rt_acr_recv_mbox_raw", "rt_acr_clo_recv_mbox_raw", 1],
        __th_6
    );
    xa_sb_put("__acr_b_monitor", vec!["rt_acr_monitor", "rt_acr_clo_monitor", 1], __th_7)
}

