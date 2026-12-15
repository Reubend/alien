# [Alien pure view (python) | 53 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Flatten a list of Alien-S v2 form groups preserving declaration order.
# local
def xa_acr_rt_concat(groups):
    return reverse(xa_air_rt_w2p_concat_rev(groups, None))

# Emit scheduler configuration, allocator state, and the pooled TC globals.
# local
def xa_acr_rt_data_config_ir(acc):
    return xa_asm(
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

# Emit the remaining shared state and counters in their original cache-line layout.
# local
def xa_acr_rt_data_shared_ir(acc):
    return xa_asm(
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

# Emit the Wave 12D parked-image template arena and class hints and native main's fan-in lane state.
# local
def xa_acr_rt_data_w12d_ir(acc):
    return xa_asm(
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

# Emit forward x86-64 .data IR, ending with the apply-list and actor builtin closures.
def xa_acr_rt_data_ir():
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                xa_rt_data_bclo("rt_acr_clo_monitor", "rt_acr_monitor", 1, __th_13)
                                                                                                        )(xa_rt_data_bclo("rt_acr_clo_recv_mbox_raw", "rt_acr_recv_mbox_raw", 1, __th_12))
                                                                                                )(xa_rt_data_bclo("rt_acr_clo_recv_timeout", "rt_acr_recv_timeout", 1, __th_11))
                                                                                        )(xa_rt_data_bclo("rt_acr_clo_recv", "rt_acr_recv", 0, __th_10))
                                                                                )(xa_rt_data_bclo("rt_acr_clo_send", "rt_acr_send", 2, __th_9))
                                                                        )(xa_rt_data_bclo("rt_acr_clo_spawn", "rt_acr_spawn", 2, __th_8))
                                                                )(xa_rt_data_bclo("rt_acr_clo_self", "rt_acr_self", 0, __th_7))
                                                        )(xa_rt_data_bclo("acr_apply_list_clo", "rt_acr_apply_list_entry", 0, __th_6))
                                                )(xa_acr_rt_data_sleep_ir(__th_5))
                                        )(xa_acr_links_data_ir(__th_4))
                                )(xa_acr_rt_data_w12d_ir(__th_3))
                        )(xa_acr_rt_data_shared_ir(__th_2))
                )(xa_acr_rt_data_config_ir(__th_1))
        )(None)
    )

# Return the exact list of static .data labels defined by xa-acr-rt-data-ir.
def xa_acr_rt_data_labels():
    return xa_append_fast(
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
    )

# Return the exact quad-label relocation targets referenced by xa-acr-rt-data-ir.
def xa_acr_rt_reloc_targets():
    return [
        "rt_acr_self",
        "rt_acr_spawn",
        "rt_acr_send",
        "rt_acr_recv",
        "rt_acr_recv_timeout",
        "rt_acr_recv_mbox_raw",
        "rt_acr_monitor",
        "rt_acr_apply_list_entry"
    ]

# Subtract one reduction directly in GS-relative memory without clobbering a register.
# local
def xa_acr_x64_decrement_reds(acc):
    return xa_op1(
        "ascii",
        bytes_concat([bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(1)]),
        acc
    )

# Emit the three-instruction poll, preserving the signed <= 0 slow-path check.
def xa_acr_x64_poll_ir():
    return reverse(xa_asm(None, label("rt_acr_poll"), xa_acr_x64_decrement_reds, jcc("le", "rt_acr_poll_slow"), ret()))

# Subtract one reduction from the r15-pinned TC (tc-r15 x86-64 Android) without touching %gs or a register.
# local
def xa_acr_x64_decrement_reds_r15(acc):
    return xa_op1(
        "ascii",
        bytes_concat([bytes_byte(73), bytes_byte(131), bytes_byte(175), bytes_u32(122880), bytes_byte(1)]),
        acc
    )

# Emit the tc-r15 poll fast path (x86-64 Android), with the same signed <= 0 slow-path check.
# local
def xa_acr_x64_poll_ir_r15():
    return reverse(
        xa_asm(
            None,
            label("rt_acr_poll"),
            xa_acr_x64_decrement_reds_r15,
            jcc("le", "rt_acr_poll_slow"),
            ret()
        )
    )

