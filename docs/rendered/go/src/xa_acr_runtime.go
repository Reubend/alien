// [Alien pure view (go) | 53 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Flatten a list of Alien-S v2 form groups preserving declaration order.
// local
func xaAcrRtConcat(groups any) any {
	return reverse(xaAirRtW2pConcatRev(groups, nil))
}

// Emit scheduler configuration, allocator state, and the pooled TC globals.
// local
func xaAcrRtDataConfigIr(acc any) any {
	return xaAsm(
		acc,
		align8(),
		label("acr_inited"),
		quadData(0),
		label("acr_sched_lock"),
		quadData(0),
		label("acr_nworkers"),
		quadData(0),
		label("acr_slice_budget"),
		quadData(2000),
		label("acr_stack_bytes"),
		quadData(262144),
		label("acr_max_frame"),
		quadData(0),
		label("acr_guard_bytes"),
		quadData(36864),
		label("acr_max_live"),
		quadData(100000),
		label("acr_max_mbox"),
		quadData(1000000),
		label("acr_workers_ptr"),
		quadData(0),
		label("acr_tbl_lock"),
		quadData(0),
		label("acr_tbl_ptr"),
		quadData(0),
		label("acr_desc_lock"),
		quadData(0),
		label("acr_desc_ptr"),
		quadData(0),
		label("acr_desc_end"),
		quadData(0),
		label("acr_desc_free"),
		quadData(0),
		label("acr_rr_seed"),
		quadData(0),
		label("acr_lib_thr_lock"),
		quadData(0),
		label("acr_lib_thr_tab"),
		quadData(0),
		label("acr_lib_thr_n"),
		quadData(0),
		label("acr_lib_map_tab"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_main_lock"),
		quadData(0),
		label("acr_main_act"),
		quadData(0),
		label("acr_use_fsgsbase"),
		quadData(0),
		label("acr_tc_pgsz"),
		quadData(0),
		label("acr_pool_cap"),
		quadData(64),
		label("acr_steal_enabled"),
		quadData(1),
		label("acr_slab_enabled"),
		quadData(1),
		label("acr_nursery_bytes"),
		quadData(16384),
		label("acr_nursery_max"),
		quadData(0),
		label("acr_slab_free"),
		quadData(0),
		label("acr_slab_lock"),
		quadData(0),
		label("acr_slab_cur"),
		quadData(0),
		label("acr_slab_end"),
		quadData(0),
		label("acr_sarg_lock"),
		quadData(0),
		label("acr_sarg_free"),
		quadData(0),
		label("acr_sarg_ptr"),
		quadData(0),
		label("acr_sarg_end"),
		quadData(0),
		label("acr_desc_batches"),
		quadData(0),
		label("acr_sarg_batches"),
		quadData(0),
		label("acr_slab_batches"),
		quadData(0),
		label("acr_tcp_lock"),
		quadData(0),
		label("acr_tcp_free"),
		quadData(0),
		label("acr_tcp_cur"),
		quadData(0),
		label("acr_tcp_batches"),
		quadData(0),
		label("acr_tc_cache"),
		quadData(1024),
		label("acr_tc_eff_cap"),
		quadData(1024),
		label("acr_glane_any"),
		quadData(0),
	)
}

// Emit the remaining shared state and counters in their original cache-line layout.
// local
func xaAcrRtDataSharedIr(acc any) any {
	return xaAsm(
		acc,
		label("acr_cblk_lock"),
		quadData(0),
		label("acr_cblk_ptr"),
		quadData(0),
		label("acr_cblk_end"),
		quadData(0),
		label("acr_cblk_free"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_cblk_batches"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_msg_lock"),
		quadData(0),
		label("acr_msg_head"),
		quadData(0),
		label("acr_msg_cnt"),
		quadData(0),
		label("acr_msg_cap"),
		quadData(0),
		label("acr_msg_batches"),
		quadData(0),
		label("acr_msg_gact"),
		quadData(0),
		label("acr_msg_trim_act"),
		quadData(0),
		label("acr_msg_trim_ns"),
		quadData(0),
		label("acr_sim_seed"),
		quadData(0),
		label("acr_sim_rng"),
		quadData(0),
		label("acr_sim_started"),
		quadData(0),
		label("acr_sim_tc_oom"),
		quadData(0),
		label("acr_rmon_lock"),
		quadData(0),
		label("acr_rmon_head"),
		quadData(0),
		label("acr_rmon_next_ref"),
		quadData(1),
		label("acr_next_ref"),
		quadData(1),
		label("acr_rmon_fl_lock"),
		quadData(0),
		label("acr_rmon_fl_head"),
		quadData(0),
		label("acr_rwatch_lock"),
		quadData(0),
		label("acr_rwatch_head"),
		quadData(0),
		label("acr_rwatch_cnt"),
		quadData(0),
		label("acr_rwatch_fl_lock"),
		quadData(0),
		label("acr_rwatch_fl_head"),
		quadData(0),
		label("acr_conn_fl_lock"),
		quadData(0),
		label("acr_conn_fl_head"),
		quadData(0),
		label("acr_sym_ok"),
		quadData(0),
		label("acr_sym_down"),
		quadData(0),
		label("acr_sym_normal"),
		quadData(0),
		label("acr_sym_error"),
		quadData(0),
		label("acr_mv_pin_budget"),
		quadData(4096),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_tc_attached"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_live_actors"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_slab_cold_pages"),
		quadData(0),
		label("acr_slab_warm_count"),
		quadData(0),
		label("acr_reactor_wshards"),
		quadData(0),
		label("acr_reactor_nwshards"),
		quadData(0),
		label("acr_idle_sleepers"),
		quadData(0),
		label("acr_idle_nappers"),
		quadData(0),
		label("acr_idle_spinner"),
		quadData(0),
		label("acr_lib_stopping"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_cap_lock"),
		quadData(0),
		label("acr_cap_free"),
		quadData(0),
		label("acr_cap_cnt"),
		quadData(0),
		label("acr_old_pool_lock"),
		quadData(0),
		label("acr_old_pool_free"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_old_pool_cnt"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_old_pool_cap"),
		quadData(0),
		label("acr_old_pool_bytes"),
		quadData(0),
		label("acr_old_pool_hits"),
		quadData(0),
		label("acr_old_pool_misses"),
		quadData(0),
		label("acr_old_pool_dnz"),
		quadData(0),
		label("acr_old_bkt_act"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_old_bkt_seen"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_old_bkt_ns"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_nur_grown"),
		quadData(0),
		label("acr_nur_budget"),
		quadData(0),
		label("acr_wake_stats"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_vdso_clock_fn"),
		quadData(0),
		label("acr_vdso_clock_clo"),
		quadData(8224),
		quadData(0),
		quadData(2),
		quadData(0),
	)
}

// Emit the Wave 12D parked-image template arena and class hints and native main's fan-in lane state.
// local
func xaAcrRtDataW12dIr(acc any) any {
	return xaAsm(
		acc,
		label("acr_stpl_lock"),
		quadData(0),
		label("acr_stpl_ptr"),
		quadData(0),
		label("acr_stpl_end"),
		quadData(0),
		label("acr_stpl_bytes"),
		quadData(0),
		label("acr_dimg_hints"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_mlane_head"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_mlane_free"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_mlane_ovf"),
		quadData(0),
		label("acr_mlane_pfirst"),
		quadData(0),
		label("acr_mlane_pcur"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
	)
}

// Emit forward x86-64 .data IR, ending with the apply-list and actor builtin closures.
func xaAcrRtDataIr() any {
	return reverse(
		func() any {
			__th_1 := nil
			__th_2 := xaAcrRtDataConfigIr(__th_1)
			__th_3 := xaAcrRtDataSharedIr(__th_2)
			__th_4 := xaAcrRtDataW12dIr(__th_3)
			__th_5 := xaAcrLinksDataIr(__th_4)
			__th_6 := xaAcrRtDataSleepIr(__th_5)
			__th_7 := xaRtDataBclo("acr_apply_list_clo", "rt_acr_apply_list_entry", 0, __th_6)
			__th_8 := xaRtDataBclo("rt_acr_clo_self", "rt_acr_self", 0, __th_7)
			__th_9 := xaRtDataBclo("rt_acr_clo_spawn", "rt_acr_spawn", 2, __th_8)
			__th_10 := xaRtDataBclo("rt_acr_clo_send", "rt_acr_send", 2, __th_9)
			__th_11 := xaRtDataBclo("rt_acr_clo_recv", "rt_acr_recv", 0, __th_10)
			__th_12 := xaRtDataBclo("rt_acr_clo_recv_timeout", "rt_acr_recv_timeout", 1, __th_11)
			__th_13 := xaRtDataBclo("rt_acr_clo_recv_mbox_raw", "rt_acr_recv_mbox_raw", 1, __th_12)
			return xaRtDataBclo("rt_acr_clo_monitor", "rt_acr_monitor", 1, __th_13)
		}(),
	)
}

// Return the exact list of static .data labels defined by xa-acr-rt-data-ir.
func xaAcrRtDataLabels() any {
	return xaAppendFast(
		xaAcrLinksDataLabels(),
		[]any{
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
			"rt_acr_clo_monitor",
		},
	)
}

// Return the exact quad-label relocation targets referenced by xa-acr-rt-data-ir.
func xaAcrRtRelocTargets() any {
	return []any{
		"rt_acr_self",
		"rt_acr_spawn",
		"rt_acr_send",
		"rt_acr_recv",
		"rt_acr_recv_timeout",
		"rt_acr_recv_mbox_raw",
		"rt_acr_monitor",
		"rt_acr_apply_list_entry",
	}
}

// Subtract one reduction directly in GS-relative memory without clobbering a register.
// local
func xaAcrX64DecrementReds(acc any) any {
	return xaOp1(
		"ascii",
		bytesConcat([]any{bytesU32(746801253), bytesByte(37), bytesU32(122880), bytesByte(1)}),
		acc,
	)
}

// Emit the three-instruction poll, preserving the signed <= 0 slow-path check.
func xaAcrX64PollIr() any {
	return reverse(xaAsm(nil, label("rt_acr_poll"), xaAcrX64DecrementReds, jcc("le", "rt_acr_poll_slow"), ret()))
}

// Subtract one reduction from the r15-pinned TC (tc-r15 x86-64 Android) without touching %gs or a register.
// local
func xaAcrX64DecrementRedsR15(acc any) any {
	return xaOp1(
		"ascii",
		bytesConcat([]any{bytesByte(73), bytesByte(131), bytesByte(175), bytesU32(122880), bytesByte(1)}),
		acc,
	)
}

// Emit the tc-r15 poll fast path (x86-64 Android), with the same signed <= 0 slow-path check.
// local
func xaAcrX64PollIrR15() any {
	return reverse(xaAsm(nil, label("rt_acr_poll"), xaAcrX64DecrementRedsR15, jcc("le", "rt_acr_poll_slow"), ret()))
}

// Drop a lookup/owner reference; only the last reference takes the freelist lock.
// local
func xaAcrX64DescReleaseIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_desc_release"),
			movRi(0, -1),
			lockXaddMr(7, 208, 0),
			cmpRi(0, 1),
			jcc("e", "rt_acr_desc_recycle"),
			ret(),
		),
	)
}

// Raw Linux mremap (x86-64 syscall 25; the SysV 4th argument moves from rcx to r10) for the page-table moves of
// linear packed-vector sends (rt_acr_mv_detach / rt_acr_mv_adopt), and madvise (28) for their copy fallback.
// local
func xaAcrX64MremapIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_sys_mremap"),
			movRr(10, 1),
			movRi(0, 25),
			syscall(),
			ret(),
			label("rt_acr_madvise"),
			movRi(0, 28),
			syscall(),
			ret(),
		),
	)
}

// Prepend n zero qwords at [rdi+off..] using 16-byte SSE2 movdqu-mx stores of xmm0 (and rax for an odd tail).
// local
func xaAcrX64ZeroQwords(off any, n any, acc any) any {
	if (n >= 2) {
		return xaAcrX64ZeroQwords(alWrap((off + 16)), alWrap((n - 2)), xaOp3("movdqu-mx", 7, off, 0, acc))
	} else if (n == 1) {
		return xaOp3("mov-mr", 7, off, 0, acc)
	} else {
		return acc
	}
}

// Clear a retired descriptor (32 qwords) or the five control/root regions of an off-stack TC (as xa-acr-a64-clear-ir
// does) with straight-line 16-byte SSE2 stores of a zeroed xmm0 (and one trailing 8-byte rax store for TC+69792).
// local
func xaAcrX64ClearIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_clear_desc"),
			pxorXx(0, 0),
			xaAcrX64ZeroQwords(0, 32),
			ret(),
			label("rt_acr_clear_tc"),
			pxorXx(0, 0),
			xorRr(0, 0),
			xaAcrX64ZeroQwords(0, 64),
			xaAcrX64ZeroQwords(63392, 4),
			xaAcrX64ZeroQwords(65472, 8),
			xaAcrX64ZeroQwords(69632, 21),
			xaAcrX64ZeroQwords(122880, 16),
			ret(),
		),
	)
}

// Combine the context switch, scheduler fast paths, and the off-stack reset helper.
func xaAcrRtAsmIr() any {
	return xaAcrRtConcat(
		[]any{
			xaAcrX64SwitchIr(),
			xaAcrX64TrampolineIr(),
			xaAcrX64InitFrameIr(),
			xaAcrX64PollIr(),
			xaAcrX64DescReleaseIr(),
			xaAcrX64ClearIr(),
			xaAcrX64MremapIr(),
		},
	)
}

// Combine the tc-r15 (x86-64 Android) context switch and poll with the shared x86-64 ACR stubs: zero %gs access,
// FSGSBASE or arch_prctl.
func xaAcrRtAsmIrR15() any {
	return xaAcrRtConcat(
		[]any{
			xaAcrX64SwitchIrR15(),
			xaAcrX64TrampolineIr(),
			xaAcrX64InitFrameIr(),
			xaAcrX64PollIrR15(),
			xaAcrX64DescReleaseIr(),
			xaAcrX64ClearIr(),
			xaAcrX64MremapIr(),
		},
	)
}

// Declare handwritten ASM root signatures checked by xa-acr-check-asm-calls.
func xaAcrRtAsmRoots() any {
	return []any{
		[]any{"rt_acr_ctx_switch", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_ctx_init_frame", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_poll", nil, nil},
		[]any{"rt_acr_desc_release", []any{"i64"}, nil},
		[]any{"rt_acr_clear_tc", []any{"i64"}, nil},
		[]any{"rt_acr_clear_desc", []any{"i64"}, nil},
		[]any{"rt_acr_sys_mremap", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_madvise", []any{"i64", "i64", "i64"}, []any{"i64"}},
	}
}

// Return any stock runtime routines referenced directly from handwritten ASM IR.
func xaAcrRtStockAsmRefs() any {
	return nil
}

// Return static AIR (data ...) forms for ACR env keys, symbols, and diagnostics.
// local
func xaAcrRtDataForms() any {
	return alQuasiquote(alList(alList(alSym("data"), "acr_d_env_workers", "raw", "ALIEN_ACR_WORKERS="), alList(alSym("data"), "acr_d_env_budget", "raw", "ALIEN_ACR_BUDGET="), alList(alSym("data"), "acr_d_env_stack_kb", "raw", "ALIEN_ACR_STACK_KB="), alList(alSym("data"), "acr_d_env_max_live", "raw", "ALIEN_ACR_MAX_LIVE="), alList(alSym("data"), "acr_d_env_max_mbox", "raw", "ALIEN_ACR_MAX_MBOX="), alList(alSym("data"), "acr_d_env_fsgsbase", "raw", "ALIEN_ACR_FSGSBASE="), alList(alSym("data"), "acr_d_env_pool_cap", "raw", "ALIEN_ACR_POOL_CAP="), alList(alSym("data"), "acr_d_env_work_steal", "raw", "ALIEN_ACR_WORK_STEAL="), alList(alSym("data"), "acr_d_env_slab", "raw", "ALIEN_ACR_SLAB="), alList(alSym("data"), "acr_d_env_guard_pages", "raw", "ALIEN_ACR_GUARD_PAGES="), alList(alSym("data"), "acr_d_env_nursery_kb", "raw", "ALIEN_ACR_NURSERY_KB="), alList(alSym("data"), "acr_d_env_nursery_max", "raw", "ALIEN_ACR_NURSERY_MAX="), alList(alSym("data"), "acr_d_env_sim_seed", "raw", "ALIEN_ACR_SIM_SEED="), alList(alSym("data"), "acr_d_env_sim_tc_oom", "raw", "ALIEN_ACR_SIM_TC_OOM="), alList(alSym("data"), "acr_d_env_tc_cache", "raw", "ALIEN_ACR_TC_CACHE="), alList(alSym("data"), "acr_d_env_msg_pool_cap", "raw", "ALIEN_ACR_MSG_POOL_CAP="), alList(alSym("data"), "acr_d_env_old_pool_cap", "raw", "ALIEN_ACR_OLD_POOL_CAP="), alList(alSym("data"), "acr_d_env_no_vdso", "raw", "ALIEN_ACR_NO_VDSO="), alList(alSym("data"), "acr_d_env_wake_stats", "raw", "ALIEN_ACR_WAKE_STATS="), alList(alSym("data"), "acr_d_wake_stat_names", "raw", alUnquote(alCat("ACR-WAKE-STAT direct_ok  \nACR-WAKE-STAT direct_pair\nACR-WAKE-STAT direct_root\nACR-WAKE-STAT fallback_gc\n", "ACR-WAKE-STAT delta_img  \nACR-WAKE-STAT delta_wake \nACR-WAKE-STAT lane_push  \n"))), alList(alSym("data"), "acr_d_auxv_path", "raw", "/proc/self/auxv"), alList(alSym("data"), "acr_d_vdso_sym_x64", "raw", "__vdso_clock_gettime"), alList(alSym("data"), "acr_d_vdso_sym_a64", "raw", "__kernel_clock_gettime"), alList(alSym("data"), "acr_d_down_normal", "raw", alList(5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 6, 0, 0, 0, 110, 111, 114, 109, 97, 108)), alList(alSym("data"), "acr_d_down_error", "raw", alList(5, 4, 4, 0, 0, 0, 100, 111, 119, 110, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 5, 0, 0, 0, 101, 114, 114, 111, 114, 0)), alList(alSym("data"), "acr_d_sym_ok", "string", "ok"), alList(alSym("data"), "acr_d_sym_err", "string", "err"), alList(alSym("data"), "acr_d_sym_down", "string", "down"), alList(alSym("data"), "acr_d_sym_normal", "string", "normal"), alList(alSym("data"), "acr_d_sym_error", "string", "error"), alList(alSym("data"), "acr_d_sym_noproc", "string", "noproc"), alList(alSym("data"), "acr_d_msg_not_pid", "string", "Expected pid\n"), alList(alSym("data"), "acr_d_msg_sched_err", "string", "ACR scheduler initialization error\n"), alList(alSym("data"), "acr_d_msg_spawn_err", "string", "ACR actor spawn error\n"), alList(alSym("data"), "acr_d_spawn_list", "string", "spawn: expected proper list, got "), alList(alSym("data"), "acr_d_msg_max_live", "string", "ACR max live actors limit exceeded\n"), alList(alSym("data"), "acr_d_msg_cap_err", "string", "ACR actor capture copy error\n"), alList(alSym("data"), "acr_d_msg_net_err", "string", "Remote actor send is not supported in ACR mode\n"), alList(alSym("data"), "acr_d_msg_not_actor", "string", "Actor operation called from non-actor native thread\n"), alList(alSym("data"), "acr_d_msg_id_ovf", "string", "ACR local actor ID space exhausted\n"), alList(alSym("data"), "acr_d_msg_ref_ovf", "string", "ACR request reference space exhausted\n"), alList(alSym("data"), "acr_d_msg_mbox_full", "string", "ACR actor mailbox capacity exceeded\n"), alList(alSym("data"), "acr_d_msg_mv_timeout", "string", "recv-i64-vec/recv-f64-vec: timed out waiting for a packed vector\n"), alList(alSym("data"), "acr_d_msg_mv_kind", "string", "recv-i64-vec/recv-f64-vec: message is not the expected packed vector\n"), alList(alSym("data"), "acr_d_msg_mv_remap", "string", "ACR linear send: heap pages could not be restored after a failed remap"), alList(alSym("data"), "acr_d_msg_unser", "string", "Unserializable message value\n"), alList(alSym("data"), "acr_d_err_pfx", "string", "Error: "), alList(alSym("data"), "acr_d_nl", "string", "\n")))
}

// Emit minor-GC block transfer helper used by rt_acr_park_evac.
// local
func xaAcrRtAbiParkGcMove() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_park_gc_move",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("cns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("nsz0"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("dlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("g0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 144},
					},
					[]any{
						alSym("g1"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 152},
					},
					[]any{
						alSym("g2"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 160},
					},
					[]any{
						alSym("g3"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 168},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 40, alSym("dst")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56, alSym("dst")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("tc")},
					48,
					[]any{alSym("+"), alSym("dst"), alSym("dlen")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16, alSym("src")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("tc")},
					24,
					[]any{alSym("+"), alSym("src"), alSym("slen")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 32, alSym("slen")},
				[]any{alSym("hp-set"), []any{alSym("+"), alSym("src"), alSym("slen")}},
				[]any{alSym("hl-set"), []any{alSym("+"), alSym("src"), alSym("slen")}},
				[]any{alSym("call-void"), "rt_gc_entry"},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("written"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56},
								alSym("dst"),
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16, alSym("cns")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("tc")},
						24,
						[]any{alSym("+"), alSym("cns"), alSym("nsz")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 32, alSym("nsz0")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 48, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 144, alSym("g0")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 152, alSym("g1")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 160, alSym("g2")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 168, alSym("g3")},
					[]any{alSym("ret"), alSym("written")},
				},
			},
		},
	}
}