# Drop a lookup/owner reference; only the last reference takes the freelist lock.
# local
def xa_acr_x64_desc_release_ir():
    return reverse(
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

# Raw Linux mremap (x86-64 syscall 25; the SysV 4th argument moves from rcx to r10) for the page-table moves of
# linear packed-vector sends (rt_acr_mv_detach / rt_acr_mv_adopt), and madvise (28) for their copy fallback.
# local
def xa_acr_x64_mremap_ir():
    return reverse(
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

# Prepend n zero qwords at [rdi+off..] using 16-byte SSE2 movdqu-mx stores of xmm0 (and rax for an odd tail).
# local
def xa_acr_x64_zero_qwords(off, n, acc):
    if (n >= 2):
        return xa_acr_x64_zero_qwords(al_wrap((off + 16)), al_wrap((n - 2)), xa_op3("movdqu-mx", 7, off, 0, acc))
    elif al_num_eq(n, 1):
        return xa_op3("mov-mr", 7, off, 0, acc)
    else:
        return acc

# Clear a retired descriptor (32 qwords) or the five control/root regions of an off-stack TC (as xa-acr-a64-clear-ir
# does) with straight-line 16-byte SSE2 stores of a zeroed xmm0 (and one trailing 8-byte rax store for TC+69792).
# local
def xa_acr_x64_clear_ir():
    return reverse(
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

# Combine the context switch, scheduler fast paths, and the off-stack reset helper.
def xa_acr_rt_asm_ir():
    return xa_acr_rt_concat([
        xa_acr_x64_switch_ir(),
        xa_acr_x64_trampoline_ir(),
        xa_acr_x64_init_frame_ir(),
        xa_acr_x64_poll_ir(),
        xa_acr_x64_desc_release_ir(),
        xa_acr_x64_clear_ir(),
        xa_acr_x64_mremap_ir()
    ])

# Combine the tc-r15 (x86-64 Android) context switch and poll with the shared x86-64 ACR stubs: zero %gs access,
# FSGSBASE or arch_prctl.
def xa_acr_rt_asm_ir_r15():
    return xa_acr_rt_concat([
        xa_acr_x64_switch_ir_r15(),
        xa_acr_x64_trampoline_ir(),
        xa_acr_x64_init_frame_ir(),
        xa_acr_x64_poll_ir_r15(),
        xa_acr_x64_desc_release_ir(),
        xa_acr_x64_clear_ir(),
        xa_acr_x64_mremap_ir()
    ])

# Declare handwritten ASM root signatures checked by xa-acr-check-asm-calls.
def xa_acr_rt_asm_roots():
    return [
        ["rt_acr_ctx_switch", ["i64", "i64", "i64"], None],
        ["rt_acr_ctx_init_frame", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_poll", None, None],
        ["rt_acr_desc_release", ["i64"], None],
        ["rt_acr_clear_tc", ["i64"], None],
        ["rt_acr_clear_desc", ["i64"], None],
        ["rt_acr_sys_mremap", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_madvise", ["i64", "i64", "i64"], ["i64"]]
    ]

# Return any stock runtime routines referenced directly from handwritten ASM IR.
def xa_acr_rt_stock_asm_refs():
    return None

# Return static AIR (data ...) forms for ACR env keys, symbols, and diagnostics.
# local
def xa_acr_rt_data_forms():
    return [[sym("data"), "acr_d_env_workers", "raw", "ALIEN_ACR_WORKERS="], [sym("data"), "acr_d_env_budget", "raw", "ALIEN_ACR_BUDGET="], [sym("data"), "acr_d_env_stack_kb", "raw", "ALIEN_ACR_STACK_KB="], [sym("data"), "acr_d_env_max_live", "raw", "ALIEN_ACR_MAX_LIVE="], [sym("data"), "acr_d_env_max_mbox", "raw", "ALIEN_ACR_MAX_MBOX="], [sym("data"), "acr_d_env_fsgsbase", "raw", "ALIEN_ACR_FSGSBASE="], [sym("data"), "acr_d_env_pool_cap", "raw", "ALIEN_ACR_POOL_CAP="], [sym("data"), "acr_d_env_work_steal", "raw", "ALIEN_ACR_WORK_STEAL="], [sym("data"), "acr_d_env_slab", "raw", "ALIEN_ACR_SLAB="], [sym("data"), "acr_d_env_guard_pages", "raw", "ALIEN_ACR_GUARD_PAGES="], [sym("data"), "acr_d_env_nursery_kb", "raw", "ALIEN_ACR_NURSERY_KB="], [sym("data"), "acr_d_env_nursery_max", "raw", "ALIEN_ACR_NURSERY_MAX="], [sym("data"), "acr_d_env_sim_seed", "raw", "ALIEN_ACR_SIM_SEED="], [sym("data"), "acr_d_env_sim_tc_oom", "raw", "ALIEN_ACR_SIM_TC_OOM="], [sym("data"), "acr_d_env_tc_cache", "raw", "ALIEN_ACR_TC_CACHE="], [sym("data"), "acr_d_env_msg_pool_cap", "raw", "ALIEN_ACR_MSG_POOL_CAP="], [sym("data"), "acr_d_env_old_pool_cap", "raw", "ALIEN_ACR_OLD_POOL_CAP="], [sym("data"), "acr_d_env_no_vdso", "raw", "ALIEN_ACR_NO_VDSO="], [sym("data"), "acr_d_env_wake_stats", "raw", "ALIEN_ACR_WAKE_STATS="], [sym("data"), "acr_d_wake_stat_names", "raw", ("ACR-WAKE-STAT direct_ok  \nACR-WAKE-STAT direct_pair\nACR-WAKE-STAT direct_root\nACR-WAKE-STAT fallback_gc\n" + "ACR-WAKE-STAT delta_img  \nACR-WAKE-STAT delta_wake \nACR-WAKE-STAT lane_push  \n")], [sym("data"), "acr_d_auxv_path", "raw", "/proc/self/auxv"], [sym("data"), "acr_d_vdso_sym_x64", "raw", "__vdso_clock_gettime"], [sym("data"), "acr_d_vdso_sym_a64", "raw", "__kernel_clock_gettime"], [sym("data"), "acr_d_down_normal", "raw", [5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 6, 0, 0, 0, 110, 111, 114, 109, 97, 108]], [sym("data"), "acr_d_down_error", "raw", [5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 5, 0, 0, 0, 101, 114, 114, 111, 114, 0]], [sym("data"), "acr_d_sym_ok", "string", "ok"], [sym("data"), "acr_d_sym_err", "string", "err"], [sym("data"), "acr_d_sym_down", "string", "down"], [sym("data"), "acr_d_sym_normal", "string", "normal"], [sym("data"), "acr_d_sym_error", "string", "error"], [sym("data"), "acr_d_sym_noproc", "string", "noproc"], [sym("data"), "acr_d_msg_not_pid", "string", "Expected pid\n"], [sym("data"), "acr_d_msg_sched_err", "string", "ACR scheduler initialization error\n"], [sym("data"), "acr_d_msg_spawn_err", "string", "ACR actor spawn error\n"], [sym("data"), "acr_d_spawn_list", "string", "spawn: expected proper list, got "], [sym("data"), "acr_d_msg_max_live", "string", "ACR max live actors limit exceeded\n"], [sym("data"), "acr_d_msg_cap_err", "string", "ACR actor capture copy error\n"], [sym("data"), "acr_d_msg_net_err", "string", "Remote actor send is not supported in ACR mode\n"], [sym("data"), "acr_d_msg_not_actor", "string", "Actor operation called from non-actor native thread\n"], [sym("data"), "acr_d_msg_id_ovf", "string", "ACR local actor ID space exhausted\n"], [sym("data"), "acr_d_msg_ref_ovf", "string", "ACR request reference space exhausted\n"], [sym("data"), "acr_d_msg_mbox_full", "string", "ACR actor mailbox capacity exceeded\n"], [sym("data"), "acr_d_msg_mv_timeout", "string", "recv-i64-vec/recv-f64-vec: timed out waiting for a packed vector\n"], [sym("data"), "acr_d_msg_mv_kind", "string", "recv-i64-vec/recv-f64-vec: message is not the expected packed vector\n"], [sym("data"), "acr_d_msg_mv_remap", "string", "ACR linear send: heap pages could not be restored after a failed remap"], [sym("data"), "acr_d_msg_unser", "string", "Unserializable message value\n"], [sym("data"), "acr_d_err_pfx", "string", "Error: "], [sym("data"), "acr_d_nl", "string", "\n"]]

# Emit minor-GC block transfer helper used by rt_acr_park_evac.
# local
def xa_acr_rt_abi_park_gc_move():
    return [
        [
            sym("routine"),
            "rt_acr_park_gc_move",
            [
                [sym("tc"), sym("i64")],
                [sym("cns"), sym("i64")],
                [sym("nsz"), sym("i64")],
                [sym("nsz0"), sym("i64")],
                [sym("src"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("dst"), sym("i64")],
                [sym("dlen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("g0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144]],
                    [sym("g1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152]],
                    [sym("g2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160]],
                    [sym("g3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40, sym("dst")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56, sym("dst")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48, [sym("+"), sym("dst"), sym("dlen")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16, sym("src")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24, [sym("+"), sym("src"), sym("slen")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32, sym("slen")],
                [sym("hp-set"), [sym("+"), sym("src"), sym("slen")]],
                [sym("hl-set"), [sym("+"), sym("src"), sym("slen")]],
                [sym("call-void"), "rt_gc_entry"],
                [
                    sym("let"),
                    [
                        [
                            sym("written"),
                            sym("i64"),
                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56], sym("dst")]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16, sym("cns")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24, [sym("+"), sym("cns"), sym("nsz")]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32, sym("nsz0")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144, sym("g0")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152, sym("g1")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160, sym("g2")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168, sym("g3")],
                    [sym("ret"), sym("written")]
                ]
            ]
        ]
    ]

# Emit nursery resizing for exhausted and cleanly parked slab actors.
# local
def xa_acr_rt_nursery_routines():
    return [
        [
            sym("routine"),
            "rt_acr_nursery_grow",
            [
                [sym("ns"), sym("i64")],
                [sym("size"), sym("i64")],
                [sym("want"), sym("i64")],
                [sym("surv"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("policy"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_max"]], 0]
                    ],
                    [
                        sym("cap"),
                        sym("i64"),
                        [sym("if"), [sym("<"), sym("policy"), 0], [sym("-"), 0, sym("policy")], sym("policy")]
                    ],
                    [
                        sym("base_size"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]
                    ],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904], 0],
                        [sym("=="), sym("ns"), 0],
                        [sym("u<"), sym("size"), sym("base_size")],
                        [sym("u>="), sym("size"), sym("cap")],
                        [
                            sym("and"),
                            [sym("=="), sym("want"), 0],
                            [sym("u<"), [sym("tc-load"), sym("gc-bytes-alloc")], [sym("shl"), sym("size"), 2]]
                        ],
                        [sym("and"), [sym("!="), sym("sb"), 0], [sym("!="), sym("sb"), 3]],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122896], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("need2"), sym("i64"), [sym("shl"), sym("want"), 1]],
                        [sym("target"), sym("i64"), [sym("shl"), sym("size"), 1]]
                    ],
                    [
                        sym("while"),
                        [sym("and"), [sym("u<"), sym("target"), sym("need2")], [sym("u<"), sym("target"), sym("cap")]],
                        [sym("set!"), sym("target"), [sym("shl"), sym("target"), 1]]
                    ],
                    [sym("if"), [sym("u>"), sym("target"), sym("cap")], [sym("set!"), sym("target"), sym("cap")]],
                    [
                        sym("let*"),
                        [
                            [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122888]],
                            [
                                sym("stk"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("act"), 0],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("stk"), 0], [sym("ret"), 0]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("cns"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("+"), sym("stk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48]],
                                        3456
                                    ]
                                ],
                                [sym("held"), sym("i64"), [sym("if"), [sym("=="), sym("ns"), sym("cns")], 0, sym("size")]],
                                [
                                    sym("next"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("policy"), 0],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("want"), 0],
                                            [sym("call"), "rt_acr_nursery_auto_want", sym("target"), sym("held")],
                                            [
                                                sym("if"),
                                                [sym("u>"), sym("target"), 65536],
                                                [sym("call"), "rt_acr_nursery_auto", sym("target"), sym("held"), sym("surv"), sym("size")],
                                                sym("target")
                                            ]
                                        ],
                                        sym("target")
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("u>="), sym("size"), sym("next")], [sym("ret"), 0]],
                            [
                                sym("let"),
                                [[sym("mem"), sym("i64"), [sym("call"), "rt_acr_nur_alloc", sym("next")]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<="), sym("mem"), 0], [sym("u>"), sym("mem"), -4096]],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("ns"), sym("cns")],
                                    [sym("call-void"), "rt_acr_madvise_inward", sym("ns"), [sym("+"), sym("ns"), sym("size")]],
                                    [sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("size")]
                                ],
                                [
                                    sym("xadd"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]],
                                    0,
                                    [sym("-"), sym("next"), sym("held")]
                                ],
                                [sym("tc-store"), sym("nursery-start"), sym("mem")],
                                [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("mem"), sym("next")]],
                                [sym("tc-store"), sym("nursery-size"), sym("next")],
                                [sym("ret"), sym("mem")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_nursery_auto_want",
            [[sym("target"), sym("i64")], [sym("held"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("live"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0]
                    ],
                    [
                        sym("grown"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0]
                    ],
                    [
                        sym("bud"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<="), [sym("*"), sym("live"), sym("target")], 4194304],
                        [sym("<="), [sym("+"), [sym("-"), sym("grown"), sym("held")], sym("target")], sym("bud")]
                    ],
                    [sym("ret"), sym("target")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u>"), sym("target"), 65536],
                        [
                            sym("or"),
                            [sym("u<="), [sym("*"), sym("live"), 65536], 4194304],
                            [sym("<="), [sym("+"), [sym("-"), sym("grown"), sym("held")], 65536], sym("bud")]
                        ]
                    ],
                    [sym("ret"), 65536]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_nursery_auto",
            [
                [sym("target"), sym("i64")],
                [sym("held"), sym("i64")],
                [sym("surv"), sym("i64")],
                [sym("size"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("u<="),
                    [
                        sym("*"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0],
                        sym("target")
                    ],
                    4194304
                ],
                [sym("ret"), sym("target")]
            ],
            [sym("if"), [sym("u<"), [sym("shl"), sym("surv"), 4], sym("size")], [sym("ret"), 65536]],
            [
                sym("let"),
                [
                    [
                        sym("need"),
                        sym("i64"),
                        [
                            sym("+"),
                            [
                                sym("-"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0],
                                sym("held")
                            ],
                            sym("target")
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("<="),
                            sym("need"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0]
                        ],
                        sym("target"),
                        65536
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_nursery_unspill",
            [[sym("cns"), sym("i64")], [sym("base_size"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("ns"), 0], [sym("=="), sym("ns"), sym("cns")]],
                    [sym("ret")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("hp-get")], sym("ns")],
                        [sym("!="), [sym("tc-load"), sym("remset-count")], 0]
                    ],
                    [
                        sym("let"),
                        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904, 1],
                        [sym("call-void"), "rt_gc_entry"],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904, 0]
                    ]
                ],
                [sym("set!"), sym("ns"), [sym("tc-load"), sym("nursery-start")]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("ns"), sym("cns")],
                        [sym("!="), [sym("hp-get")], sym("ns")],
                        [sym("!="), [sym("tc-load"), sym("remset-count")], 0]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let"),
                    [[sym("gsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]]],
                    [sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("gsz")],
                    [
                        sym("xadd"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]],
                        0,
                        [sym("-"), 0, sym("gsz")]
                    ]
                ],
                [sym("tc-store"), sym("nursery-start"), sym("cns")],
                [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("cns"), sym("base_size")]],
                [sym("tc-store"), sym("nursery-size"), sym("base_size")],
                [sym("hp-set"), sym("cns")],
                [sym("hl-set"), [sym("+"), sym("cns"), sym("base_size")]]
            ]
        ]
    ]

# Emit ACR old-gen slab pool idle trimmer and its per-bucket hysteresis; listed with the pool itself in
# xa-acr-rt-core-routines.
def xa_acr_rt_old_pool_maint():
    return [
        [
            sym("routine"),
            "rt_acr_old_keep_floor",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("pcap"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0]
                    ],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_acr_old_pool_cap"]]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("<="), sym("pcap"), 16],
                        0,
                        [
                            sym("if"),
                            [sym("<="), sym("cap"), 1048576],
                            0,
                            [sym("if"), [sym("<"), sym("cap"), 4194304], 1048576, 4194304]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_pool_trim_idle",
            [
                [sym("w"), sym("i64")],
                [sym("wseq_s"), sym("i64")],
                [sym("dl"), sym("i64")],
                [sym("epfd"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("keep_b"), sym("i64"), [sym("call"), "rt_acr_old_keep_floor"]],
                    [sym("ba"), sym("i64"), [sym("sym-addr"), "acr_old_pool_bytes"]],
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
                    [sym("now"), sym("i64"), 0],
                    [sym("done"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("keep_b"), 0],
                        [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0], sym("keep_b")]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("keep_b"), 0],
                    [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("w"), 0], [sym("=="), sym("keep_b"), 0]],
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("b"), 6],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("mslot"),
                                        sym("i64"),
                                        [
                                            sym("+"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48],
                                            [sym("+"), 127792, [sym("shl"), sym("b"), 4]]
                                        ]
                                    ],
                                    [sym("sz"), sym("i64"), [sym("shl"), 65536, sym("b")]]
                                ],
                                [
                                    sym("while"),
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0], 0],
                                        [
                                            sym("=="),
                                            [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]],
                                            [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, sym("nx")],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("mslot")],
                                            8,
                                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], 1]
                                        ],
                                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0, [sym("-"), 0, sym("sz")]],
                                        [sym("sys-void"), sym("munmap"), sym("hd"), sym("sz")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0], sym("keep_b")],
                    [sym("if"), [sym("and"), [sym("=="), sym("w"), 0], [sym(">="), sym("done"), 16]], [sym("ret")]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("w"), 0],
                            [
                                sym("!="),
                                [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                0
                            ]
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), 5], [sym("popped"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym(">="), sym("b"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("sz"), sym("i64"), [sym("shl"), 65536, sym("b")]],
                                    [
                                        sym("fp"),
                                        sym("i64"),
                                        [sym("+"), [sym("sym-addr"), "acr_old_pool_free"], [sym("shl"), sym("b"), 3]]
                                    ],
                                    [
                                        sym("cp"),
                                        sym("i64"),
                                        [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3]]
                                    ],
                                    [sym("batch"), sym("i64"), 0],
                                    [sym("n"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0], 0],
                                        [
                                            sym("or"),
                                            [sym("=="), sym("keep_b"), 0],
                                            [sym("!="), [sym("call"), "rt_acr_old_bkt_idle", sym("b"), sym("now")], 0]
                                        ]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                            [sym("call-void"), "rt_spin_lock", sym("lk")]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("cur_b"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0]],
                                                [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]],
                                                [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("=="), sym("w"), 0],
                                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], sym("wseq_s")]
                                                ],
                                                [
                                                    sym("while"),
                                                    [
                                                        sym("and"),
                                                        [sym(">"), sym("cur_b"), sym("keep_b")],
                                                        [sym("!="), sym("cur"), 0],
                                                        [sym("<"), sym("n"), 4]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("batch")],
                                                        [sym("set!"), sym("batch"), sym("cur")],
                                                        [sym("set!"), sym("cur"), sym("nx")],
                                                        [sym("set!"), sym("cnt"), [sym("-"), sym("cnt"), 1]],
                                                        [sym("set!"), sym("cur_b"), [sym("-"), sym("cur_b"), sym("sz")]],
                                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                                    ]
                                                ]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("cur")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, sym("cnt")]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("n"), 0],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("ba")],
                                                    0,
                                                    [sym("-"), 0, [sym("*"), sym("n"), sym("sz")]]
                                                ],
                                                [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("n")]],
                                                [sym("set!"), sym("popped"), [sym("+"), sym("popped"), sym("n")]],
                                                [
                                                    sym("while"),
                                                    [sym("!="), sym("batch"), 0],
                                                    [
                                                        sym("let"),
                                                        [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("batch")], 0]]],
                                                        [sym("sys-void"), sym("munmap"), sym("batch"), sym("sz")],
                                                        [sym("set!"), sym("batch"), sym("nx")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("b"), [sym("-"), sym("b"), 1]]
                        ],
                        [sym("if"), [sym("=="), sym("popped"), 0], [sym("ret")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_bkt_idle",
            [[sym("b"), sym("i64")], [sym("now"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("o"), sym("i64"), [sym("shl"), sym("b"), 3]],
                    [
                        sym("act"),
                        sym("i64"),
                        [
                            sym("load-acq"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_act"], sym("o")]],
                            0
                        ]
                    ],
                    [sym("sp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_seen"], sym("o")]],
                    [sym("tp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_ns"], sym("o")]],
                    [sym("ts"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]]
                ],
                [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 1]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("ts"), 0],
                        [sym("!="), sym("act"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]
                    ],
                    [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, sym("act")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0, sym("now")],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym(">="),
                            [sym("-"), sym("now"), sym("ts")],
                            [
                                sym("if"),
                                [
                                    sym("u>"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0],
                                    [sym("call"), "rt_acr_old_warm_cap"]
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
            sym("routine"),
            "rt_acr_old_warm_cap",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("<"), sym("nw"), 4],
                        33554432,
                        [sym("if"), [sym(">"), sym("nw"), 64], 536870912, [sym("shl"), sym("nw"), 23]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_trim_due",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("keep_b"), sym("i64"), [sym("call"), "rt_acr_old_keep_floor"]],
                    [
                        sym("bytes"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("keep_b"), 0], [sym("<="), sym("bytes"), sym("keep_b")]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [[sym("b"), sym("i64"), 0], [sym("ts"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("b"), 6],
                        [
                            sym("let"),
                            [
                                [
                                    sym("bt"),
                                    sym("i64"),
                                    [
                                        sym("load-acq"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_ns"], [sym("shl"), sym("b"), 3]]],
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("bt"), 0],
                                    [
                                        sym("!="),
                                        [
                                            sym("load-acq"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3]]],
                                            0
                                        ],
                                        0
                                    ],
                                    [sym("or"), [sym("=="), sym("ts"), 0], [sym("<"), sym("bt"), sym("ts")]]
                                ],
                                [sym("set!"), sym("ts"), sym("bt")]
                            ]
                        ],
                        [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                    ],
                    [sym("if"), [sym("=="), sym("ts"), 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [
                            [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                            [
                                sym("due"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    sym("ts"),
                                    [sym("if"), [sym("u>"), sym("bytes"), [sym("call"), "rt_acr_old_warm_cap"]], 11000000, 251000000]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 0]],
                        [
                            sym("ret"),
                            [sym("if"), [sym(">"), sym("due"), sym("now")], sym("due"), [sym("+"), sym("now"), 10000000]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the no-TC shutdown drain of the old-gen slab pool (for --acr --lib 0-byte teardown).
def xa_acr_rt_old_pool_drain():
    return [
        [
            sym("routine"),
            "rt_acr_old_pool_drain",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [sym("lp"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
                    [sym("fbase"), sym("i64"), [sym("sym-addr"), "acr_old_pool_free"]],
                    [sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_old_pool_cnt"]],
                    [sym("hds"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                    [sym("b"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lp")], 0, 1], 0],
                    [
                        sym("while"),
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("lp")], 0], 0],
                        [sym("spin-hint")]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 6],
                    [
                        sym("storex"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("hds")],
                        sym("b"),
                        8,
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("fbase"), [sym("shl"), sym("b"), 3]]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("fbase"), [sym("shl"), sym("b"), 3]]],
                        0,
                        0
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("b"), 3]]],
                        0,
                        0
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_seen"], [sym("shl"), sym("b"), 3]]],
                        0,
                        [
                            sym("load-acq"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_act"], [sym("shl"), sym("b"), 3]]],
                            0
                        ]
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_ns"], [sym("shl"), sym("b"), 3]]],
                        0,
                        0
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_cap"]], 0, -1],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_hits"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_misses"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lp")], 0, 0],
                [sym("set!"), sym("b"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 6],
                    [
                        sym("let"),
                        [
                            [sym("cur"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("hds")], sym("b"), 8, 0]],
                            [sym("sz"), sym("i64"), [sym("shl"), 65536, sym("b")]]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("let"),
                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                                [sym("set!"), sym("cur"), sym("nx")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("ret")]
            ]
        ]
    ]

# Emit heap evacuation before a receiver detaches its parked stack.
# local
def xa_acr_rt_abi_park_evac():
    return [
        [
            sym("routine"),
            "rt_acr_park_snap_bytes",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("nnz0"), sym("i64"), [sym("call"), "rt_acr_snap_nnz", sym("tc")]],
                    [
                        sym("sc_drop"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122944]], 0], 0],
                            [
                                sym("+"),
                                1,
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122952]], 0], 0],
                                    1,
                                    0
                                ]
                            ],
                            0
                        ]
                    ],
                    [
                        sym("b0"),
                        sym("i64"),
                        [
                            sym("and"),
                            [
                                sym("+"),
                                [sym("+"), 16, [sym("shl"), [sym("+"), [sym("-"), sym("nnz0"), sym("sc_drop")], 2], 3]],
                                15
                            ],
                            -16
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("<"), sym("b0"), 32], 32, sym("b0")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_park_evac",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("act"), 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248], 0]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0],
                        0
                    ],
                    [sym("ret")]
                ],
                [
                    sym("if"),
                    [
                        sym("<="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("stk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40]],
                        [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48]],
                        [sym("top"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560]],
                        [sym("cns"), sym("i64"), [sym("+"), sym("top"), 896]],
                        [
                            sym("nsz"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("stk"), 0], [sym("=="), sym("tc"), [sym("+"), sym("stk"), sym("ssz")]]],
                        [sym("ret")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 168], 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2]
                        ],
                        [sym("ret")]
                    ],
                    [sym("if"), [sym("=="), [sym("call"), "rt_acr_tc_clean", sym("tc")], 0], [sym("ret")]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120],
                                [sym("+"), sym("cns"), sym("nsz")]
                            ],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136], 512],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 64], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 96], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 280], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 480], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648]], 0], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720]], 0], 0]
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 344], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 352], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 360], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 376], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 384], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 392], 0]
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sv"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122920]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("sv"), sym("stk")], [sym("u>"), [sym("+"), sym("sv"), 48], sym("top")]],
                            [sym("ret")]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 8], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 16], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 24], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 32], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 40], 0]
                            ],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("tc-load"), sym("nursery-start")], sym("cns")],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("<="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0],
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0]
                                ],
                                [sym("ret")]
                            ],
                            [sym("call-void"), "rt_acr_nursery_unspill", sym("cns"), sym("nsz")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("tc-load"), sym("nursery-start")], sym("cns")],
                            [sym("!="), [sym("tc-load"), sym("nursery-end")], [sym("+"), sym("cns"), sym("nsz")]]
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("used"), sym("i64"), [sym("-"), [sym("hp-get")], sym("cns")]],
                            [sym("fpv"), sym("i64"), [sym("fp-get")]],
                            [sym("os"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40]],
                            [sym("remcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 128]],
                            [sym("nsz0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32]],
                            [sym("sw_sz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 144, 40]],
                            [sym("tmp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024]]],
                            [sym("hlen"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("used"), 0],
                                [sym(">"), sym("used"), sym("nsz")],
                                [sym("u<="), sym("fpv"), sym("stk")],
                                [sym("u>="), sym("fpv"), sym("top")]
                            ],
                            [sym("ret")]
                        ],
                        [
                            sym("if"),
                            [sym(">"), [sym("+"), [sym("+"), 96, [sym("-"), sym("top"), sym("fpv")]], sym("sw_sz")], 2048],
                            [sym("ret")]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("os"), 0],
                                [sym("!="), [sym("call"), "rt_acr_nursery_direct_p", sym("tc"), sym("cns"), sym("used")], 0]
                            ],
                            [sym("ret")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("os"), 0],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym(">"), sym("used"), 1024],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 104], 0],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 112], 0],
                                    [sym("!="), sym("remcnt"), 0]
                                ],
                                [sym("ret")]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("u>"),
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56], sym("used")],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48]
                                ],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym(">"), sym("used"), 0], [sym("!="), sym("remcnt"), 0]],
                            [
                                sym("if"),
                                [sym("!="), sym("os"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904, 1],
                                    [sym("call-void"), "rt_gc_entry"],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904, 0]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("g0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144]],
                                        [sym("g1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152]],
                                        [sym("g2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160]],
                                        [sym("g3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168]]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40, sym("tmp")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56, sym("tmp")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48, [sym("+"), sym("tmp"), sym("used")]],
                                    [sym("call-void"), "rt_gc_entry"],
                                    [
                                        sym("set!"),
                                        sym("hlen"),
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56], sym("tmp")]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144, sym("g0")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152, sym("g1")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160, sym("g2")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168, sym("g3")]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("soff"), sym("i64"), [sym("+"), 64, [sym("and"), [sym("+"), sym("hlen"), 15], -16]]],
                                [sym("stk_est"), sym("i64"), [sym("+"), [sym("-"), sym("top"), sym("fpv")], sym("sw_sz")]],
                                [sym("hkey"), sym("i64"), [sym("+"), [sym("shl"), sym("stk_est"), 16], sym("hlen")]],
                                [sym("hc"), sym("i64"), [sym("call"), "rt_acr_dimg_hint", sym("hkey"), 32]],
                                [
                                    sym("cls"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("hc"), 32],
                                        sym("hc"),
                                        [
                                            sym("shr"),
                                            [
                                                sym("-"),
                                                [
                                                    sym("+"),
                                                    [sym("+"), sym("soff"), [sym("call"), "rt_acr_park_snap_bytes", sym("tc")]],
                                                    sym("stk_est")
                                                ],
                                                1
                                            ],
                                            6
                                        ]
                                    ]
                                ],
                                [
                                    sym("blk"),
                                    sym("i64"),
                                    [sym("if"), [sym("<="), sym("cls"), 31], [sym("call"), "rt_acr_cblk_alloc", sym("cls")], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("blk"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("hlen"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("nb"),
                                                    sym("i64"),
                                                    [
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
                                            [sym("hp-set"), [sym("+"), sym("cns"), sym("nb")]],
                                            [sym("hl-set"), [sym("+"), sym("cns"), sym("nsz")]]
                                        ]
                                    ],
                                    [sym("ret")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("hlen"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("hlen"),
                                        [
                                            sym("call"),
                                            "rt_acr_park_gc_move",
                                            sym("tc"),
                                            sym("cns"),
                                            sym("nsz"),
                                            sym("nsz0"),
                                            sym("tmp"),
                                            sym("hlen"),
                                            [sym("+"), sym("blk"), 64],
                                            sym("hlen")
                                        ]
                                    ],
                                    [sym("hp-set"), sym("cns")],
                                    [sym("hl-set"), [sym("+"), sym("cns"), sym("nsz")]]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, sym("cls")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 8, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16, sym("hlen")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24, 0],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("blk")],
                                56,
                                [sym("or"), sym("hkey"), [sym("if"), [sym("<"), sym("hc"), 32], [sym("shl"), 1, 40], 0]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("hp-get")], sym("cns")],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 128], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24, 2]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248, sym("blk")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit parked heap restoration and deadline clock helpers.
# local
def xa_acr_rt_abi_park_restore():
    return [
        [
            sym("routine"),
            "rt_acr_park_restore",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("act"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [[sym("blk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248]]],
                    [sym("if"), [sym("=="), sym("blk"), 0], [sym("ret")]],
                    [
                        sym("let"),
                        [
                            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16]],
                            [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24]],
                            [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16]],
                            [sym("ne"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24]],
                            [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("hlen"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("g0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144]],
                                    [sym("g1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152]],
                                    [sym("g2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160]],
                                    [sym("g3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168]],
                                    [sym("nsz0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32]],
                                    [sym("hb"), sym("i64"), [sym("+"), sym("blk"), 64]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40, sym("ns")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56, sym("ns")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48, sym("ne")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16, sym("hb")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24, [sym("+"), sym("hb"), sym("hlen")]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32, sym("hlen")],
                                [sym("hp-set"), [sym("+"), sym("hb"), sym("hlen")]],
                                [sym("hl-set"), [sym("+"), sym("hb"), sym("hlen")]],
                                [sym("call-void"), "rt_gc_entry"],
                                [sym("set!"), sym("nb"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16, sym("ns")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24, sym("ne")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32, sym("nsz0")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144, sym("g0")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152, sym("g1")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160, sym("g2")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168, sym("g3")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym(">"), sym("hlen"), 0], [sym("=="), [sym("and"), sym("fl"), 2], 0]],
                            [sym("progn"), [sym("hp-set"), sym("nb")], [sym("hl-set"), sym("ne")]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248, 0],
                        [sym("call-void"), "rt_acr_cblk_free", sym("blk")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_clock_now",
            [[sym("stc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [
                    sym("if"),
                    [
                        sym(">"),
                        sym("now"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0, sym("now")]
                ],
                [sym("ret"), sym("now")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dl_after",
            [[sym("now"), sym("i64")], [sym("rel_ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), 1]],
            [
                sym("if"),
                [sym(">"), sym("rel_ns"), [sym("-"), 9223372036854775807, sym("now")]],
                [sym("ret"), 9223372036854775807]
            ],
            [sym("ret"), [sym("+"), sym("now"), sym("rel_ns")]]
        ]
    ]

# Emit parked deadline queue and timer arming routines.
# local
def xa_acr_rt_abi_park_timers():
    return [
        [
            sym("routine"),
            "rt_acr_park_timer_locked",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("park_dl"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym(">"), sym("park_dl"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, sym("park_dl")],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0],
                        [sym("ret"), [sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("park_dl")]]
                    ],
                    [sym("call-void"), "rt_acr_timer_update_locked", sym("w"), sym("act"), sym("park_dl")],
                    [sym("ret"), 1]
                ]
            ],
            [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0],
            [sym("if"), [sym(">"), sym("park_dl"), -2], [sym("ret"), 1]],
            [
                sym("let*"),
                [
                    [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]],
                    [
                        sym("n"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472]], 0]
                    ],
                    [sym("rel"), sym("i64"), [sym("-"), -2, sym("park_dl")]],
                    [sym("tk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("n"), 32],
                    [
                        sym("let"),
                        [
                            [
                                sym("dl"),
                                sym("i64"),
                                [sym("call"), "rt_acr_dl_after", [sym("call"), "rt_acr_clock_now", sym("stc")], sym("rel")]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, sym("dl")],
                        [sym("ret"), [sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("dl")]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("e"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 126488], [sym("shl"), sym("n"), 5]]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, -2],
                    [
                        sym("if"),
                        [sym("=="), sym("n"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126480]], 0, sym("tk")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0, sym("act")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("e")],
                        8,
                        [sym("call"), "rt_acr_park_key", sym("act")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16, sym("rel")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, sym("tk")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("stc"), 126472]],
                        0,
                        [sym("+"), sym("n"), 1]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_park_key",
            [[sym("act"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("or"),
                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0], 32],
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 120], 4294967295]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_arm_pending_locked",
            [
                [sym("w"), sym("i64")],
                [sym("stc"), sym("i64")],
                [sym("tk"), sym("i64")],
                [sym("all_p"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("n"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472]], 0]
                    ],
                    [sym("i"), sym("i64"), 0],
                    [sym("kept"), sym("i64"), 0],
                    [sym("now"), sym("i64"), 0],
                    [sym("requeued"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("e"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 126488], [sym("shl"), sym("i"), 5]]],
                            [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 4],
                                [
                                    sym("=="),
                                    [sym("call"), "rt_acr_park_key", sym("act")],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8]
                                ],
                                [
                                    sym("=="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 8],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]
                                ],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 128], -2],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), sym("all_p"), 0],
                                    [
                                        sym(">="),
                                        [sym("-"), sym("tk"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("e"), 24]], 0]],
                                        2
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("now"), 0],
                                        [sym("set!"), sym("now"), [sym("call"), "rt_acr_clock_now", sym("stc")]]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("dl"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_acr_dl_after",
                                                    sym("now"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16]
                                                ]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, sym("dl")],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("dl")], 0],
                                            [
                                                sym("progn"),
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 0],
                                                [sym("fence")],
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0],
                                                [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                                                [sym("set!"), sym("requeued"), 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("ke"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 126488], [sym("shl"), sym("kept"), 5]]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("ke"), sym("e")],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ke")], 0, sym("act")],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("ke")],
                                                8,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("ke")],
                                                16,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("ke")],
                                                24,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("kept"), [sym("+"), sym("kept"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472]], 0, sym("kept")],
                [
                    sym("if"),
                    [sym("!="), sym("kept"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("stc"), 126480]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126512]], 0]
                    ]
                ],
                [sym("ret"), sym("requeued"), sym("now")]
            ]
        ]
    ]

# Build the empty-mailbox park and timeout branch.
# local
def xa_acr_rt_abi_mailbox_empty():
    return [
        sym("if"),
        [sym("=="), sym("m"), 0],
        [
            sym("progn"),
            [
                sym("if"),
                [sym("=="), sym("is_green"), 0],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_mlane_take_locked", sym("act")], 0],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("continue")]]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("skip_lk"), 0],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("is_green"), 0], [sym("=="), sym("dl_ns"), -1]],
                    [sym("if"), [sym("!="), [sym("call"), "rt_acr_try_recv_handoff", sym("act")], 0], [sym("continue")]],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("dl_ns"), 0], [sym("ret"), [None], 0]],
            [
                sym("let"),
                [[sym("now"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("!="), sym("is_green"), 0],
                    [
                        sym("if"),
                        [sym("!="), sym("dl_ns"), -1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("stc"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [
                                            sym("i64->ptr"),
                                            [
                                                sym("+"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0],
                                                48
                                            ]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("is_green"), 2],
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 128], -1]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0],
                                    [sym("ret"), [None], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("dl_ns"), -1],
                                [
                                    sym("if"),
                                    [sym("=="), sym("is_green"), 2],
                                    [
                                        sym("set!"),
                                        sym("dl_ns"),
                                        [
                                            sym("call"),
                                            "rt_acr_dl_after",
                                            [sym("call"), "rt_acr_clock_now", sym("stc")],
                                            [sym("-"), -2, sym("dl_ns")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym(">="),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0],
                                            sym("dl_ns")
                                        ],
                                        [sym("ret"), [None], 0]
                                    ],
                                    [sym("set!"), sym("now"), [sym("call"), "rt_acr_clock_now", sym("stc")]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                                        [sym("ret"), [None], 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("dl_ns"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                                [sym("ret"), [None], 0]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("is_green"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [
                                sym("w"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122896]], 0]
                            ],
                            [sym("sched_rsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 40]],
                            [sym("sched_tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720]], 0], 0],
                            [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")]
                        ],
                        [
                            sym("if"),
                            [
                                sym(">"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0]
                            ],
                            [sym("call-void"), "rt_acr_park_evac"]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122928]], 0, 6],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122936]], 0, sym("dl_ns")],
                        [
                            sym("call-void"),
                            "rt_acr_ctx_switch",
                            [sym("+"), sym("act"), 24],
                            sym("sched_rsp"),
                            sym("sched_tc")
                        ],
                        [sym("call-void"), "rt_acr_finish_handoff"],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248], 0],
                            [sym("call-void"), "rt_acr_park_restore"]
                        ],
                        [sym("set!"), sym("tc0"), [sym("tc-load"), sym("base")]],
                        [sym("set!"), sym("is_green"), 2]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_sim_release"],
                        [
                            sym("let"),
                            [[sym("sp"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [
                                    sym("and"),
                                    [sym("<"), sym("sp"), 4096],
                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 168], 0],
                                    [
                                        sym("=="),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_head"]], 0],
                                        0
                                    ],
                                    [
                                        sym("=="),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_ovf"]], 0],
                                        0
                                    ]
                                ],
                                [sym("spin-hint")],
                                [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("sp"), 4096],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("<"), sym("dl_ns"), 0],
                                            [sym(">="), [sym("-"), sym("dl_ns"), sym("now")], 50000000]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_acr_msg_pool_trim_idle", 0, 0, 0, -1],
                                            [sym("call-void"), "rt_acr_old_pool_trim_idle", 0, 0, 0, -1]
                                        ]
                                    ],
                                    [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 120, 1],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [
                                                sym("=="),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_head"]], 0],
                                                0
                                            ],
                                            [
                                                sym("=="),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_ovf"]], 0],
                                                0
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("dl_ns"), 0],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]],
                                                    [sym("sec"), sym("i64"), [sym("udiv"), sym("rem"), 1000000000]],
                                                    [sym("nsec"), sym("i64"), [sym("-"), sym("rem"), [sym("*"), sym("sec"), 1000000000]]],
                                                    [sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                                                ],
                                                [sym("store"), sym("i64"), sym("tsp"), 0, sym("sec")],
                                                [sym("store"), sym("i64"), sym("tsp"), 8, sym("nsec")],
                                                [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152], 128, sym("mseq"), sym("ts_i"), 0, 0]
                                            ],
                                            [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152], 128, sym("mseq"), 0, 0, 0]
                                        ]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 120, 0]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("continue")]
        ]
    ]

# Build the lock-free private mailbox batch pop (4 KiB immediate page or odd-tagged glane chain).
# local
def xa_acr_rt_abi_mailbox_pop_batch():
    return [sym("progn"), xa_acr_links_recv_pbatch_form(True), [sym("let"), [[sym("sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 232]]], [sym("if"), [sym("and"), [sym("!="), sym("sp"), 0], [sym("=="), [sym("and"), sym("sp"), 1], 0]], [sym("let*"), [[sym("ri"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24]], [sym("word"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp")], sym("ri"), 8, 40]], [sym("next_i"), sym("i64"), [sym("+"), sym("ri"), 1]], [sym("p_car"), sym("i64"), 0], [sym("p_cdr"), sym("i64"), 0]], [sym("if"), [sym("=="), sym("word"), 4], [sym("progn"), [sym("set!"), sym("p_car"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp")], [sym("+"), sym("ri"), 1], 8, 40]], [sym("set!"), sym("p_cdr"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp")], [sym("+"), sym("ri"), 2], 8, 40]], [sym("set!"), sym("next_i"), [sym("+"), sym("ri"), 3]]]], [sym("if"), [sym("<"), sym("next_i"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24, sym("next_i")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 224], 1]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232, 0], [sym("call-void"), "rt_acr_msg_free", sym("sp")]]], [sym("if"), [sym("=="), sym("word"), 4], [sym("let"), [[sym("vc"), sym("val"), [sym("if"), [sym("=="), sym("p_car"), 6], [sym("true")], [sym("i64->val"), sym("p_car")]]], [sym("vd"), sym("val"), [sym("if"), [sym("=="), sym("p_cdr"), 6], [sym("true")], [sym("i64->val"), sym("p_cdr")]]]], [sym("ret"), [sym("call"), "rt_b_cons", sym("vc"), sym("vd")], 1]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6], [sym("true")], [sym("i64->val"), sym("word")]], 1]]]]]

# Emit the non-parking wire-decode unwind helper for detached ACR mailbox nodes.
# Allocating the 1-slot unwind entry in its own frame guarantees the slot lives on the current
# stack even when rt_acr_recv_mbox_impl previously parked and relocated its green-actor stack.
# local
def xa_acr_rt_abi_recv_decode_wire():
    return [
        [
            sym("routine"),
            "rt_acr_recv_decode_wire",
            [[sym("m"), sym("i64")]],
            sym("->"),
            [sym("val"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, [sym("or"), sym("m"), 1]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672]], 0, sym("slot")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680]], 0, 1],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688]], 0, 0],
                [
                    sym("let-mv"),
                    [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                    [sym("call"), "rt_wire_decode", sym("m")],
                    [sym("call"), "rt_w2p_pool_rec_clear"],
                    [sym("call-void"), "rt_acr_msg_free", sym("m")],
                    [
                        sym("let"),
                        [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69720]], 0], 0],
                            [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc1")]
                        ]
                    ],
                    [sym("ret"), sym("mv"), sym("ok")]
                ]
            ]
        ]
    ]

# Assemble the mailbox receive loop with its original lock and retry scopes.
# local
def xa_acr_rt_abi_mailbox_recv():
    return [[sym("routine"), "rt_acr_recv_mbox_impl", [[sym("dl_ns"), sym("i64")]], sym("->"), [sym("val"), sym("i64")], [sym("let"), [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]], [sym("let*"), [[sym("act0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122888]], 0]], [sym("is_green"), sym("i64"), [sym("if"), [sym("!="), sym("act0"), 0], 1, 0]], [sym("act"), sym("i64"), [sym("if"), [sym("!="), sym("act0"), 0], sym("act0"), [sym("call"), "rt_acr_current_actor"]]], [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]], [sym("while"), [sym("=="), 1, 1], [sym("if"), [sym("and"), [sym("!="), sym("is_green"), 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]], [sym("ret"), [None], 0]]], [sym("if"), [sym("!="), sym("is_green"), 0], [sym("let"), [[sym("hw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122960]], 0]]], [sym("if"), [sym("!="), sym("hw"), 0], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("hw"), 3]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122960]], 0, 0], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 0], [sym("ret"), [sym("i64->val"), sym("word")], 1]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6], [sym("true")], [sym("i64->val"), sym("word")]], 1]]]]], xa_acr_rt_abi_mailbox_pop_batch(), [sym("if"), [sym("=="), sym("is_green"), 0], [sym("let-mv"), [[sym("lw"), sym("i64")], [sym("lok"), sym("i64")]], [sym("call"), "rt_acr_mlane_pop", sym("act")], [sym("if"), [sym("!="), sym("lok"), 0], [sym("ret"), [sym("if"), [sym("=="), sym("lw"), 6], [sym("true")], [sym("i64->val"), sym("lw")]], 1]]]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]], [sym("m"), sym("i64"), 0], [sym("mseq"), sym("i64"), 0], [sym("skip_lk"), sym("i64"), 0]], [sym("if"), [sym("and"), [sym("!="), sym("is_green"), 0], [sym("!="), sym("dl_ns"), 0], [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 200], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 72], 0], [sym("=="), [sym("shr"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 152], 48], 0]], [sym("set!"), sym("skip_lk"), 1]], [sym("if"), [sym("=="), sym("skip_lk"), 0], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("mlk")]], [sym("let"), [[sym("inline_word"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 200]]], [sym("if"), [sym("!="), sym("inline_word"), 0], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("inline_word"), 3]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 200, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168], 1]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 0], [sym("ret"), [sym("i64->val"), sym("word")], 1]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6], [sym("true")], [sym("i64->val"), sym("word")]], 1]]]], [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 72]], [sym("if"), [sym("!="), sym("m"), 0], [sym("let"), [[sym("detach"), sym("i64"), 1], [sym("immediate"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16], [sym("shl"), 1, 59]]], [sym("word"), sym("i64"), 0], [sym("p_car"), sym("i64"), 0], [sym("p_cdr"), sym("i64"), 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168], 1]], [sym("if"), [sym("!="), sym("immediate"), 0], [sym("let*"), [[sym("ri"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24]], [sym("next_i"), sym("i64"), [sym("+"), sym("ri"), 1]]], [sym("set!"), sym("word"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], sym("ri"), 8, 40]], [sym("if"), [sym("=="), sym("word"), 4], [sym("progn"), [sym("set!"), sym("p_car"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], [sym("+"), sym("ri"), 1], 8, 40]], [sym("set!"), sym("p_cdr"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], [sym("+"), sym("ri"), 2], 8, 40]], [sym("set!"), sym("next_i"), [sym("+"), sym("ri"), 3]]]], [sym("if"), [sym("<"), sym("next_i"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32]], [sym("let"), [[sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32]], [sym("j"), sym("i64"), sym("next_i")], [sym("k"), sym("i64"), 0]], [sym("while"), [sym("<"), sym("j"), sym("end")], [sym("set!"), sym("j"), [sym("+"), sym("j"), [sym("if"), [sym("=="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], sym("j"), 8, 40], 4], 3, 1]]], [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168], sym("k")]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224, sym("k")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24, sym("next_i")], [sym("set!"), sym("detach"), 2]]]]], [sym("if"), [sym("!="), sym("detach"), 0], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 72, sym("nxt")], [sym("if"), [sym("=="), sym("nxt"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 80, 0]]]], [sym("if"), [sym("!="), sym("immediate"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("if"), [sym("=="), sym("detach"), 2], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232, sym("m")]], [sym("if"), [sym("=="), sym("detach"), 1], [sym("call-void"), "rt_acr_msg_free", sym("m")]], [sym("if"), [sym("=="), sym("word"), 4], [sym("let"), [[sym("vc"), sym("val"), [sym("if"), [sym("=="), sym("p_car"), 6], [sym("true")], [sym("i64->val"), sym("p_car")]]], [sym("vd"), sym("val"), [sym("if"), [sym("=="), sym("p_cdr"), 6], [sym("true")], [sym("i64->val"), sym("p_cdr")]]]], [sym("ret"), [sym("call"), "rt_b_cons", sym("vc"), sym("vd")], 1]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6], [sym("true")], [sym("i64->val"), sym("word")]], 1]]]], [sym("if"), [sym("!="), sym("is_green"), 0], [sym("let"), [[sym("gh"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 152]]], [sym("if"), [sym("and"), [sym("!="), [sym("shr"), sym("gh"), 48], 0], [sym("=="), [sym("and"), sym("gh"), 1], 0]], [sym("let"), [[sym("c"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 152, 2]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("let"), [[sym("cnt"), sym("i64"), [sym("shr"), sym("c"), 48]], [sym("f"), sym("i64"), [sym("call"), "rt_acr_mlane_reverse", [sym("and"), sym("c"), 281474976710652]]]], [sym("if"), [sym("!="), sym("f"), 0], [sym("let"), [[sym("word"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("f")], 8]], [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("f")], 0]]], [sym("if"), [sym("!="), sym("nx"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224, [sym("-"), sym("cnt"), 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232, [sym("or"), sym("nx"), 1]]]], [sym("call-void"), "rt_acr_mlane_ret_one", sym("f")], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 0], [sym("ret"), [sym("i64->val"), sym("word")], 1]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6], [sym("true")], [sym("i64->val"), sym("word")]], 1]]], [sym("continue")]]]]], [sym("set!"), sym("mseq"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 152]]]]]], xa_acr_rt_abi_mailbox_empty(), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("if"), [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16], [sym("shl"), 1, 57]], 0], [sym("let"), [[sym("av"), sym("val"), [sym("call"), "rt_acr_mv_adopt", sym("m")]]], [sym("ret"), sym("av"), 1]]], [sym("let-mv"), [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]], [sym("call"), "rt_acr_recv_decode_wire", sym("m")], [sym("if"), [sym("!="), sym("ok"), 0], [sym("ret"), sym("mv"), 1]]]]], [sym("ret"), [None], 0]]]]]