// Emit nursery resizing for exhausted and cleanly parked slab actors.
// local
func xaAcrRtNurseryRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_nursery_grow",
			[]any{
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("size"), alSym("i64")},
				[]any{alSym("want"), alSym("i64")},
				[]any{alSym("surv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("policy"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_max"}},
							0,
						},
					},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("policy"), 0},
							[]any{alSym("-"), 0, alSym("policy")},
							alSym("policy"),
						},
					},
					[]any{
						alSym("base_size"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_bytes"}},
							0,
						},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 122904},
							0,
						},
						[]any{alSym("=="), alSym("ns"), 0},
						[]any{alSym("u<"), alSym("size"), alSym("base_size")},
						[]any{alSym("u>="), alSym("size"), alSym("cap")},
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("want"), 0},
							[]any{
								alSym("u<"),
								[]any{alSym("tc-load"), alSym("gc-bytes-alloc")},
								[]any{alSym("shl"), alSym("size"), 2},
							},
						},
						[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym("!="), alSym("sb"), 3}},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 122896},
							0,
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("need2"), alSym("i64"), []any{alSym("shl"), alSym("want"), 1}},
						[]any{alSym("target"), alSym("i64"), []any{alSym("shl"), alSym("size"), 1}},
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("u<"), alSym("target"), alSym("need2")},
							[]any{alSym("u<"), alSym("target"), alSym("cap")},
						},
						[]any{alSym("set!"), alSym("target"), []any{alSym("shl"), alSym("target"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("target"), alSym("cap")},
						[]any{alSym("set!"), alSym("target"), alSym("cap")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("act"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 122888},
							},
							[]any{
								alSym("stk"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("act"), 0},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("stk"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cns"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											alSym("stk"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 48},
										},
										3456,
									},
								},
								[]any{
									alSym("held"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("=="), alSym("ns"), alSym("cns")}, 0, alSym("size")},
								},
								[]any{
									alSym("next"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("policy"), 0},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("want"), 0},
											[]any{alSym("call"), "rt_acr_nursery_auto_want", alSym("target"), alSym("held")},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("target"), 65536},
												[]any{
													alSym("call"),
													"rt_acr_nursery_auto",
													alSym("target"),
													alSym("held"),
													alSym("surv"),
													alSym("size"),
												},
												alSym("target"),
											},
										},
										alSym("target"),
									},
								},
							},
							[]any{alSym("if"), []any{alSym("u>="), alSym("size"), alSym("next")}, []any{alSym("ret"), 0}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("mem"), alSym("i64"), []any{alSym("call"), "rt_acr_nur_alloc", alSym("next")}}},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<="), alSym("mem"), 0}, []any{alSym("u>"), alSym("mem"), -4096}},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ns"), alSym("cns")},
									[]any{
										alSym("call-void"),
										"rt_acr_madvise_inward",
										alSym("ns"),
										[]any{alSym("+"), alSym("ns"), alSym("size")},
									},
									[]any{alSym("call-void"), "rt_acr_nur_free", alSym("ns"), alSym("size")},
								},
								[]any{
									alSym("xadd"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_grown"}},
									0,
									[]any{alSym("-"), alSym("next"), alSym("held")},
								},
								[]any{alSym("tc-store"), alSym("nursery-start"), alSym("mem")},
								[]any{alSym("tc-store"), alSym("nursery-end"), []any{alSym("+"), alSym("mem"), alSym("next")}},
								[]any{alSym("tc-store"), alSym("nursery-size"), alSym("next")},
								[]any{alSym("ret"), alSym("mem")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_nursery_auto_want",
			[]any{[]any{alSym("target"), alSym("i64")}, []any{alSym("held"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("live"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
							0,
						},
					},
					[]any{
						alSym("grown"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_grown"}},
							0,
						},
					},
					[]any{
						alSym("bud"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_budget"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<="), []any{alSym("*"), alSym("live"), alSym("target")}, 4194304},
						[]any{
							alSym("<="),
							[]any{alSym("+"), []any{alSym("-"), alSym("grown"), alSym("held")}, alSym("target")},
							alSym("bud"),
						},
					},
					[]any{alSym("ret"), alSym("target")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>"), alSym("target"), 65536},
						[]any{
							alSym("or"),
							[]any{alSym("u<="), []any{alSym("*"), alSym("live"), 65536}, 4194304},
							[]any{
								alSym("<="),
								[]any{alSym("+"), []any{alSym("-"), alSym("grown"), alSym("held")}, 65536},
								alSym("bud"),
							},
						},
					},
					[]any{alSym("ret"), 65536},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_nursery_auto",
			[]any{
				[]any{alSym("target"), alSym("i64")},
				[]any{alSym("held"), alSym("i64")},
				[]any{alSym("surv"), alSym("i64")},
				[]any{alSym("size"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("u<="),
					[]any{
						alSym("*"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
							0,
						},
						alSym("target"),
					},
					4194304,
				},
				[]any{alSym("ret"), alSym("target")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), []any{alSym("shl"), alSym("surv"), 4}, alSym("size")},
				[]any{alSym("ret"), 65536},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("need"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("-"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_grown"}},
									0,
								},
								alSym("held"),
							},
							alSym("target"),
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("<="),
							alSym("need"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_budget"}},
								0,
							},
						},
						alSym("target"),
						65536,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_nursery_unspill",
			[]any{[]any{alSym("cns"), alSym("i64")}, []any{alSym("base_size"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("ns"), 0},
						[]any{alSym("=="), alSym("ns"), alSym("cns")},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("hp-get")}, alSym("ns")},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("remset-count")}, 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 122904, 1},
						[]any{alSym("call-void"), "rt_gc_entry"},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 122904, 0},
					},
				},
				[]any{alSym("set!"), alSym("ns"), []any{alSym("tc-load"), alSym("nursery-start")}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("ns"), alSym("cns")},
						[]any{alSym("!="), []any{alSym("hp-get")}, alSym("ns")},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("remset-count")}, 0},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("gsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}}},
					[]any{alSym("call-void"), "rt_acr_nur_free", alSym("ns"), alSym("gsz")},
					[]any{
						alSym("xadd"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_grown"}},
						0,
						[]any{alSym("-"), 0, alSym("gsz")},
					},
				},
				[]any{alSym("tc-store"), alSym("nursery-start"), alSym("cns")},
				[]any{
					alSym("tc-store"),
					alSym("nursery-end"),
					[]any{alSym("+"), alSym("cns"), alSym("base_size")},
				},
				[]any{alSym("tc-store"), alSym("nursery-size"), alSym("base_size")},
				[]any{alSym("hp-set"), alSym("cns")},
				[]any{alSym("hl-set"), []any{alSym("+"), alSym("cns"), alSym("base_size")}},
			},
		},
	}
}

// Emit ACR old-gen slab pool idle trimmer and its per-bucket hysteresis; listed with the pool itself in
// xa-acr-rt-core-routines.
func xaAcrRtOldPoolMaint() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_old_keep_floor",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pcap"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
							0,
						},
					},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_acr_old_pool_cap"}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("pcap"), 16},
						0,
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("cap"), 1048576},
							0,
							[]any{alSym("if"), []any{alSym("<"), alSym("cap"), 4194304}, 1048576, 4194304},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_old_pool_trim_idle",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("wseq_s"), alSym("i64")},
				[]any{alSym("dl"), alSym("i64")},
				[]any{alSym("epfd"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("keep_b"), alSym("i64"), []any{alSym("call"), "rt_acr_old_keep_floor"}},
					[]any{alSym("ba"), alSym("i64"), []any{alSym("sym-addr"), "acr_old_pool_bytes"}},
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_old_pool_lock"}},
					[]any{alSym("now"), alSym("i64"), 0},
					[]any{alSym("done"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("keep_b"), 0},
						[]any{
							alSym("<="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ba")}, 0},
							alSym("keep_b"),
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("keep_b"), 0},
					[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_now_ns"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("w"), 0}, []any{alSym("=="), alSym("keep_b"), 0}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("b"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("b"), 6},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("mslot"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
											[]any{alSym("+"), 127792, []any{alSym("shl"), alSym("b"), 4}},
										},
									},
									[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 65536, alSym("b")}},
								},
								[]any{
									alSym("while"),
									[]any{
										alSym("and"),
										[]any{
											alSym("!="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
											0,
										},
										[]any{
											alSym("=="),
											[]any{
												alSym("call"),
												"rt_acr_slab_reclaim_yield",
												alSym("w"),
												alSym("wseq_s"),
												alSym("dl"),
												alSym("epfd"),
											},
											0,
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
											},
											[]any{
												alSym("nx"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0, alSym("nx")},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("mslot")},
											8,
											[]any{
												alSym("-"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8},
												1,
											},
										},
										[]any{
											alSym("xadd"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("ba")},
											0,
											[]any{alSym("-"), 0, alSym("sz")},
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("hd"), alSym("sz")},
									},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym(">"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ba")}, 0},
						alSym("keep_b"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("w"), 0}, []any{alSym(">="), alSym("done"), 16}},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("w"), 0},
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_acr_slab_reclaim_yield",
									alSym("w"),
									alSym("wseq_s"),
									alSym("dl"),
									alSym("epfd"),
								},
								0,
							},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("b"), alSym("i64"), 5}, []any{alSym("popped"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym(">="), alSym("b"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 65536, alSym("b")}},
									[]any{
										alSym("fp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "acr_old_pool_free"},
											[]any{alSym("shl"), alSym("b"), 3},
										},
									},
									[]any{
										alSym("cp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "acr_old_pool_cnt"},
											[]any{alSym("shl"), alSym("b"), 3},
										},
									},
									[]any{alSym("batch"), alSym("i64"), 0},
									[]any{alSym("n"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
											0,
										},
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("keep_b"), 0},
											[]any{alSym("!="), []any{alSym("call"), "rt_acr_old_bkt_idle", alSym("b"), alSym("now")}, 0},
										},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 1},
												0,
											},
											[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("cur_b"),
													alSym("i64"),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ba")}, 0},
												},
												[]any{
													alSym("cur"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
												},
												[]any{
													alSym("cnt"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("w"), 0},
													[]any{
														alSym("=="),
														[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
														alSym("wseq_s"),
													},
												},
												[]any{
													alSym("while"),
													[]any{
														alSym("and"),
														[]any{alSym(">"), alSym("cur_b"), alSym("keep_b")},
														[]any{alSym("!="), alSym("cur"), 0},
														[]any{alSym("<"), alSym("n"), 4},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("nx"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
															},
														},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("batch")},
														[]any{alSym("set!"), alSym("batch"), alSym("cur")},
														[]any{alSym("set!"), alSym("cur"), alSym("nx")},
														[]any{alSym("set!"), alSym("cnt"), []any{alSym("-"), alSym("cnt"), 1}},
														[]any{alSym("set!"), alSym("cur_b"), []any{alSym("-"), alSym("cur_b"), alSym("sz")}},
														[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
													},
												},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0, alSym("cur")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, 0, alSym("cnt")},
										},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 0},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("n"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ba")},
													0,
													[]any{alSym("-"), 0, []any{alSym("*"), alSym("n"), alSym("sz")}},
												},
												[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("n")}},
												[]any{alSym("set!"), alSym("popped"), []any{alSym("+"), alSym("popped"), alSym("n")}},
												[]any{
													alSym("while"),
													[]any{alSym("!="), alSym("batch"), 0},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("nx"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("batch")}, 0},
															},
														},
														[]any{alSym("sys-void"), alSym("munmap"), alSym("batch"), alSym("sz")},
														[]any{alSym("set!"), alSym("batch"), alSym("nx")},
													},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("-"), alSym("b"), 1}},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("popped"), 0}, []any{alSym("ret")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_old_bkt_idle",
			[]any{[]any{alSym("b"), alSym("i64")}, []any{alSym("now"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("b"), 3}},
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("sym-addr"), "acr_old_bkt_act"}, alSym("o")},
							},
							0,
						},
					},
					[]any{
						alSym("sp"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("sym-addr"), "acr_old_bkt_seen"}, alSym("o")},
					},
					[]any{
						alSym("tp"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("sym-addr"), "acr_old_bkt_ns"}, alSym("o")},
					},
					[]any{
						alSym("ts"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0},
					},
				},
				[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 1}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("ts"), 0},
						[]any{
							alSym("!="),
							alSym("act"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, alSym("act")},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0, alSym("now")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym(">="),
							[]any{alSym("-"), alSym("now"), alSym("ts")},
							[]any{
								alSym("if"),
								[]any{
									alSym("u>"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_bytes"}},
										0,
									},
									[]any{alSym("call"), "rt_acr_old_warm_cap"},
								},
								10000000,
								250000000,
							},
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_old_warm_cap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
							0,
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("nw"), 4},
						33554432,
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nw"), 64},
							536870912,
							[]any{alSym("shl"), alSym("nw"), 23},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_old_trim_due",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("keep_b"), alSym("i64"), []any{alSym("call"), "rt_acr_old_keep_floor"}},
					[]any{
						alSym("bytes"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_bytes"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("keep_b"), 0},
						[]any{alSym("<="), alSym("bytes"), alSym("keep_b")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("b"), alSym("i64"), 0}, []any{alSym("ts"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("b"), 6},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("bt"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												[]any{alSym("sym-addr"), "acr_old_bkt_ns"},
												[]any{alSym("shl"), alSym("b"), 3},
											},
										},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("bt"), 0},
									[]any{
										alSym("!="),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{
												alSym("i64->ptr"),
												[]any{
													alSym("+"),
													[]any{alSym("sym-addr"), "acr_old_pool_cnt"},
													[]any{alSym("shl"), alSym("b"), 3},
												},
											},
											0,
										},
										0,
									},
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("ts"), 0},
										[]any{alSym("<"), alSym("bt"), alSym("ts")},
									},
								},
								[]any{alSym("set!"), alSym("ts"), alSym("bt")},
							},
						},
						[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("ts"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
							[]any{
								alSym("due"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("ts"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("bytes"), []any{alSym("call"), "rt_acr_old_warm_cap"}},
										11000000,
										251000000,
									},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("due"), alSym("now")},
								alSym("due"),
								[]any{alSym("+"), alSym("now"), 10000000},
							},
						},
					},
				},
			},
		},
	}
}

// Emit the no-TC shutdown drain of the old-gen slab pool (for --acr --lib 0-byte teardown).
func xaAcrRtOldPoolDrain() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_old_pool_drain",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("lp"), alSym("i64"), []any{alSym("sym-addr"), "acr_old_pool_lock"}},
					[]any{alSym("fbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_old_pool_free"}},
					[]any{alSym("cbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_old_pool_cnt"}},
					[]any{alSym("hds"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
					[]any{alSym("b"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lp")}, 0, 1},
						0,
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lp")}, 0},
							0,
						},
						[]any{alSym("spin-hint")},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 6},
					[]any{
						alSym("storex"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("hds")},
						alSym("b"),
						8,
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fbase"), []any{alSym("shl"), alSym("b"), 3}}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fbase"), []any{alSym("shl"), alSym("b"), 3}}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cbase"), []any{alSym("shl"), alSym("b"), 3}}},
						0,
						0,
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("sym-addr"), "acr_old_bkt_seen"},
								[]any{alSym("shl"), alSym("b"), 3},
							},
						},
						0,
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_old_bkt_act"},
									[]any{alSym("shl"), alSym("b"), 3},
								},
							},
							0,
						},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("sym-addr"), "acr_old_bkt_ns"},
								[]any{alSym("shl"), alSym("b"), 3},
							},
						},
						0,
						0,
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_bytes"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_cap"}},
					0,
					-1,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_hits"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_misses"}},
					0,
					0,
				},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lp")}, 0, 0},
				[]any{alSym("set!"), alSym("b"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 6},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hds")}, alSym("b"), 8, 0},
							},
							[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 65536, alSym("b")}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("cur"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nx"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
								},
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("sz")},
								[]any{alSym("set!"), alSym("cur"), alSym("nx")},
							},
						},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Emit heap evacuation before a receiver detaches its parked stack.
// local
func xaAcrRtAbiParkEvac() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_park_snap_bytes",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("nnz0"), alSym("i64"), []any{alSym("call"), "rt_acr_snap_nnz", alSym("tc")}},
					[]any{
						alSym("sc_drop"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122944}},
									0,
								},
								0,
							},
							[]any{
								alSym("+"),
								1,
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122952}},
											0,
										},
										0,
									},
									1,
									0,
								},
							},
							0,
						},
					},
					[]any{
						alSym("b0"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									16,
									[]any{alSym("shl"), []any{alSym("+"), []any{alSym("-"), alSym("nnz0"), alSym("sc_drop")}, 2}, 3},
								},
								15,
							},
							-16,
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<"), alSym("b0"), 32}, 32, alSym("b0")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_park_evac",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("act"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 248},
							0,
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_enabled"}},
							0,
						},
						0,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("<="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_attached"}},
							0,
						},
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
							0,
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("stk"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40},
						},
						[]any{
							alSym("ssz"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 48},
						},
						[]any{
							alSym("top"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("stk"), alSym("ssz")}, 2560},
						},
						[]any{alSym("cns"), alSym("i64"), []any{alSym("+"), alSym("top"), 896}},
						[]any{
							alSym("nsz"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_bytes"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("stk"), 0},
							[]any{alSym("=="), alSym("tc"), []any{alSym("+"), alSym("stk"), alSym("ssz")}},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 168},
								0,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
								2,
							},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_tc_clean", alSym("tc")}, 0},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 120},
								[]any{alSym("+"), alSym("cns"), alSym("nsz")},
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 136},
								512,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 64},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 96},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 280},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 480},
								0,
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
									0,
								},
								0,
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
									0,
								},
								0,
							},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 344},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 352},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 360},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 376},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 384},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 392},
								0,
							},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sv"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122920}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), alSym("sv"), alSym("stk")},
								[]any{alSym("u>"), []any{alSym("+"), alSym("sv"), 48}, alSym("top")},
							},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 0},
									0,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 8},
									0,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 16},
									0,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 24},
									0,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 32},
									0,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 40},
									0,
								},
							},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("nursery-start")}, alSym("cns")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("<="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_grown"}},
										0,
									},
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_budget"}},
										0,
									},
								},
								[]any{alSym("ret")},
							},
							[]any{alSym("call-void"), "rt_acr_nursery_unspill", alSym("cns"), alSym("nsz")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("nursery-start")}, alSym("cns")},
							[]any{
								alSym("!="),
								[]any{alSym("tc-load"), alSym("nursery-end")},
								[]any{alSym("+"), alSym("cns"), alSym("nsz")},
							},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("used"), alSym("i64"), []any{alSym("-"), []any{alSym("hp-get")}, alSym("cns")}},
							[]any{alSym("fpv"), alSym("i64"), []any{alSym("fp-get")}},
							[]any{
								alSym("os"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 40},
							},
							[]any{
								alSym("remcnt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 128},
							},
							[]any{
								alSym("nsz0"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 32},
							},
							[]any{
								alSym("sw_sz"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 144, 40},
							},
							[]any{alSym("tmp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1024}}},
							[]any{alSym("hlen"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("used"), 0},
								[]any{alSym(">"), alSym("used"), alSym("nsz")},
								[]any{alSym("u<="), alSym("fpv"), alSym("stk")},
								[]any{alSym("u>="), alSym("fpv"), alSym("top")},
							},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym(">"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), 96, []any{alSym("-"), alSym("top"), alSym("fpv")}},
									alSym("sw_sz"),
								},
								2048,
							},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("os"), 0},
								[]any{
									alSym("!="),
									[]any{alSym("call"), "rt_acr_nursery_direct_p", alSym("tc"), alSym("cns"), alSym("used")},
									0,
								},
							},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("os"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym(">"), alSym("used"), 1024},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 104},
										0,
									},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 112},
										0,
									},
									[]any{alSym("!="), alSym("remcnt"), 0},
								},
								[]any{alSym("ret")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("u>"),
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56},
										alSym("used"),
									},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 48},
								},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym(">"), alSym("used"), 0}, []any{alSym("!="), alSym("remcnt"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("os"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 122904, 1},
									[]any{alSym("call-void"), "rt_gc_entry"},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 122904, 0},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("g0"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 144},
										},
										[]any{
											alSym("g1"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 152},
										},
										[]any{
											alSym("g2"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 160},
										},
										[]any{
											alSym("g3"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 168},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 40, alSym("tmp")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56, alSym("tmp")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("tc")},
										48,
										[]any{alSym("+"), alSym("tmp"), alSym("used")},
									},
									[]any{alSym("call-void"), "rt_gc_entry"},
									[]any{
										alSym("set!"),
										alSym("hlen"),
										[]any{
											alSym("-"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56},
											alSym("tmp"),
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 40, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 48, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 144, alSym("g0")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 152, alSym("g1")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 160, alSym("g2")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 168, alSym("g3")},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("soff"),
									alSym("i64"),
									[]any{alSym("+"), 64, []any{alSym("and"), []any{alSym("+"), alSym("hlen"), 15}, -16}},
								},
								[]any{
									alSym("stk_est"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), alSym("top"), alSym("fpv")}, alSym("sw_sz")},
								},
								[]any{
									alSym("hkey"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("shl"), alSym("stk_est"), 16}, alSym("hlen")},
								},
								[]any{alSym("hc"), alSym("i64"), []any{alSym("call"), "rt_acr_dimg_hint", alSym("hkey"), 32}},
								[]any{
									alSym("cls"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("hc"), 32},
										alSym("hc"),
										[]any{
											alSym("shr"),
											[]any{
												alSym("-"),
												[]any{
													alSym("+"),
													[]any{alSym("+"), alSym("soff"), []any{alSym("call"), "rt_acr_park_snap_bytes", alSym("tc")}},
													alSym("stk_est"),
												},
												1,
											},
											6,
										},
									},
								},
								[]any{
									alSym("blk"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("cls"), 31},
										[]any{alSym("call"), "rt_acr_cblk_alloc", alSym("cls")},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("blk"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("hlen"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("nb"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_acr_park_gc_move",
														alSym("tc"),
														alSym("cns"),
														alSym("nsz"),
														alSym("nsz0"),
														alSym("tmp"),
														alSym("hlen"),
														alSym("cns"),
														alSym("nsz"),
													},
												},
											},
											[]any{alSym("hp-set"), []any{alSym("+"), alSym("cns"), alSym("nb")}},
											[]any{alSym("hl-set"), []any{alSym("+"), alSym("cns"), alSym("nsz")}},
										},
									},
									[]any{alSym("ret")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("hlen"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("hlen"),
										[]any{
											alSym("call"),
											"rt_acr_park_gc_move",
											alSym("tc"),
											alSym("cns"),
											alSym("nsz"),
											alSym("nsz0"),
											alSym("tmp"),
											alSym("hlen"),
											[]any{alSym("+"), alSym("blk"), 64},
											alSym("hlen"),
										},
									},
									[]any{alSym("hp-set"), alSym("cns")},
									[]any{alSym("hl-set"), []any{alSym("+"), alSym("cns"), alSym("nsz")}},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, alSym("cls")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 8, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 16, alSym("hlen")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 24, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("blk")},
								56,
								[]any{
									alSym("or"),
									alSym("hkey"),
									[]any{alSym("if"), []any{alSym("<"), alSym("hc"), 32}, []any{alSym("shl"), 1, 40}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("hp-get")}, alSym("cns")},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 128},
										0,
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 24, 2},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 248, alSym("blk")},
						},
					},
				},
			},
		},
	}
}

// Emit parked heap restoration and deadline clock helpers.
// local
func xaAcrRtAbiParkRestore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_park_restore",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("act"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("blk"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 248},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("blk"), 0}, []any{alSym("ret")}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 16},
							},
							[]any{
								alSym("fl"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 24},
							},
							[]any{
								alSym("ns"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16},
							},
							[]any{
								alSym("ne"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 24},
							},
							[]any{
								alSym("nb"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("hlen"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("g0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 144},
									},
									[]any{
										alSym("g1"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 152},
									},
									[]any{
										alSym("g2"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 160},
									},
									[]any{
										alSym("g3"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 168},
									},
									[]any{
										alSym("nsz0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 32},
									},
									[]any{alSym("hb"), alSym("i64"), []any{alSym("+"), alSym("blk"), 64}},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 40, alSym("ns")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56, alSym("ns")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 48, alSym("ne")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16, alSym("hb")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("tc")},
									24,
									[]any{alSym("+"), alSym("hb"), alSym("hlen")},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 32, alSym("hlen")},
								[]any{alSym("hp-set"), []any{alSym("+"), alSym("hb"), alSym("hlen")}},
								[]any{alSym("hl-set"), []any{alSym("+"), alSym("hb"), alSym("hlen")}},
								[]any{alSym("call-void"), "rt_gc_entry"},
								[]any{
									alSym("set!"),
									alSym("nb"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16, alSym("ns")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 24, alSym("ne")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 32, alSym("nsz0")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 40, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 48, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 56, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 144, alSym("g0")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 152, alSym("g1")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 160, alSym("g2")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 168, alSym("g3")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym(">"), alSym("hlen"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("fl"), 2}, 0},
							},
							[]any{alSym("progn"), []any{alSym("hp-set"), alSym("nb")}, []any{alSym("hl-set"), alSym("ne")}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 248, 0},
						[]any{alSym("call-void"), "rt_acr_cblk_free", alSym("blk")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_clock_now",
			[]any{[]any{alSym("stc"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym(">"),
						alSym("now"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
						0,
						alSym("now"),
					},
				},
				[]any{alSym("ret"), alSym("now")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dl_after",
			[]any{[]any{alSym("now"), alSym("i64")}, []any{alSym("rel_ns"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), 1}},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("rel_ns"), []any{alSym("-"), 9223372036854775807, alSym("now")}},
				[]any{alSym("ret"), 9223372036854775807},
			},
			[]any{alSym("ret"), []any{alSym("+"), alSym("now"), alSym("rel_ns")}},
		},
	}
}

// Emit parked deadline queue and timer arming routines.
// local
func xaAcrRtAbiParkTimers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_park_timer_locked",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("act"), alSym("i64")},
				[]any{alSym("park_dl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("park_dl"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("act")},
						128,
						alSym("park_dl"),
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 144},
							0,
						},
						[]any{
							alSym("ret"),
							[]any{alSym("call"), "rt_acr_timer_insert_locked", alSym("w"), alSym("act"), alSym("park_dl")},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_acr_timer_update_locked",
						alSym("w"),
						alSym("act"),
						alSym("park_dl"),
					},
					[]any{alSym("ret"), 1},
				},
			},
			[]any{alSym("call-void"), "rt_acr_timer_remove_locked", alSym("w"), alSym("act")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, 0},
			[]any{alSym("if"), []any{alSym(">"), alSym("park_dl"), -2}, []any{alSym("ret"), 1}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("stc"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126472}},
							0,
						},
					},
					[]any{alSym("rel"), alSym("i64"), []any{alSym("-"), -2, alSym("park_dl")}},
					[]any{
						alSym("tk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), 32},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("dl"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_dl_after",
									[]any{alSym("call"), "rt_acr_clock_now", alSym("stc")},
									alSym("rel"),
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, alSym("dl")},
						[]any{
							alSym("ret"),
							[]any{alSym("call"), "rt_acr_timer_insert_locked", alSym("w"), alSym("act"), alSym("dl")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("e"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("stc"), 126488}, []any{alSym("shl"), alSym("n"), 5}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, -2},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126480}},
							0,
							alSym("tk"),
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0, alSym("act")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("e")},
						8,
						[]any{alSym("call"), "rt_acr_park_key", alSym("act")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 16, alSym("rel")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24, alSym("tk")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126472}},
						0,
						[]any{alSym("+"), alSym("n"), 1},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_park_key",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("or"),
					[]any{
						alSym("shl"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 0},
						32,
					},
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 120},
						4294967295,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_arm_pending_locked",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("stc"), alSym("i64")},
				[]any{alSym("tk"), alSym("i64")},
				[]any{alSym("all_p"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126472}},
							0,
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("kept"), alSym("i64"), 0},
					[]any{alSym("now"), alSym("i64"), 0},
					[]any{alSym("requeued"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("e"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("stc"), 126488}, []any{alSym("shl"), alSym("i"), 5}},
							},
							[]any{
								alSym("act"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16},
									4,
								},
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_acr_park_key", alSym("act")},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 8},
								},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 8},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
								},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128},
									-2,
								},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 144},
									0,
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("all_p"), 0},
									[]any{
										alSym(">="),
										[]any{
											alSym("-"),
											alSym("tk"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("e"), 24}},
												0,
											},
										},
										2,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("now"), 0},
										[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_clock_now", alSym("stc")}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("dl"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_acr_dl_after",
													alSym("now"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 16},
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, alSym("dl")},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("call"), "rt_acr_timer_insert_locked", alSym("w"), alSym("act"), alSym("dl")},
												0,
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16, 0},
												[]any{alSym("fence")},
												[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, 0},
												[]any{alSym("call-void"), "rt_acr_runq_push_locked", alSym("w"), alSym("act")},
												[]any{alSym("set!"), alSym("requeued"), 1},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ke"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{alSym("+"), alSym("stc"), 126488},
												[]any{alSym("shl"), alSym("kept"), 5},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ke"), alSym("e")},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ke")}, 0, alSym("act")},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ke")},
												8,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 8},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ke")},
												16,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 16},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ke")},
												24,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24},
											},
										},
									},
									[]any{alSym("set!"), alSym("kept"), []any{alSym("+"), alSym("kept"), 1}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126472}},
					0,
					alSym("kept"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("kept"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126480}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126512}},
							0,
						},
					},
				},
				[]any{alSym("ret"), alSym("requeued"), alSym("now")},
			},
		},
	}
}

// Build the empty-mailbox park and timeout branch.
// local
func xaAcrRtAbiMailboxEmpty() any {
	return []any{
		alSym("if"),
		[]any{alSym("=="), alSym("m"), 0},
		[]any{
			alSym("progn"),
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("is_green"), 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_mlane_take_locked", alSym("act")}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
						[]any{alSym("continue")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("skip_lk"), 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("is_green"), 0},
						[]any{alSym("=="), alSym("dl_ns"), -1},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_try_recv_handoff", alSym("act")}, 0},
						[]any{alSym("continue")},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mlk")}, 0, 0},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("dl_ns"), 0}, []any{alSym("ret"), []any{nil}, 0}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now"), alSym("i64"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_green"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("dl_ns"), -1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("stc"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
													0,
												},
												48,
											},
										},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("is_green"), 2},
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128},
										-1,
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, 0},
									[]any{alSym("ret"), []any{nil}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("dl_ns"), -1},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("is_green"), 2},
									[]any{
										alSym("set!"),
										alSym("dl_ns"),
										[]any{
											alSym("call"),
											"rt_acr_dl_after",
											[]any{alSym("call"), "rt_acr_clock_now", alSym("stc")},
											[]any{alSym("-"), -2, alSym("dl_ns")},
										},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym(">="),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
												0,
											},
											alSym("dl_ns"),
										},
										[]any{alSym("ret"), []any{nil}, 0},
									},
									[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_clock_now", alSym("stc")}},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("<"), alSym("now"), 0},
											[]any{alSym(">="), alSym("now"), alSym("dl_ns")},
										},
										[]any{alSym("ret"), []any{nil}, 0},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("dl_ns"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_now_ns"}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("now"), 0},
									[]any{alSym(">="), alSym("now"), alSym("dl_ns")},
								},
								[]any{alSym("ret"), []any{nil}, 0},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_green"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122896}},
									0,
								},
							},
							[]any{
								alSym("sched_rsp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 40},
							},
							[]any{
								alSym("sched_tc"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
									0,
								},
								0,
							},
							[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym(">"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_attached"}},
									0,
								},
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
									0,
								},
							},
							[]any{alSym("call-void"), "rt_acr_park_evac"},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122928}},
							0,
							6,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122936}},
							0,
							alSym("dl_ns"),
						},
						[]any{
							alSym("call-void"),
							"rt_acr_ctx_switch",
							[]any{alSym("+"), alSym("act"), 24},
							alSym("sched_rsp"),
							alSym("sched_tc"),
						},
						[]any{alSym("call-void"), "rt_acr_finish_handoff"},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 248},
								0,
							},
							[]any{alSym("call-void"), "rt_acr_park_restore"},
						},
						[]any{alSym("set!"), alSym("tc0"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("set!"), alSym("is_green"), 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_sim_release"},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("sp"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("sp"), 4096},
									[]any{
										alSym("=="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 168},
										0,
									},
									[]any{
										alSym("=="),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_mlane_head"}},
											0,
										},
										0,
									},
									[]any{
										alSym("=="),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_mlane_ovf"}},
											0,
										},
										0,
									},
								},
								[]any{alSym("spin-hint")},
								[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("sp"), 4096},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("<"), alSym("dl_ns"), 0},
											[]any{alSym(">="), []any{alSym("-"), alSym("dl_ns"), alSym("now")}, 50000000},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_acr_msg_pool_trim_idle", 0, 0, 0, -1},
											[]any{alSym("call-void"), "rt_acr_old_pool_trim_idle", 0, 0, 0, -1},
										},
									},
									[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 120, 1},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{
												alSym("=="),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_mlane_head"}},
													0,
												},
												0,
											},
											[]any{
												alSym("=="),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_mlane_ovf"}},
													0,
												},
												0,
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("dl_ns"), 0},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("dl_ns"), alSym("now")}},
													[]any{alSym("sec"), alSym("i64"), []any{alSym("udiv"), alSym("rem"), 1000000000}},
													[]any{
														alSym("nsec"),
														alSym("i64"),
														[]any{alSym("-"), alSym("rem"), []any{alSym("*"), alSym("sec"), 1000000000}},
													},
													[]any{alSym("tsp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ts_i")}},
												},
												[]any{alSym("store"), alSym("i64"), alSym("tsp"), 0, alSym("sec")},
												[]any{alSym("store"), alSym("i64"), alSym("tsp"), 8, alSym("nsec")},
												[]any{
													alSym("sys-void"),
													alSym("futex"),
													[]any{alSym("+"), alSym("act"), 152},
													128,
													alSym("mseq"),
													alSym("ts_i"),
													0,
													0,
												},
											},
											[]any{
												alSym("sys-void"),
												alSym("futex"),
												[]any{alSym("+"), alSym("act"), 152},
												128,
												alSym("mseq"),
												0,
												0,
												0,
											},
										},
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 120, 0},
								},
							},
						},
					},
				},
			},
			[]any{alSym("continue")},
		},
	}
}

// Build the lock-free private mailbox batch pop (4 KiB immediate page or odd-tagged glane chain).
// local
func xaAcrRtAbiMailboxPopBatch() any {
	return alQuasiquote(alList(alSym("progn"), alUnquote(xaAcrLinksRecvPbatchForm(true)), alList(alSym("let"), alList(alList(alSym("sp"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("sp"), 0), alList(alSym("=="), alList(alSym("and"), alSym("sp"), 1), 0)), alList(alSym("let*"), alList(alList(alSym("ri"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 24)), alList(alSym("word"), alSym("i64"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), alSym("ri"), 8, 40)), alList(alSym("next_i"), alSym("i64"), alList(alSym("+"), alSym("ri"), 1)), alList(alSym("p_car"), alSym("i64"), 0), alList(alSym("p_cdr"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("=="), alSym("word"), 4), alList(alSym("progn"), alList(alSym("set!"), alSym("p_car"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), alList(alSym("+"), alSym("ri"), 1), 8, 40)), alList(alSym("set!"), alSym("p_cdr"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), alList(alSym("+"), alSym("ri"), 2), 8, 40)), alList(alSym("set!"), alSym("next_i"), alList(alSym("+"), alSym("ri"), 3)))), alList(alSym("if"), alList(alSym("<"), alSym("next_i"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 32)), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 24, alSym("next_i")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224), 1))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232, 0), alList(alSym("call-void"), "rt_acr_msg_free", alSym("sp")))), alList(alSym("if"), alList(alSym("=="), alSym("word"), 4), alList(alSym("let"), alList(alList(alSym("vc"), alSym("val"), alList(alSym("if"), alList(alSym("=="), alSym("p_car"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("p_car")))), alList(alSym("vd"), alSym("val"), alList(alSym("if"), alList(alSym("=="), alSym("p_cdr"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("p_cdr"))))), alList(alSym("ret"), alList(alSym("call"), "rt_b_cons", alSym("vc"), alSym("vd")), 1))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word")), 1)), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word"))), 1))))))
}