# Emit the current actor PID builtin.
# local
def xa_acr_rt_abi_self():
    return [
        [
            sym("routine"),
            "rt_acr_self",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [
                        sym("nid"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                    ],
                    [
                        sym("lid"),
                        sym("i64"),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0], 4294967295]
                    ],
                    [sym("raw"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32], sym("lid")]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 4168],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, sym("raw")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ]
    ]

# Emit a process-wide correlation reference allocator that saturates rather than recycling ids.
# local
def xa_acr_rt_abi_make_ref():
    return [
        [
            sym("routine"),
            "rt_acr_make_ref",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [
                sym("let*"),
                [
                    [sym("word"), sym("i64"), [sym("sym-addr"), "acr_next_ref"]],
                    [sym("next"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("word")], 0]]
                ],
                [
                    sym("while"),
                    [sym("<="), sym("next"), 1152921504606846975],
                    [
                        sym("let-mv"),
                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("word")], 0, sym("next"), [sym("+"), sym("next"), 1]],
                        [sym("if"), sym("ok"), [sym("ret"), [sym("fix-word"), [sym("shl"), sym("next"), 3]]]],
                        [sym("set!"), sym("next"), sym("old")]
                    ]
                ],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_ref_ovf"]],
                [sym("ret"), [None]]
            ]
        ]
    ]

# Build descriptor initialization, publication, and failure cleanup.
# local
def xa_acr_rt_abi_spawn_publish():
    return [
        sym("let"),
        [
            [sym("c_fn"), sym("val"), sym("fn_keep")],
            [sym("cap_b"), sym("i64"), 0],
            [sym("cap_bump"), sym("i64"), 0],
            [sym("cap_e"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [sym("or"), [sym("=="), sym("slab"), 0], [sym("!="), sym("tc"), 0]],
            [
                sym("let-mv"),
                [
                    [sym("cf"), sym("val")],
                    [sym("cb"), sym("i64")],
                    [sym("cbump"), sym("i64")],
                    [sym("ce"), sym("i64")]
                ],
                [sym("call"), "rt_acr_copy_capture", sym("fn_keep"), sym("tc")],
                [sym("set!"), sym("c_fn"), sym("cf")],
                [sym("set!"), sym("cap_b"), sym("cb")],
                [sym("set!"), sym("cap_bump"), sym("cbump")],
                [sym("set!"), sym("cap_e"), sym("ce")]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("act"),
                    sym("i64"),
                    [sym("if"), [sym("<"), sym("cap_b"), 0], 0, [sym("call"), "rt_acr_desc_alloc"]]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("act"), 0],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("!="), sym("tc"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                            [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                            [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                            [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                            [sym("if"), [sym("!="), sym("slab"), 0], [sym("call-void"), "rt_acr_tc_put", sym("tc")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("cap_b"), 0],
                        [sym("call-void"), "rt_acr_cap_release", sym("cap_b"), [sym("-"), sym("cap_e"), sym("cap_b")]]
                    ],
                    [
                        sym("call-void"),
                        "rt_acr_free_actor_region",
                        sym("stk"),
                        sym("tc"),
                        sym("ns0"),
                        sym("rb0"),
                        sym("stk_bytes")
                    ],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1],
                    [sym("if"), [sym("u>"), sym("amsg"), 15], [sym("call-void"), "rt_w2p_msg_free", sym("amsg")]],
                    [
                        sym("if"),
                        [sym("and"), [sym("<"), sym("cap_b"), 0], [sym("!="), sym("cap_b"), -3]],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_cap_err"]],
                        [sym("call-void"), "rt_gc_oom"]
                    ],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [sym(">"), sym("cap_b"), 0],
                [
                    sym("let"),
                    [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                    [sym("store"), sym("i64"), sym("tp"), 40, sym("cap_b")],
                    [sym("store"), sym("i64"), sym("tp"), 48, sym("cap_e")],
                    [sym("store"), sym("i64"), sym("tp"), 56, sym("cap_bump")],
                    [sym("store"), sym("i64"), sym("tp"), 64, 0],
                    [sym("store"), sym("i64"), sym("tp"), 72, 0]
                ]
            ],
            [
                sym("if"),
                [sym("u>"), sym("amsg"), 15],
                [sym("set!"), sym("amsg"), [sym("call"), "rt_acr_sarg_compact", sym("amsg")]]
            ],
            [
                sym("let"),
                [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
                [sym("store"), sym("i64"), sym("ap"), 0, sym("lid")],
                [sym("store"), sym("i64"), sym("ap"), 8, sym("widx")],
                [sym("store"), sym("i64"), sym("ap"), 16, 0],
                [sym("store"), sym("i64"), sym("ap"), 32, sym("tc")],
                [sym("store"), sym("i64"), sym("ap"), 40, sym("stk")],
                [sym("store"), sym("i64"), sym("ap"), 48, sym("stk_bytes")],
                [sym("store-rel"), sym("i64"), sym("ap"), 88, 1],
                [sym("store"), sym("val"), sym("ap"), 104, sym("c_fn")],
                [sym("store"), sym("i64"), sym("ap"), 112, sym("amsg")],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("amsg"), 0], [sym("u<="), sym("amsg"), 15]],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("ap"), 224, sym("sw0")],
                        [sym("store"), sym("i64"), sym("ap"), 232, sym("sw1")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("slab"), 0],
                    [sym("store"), sym("i64"), sym("ap"), 24, 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("srsp"),
                                sym("i64"),
                                [sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("ns0"), sym("rb0")]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24, sym("srsp")]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("cur_w"), 0], [sym("=="), sym("w"), sym("cur_w")]],
                [
                    sym("let"),
                    [[sym("old_cached"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104]]],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208, 1],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104, sym("act")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 112, sym("lid")],
                    [
                        sym("if"),
                        [sym("!="), sym("old_cached"), 0],
                        [sym("call-void"), "rt_acr_desc_release", sym("old_cached")]
                    ]
                ]
            ],
            [sym("call-void"), "rt_acr_tbl_insert", sym("act")],
            [sym("call-void"), "rt_acr_spawn_enqueue", sym("w"), sym("cur_w"), sym("act")],
            [sym("ret"), sym("pid_val")]
        ]
    ]

# Emit worker-local live-actor credit reservation, cold reclaim, and sticky peer placement helpers for rt_acr_spawn.
# local
def xa_acr_rt_abi_spawn_helpers():
    return [
        [
            sym("routine"),
            "rt_acr_live_reclaim_all",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    [
                        sym("warr"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                    ],
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]]],
                    [sym("tot"), sym("i64"), 0],
                    [sym("k"), sym("i64"), 0]
                ],
                [sym("if"), [sym("=="), sym("warr"), 0], [sym("ret"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("nw")],
                    [
                        sym("let"),
                        [
                            [
                                sym("stc"),
                                sym("i64"),
                                [
                                    sym("load-acq"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("k"), 192]]],
                                    48
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("stc"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("tk"),
                                        sym("i64"),
                                        [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127592]], 0, 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tk"), 0],
                                    [
                                        sym("progn"),
                                        [sym("xadd"), sym("i64"), sym("lp"), 0, [sym("-"), 0, sym("tk")]],
                                        [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("tk")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("tot"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("tc_c"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("<="), [sym("load"), sym("i64"), sym("lp"), 0], [sym("shr"), sym("tc_c"), 1]],
                                [
                                    sym("!="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                    sym("tc_c")
                                ]
                            ],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                                0,
                                sym("tc_c")
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("tot")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_live_take",
            [[sym("cur_w"), sym("i64")], [sym("max_l"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]]]],
                [
                    sym("if"),
                    [sym("!="), sym("cur_w"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("cp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48], 127592]
                                ]
                            ],
                            [sym("cr"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("cr"), 0],
                            [
                                sym("let-mv"),
                                [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                                [sym("cas"), sym("i64"), sym("cp"), 0, sym("cr"), [sym("-"), sym("cr"), 1]],
                                [
                                    sym("if"),
                                    sym("ok"),
                                    [
                                        sym("let"),
                                        [[sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 0]]],
                                        [sym("ret"), [sym("if"), [sym("<"), sym("v"), sym("max_l")], sym("v"), [sym("-"), sym("max_l"), 1]]]
                                    ],
                                    [sym("set!"), sym("cr"), sym("seen")]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("cur0"), sym("i64"), [sym("load-acq"), sym("i64"), sym("lp"), 0]]],
                            [
                                sym("if"),
                                [sym("and"), [sym(">"), sym("cur0"), 256], [sym(">="), sym("max_l"), 1024]],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("nw_l"),
                                            sym("i64"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                                        ],
                                        [sym("guard"), sym("i64"), [sym("*"), sym("nw_l"), 96]],
                                        [sym("efl"), sym("i64"), [sym("if"), [sym(">"), sym("nw_l"), 32], [sym("shl"), sym("nw_l"), 1], 64]]
                                    ],
                                    [
                                        sym("while"),
                                        [
                                            sym("and"),
                                            [sym(">"), sym("cur0"), 256],
                                            [sym(">"), [sym("-"), sym("max_l"), sym("cur0")], sym("guard")],
                                            [sym("<="), [sym("+"), sym("cur0"), 32], sym("max_l")]
                                        ],
                                        [
                                            sym("let-mv"),
                                            [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                                            [sym("cas"), sym("i64"), sym("lp"), 0, sym("cur0"), [sym("+"), sym("cur0"), 32]],
                                            [
                                                sym("if"),
                                                sym("ok"),
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("tc_c"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0]
                                                        ]
                                                    ],
                                                    [sym("xadd"), sym("i64"), sym("cp"), 0, 31],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("and"),
                                                            [sym(">"), sym("tc_c"), sym("efl")],
                                                            [sym(">"), [sym("+"), sym("cur0"), 32], [sym("+"), sym("tc_c"), 128]],
                                                            [
                                                                sym(">"),
                                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                                sym("efl")
                                                            ]
                                                        ],
                                                        [
                                                            sym("store-rel"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                                                            0,
                                                            sym("efl")
                                                        ]
                                                    ],
                                                    [sym("ret"), sym("cur0")]
                                                ],
                                                [sym("set!"), sym("cur0"), sym("seen")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("tc_c"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0]
                        ],
                        [
                            sym("nw_s"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                        ],
                        [sym("efl"), sym("i64"), [sym("if"), [sym(">"), sym("nw_s"), 32], [sym("shl"), sym("nw_s"), 1], 64]]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("lp"), 0]]],
                            [
                                sym("while"),
                                [sym("<"), sym("cur"), sym("max_l")],
                                [
                                    sym("let-mv"),
                                    [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [sym("cas"), sym("i64"), sym("lp"), 0, sym("cur"), [sym("+"), sym("cur"), 1]],
                                    [
                                        sym("if"),
                                        sym("ok"),
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym(">"), sym("cur"), [sym("+"), sym("tc_c"), 128]],
                                                    [sym(">"), sym("tc_c"), sym("efl")],
                                                    [
                                                        sym(">"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                        sym("efl")
                                                    ]
                                                ],
                                                [
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                                                    0,
                                                    sym("efl")
                                                ]
                                            ],
                                            [sym("ret"), sym("cur")]
                                        ],
                                        [sym("set!"), sym("cur"), sym("seen")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), [sym("call"), "rt_acr_live_reclaim_all"], 0],
                                    [sym(">="), [sym("load-acq"), sym("i64"), sym("lp"), 0], sym("max_l")]
                                ],
                                [sym("ret"), -1]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), -1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_live_put",
            [[sym("stc"), sym("i64")], [sym("flush_all"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127592]]],
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("flush_all"), 0],
                    [
                        sym("let"),
                        [[sym("tk"), sym("i64"), [sym("xchg"), sym("i64"), sym("cp"), 0, 0]]],
                        [
                            sym("if"),
                            [sym(">"), sym("tk"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0, [sym("-"), 0, sym("tk")]]],
                                    [
                                        sym("tc_c"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<="), [sym("-"), sym("prev_r"), sym("tk")], [sym("shr"), sym("tc_c"), 1]],
                                        [
                                            sym("!="),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                            sym("tc_c")
                                        ]
                                    ],
                                    [
                                        sym("store-rel"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                                        0,
                                        sym("tc_c")
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("max_l"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_live"]], 0]
                        ],
                        [
                            sym("guard"),
                            sym("i64"),
                            [
                                sym("*"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0],
                                96
                            ]
                        ],
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 0]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("load-acq"), sym("i64"), sym("cp"), 0], 0],
                            [
                                sym("or"),
                                [sym("<="), sym("cur"), 256],
                                [sym("<="), [sym("-"), sym("max_l"), sym("cur")], sym("guard")]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0, -1]],
                                [
                                    sym("tc_c"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("<="), [sym("-"), sym("prev_r"), 1], [sym("shr"), sym("tc_c"), 1]],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                        sym("tc_c")
                                    ]
                                ],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                                    0,
                                    sym("tc_c")
                                ]
                            ],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("cr"), sym("i64"), [sym("+"), [sym("xadd"), sym("i64"), sym("cp"), 0, 1], 1]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("max_l"), 1024],
                                [sym("<="), [sym("-"), sym("max_l"), [sym("load"), sym("i64"), sym("lp"), 0]], sym("guard")]
                            ],
                            [
                                sym("let"),
                                [[sym("tk"), sym("i64"), [sym("xchg"), sym("i64"), sym("cp"), 0, 0]]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tk"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0, [sym("-"), 0, sym("tk")]]],
                                            [
                                                sym("tc_c"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("<="), [sym("-"), sym("prev_r"), sym("tk")], [sym("shr"), sym("tc_c"), 1]],
                                                [
                                                    sym("!="),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                    sym("tc_c")
                                                ]
                                            ],
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                                                0,
                                                sym("tc_c")
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("cr"), 64],
                                [
                                    sym("let-mv"),
                                    [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [sym("cas"), sym("i64"), sym("cp"), 0, sym("cr"), [sym("-"), sym("cr"), 32]],
                                    [
                                        sym("if"),
                                        sym("ok"),
                                        [
                                            sym("let*"),
                                            [
                                                [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0, -32]],
                                                [
                                                    sym("tc_c"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("<="), [sym("-"), sym("prev_r"), 32], [sym("shr"), sym("tc_c"), 1]],
                                                    [
                                                        sym("!="),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0],
                                                        sym("tc_c")
                                                    ]
                                                ],
                                                [
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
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

# Emit sticky peer worker selection helper for deep green spawners (kept under 150 LOC per def-).
# local
def xa_acr_rt_abi_spawn_pick():
    return [
        [
            sym("routine"),
            "rt_acr_spawn_pick_w",
            [
                [sym("cur_w"), sym("i64")],
                [sym("nw"), sym("i64")],
                [sym("warr"), sym("i64")],
                [sym("my_idx"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("moff"), sym("i64"), [sym("if"), [sym("!="), sym("cur_w"), 0], 152, 56]],
                    [sym("s"), sym("i64"), 0],
                    [sym("rp"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("cur_w"), 0],
                    [
                        sym("progn"),
                        [
                            sym("set!"),
                            sym("rp"),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48], 127568]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0]],
                                [sym("rem"), sym("i64"), [sym("and"), sym("st"), 15]],
                                [sym("sw"), sym("i64"), [sym("and"), [sym("shr"), sym("st"), 4], 255]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">"), sym("rem"), 0],
                                    [sym("<"), sym("sw"), sym("nw")],
                                    [sym("!="), sym("sw"), sym("my_idx")]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0, [sym("-"), sym("st"), 1]],
                                    [sym("ret"), sym("sw")]
                                ]
                            ],
                            [sym("set!"), sym("s"), [sym("shr"), sym("st"), 12]]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("s"),
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rr_seed"]], 0, 1]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("p2"), sym("b1"), [sym("=="), [sym("and"), sym("nw"), [sym("-"), sym("nw"), 1]], 0]],
                        [
                            sym("i1"),
                            sym("i64"),
                            [
                                sym("if"),
                                sym("p2"),
                                [sym("and"), sym("s"), [sym("-"), sym("nw"), 1]],
                                [sym("urem"), sym("s"), sym("nw")]
                            ]
                        ],
                        [sym("h"), sym("i64"), [sym("shr"), [sym("*"), sym("s"), 2654435761], 16]],
                        [sym("d"), sym("i64"), [sym("+"), 1, [sym("urem"), sym("h"), [sym("-"), sym("nw"), 1]]]],
                        [
                            sym("i2"),
                            sym("i64"),
                            [
                                sym("if"),
                                sym("p2"),
                                [sym("and"), [sym("+"), sym("i1"), sym("d")], [sym("-"), sym("nw"), 1]],
                                [sym("urem"), [sym("+"), sym("i1"), sym("d")], sym("nw")]
                            ]
                        ],
                        [
                            sym("l1"),
                            sym("i64"),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i1"), 192]]],
                                sym("moff")
                            ]
                        ],
                        [
                            sym("l2"),
                            sym("i64"),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i2"), 192]]],
                                sym("moff")
                            ]
                        ],
                        [sym("pick0"), sym("i64"), [sym("if"), [sym("<="), sym("l1"), sym("l2")], sym("i1"), sym("i2")]],
                        [
                            sym("pick"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("cur_w"), 0], [sym("=="), sym("pick0"), sym("my_idx")]],
                                [
                                    sym("if"),
                                    sym("p2"),
                                    [sym("and"), [sym("+"), sym("pick0"), 1], [sym("-"), sym("nw"), 1]],
                                    [sym("urem"), [sym("+"), sym("pick0"), 1], sym("nw")]
                                ],
                                sym("pick0")
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("rp"), 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("rp")],
                            0,
                            [
                                sym("or"),
                                [sym("shl"), [sym("+"), sym("s"), 1], 12],
                                [sym("or"), [sym("shl"), sym("pick"), 4], 15]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("pick")]
                ]
            ]
        ]
    ]