// Emit the non-parking wire-decode unwind helper for detached ACR mailbox nodes.
// Allocating the 1-slot unwind entry in its own frame guarantees the slot lives on the current
// stack even when rt_acr_recv_mbox_impl previously parked and relocated its green-actor stack.
// local
func xaAcrRtAbiRecvDecodeWire() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_recv_decode_wire",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("slot"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("tcr"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("slot")},
					0,
					[]any{alSym("or"), alSym("m"), 1},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69656}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69664}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69672}},
					0,
					alSym("slot"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69680}},
					0,
					1,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69688}},
					0,
					0,
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("mv"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
					[]any{alSym("call"), "rt_wire_decode", alSym("m")},
					[]any{alSym("call"), "rt_w2p_pool_rec_clear"},
					[]any{alSym("call-void"), "rt_acr_msg_free", alSym("m")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tc1"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69720}},
									0,
								},
								0,
							},
							[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc1")},
						},
					},
					[]any{alSym("ret"), alSym("mv"), alSym("ok")},
				},
			},
		},
	}
}

// Assemble the mailbox receive loop with its original lock and retry scopes.
// local
func xaAcrRtAbiMailboxRecv() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_recv_mbox_impl", alList(alList(alSym("dl_ns"), alSym("i64"))), alSym("->"), alList(alSym("val"), alSym("i64")), alList(alSym("let"), alList(alList(alSym("tc0"), alSym("i64"), alList(alSym("tc-load"), alSym("base")))), alList(alSym("let*"), alList(alList(alSym("act0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc0"), 122888)), 0)), alList(alSym("is_green"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("act0"), 0), 1, 0)), alList(alSym("act"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("act0"), 0), alSym("act0"), alList(alSym("call"), "rt_acr_current_actor"))), alList(alSym("ts_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 16)))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("is_green"), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 2)), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_killed")), alList(alSym("ret"), alList(nil), 0))), alList(alSym("if"), alList(alSym("!="), alSym("is_green"), 0), alList(alSym("let"), alList(alList(alSym("hw"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc0"), 122960)), 0))), alList(alSym("if"), alList(alSym("!="), alSym("hw"), 0), alList(alSym("let"), alList(alList(alSym("word"), alSym("i64"), alList(alSym("xor"), alSym("hw"), 3))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc0"), 122960)), 0, 0), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 0), alList(alSym("ret"), alList(alSym("i64->val"), alSym("word")), 1)), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word")), 1)), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word"))), 1))))), alUnquote(xaAcrRtAbiMailboxPopBatch()), alList(alSym("if"), alList(alSym("=="), alSym("is_green"), 0), alList(alSym("let-mv"), alList(alList(alSym("lw"), alSym("i64")), alList(alSym("lok"), alSym("i64"))), alList(alSym("call"), "rt_acr_mlane_pop", alSym("act")), alList(alSym("if"), alList(alSym("!="), alSym("lok"), 0), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("lw"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("lw"))), 1)))), alList(alSym("let"), alList(alList(alSym("mlk"), alSym("i64"), alList(alSym("+"), alSym("act"), 64)), alList(alSym("m"), alSym("i64"), 0), alList(alSym("mseq"), alSym("i64"), 0), alList(alSym("skip_lk"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("is_green"), 0), alList(alSym("!="), alSym("dl_ns"), 0), alList(alSym(">"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tc_attached")), 0), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tc_eff_cap")), 0)), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 200), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 72), 0), alList(alSym("=="), alList(alSym("shr"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 152), 48), 0)), alList(alSym("set!"), alSym("skip_lk"), 1)), alList(alSym("if"), alList(alSym("=="), alSym("skip_lk"), 0), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("mlk"))), alList(alSym("let"), alList(alList(alSym("inline_word"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 200))), alList(alSym("if"), alList(alSym("!="), alSym("inline_word"), 0), alList(alSym("let"), alList(alList(alSym("word"), alSym("i64"), alList(alSym("xor"), alSym("inline_word"), 3))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 200, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168), 1)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 0), alList(alSym("ret"), alList(alSym("i64->val"), alSym("word")), 1)), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word")), 1)), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word"))), 1)))), alList(alSym("set!"), alSym("m"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 72)), alList(alSym("if"), alList(alSym("!="), alSym("m"), 0), alList(alSym("let"), alList(alList(alSym("detach"), alSym("i64"), 1), alList(alSym("immediate"), alSym("i64"), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), 16), alList(alSym("shl"), 1, 59))), alList(alSym("word"), alSym("i64"), 0), alList(alSym("p_car"), alSym("i64"), 0), alList(alSym("p_cdr"), alSym("i64"), 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168), 1)), alList(alSym("if"), alList(alSym("!="), alSym("immediate"), 0), alList(alSym("let*"), alList(alList(alSym("ri"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), 24)), alList(alSym("next_i"), alSym("i64"), alList(alSym("+"), alSym("ri"), 1))), alList(alSym("set!"), alSym("word"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), alSym("ri"), 8, 40)), alList(alSym("if"), alList(alSym("=="), alSym("word"), 4), alList(alSym("progn"), alList(alSym("set!"), alSym("p_car"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), alList(alSym("+"), alSym("ri"), 1), 8, 40)), alList(alSym("set!"), alSym("p_cdr"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), alList(alSym("+"), alSym("ri"), 2), 8, 40)), alList(alSym("set!"), alSym("next_i"), alList(alSym("+"), alSym("ri"), 3)))), alList(alSym("if"), alList(alSym("<"), alSym("next_i"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), 32)), alList(alSym("let"), alList(alList(alSym("end"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), 32)), alList(alSym("j"), alSym("i64"), alSym("next_i")), alList(alSym("k"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("<"), alSym("j"), alSym("end")), alList(alSym("set!"), alSym("j"), alList(alSym("+"), alSym("j"), alList(alSym("if"), alList(alSym("=="), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), alSym("j"), 8, 40), 4), 3, 1))), alList(alSym("set!"), alSym("k"), alList(alSym("+"), alSym("k"), 1))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168), alSym("k"))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224, alSym("k")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), 24, alSym("next_i")), alList(alSym("set!"), alSym("detach"), 2))))), alList(alSym("if"), alList(alSym("!="), alSym("detach"), 0), alList(alSym("let"), alList(alList(alSym("nxt"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 72, alSym("nxt")), alList(alSym("if"), alList(alSym("=="), alSym("nxt"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 80, 0)))), alList(alSym("if"), alList(alSym("!="), alSym("immediate"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("if"), alList(alSym("=="), alSym("detach"), 2), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232, alSym("m"))), alList(alSym("if"), alList(alSym("=="), alSym("detach"), 1), alList(alSym("call-void"), "rt_acr_msg_free", alSym("m"))), alList(alSym("if"), alList(alSym("=="), alSym("word"), 4), alList(alSym("let"), alList(alList(alSym("vc"), alSym("val"), alList(alSym("if"), alList(alSym("=="), alSym("p_car"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("p_car")))), alList(alSym("vd"), alSym("val"), alList(alSym("if"), alList(alSym("=="), alSym("p_cdr"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("p_cdr"))))), alList(alSym("ret"), alList(alSym("call"), "rt_b_cons", alSym("vc"), alSym("vd")), 1))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word")), 1)), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word"))), 1)))), alList(alSym("if"), alList(alSym("!="), alSym("is_green"), 0), alList(alSym("let"), alList(alList(alSym("gh"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 152))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alList(alSym("shr"), alSym("gh"), 48), 0), alList(alSym("=="), alList(alSym("and"), alSym("gh"), 1), 0)), alList(alSym("let"), alList(alList(alSym("c"), alSym("i64"), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 152, 2))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("let"), alList(alList(alSym("cnt"), alSym("i64"), alList(alSym("shr"), alSym("c"), 48)), alList(alSym("f"), alSym("i64"), alList(alSym("call"), "rt_acr_mlane_reverse", alList(alSym("and"), alSym("c"), 281474976710652)))), alList(alSym("if"), alList(alSym("!="), alSym("f"), 0), alList(alSym("let"), alList(alList(alSym("word"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("f")), 8)), alList(alSym("nx"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("f")), 0))), alList(alSym("if"), alList(alSym("!="), alSym("nx"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224, alList(alSym("-"), alSym("cnt"), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232, alList(alSym("or"), alSym("nx"), 1)))), alList(alSym("call-void"), "rt_acr_mlane_ret_one", alSym("f")), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 0), alList(alSym("ret"), alList(alSym("i64->val"), alSym("word")), 1)), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word")), 1)), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word"))), 1))), alList(alSym("continue")))))), alList(alSym("set!"), alSym("mseq"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 152)))))), alUnquote(xaAcrRtAbiMailboxEmpty()), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("m")), 16), alList(alSym("shl"), 1, 57)), 0), alList(alSym("let"), alList(alList(alSym("av"), alSym("val"), alList(alSym("call"), "rt_acr_mv_adopt", alSym("m")))), alList(alSym("ret"), alSym("av"), 1))), alList(alSym("let-mv"), alList(alList(alSym("mv"), alSym("val")), alList(alSym("ok"), alSym("i64"))), alList(alSym("call"), "rt_acr_recv_decode_wire", alSym("m")), alList(alSym("if"), alList(alSym("!="), alSym("ok"), 0), alList(alSym("ret"), alSym("mv"), 1))))), alList(alSym("ret"), alList(nil), 0))))))
}

// Emit the current actor PID builtin.
// local
func xaAcrRtAbiSelf() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_self",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{
						alSym("nid"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
							0,
						},
					},
					[]any{
						alSym("lid"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 0},
							4294967295,
						},
					},
					[]any{
						alSym("raw"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shl"), alSym("nid"), 32}, alSym("lid")},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, 4168},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("raw")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
	}
}

// Emit a process-wide correlation reference allocator that saturates rather than recycling ids.
// local
func xaAcrRtAbiMakeRef() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_make_ref",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("word"), alSym("i64"), []any{alSym("sym-addr"), "acr_next_ref"}},
					[]any{
						alSym("next"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("word")}, 0},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), alSym("next"), 1152921504606846975},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
						[]any{
							alSym("cas"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("word")},
							0,
							alSym("next"),
							[]any{alSym("+"), alSym("next"), 1},
						},
						[]any{
							alSym("if"),
							alSym("ok"),
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("next"), 3}}},
						},
						[]any{alSym("set!"), alSym("next"), alSym("old")},
					},
				},
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_ref_ovf"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
	}
}

// Build descriptor initialization, publication, and failure cleanup.
// local
func xaAcrRtAbiSpawnPublish() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{alSym("c_fn"), alSym("val"), alSym("fn_keep")},
			[]any{alSym("cap_b"), alSym("i64"), 0},
			[]any{alSym("cap_bump"), alSym("i64"), 0},
			[]any{alSym("cap_e"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("slab"), 0}, []any{alSym("!="), alSym("tc"), 0}},
			[]any{
				alSym("let-mv"),
				[]any{
					[]any{alSym("cf"), alSym("val")},
					[]any{alSym("cb"), alSym("i64")},
					[]any{alSym("cbump"), alSym("i64")},
					[]any{alSym("ce"), alSym("i64")},
				},
				[]any{alSym("call"), "rt_acr_copy_capture", alSym("fn_keep"), alSym("tc")},
				[]any{alSym("set!"), alSym("c_fn"), alSym("cf")},
				[]any{alSym("set!"), alSym("cap_b"), alSym("cb")},
				[]any{alSym("set!"), alSym("cap_bump"), alSym("cbump")},
				[]any{alSym("set!"), alSym("cap_e"), alSym("ce")},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("act"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("cap_b"), 0},
						0,
						[]any{alSym("call"), "rt_acr_desc_alloc"},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("act"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("tc"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_sbin_release_all_tc", alSym("tc"), 1},
							[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
							[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
							[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("slab"), 0},
								[]any{alSym("call-void"), "rt_acr_tc_put", alSym("tc")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("cap_b"), 0},
						[]any{
							alSym("call-void"),
							"rt_acr_cap_release",
							alSym("cap_b"),
							[]any{alSym("-"), alSym("cap_e"), alSym("cap_b")},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_acr_free_actor_region",
						alSym("stk"),
						alSym("tc"),
						alSym("ns0"),
						alSym("rb0"),
						alSym("stk_bytes"),
					},
					[]any{
						alSym("xadd"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
						0,
						-1,
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("amsg"), 15},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("cap_b"), 0},
							[]any{alSym("!="), alSym("cap_b"), -3},
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_cap_err"}},
						[]any{alSym("call-void"), "rt_gc_oom"},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("cap_b"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}}},
					[]any{alSym("store"), alSym("i64"), alSym("tp"), 40, alSym("cap_b")},
					[]any{alSym("store"), alSym("i64"), alSym("tp"), 48, alSym("cap_e")},
					[]any{alSym("store"), alSym("i64"), alSym("tp"), 56, alSym("cap_bump")},
					[]any{alSym("store"), alSym("i64"), alSym("tp"), 64, 0},
					[]any{alSym("store"), alSym("i64"), alSym("tp"), 72, 0},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("amsg"), 15},
				[]any{alSym("set!"), alSym("amsg"), []any{alSym("call"), "rt_acr_sarg_compact", alSym("amsg")}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}}},
				[]any{alSym("store"), alSym("i64"), alSym("ap"), 0, alSym("lid")},
				[]any{alSym("store"), alSym("i64"), alSym("ap"), 8, alSym("widx")},
				[]any{alSym("store"), alSym("i64"), alSym("ap"), 16, 0},
				[]any{alSym("store"), alSym("i64"), alSym("ap"), 32, alSym("tc")},
				[]any{alSym("store"), alSym("i64"), alSym("ap"), 40, alSym("stk")},
				[]any{alSym("store"), alSym("i64"), alSym("ap"), 48, alSym("stk_bytes")},
				[]any{alSym("store-rel"), alSym("i64"), alSym("ap"), 88, 1},
				[]any{alSym("store"), alSym("val"), alSym("ap"), 104, alSym("c_fn")},
				[]any{alSym("store"), alSym("i64"), alSym("ap"), 112, alSym("amsg")},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("amsg"), 0},
						[]any{alSym("u<="), alSym("amsg"), 15},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 224, alSym("sw0")},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 232, alSym("sw1")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("slab"), 0},
					[]any{alSym("store"), alSym("i64"), alSym("ap"), 24, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("srsp"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_init_tc", alSym("act"), alSym("w"), alSym("ns0"), alSym("rb0")},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 24, alSym("srsp")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("cur_w"), 0},
					[]any{alSym("=="), alSym("w"), alSym("cur_w")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("old_cached"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 104},
						},
					},
					[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 208, 1},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 104, alSym("act")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 112, alSym("lid")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("old_cached"), 0},
						[]any{alSym("call-void"), "rt_acr_desc_release", alSym("old_cached")},
					},
				},
			},
			[]any{alSym("call-void"), "rt_acr_tbl_insert", alSym("act")},
			[]any{alSym("call-void"), "rt_acr_spawn_enqueue", alSym("w"), alSym("cur_w"), alSym("act")},
			[]any{alSym("ret"), alSym("pid_val")},
		},
	}
}

// Emit worker-local live-actor credit reservation, cold reclaim, and sticky peer placement helpers for rt_acr_spawn.
// local
func xaAcrRtAbiSpawnHelpers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_live_reclaim_all",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
							0,
						},
					},
					[]any{
						alSym("warr"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_workers_ptr"}},
							0,
						},
					},
					[]any{
						alSym("lp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
					},
					[]any{alSym("tot"), alSym("i64"), 0},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("warr"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("nw")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("stc"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("k"), 192}}},
									48,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("stc"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("tk"),
										alSym("i64"),
										[]any{
											alSym("xchg"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127592}},
											0,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tk"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("xadd"), alSym("i64"), alSym("lp"), 0, []any{alSym("-"), 0, alSym("tk")}},
										[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("tk")}},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("tot"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tc_c"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_cache"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("<="),
									[]any{alSym("load"), alSym("i64"), alSym("lp"), 0},
									[]any{alSym("shr"), alSym("tc_c"), 1},
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
										0,
									},
									alSym("tc_c"),
								},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
								0,
								alSym("tc_c"),
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("tot")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_live_take",
			[]any{[]any{alSym("cur_w"), alSym("i64")}, []any{alSym("max_l"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("cur_w"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 48},
										127592,
									},
								},
							},
							[]any{alSym("cr"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("cp"), 0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("cr"), 0},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{
									alSym("cas"),
									alSym("i64"),
									alSym("cp"),
									0,
									alSym("cr"),
									[]any{alSym("-"), alSym("cr"), 1},
								},
								[]any{
									alSym("if"),
									alSym("ok"),
									[]any{
										alSym("let"),
										[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lp"), 0}}},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("v"), alSym("max_l")},
												alSym("v"),
												[]any{alSym("-"), alSym("max_l"), 1},
											},
										},
									},
									[]any{alSym("set!"), alSym("cr"), alSym("seen")},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur0"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("lp"), 0}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("cur0"), 256},
									[]any{alSym(">="), alSym("max_l"), 1024},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("nw_l"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
												0,
											},
										},
										[]any{alSym("guard"), alSym("i64"), []any{alSym("*"), alSym("nw_l"), 96}},
										[]any{
											alSym("efl"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("nw_l"), 32},
												[]any{alSym("shl"), alSym("nw_l"), 1},
												64,
											},
										},
									},
									[]any{
										alSym("while"),
										[]any{
											alSym("and"),
											[]any{alSym(">"), alSym("cur0"), 256},
											[]any{alSym(">"), []any{alSym("-"), alSym("max_l"), alSym("cur0")}, alSym("guard")},
											[]any{alSym("<="), []any{alSym("+"), alSym("cur0"), 32}, alSym("max_l")},
										},
										[]any{
											alSym("let-mv"),
											[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
											[]any{
												alSym("cas"),
												alSym("i64"),
												alSym("lp"),
												0,
												alSym("cur0"),
												[]any{alSym("+"), alSym("cur0"), 32},
											},
											[]any{
												alSym("if"),
												alSym("ok"),
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("tc_c"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_cache"}},
																0,
															},
														},
													},
													[]any{alSym("xadd"), alSym("i64"), alSym("cp"), 0, 31},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym(">"), alSym("tc_c"), alSym("efl")},
															[]any{alSym(">"), []any{alSym("+"), alSym("cur0"), 32}, []any{alSym("+"), alSym("tc_c"), 128}},
															[]any{
																alSym(">"),
																[]any{
																	alSym("load"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
																	0,
																},
																alSym("efl"),
															},
														},
														[]any{
															alSym("store-rel"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
															0,
															alSym("efl"),
														},
													},
													[]any{alSym("ret"), alSym("cur0")},
												},
												[]any{alSym("set!"), alSym("cur0"), alSym("seen")},
											},
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("tc_c"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_cache"}},
								0,
							},
						},
						[]any{
							alSym("nw_s"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
								0,
							},
						},
						[]any{
							alSym("efl"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nw_s"), 32},
								[]any{alSym("shl"), alSym("nw_s"), 1},
								64,
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("lp"), 0}}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("cur"), alSym("max_l")},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										alSym("lp"),
										0,
										alSym("cur"),
										[]any{alSym("+"), alSym("cur"), 1},
									},
									[]any{
										alSym("if"),
										alSym("ok"),
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym(">"), alSym("cur"), []any{alSym("+"), alSym("tc_c"), 128}},
													[]any{alSym(">"), alSym("tc_c"), alSym("efl")},
													[]any{
														alSym(">"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
															0,
														},
														alSym("efl"),
													},
												},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
													0,
													alSym("efl"),
												},
											},
											[]any{alSym("ret"), alSym("cur")},
										},
										[]any{alSym("set!"), alSym("cur"), alSym("seen")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), []any{alSym("call"), "rt_acr_live_reclaim_all"}, 0},
									[]any{alSym(">="), []any{alSym("load-acq"), alSym("i64"), alSym("lp"), 0}, alSym("max_l")},
								},
								[]any{alSym("ret"), -1},
							},
						},
					},
				},
				[]any{alSym("ret"), -1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_live_put",
			[]any{[]any{alSym("stc"), alSym("i64")}, []any{alSym("flush_all"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127592}},
					},
					[]any{
						alSym("lp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("flush_all"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tk"), alSym("i64"), []any{alSym("xchg"), alSym("i64"), alSym("cp"), 0, 0}}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("tk"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("prev_r"),
										alSym("i64"),
										[]any{alSym("xadd"), alSym("i64"), alSym("lp"), 0, []any{alSym("-"), 0, alSym("tk")}},
									},
									[]any{
										alSym("tc_c"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_cache"}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("<="),
											[]any{alSym("-"), alSym("prev_r"), alSym("tk")},
											[]any{alSym("shr"), alSym("tc_c"), 1},
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
												0,
											},
											alSym("tc_c"),
										},
									},
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
										0,
										alSym("tc_c"),
									},
								},
							},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("max_l"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_max_live"}},
								0,
							},
						},
						[]any{
							alSym("guard"),
							alSym("i64"),
							[]any{
								alSym("*"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
									0,
								},
								96,
							},
						},
						[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lp"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("cp"), 0}, 0},
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("cur"), 256},
								[]any{alSym("<="), []any{alSym("-"), alSym("max_l"), alSym("cur")}, alSym("guard")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("prev_r"), alSym("i64"), []any{alSym("xadd"), alSym("i64"), alSym("lp"), 0, -1}},
								[]any{
									alSym("tc_c"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_cache"}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<="), []any{alSym("-"), alSym("prev_r"), 1}, []any{alSym("shr"), alSym("tc_c"), 1}},
									[]any{
										alSym("!="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
											0,
										},
										alSym("tc_c"),
									},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
									0,
									alSym("tc_c"),
								},
							},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cr"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("xadd"), alSym("i64"), alSym("cp"), 0, 1}, 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("max_l"), 1024},
								[]any{
									alSym("<="),
									[]any{alSym("-"), alSym("max_l"), []any{alSym("load"), alSym("i64"), alSym("lp"), 0}},
									alSym("guard"),
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tk"), alSym("i64"), []any{alSym("xchg"), alSym("i64"), alSym("cp"), 0, 0}}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tk"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("prev_r"),
												alSym("i64"),
												[]any{alSym("xadd"), alSym("i64"), alSym("lp"), 0, []any{alSym("-"), 0, alSym("tk")}},
											},
											[]any{
												alSym("tc_c"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_cache"}},
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{
													alSym("<="),
													[]any{alSym("-"), alSym("prev_r"), alSym("tk")},
													[]any{alSym("shr"), alSym("tc_c"), 1},
												},
												[]any{
													alSym("!="),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
														0,
													},
													alSym("tc_c"),
												},
											},
											[]any{
												alSym("store-rel"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
												0,
												alSym("tc_c"),
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("cr"), 64},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("_old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										alSym("cp"),
										0,
										alSym("cr"),
										[]any{alSym("-"), alSym("cr"), 32},
									},
									[]any{
										alSym("if"),
										alSym("ok"),
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("prev_r"), alSym("i64"), []any{alSym("xadd"), alSym("i64"), alSym("lp"), 0, -32}},
												[]any{
													alSym("tc_c"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_cache"}},
														0,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{
														alSym("<="),
														[]any{alSym("-"), alSym("prev_r"), 32},
														[]any{alSym("shr"), alSym("tc_c"), 1},
													},
													[]any{
														alSym("!="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
															0,
														},
														alSym("tc_c"),
													},
												},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
													0,
													alSym("tc_c"),
												},
											},
										},
									},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Emit sticky peer worker selection helper for deep green spawners (kept under 150 LOC per def-).