# Assemble the actor spawn builtin with unchanged allocation and cleanup scopes.
# local
def xa_acr_rt_abi_spawn():
    return [[sym("routine"), "rt_acr_spawn", [[sym("fn"), sym("val")], [sym("args"), sym("val")]], sym("->"), [sym("val")], [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("progn"), [sym("if"), [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0], [sym("tailcall"), "rt_w2p_sb_cap_err_val"]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_spawn_err"]], [sym("ret"), [None]]]], [sym("if"), [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7], 4], [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]], [sym("let"), [[sym("cur"), sym("i64"), [sym("val->i64"), sym("args")]]], [sym("while"), [sym("=="), [sym("and"), sym("cur"), 7], 1], [sym("set!"), sym("cur"), [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 16]]]], [sym("if"), [sym("!="), sym("cur"), 7], [sym("progn"), [sym("call-void"), "rt_err_expects", [sym("data"), "acr_d_spawn_list"], sym("cur")], [sym("ret"), [None]]]]], [sym("if"), [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0], 2], 0], [sym("progn"), [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]], [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("args")]]]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_inited"]], 0], 0], [sym("call-void"), "rt_acr_ensure_sched"]], [sym("let*"), [[sym("fn_keep"), sym("val"), sym("fn")], [sym("args_keep"), sym("val"), sym("args")], [sym("live0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0]], [sym("lid"), sym("i64"), [sym("if"), [sym(">"), sym("live0"), 256], [sym("call"), "rt_acr_alloc_lid"], [sym("call"), "rt_w2p_alloc_local_id"]]]], [sym("if"), [sym("or"), [sym("<="), sym("lid"), 0], [sym("u>="), sym("lid"), 4294967295]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_id_ovf"]], [sym("ret"), [None]]]], [sym("let*"), [[sym("nid"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]], [sym("raw_pid"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32], [sym("and"), sym("lid"), 4294967295]]], [sym("pid_p"), sym("i64"), [sym("call"), "rt_alloc", 16]]], [sym("if"), [sym("=="), sym("pid_p"), 0], [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pid_p")], 0, 4168], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pid_p")], 8, sym("raw_pid")], [sym("let"), [[sym("pid_val"), sym("val"), [sym("i64->val"), [sym("or"), sym("pid_p"), 5]]]], [sym("let-mv"), [[sym("stag"), sym("i64")], [sym("sw0"), sym("i64")], [sym("sw1"), sym("i64")]], [sym("call"), "rt_acr_sarg_try_inline", sym("args_keep")], [sym("let*"), [[sym("amsg"), sym("i64"), [sym("if"), [sym(">="), sym("stag"), 0], sym("stag"), [sym("call"), "rt_acr_wire_encode", sym("args_keep"), 256]]], [sym("cur_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]], [sym("max_l"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_live"]], 0]], [sym("prev_l"), sym("i64"), 0]], [sym("if"), [sym("and"), [sym("<="), sym("live0"), 256], [sym(">"), sym("max_l"), 384], [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0], 256]], [sym("progn"), [sym("set!"), sym("prev_l"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, 1]], [sym("if"), [sym(">="), sym("prev_l"), sym("max_l")], [sym("progn"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1], [sym("set!"), sym("prev_l"), [sym("call"), "rt_acr_live_take", sym("cur_w"), sym("max_l")]]]]], [sym("set!"), sym("prev_l"), [sym("call"), "rt_acr_live_take", sym("cur_w"), sym("max_l")]]], [sym("if"), [sym("<"), sym("prev_l"), 0], [sym("progn"), [sym("if"), [sym("u>"), sym("amsg"), 15], [sym("call-void"), "rt_acr_msg_free", sym("amsg")]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_max_live"]], [sym("ret"), [None]]]], [sym("let*"), [[sym("nw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]], [sym("warr"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]], [sym("widx"), sym("i64"), [sym("if"), [sym("!="), sym("cur_w"), 0], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 72], 0]]], [sym("let"), [[sym("cdep_s"), sym("i64"), 0]], [sym("if"), [sym("!="), sym("cur_w"), 0], [sym("let"), [[sym("cl_ds0"), sym("i64"), 0]], xa_acr_cl_owner_depth_form(sym("cur_w"), sym("cl_ds0")), [sym("set!"), sym("cdep_s"), [sym("+"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 152], sym("cl_ds0")]]]], [sym("if"), [sym("and"), [sym(">"), sym("nw"), 1], [sym("or"), [sym("=="), sym("cur_w"), 0], [sym(">="), sym("cdep_s"), 64]]], [sym("set!"), sym("widx"), [sym("call"), "rt_acr_spawn_pick_w", sym("cur_w"), sym("nw"), sym("warr"), sym("widx")]]]], [sym("let*"), [[sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]], [sym("stk_bytes"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0]], [sym("nur_bytes"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]], [sym("slab"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0]], [sym("stk"), sym("i64"), 0], [sym("tc"), sym("i64"), 0], [sym("ns0"), sym("i64"), 0], [sym("rb0"), sym("i64"), 0]], [sym("if"), [sym("and"), [sym("=="), sym("slab"), 0], [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0], 0]], [sym("let"), [[sym("pk"), sym("i64"), 0]], [sym("while"), [sym("<"), sym("pk"), sym("nw")], [sym("let"), [[sym("pw"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), [sym("urem"), [sym("+"), sym("widx"), sym("pk")], sym("nw")], 192]]]], [sym("if"), [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("pw")], 136], 0], [sym("let-mv"), [[sym("ptc"), sym("i64")], [sym("psb"), sym("i64")], [sym("pns"), sym("i64")], [sym("prb"), sym("i64")]], [sym("call"), "rt_acr_pool_pop", sym("pw"), sym("stk_bytes")], [sym("if"), [sym("!="), sym("ptc"), 0], [sym("progn"), [sym("set!"), sym("tc"), sym("ptc")], [sym("set!"), sym("stk"), sym("psb")], [sym("set!"), sym("ns0"), sym("pns")], [sym("set!"), sym("rb0"), sym("prb")], [sym("break")]]]]]], [sym("set!"), sym("pk"), [sym("+"), sym("pk"), 1]]]]], [sym("if"), [sym("and"), [sym("=="), sym("tc"), 0], [sym("or"), [sym("=="), sym("slab"), 0], [sym("<="), sym("prev_l"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0]]]], [sym("let-mv"), [[sym("astk"), sym("i64")], [sym("atc"), sym("i64")], [sym("ans"), sym("i64")], [sym("arb"), sym("i64")]], [sym("call"), "rt_acr_alloc_actor_region"], [sym("set!"), sym("stk"), sym("astk")], [sym("set!"), sym("tc"), sym("atc")], [sym("set!"), sym("ns0"), sym("ans")], [sym("set!"), sym("rb0"), sym("arb")], [sym("if"), [sym("=="), sym("stk"), 0], [sym("progn"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1], [sym("if"), [sym("u>"), sym("amsg"), 15], [sym("call-void"), "rt_acr_msg_free", sym("amsg")]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_spawn_err"]], [sym("ret"), [None]]]]]], [sym("if"), [sym("=="), sym("slab"), 0], [sym("progn"), [sym("set!"), sym("ns0"), [sym("+"), sym("tc"), 123008]], [sym("set!"), sym("rb0"), [sym("+"), sym("ns0"), sym("nur_bytes")]]], [sym("if"), [sym("!="), [sym("call"), "rt_acr_fn_needs_tc", sym("fn_keep")], 0], [sym("progn"), [sym("set!"), sym("tc"), [sym("call"), "rt_acr_tc_fresh"]], [sym("if"), [sym("=="), sym("tc"), 0], [sym("progn"), [sym("call-void"), "rt_acr_free_actor_region", sym("stk"), 0, sym("ns0"), sym("rb0"), sym("stk_bytes")], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1], [sym("if"), [sym("u>"), sym("amsg"), 15], [sym("call-void"), "rt_acr_msg_free", sym("amsg")]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_spawn_err"]], [sym("ret"), [None]]]]]]], xa_acr_rt_abi_spawn_publish()]]]]]]]]]

# Emit local and remote actor message delivery.
# local
def xa_acr_rt_abi_send():
    return [
        [
            sym("routine"),
            "rt_acr_send",
            [[sym("pid"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wp"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                            72
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("raw_pid"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 8]
                        ],
                        [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                        [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                        [sym("cur_tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [
                            sym("cur_act"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122888]], 0]
                        ],
                        [sym("mw"), sym("i64"), [sym("val->i64"), sym("msg")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("cur_act"), 0],
                            [sym("=="), sym("dst_node"), 0],
                            [sym("=="), [sym("and"), sym("mw"), 7], 0],
                            [sym("!="), sym("dst_local"), 1]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("cw0"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122896]], 0]
                                ],
                                [
                                    sym("ac0"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944]], 0]
                                ],
                                [
                                    sym("ac0_ok"),
                                    sym("b1"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("ac0"), 0],
                                        [
                                            sym("=="),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122952]], 0],
                                            sym("dst_local")
                                        ],
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ac0")], 88], 0]
                                    ]
                                ],
                                [
                                    sym("wc0"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("not"), sym("ac0_ok")], [sym("!="), sym("cw0"), 0]],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw0")], 104],
                                        0
                                    ]
                                ],
                                [
                                    sym("hit"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        sym("ac0_ok"),
                                        sym("ac0"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("wc0"), 0],
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw0")], 112], sym("dst_local")],
                                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wc0")], 88], 0]
                                            ],
                                            sym("wc0"),
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("hit"), 0],
                                [
                                    sym("let"),
                                    [[sym("d0"), sym("i64"), [sym("call"), "rt_acr_deliver_imm_fast", sym("hit"), sym("mw"), sym("cw0")]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("d0"), -2],
                                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("d0"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [sym("ret"), sym("msg")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("cur_act"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                                    0
                                ],
                                [sym("call-void"), "rt_w2p_enter_multicore"]
                            ],
                            [sym("call"), "rt_acr_current_actor"]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("dst_node"), 0],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                sym("dst_node"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                            ],
                            [
                                sym("impl"),
                                [
                                    sym("acr-no-node"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_no_peer"]],
                                    [sym("ret"), [None]]
                                ],
                                [
                                    sym("portable"),
                                    [sym("tailcall"), "rt_acr_node_send_remote", sym("raw_pid"), sym("dst_node"), sym("msg")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("pair_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                            [sym("imm"), sym("i64"), 1],
                            [sym("enc"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("mw"), 7], 0],
                            [sym("set!"), sym("enc"), sym("mw")],
                            [
                                sym("let"),
                                [[sym("true_w"), sym("i64"), [sym("val->i64"), [sym("true")]]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), [sym("and"), sym("mw"), 7], 3],
                                        [sym("=="), sym("mw"), 7],
                                        [sym("=="), sym("mw"), sym("true_w")]
                                    ],
                                    [sym("set!"), sym("enc"), [sym("if"), [sym("=="), sym("mw"), sym("true_w")], 6, sym("mw")]],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("imm"), 0],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("mw"), 7], 1],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("cw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("mw"), 1]], 8]],
                                                    [sym("dw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("mw"), 1]], 16]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [
                                                            sym("or"),
                                                            [sym("=="), [sym("and"), sym("cw"), 7], 0],
                                                            [sym("=="), [sym("and"), sym("cw"), 7], 3],
                                                            [sym("=="), sym("cw"), 7],
                                                            [sym("=="), sym("cw"), sym("true_w")]
                                                        ],
                                                        [
                                                            sym("or"),
                                                            [sym("=="), [sym("and"), sym("dw"), 7], 0],
                                                            [sym("=="), [sym("and"), sym("dw"), 7], 3],
                                                            [sym("=="), sym("dw"), 7],
                                                            [sym("=="), sym("dw"), sym("true_w")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("store"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), sym("pair_buf")],
                                                            0,
                                                            [sym("if"), [sym("=="), sym("cw"), sym("true_w")], 6, sym("cw")]
                                                        ],
                                                        [
                                                            sym("store"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), sym("pair_buf")],
                                                            8,
                                                            [sym("if"), [sym("=="), sym("dw"), sym("true_w")], 6, sym("dw")]
                                                        ],
                                                        [sym("set!"), sym("imm"), 2],
                                                        [sym("set!"), sym("enc"), sym("pair_buf")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("imm"), 0],
                                            [sym("set!"), sym("enc"), [sym("call"), "rt_acr_wire_encode", sym("msg"), 256]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("is_main"), sym("b1"), [sym("=="), sym("dst_local"), 1]]],
                            [
                                sym("if"),
                                [sym("and"), [sym("not"), sym("is_main")], [sym("!="), sym("cur_act"), 0]],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("ac0"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944]], 0]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("ac0"), 0],
                                            [
                                                sym("=="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122952]], 0],
                                                sym("dst_local")
                                            ],
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ac0")], 88], 0]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("d0"),
                                                    sym("i64"),
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("imm"), 1],
                                                        [
                                                            sym("call"),
                                                            "rt_acr_deliver_imm_fast",
                                                            sym("ac0"),
                                                            sym("enc"),
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122896]], 0]
                                                        ],
                                                        [sym("call"), "rt_acr_deliver_msg", sym("ac0"), sym("enc"), sym("imm")]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("<="), sym("d0"), 0], [sym("=="), sym("imm"), 0]],
                                                [sym("call-void"), "rt_acr_msg_free", sym("enc")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("d0"), -2],
                                                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("<"), sym("d0"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                                                    [sym("ret"), [None]]
                                                ]
                                            ],
                                            [sym("ret"), sym("msg")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("cur_w"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("not"), sym("is_main")], [sym("!="), sym("cur_act"), 0]],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122896]], 0],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("wc"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("cur_w"), 0],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("wc_hit"),
                                        sym("b1"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("wc"), 0],
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 112], sym("dst_local")],
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wc")], 88], 0]
                                        ]
                                    ],
                                    [
                                        sym("stc"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("cur_w"), 0], [sym("not"), sym("wc_hit")]],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("sc"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("stc"), 0],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127536]], 0],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("sc_hit"),
                                        sym("b1"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("sc"), 0],
                                            [
                                                sym("=="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127544]], 0],
                                                sym("dst_local")
                                            ],
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sc")], 88], 0]
                                        ]
                                    ],
                                    [sym("cache_hit"), sym("b1"), [sym("or"), sym("wc_hit"), sym("sc_hit")]],
                                    [
                                        sym("act"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            sym("is_main"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0],
                                            [
                                                sym("if"),
                                                sym("wc_hit"),
                                                sym("wc"),
                                                [sym("if"), sym("sc_hit"), sym("sc"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]
                                            ]
                                        ]
                                    ],
                                    [sym("dres"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("act"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            sym("is_main"),
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym("=="), sym("imm"), 1], [sym("!="), sym("cur_act"), 0]],
                                                    [sym("set!"), sym("dres"), [sym("call"), "rt_acr_mlane_push", sym("act"), sym("enc")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("dres"), 0],
                                                    [sym("set!"), sym("dres"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("enc"), sym("imm")]]
                                                ]
                                            ],
                                            [sym("set!"), sym("dres"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("enc"), sym("imm")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("not"), sym("is_main")], [sym("not"), sym("cache_hit")]],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("!="), sym("cur_w"), 0],
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944]], 0], 0],
                                                    [
                                                        sym(">"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0]
                                                    ]
                                                ],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("lmp"),
                                                            sym("i64"),
                                                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48], 127584]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lmp")], 0], sym("dst_local")],
                                                        [sym("call-void"), "rt_acr_wsc_set", sym("cur_w"), sym("act"), sym("dst_local")],
                                                        [
                                                            sym("progn"),
                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("lmp")], 0, sym("dst_local")],
                                                            [sym("call-void"), "rt_acr_desc_release", sym("act")]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("cur_act"), 0],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("old_ac"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944]], 0]
                                                            ]
                                                        ],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944]], 0, sym("act")],
                                                        [
                                                            sym("store"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122952]],
                                                            0,
                                                            sym("dst_local")
                                                        ],
                                                        [sym("if"), [sym("!="), sym("old_ac"), 0], [sym("call-void"), "rt_acr_desc_release", sym("old_ac")]]
                                                    ],
                                                    [sym("call-void"), "rt_acr_desc_release", sym("act")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("<="), sym("dres"), 0], [sym("=="), sym("imm"), 0]],
                                    [sym("call-void"), "rt_acr_msg_free", sym("enc")]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("dres"), -2],
                                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("dres"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("ret"), sym("msg")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit packed-vector detachment and page-move accounting.
# local
def xa_acr_rt_abi_move_detach():
    return [
        [
            sym("routine"),
            "rt_acr_mv_detach",
            [[sym("msg"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("mw"), sym("i64"), [sym("val->i64"), sym("msg")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("mw"), 7], 5], [sym("ret"), 0]],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("mw"), 5]],
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                        [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 255]],
                        [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("and"), [sym("!="), sym("sub"), 136], [sym("!="), sym("sub"), 56]],
                            [sym("u<"), sym("totb"), 65536],
                            [sym("u>"), sym("totb"), 268435472],
                            [
                                sym("!="),
                                sym("totb"),
                                [sym("+"), 16, [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8], 3]]
                            ]
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                            [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("not"),
                                [
                                    sym("or"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("ns"), 0],
                                        [sym("u>="), sym("obj"), sym("ns")],
                                        [sym("u<="), [sym("+"), sym("obj"), sym("totb")], sym("ne")]
                                    ],
                                    [
                                        sym("and"),
                                        [sym("!="), sym("os"), 0],
                                        [sym("u>="), sym("obj"), sym("os")],
                                        [sym("u<="), [sym("+"), sym("obj"), sym("totb")], sym("ob")]
                                    ]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("a"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("arch-id")], 1],
                                    [sym("and"), [sym("+"), sym("obj"), 16399], -16384],
                                    [sym("and"), [sym("+"), sym("obj"), 4111], -4096]
                                ]
                            ],
                            [
                                sym("b"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("arch-id")], 1],
                                    [sym("and"), [sym("+"), sym("obj"), sym("totb")], -16384],
                                    [sym("and"), [sym("+"), sym("obj"), sym("totb")], -4096]
                                ]
                            ],
                            [sym("len"), sym("i64"), [sym("-"), sym("b"), sym("a")]],
                            [sym("h"), sym("i64"), [sym("-"), sym("a"), sym("obj")]],
                            [sym("tl"), sym("i64"), [sym("-"), [sym("+"), sym("obj"), sym("totb")], sym("b")]],
                            [
                                sym("tok"),
                                sym("i64"),
                                [sym("call"), "rt_w2p_msg_alloc", [sym("+"), 40, [sym("+"), sym("h"), sym("tl")]]]
                            ],
                            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                            [
                                sym("pinned"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("os"), 0],
                                        [sym("u>="), sym("obj"), sym("os")],
                                        [sym("u<="), [sym("+"), sym("obj"), sym("totb")], [sym("tc-load"), sym("old-bump")]],
                                        [sym("=="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1], 0]
                                    ],
                                    0,
                                    1
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("tok"), 0], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [[sym("pg"), sym("i64"), -1]],
                            [
                                sym("impl"),
                                [
                                    sym("x86-64"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_acr_pagesz"], 4096],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("call"), "rt_acr_mv_pin_ok", sym("pinned")], 0],
                                            [sym("set!"), sym("pg"), [sym("call"), "rt_acr_sys_mremap", sym("a"), sym("len"), sym("len"), 5, 0]]
                                        ]
                                    ]
                                ],
                                [sym("portable"), [sym("set!"), sym("pg"), -1]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<="), sym("pg"), 0],
                                    [sym("u>"), sym("pg"), -4096],
                                    [sym("!="), [sym("and"), sym("pg"), 4095], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("pg"), [sym("sys"), sym("mmap"), 0, sym("len"), 3, 34, -1, 0]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("pg"), 0], [sym("u>"), sym("pg"), -4096]],
                                        [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("tok")], [sym("ret"), 0]]
                                    ],
                                    [sym("memcpy"), [sym("i64->ptr"), sym("pg")], [sym("i64->ptr"), sym("a")], sym("len")],
                                    [sym("call-void"), "rt_acr_madvise_inward", sym("a"), sym("b")]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("os"), 0],
                                        [sym("u>="), sym("obj"), sym("os")],
                                        [sym("u<="), [sym("+"), sym("obj"), sym("totb")], [sym("tc-load"), sym("old-bump")]]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 184]], 0, 1]
                                ]
                            ],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("tok"), 64]],
                                [sym("i64->ptr"), sym("obj")],
                                sym("h")
                            ],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tok"), 64], sym("h")]],
                                [sym("i64->ptr"), sym("b")],
                                sym("tl")
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0, [sym("or"), 4096, sym("sub")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8, 0],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("obj")],
                                16,
                                [sym("or"), [sym("shl"), [sym("-"), sym("totb"), 16], 8], 16]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 16, [sym("shl"), 1, 57]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 24, sym("pg")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 32, sym("len")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 40, sym("h")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 48, sym("tl")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 56, sym("totb")],
                            [sym("ret"), sym("tok")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_mv_drop",
            [[sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24]]],
                [
                    sym("if"),
                    [sym("!="), sym("pg"), 0],
                    [
                        sym("sys-void"),
                        sym("munmap"),
                        sym("pg"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32]
                    ]
                ]
            ],
            [sym("tailcall"), "rt_w2p_msg_free", sym("m")]
        ],
        [
            sym("routine"),
            "rt_acr_mv_pin_ok",
            [[sym("pinned"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("pinned"), 0], [sym("ret"), 1]],
            [
                sym("if"),
                [
                    sym("<="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mv_pin_budget"]], 0],
                    0
                ],
                [sym("ret"), 0]
            ],
            [
                sym("ret"),
                [
                    sym("if"),
                    [
                        sym(">"),
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mv_pin_budget"]], 0, -1],
                        0
                    ],
                    1,
                    0
                ]
            ]
        ]
    ]

# Emit the old-generation allocation path for adopting packed vectors.
# local
def xa_acr_rt_abi_move_old_space():
    return [
        [
            sym("routine"),
            "rt_acr_mv_old_bump",
            [[sym("sz0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("u>"), sym("sz0"), 536870912], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [
                        sym("sz"),
                        sym("i64"),
                        [sym("if"), [sym("<="), sym("sz0"), 0], 8, [sym("and"), [sym("+"), sym("sz0"), 7], -8]]
                    ],
                    [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("mcap"), 0], [sym("u>"), sym("sz"), sym("mcap")]],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("os"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
                            [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("alt_s"), 1], 0],
                            [sym("call-void"), "rt_w1s_ring_leave", 0, 0],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("alt_s"), 0], [sym("u>"), sym("alt_e"), sym("alt_s")]],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]],
                                    [sym("tc-store"), sym("old-alt-start"), 0],
                                    [sym("tc-store"), sym("old-alt-end"), 0]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("isz"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1s_old_init_sz", sym("sz"), [sym("tc-load"), sym("nursery-size")]]
                                ]
                            ],
                            [sym("if"), [sym("=="), [sym("call"), "rt_w1s_old_try_init", sym("isz")], 0], [sym("ret"), 0]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
                        [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), [sym("+"), sym("ob"), sym("sz")], sym("oe")],
                        [
                            sym("let*"),
                            [
                                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                [sym("os1"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                                [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                                [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                                [
                                    sym("used_n"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>="), sym("cur_hp"), sym("ns")]],
                                        [sym("-"), sym("cur_hp"), sym("ns")],
                                        0
                                    ]
                                ],
                                [
                                    sym("old_used"),
                                    sym("i64"),
                                    [sym("if"), [sym("u>="), sym("ob"), sym("os1")], [sym("-"), sym("ob"), sym("os1")], 0]
                                ],
                                [
                                    sym("need0"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), [sym("+"), sym("old_used"), sym("used_n")], sym("sz")], 4096]
                                ],
                                [sym("min_sz"), sym("i64"), [sym("and"), [sym("+"), sym("need0"), 4095], -4096]]
                            ],
                            [sym("if"), [sym("u>"), sym("min_sz"), 4294967296], [sym("ret"), 0]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1], 0],
                                    [sym("u>"), sym("min_sz"), 1073741824]
                                ],
                                [
                                    sym("let"),
                                    [[sym("pm"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("min_sz"), 3, 34, -1, 0]]],
                                    [sym("if"), [sym("or"), [sym("<="), sym("pm"), 0], [sym("u>"), sym("pm"), -4096]], [sym("ret"), 0]],
                                    [sym("sys-void"), sym("munmap"), sym("pm"), sym("min_sz")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                                [
                                    sym("let"),
                                    [
                                        [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                                        [
                                            sym("sbhp"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>"), sym("cur_hp"), sym("sbhp")],
                                        [
                                            sym("let"),
                                            [
                                                [sym("used"), sym("i64"), [sym("-"), sym("cur_hp"), sym("sbhp")]],
                                                [
                                                    sym("mlft"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u>"), sym("used"), sym("mlft")],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0, 0],
                                                    [sym("ret"), 0]
                                                ]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("tc"), 336]],
                                                0,
                                                [sym("-"), sym("mlft"), sym("used")]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0, sym("cur_hp")]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("orig_hl"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368]], 0]
                                            ]
                                        ],
                                        [sym("if"), [sym("!="), sym("orig_hl"), 0], [sym("hl-set"), sym("orig_hl")]]
                                    ]
                                ]
                            ],
                            [sym("tc-store"), sym("is-major"), sym("sz")],
                            [sym("call-void"), "rt_gc_entry"],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                                [
                                    sym("let*"),
                                    [
                                        [sym("nhp"), sym("i64"), [sym("hp-get")]],
                                        [sym("nhl"), sym("i64"), [sym("hl-get")]],
                                        [
                                            sym("mlft2"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0]
                                        ],
                                        [
                                            sym("avail2"),
                                            sym("i64"),
                                            [sym("if"), [sym("u>="), sym("nhl"), sym("nhp")], [sym("-"), sym("nhl"), sym("nhp")], 0]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368]], 0, sym("nhl")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0, sym("nhp")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416]], 0, sym("nhp")],
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("mlft2"), sym("avail2")],
                                        [sym("hl-set"), [sym("+"), sym("nhp"), sym("mlft2")]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ob"), [sym("tc-load"), sym("old-bump")]],
                            [sym("set!"), sym("oe"), [sym("tc-load"), sym("old-end")]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("tc-load"), sym("old-start")], 0],
                                    [sym("u>"), [sym("+"), sym("ob"), sym("sz")], sym("oe")]
                                ],
                                [sym("ret"), 0]
                            ]
                        ]
                    ],
                    [sym("tc-store"), sym("old-bump"), [sym("+"), sym("ob"), sym("sz")]],
                    [
                        sym("tc-store"),
                        sym("gc-bytes-alloc"),
                        [sym("+"), [sym("tc-load"), sym("gc-bytes-alloc")], sym("sz")]
                    ],
                    [sym("ret"), sym("ob")]
                ]
            ]
        ]
    ]