// local
func xaAcrRtAbiSpawnPick() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_spawn_pick_w",
			[]any{
				[]any{alSym("cur_w"), alSym("i64")},
				[]any{alSym("nw"), alSym("i64")},
				[]any{alSym("warr"), alSym("i64")},
				[]any{alSym("my_idx"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("moff"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("cur_w"), 0}, 152, 56},
					},
					[]any{alSym("s"), alSym("i64"), 0},
					[]any{alSym("rp"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("cur_w"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("rp"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 48},
								127568,
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rp")}, 0},
								},
								[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("st"), 15}},
								[]any{alSym("sw"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("st"), 4}, 255}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("rem"), 0},
									[]any{alSym("<"), alSym("sw"), alSym("nw")},
									[]any{alSym("!="), alSym("sw"), alSym("my_idx")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("rp")},
										0,
										[]any{alSym("-"), alSym("st"), 1},
									},
									[]any{alSym("ret"), alSym("sw")},
								},
							},
							[]any{alSym("set!"), alSym("s"), []any{alSym("shr"), alSym("st"), 12}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("s"),
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rr_seed"}},
							0,
							1,
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p2"),
							alSym("b1"),
							[]any{alSym("=="), []any{alSym("and"), alSym("nw"), []any{alSym("-"), alSym("nw"), 1}}, 0},
						},
						[]any{
							alSym("i1"),
							alSym("i64"),
							[]any{
								alSym("if"),
								alSym("p2"),
								[]any{alSym("and"), alSym("s"), []any{alSym("-"), alSym("nw"), 1}},
								[]any{alSym("urem"), alSym("s"), alSym("nw")},
							},
						},
						[]any{
							alSym("h"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("s"), 2654435761}, 16},
						},
						[]any{
							alSym("d"),
							alSym("i64"),
							[]any{alSym("+"), 1, []any{alSym("urem"), alSym("h"), []any{alSym("-"), alSym("nw"), 1}}},
						},
						[]any{
							alSym("i2"),
							alSym("i64"),
							[]any{
								alSym("if"),
								alSym("p2"),
								[]any{
									alSym("and"),
									[]any{alSym("+"), alSym("i1"), alSym("d")},
									[]any{alSym("-"), alSym("nw"), 1},
								},
								[]any{alSym("urem"), []any{alSym("+"), alSym("i1"), alSym("d")}, alSym("nw")},
							},
						},
						[]any{
							alSym("l1"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("i1"), 192}}},
								alSym("moff"),
							},
						},
						[]any{
							alSym("l2"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("i2"), 192}}},
								alSym("moff"),
							},
						},
						[]any{
							alSym("pick0"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<="), alSym("l1"), alSym("l2")}, alSym("i1"), alSym("i2")},
						},
						[]any{
							alSym("pick"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("cur_w"), 0},
									[]any{alSym("=="), alSym("pick0"), alSym("my_idx")},
								},
								[]any{
									alSym("if"),
									alSym("p2"),
									[]any{alSym("and"), []any{alSym("+"), alSym("pick0"), 1}, []any{alSym("-"), alSym("nw"), 1}},
									[]any{alSym("urem"), []any{alSym("+"), alSym("pick0"), 1}, alSym("nw")},
								},
								alSym("pick0"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("rp"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("rp")},
							0,
							[]any{
								alSym("or"),
								[]any{alSym("shl"), []any{alSym("+"), alSym("s"), 1}, 12},
								[]any{alSym("or"), []any{alSym("shl"), alSym("pick"), 4}, 15},
							},
						},
					},
					[]any{alSym("ret"), alSym("pick")},
				},
			},
		},
	}
}

// Assemble the actor spawn builtin with unchanged allocation and cleanup scopes.
// local
func xaAcrRtAbiSpawn() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_spawn", alList(alList(alSym("fn"), alSym("val")), alList(alSym("args"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("if"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 2), alList(alSym("progn"), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alList(alSym("tc-load"), alSym("caps-mask")), 32), 0), alList(alSym("tailcall"), "rt_w2p_sb_cap_err_val")), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_spawn_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("val->i64"), alSym("fn")), 7), 4), alList(alSym("progn"), alList(alSym("call-void"), "rt_err_notfn"), alList(alSym("ret"), alList(nil)))), alList(alSym("let"), alList(alList(alSym("cur"), alSym("i64"), alList(alSym("val->i64"), alSym("args")))), alList(alSym("while"), alList(alSym("=="), alList(alSym("and"), alSym("cur"), 7), 1), alList(alSym("set!"), alSym("cur"), alList(alSym("val->i64"), alList(alSym("load"), alSym("val"), alList(alSym("i64->ptr"), alList(alSym("-"), alSym("cur"), 1)), 16)))), alList(alSym("if"), alList(alSym("!="), alSym("cur"), 7), alList(alSym("progn"), alList(alSym("call-void"), "rt_err_expects", alList(alSym("data"), "acr_d_spawn_list"), alSym("cur")), alList(alSym("ret"), alList(nil))))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_ext_bytes_state")), 0), 2), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_ext_bytes_prescan_no_host", alList(alSym("val->i64"), alSym("fn"))), alList(alSym("call-void"), "rt_ext_bytes_prescan_no_host", alList(alSym("val->i64"), alSym("args"))))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_inited")), 0), 0), alList(alSym("call-void"), "rt_acr_ensure_sched")), alList(alSym("let*"), alList(alList(alSym("fn_keep"), alSym("val"), alSym("fn")), alList(alSym("args_keep"), alSym("val"), alSym("args")), alList(alSym("live0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0)), alList(alSym("lid"), alSym("i64"), alList(alSym("if"), alList(alSym(">"), alSym("live0"), 256), alList(alSym("call"), "rt_acr_alloc_lid"), alList(alSym("call"), "rt_w2p_alloc_local_id")))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("lid"), 0), alList(alSym("u>="), alSym("lid"), 4294967295)), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_id_ovf")), alList(alSym("ret"), alList(nil)))), alList(alSym("let*"), alList(alList(alSym("nid"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_node_id")), 0)), alList(alSym("raw_pid"), alSym("i64"), alList(alSym("or"), alList(alSym("shl"), alSym("nid"), 32), alList(alSym("and"), alSym("lid"), 4294967295))), alList(alSym("pid_p"), alSym("i64"), alList(alSym("call"), "rt_alloc", 16))), alList(alSym("if"), alList(alSym("=="), alSym("pid_p"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_gc_oom"), alList(alSym("ret"), alList(nil)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("pid_p")), 0, 4168), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("pid_p")), 8, alSym("raw_pid")), alList(alSym("let"), alList(alList(alSym("pid_val"), alSym("val"), alList(alSym("i64->val"), alList(alSym("or"), alSym("pid_p"), 5)))), alList(alSym("let-mv"), alList(alList(alSym("stag"), alSym("i64")), alList(alSym("sw0"), alSym("i64")), alList(alSym("sw1"), alSym("i64"))), alList(alSym("call"), "rt_acr_sarg_try_inline", alSym("args_keep")), alList(alSym("let*"), alList(alList(alSym("amsg"), alSym("i64"), alList(alSym("if"), alList(alSym(">="), alSym("stag"), 0), alSym("stag"), alList(alSym("call"), "rt_acr_wire_encode", alSym("args_keep"), 256))), alList(alSym("cur_w"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122896)), 0)), alList(alSym("max_l"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_max_live")), 0)), alList(alSym("prev_l"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("and"), alList(alSym("<="), alSym("live0"), 256), alList(alSym(">"), alSym("max_l"), 384), alList(alSym(">="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tc_cache")), 0), 256)), alList(alSym("progn"), alList(alSym("set!"), alSym("prev_l"), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0, 1)), alList(alSym("if"), alList(alSym(">="), alSym("prev_l"), alSym("max_l")), alList(alSym("progn"), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0, -1), alList(alSym("set!"), alSym("prev_l"), alList(alSym("call"), "rt_acr_live_take", alSym("cur_w"), alSym("max_l")))))), alList(alSym("set!"), alSym("prev_l"), alList(alSym("call"), "rt_acr_live_take", alSym("cur_w"), alSym("max_l")))), alList(alSym("if"), alList(alSym("<"), alSym("prev_l"), 0), alList(alSym("progn"), alList(alSym("if"), alList(alSym("u>"), alSym("amsg"), 15), alList(alSym("call-void"), "rt_acr_msg_free", alSym("amsg"))), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_max_live")), alList(alSym("ret"), alList(nil)))), alList(alSym("let*"), alList(alList(alSym("nw"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_nworkers")), 0)), alList(alSym("warr"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_workers_ptr")), 0)), alList(alSym("widx"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("cur_w"), 0), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 72), 0))), alList(alSym("let"), alList(alList(alSym("cdep_s"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("!="), alSym("cur_w"), 0), alList(alSym("let"), alList(alList(alSym("cl_ds0"), alSym("i64"), 0)), alUnquote(xaAcrClOwnerDepthForm(alSym("cur_w"), alSym("cl_ds0"))), alList(alSym("set!"), alSym("cdep_s"), alList(alSym("+"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 152), alSym("cl_ds0"))))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("nw"), 1), alList(alSym("or"), alList(alSym("=="), alSym("cur_w"), 0), alList(alSym(">="), alSym("cdep_s"), 64))), alList(alSym("set!"), alSym("widx"), alList(alSym("call"), "rt_acr_spawn_pick_w", alSym("cur_w"), alSym("nw"), alSym("warr"), alSym("widx"))))), alList(alSym("let*"), alList(alList(alSym("w"), alSym("i64"), alList(alSym("+"), alSym("warr"), alList(alSym("*"), alSym("widx"), 192))), alList(alSym("stk_bytes"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_stack_bytes")), 0)), alList(alSym("nur_bytes"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_nursery_bytes")), 0)), alList(alSym("slab"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_slab_enabled")), 0)), alList(alSym("stk"), alSym("i64"), 0), alList(alSym("tc"), alSym("i64"), 0), alList(alSym("ns0"), alSym("i64"), 0), alList(alSym("rb0"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("slab"), 0), alList(alSym(">"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_pool_cap")), 0), 0)), alList(alSym("let"), alList(alList(alSym("pk"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("<"), alSym("pk"), alSym("nw")), alList(alSym("let"), alList(alList(alSym("pw"), alSym("i64"), alList(alSym("+"), alSym("warr"), alList(alSym("*"), alList(alSym("urem"), alList(alSym("+"), alSym("widx"), alSym("pk")), alSym("nw")), 192)))), alList(alSym("if"), alList(alSym(">"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("pw")), 136), 0), alList(alSym("let-mv"), alList(alList(alSym("ptc"), alSym("i64")), alList(alSym("psb"), alSym("i64")), alList(alSym("pns"), alSym("i64")), alList(alSym("prb"), alSym("i64"))), alList(alSym("call"), "rt_acr_pool_pop", alSym("pw"), alSym("stk_bytes")), alList(alSym("if"), alList(alSym("!="), alSym("ptc"), 0), alList(alSym("progn"), alList(alSym("set!"), alSym("tc"), alSym("ptc")), alList(alSym("set!"), alSym("stk"), alSym("psb")), alList(alSym("set!"), alSym("ns0"), alSym("pns")), alList(alSym("set!"), alSym("rb0"), alSym("prb")), alList(alSym("break"))))))), alList(alSym("set!"), alSym("pk"), alList(alSym("+"), alSym("pk"), 1))))), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("tc"), 0), alList(alSym("or"), alList(alSym("=="), alSym("slab"), 0), alList(alSym("<="), alSym("prev_l"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tc_eff_cap")), 0)))), alList(alSym("let-mv"), alList(alList(alSym("astk"), alSym("i64")), alList(alSym("atc"), alSym("i64")), alList(alSym("ans"), alSym("i64")), alList(alSym("arb"), alSym("i64"))), alList(alSym("call"), "rt_acr_alloc_actor_region"), alList(alSym("set!"), alSym("stk"), alSym("astk")), alList(alSym("set!"), alSym("tc"), alSym("atc")), alList(alSym("set!"), alSym("ns0"), alSym("ans")), alList(alSym("set!"), alSym("rb0"), alSym("arb")), alList(alSym("if"), alList(alSym("=="), alSym("stk"), 0), alList(alSym("progn"), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0, -1), alList(alSym("if"), alList(alSym("u>"), alSym("amsg"), 15), alList(alSym("call-void"), "rt_acr_msg_free", alSym("amsg"))), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_spawn_err")), alList(alSym("ret"), alList(nil)))))), alList(alSym("if"), alList(alSym("=="), alSym("slab"), 0), alList(alSym("progn"), alList(alSym("set!"), alSym("ns0"), alList(alSym("+"), alSym("tc"), 123008)), alList(alSym("set!"), alSym("rb0"), alList(alSym("+"), alSym("ns0"), alSym("nur_bytes")))), alList(alSym("if"), alList(alSym("!="), alList(alSym("call"), "rt_acr_fn_needs_tc", alSym("fn_keep")), 0), alList(alSym("progn"), alList(alSym("set!"), alSym("tc"), alList(alSym("call"), "rt_acr_tc_fresh")), alList(alSym("if"), alList(alSym("=="), alSym("tc"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_free_actor_region", alSym("stk"), 0, alSym("ns0"), alSym("rb0"), alSym("stk_bytes")), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0, -1), alList(alSym("if"), alList(alSym("u>"), alSym("amsg"), 15), alList(alSym("call-void"), "rt_acr_msg_free", alSym("amsg"))), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_spawn_err")), alList(alSym("ret"), alList(nil))))))), alUnquote(xaAcrRtAbiSpawnPublish())))))))))))
}