# Emit packed-vector adoption and linear send.
# local
def xa_acr_rt_abi_move_adopt():
    return [
        [
            sym("routine"),
            "rt_acr_mv_adopt",
            [[sym("m"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24]],
                    [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 40]],
                    [sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 48]],
                    [sym("totb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 56]],
                    [
                        sym("al"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("u>="), sym("totb"), 4194304],
                            2097152,
                            [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]
                        ]
                    ],
                    [sym("sz"), sym("i64"), [sym("+"), sym("totb"), sym("al")]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("pg")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("len")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0, sym("m")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 8]
                ],
                [
                    sym("let"),
                    [[sym("p"), sym("i64"), [sym("call"), "rt_acr_mv_old_bump", sym("sz")]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0, 0],
                    [
                        sym("if"),
                        [sym("=="), sym("p"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_mv_drop", sym("m")],
                            [sym("call-void"), "rt_gc_oom"],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("q2"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    sym("p"),
                                    [sym("and"), [sym("-"), [sym("-"), sym("pg"), sym("h")], sym("p")], [sym("-"), sym("al"), 1]]
                                ]
                            ],
                            [sym("dst"), sym("i64"), [sym("+"), sym("q2"), sym("h")]],
                            [sym("gap"), sym("i64"), [sym("-"), sym("q2"), sym("p")]],
                            [
                                sym("tail"),
                                sym("i64"),
                                [sym("-"), [sym("+"), sym("p"), sym("sz")], [sym("+"), sym("q2"), sym("totb")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("gap"), 0],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("p")],
                                0,
                                [sym("or"), [sym("shl"), sym("gap"), 8], 16]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("tail"), 0],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("q2"), sym("totb")]],
                                0,
                                [sym("or"), [sym("shl"), sym("tail"), 8], 16]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("psz"), sym("i64"), [sym("call"), "rt_acr_pagesz"]],
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("psz"), 0],
                                            [sym("!="), [sym("and"), [sym("or"), sym("dst"), sym("len")], [sym("-"), sym("psz"), 1]], 0]
                                        ],
                                        -22,
                                        [
                                            sym("if"),
                                            [
                                                sym("=="),
                                                [sym("call"), "rt_acr_mv_pin_ok", [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1]],
                                                0
                                            ],
                                            -22,
                                            [sym("call"), "rt_acr_sys_mremap", sym("pg"), sym("len"), sym("len"), 3, sym("dst")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("rc"), sym("dst")],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 184]], 0, 1],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24, 0]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("rc"), -22],
                                            [sym("!="), sym("rc"), -1],
                                            [sym("!="), sym("rc"), -38],
                                            [sym("!="), sym("rc"), -13]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("rr"), sym("i64"), [sym("sys"), sym("mmap"), sym("dst"), sym("len"), 3, 1048610, -1, 0]]],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 184]], 0, 1],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("rr"), sym("dst")],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym(">"), sym("rr"), 0], [sym("u<="), sym("rr"), -4096]],
                                                        [sym("sys-void"), sym("munmap"), sym("rr"), sym("len")]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1], 0],
                                                        [
                                                            sym("call-void"),
                                                            "rt_w1s_ring_leave",
                                                            [sym("tc-load"), sym("old-start")],
                                                            [sym("tc-load"), sym("old-end")]
                                                        ]
                                                    ],
                                                    [sym("call-void"), "rt_acr_mv_drop", sym("m")],
                                                    [
                                                        sym("if"),
                                                        [sym("or"), [sym("=="), sym("rc"), -12], [sym("=="), sym("rr"), -12]],
                                                        [sym("call-void"), "rt_gc_oom"],
                                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mv_remap"]]
                                                    ],
                                                    [sym("ret"), [None]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("pg")], sym("len")]
                                ]
                            ]
                        ],
                        [sym("memcpy"), [sym("i64->ptr"), sym("q2")], [sym("i64->ptr"), [sym("+"), sym("m"), 64]], sym("h")],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("dst"), sym("len")]],
                            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 64], sym("h")]],
                            sym("tl")
                        ],
                        [sym("call-void"), "rt_acr_mv_drop", sym("m")],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("q2"), 5]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_send_move",
            [[sym("pid"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [
                sym("let"),
                [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wp"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                            72
                        ]
                    ],
                    [sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("raw_pid"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 8]
                        ],
                        [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                        [
                            sym("my_node"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("dst_node"), sym("my_node")], [sym("!="), sym("dst_node"), 0]],
                        [sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                            0
                        ],
                        [sym("call-void"), "rt_w2p_enter_multicore"]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 122888], 0],
                        [sym("call"), "rt_acr_current_actor"]
                    ],
                    [
                        sym("let"),
                        [[sym("tok"), sym("i64"), [sym("call"), "rt_acr_mv_detach", sym("msg")]]],
                        [sym("if"), [sym("=="), sym("tok"), 0], [sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]],
                        [
                            sym("let*"),
                            [
                                [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                                [sym("is_main"), sym("b1"), [sym("=="), sym("dst_local"), 1]],
                                [
                                    sym("act"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        sym("is_main"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0],
                                        [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]
                                    ]
                                ],
                                [sym("dres"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("act"), 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("dres"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("tok"), 0]],
                                    [sym("if"), [sym("not"), sym("is_main")], [sym("call-void"), "rt_acr_desc_release", sym("act")]]
                                ]
                            ],
                            [sym("if"), [sym("<="), sym("dres"), 0], [sym("call-void"), "rt_acr_mv_drop", sym("tok")]],
                            [
                                sym("if"),
                                [sym("=="), sym("dres"), -2],
                                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("dres"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("ret"), sym("msg")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit packed-vector receive wrappers and the plain receive fast path.
# local
def xa_acr_rt_abi_recv():
    return [[sym("routine"), "rt_acr_recv_vec_kind", [[sym("ms"), sym("val")], [sym("sub"), sym("i64")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 32], [sym("let"), [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]], [sym("v"), sym("val"), [None]]], [sym("if"), [sym("!="), [sym("and"), sym("wm"), 7], 0], [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]], [sym("if"), [sym("<"), sym("wm"), 0], [sym("set!"), sym("v"), [sym("call"), "rt_acr_recv"]], [sym("let"), [[sym("r"), sym("val"), [sym("call"), "rt_acr_recv_timeout", sym("ms")]]], [sym("if"), [sym("=="), [sym("val->i64"), sym("r")], 7], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mv_timeout"]], [sym("ret"), [None]]]], [sym("set!"), sym("v"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("r")], 1]], 16]]]], [sym("let"), [[sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("vw"), 7], 5], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]], 0], 255], sym("sub")]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mv_kind"]], [sym("ret"), [None]]]], [sym("ret"), sym("v")]]]], [sym("routine"), "rt_acr_recv_i64_vec", [[sym("ms"), sym("val")]], sym("->"), [sym("val")], [sym("tailcall"), "rt_acr_recv_vec_kind", sym("ms"), 136]], [sym("routine"), "rt_acr_recv_f64_vec", [[sym("ms"), sym("val")]], sym("->"), [sym("val")], [sym("tailcall"), "rt_acr_recv_vec_kind", sym("ms"), 56]], [sym("routine"), "rt_acr_recv_slow", None, sym("->"), [sym("val")], [sym("let-mv"), [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]], [sym("call"), "rt_acr_recv_mbox_impl", -1], [sym("ret"), sym("mv")]]], [sym("routine"), "rt_acr_recv_pbatch", None, sym("->"), [sym("val")], [sym("let"), [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]]], xa_acr_links_recv_pbatch_form(None), [sym("tailcall"), "rt_acr_recv_slow"]]], [sym("routine"), "rt_acr_recv", None, sym("->"), [sym("val")], [sym("if"), [sym("and"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]], [sym("tailcall"), "rt_w2p_sb_cap_err_val"]], [sym("let"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]], [sym("impl"), [sym("acr-no-recv-stash"), [sym("progn")]], [sym("portable"), [sym("let"), [[sym("chk_st"), sym("i64"), 0]], [sym("impl"), [sym("acr-open-stash"), [sym("set!"), sym("chk_st"), 1]], [sym("portable"), [sym("set!"), sym("chk_st"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122968]], 0]]]], [sym("if"), [sym("!="), sym("chk_st"), 0], [sym("let"), [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]], [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7], 1], [sym("let"), [[sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 8]], [sym("tl"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 16]]], [sym("if"), [sym("!="), [sym("and"), [sym("val->i64"), sym("hd")], 7], 1], [sym("tailcall"), "rt_w2p_err_type_val"]], [sym("tc-store"), sym("root-stash"), sym("tl")], [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hd")], 1]], 8]]]]]]]]], [sym("let"), [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0]]], [sym("if"), [sym("and"), [sym("!="), sym("act"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2]], [sym("progn"), [sym("let"), [[sym("hw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122960]], 0]]], [sym("if"), [sym("!="), sym("hw"), 0], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("hw"), 3]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122960]], 0, 0], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 0], [sym("ret"), [sym("i64->val"), sym("word")]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")]]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6], [sym("true")], [sym("i64->val"), sym("word")]]]]]], [sym("if"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 232], 0], [sym("tailcall"), "rt_acr_recv_pbatch"]], [sym("if"), [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("mlk")]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("tailcall"), "rt_acr_recv_slow"]]], [sym("let"), [[sym("iw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 200]]], [sym("if"), [sym("!="), sym("iw"), 0], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("iw"), 3]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 200, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168], 1]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 0], [sym("ret"), [sym("i64->val"), sym("word")]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")]]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6], [sym("true")], [sym("i64->val"), sym("word")]]]]]], [sym("if"), [sym("and"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_glane_any"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 152], 0]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("tailcall"), "rt_acr_recv_slow"]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 72], 0], [sym("let"), [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122896]], 0]]], [sym("if"), [sym("and"), [sym("!="), sym("w"), 0], [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120], 64], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0]], [sym("let"), [[sym("next"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0]]], [sym("if"), [sym("!="), sym("next"), 0], [sym("let"), [[sym("nsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24]], [sym("ntc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32]]], [sym("if"), [sym("and"), [sym("!="), sym("nsp"), 0], [sym("!="), sym("ntc"), 0]], [sym("let"), [[sym("streak"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 4], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122896]], 0, sym("w")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16, 1], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122912]], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122928]], 0, 0], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("next")], 192], 2], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122880]], 0, 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88, sym("next")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 96, sym("act")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120, [sym("+"), sym("streak"), 1]], [sym("call-void"), "rt_acr_ctx_switch", [sym("+"), sym("act"), 24], sym("nsp"), sym("ntc")], [sym("let*"), [[sym("tc2"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("w2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc2"), 122896]], 0]]], [sym("if"), [sym("!="), sym("w2"), 0], [sym("let"), [[sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96]]], [sym("if"), [sym("!="), sym("prev"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 64, 0]]]]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2], [sym("let"), [[sym("hw2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc2"), 122960]], 0]]], [sym("if"), [sym("!="), sym("hw2"), 0], [sym("let"), [[sym("word2"), sym("i64"), [sym("xor"), sym("hw2"), 3]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc2"), 122960]], 0, 0], [sym("if"), [sym("=="), [sym("and"), sym("word2"), 7], 0], [sym("ret"), [sym("i64->val"), sym("word2")]]], [sym("if"), [sym("=="), [sym("and"), sym("word2"), 7], 2], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word2")]]], [sym("ret"), [sym("if"), [sym("=="), sym("word2"), 6], [sym("true")], [sym("i64->val"), sym("word2")]]]]]]]], [sym("tailcall"), "rt_acr_recv_slow"]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, sym("next")]]]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0]]]]]], [sym("tailcall"), "rt_acr_recv_slow"]]]]

# Emit timed receive and raw mailbox receive entrypoints.
# local
def xa_acr_rt_abi_recv_timeout():
    return [
        [
            sym("routine"),
            "rt_acr_recv_timeout",
            [[sym("ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("impl"),
                    [sym("acr-no-recv-stash"), [sym("progn")]],
                    [
                        sym("portable"),
                        [
                            sym("let"),
                            [[sym("chk_st"), sym("i64"), 0]],
                            [
                                sym("impl"),
                                [sym("acr-open-stash"), [sym("set!"), sym("chk_st"), 1]],
                                [
                                    sym("portable"),
                                    [
                                        sym("set!"),
                                        sym("chk_st"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122968]], 0]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("chk_st"), 0],
                                [
                                    sym("let"),
                                    [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7], 1],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("env"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 8]
                                                ],
                                                [
                                                    sym("tl"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1]], 16]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), [sym("val->i64"), sym("env")], 7], 1],
                                                [sym("tailcall"), "rt_w2p_err_type_val"]
                                            ],
                                            [sym("tc-store"), sym("root-stash"), sym("tl")],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("hd"),
                                                        sym("val"),
                                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env")], 1]], 8]
                                                    ],
                                                    [sym("ok_s"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_ok"]]]
                                                ],
                                                [sym("ret"), [sym("call"), "rt_b_cons", sym("ok_s"), sym("hd")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3]],
                        [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 4611686018427], 4611686018427, sym("m")]],
                        [sym("dl"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("m"), 0],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0],
                                0
                            ],
                            [sym("set!"), sym("dl"), [sym("-"), -2, [sym("*"), sym("mc"), 1000000]]],
                            [
                                sym("let-mv"),
                                [[sym("mv0"), sym("val")], [sym("ok0"), sym("i64")]],
                                [sym("call"), "rt_acr_recv_mbox_impl", 0],
                                [sym("if"), [sym("!="), sym("ok0"), 0], [sym("tailcall"), "rt_acr_ok_cons", sym("mv0")]],
                                [
                                    sym("let"),
                                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("now"), 0],
                                        [
                                            sym("set!"),
                                            sym("dl"),
                                            [sym("call"), "rt_acr_dl_after", sym("now"), [sym("*"), sym("mc"), 1000000]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                        [sym("call"), "rt_acr_recv_mbox_impl", sym("dl")],
                        [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [None]]],
                        [sym("tailcall"), "rt_acr_ok_cons", sym("mv")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_ok_cons",
            [[sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("msg_keep"), sym("val"), sym("msg")],
                    [
                        sym("ok_w"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sym_ok"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ok_w"), 0],
                    [
                        sym("progn"),
                        [
                            sym("set!"),
                            sym("ok_w"),
                            [sym("val->i64"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_ok"]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("ok_w"), 7], 3],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sym_ok"]], 0, sym("ok_w")]
                        ]
                    ]
                ],
                [sym("ret"), [sym("call"), "rt_b_cons", [sym("i64->val"), sym("ok_w")], sym("msg_keep")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_recv_deadline",
            [[sym("ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]
                ],
                [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            [
                sym("let"),
                [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
                [sym("if"), [sym("=="), sym("wm"), 7], [sym("ret"), [sym("i64->val"), -8]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3]]],
                    [sym("if"), [sym("<="), sym("m"), 0], [sym("ret"), [sym("i64->val"), 0]]],
                    [
                        sym("let"),
                        [
                            [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 1000000000], 1000000000, sym("m")]],
                            [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]
                        ],
                        [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), [sym("i64->val"), 0]]],
                        [
                            sym("let*"),
                            [
                                [sym("dl"), sym("i64"), [sym("+"), sym("now"), [sym("*"), sym("mc"), 1000000]]],
                                [sym("mx"), sym("i64"), 1152921504606846975]
                            ],
                            [
                                sym("ret"),
                                [
                                    sym("fix-word"),
                                    [sym("shl"), [sym("if"), [sym("u>"), sym("dl"), sym("mx")], sym("mx"), sym("dl")], 3]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_recv_mbox_raw",
            [[sym("dl"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [
                sym("let"),
                [[sym("wd"), sym("i64"), [sym("val->i64"), sym("dl")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wd"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                    [
                        sym("call"),
                        "rt_acr_recv_mbox_impl",
                        [sym("if"), [sym("<"), sym("wd"), 0], -1, [sym("sar"), sym("wd"), 3]]
                    ],
                    [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [None]]],
                    [sym("tailcall"), "rt_acr_ok_cons", sym("mv")]
                ]
            ]
        ]
    ]

# Emit local and remote actor monitoring.
# local
def xa_acr_rt_abi_monitor():
    return [
        [
            sym("routine"),
            "rt_acr_monitor",
            [[sym("pid"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [
                sym("let"),
                [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wp"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                            72
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                        0
                    ],
                    [sym("call-void"), "rt_w2p_enter_multicore"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [
                            sym("self_act0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122888]], 0]
                        ],
                        [
                            sym("self_act"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("self_act0"), 0],
                                sym("self_act0"),
                                [sym("call"), "rt_acr_current_actor"]
                            ]
                        ],
                        [
                            sym("raw_pid"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pid")], 5]], 8]
                        ],
                        [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                        [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                        [
                            sym("my_node"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("=="), sym("dst_node"), 0]],
                        [
                            sym("progn"),
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("cur_w"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122896]], 0]
                                    ],
                                    [
                                        sym("cached"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("cur_w"), 0],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("cache_hit"),
                                        sym("b1"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("cached"), 0],
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 112], sym("dst_local")],
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cached")], 88], 0]
                                        ]
                                    ],
                                    [
                                        sym("target"),
                                        sym("i64"),
                                        [sym("if"), sym("cache_hit"), sym("cached"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("target"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("mlk"), sym("i64"), [sym("+"), sym("target"), 64]],
                                            [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 0]],
                                            [sym("spill"), sym("i64"), 0]
                                        ],
                                        [sym("call-void"), "rt_spin_lock", sym("mlk")],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88], 0],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 240], 0],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 240, sym("wid")],
                                                    [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                                    [
                                                        sym("if"),
                                                        [sym("not"), sym("cache_hit")],
                                                        [sym("call-void"), "rt_acr_desc_release", sym("target")]
                                                    ],
                                                    [sym("ret"), [sym("true")]]
                                                ],
                                                [sym("set!"), sym("spill"), 1]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("spill"), 0],
                                            [
                                                sym("let"),
                                                [[sym("mn"), sym("i64"), [sym("call"), "rt_w2p_mon_alloc"]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("mn"), 0],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym("not"), sym("cache_hit")],
                                                            [sym("call-void"), "rt_acr_desc_release", sym("target")]
                                                        ],
                                                        [sym("call-void"), "rt_gc_oom"],
                                                        [sym("ret"), [None]]
                                                    ]
                                                ],
                                                [sym("call-void"), "rt_spin_lock", sym("mlk")],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88], 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mn")], 0, sym("wid")],
                                                        [
                                                            sym("store"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), sym("mn")],
                                                            8,
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 96]
                                                        ],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 96, sym("mn")],
                                                        [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                                        [
                                                            sym("if"),
                                                            [sym("not"), sym("cache_hit")],
                                                            [sym("call-void"), "rt_acr_desc_release", sym("target")]
                                                        ],
                                                        [sym("ret"), [sym("true")]]
                                                    ]
                                                ],
                                                [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                                [sym("call-void"), "rt_w2p_mon_free", sym("mn")]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("not"), sym("cache_hit")],
                                            [sym("call-void"), "rt_acr_desc_release", sym("target")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("pid_keep"), sym("val"), sym("pid")],
                                    [sym("np"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_noproc"]]],
                                    [sym("dn"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_down"]]],
                                    [sym("tail1"), sym("val"), [sym("call"), "rt_b_cons", sym("np"), [None]]],
                                    [sym("tail2"), sym("val"), [sym("call"), "rt_b_cons", sym("pid_keep"), sym("tail1")]],
                                    [sym("msg_val"), sym("val"), [sym("call"), "rt_b_cons", sym("dn"), sym("tail2")]],
                                    [sym("enc"), sym("i64"), [sym("call"), "rt_acr_wire_encode", sym("msg_val"), 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("call"), "rt_acr_deliver_msg", sym("self_act"), sym("enc"), 0], 0],
                                    [sym("call-void"), "rt_acr_msg_free", sym("enc")]
                                ],
                                [sym("ret"), [sym("true")]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("ref"),
                                sym("i64"),
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rmon_next_ref"]], 0, 1]
                            ]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("acr-no-node"),
                                [sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("my_lid"),
                                            sym("i64"),
                                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 0], 4294967295]
                                        ],
                                        [sym("peer"), sym("i64"), [sym("call"), "rt_w2p_peer_lookup", sym("dst_node")]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("peer"), 0],
                                            [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8], 0]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("ref"), 3]]]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_reactor_ensure"],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("rc"),
                                                sym("i64"),
                                                [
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
                                        [
                                            sym("if"),
                                            [sym("<"), sym("rc"), 0],
                                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("rc"), 0],
                                            [sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("ref"), 3]]]
                    ]
                ]
            ]
        ]
    ]

# Return Alien-S v2 routines implementing the 7 ACR actor ABI entries and mailbox recv engine.
# local
def xa_acr_rt_abi_routines():
    return [*xa_acr_rt_abi_park_gc_move(), *xa_acr_rt_abi_park_evac(), *xa_acr_rt_abi_park_restore(), *xa_acr_rt_abi_park_timers(), *xa_acr_rt_abi_recv_decode_wire(), *xa_acr_rt_abi_mailbox_recv(), *xa_acr_rt_abi_self(), *xa_acr_rt_abi_make_ref(), *xa_acr_rt_abi_spawn_helpers(), *xa_acr_rt_abi_spawn_pick(), *xa_acr_rt_abi_spawn(), *xa_acr_rt_abi_send(), *xa_acr_rt_abi_move_detach(), *xa_acr_rt_abi_move_old_space(), *xa_acr_rt_abi_move_adopt(), *xa_acr_rt_abi_recv(), *xa_acr_rt_abi_recv_timeout(), *xa_acr_rt_abi_monitor()]

# Wrap the exit-signal cancellation site, which can only have work once the reactor is reachable.
# Each pending cell is a singleton visit task or nil to join two rebuilt children.
# local
def xa_acr_rt_gate_cancel(pending, done, hits):
    if (pending is None):
        if al_num_eq(hits, 1):
            return head(done)
        else:
            raise RuntimeError("ACR force-exit reactor hook changed")
    else:
        task = head(pending)
        rest = tail(pending)
        x = head(task)
        if (task is None):
            return xa_acr_rt_gate_cancel(rest, cons(cons(head(tail(done)), head(done)), tail(tail(done))), hits)
        elif al_equal(x, [
            sym("if"),
            [sym("!="), sym("marked"), 0],
            [sym("call-void"), "rt_acr_reactor_cancel_actor", sym("target")]
        ]):
            return xa_acr_rt_gate_cancel(rest, cons([sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), x]], done), al_wrap((hits + 1)))
        elif pairp(x):
            return xa_acr_rt_gate_cancel(cons([head(x)], cons([tail(x)], cons(None, rest))), done, hits)
        else:
            return xa_acr_rt_gate_cancel(rest, cons(x, done), hits)