// Emit local and remote actor message delivery.
// local
func xaAcrRtAbiSend() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_send",
			[]any{[]any{alSym("pid"), alSym("val")}, []any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pid")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_not_pid"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
								8,
							},
						},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
						[]any{alSym("cur_tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("cur_act"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122888}},
								0,
							},
						},
						[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("cur_act"), 0},
							[]any{alSym("=="), alSym("dst_node"), 0},
							[]any{alSym("=="), []any{alSym("and"), alSym("mw"), 7}, 0},
							[]any{alSym("!="), alSym("dst_local"), 1},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cw0"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122896}},
										0,
									},
								},
								[]any{
									alSym("ac0"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122944}},
										0,
									},
								},
								[]any{
									alSym("ac0_ok"),
									alSym("b1"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ac0"), 0},
										[]any{
											alSym("=="),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122952}},
												0,
											},
											alSym("dst_local"),
										},
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ac0")}, 88},
											0,
										},
									},
								},
								[]any{
									alSym("wc0"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("not"), alSym("ac0_ok")}, []any{alSym("!="), alSym("cw0"), 0}},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw0")}, 104},
										0,
									},
								},
								[]any{
									alSym("hit"),
									alSym("i64"),
									[]any{
										alSym("if"),
										alSym("ac0_ok"),
										alSym("ac0"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("wc0"), 0},
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw0")}, 112},
													alSym("dst_local"),
												},
												[]any{
													alSym("!="),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wc0")}, 88},
													0,
												},
											},
											alSym("wc0"),
											0,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("hit"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d0"),
											alSym("i64"),
											[]any{alSym("call"), "rt_acr_deliver_imm_fast", alSym("hit"), alSym("mw"), alSym("cw0")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("d0"), -2},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("d0"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_mbox_full"}},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("ret"), alSym("msg")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("cur_act"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
										0,
									},
									0,
								},
								[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
							},
							[]any{alSym("call"), "rt_acr_current_actor"},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("dst_node"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								alSym("dst_node"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
									0,
								},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("acr-no-node"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_no_peer"}},
									[]any{alSym("ret"), []any{nil}},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("tailcall"),
										"rt_acr_node_send_remote",
										alSym("raw_pid"),
										alSym("dst_node"),
										alSym("msg"),
									},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pair_buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
							[]any{alSym("imm"), alSym("i64"), 1},
							[]any{alSym("enc"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("mw"), 7}, 0},
							[]any{alSym("set!"), alSym("enc"), alSym("mw")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("true_w"), alSym("i64"), []any{alSym("val->i64"), []any{alSym("true")}}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), []any{alSym("and"), alSym("mw"), 7}, 3},
										[]any{alSym("=="), alSym("mw"), 7},
										[]any{alSym("=="), alSym("mw"), alSym("true_w")},
									},
									[]any{
										alSym("set!"),
										alSym("enc"),
										[]any{alSym("if"), []any{alSym("=="), alSym("mw"), alSym("true_w")}, 6, alSym("mw")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("imm"), 0},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("mw"), 7}, 1},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("cw"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("mw"), 1}},
															8,
														},
													},
													[]any{
														alSym("dw"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("mw"), 1}},
															16,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{
															alSym("or"),
															[]any{alSym("=="), []any{alSym("and"), alSym("cw"), 7}, 0},
															[]any{alSym("=="), []any{alSym("and"), alSym("cw"), 7}, 3},
															[]any{alSym("=="), alSym("cw"), 7},
															[]any{alSym("=="), alSym("cw"), alSym("true_w")},
														},
														[]any{
															alSym("or"),
															[]any{alSym("=="), []any{alSym("and"), alSym("dw"), 7}, 0},
															[]any{alSym("=="), []any{alSym("and"), alSym("dw"), 7}, 3},
															[]any{alSym("=="), alSym("dw"), 7},
															[]any{alSym("=="), alSym("dw"), alSym("true_w")},
														},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("pair_buf")},
															0,
															[]any{alSym("if"), []any{alSym("=="), alSym("cw"), alSym("true_w")}, 6, alSym("cw")},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("pair_buf")},
															8,
															[]any{alSym("if"), []any{alSym("=="), alSym("dw"), alSym("true_w")}, 6, alSym("dw")},
														},
														[]any{alSym("set!"), alSym("imm"), 2},
														[]any{alSym("set!"), alSym("enc"), alSym("pair_buf")},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("imm"), 0},
											[]any{
												alSym("set!"),
												alSym("enc"),
												[]any{alSym("call"), "rt_acr_wire_encode", alSym("msg"), 256},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("is_main"), alSym("b1"), []any{alSym("=="), alSym("dst_local"), 1}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("not"), alSym("is_main")},
									[]any{alSym("!="), alSym("cur_act"), 0},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ac0"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122944}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("ac0"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122952}},
													0,
												},
												alSym("dst_local"),
											},
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ac0")}, 88},
												0,
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("d0"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("imm"), 1},
														[]any{
															alSym("call"),
															"rt_acr_deliver_imm_fast",
															alSym("ac0"),
															alSym("enc"),
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122896}},
																0,
															},
														},
														[]any{alSym("call"), "rt_acr_deliver_msg", alSym("ac0"), alSym("enc"), alSym("imm")},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("and"), []any{alSym("<="), alSym("d0"), 0}, []any{alSym("=="), alSym("imm"), 0}},
												[]any{alSym("call-void"), "rt_acr_msg_free", alSym("enc")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("d0"), -2},
												[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("d0"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_mbox_full"}},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{alSym("ret"), alSym("msg")},
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("cur_w"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("not"), alSym("is_main")},
												[]any{alSym("!="), alSym("cur_act"), 0},
											},
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122896}},
												0,
											},
											0,
										},
									},
									[]any{
										alSym("wc"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("cur_w"), 0},
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 104},
											0,
										},
									},
									[]any{
										alSym("wc_hit"),
										alSym("b1"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("wc"), 0},
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 112},
												alSym("dst_local"),
											},
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wc")}, 88},
												0,
											},
										},
									},
									[]any{
										alSym("stc"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym("!="), alSym("cur_w"), 0}, []any{alSym("not"), alSym("wc_hit")}},
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 48},
											0,
										},
									},
									[]any{
										alSym("sc"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("stc"), 0},
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127536}},
												0,
											},
											0,
										},
									},
									[]any{
										alSym("sc_hit"),
										alSym("b1"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("sc"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127544}},
													0,
												},
												alSym("dst_local"),
											},
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 88},
												0,
											},
										},
									},
									[]any{alSym("cache_hit"), alSym("b1"), []any{alSym("or"), alSym("wc_hit"), alSym("sc_hit")}},
									[]any{
										alSym("act"),
										alSym("i64"),
										[]any{
											alSym("if"),
											alSym("is_main"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_main_act"}},
												0,
											},
											[]any{
												alSym("if"),
												alSym("wc_hit"),
												alSym("wc"),
												[]any{
													alSym("if"),
													alSym("sc_hit"),
													alSym("sc"),
													[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")},
												},
											},
										},
									},
									[]any{alSym("dres"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("act"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											alSym("is_main"),
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), alSym("imm"), 1},
														[]any{alSym("!="), alSym("cur_act"), 0},
													},
													[]any{
														alSym("set!"),
														alSym("dres"),
														[]any{alSym("call"), "rt_acr_mlane_push", alSym("act"), alSym("enc")},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("dres"), 0},
													[]any{
														alSym("set!"),
														alSym("dres"),
														[]any{alSym("call"), "rt_acr_deliver_msg", alSym("act"), alSym("enc"), alSym("imm")},
													},
												},
											},
											[]any{
												alSym("set!"),
												alSym("dres"),
												[]any{alSym("call"), "rt_acr_deliver_msg", alSym("act"), alSym("enc"), alSym("imm")},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("not"), alSym("is_main")},
												[]any{alSym("not"), alSym("cache_hit")},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("!="), alSym("cur_w"), 0},
													[]any{
														alSym("=="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122944}},
															0,
														},
														0,
													},
													[]any{
														alSym(">"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_attached"}},
															0,
														},
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
															0,
														},
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("lmp"),
															alSym("i64"),
															[]any{
																alSym("+"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 48},
																127584,
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("=="),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lmp")}, 0},
															alSym("dst_local"),
														},
														[]any{alSym("call-void"), "rt_acr_wsc_set", alSym("cur_w"), alSym("act"), alSym("dst_local")},
														[]any{
															alSym("progn"),
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("lmp")},
																0,
																alSym("dst_local"),
															},
															[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("cur_act"), 0},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("old_ac"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122944}},
																	0,
																},
															},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122944}},
															0,
															alSym("act"),
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur_tc"), 122952}},
															0,
															alSym("dst_local"),
														},
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("old_ac"), 0},
															[]any{alSym("call-void"), "rt_acr_desc_release", alSym("old_ac")},
														},
													},
													[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("<="), alSym("dres"), 0}, []any{alSym("=="), alSym("imm"), 0}},
									[]any{alSym("call-void"), "rt_acr_msg_free", alSym("enc")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dres"), -2},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("dres"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_mbox_full"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("ret"), alSym("msg")},
							},
						},
					},
				},
			},
		},
	}
}

// Emit packed-vector detachment and page-move accounting.
// local
func xaAcrRtAbiMoveDetach() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_mv_detach",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 5},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("mw"), 5}},
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
						},
						[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 255}},
						[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), []any{alSym("!="), alSym("sub"), 136}, []any{alSym("!="), alSym("sub"), 56}},
							[]any{alSym("u<"), alSym("totb"), 65536},
							[]any{alSym("u>"), alSym("totb"), 268435472},
							[]any{
								alSym("!="),
								alSym("totb"),
								[]any{
									alSym("+"),
									16,
									[]any{
										alSym("shl"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
										3,
									},
								},
							},
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
							[]any{alSym("ob"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("not"),
								[]any{
									alSym("or"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ns"), 0},
										[]any{alSym("u>="), alSym("obj"), alSym("ns")},
										[]any{alSym("u<="), []any{alSym("+"), alSym("obj"), alSym("totb")}, alSym("ne")},
									},
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("os"), 0},
										[]any{alSym("u>="), alSym("obj"), alSym("os")},
										[]any{alSym("u<="), []any{alSym("+"), alSym("obj"), alSym("totb")}, alSym("ob")},
									},
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("a"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("arch-id")}, 1},
									[]any{alSym("and"), []any{alSym("+"), alSym("obj"), 16399}, -16384},
									[]any{alSym("and"), []any{alSym("+"), alSym("obj"), 4111}, -4096},
								},
							},
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("arch-id")}, 1},
									[]any{alSym("and"), []any{alSym("+"), alSym("obj"), alSym("totb")}, -16384},
									[]any{alSym("and"), []any{alSym("+"), alSym("obj"), alSym("totb")}, -4096},
								},
							},
							[]any{alSym("len"), alSym("i64"), []any{alSym("-"), alSym("b"), alSym("a")}},
							[]any{alSym("h"), alSym("i64"), []any{alSym("-"), alSym("a"), alSym("obj")}},
							[]any{
								alSym("tl"),
								alSym("i64"),
								[]any{alSym("-"), []any{alSym("+"), alSym("obj"), alSym("totb")}, alSym("b")},
							},
							[]any{
								alSym("tok"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w2p_msg_alloc",
									[]any{alSym("+"), 40, []any{alSym("+"), alSym("h"), alSym("tl")}},
								},
							},
							[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
							[]any{
								alSym("pinned"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("os"), 0},
										[]any{alSym("u>="), alSym("obj"), alSym("os")},
										[]any{
											alSym("u<="),
											[]any{alSym("+"), alSym("obj"), alSym("totb")},
											[]any{alSym("tc-load"), alSym("old-bump")},
										},
										[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("old-alt-start")}, 1}, 0},
									},
									0,
									1,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tok"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pg"), alSym("i64"), -1}},
							[]any{
								alSym("impl"),
								[]any{
									alSym("x86-64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_pagesz"}, 4096},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("call"), "rt_acr_mv_pin_ok", alSym("pinned")}, 0},
											[]any{
												alSym("set!"),
												alSym("pg"),
												[]any{alSym("call"), "rt_acr_sys_mremap", alSym("a"), alSym("len"), alSym("len"), 5, 0},
											},
										},
									},
								},
								[]any{alSym("portable"), []any{alSym("set!"), alSym("pg"), -1}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<="), alSym("pg"), 0},
									[]any{alSym("u>"), alSym("pg"), -4096},
									[]any{alSym("!="), []any{alSym("and"), alSym("pg"), 4095}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("pg"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("len"), 3, 34, -1, 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("pg"), 0}, []any{alSym("u>"), alSym("pg"), -4096}},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("tok")},
											[]any{alSym("ret"), 0},
										},
									},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), alSym("pg")},
										[]any{alSym("i64->ptr"), alSym("a")},
										alSym("len"),
									},
									[]any{alSym("call-void"), "rt_acr_madvise_inward", alSym("a"), alSym("b")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("os"), 0},
										[]any{alSym("u>="), alSym("obj"), alSym("os")},
										[]any{
											alSym("u<="),
											[]any{alSym("+"), alSym("obj"), alSym("totb")},
											[]any{alSym("tc-load"), alSym("old-bump")},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 184}},
										0,
										1,
									},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tok"), 64}},
								[]any{alSym("i64->ptr"), alSym("obj")},
								alSym("h"),
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("tok"), 64}, alSym("h")}},
								[]any{alSym("i64->ptr"), alSym("b")},
								alSym("tl"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("obj")},
								0,
								[]any{alSym("or"), 4096, alSym("sub")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("obj")},
								16,
								[]any{alSym("or"), []any{alSym("shl"), []any{alSym("-"), alSym("totb"), 16}, 8}, 16},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("tok")},
								16,
								[]any{alSym("shl"), 1, 57},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tok")}, 24, alSym("pg")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tok")}, 32, alSym("len")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tok")}, 40, alSym("h")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tok")}, 48, alSym("tl")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tok")}, 56, alSym("totb")},
							[]any{alSym("ret"), alSym("tok")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_mv_drop",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pg"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 24},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("pg"), 0},
					[]any{
						alSym("sys-void"),
						alSym("munmap"),
						alSym("pg"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 32},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w2p_msg_free", alSym("m")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_mv_pin_ok",
			[]any{[]any{alSym("pinned"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("pinned"), 0}, []any{alSym("ret"), 1}},
			[]any{
				alSym("if"),
				[]any{
					alSym("<="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_mv_pin_budget"}},
						0,
					},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{
						alSym(">"),
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_mv_pin_budget"}},
							0,
							-1,
						},
						0,
					},
					1,
					0,
				},
			},
		},
	}
}

// Emit the old-generation allocation path for adopting packed vectors.
// local
func xaAcrRtAbiMoveOldSpace() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_mv_old_bump",
			[]any{[]any{alSym("sz0"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("u>"), alSym("sz0"), 536870912}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("sz0"), 0},
							8,
							[]any{alSym("and"), []any{alSym("+"), alSym("sz0"), 7}, -8},
						},
					},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("mcap"), 0},
						[]any{alSym("u>"), alSym("sz"), alSym("mcap")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("os"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
							[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("alt_s"), 1}, 0},
							[]any{alSym("call-void"), "rt_w1s_ring_leave", 0, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("alt_s"), 0},
									[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("alt_s"),
										[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
									},
									[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
									[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("isz"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_old_init_sz",
										alSym("sz"),
										[]any{alSym("tc-load"), alSym("nursery-size")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("call"), "rt_w1s_old_try_init", alSym("isz")}, 0},
								[]any{alSym("ret"), 0},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ob"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
						[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), []any{alSym("+"), alSym("ob"), alSym("sz")}, alSym("oe")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
								[]any{alSym("os1"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
								[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
								[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{
									alSym("used_n"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("ns"), 0},
											[]any{alSym("u>="), alSym("cur_hp"), alSym("ns")},
										},
										[]any{alSym("-"), alSym("cur_hp"), alSym("ns")},
										0,
									},
								},
								[]any{
									alSym("old_used"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("ob"), alSym("os1")},
										[]any{alSym("-"), alSym("ob"), alSym("os1")},
										0,
									},
								},
								[]any{
									alSym("need0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("+"), alSym("old_used"), alSym("used_n")}, alSym("sz")},
										4096,
									},
								},
								[]any{
									alSym("min_sz"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), alSym("need0"), 4095}, -4096},
								},
							},
							[]any{alSym("if"), []any{alSym("u>"), alSym("min_sz"), 4294967296}, []any{alSym("ret"), 0}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("old-alt-start")}, 1}, 0},
									[]any{alSym("u>"), alSym("min_sz"), 1073741824},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pm"),
											alSym("i64"),
											[]any{alSym("sys"), alSym("mmap"), 0, alSym("min_sz"), 3, 34, -1, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("pm"), 0}, []any{alSym("u>"), alSym("pm"), -4096}},
										[]any{alSym("ret"), 0},
									},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("pm"), alSym("min_sz")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
										0,
									},
									2,
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
										[]any{
											alSym("sbhp"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("cur_hp"), alSym("sbhp")},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("used"), alSym("i64"), []any{alSym("-"), alSym("cur_hp"), alSym("sbhp")}},
												[]any{
													alSym("mlft"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
														0,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("used"), alSym("mlft")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
														0,
														0,
													},
													[]any{alSym("ret"), 0},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
												0,
												[]any{alSym("-"), alSym("mlft"), alSym("used")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
												0,
												alSym("cur_hp"),
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("orig_hl"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("orig_hl"), 0},
											[]any{alSym("hl-set"), alSym("orig_hl")},
										},
									},
								},
							},
							[]any{alSym("tc-store"), alSym("is-major"), alSym("sz")},
							[]any{alSym("call-void"), "rt_gc_entry"},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
										0,
									},
									2,
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("nhp"), alSym("i64"), []any{alSym("hp-get")}},
										[]any{alSym("nhl"), alSym("i64"), []any{alSym("hl-get")}},
										[]any{
											alSym("mlft2"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
												0,
											},
										},
										[]any{
											alSym("avail2"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("u>="), alSym("nhl"), alSym("nhp")},
												[]any{alSym("-"), alSym("nhl"), alSym("nhp")},
												0,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
										0,
										alSym("nhl"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
										0,
										alSym("nhp"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
										0,
										alSym("nhp"),
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("mlft2"), alSym("avail2")},
										[]any{alSym("hl-set"), []any{alSym("+"), alSym("nhp"), alSym("mlft2")}},
									},
								},
							},
							[]any{alSym("set!"), alSym("ob"), []any{alSym("tc-load"), alSym("old-bump")}},
							[]any{alSym("set!"), alSym("oe"), []any{alSym("tc-load"), alSym("old-end")}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("old-start")}, 0},
									[]any{alSym("u>"), []any{alSym("+"), alSym("ob"), alSym("sz")}, alSym("oe")},
								},
								[]any{alSym("ret"), 0},
							},
						},
					},
					[]any{alSym("tc-store"), alSym("old-bump"), []any{alSym("+"), alSym("ob"), alSym("sz")}},
					[]any{
						alSym("tc-store"),
						alSym("gc-bytes-alloc"),
						[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-bytes-alloc")}, alSym("sz")},
					},
					[]any{alSym("ret"), alSym("ob")},
				},
			},
		},
	}
}

// Emit packed-vector adoption and linear send.
// local
func xaAcrRtAbiMoveAdopt() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_mv_adopt",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("pg"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 24},
					},
					[]any{
						alSym("len"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 32},
					},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 40},
					},
					[]any{
						alSym("tl"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 48},
					},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 56},
					},
					[]any{
						alSym("al"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("totb"), 4194304},
							2097152,
							[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
						},
					},
					[]any{alSym("sz"), alSym("i64"), []any{alSym("+"), alSym("totb"), alSym("al")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
					0,
					alSym("pg"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
					0,
					alSym("len"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
					0,
					alSym("m"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_acr_mv_old_bump", alSym("sz")}}},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
						0,
						0,
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("p"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_mv_drop", alSym("m")},
							[]any{alSym("call-void"), "rt_gc_oom"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("q2"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("p"),
									[]any{
										alSym("and"),
										[]any{alSym("-"), []any{alSym("-"), alSym("pg"), alSym("h")}, alSym("p")},
										[]any{alSym("-"), alSym("al"), 1},
									},
								},
							},
							[]any{alSym("dst"), alSym("i64"), []any{alSym("+"), alSym("q2"), alSym("h")}},
							[]any{alSym("gap"), alSym("i64"), []any{alSym("-"), alSym("q2"), alSym("p")}},
							[]any{
								alSym("tail"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{alSym("+"), alSym("p"), alSym("sz")},
									[]any{alSym("+"), alSym("q2"), alSym("totb")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("gap"), 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("p")},
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("gap"), 8}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("tail"), 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("q2"), alSym("totb")}},
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("tail"), 8}, 16},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("psz"), alSym("i64"), []any{alSym("call"), "rt_acr_pagesz"}},
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("psz"), 0},
											[]any{
												alSym("!="),
												[]any{
													alSym("and"),
													[]any{alSym("or"), alSym("dst"), alSym("len")},
													[]any{alSym("-"), alSym("psz"), 1},
												},
												0,
											},
										},
										-22,
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{
													alSym("call"),
													"rt_acr_mv_pin_ok",
													[]any{alSym("and"), []any{alSym("tc-load"), alSym("old-alt-start")}, 1},
												},
												0,
											},
											-22,
											[]any{
												alSym("call"),
												"rt_acr_sys_mremap",
												alSym("pg"),
												alSym("len"),
												alSym("len"),
												3,
												alSym("dst"),
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), alSym("dst")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 184}},
										0,
										1,
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 24, 0},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("rc"), -22},
											[]any{alSym("!="), alSym("rc"), -1},
											[]any{alSym("!="), alSym("rc"), -38},
											[]any{alSym("!="), alSym("rc"), -13},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("rr"),
													alSym("i64"),
													[]any{alSym("sys"), alSym("mmap"), alSym("dst"), alSym("len"), 3, 1048610, -1, 0},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 184}},
												0,
												1,
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("rr"), alSym("dst")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("if"),
														[]any{alSym("and"), []any{alSym(">"), alSym("rr"), 0}, []any{alSym("u<="), alSym("rr"), -4096}},
														[]any{alSym("sys-void"), alSym("munmap"), alSym("rr"), alSym("len")},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("and"), []any{alSym("tc-load"), alSym("old-alt-start")}, 1}, 0},
														[]any{
															alSym("call-void"),
															"rt_w1s_ring_leave",
															[]any{alSym("tc-load"), alSym("old-start")},
															[]any{alSym("tc-load"), alSym("old-end")},
														},
													},
													[]any{alSym("call-void"), "rt_acr_mv_drop", alSym("m")},
													[]any{
														alSym("if"),
														[]any{alSym("or"), []any{alSym("=="), alSym("rc"), -12}, []any{alSym("=="), alSym("rr"), -12}},
														[]any{alSym("call-void"), "rt_gc_oom"},
														[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_mv_remap"}},
													},
													[]any{alSym("ret"), []any{nil}},
												},
											},
										},
									},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), alSym("dst")},
										[]any{alSym("i64->ptr"), alSym("pg")},
										alSym("len"),
									},
								},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("q2")},
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 64}},
							alSym("h"),
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), alSym("len")}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 64}, alSym("h")}},
							alSym("tl"),
						},
						[]any{alSym("call-void"), "rt_acr_mv_drop", alSym("m")},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("q2"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_send_move",
			[]any{[]any{alSym("pid"), alSym("val")}, []any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pid")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{alSym("tailcall"), "rt_acr_send", alSym("pid"), alSym("msg")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
								8,
							},
						},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
						[]any{
							alSym("my_node"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("dst_node"), alSym("my_node")},
							[]any{alSym("!="), alSym("dst_node"), 0},
						},
						[]any{alSym("tailcall"), "rt_acr_send", alSym("pid"), alSym("msg")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
								0,
							},
							0,
						},
						[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
								122888,
							},
							0,
						},
						[]any{alSym("call"), "rt_acr_current_actor"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tok"), alSym("i64"), []any{alSym("call"), "rt_acr_mv_detach", alSym("msg")}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tok"), 0},
							[]any{alSym("tailcall"), "rt_acr_send", alSym("pid"), alSym("msg")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
								[]any{alSym("is_main"), alSym("b1"), []any{alSym("=="), alSym("dst_local"), 1}},
								[]any{
									alSym("act"),
									alSym("i64"),
									[]any{
										alSym("if"),
										alSym("is_main"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_main_act"}},
											0,
										},
										[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")},
									},
								},
								[]any{alSym("dres"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("act"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("dres"),
										[]any{alSym("call"), "rt_acr_deliver_msg", alSym("act"), alSym("tok"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("not"), alSym("is_main")},
										[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("dres"), 0},
								[]any{alSym("call-void"), "rt_acr_mv_drop", alSym("tok")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("dres"), -2},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("dres"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_mbox_full"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("ret"), alSym("msg")},
						},
					},
				},
			},
		},
	}
}

// Emit packed-vector receive wrappers and the plain receive fast path.
// local
func xaAcrRtAbiRecv() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_recv_vec_kind", alList(alList(alSym("ms"), alSym("val")), alList(alSym("sub"), alSym("i64"))), alSym("->"), alList(alSym("val")), alList(alSym("call-void"), "rt_w1s_chk_cap", 32), alList(alSym("let"), alList(alList(alSym("wm"), alSym("i64"), alList(alSym("val->i64"), alSym("ms"))), alList(alSym("v"), alSym("val"), alList(nil))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alSym("wm"), 7), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_err_not_num"), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("<"), alSym("wm"), 0), alList(alSym("set!"), alSym("v"), alList(alSym("call"), "rt_acr_recv")), alList(alSym("let"), alList(alList(alSym("r"), alSym("val"), alList(alSym("call"), "rt_acr_recv_timeout", alSym("ms")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("val->i64"), alSym("r")), 7), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_mv_timeout")), alList(alSym("ret"), alList(nil)))), alList(alSym("set!"), alSym("v"), alList(alSym("load"), alSym("val"), alList(alSym("i64->ptr"), alList(alSym("-"), alList(alSym("val->i64"), alSym("r")), 1)), 16)))), alList(alSym("let"), alList(alList(alSym("vw"), alSym("i64"), alList(alSym("val->i64"), alSym("v")))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("and"), alSym("vw"), 7), 5), alList(alSym("!="), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("-"), alSym("vw"), 5)), 0), 255), alSym("sub"))), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_mv_kind")), alList(alSym("ret"), alList(nil)))), alList(alSym("ret"), alSym("v"))))), alList(alSym("routine"), "rt_acr_recv_i64_vec", alList(alList(alSym("ms"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("tailcall"), "rt_acr_recv_vec_kind", alSym("ms"), 136)), alList(alSym("routine"), "rt_acr_recv_f64_vec", alList(alList(alSym("ms"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("tailcall"), "rt_acr_recv_vec_kind", alSym("ms"), 56)), alList(alSym("routine"), "rt_acr_recv_slow", nil, alSym("->"), alList(alSym("val")), alList(alSym("let-mv"), alList(alList(alSym("mv"), alSym("val")), alList(alSym("ok"), alSym("i64"))), alList(alSym("call"), "rt_acr_recv_mbox_impl", -1), alList(alSym("ret"), alSym("mv")))), alList(alSym("routine"), "rt_acr_recv_pbatch", nil, alSym("->"), alList(alSym("val")), alList(alSym("let"), alList(alList(alSym("act"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122888)), 0))), alUnquote(xaAcrLinksRecvPbatchForm(nil)), alList(alSym("tailcall"), "rt_acr_recv_slow"))), alList(alSym("routine"), "rt_acr_recv", nil, alSym("->"), alList(alSym("val")), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 2), alList(alSym("=="), alList(alSym("and"), alList(alSym("tc-load"), alSym("caps-mask")), 32), 0)), alList(alSym("tailcall"), "rt_w2p_sb_cap_err_val")), alList(alSym("let"), alList(alList(alSym("tc"), alSym("i64"), alList(alSym("tc-load"), alSym("base")))), alList(alSym("impl"), alList(alSym("acr-no-recv-stash"), alList(alSym("progn"))), alList(alSym("portable"), alList(alSym("let"), alList(alList(alSym("chk_st"), alSym("i64"), 0)), alList(alSym("impl"), alList(alSym("acr-open-stash"), alList(alSym("set!"), alSym("chk_st"), 1)), alList(alSym("portable"), alList(alSym("set!"), alSym("chk_st"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122968)), 0)))), alList(alSym("if"), alList(alSym("!="), alSym("chk_st"), 0), alList(alSym("let"), alList(alList(alSym("st"), alSym("val"), alList(alSym("tc-load"), alSym("root-stash")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alList(alSym("val->i64"), alSym("st")), 7), 1), alList(alSym("let"), alList(alList(alSym("hd"), alSym("val"), alList(alSym("load"), alSym("val"), alList(alSym("i64->ptr"), alList(alSym("-"), alList(alSym("val->i64"), alSym("st")), 1)), 8)), alList(alSym("tl"), alSym("val"), alList(alSym("load"), alSym("val"), alList(alSym("i64->ptr"), alList(alSym("-"), alList(alSym("val->i64"), alSym("st")), 1)), 16))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("val->i64"), alSym("hd")), 7), 1), alList(alSym("tailcall"), "rt_w2p_err_type_val")), alList(alSym("tc-store"), alSym("root-stash"), alSym("tl")), alList(alSym("ret"), alList(alSym("load"), alSym("val"), alList(alSym("i64->ptr"), alList(alSym("-"), alList(alSym("val->i64"), alSym("hd")), 1)), 8))))))))), alList(alSym("let"), alList(alList(alSym("act"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122888)), 0))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("act"), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 2)), alList(alSym("progn"), alList(alSym("let"), alList(alList(alSym("hw"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122960)), 0))), alList(alSym("if"), alList(alSym("!="), alSym("hw"), 0), alList(alSym("let"), alList(alList(alSym("word"), alSym("i64"), alList(alSym("xor"), alSym("hw"), 3))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122960)), 0, 0), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 0), alList(alSym("ret"), alList(alSym("i64->val"), alSym("word")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word")))), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word"))))))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232), 0), alList(alSym("tailcall"), "rt_acr_recv_pbatch")), alList(alSym("if"), alList(alSym("<="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tc_attached")), 0), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tc_eff_cap")), 0)), alList(alSym("let"), alList(alList(alSym("mlk"), alSym("i64"), alList(alSym("+"), alSym("act"), 64))), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("mlk"))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 2), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("tailcall"), "rt_acr_recv_slow"))), alList(alSym("let"), alList(alList(alSym("iw"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 200))), alList(alSym("if"), alList(alSym("!="), alSym("iw"), 0), alList(alSym("let"), alList(alList(alSym("word"), alSym("i64"), alList(alSym("xor"), alSym("iw"), 3))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 200, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168), 1)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 0), alList(alSym("ret"), alList(alSym("i64->val"), alSym("word")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word")))), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word"))))))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_glane_any")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 152), 0)), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("tailcall"), "rt_acr_recv_slow"))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 72), 0), alList(alSym("let"), alList(alList(alSym("w"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122896)), 0))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("w"), 0), alList(alSym("<"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 120), 64), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 80), 0)), alList(alSym("let"), alList(alList(alSym("next"), alSym("i64"), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 80, 0))), alList(alSym("if"), alList(alSym("!="), alSym("next"), 0), alList(alSym("let"), alList(alList(alSym("nsp"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 24)), alList(alSym("ntc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 32))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("nsp"), 0), alList(alSym("!="), alSym("ntc"), 0)), alList(alSym("let"), alList(alList(alSym("streak"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 120))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 16, 4), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc"), 122896)), 0, alSym("w")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 16, 1), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc"), 122912)), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc"), 122928)), 0, 0), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 192), 2), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc"), 122880)), 0, 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 88, alSym("next")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 96, alSym("act")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 120, alList(alSym("+"), alSym("streak"), 1)), alList(alSym("call-void"), "rt_acr_ctx_switch", alList(alSym("+"), alSym("act"), 24), alSym("nsp"), alSym("ntc")), alList(alSym("let*"), alList(alList(alSym("tc2"), alSym("i64"), alList(alSym("tc-load"), alSym("base"))), alList(alSym("w2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc2"), 122896)), 0))), alList(alSym("if"), alList(alSym("!="), alSym("w2"), 0), alList(alSym("let"), alList(alList(alSym("prev"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w2")), 96))), alList(alSym("if"), alList(alSym("!="), alSym("prev"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w2")), 96, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("prev")), 64, 0))))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 2), alList(alSym("let"), alList(alList(alSym("hw2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc2"), 122960)), 0))), alList(alSym("if"), alList(alSym("!="), alSym("hw2"), 0), alList(alSym("let"), alList(alList(alSym("word2"), alSym("i64"), alList(alSym("xor"), alSym("hw2"), 3))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc2"), 122960)), 0, 0), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word2"), 7), 0), alList(alSym("ret"), alList(alSym("i64->val"), alSym("word2")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("word2"), 7), 2), alList(alSym("ret"), alList(alSym("call"), "rt_acr_decode_local_down", alSym("word2")))), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alSym("word2"), 6), alList(alSym("true")), alList(alSym("i64->val"), alSym("word2"))))))))), alList(alSym("tailcall"), "rt_acr_recv_slow")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 80, alSym("next"))))))))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0)))))), alList(alSym("tailcall"), "rt_acr_recv_slow")))))
}

// Emit timed receive and raw mailbox receive entrypoints.
// local
func xaAcrRtAbiRecvTimeout() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_recv_timeout",
			[]any{[]any{alSym("ms"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("ms")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("acr-no-recv-stash"), []any{alSym("progn")}},
					[]any{
						alSym("portable"),
						[]any{
							alSym("let"),
							[]any{[]any{alSym("chk_st"), alSym("i64"), 0}},
							[]any{
								alSym("impl"),
								[]any{alSym("acr-open-stash"), []any{alSym("set!"), alSym("chk_st"), 1}},
								[]any{
									alSym("portable"),
									[]any{
										alSym("set!"),
										alSym("chk_st"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122968}},
											0,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("chk_st"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("st"), alSym("val"), []any{alSym("tc-load"), alSym("root-stash")}}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("st")}, 7}, 1},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("env"),
													alSym("val"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 1}},
														8,
													},
												},
												[]any{
													alSym("tl"),
													alSym("val"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 1}},
														16,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("env")}, 7}, 1},
												[]any{alSym("tailcall"), "rt_w2p_err_type_val"},
											},
											[]any{alSym("tc-store"), alSym("root-stash"), alSym("tl")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("hd"),
														alSym("val"),
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("env")}, 1}},
															8,
														},
													},
													[]any{
														alSym("ok_s"),
														alSym("val"),
														[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "acr_d_sym_ok"}},
													},
												},
												[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("ok_s"), alSym("hd")}},
											},
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("m"), alSym("i64"), []any{alSym("sar"), alSym("wm"), 3}},
						[]any{
							alSym("mc"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym(">"), alSym("m"), 4611686018427}, 4611686018427, alSym("m")},
						},
						[]any{alSym("dl"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("m"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
									0,
								},
								0,
							},
							[]any{
								alSym("set!"),
								alSym("dl"),
								[]any{alSym("-"), -2, []any{alSym("*"), alSym("mc"), 1000000}},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("mv0"), alSym("val")}, []any{alSym("ok0"), alSym("i64")}},
								[]any{alSym("call"), "rt_acr_recv_mbox_impl", 0},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ok0"), 0},
									[]any{alSym("tailcall"), "rt_acr_ok_cons", alSym("mv0")},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("now"), 0},
										[]any{
											alSym("set!"),
											alSym("dl"),
											[]any{alSym("call"), "rt_acr_dl_after", alSym("now"), []any{alSym("*"), alSym("mc"), 1000000}},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("mv"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
						[]any{alSym("call"), "rt_acr_recv_mbox_impl", alSym("dl")},
						[]any{alSym("if"), []any{alSym("=="), alSym("ok"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{alSym("tailcall"), "rt_acr_ok_cons", alSym("mv")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_ok_cons",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("msg_keep"), alSym("val"), alSym("msg")},
					[]any{
						alSym("ok_w"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sym_ok"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ok_w"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("ok_w"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "acr_d_sym_ok"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ok_w"), 7}, 3},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sym_ok"}},
								0,
								alSym("ok_w"),
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("call"), "rt_b_cons", []any{alSym("i64->val"), alSym("ok_w")}, alSym("msg_keep")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_recv_deadline",
			[]any{[]any{alSym("ms"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("ms")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wm"), 7},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sar"), alSym("wm"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("m"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("mc"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("m"), 1000000000}, 1000000000, alSym("m")},
							},
							[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("now"), 0},
							[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("dl"),
									alSym("i64"),
									[]any{alSym("+"), alSym("now"), []any{alSym("*"), alSym("mc"), 1000000}},
								},
								[]any{alSym("mx"), alSym("i64"), 1152921504606846975},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{alSym("if"), []any{alSym("u>"), alSym("dl"), alSym("mx")}, alSym("mx"), alSym("dl")},
										3,
									},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_recv_mbox_raw",
			[]any{[]any{alSym("dl"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dl")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("mv"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_recv_mbox_impl",
						[]any{alSym("if"), []any{alSym("<"), alSym("wd"), 0}, -1, []any{alSym("sar"), alSym("wd"), 3}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("ok"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("tailcall"), "rt_acr_ok_cons", alSym("mv")},
				},
			},
		},
	}
}

// Emit local and remote actor monitoring.
// local
func xaAcrRtAbiMonitor() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_monitor",
			[]any{[]any{alSym("pid"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pid")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_not_pid"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
							0,
						},
						0,
					},
					[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc0"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("self_act0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 122888}},
								0,
							},
						},
						[]any{
							alSym("self_act"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("self_act0"), 0},
								alSym("self_act0"),
								[]any{alSym("call"), "rt_acr_current_actor"},
							},
						},
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pid")}, 5}},
								8,
							},
						},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
						[]any{
							alSym("my_node"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("dst_node"), alSym("my_node")},
							[]any{alSym("=="), alSym("dst_node"), 0},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("cur_w"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 122896}},
											0,
										},
									},
									[]any{
										alSym("cached"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("cur_w"), 0},
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 104},
											0,
										},
									},
									[]any{
										alSym("cache_hit"),
										alSym("b1"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("cached"), 0},
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 112},
												alSym("dst_local"),
											},
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cached")}, 88},
												0,
											},
										},
									},
									[]any{
										alSym("target"),
										alSym("i64"),
										[]any{
											alSym("if"),
											alSym("cache_hit"),
											alSym("cached"),
											[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("target"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("target"), 64}},
											[]any{
												alSym("wid"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 0},
											},
											[]any{alSym("spill"), alSym("i64"), 0},
										},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 88},
												0,
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 240},
													0,
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("target")},
														240,
														alSym("wid"),
													},
													[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
													[]any{
														alSym("if"),
														[]any{alSym("not"), alSym("cache_hit")},
														[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
													},
													[]any{alSym("ret"), []any{alSym("true")}},
												},
												[]any{alSym("set!"), alSym("spill"), 1},
											},
										},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("spill"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("mn"), alSym("i64"), []any{alSym("call"), "rt_w2p_mon_alloc"}}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("mn"), 0},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym("not"), alSym("cache_hit")},
															[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
														},
														[]any{alSym("call-void"), "rt_gc_oom"},
														[]any{alSym("ret"), []any{nil}},
													},
												},
												[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 88},
														0,
													},
													[]any{
														alSym("progn"),
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mn")}, 0, alSym("wid")},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("mn")},
															8,
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 96},
														},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 96, alSym("mn")},
														[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
														[]any{
															alSym("if"),
															[]any{alSym("not"), alSym("cache_hit")},
															[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
														},
														[]any{alSym("ret"), []any{alSym("true")}},
													},
												},
												[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
												[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("mn")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("not"), alSym("cache_hit")},
											[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("pid_keep"), alSym("val"), alSym("pid")},
									[]any{
										alSym("np"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "acr_d_sym_noproc"}},
									},
									[]any{
										alSym("dn"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "acr_d_sym_down"}},
									},
									[]any{alSym("tail1"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("np"), []any{nil}}},
									[]any{
										alSym("tail2"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_cons", alSym("pid_keep"), alSym("tail1")},
									},
									[]any{
										alSym("msg_val"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_cons", alSym("dn"), alSym("tail2")},
									},
									[]any{
										alSym("enc"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_wire_encode", alSym("msg_val"), 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<="),
										[]any{alSym("call"), "rt_acr_deliver_msg", alSym("self_act"), alSym("enc"), 0},
										0,
									},
									[]any{alSym("call-void"), "rt_acr_msg_free", alSym("enc")},
								},
								[]any{alSym("ret"), []any{alSym("true")}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ref"),
								alSym("i64"),
								[]any{
									alSym("xadd"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rmon_next_ref"}},
									0,
									1,
								},
							},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("acr-no-node"),
								[]any{
									alSym("call-void"),
									"rt_acr_deliver_rmon_down",
									alSym("self_act"),
									alSym("ref"),
									alSym("raw_pid"),
									3,
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("my_lid"),
											alSym("i64"),
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 0},
												4294967295,
											},
										},
										[]any{
											alSym("peer"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w2p_peer_lookup", alSym("dst_node")},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("peer"), 0},
											[]any{
												alSym("<"),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
												0,
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("call-void"),
												"rt_acr_deliver_rmon_down",
												alSym("self_act"),
												alSym("ref"),
												alSym("raw_pid"),
												3,
											},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("ref"), 3}}},
										},
									},
									[]any{alSym("call-void"), "rt_acr_reactor_ensure"},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rc"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_acr_node_send_mon_req",
													alSym("raw_pid"),
													alSym("dst_node"),
													alSym("peer"),
													alSym("my_node"),
													alSym("my_lid"),
													alSym("ref"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("rc"), 0},
											[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("rc"), 0},
											[]any{
												alSym("call-void"),
												"rt_acr_deliver_rmon_down",
												alSym("self_act"),
												alSym("ref"),
												alSym("raw_pid"),
												3,
											},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("ref"), 3}}},
					},
				},
			},
		},
	}
}