# Preserve the demonitor header and capability check; without a transport no remote registration can exist.
# local
def xa_acr_rt_gate_demonitor(xs, n, head_2):
    if al_num_eq(n, 0):
        return xa_rev_prepend(
            head_2,
            [[sym("impl"), [sym("acr-no-node"), [sym("ret"), [sym("true")]]], cons(sym("portable"), xs)]]
        )
    else:
        return xa_acr_rt_gate_demonitor(tail(xs), al_wrap((n - 1)), cons(head(xs), head_2))

# Attach compile-time gates to the two passive observers supplied by the supervision runtime.
# local
def xa_acr_rt_gate_links(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        nm = xa_air_rt_routine_name(f)
        return xa_acr_rt_gate_links(tail(fs), cons(
            (xa_acr_rt_gate_cancel([[f]], None, 0) if al_equal(nm, "rt_acr_otp_force_exit") else ((
                xa_acr_rt_gate_demonitor(f, 6, None)
                if al_equal(nth(5, f), [sym("call-void"), "rt_w1s_chk_cap", 32])
                else raise_err("ACR demonitor capability guard changed")
            ) if al_equal(nm, "rt_acr_demonitor") else f)),
            acc
        ))

# Return the complete list of trusted Alien-S v2 (data ...) and (routine ...) forms for the ACR runtime.
def xa_acr_rt_forms():
    return xa_acr_rt_concat([
        xa_acr_rt_data_forms(),
        xa_acr_links_data_forms(),
        xa_acr_rt_core_routines(),
        xa_acr_rt_sched_routines(),
        xa_acr_rt_abi_routines(),
        xa_acr_rt_nursery_routines(),
        xa_acr_rt_gate_links(xa_acr_links_routines(), None),
        [xa_air_rt_w1s_rt_gc_run_form_for(True)]
    ])

# Return signature allowlist entries for fresh-TC, capture-pool, old-gen slab pool, and Linux vDSO helpers.
# local
def xa_acr_rt_expected_sigs_w9b():
    return [
        ["rt_acr_tc_bump", ["i64"], ["i64"]],
        ["rt_acr_tc_get_ex", None, ["i64", "i64"]],
        ["rt_acr_tc_alloc_ex", None, ["i64", "i64"]],
        ["rt_acr_cap_pgz", None, ["i64"]],
        ["rt_acr_cap_alloc", None, ["i64"]],
        ["rt_acr_cap_release", ["i64", "i64"], None],
        ["rt_acr_cap_reclaim_idle", ["i64", "i64", "i64"], None],
        [
            "rt_acr_cap_copy_one_small",
            ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
            ["i64"]
        ],
        ["rt_acr_copy_capture", ["val", "i64"], ["val", "i64", "i64", "i64"]],
        ["rt_acr_old_bucket", ["i64"], ["i64"]],
        ["rt_acr_old_soft_end", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_old_pool_reserve", ["i64", "i64"], ["i64"]],
        ["rt_acr_old_pool_cap", None, ["i64"]],
        ["rt_acr_old_alloc", ["i64"], ["i64"]],
        ["rt_acr_old_dn_zero", ["i64", "i64"], ["i64"]],
        ["rt_acr_old_zero", ["i64", "i64", "i64"], None],
        ["rt_acr_old_free", ["i64", "i64", "i64"], None],
        ["rt_acr_old_keep_floor", None, ["i64"]],
        ["rt_acr_old_pool_trim_idle", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_old_bkt_idle", ["i64", "i64"], ["i64"]],
        ["rt_acr_old_warm_cap", None, ["i64"]],
        ["rt_acr_old_trim_due", None, ["i64"]],
        ["rt_acr_old_pool_drain", None, None],
        ["rt_acr_gc_run", None, None],
        ["rt_acr_nursery_grow", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_nursery_auto_want", ["i64", "i64"], ["i64"]],
        ["rt_acr_nursery_auto", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_nursery_unspill", ["i64", "i64"], None],
        ["rt_acr_auxv_ehdr", None, ["i64"]],
        ["rt_acr_vdso_cstr_eq", ["i64", "i64"], ["i64"]],
        ["rt_acr_vdso_gnu_nsyms", ["i64"], ["i64"]],
        ["rt_acr_vdso_lookup", ["i64", "i64"], ["i64"]],
        ["rt_acr_vdso_init", None, None],
        ["rt_acr_now_ns", None, ["i64"]],
        ["rt_acr_sys_time_ns", None, ["val"]],
        ["rt_acr_wall_sec", None, ["i64"]],
        ["rt_acr_sys_wall_seconds", None, ["val"]]
    ]

# Return signature allowlist entries for the zero-GC stack-detached wake restore and its ALIEN_ACR_WAKE_STATS counters.
# local
def xa_acr_rt_expected_sigs_wake():
    return [
        ["rt_acr_rebase_range", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_count_range", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_rebase_pairs", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_park_heap_direct", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_wake_stats_probe", None, ["i64"]],
        ["rt_acr_wake_stat", ["i64"], None],
        ["rt_acr_wake_stat_fb", None, None],
        ["rt_acr_wake_stat_ok", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_wake_stat_k", ["i64"], None],
        ["rt_acr_stpl_alloc", ["i64"], ["i64"]],
        ["rt_acr_stpl_fill", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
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
        ["rt_acr_dimg_restore", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_dimg_word", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dimg_hint", ["i64", "i64"], ["i64"]],
        ["rt_acr_park_snap_bytes", ["i64"], ["i64"]],
        ["rt_acr_dimg_learn", ["i64", "i64"], None],
        ["rt_acr_mlane_node", None, ["i64"]],
        ["rt_acr_mlane_free_chain", ["i64", "i64"], None],
        ["rt_acr_mlane_push", ["i64", "i64"], ["i64"]],
        ["rt_acr_mbox_append_imm_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_mlane_append_chain", ["i64", "i64"], ["i64"]],
        ["rt_acr_mlane_reverse", ["i64"], ["i64"]],
        ["rt_acr_mlane_spill_locked", ["i64"], ["i64"]],
        ["rt_acr_mlane_take_locked", ["i64"], ["i64"]],
        ["rt_acr_mlane_pop", ["i64"], ["i64", "i64"]],
        ["rt_acr_live_reclaim_all", None, ["i64"]],
        ["rt_acr_live_take", ["i64", "i64"], ["i64"]],
        ["rt_acr_live_put", ["i64", "i64"], None],
        ["rt_acr_spawn_pick_w", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_recv_decode_wire", ["i64"], ["val", "i64"]]
    ]

# Return the exact signature allowlist matching every (routine ...) in xa-acr-rt-forms.
def xa_acr_rt_expected_sigs():
    return xa_append_fast(
        xa_append_fast(
            xa_append_fast(xa_acr_rt_expected_sigs_w9b(), xa_acr_rt_expected_sigs_wake()),
            [
                ["rt_acr_parse_env_u64", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_parse_sim_seed", None, ["i64"]],
                ["rt_acr_sim_rand", None, ["i64"]],
                ["rt_acr_scrub_qwords", ["i64", "i64"], None],
                ["rt_acr_scrub_tc", ["i64"], None],
                ["rt_acr_tc_ffi_release", ["i64"], None],
                ["rt_acr_slab_cold_push_locked", ["i64"], None],
                ["rt_acr_slab_cold_pop_locked", None, ["i64"]],
                ["rt_acr_alloc_actor_region", None, ["i64", "i64", "i64", "i64"]],
                ["rt_acr_free_actor_region", ["i64", "i64", "i64", "i64", "i64"], None],
                ["rt_acr_slab_warm_add_locked", ["i64"], None],
                ["rt_acr_slab_detach_excess", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_slab_reclaim_yield", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_slab_reclaim_idle", ["i64", "i64", "i64"], None],
                ["rt_acr_tc_get", None, ["i64"]],
                ["rt_acr_tc_alloc", None, ["i64"]],
                ["rt_acr_madvise_pages", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_pagesz", None, ["i64"]],
                ["rt_acr_madvise_inward", ["i64", "i64"], ["i64"]],
                ["rt_acr_tc_drop_cold_pages", ["i64"], None],
                ["rt_acr_tc_put", ["i64"], None],
                ["rt_acr_tc_fresh", None, ["i64"]],
                ["rt_acr_fn_needs_tc", ["val"], ["i64"]],
                ["rt_acr_tc_clean", ["i64"], ["i64"]],
                ["rt_acr_tc_snapshot", ["i64", "i64", "i64"], None],
                ["rt_acr_cblk_alloc", ["i64"], ["i64"]],
                ["rt_acr_cblk_pop_free", ["i64"], ["i64"]],
                ["rt_acr_cblk_shrink", ["i64", "i64", "i64", "i64"], None],
                ["rt_acr_cblk_free", ["i64"], None],
                ["rt_acr_msg_mag", ["i64"], ["i64"]],
                ["rt_acr_msg_node_init", ["i64", "i64"], ["i64"]],
                ["rt_acr_msg_refill", ["i64", "i64"], ["i64"]],
                ["rt_acr_msg_spill", ["i64", "i64", "i64"], None],
                ["rt_acr_msg_alloc", None, ["i64"]],
                ["rt_acr_msg_alloc_fresh", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_msg_free", ["i64"], None],
                ["rt_acr_msg_pool_drain", None, None],
                ["rt_acr_msg_trim_ready", None, ["i64"]],
                ["rt_acr_msg_trim_due", None, ["i64"]],
                ["rt_acr_msg_trim_detach", ["i64"], ["i64"]],
                ["rt_acr_msg_pool_trim_idle", ["i64", "i64", "i64", "i64"], None],
                ["rt_acr_wire_encode", ["val", "i64"], ["i64"]],
                ["rt_acr_nz_range", ["i64", "i64"], ["i64"]],
                ["rt_acr_snap_nnz", ["i64"], ["i64"]],
                ["rt_acr_spk_pack", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_spk_unpack", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_snap_sparse", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_stk_detach", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_snap_word", ["i64", "i64"], ["i64"]],
                ["rt_acr_stk_drop", ["i64"], None],
                ["rt_acr_stk_attach", ["i64"], ["i64"]],
                ["rt_acr_glob_pop", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_sarg_try_inline", ["val"], ["i64", "i64", "i64"]],
                ["rt_acr_sarg_compact", ["i64"], ["i64"]],
                ["rt_acr_sarg_free", ["i64"], None],
                ["rt_acr_mag_slot", ["i64"], ["i64"]],
                ["rt_acr_mag_pop", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_mag_push", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
                ["rt_acr_desc_alloc", None, ["i64"]],
                ["rt_acr_desc_recycle", ["i64"], None],
                ["rt_acr_tbl_ensure", None, ["i64"]],
                ["rt_acr_tbl_insert", ["i64"], None],
                ["rt_acr_tbl_lookup", ["i64"], ["i64"]],
                ["rt_acr_tbl_alive_lf", ["i64"], ["i64"]],
                ["rt_acr_tbl_unlink", ["i64"], None],
                ["rt_acr_theap_up", ["i64", "i64", "i64", "i64"], None],
                ["rt_acr_theap_down", ["i64", "i64", "i64", "i64"], None],
                ["rt_acr_theap_delete", ["i64", "i64"], None],
                ["rt_acr_timer_insert_locked", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_timer_update_locked", ["i64", "i64", "i64"], None],
                ["rt_acr_timer_remove_locked", ["i64", "i64"], None],
                ["rt_acr_runq_push_locked", ["i64", "i64"], None],
                ["rt_acr_runq_dec_locked", ["i64", "i64"], None],
                ["rt_acr_pop_ready", ["i64"], ["i64"]],
                ["rt_acr_wake_sleeping_peer", ["i64"], None],
                ["rt_acr_wake_sleeping_peer_io", ["i64"], None],
                ["rt_acr_sleep_bit", ["i64", "i64"], None],
                ["rt_acr_signal_sleeping_peer", ["i64"], None],
                ["rt_acr_peer_runnext_locked", ["i64"], ["i64"]],
                ["rt_acr_rn_tag", ["i64"], ["i64"]],
                ["rt_acr_try_steal", ["i64", "i64"], ["i64"]],
                ["rt_acr_no_thp_main", None, None],
                ["rt_acr_ensure_main", None, ["i64"]],
                ["rt_acr_current_actor", None, ["i64"]],
                ["rt_acr_claim_worker_wake_ex", ["i64"], ["i64"]],
                ["rt_acr_claim_worker_wake", ["i64"], ["i64"]],
                ["rt_acr_reactor_shard_has_waiters", ["i64"], ["i64"]],
                ["rt_acr_reactor_kick_worker", ["i64"], None],
                ["rt_acr_signal_worker", ["i64", "i64"], None],
                ["rt_acr_wake_local_io", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_wake_batch_on_worker", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_pool_pop", ["i64", "i64"], ["i64", "i64", "i64", "i64"]],
                ["rt_acr_init_tc", ["i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_deliver_msg", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_finish_handoff", None, None],
                ["rt_acr_try_recv_handoff", ["i64"], ["i64"]],
                ["rt_acr_decode_local_down", ["i64"], ["val"]],
                ["rt_acr_deliver_local_down", ["i64", "i64", "i64", "i64"], None],
                ["rt_acr_reap_actor", ["i64", "i64", "i64"], None],
                ["rt_acr_slot_oom", ["i64", "i64"], None],
                ["rt_acr_worker_entry", ["i64"], None],
                ["rt_acr_sim_release", None, None],
                ["rt_acr_park_wait_io", ["i64"], None],
                ["rt_acr_wake_from_io", ["i64"], None],
                ["rt_acr_probe_fsgsbase", None, ["i64"]],
                ["rt_acr_probe_pagesz", None, ["i64"]],
                ["rt_acr_auxv_pagesz", None, ["i64"]],
                ["rt_acr_ensure_sched", None, None],
                ["rt_acr_reclaim_heap_keep_rb", ["i64"], None],
                ["rt_acr_actor_catch", ["val"], None],
                ["rt_acr_apply_list_entry", None, ["val"]],
                ["rt_acr_actor_entry", None, None],
                ["rt_acr_actor_finish", ["i64"], None],
                ["rt_acr_poll_slow", None, None],
                ["rt_acr_park_gc_move", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
                ["rt_acr_park_evac", None, None],
                ["rt_acr_park_restore", None, None],
                ["rt_acr_clock_now", ["i64"], ["i64"]],
                ["rt_acr_dl_after", ["i64", "i64"], ["i64"]],
                ["rt_acr_park_timer_locked", ["i64", "i64", "i64"], ["i64"]],
                ["rt_acr_park_key", ["i64"], ["i64"]],
                ["rt_acr_arm_pending_locked", ["i64", "i64", "i64", "i64"], ["i64", "i64"]],
                ["rt_acr_recv_mbox_impl", ["i64"], ["val", "i64"]],
                ["rt_acr_self", None, ["val"]],
                ["rt_acr_make_ref", None, ["val"]],
                ["rt_acr_spawn", ["val", "val"], ["val"]],
                ["rt_acr_send", ["val", "val"], ["val"]],
                ["rt_acr_mv_detach", ["val"], ["i64"]],
                ["rt_acr_mv_drop", ["i64"], None],
                ["rt_acr_mv_pin_ok", ["i64"], ["i64"]],
                ["rt_acr_mv_old_bump", ["i64"], ["i64"]],
                ["rt_acr_mv_adopt", ["i64"], ["val"]],
                ["rt_acr_send_move", ["val", "val"], ["val"]],
                ["rt_acr_recv_vec_kind", ["val", "i64"], ["val"]],
                ["rt_acr_recv_i64_vec", ["val"], ["val"]],
                ["rt_acr_recv_f64_vec", ["val"], ["val"]],
                ["rt_acr_recv_slow", None, ["val"]],
                ["rt_acr_recv_pbatch", None, ["val"]],
                ["rt_acr_recv", None, ["val"]],
                ["rt_acr_recv_timeout", ["val"], ["val"]],
                ["rt_acr_ok_cons", ["val"], ["val"]],
                ["rt_acr_recv_deadline", ["val"], ["val"]],
                ["rt_acr_recv_mbox_raw", ["val"], ["val"]],
                ["rt_acr_monitor", ["val"], ["val"]]
            ]
        ),
        xa_acr_links_expected_sigs()
    )

# Extend fn-lbl-map with first-class ACR builtin closure mappings (__acr_b_*).
def xa_acr_rt_bclo_fn_lbls(fn_lbl_map):
    __th_1 = fn_lbl_map
    __th_2 = xa_sb_put("__acr_b_self", ["rt_acr_self", "rt_acr_clo_self", 0], __th_1)
    __th_3 = xa_sb_put("__acr_b_spawn", ["rt_acr_spawn", "rt_acr_clo_spawn", 2], __th_2)
    __th_4 = xa_sb_put("__acr_b_send", ["rt_acr_send", "rt_acr_clo_send", 2], __th_3)
    __th_5 = xa_sb_put("__acr_b_recv", ["rt_acr_recv", "rt_acr_clo_recv", 0], __th_4)
    __th_6 = xa_sb_put("__acr_b_recv_timeout", ["rt_acr_recv_timeout", "rt_acr_clo_recv_timeout", 1], __th_5)
    __th_7 = xa_sb_put("__acr_b_recv_mbox_raw", ["rt_acr_recv_mbox_raw", "rt_acr_clo_recv_mbox_raw", 1], __th_6)
    return xa_sb_put("__acr_b_monitor", ["rt_acr_monitor", "rt_acr_clo_monitor", 1], __th_7)