// Return Alien-S v2 routines implementing the 7 ACR actor ABI entries and mailbox recv engine.
// local
func xaAcrRtAbiRoutines() any {
	return alQuasiquote(alList(alUnquoteSplice(xaAcrRtAbiParkGcMove()), alUnquoteSplice(xaAcrRtAbiParkEvac()), alUnquoteSplice(xaAcrRtAbiParkRestore()), alUnquoteSplice(xaAcrRtAbiParkTimers()), alUnquoteSplice(xaAcrRtAbiRecvDecodeWire()), alUnquoteSplice(xaAcrRtAbiMailboxRecv()), alUnquoteSplice(xaAcrRtAbiSelf()), alUnquoteSplice(xaAcrRtAbiMakeRef()), alUnquoteSplice(xaAcrRtAbiSpawnHelpers()), alUnquoteSplice(xaAcrRtAbiSpawnPick()), alUnquoteSplice(xaAcrRtAbiSpawn()), alUnquoteSplice(xaAcrRtAbiSend()), alUnquoteSplice(xaAcrRtAbiMoveDetach()), alUnquoteSplice(xaAcrRtAbiMoveOldSpace()), alUnquoteSplice(xaAcrRtAbiMoveAdopt()), alUnquoteSplice(xaAcrRtAbiRecv()), alUnquoteSplice(xaAcrRtAbiRecvTimeout()), alUnquoteSplice(xaAcrRtAbiMonitor())))
}

// Wrap the exit-signal cancellation site, which can only have work once the reactor is reachable.
// Each pending cell is a singleton visit task or nil to join two rebuilt children.
// local
func xaAcrRtGateCancel(pending any, done any, hits any) any {
	if (pending == nil) {
		if (hits == 1) {
			return alHead(done)
		} else {
			panic("ACR force-exit reactor hook changed")
		}
	} else {
		task := alHead(pending)
		rest := alTail(pending)
		x := alHead(task)
		if (task == nil) {
			return xaAcrRtGateCancel(
				rest,
				alCons(alCons(alHead(alTail(done)), alHead(done)), alTail(alTail(done))),
				hits,
			)
		} else if alEqual(x, []any{
			alSym("if"),
			[]any{alSym("!="), alSym("marked"), 0},
			[]any{alSym("call-void"), "rt_acr_reactor_cancel_actor", alSym("target")},
		}) {
			return xaAcrRtGateCancel(
				rest,
				alCons([]any{
					alSym("impl"),
					[]any{alSym("acr-no-reactor"), []any{alSym("progn")}},
					[]any{alSym("portable"), x},
				}, done),
				alWrap((hits + 1)),
			)
		} else if pairp(x) {
			return xaAcrRtGateCancel(
				alCons([]any{alHead(x)}, alCons([]any{alTail(x)}, alCons(nil, rest))),
				done,
				hits,
			)
		} else {
			return xaAcrRtGateCancel(rest, alCons(x, done), hits)
		}
	}
}

// Preserve the demonitor header and capability check; without a transport no remote registration can exist.
// local
func xaAcrRtGateDemonitor(xs any, n any, head any) any {
	if (n == 0) {
		return xaRevPrepend(
			head,
			[]any{
				[]any{
					alSym("impl"),
					[]any{alSym("acr-no-node"), []any{alSym("ret"), []any{alSym("true")}}},
					alCons(alSym("portable"), xs),
				},
			},
		)
	} else {
		return xaAcrRtGateDemonitor(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), head))
	}
}

// Attach compile-time gates to the two passive observers supplied by the supervision runtime.
// local
func xaAcrRtGateLinks(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		nm := xaAirRtRoutineName(f)
		return xaAcrRtGateLinks(
			alTail(fs),
			alCons(func() any {
				if alEqual(nm, "rt_acr_otp_force_exit") {
					return xaAcrRtGateCancel([]any{[]any{f}}, nil, 0)
				} else if alEqual(nm, "rt_acr_demonitor") {
					if alEqual(nth(5, f), []any{alSym("call-void"), "rt_w1s_chk_cap", 32}) {
						return xaAcrRtGateDemonitor(f, 6, nil)
					} else {
						panic("ACR demonitor capability guard changed")
					}
				} else {
					return f
				}
			}(), acc),
		)
	}
}

// Return the complete list of trusted Alien-S v2 (data ...) and (routine ...) forms for the ACR runtime.
func xaAcrRtForms() any {
	return xaAcrRtConcat(
		[]any{
			xaAcrRtDataForms(),
			xaAcrLinksDataForms(),
			xaAcrRtCoreRoutines(),
			xaAcrRtSchedRoutines(),
			xaAcrRtAbiRoutines(),
			xaAcrRtNurseryRoutines(),
			xaAcrRtGateLinks(xaAcrLinksRoutines(), nil),
			[]any{xaAirRtW1sRtGcRunFormFor(true)},
		},
	)
}

// Return signature allowlist entries for fresh-TC, capture-pool, old-gen slab pool, and Linux vDSO helpers.
// local
func xaAcrRtExpectedSigsW9b() any {
	return []any{
		[]any{"rt_acr_tc_bump", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_tc_get_ex", nil, []any{"i64", "i64"}},
		[]any{"rt_acr_tc_alloc_ex", nil, []any{"i64", "i64"}},
		[]any{"rt_acr_cap_pgz", nil, []any{"i64"}},
		[]any{"rt_acr_cap_alloc", nil, []any{"i64"}},
		[]any{"rt_acr_cap_release", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_cap_reclaim_idle", []any{"i64", "i64", "i64"}, nil},
		[]any{
			"rt_acr_cap_copy_one_small",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_copy_capture", []any{"val", "i64"}, []any{"val", "i64", "i64", "i64"}},
		[]any{"rt_acr_old_bucket", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_old_soft_end", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_old_pool_reserve", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_old_pool_cap", nil, []any{"i64"}},
		[]any{"rt_acr_old_alloc", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_old_dn_zero", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_old_zero", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_old_free", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_old_keep_floor", nil, []any{"i64"}},
		[]any{"rt_acr_old_pool_trim_idle", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_old_bkt_idle", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_old_warm_cap", nil, []any{"i64"}},
		[]any{"rt_acr_old_trim_due", nil, []any{"i64"}},
		[]any{"rt_acr_old_pool_drain", nil, nil},
		[]any{"rt_acr_gc_run", nil, nil},
		[]any{"rt_acr_nursery_grow", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_nursery_auto_want", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_nursery_auto", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_nursery_unspill", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_auxv_ehdr", nil, []any{"i64"}},
		[]any{"rt_acr_vdso_cstr_eq", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_vdso_gnu_nsyms", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_vdso_lookup", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_vdso_init", nil, nil},
		[]any{"rt_acr_now_ns", nil, []any{"i64"}},
		[]any{"rt_acr_sys_time_ns", nil, []any{"val"}},
		[]any{"rt_acr_wall_sec", nil, []any{"i64"}},
		[]any{"rt_acr_sys_wall_seconds", nil, []any{"val"}},
	}
}

// Return signature allowlist entries for the zero-GC stack-detached wake restore and its ALIEN_ACR_WAKE_STATS counters.
// local
func xaAcrRtExpectedSigsWake() any {
	return []any{
		[]any{"rt_acr_rebase_range", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_count_range", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_rebase_pairs", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_park_heap_direct", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_wake_stats_probe", nil, []any{"i64"}},
		[]any{"rt_acr_wake_stat", []any{"i64"}, nil},
		[]any{"rt_acr_wake_stat_fb", nil, nil},
		[]any{"rt_acr_wake_stat_ok", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_wake_stat_k", []any{"i64"}, nil},
		[]any{"rt_acr_stpl_alloc", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_stpl_fill", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_stpl_new", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dimg_pack", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dimg_unpack", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_dimg_try",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{
			"rt_acr_dimg_store",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{
			"rt_acr_dimg_scan",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_dimg_free_slot", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_dimg_restore", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_dimg_word", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dimg_hint", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_park_snap_bytes", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_dimg_learn", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_mlane_node", nil, []any{"i64"}},
		[]any{"rt_acr_mlane_free_chain", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_mlane_push", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_mbox_append_imm_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_mlane_append_chain", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_mlane_reverse", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_mlane_spill_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_mlane_take_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_mlane_pop", []any{"i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_live_reclaim_all", nil, []any{"i64"}},
		[]any{"rt_acr_live_take", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_live_put", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_spawn_pick_w", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_recv_decode_wire", []any{"i64"}, []any{"val", "i64"}},
	}
}

// Return the exact signature allowlist matching every (routine ...) in xa-acr-rt-forms.
func xaAcrRtExpectedSigs() any {
	return xaAppendFast(
		xaAppendFast(
			xaAppendFast(xaAcrRtExpectedSigsW9b(), xaAcrRtExpectedSigsWake()),
			[]any{
				[]any{"rt_acr_parse_env_u64", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_parse_sim_seed", nil, []any{"i64"}},
				[]any{"rt_acr_sim_rand", nil, []any{"i64"}},
				[]any{"rt_acr_scrub_qwords", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_scrub_tc", []any{"i64"}, nil},
				[]any{"rt_acr_tc_ffi_release", []any{"i64"}, nil},
				[]any{"rt_acr_slab_cold_push_locked", []any{"i64"}, nil},
				[]any{"rt_acr_slab_cold_pop_locked", nil, []any{"i64"}},
				[]any{"rt_acr_alloc_actor_region", nil, []any{"i64", "i64", "i64", "i64"}},
				[]any{"rt_acr_free_actor_region", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
				[]any{"rt_acr_slab_warm_add_locked", []any{"i64"}, nil},
				[]any{"rt_acr_slab_detach_excess", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_slab_reclaim_yield", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_slab_reclaim_idle", []any{"i64", "i64", "i64"}, nil},
				[]any{"rt_acr_tc_get", nil, []any{"i64"}},
				[]any{"rt_acr_tc_alloc", nil, []any{"i64"}},
				[]any{"rt_acr_madvise_pages", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_pagesz", nil, []any{"i64"}},
				[]any{"rt_acr_madvise_inward", []any{"i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_tc_drop_cold_pages", []any{"i64"}, nil},
				[]any{"rt_acr_tc_put", []any{"i64"}, nil},
				[]any{"rt_acr_tc_fresh", nil, []any{"i64"}},
				[]any{"rt_acr_fn_needs_tc", []any{"val"}, []any{"i64"}},
				[]any{"rt_acr_tc_clean", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_tc_snapshot", []any{"i64", "i64", "i64"}, nil},
				[]any{"rt_acr_cblk_alloc", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_cblk_pop_free", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_cblk_shrink", []any{"i64", "i64", "i64", "i64"}, nil},
				[]any{"rt_acr_cblk_free", []any{"i64"}, nil},
				[]any{"rt_acr_msg_mag", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_msg_node_init", []any{"i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_msg_refill", []any{"i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_msg_spill", []any{"i64", "i64", "i64"}, nil},
				[]any{"rt_acr_msg_alloc", nil, []any{"i64"}},
				[]any{"rt_acr_msg_alloc_fresh", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_msg_free", []any{"i64"}, nil},
				[]any{"rt_acr_msg_pool_drain", nil, nil},
				[]any{"rt_acr_msg_trim_ready", nil, []any{"i64"}},
				[]any{"rt_acr_msg_trim_due", nil, []any{"i64"}},
				[]any{"rt_acr_msg_trim_detach", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_msg_pool_trim_idle", []any{"i64", "i64", "i64", "i64"}, nil},
				[]any{"rt_acr_wire_encode", []any{"val", "i64"}, []any{"i64"}},
				[]any{"rt_acr_nz_range", []any{"i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_snap_nnz", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_spk_pack", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_spk_unpack", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_snap_sparse", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_stk_detach", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_snap_word", []any{"i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_stk_drop", []any{"i64"}, nil},
				[]any{"rt_acr_stk_attach", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_glob_pop", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_sarg_try_inline", []any{"val"}, []any{"i64", "i64", "i64"}},
				[]any{"rt_acr_sarg_compact", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_sarg_free", []any{"i64"}, nil},
				[]any{"rt_acr_mag_slot", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_mag_pop", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_mag_push", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
				[]any{"rt_acr_desc_alloc", nil, []any{"i64"}},
				[]any{"rt_acr_desc_recycle", []any{"i64"}, nil},
				[]any{"rt_acr_tbl_ensure", nil, []any{"i64"}},
				[]any{"rt_acr_tbl_insert", []any{"i64"}, nil},
				[]any{"rt_acr_tbl_lookup", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_tbl_alive_lf", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_tbl_unlink", []any{"i64"}, nil},
				[]any{"rt_acr_theap_up", []any{"i64", "i64", "i64", "i64"}, nil},
				[]any{"rt_acr_theap_down", []any{"i64", "i64", "i64", "i64"}, nil},
				[]any{"rt_acr_theap_delete", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_timer_insert_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_timer_update_locked", []any{"i64", "i64", "i64"}, nil},
				[]any{"rt_acr_timer_remove_locked", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_runq_push_locked", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_runq_dec_locked", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_pop_ready", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_wake_sleeping_peer", []any{"i64"}, nil},
				[]any{"rt_acr_wake_sleeping_peer_io", []any{"i64"}, nil},
				[]any{"rt_acr_sleep_bit", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_signal_sleeping_peer", []any{"i64"}, nil},
				[]any{"rt_acr_peer_runnext_locked", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_rn_tag", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_try_steal", []any{"i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_no_thp_main", nil, nil},
				[]any{"rt_acr_ensure_main", nil, []any{"i64"}},
				[]any{"rt_acr_current_actor", nil, []any{"i64"}},
				[]any{"rt_acr_claim_worker_wake_ex", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_claim_worker_wake", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_reactor_shard_has_waiters", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_reactor_kick_worker", []any{"i64"}, nil},
				[]any{"rt_acr_signal_worker", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_wake_local_io", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_wake_batch_on_worker", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_pool_pop", []any{"i64", "i64"}, []any{"i64", "i64", "i64", "i64"}},
				[]any{"rt_acr_init_tc", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_deliver_msg", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_finish_handoff", nil, nil},
				[]any{"rt_acr_try_recv_handoff", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_decode_local_down", []any{"i64"}, []any{"val"}},
				[]any{"rt_acr_deliver_local_down", []any{"i64", "i64", "i64", "i64"}, nil},
				[]any{"rt_acr_reap_actor", []any{"i64", "i64", "i64"}, nil},
				[]any{"rt_acr_slot_oom", []any{"i64", "i64"}, nil},
				[]any{"rt_acr_worker_entry", []any{"i64"}, nil},
				[]any{"rt_acr_sim_release", nil, nil},
				[]any{"rt_acr_park_wait_io", []any{"i64"}, nil},
				[]any{"rt_acr_wake_from_io", []any{"i64"}, nil},
				[]any{"rt_acr_probe_fsgsbase", nil, []any{"i64"}},
				[]any{"rt_acr_probe_pagesz", nil, []any{"i64"}},
				[]any{"rt_acr_auxv_pagesz", nil, []any{"i64"}},
				[]any{"rt_acr_ensure_sched", nil, nil},
				[]any{"rt_acr_reclaim_heap_keep_rb", []any{"i64"}, nil},
				[]any{"rt_acr_actor_catch", []any{"val"}, nil},
				[]any{"rt_acr_apply_list_entry", nil, []any{"val"}},
				[]any{"rt_acr_actor_entry", nil, nil},
				[]any{"rt_acr_actor_finish", []any{"i64"}, nil},
				[]any{"rt_acr_poll_slow", nil, nil},
				[]any{
					"rt_acr_park_gc_move",
					[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"},
					[]any{"i64"},
				},
				[]any{"rt_acr_park_evac", nil, nil},
				[]any{"rt_acr_park_restore", nil, nil},
				[]any{"rt_acr_clock_now", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_dl_after", []any{"i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_park_timer_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
				[]any{"rt_acr_park_key", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_arm_pending_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64", "i64"}},
				[]any{"rt_acr_recv_mbox_impl", []any{"i64"}, []any{"val", "i64"}},
				[]any{"rt_acr_self", nil, []any{"val"}},
				[]any{"rt_acr_make_ref", nil, []any{"val"}},
				[]any{"rt_acr_spawn", []any{"val", "val"}, []any{"val"}},
				[]any{"rt_acr_send", []any{"val", "val"}, []any{"val"}},
				[]any{"rt_acr_mv_detach", []any{"val"}, []any{"i64"}},
				[]any{"rt_acr_mv_drop", []any{"i64"}, nil},
				[]any{"rt_acr_mv_pin_ok", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_mv_old_bump", []any{"i64"}, []any{"i64"}},
				[]any{"rt_acr_mv_adopt", []any{"i64"}, []any{"val"}},
				[]any{"rt_acr_send_move", []any{"val", "val"}, []any{"val"}},
				[]any{"rt_acr_recv_vec_kind", []any{"val", "i64"}, []any{"val"}},
				[]any{"rt_acr_recv_i64_vec", []any{"val"}, []any{"val"}},
				[]any{"rt_acr_recv_f64_vec", []any{"val"}, []any{"val"}},
				[]any{"rt_acr_recv_slow", nil, []any{"val"}},
				[]any{"rt_acr_recv_pbatch", nil, []any{"val"}},
				[]any{"rt_acr_recv", nil, []any{"val"}},
				[]any{"rt_acr_recv_timeout", []any{"val"}, []any{"val"}},
				[]any{"rt_acr_ok_cons", []any{"val"}, []any{"val"}},
				[]any{"rt_acr_recv_deadline", []any{"val"}, []any{"val"}},
				[]any{"rt_acr_recv_mbox_raw", []any{"val"}, []any{"val"}},
				[]any{"rt_acr_monitor", []any{"val"}, []any{"val"}},
			},
		),
		xaAcrLinksExpectedSigs(),
	)
}

// Extend fn-lbl-map with first-class ACR builtin closure mappings (__acr_b_*).
func xaAcrRtBcloFnLbls(fnLblMap any) any {
	__th_1 := fnLblMap
	__th_2 := xaSbPut("__acr_b_self", []any{"rt_acr_self", "rt_acr_clo_self", 0}, __th_1)
	__th_3 := xaSbPut("__acr_b_spawn", []any{"rt_acr_spawn", "rt_acr_clo_spawn", 2}, __th_2)
	__th_4 := xaSbPut("__acr_b_send", []any{"rt_acr_send", "rt_acr_clo_send", 2}, __th_3)
	__th_5 := xaSbPut("__acr_b_recv", []any{"rt_acr_recv", "rt_acr_clo_recv", 0}, __th_4)
	__th_6 := xaSbPut(
		"__acr_b_recv_timeout",
		[]any{"rt_acr_recv_timeout", "rt_acr_clo_recv_timeout", 1},
		__th_5,
	)
	__th_7 := xaSbPut(
		"__acr_b_recv_mbox_raw",
		[]any{"rt_acr_recv_mbox_raw", "rt_acr_clo_recv_mbox_raw", 1},
		__th_6,
	)
	return xaSbPut("__acr_b_monitor", []any{"rt_acr_monitor", "rt_acr_clo_monitor", 1}, __th_7)
}

