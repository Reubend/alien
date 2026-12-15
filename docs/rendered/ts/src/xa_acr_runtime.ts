// [Alien pure view (ts) | 53 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Flatten a list of Alien-S v2 form groups preserving declaration order. */
// local
function xaAcrRtConcat(groups: unknown): unknown {
  return reverse(xaAirRtW2pConcatRev(groups, null));
}

/** Emit scheduler configuration, allocator state, and the pooled TC globals. */
// local
function xaAcrRtDataConfigIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    align8(),
    label("acr_inited"),
    quadData(0n),
    label("acr_sched_lock"),
    quadData(0n),
    label("acr_nworkers"),
    quadData(0n),
    label("acr_slice_budget"),
    quadData(2000n),
    label("acr_stack_bytes"),
    quadData(262144n),
    label("acr_max_frame"),
    quadData(0n),
    label("acr_guard_bytes"),
    quadData(36864n),
    label("acr_max_live"),
    quadData(100000n),
    label("acr_max_mbox"),
    quadData(1000000n),
    label("acr_workers_ptr"),
    quadData(0n),
    label("acr_tbl_lock"),
    quadData(0n),
    label("acr_tbl_ptr"),
    quadData(0n),
    label("acr_desc_lock"),
    quadData(0n),
    label("acr_desc_ptr"),
    quadData(0n),
    label("acr_desc_end"),
    quadData(0n),
    label("acr_desc_free"),
    quadData(0n),
    label("acr_rr_seed"),
    quadData(0n),
    label("acr_lib_thr_lock"),
    quadData(0n),
    label("acr_lib_thr_tab"),
    quadData(0n),
    label("acr_lib_thr_n"),
    quadData(0n),
    label("acr_lib_map_tab"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_main_lock"),
    quadData(0n),
    label("acr_main_act"),
    quadData(0n),
    label("acr_use_fsgsbase"),
    quadData(0n),
    label("acr_tc_pgsz"),
    quadData(0n),
    label("acr_pool_cap"),
    quadData(64n),
    label("acr_steal_enabled"),
    quadData(1n),
    label("acr_slab_enabled"),
    quadData(1n),
    label("acr_nursery_bytes"),
    quadData(16384n),
    label("acr_nursery_max"),
    quadData(0n),
    label("acr_slab_free"),
    quadData(0n),
    label("acr_slab_lock"),
    quadData(0n),
    label("acr_slab_cur"),
    quadData(0n),
    label("acr_slab_end"),
    quadData(0n),
    label("acr_sarg_lock"),
    quadData(0n),
    label("acr_sarg_free"),
    quadData(0n),
    label("acr_sarg_ptr"),
    quadData(0n),
    label("acr_sarg_end"),
    quadData(0n),
    label("acr_desc_batches"),
    quadData(0n),
    label("acr_sarg_batches"),
    quadData(0n),
    label("acr_slab_batches"),
    quadData(0n),
    label("acr_tcp_lock"),
    quadData(0n),
    label("acr_tcp_free"),
    quadData(0n),
    label("acr_tcp_cur"),
    quadData(0n),
    label("acr_tcp_batches"),
    quadData(0n),
    label("acr_tc_cache"),
    quadData(1024n),
    label("acr_tc_eff_cap"),
    quadData(1024n),
    label("acr_glane_any"),
    quadData(0n)
  );
}

/** Emit the remaining shared state and counters in their original cache-line layout. */
// local
function xaAcrRtDataSharedIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("acr_cblk_lock"),
    quadData(0n),
    label("acr_cblk_ptr"),
    quadData(0n),
    label("acr_cblk_end"),
    quadData(0n),
    label("acr_cblk_free"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_cblk_batches"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_msg_lock"),
    quadData(0n),
    label("acr_msg_head"),
    quadData(0n),
    label("acr_msg_cnt"),
    quadData(0n),
    label("acr_msg_cap"),
    quadData(0n),
    label("acr_msg_batches"),
    quadData(0n),
    label("acr_msg_gact"),
    quadData(0n),
    label("acr_msg_trim_act"),
    quadData(0n),
    label("acr_msg_trim_ns"),
    quadData(0n),
    label("acr_sim_seed"),
    quadData(0n),
    label("acr_sim_rng"),
    quadData(0n),
    label("acr_sim_started"),
    quadData(0n),
    label("acr_sim_tc_oom"),
    quadData(0n),
    label("acr_rmon_lock"),
    quadData(0n),
    label("acr_rmon_head"),
    quadData(0n),
    label("acr_rmon_next_ref"),
    quadData(1n),
    label("acr_next_ref"),
    quadData(1n),
    label("acr_rmon_fl_lock"),
    quadData(0n),
    label("acr_rmon_fl_head"),
    quadData(0n),
    label("acr_rwatch_lock"),
    quadData(0n),
    label("acr_rwatch_head"),
    quadData(0n),
    label("acr_rwatch_cnt"),
    quadData(0n),
    label("acr_rwatch_fl_lock"),
    quadData(0n),
    label("acr_rwatch_fl_head"),
    quadData(0n),
    label("acr_conn_fl_lock"),
    quadData(0n),
    label("acr_conn_fl_head"),
    quadData(0n),
    label("acr_sym_ok"),
    quadData(0n),
    label("acr_sym_down"),
    quadData(0n),
    label("acr_sym_normal"),
    quadData(0n),
    label("acr_sym_error"),
    quadData(0n),
    label("acr_mv_pin_budget"),
    quadData(4096n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_tc_attached"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_live_actors"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_slab_cold_pages"),
    quadData(0n),
    label("acr_slab_warm_count"),
    quadData(0n),
    label("acr_reactor_wshards"),
    quadData(0n),
    label("acr_reactor_nwshards"),
    quadData(0n),
    label("acr_idle_sleepers"),
    quadData(0n),
    label("acr_idle_nappers"),
    quadData(0n),
    label("acr_idle_spinner"),
    quadData(0n),
    label("acr_lib_stopping"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_cap_lock"),
    quadData(0n),
    label("acr_cap_free"),
    quadData(0n),
    label("acr_cap_cnt"),
    quadData(0n),
    label("acr_old_pool_lock"),
    quadData(0n),
    label("acr_old_pool_free"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_old_pool_cnt"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_old_pool_cap"),
    quadData(0n),
    label("acr_old_pool_bytes"),
    quadData(0n),
    label("acr_old_pool_hits"),
    quadData(0n),
    label("acr_old_pool_misses"),
    quadData(0n),
    label("acr_old_pool_dnz"),
    quadData(0n),
    label("acr_old_bkt_act"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_old_bkt_seen"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_old_bkt_ns"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_nur_grown"),
    quadData(0n),
    label("acr_nur_budget"),
    quadData(0n),
    label("acr_wake_stats"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_vdso_clock_fn"),
    quadData(0n),
    label("acr_vdso_clock_clo"),
    quadData(8224n),
    quadData(0n),
    quadData(2n),
    quadData(0n)
  );
}

/** Emit the Wave 12D parked-image template arena and class hints and native main's fan-in lane state. */
// local
function xaAcrRtDataW12dIr(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("acr_stpl_lock"),
    quadData(0n),
    label("acr_stpl_ptr"),
    quadData(0n),
    label("acr_stpl_end"),
    quadData(0n),
    label("acr_stpl_bytes"),
    quadData(0n),
    label("acr_dimg_hints"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_mlane_head"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_mlane_free"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    label("acr_mlane_ovf"),
    quadData(0n),
    label("acr_mlane_pfirst"),
    quadData(0n),
    label("acr_mlane_pcur"),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n),
    quadData(0n)
  );
}

/** Emit forward x86-64 .data IR, ending with the apply-list and actor builtin closures. */
export function xaAcrRtDataIr(): unknown {
  return reverse(
    (() => {
      const __th_1 = null;
      const __th_2 = xaAcrRtDataConfigIr(__th_1);
      const __th_3 = xaAcrRtDataSharedIr(__th_2);
      const __th_4 = xaAcrRtDataW12dIr(__th_3);
      const __th_5 = xaAcrLinksDataIr(__th_4);
      const __th_6 = xaAcrRtDataSleepIr(__th_5);
      const __th_7 = xaRtDataBclo("acr_apply_list_clo", "rt_acr_apply_list_entry", 0n, __th_6);
      const __th_8 = xaRtDataBclo("rt_acr_clo_self", "rt_acr_self", 0n, __th_7);
      const __th_9 = xaRtDataBclo("rt_acr_clo_spawn", "rt_acr_spawn", 2n, __th_8);
      const __th_10 = xaRtDataBclo("rt_acr_clo_send", "rt_acr_send", 2n, __th_9);
      const __th_11 = xaRtDataBclo("rt_acr_clo_recv", "rt_acr_recv", 0n, __th_10);
      const __th_12 = xaRtDataBclo("rt_acr_clo_recv_timeout", "rt_acr_recv_timeout", 1n, __th_11);
      const __th_13 = xaRtDataBclo("rt_acr_clo_recv_mbox_raw", "rt_acr_recv_mbox_raw", 1n, __th_12);
      return xaRtDataBclo("rt_acr_clo_monitor", "rt_acr_monitor", 1n, __th_13);
    })()
  );
}

/** Return the exact list of static .data labels defined by xa-acr-rt-data-ir. */
export function xaAcrRtDataLabels(): unknown {
  return xaAppendFast(
    xaAcrLinksDataLabels(),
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
  );
}

/** Return the exact quad-label relocation targets referenced by xa-acr-rt-data-ir. */
export function xaAcrRtRelocTargets(): unknown {
  return [
    "rt_acr_self",
    "rt_acr_spawn",
    "rt_acr_send",
    "rt_acr_recv",
    "rt_acr_recv_timeout",
    "rt_acr_recv_mbox_raw",
    "rt_acr_monitor",
    "rt_acr_apply_list_entry"
  ];
}

/** Subtract one reduction directly in GS-relative memory without clobbering a register. */
// local
function xaAcrX64DecrementReds(acc: unknown): unknown {
  return xaOp1(
    "ascii",
    bytesConcat([bytesU32(746801253n), bytesByte(37n), bytesU32(122880n), bytesByte(1n)]),
    acc
  );
}

/** Emit the three-instruction poll, preserving the signed <= 0 slow-path check. */
export function xaAcrX64PollIr(): unknown {
  return reverse(xaAsm(null, label("rt_acr_poll"), xaAcrX64DecrementReds, jcc("le", "rt_acr_poll_slow"), ret()));
}

/** Subtract one reduction from the r15-pinned TC (tc-r15 x86-64 Android) without touching %gs or a register. */
// local
function xaAcrX64DecrementRedsR15(acc: unknown): unknown {
  return xaOp1(
    "ascii",
    bytesConcat([bytesByte(73n), bytesByte(131n), bytesByte(175n), bytesU32(122880n), bytesByte(1n)]),
    acc
  );
}

/** Emit the tc-r15 poll fast path (x86-64 Android), with the same signed <= 0 slow-path check. */
// local
function xaAcrX64PollIrR15(): unknown {
  return reverse(xaAsm(null, label("rt_acr_poll"), xaAcrX64DecrementRedsR15, jcc("le", "rt_acr_poll_slow"), ret()));
}

/** Drop a lookup/owner reference; only the last reference takes the freelist lock. */
// local
function xaAcrX64DescReleaseIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_desc_release"),
      movRi(0n, -1n),
      lockXaddMr(7n, 208n, 0n),
      cmpRi(0n, 1n),
      jcc("e", "rt_acr_desc_recycle"),
      ret()
    )
  );
}

/**
 * Raw Linux mremap (x86-64 syscall 25; the SysV 4th argument moves from rcx to r10) for the page-table moves of
 * linear packed-vector sends (rt_acr_mv_detach / rt_acr_mv_adopt), and madvise (28) for their copy fallback.
 */
// local
function xaAcrX64MremapIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_sys_mremap"),
      movRr(10n, 1n),
      movRi(0n, 25n),
      syscall(),
      ret(),
      label("rt_acr_madvise"),
      movRi(0n, 28n),
      syscall(),
      ret()
    )
  );
}

/** Prepend n zero qwords at [rdi+off..] using 16-byte SSE2 movdqu-mx stores of xmm0 (and rax for an odd tail). */
// local
function xaAcrX64ZeroQwords(off: unknown, n: unknown, acc: unknown): unknown {
  if ((n >= 2n)) {
    return xaAcrX64ZeroQwords(al_wrap((off + 16n)), al_wrap((n - 2n)), xaOp3("movdqu-mx", 7n, off, 0n, acc));
  } else if ((n === 1n)) {
    return xaOp3("mov-mr", 7n, off, 0n, acc);
  } else {
    return acc;
  }
}

/**
 * Clear a retired descriptor (32 qwords) or the five control/root regions of an off-stack TC (as xa-acr-a64-clear-ir
 * does) with straight-line 16-byte SSE2 stores of a zeroed xmm0 (and one trailing 8-byte rax store for TC+69792).
 */
// local
function xaAcrX64ClearIr(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_acr_clear_desc"),
      pxorXx(0n, 0n),
      xaAcrX64ZeroQwords(0n, 32n),
      ret(),
      label("rt_acr_clear_tc"),
      pxorXx(0n, 0n),
      xorRr(0n, 0n),
      xaAcrX64ZeroQwords(0n, 64n),
      xaAcrX64ZeroQwords(63392n, 4n),
      xaAcrX64ZeroQwords(65472n, 8n),
      xaAcrX64ZeroQwords(69632n, 21n),
      xaAcrX64ZeroQwords(122880n, 16n),
      ret()
    )
  );
}

/** Combine the context switch, scheduler fast paths, and the off-stack reset helper. */
export function xaAcrRtAsmIr(): unknown {
  return xaAcrRtConcat([
    xaAcrX64SwitchIr(),
    xaAcrX64TrampolineIr(),
    xaAcrX64InitFrameIr(),
    xaAcrX64PollIr(),
    xaAcrX64DescReleaseIr(),
    xaAcrX64ClearIr(),
    xaAcrX64MremapIr()
  ]);
}

/**
 * Combine the tc-r15 (x86-64 Android) context switch and poll with the shared x86-64 ACR stubs: zero %gs access,
 * FSGSBASE or arch_prctl.
 */
export function xaAcrRtAsmIrR15(): unknown {
  return xaAcrRtConcat([
    xaAcrX64SwitchIrR15(),
    xaAcrX64TrampolineIr(),
    xaAcrX64InitFrameIr(),
    xaAcrX64PollIrR15(),
    xaAcrX64DescReleaseIr(),
    xaAcrX64ClearIr(),
    xaAcrX64MremapIr()
  ]);
}

/** Declare handwritten ASM root signatures checked by xa-acr-check-asm-calls. */
export function xaAcrRtAsmRoots(): unknown {
  return [
    ["rt_acr_ctx_switch", ["i64", "i64", "i64"], null],
    ["rt_acr_ctx_init_frame", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_poll", null, null],
    ["rt_acr_desc_release", ["i64"], null],
    ["rt_acr_clear_tc", ["i64"], null],
    ["rt_acr_clear_desc", ["i64"], null],
    ["rt_acr_sys_mremap", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_madvise", ["i64", "i64", "i64"], ["i64"]]
  ];
}

/** Return any stock runtime routines referenced directly from handwritten ASM IR. */
export function xaAcrRtStockAsmRefs(): unknown {
  return null;
}

/** Return static AIR (data ...) forms for ACR env keys, symbols, and diagnostics. */
// local
function xaAcrRtDataForms(): unknown {
  return [[sym("data"), "acr_d_env_workers", "raw", "ALIEN_ACR_WORKERS="], [sym("data"), "acr_d_env_budget", "raw", "ALIEN_ACR_BUDGET="], [sym("data"), "acr_d_env_stack_kb", "raw", "ALIEN_ACR_STACK_KB="], [sym("data"), "acr_d_env_max_live", "raw", "ALIEN_ACR_MAX_LIVE="], [sym("data"), "acr_d_env_max_mbox", "raw", "ALIEN_ACR_MAX_MBOX="], [sym("data"), "acr_d_env_fsgsbase", "raw", "ALIEN_ACR_FSGSBASE="], [sym("data"), "acr_d_env_pool_cap", "raw", "ALIEN_ACR_POOL_CAP="], [sym("data"), "acr_d_env_work_steal", "raw", "ALIEN_ACR_WORK_STEAL="], [sym("data"), "acr_d_env_slab", "raw", "ALIEN_ACR_SLAB="], [sym("data"), "acr_d_env_guard_pages", "raw", "ALIEN_ACR_GUARD_PAGES="], [sym("data"), "acr_d_env_nursery_kb", "raw", "ALIEN_ACR_NURSERY_KB="], [sym("data"), "acr_d_env_nursery_max", "raw", "ALIEN_ACR_NURSERY_MAX="], [sym("data"), "acr_d_env_sim_seed", "raw", "ALIEN_ACR_SIM_SEED="], [sym("data"), "acr_d_env_sim_tc_oom", "raw", "ALIEN_ACR_SIM_TC_OOM="], [sym("data"), "acr_d_env_tc_cache", "raw", "ALIEN_ACR_TC_CACHE="], [sym("data"), "acr_d_env_msg_pool_cap", "raw", "ALIEN_ACR_MSG_POOL_CAP="], [sym("data"), "acr_d_env_old_pool_cap", "raw", "ALIEN_ACR_OLD_POOL_CAP="], [sym("data"), "acr_d_env_no_vdso", "raw", "ALIEN_ACR_NO_VDSO="], [sym("data"), "acr_d_env_wake_stats", "raw", "ALIEN_ACR_WAKE_STATS="], [sym("data"), "acr_d_wake_stat_names", "raw", ("ACR-WAKE-STAT direct_ok  \nACR-WAKE-STAT direct_pair\nACR-WAKE-STAT direct_root\nACR-WAKE-STAT fallback_gc\n" + "ACR-WAKE-STAT delta_img  \nACR-WAKE-STAT delta_wake \nACR-WAKE-STAT lane_push  \n")], [sym("data"), "acr_d_auxv_path", "raw", "/proc/self/auxv"], [sym("data"), "acr_d_vdso_sym_x64", "raw", "__vdso_clock_gettime"], [sym("data"), "acr_d_vdso_sym_a64", "raw", "__kernel_clock_gettime"], [sym("data"), "acr_d_down_normal", "raw", [5n, 4n, 4n, 0n, 0n, 0n, 100n, 111n, 119n, 110n, 5n, 8n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 5n, 4n, 6n, 0n, 0n, 0n, 110n, 111n, 114n, 109n, 97n, 108n]], [sym("data"), "acr_d_down_error", "raw", [5n, 4n, 4n, 0n, 0n, 0n, 100n, 111n, 119n, 110n, 5n, 8n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 5n, 4n, 5n, 0n, 0n, 0n, 101n, 114n, 114n, 111n, 114n, 0n]], [sym("data"), "acr_d_sym_ok", "string", "ok"], [sym("data"), "acr_d_sym_err", "string", "err"], [sym("data"), "acr_d_sym_down", "string", "down"], [sym("data"), "acr_d_sym_normal", "string", "normal"], [sym("data"), "acr_d_sym_error", "string", "error"], [sym("data"), "acr_d_sym_noproc", "string", "noproc"], [sym("data"), "acr_d_msg_not_pid", "string", "Expected pid\n"], [sym("data"), "acr_d_msg_sched_err", "string", "ACR scheduler initialization error\n"], [sym("data"), "acr_d_msg_spawn_err", "string", "ACR actor spawn error\n"], [sym("data"), "acr_d_spawn_list", "string", "spawn: expected proper list, got "], [sym("data"), "acr_d_msg_max_live", "string", "ACR max live actors limit exceeded\n"], [sym("data"), "acr_d_msg_cap_err", "string", "ACR actor capture copy error\n"], [sym("data"), "acr_d_msg_net_err", "string", "Remote actor send is not supported in ACR mode\n"], [sym("data"), "acr_d_msg_not_actor", "string", "Actor operation called from non-actor native thread\n"], [sym("data"), "acr_d_msg_id_ovf", "string", "ACR local actor ID space exhausted\n"], [sym("data"), "acr_d_msg_ref_ovf", "string", "ACR request reference space exhausted\n"], [sym("data"), "acr_d_msg_mbox_full", "string", "ACR actor mailbox capacity exceeded\n"], [sym("data"), "acr_d_msg_mv_timeout", "string", "recv-i64-vec/recv-f64-vec: timed out waiting for a packed vector\n"], [sym("data"), "acr_d_msg_mv_kind", "string", "recv-i64-vec/recv-f64-vec: message is not the expected packed vector\n"], [sym("data"), "acr_d_msg_mv_remap", "string", "ACR linear send: heap pages could not be restored after a failed remap"], [sym("data"), "acr_d_msg_unser", "string", "Unserializable message value\n"], [sym("data"), "acr_d_err_pfx", "string", "Error: "], [sym("data"), "acr_d_nl", "string", "\n"]];
}

/** Emit minor-GC block transfer helper used by rt_acr_park_evac. */
// local
function xaAcrRtAbiParkGcMove(): unknown {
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
          [sym("g0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144n]],
          [sym("g1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152n]],
          [sym("g2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160n]],
          [sym("g3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40n, sym("dst")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n, sym("dst")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48n, [sym("+"), sym("dst"), sym("dlen")]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n, sym("src")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24n, [sym("+"), sym("src"), sym("slen")]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32n, sym("slen")],
        [sym("hp-set"), [sym("+"), sym("src"), sym("slen")]],
        [sym("hl-set"), [sym("+"), sym("src"), sym("slen")]],
        [sym("call-void"), "rt_gc_entry"],
        [
          sym("let"),
          [
            [
              sym("written"),
              sym("i64"),
              [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n], sym("dst")]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n, sym("cns")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24n, [sym("+"), sym("cns"), sym("nsz")]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32n, sym("nsz0")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144n, sym("g0")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152n, sym("g1")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160n, sym("g2")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168n, sym("g3")],
          [sym("ret"), sym("written")]
        ]
      ]
    ]
  ];
}

/** Emit nursery resizing for exhausted and cleanly parked slab actors. */
// local
function xaAcrRtNurseryRoutines(): unknown {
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
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_max"]], 0n]
          ],
          [
            sym("cap"),
            sym("i64"),
            [sym("if"), [sym("<"), sym("policy"), 0n], [sym("-"), 0n, sym("policy")], sym("policy")]
          ],
          [
            sym("base_size"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]
          ],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904n], 0n],
            [sym("=="), sym("ns"), 0n],
            [sym("u<"), sym("size"), sym("base_size")],
            [sym("u>="), sym("size"), sym("cap")],
            [
              sym("and"),
              [sym("=="), sym("want"), 0n],
              [sym("u<"), [sym("tc-load"), sym("gc-bytes-alloc")], [sym("shl"), sym("size"), 2n]]
            ],
            [sym("and"), [sym("!="), sym("sb"), 0n], [sym("!="), sym("sb"), 3n]],
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122896n], 0n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let*"),
          [
            [sym("need2"), sym("i64"), [sym("shl"), sym("want"), 1n]],
            [sym("target"), sym("i64"), [sym("shl"), sym("size"), 1n]]
          ],
          [
            sym("while"),
            [sym("and"), [sym("u<"), sym("target"), sym("need2")], [sym("u<"), sym("target"), sym("cap")]],
            [sym("set!"), sym("target"), [sym("shl"), sym("target"), 1n]]
          ],
          [sym("if"), [sym("u>"), sym("target"), sym("cap")], [sym("set!"), sym("target"), sym("cap")]],
          [
            sym("let*"),
            [
              [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122888n]],
              [
                sym("stk"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("act"), 0n],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("stk"), 0n], [sym("ret"), 0n]],
            [
              sym("let*"),
              [
                [
                  sym("cns"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), sym("stk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48n]],
                    3456n
                  ]
                ],
                [sym("held"), sym("i64"), [sym("if"), [sym("=="), sym("ns"), sym("cns")], 0n, sym("size")]],
                [
                  sym("next"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("<"), sym("policy"), 0n],
                    [
                      sym("if"),
                      [sym("!="), sym("want"), 0n],
                      [sym("call"), "rt_acr_nursery_auto_want", sym("target"), sym("held")],
                      [
                        sym("if"),
                        [sym("u>"), sym("target"), 65536n],
                        [sym("call"), "rt_acr_nursery_auto", sym("target"), sym("held"), sym("surv"), sym("size")],
                        sym("target")
                      ]
                    ],
                    sym("target")
                  ]
                ]
              ],
              [sym("if"), [sym("u>="), sym("size"), sym("next")], [sym("ret"), 0n]],
              [
                sym("let"),
                [[sym("mem"), sym("i64"), [sym("call"), "rt_acr_nur_alloc", sym("next")]]],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("mem"), 0n], [sym("u>"), sym("mem"), -4096n]],
                  [sym("ret"), 0n]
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
                  0n,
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
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n]
          ],
          [
            sym("grown"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0n]
          ],
          [
            sym("bud"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<="), [sym("*"), sym("live"), sym("target")], 4194304n],
            [sym("<="), [sym("+"), [sym("-"), sym("grown"), sym("held")], sym("target")], sym("bud")]
          ],
          [sym("ret"), sym("target")]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("u>"), sym("target"), 65536n],
            [
              sym("or"),
              [sym("u<="), [sym("*"), sym("live"), 65536n], 4194304n],
              [sym("<="), [sym("+"), [sym("-"), sym("grown"), sym("held")], 65536n], sym("bud")]
            ]
          ],
          [sym("ret"), 65536n]
        ],
        [sym("ret"), 0n]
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
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n],
            sym("target")
          ],
          4194304n
        ],
        [sym("ret"), sym("target")]
      ],
      [sym("if"), [sym("u<"), [sym("shl"), sym("surv"), 4n], sym("size")], [sym("ret"), 65536n]],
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
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0n],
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
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0n]
            ],
            sym("target"),
            65536n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_nursery_unspill",
      [[sym("cns"), sym("i64")], [sym("base_size"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("ns"), 0n], [sym("=="), sym("ns"), sym("cns")]],
          [sym("ret")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("hp-get")], sym("ns")],
            [sym("!="), [sym("tc-load"), sym("remset-count")], 0n]
          ],
          [
            sym("let"),
            [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904n, 1n],
            [sym("call-void"), "rt_gc_entry"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904n, 0n]
          ]
        ],
        [sym("set!"), sym("ns"), [sym("tc-load"), sym("nursery-start")]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("ns"), sym("cns")],
            [sym("!="), [sym("hp-get")], sym("ns")],
            [sym("!="), [sym("tc-load"), sym("remset-count")], 0n]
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
            0n,
            [sym("-"), 0n, sym("gsz")]
          ]
        ],
        [sym("tc-store"), sym("nursery-start"), sym("cns")],
        [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("cns"), sym("base_size")]],
        [sym("tc-store"), sym("nursery-size"), sym("base_size")],
        [sym("hp-set"), sym("cns")],
        [sym("hl-set"), [sym("+"), sym("cns"), sym("base_size")]]
      ]
    ]
  ];
}

/**
 * Emit ACR old-gen slab pool idle trimmer and its per-bucket hysteresis; listed with the pool itself in
 * xa-acr-rt-core-routines.
 */
export function xaAcrRtOldPoolMaint(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_old_keep_floor",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("pcap"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0n]
          ],
          [sym("cap"), sym("i64"), [sym("call"), "rt_acr_old_pool_cap"]]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("<="), sym("pcap"), 16n],
            0n,
            [
              sym("if"),
              [sym("<="), sym("cap"), 1048576n],
              0n,
              [sym("if"), [sym("<"), sym("cap"), 4194304n], 1048576n, 4194304n]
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("keep_b"), sym("i64"), [sym("call"), "rt_acr_old_keep_floor"]],
          [sym("ba"), sym("i64"), [sym("sym-addr"), "acr_old_pool_bytes"]],
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
          [sym("now"), sym("i64"), 0n],
          [sym("done"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("keep_b"), 0n],
            [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0n], sym("keep_b")]
          ],
          [sym("ret")]
        ],
        [
          sym("if"),
          [sym("!="), sym("keep_b"), 0n],
          [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("w"), 0n], [sym("=="), sym("keep_b"), 0n]],
          [
            sym("let"),
            [[sym("b"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("b"), 6n],
              [
                sym("let"),
                [
                  [
                    sym("mslot"),
                    sym("i64"),
                    [
                      sym("+"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n],
                      [sym("+"), 127792n, [sym("shl"), sym("b"), 4n]]
                    ]
                  ],
                  [sym("sz"), sym("i64"), [sym("shl"), 65536n, sym("b")]]
                ],
                [
                  sym("while"),
                  [
                    sym("and"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n], 0n],
                    [
                      sym("=="),
                      [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                      0n
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]],
                      [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, sym("nx")],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("mslot")],
                      8n,
                      [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], 1n]
                    ],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0n, [sym("-"), 0n, sym("sz")]],
                    [sym("sys-void"), sym("munmap"), sym("hd"), sym("sz")]
                  ]
                ]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
            ]
          ]
        ],
        [
          sym("while"),
          [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0n], sym("keep_b")],
          [sym("if"), [sym("and"), [sym("=="), sym("w"), 0n], [sym(">="), sym("done"), 16n]], [sym("ret")]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("w"), 0n],
              [
                sym("!="),
                [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                0n
              ]
            ],
            [sym("ret")]
          ],
          [
            sym("let"),
            [[sym("b"), sym("i64"), 5n], [sym("popped"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym(">="), sym("b"), 0n],
              [
                sym("let*"),
                [
                  [sym("sz"), sym("i64"), [sym("shl"), 65536n, sym("b")]],
                  [
                    sym("fp"),
                    sym("i64"),
                    [sym("+"), [sym("sym-addr"), "acr_old_pool_free"], [sym("shl"), sym("b"), 3n]]
                  ],
                  [
                    sym("cp"),
                    sym("i64"),
                    [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3n]]
                  ],
                  [sym("batch"), sym("i64"), 0n],
                  [sym("n"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n], 0n],
                    [
                      sym("or"),
                      [sym("=="), sym("keep_b"), 0n],
                      [sym("!="), [sym("call"), "rt_acr_old_bkt_idle", sym("b"), sym("now")], 0n]
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
                      [sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("cur_b"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0n]],
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]],
                        [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("=="), sym("w"), 0n],
                          [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n], sym("wseq_s")]
                        ],
                        [
                          sym("while"),
                          [
                            sym("and"),
                            [sym(">"), sym("cur_b"), sym("keep_b")],
                            [sym("!="), sym("cur"), 0n],
                            [sym("<"), sym("n"), 4n]
                          ],
                          [
                            sym("let"),
                            [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("batch")],
                            [sym("set!"), sym("batch"), sym("cur")],
                            [sym("set!"), sym("cur"), sym("nx")],
                            [sym("set!"), sym("cnt"), [sym("-"), sym("cnt"), 1n]],
                            [sym("set!"), sym("cur_b"), [sym("-"), sym("cur_b"), sym("sz")]],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                          ]
                        ]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("cur")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, sym("cnt")]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
                    [
                      sym("if"),
                      [sym(">"), sym("n"), 0n],
                      [
                        sym("progn"),
                        [
                          sym("xadd"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("ba")],
                          0n,
                          [sym("-"), 0n, [sym("*"), sym("n"), sym("sz")]]
                        ],
                        [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("n")]],
                        [sym("set!"), sym("popped"), [sym("+"), sym("popped"), sym("n")]],
                        [
                          sym("while"),
                          [sym("!="), sym("batch"), 0n],
                          [
                            sym("let"),
                            [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("batch")], 0n]]],
                            [sym("sys-void"), sym("munmap"), sym("batch"), sym("sz")],
                            [sym("set!"), sym("batch"), sym("nx")]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("b"), [sym("-"), sym("b"), 1n]]
            ],
            [sym("if"), [sym("=="), sym("popped"), 0n], [sym("ret")]]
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
          [sym("o"), sym("i64"), [sym("shl"), sym("b"), 3n]],
          [
            sym("act"),
            sym("i64"),
            [
              sym("load-acq"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_act"], sym("o")]],
              0n
            ]
          ],
          [sym("sp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_seen"], sym("o")]],
          [sym("tp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_ns"], sym("o")]],
          [sym("ts"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n]]
        ],
        [sym("if"), [sym("<="), sym("now"), 0n], [sym("ret"), 1n]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("ts"), 0n],
            [sym("!="), sym("act"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]]
          ],
          [
            sym("progn"),
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n, sym("act")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n, sym("now")],
            [sym("ret"), 0n]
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
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0n],
                  [sym("call"), "rt_acr_old_warm_cap"]
                ],
                10000000n,
                250000000n
              ]
            ],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_old_warm_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
          ]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("<"), sym("nw"), 4n],
            33554432n,
            [sym("if"), [sym(">"), sym("nw"), 64n], 536870912n, [sym("shl"), sym("nw"), 23n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_old_trim_due",
      null,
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
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("keep_b"), 0n], [sym("<="), sym("bytes"), sym("keep_b")]],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [[sym("b"), sym("i64"), 0n], [sym("ts"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("b"), 6n],
            [
              sym("let"),
              [
                [
                  sym("bt"),
                  sym("i64"),
                  [
                    sym("load-acq"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_ns"], [sym("shl"), sym("b"), 3n]]],
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("bt"), 0n],
                  [
                    sym("!="),
                    [
                      sym("load-acq"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3n]]],
                      0n
                    ],
                    0n
                  ],
                  [sym("or"), [sym("=="), sym("ts"), 0n], [sym("<"), sym("bt"), sym("ts")]]
                ],
                [sym("set!"), sym("ts"), sym("bt")]
              ]
            ],
            [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
          ],
          [sym("if"), [sym("=="), sym("ts"), 0n], [sym("ret"), 0n]],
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
                  [sym("if"), [sym("u>"), sym("bytes"), [sym("call"), "rt_acr_old_warm_cap"]], 11000000n, 251000000n]
                ]
              ]
            ],
            [sym("if"), [sym("<="), sym("now"), 0n], [sym("ret"), 0n]],
            [
              sym("ret"),
              [sym("if"), [sym(">"), sym("due"), sym("now")], sym("due"), [sym("+"), sym("now"), 10000000n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the no-TC shutdown drain of the old-gen slab pool (for --acr --lib 0-byte teardown). */
export function xaAcrRtOldPoolDrain(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_old_pool_drain",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("lp"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
          [sym("fbase"), sym("i64"), [sym("sym-addr"), "acr_old_pool_free"]],
          [sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_old_pool_cnt"]],
          [sym("hds"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
          [sym("b"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lp")], 0n, 1n], 0n],
          [
            sym("while"),
            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("lp")], 0n], 0n],
            [sym("spin-hint")]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("b"), 6n],
          [
            sym("storex"),
            sym("i64"),
            [sym("i64->ptr"), sym("hds")],
            sym("b"),
            8n,
            0n,
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("fbase"), [sym("shl"), sym("b"), 3n]]],
              0n
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("fbase"), [sym("shl"), sym("b"), 3n]]],
            0n,
            0n
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("b"), 3n]]],
            0n,
            0n
          ],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_seen"], [sym("shl"), sym("b"), 3n]]],
            0n,
            [
              sym("load-acq"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_act"], [sym("shl"), sym("b"), 3n]]],
              0n
            ]
          ],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_ns"], [sym("shl"), sym("b"), 3n]]],
            0n,
            0n
          ],
          [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_cap"]], 0n, -1n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_hits"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_misses"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lp")], 0n, 0n],
        [sym("set!"), sym("b"), 0n],
        [
          sym("while"),
          [sym("<"), sym("b"), 6n],
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("hds")], sym("b"), 8n, 0n]
              ],
              [sym("sz"), sym("i64"), [sym("shl"), 65536n, sym("b")]]
            ],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [
                sym("let"),
                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                [sym("set!"), sym("cur"), sym("nx")]
              ]
            ]
          ],
          [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Emit heap evacuation before a receiver detaches its parked stack. */
// local
function xaAcrRtAbiParkEvac(): unknown {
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
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122944n]], 0n], 0n],
              [
                sym("+"),
                1n,
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122952n]], 0n], 0n],
                  1n,
                  0n
                ]
              ],
              0n
            ]
          ],
          [
            sym("b0"),
            sym("i64"),
            [
              sym("and"),
              [
                sym("+"),
                [sym("+"), 16n, [sym("shl"), [sym("+"), [sym("-"), sym("nnz0"), sym("sc_drop")], 2n], 3n]],
                15n
              ],
              -16n
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("<"), sym("b0"), 32n], 32n, sym("b0")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_park_evac",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("act"), 0n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n], 0n]
          ],
          [sym("ret")]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n],
            0n
          ],
          [sym("ret")]
        ],
        [
          sym("if"),
          [
            sym("<="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n]
          ],
          [sym("ret")]
        ],
        [
          sym("let*"),
          [
            [sym("stk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n]],
            [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48n]],
            [sym("top"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560n]],
            [sym("cns"), sym("i64"), [sym("+"), sym("top"), 896n]],
            [
              sym("nsz"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("stk"), 0n], [sym("=="), sym("tc"), [sym("+"), sym("stk"), sym("ssz")]]],
            [sym("ret")]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n], 0n],
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n]
            ],
            [sym("ret")]
          ],
          [sym("if"), [sym("=="), [sym("call"), "rt_acr_tc_clean", sym("tc")], 0n], [sym("ret")]],
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120n],
                [sym("+"), sym("cns"), sym("nsz")]
              ],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136n], 512n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 64n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 96n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 280n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 480n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n], 0n]
            ],
            [sym("ret")]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 344n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 352n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 360n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 376n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 384n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 392n], 0n]
            ],
            [sym("ret")]
          ],
          [
            sym("let"),
            [
              [
                sym("sv"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122920n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("sv"), sym("stk")], [sym("u>"), [sym("+"), sym("sv"), 48n], sym("top")]],
              [sym("ret")]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 8n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 16n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 24n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 32n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 40n], 0n]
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
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0n],
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0n]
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
              [sym("os"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40n]],
              [sym("remcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 128n]],
              [sym("nsz0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32n]],
              [sym("sw_sz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 144n, 40n]],
              [sym("tmp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024n]]],
              [sym("hlen"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("used"), 0n],
                [sym(">"), sym("used"), sym("nsz")],
                [sym("u<="), sym("fpv"), sym("stk")],
                [sym("u>="), sym("fpv"), sym("top")]
              ],
              [sym("ret")]
            ],
            [
              sym("if"),
              [sym(">"), [sym("+"), [sym("+"), 96n, [sym("-"), sym("top"), sym("fpv")]], sym("sw_sz")], 2048n],
              [sym("ret")]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("os"), 0n],
                [sym("!="), [sym("call"), "rt_acr_nursery_direct_p", sym("tc"), sym("cns"), sym("used")], 0n]
              ],
              [sym("ret")]
            ],
            [
              sym("if"),
              [sym("=="), sym("os"), 0n],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym(">"), sym("used"), 1024n],
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 104n], 0n],
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 112n], 0n],
                  [sym("!="), sym("remcnt"), 0n]
                ],
                [sym("ret")]
              ],
              [
                sym("if"),
                [
                  sym("u>"),
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n], sym("used")],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48n]
                ],
                [sym("ret")]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym(">"), sym("used"), 0n], [sym("!="), sym("remcnt"), 0n]],
              [
                sym("if"),
                [sym("!="), sym("os"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904n, 1n],
                  [sym("call-void"), "rt_gc_entry"],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904n, 0n]
                ],
                [
                  sym("let"),
                  [
                    [sym("g0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144n]],
                    [sym("g1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152n]],
                    [sym("g2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160n]],
                    [sym("g3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168n]]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40n, sym("tmp")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n, sym("tmp")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48n, [sym("+"), sym("tmp"), sym("used")]],
                  [sym("call-void"), "rt_gc_entry"],
                  [
                    sym("set!"),
                    sym("hlen"),
                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n], sym("tmp")]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144n, sym("g0")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152n, sym("g1")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160n, sym("g2")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168n, sym("g3")]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("soff"), sym("i64"), [sym("+"), 64n, [sym("and"), [sym("+"), sym("hlen"), 15n], -16n]]],
                [sym("stk_est"), sym("i64"), [sym("+"), [sym("-"), sym("top"), sym("fpv")], sym("sw_sz")]],
                [sym("hkey"), sym("i64"), [sym("+"), [sym("shl"), sym("stk_est"), 16n], sym("hlen")]],
                [sym("hc"), sym("i64"), [sym("call"), "rt_acr_dimg_hint", sym("hkey"), 32n]],
                [
                  sym("cls"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("<"), sym("hc"), 32n],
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
                        1n
                      ],
                      6n
                    ]
                  ]
                ],
                [
                  sym("blk"),
                  sym("i64"),
                  [sym("if"), [sym("<="), sym("cls"), 31n], [sym("call"), "rt_acr_cblk_alloc", sym("cls")], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("blk"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">"), sym("hlen"), 0n],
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
                [sym(">"), sym("hlen"), 0n],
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
                      [sym("+"), sym("blk"), 64n],
                      sym("hlen")
                    ]
                  ],
                  [sym("hp-set"), sym("cns")],
                  [sym("hl-set"), [sym("+"), sym("cns"), sym("nsz")]]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n, sym("cls")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 8n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16n, sym("hlen")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24n, 0n],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("blk")],
                56n,
                [sym("or"), sym("hkey"), [sym("if"), [sym("<"), sym("hc"), 32n], [sym("shl"), 1n, 40n], 0n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("hp-get")], sym("cns")],
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 128n], 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24n, 2n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n, sym("blk")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit parked heap restoration and deadline clock helpers. */
// local
function xaAcrRtAbiParkRestore(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_park_restore",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("act"), 0n], [sym("ret")]],
        [
          sym("let"),
          [[sym("blk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n]]],
          [sym("if"), [sym("=="), sym("blk"), 0n], [sym("ret")]],
          [
            sym("let"),
            [
              [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16n]],
              [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24n]],
              [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n]],
              [sym("ne"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24n]],
              [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("hlen"), 0n],
              [
                sym("let"),
                [
                  [sym("g0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144n]],
                  [sym("g1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152n]],
                  [sym("g2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160n]],
                  [sym("g3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168n]],
                  [sym("nsz0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32n]],
                  [sym("hb"), sym("i64"), [sym("+"), sym("blk"), 64n]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40n, sym("ns")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n, sym("ns")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48n, sym("ne")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n, sym("hb")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24n, [sym("+"), sym("hb"), sym("hlen")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32n, sym("hlen")],
                [sym("hp-set"), [sym("+"), sym("hb"), sym("hlen")]],
                [sym("hl-set"), [sym("+"), sym("hb"), sym("hlen")]],
                [sym("call-void"), "rt_gc_entry"],
                [sym("set!"), sym("nb"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n, sym("ns")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 24n, sym("ne")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 32n, sym("nsz0")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 40n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 48n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 56n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 144n, sym("g0")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 152n, sym("g1")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 160n, sym("g2")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 168n, sym("g3")]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym(">"), sym("hlen"), 0n], [sym("=="), [sym("and"), sym("fl"), 2n], 0n]],
              [sym("progn"), [sym("hp-set"), sym("nb")], [sym("hl-set"), sym("ne")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n, 0n],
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
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n, sym("now")]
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
      [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), 1n]],
      [
        sym("if"),
        [sym(">"), sym("rel_ns"), [sym("-"), 9223372036854775807n, sym("now")]],
        [sym("ret"), 9223372036854775807n]
      ],
      [sym("ret"), [sym("+"), sym("now"), sym("rel_ns")]]
    ]
  ];
}

/** Emit parked deadline queue and timer arming routines. */
// local
function xaAcrRtAbiParkTimers(): unknown {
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
        [sym(">"), sym("park_dl"), 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, sym("park_dl")],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144n], 0n],
            [sym("ret"), [sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("park_dl")]]
          ],
          [sym("call-void"), "rt_acr_timer_update_locked", sym("w"), sym("act"), sym("park_dl")],
          [sym("ret"), 1n]
        ]
      ],
      [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, 0n],
      [sym("if"), [sym(">"), sym("park_dl"), -2n], [sym("ret"), 1n]],
      [
        sym("let*"),
        [
          [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]],
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472n]], 0n]
          ],
          [sym("rel"), sym("i64"), [sym("-"), -2n, sym("park_dl")]],
          [sym("tk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144n]]
        ],
        [
          sym("if"),
          [sym(">="), sym("n"), 32n],
          [
            sym("let"),
            [
              [
                sym("dl"),
                sym("i64"),
                [sym("call"), "rt_acr_dl_after", [sym("call"), "rt_acr_clock_now", sym("stc")], sym("rel")]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, sym("dl")],
            [sym("ret"), [sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("dl")]]
          ]
        ],
        [
          sym("let"),
          [[sym("e"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 126488n], [sym("shl"), sym("n"), 5n]]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, -2n],
          [
            sym("if"),
            [sym("=="), sym("n"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126480n]], 0n, sym("tk")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n, sym("act")],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("e")],
            8n,
            [sym("call"), "rt_acr_park_key", sym("act")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16n, sym("rel")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24n, sym("tk")],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("stc"), 126472n]],
            0n,
            [sym("+"), sym("n"), 1n]
          ],
          [sym("ret"), 1n]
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
          [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n], 32n],
          [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 120n], 4294967295n]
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
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472n]], 0n]
          ],
          [sym("i"), sym("i64"), 0n],
          [sym("kept"), sym("i64"), 0n],
          [sym("now"), sym("i64"), 0n],
          [sym("requeued"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [sym("e"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 126488n], [sym("shl"), sym("i"), 5n]]],
              [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n], 4n],
                [
                  sym("=="),
                  [sym("call"), "rt_acr_park_key", sym("act")],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8n]
                ],
                [
                  sym("=="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 8n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]
                ],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n], -2n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144n], 0n]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), sym("all_p"), 0n],
                  [
                    sym(">="),
                    [sym("-"), sym("tk"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("e"), 24n]], 0n]],
                    2n
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), sym("now"), 0n],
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
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16n]
                        ]
                      ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, sym("dl")],
                    [
                      sym("if"),
                      [sym("=="), [sym("call"), "rt_acr_timer_insert_locked", sym("w"), sym("act"), sym("dl")], 0n],
                      [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 0n],
                        [sym("fence")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, 0n],
                        [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                        [sym("set!"), sym("requeued"), 1n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("ke"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 126488n], [sym("shl"), sym("kept"), 5n]]]],
                  [
                    sym("if"),
                    [sym("!="), sym("ke"), sym("e")],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ke")], 0n, sym("act")],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ke")],
                        8n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ke")],
                        16n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ke")],
                        24n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("kept"), [sym("+"), sym("kept"), 1n]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472n]], 0n, sym("kept")],
        [
          sym("if"),
          [sym("!="), sym("kept"), 0n],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("stc"), 126480n]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126512n]], 0n]
          ]
        ],
        [sym("ret"), sym("requeued"), sym("now")]
      ]
    ]
  ];
}

/** Build the empty-mailbox park and timeout branch. */
// local
function xaAcrRtAbiMailboxEmpty(): unknown {
  return [
    sym("if"),
    [sym("=="), sym("m"), 0n],
    [
      sym("progn"),
      [
        sym("if"),
        [sym("=="), sym("is_green"), 0n],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_acr_mlane_take_locked", sym("act")], 0n],
          [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("mlk")], [sym("continue")]]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("skip_lk"), 0n],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("is_green"), 0n], [sym("=="), sym("dl_ns"), -1n]],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_try_recv_handoff", sym("act")], 0n],
            [sym("continue")]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n]
        ]
      ],
      [sym("if"), [sym("=="), sym("dl_ns"), 0n], [sym("ret"), [null], 0n]],
      [
        sym("let"),
        [[sym("now"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("!="), sym("is_green"), 0n],
          [
            sym("if"),
            [sym("!="), sym("dl_ns"), -1n],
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
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n],
                        48n
                      ]
                    ],
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("is_green"), 2n],
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n], -1n]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, 0n],
                  [sym("ret"), [null], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("dl_ns"), -1n],
                [
                  sym("if"),
                  [sym("=="), sym("is_green"), 2n],
                  [
                    sym("set!"),
                    sym("dl_ns"),
                    [
                      sym("call"),
                      "rt_acr_dl_after",
                      [sym("call"), "rt_acr_clock_now", sym("stc")],
                      [sym("-"), -2n, sym("dl_ns")]
                    ]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym(">="),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n],
                      sym("dl_ns")
                    ],
                    [sym("ret"), [null], 0n]
                  ],
                  [sym("set!"), sym("now"), [sym("call"), "rt_acr_clock_now", sym("stc")]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
                    [sym("ret"), [null], 0n]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("dl_ns"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
                [sym("ret"), [null], 0n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("is_green"), 0n],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [
                sym("w"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122896n]], 0n]
              ],
              [sym("sched_rsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 40n]],
              [sym("sched_tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n], 0n],
              [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")]
            ],
            [
              sym("if"),
              [
                sym(">"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n]
              ],
              [sym("call-void"), "rt_acr_park_evac"]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122928n]], 0n, 6n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122936n]], 0n, sym("dl_ns")],
            [
              sym("call-void"),
              "rt_acr_ctx_switch",
              [sym("+"), sym("act"), 24n],
              sym("sched_rsp"),
              sym("sched_tc")
            ],
            [sym("call-void"), "rt_acr_finish_handoff"],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n], 0n],
              [sym("call-void"), "rt_acr_park_restore"]
            ],
            [sym("set!"), sym("tc0"), [sym("tc-load"), sym("base")]],
            [sym("set!"), sym("is_green"), 2n]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_acr_sim_release"],
            [
              sym("let"),
              [[sym("sp"), sym("i64"), 0n]],
              [
                sym("while"),
                [
                  sym("and"),
                  [sym("<"), sym("sp"), 4096n],
                  [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n], 0n],
                  [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_head"]], 0n],
                    0n
                  ],
                  [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_ovf"]], 0n],
                    0n
                  ]
                ],
                [sym("spin-hint")],
                [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1n]]
              ],
              [
                sym("if"),
                [sym(">="), sym("sp"), 4096n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("<"), sym("dl_ns"), 0n],
                      [sym(">="), [sym("-"), sym("dl_ns"), sym("now")], 50000000n]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_acr_msg_pool_trim_idle", 0n, 0n, 0n, -1n],
                      [sym("call-void"), "rt_acr_old_pool_trim_idle", 0n, 0n, 0n, -1n]
                    ]
                  ],
                  [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 120n, 1n],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_head"]], 0n],
                        0n
                      ],
                      [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_ovf"]], 0n],
                        0n
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">"), sym("dl_ns"), 0n],
                      [
                        sym("let*"),
                        [
                          [sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]],
                          [sym("sec"), sym("i64"), [sym("udiv"), sym("rem"), 1000000000n]],
                          [sym("nsec"), sym("i64"), [sym("-"), sym("rem"), [sym("*"), sym("sec"), 1000000000n]]],
                          [sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                        ],
                        [sym("store"), sym("i64"), sym("tsp"), 0n, sym("sec")],
                        [sym("store"), sym("i64"), sym("tsp"), 8n, sym("nsec")],
                        [
                          sym("sys-void"),
                          sym("futex"),
                          [sym("+"), sym("act"), 152n],
                          128n,
                          sym("mseq"),
                          sym("ts_i"),
                          0n,
                          0n
                        ]
                      ],
                      [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152n], 128n, sym("mseq"), 0n, 0n, 0n]
                    ]
                  ],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 120n, 0n]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("continue")]
    ]
  ];
}

/** Build the lock-free private mailbox batch pop (4 KiB immediate page or odd-tagged glane chain). */
// local
function xaAcrRtAbiMailboxPopBatch(): unknown {
  return [sym("progn"), xaAcrLinksRecvPbatchForm(true), [sym("let"), [[sym("sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 232n]]], [sym("if"), [sym("and"), [sym("!="), sym("sp"), 0n], [sym("=="), [sym("and"), sym("sp"), 1n], 0n]], [sym("let*"), [[sym("ri"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24n]], [sym("word"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp")], sym("ri"), 8n, 40n]], [sym("next_i"), sym("i64"), [sym("+"), sym("ri"), 1n]], [sym("p_car"), sym("i64"), 0n], [sym("p_cdr"), sym("i64"), 0n]], [sym("if"), [sym("=="), sym("word"), 4n], [sym("progn"), [sym("set!"), sym("p_car"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp")], [sym("+"), sym("ri"), 1n], 8n, 40n]], [sym("set!"), sym("p_cdr"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp")], [sym("+"), sym("ri"), 2n], 8n, 40n]], [sym("set!"), sym("next_i"), [sym("+"), sym("ri"), 3n]]]], [sym("if"), [sym("<"), sym("next_i"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32n]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24n, sym("next_i")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 224n], 1n]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232n, 0n], [sym("call-void"), "rt_acr_msg_free", sym("sp")]]], [sym("if"), [sym("=="), sym("word"), 4n], [sym("let"), [[sym("vc"), sym("val"), [sym("if"), [sym("=="), sym("p_car"), 6n], [sym("true")], [sym("i64->val"), sym("p_car")]]], [sym("vd"), sym("val"), [sym("if"), [sym("=="), sym("p_cdr"), 6n], [sym("true")], [sym("i64->val"), sym("p_cdr")]]]], [sym("ret"), [sym("call"), "rt_b_cons", sym("vc"), sym("vd")], 1n]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1n]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6n], [sym("true")], [sym("i64->val"), sym("word")]], 1n]]]]];
}

/**
 * Emit the non-parking wire-decode unwind helper for detached ACR mailbox nodes.
 * Allocating the 1-slot unwind entry in its own frame guarantees the slot lives on the current
 * stack even when rt_acr_recv_mbox_impl previously parked and relocated its green-actor stack.
 */
// local
function xaAcrRtAbiRecvDecodeWire(): unknown {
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
          [sym("slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, [sym("or"), sym("m"), 1n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672n]], 0n, sym("slot")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680n]], 0n, 1n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688n]], 0n, 0n],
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
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69720n]], 0n], 0n],
              [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc1")]
            ]
          ],
          [sym("ret"), sym("mv"), sym("ok")]
        ]
      ]
    ]
  ];
}

/** Assemble the mailbox receive loop with its original lock and retry scopes. */
// local
function xaAcrRtAbiMailboxRecv(): unknown {
  return [[sym("routine"), "rt_acr_recv_mbox_impl", [[sym("dl_ns"), sym("i64")]], sym("->"), [sym("val"), sym("i64")], [sym("let"), [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]], [sym("let*"), [[sym("act0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122888n]], 0n]], [sym("is_green"), sym("i64"), [sym("if"), [sym("!="), sym("act0"), 0n], 1n, 0n]], [sym("act"), sym("i64"), [sym("if"), [sym("!="), sym("act0"), 0n], sym("act0"), [sym("call"), "rt_acr_current_actor"]]], [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]], [sym("while"), [sym("=="), 1n, 1n], [sym("if"), [sym("and"), [sym("!="), sym("is_green"), 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]], [sym("ret"), [null], 0n]]], [sym("if"), [sym("!="), sym("is_green"), 0n], [sym("let"), [[sym("hw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122960n]], 0n]]], [sym("if"), [sym("!="), sym("hw"), 0n], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("hw"), 3n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122960n]], 0n, 0n], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 0n], [sym("ret"), [sym("i64->val"), sym("word")], 1n]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1n]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6n], [sym("true")], [sym("i64->val"), sym("word")]], 1n]]]]], xaAcrRtAbiMailboxPopBatch(), [sym("if"), [sym("=="), sym("is_green"), 0n], [sym("let-mv"), [[sym("lw"), sym("i64")], [sym("lok"), sym("i64")]], [sym("call"), "rt_acr_mlane_pop", sym("act")], [sym("if"), [sym("!="), sym("lok"), 0n], [sym("ret"), [sym("if"), [sym("=="), sym("lw"), 6n], [sym("true")], [sym("i64->val"), sym("lw")]], 1n]]]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]], [sym("m"), sym("i64"), 0n], [sym("mseq"), sym("i64"), 0n], [sym("skip_lk"), sym("i64"), 0n]], [sym("if"), [sym("and"), [sym("!="), sym("is_green"), 0n], [sym("!="), sym("dl_ns"), 0n], [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 200n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 72n], 0n], [sym("=="), [sym("shr"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n], 48n], 0n]], [sym("set!"), sym("skip_lk"), 1n]], [sym("if"), [sym("=="), sym("skip_lk"), 0n], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("mlk")]], [sym("let"), [[sym("inline_word"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 200n]]], [sym("if"), [sym("!="), sym("inline_word"), 0n], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("inline_word"), 3n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 200n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n], 1n]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 0n], [sym("ret"), [sym("i64->val"), sym("word")], 1n]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1n]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6n], [sym("true")], [sym("i64->val"), sym("word")]], 1n]]]], [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 72n]], [sym("if"), [sym("!="), sym("m"), 0n], [sym("let"), [[sym("detach"), sym("i64"), 1n], [sym("immediate"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n], [sym("shl"), 1n, 59n]]], [sym("word"), sym("i64"), 0n], [sym("p_car"), sym("i64"), 0n], [sym("p_cdr"), sym("i64"), 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n], 1n]], [sym("if"), [sym("!="), sym("immediate"), 0n], [sym("let*"), [[sym("ri"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n]], [sym("next_i"), sym("i64"), [sym("+"), sym("ri"), 1n]]], [sym("set!"), sym("word"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], sym("ri"), 8n, 40n]], [sym("if"), [sym("=="), sym("word"), 4n], [sym("progn"), [sym("set!"), sym("p_car"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], [sym("+"), sym("ri"), 1n], 8n, 40n]], [sym("set!"), sym("p_cdr"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], [sym("+"), sym("ri"), 2n], 8n, 40n]], [sym("set!"), sym("next_i"), [sym("+"), sym("ri"), 3n]]]], [sym("if"), [sym("<"), sym("next_i"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32n]], [sym("let"), [[sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32n]], [sym("j"), sym("i64"), sym("next_i")], [sym("k"), sym("i64"), 0n]], [sym("while"), [sym("<"), sym("j"), sym("end")], [sym("set!"), sym("j"), [sym("+"), sym("j"), [sym("if"), [sym("=="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("m")], sym("j"), 8n, 40n], 4n], 3n, 1n]]], [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n], sym("k")]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224n, sym("k")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n, sym("next_i")], [sym("set!"), sym("detach"), 2n]]]]], [sym("if"), [sym("!="), sym("detach"), 0n], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 72n, sym("nxt")], [sym("if"), [sym("=="), sym("nxt"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 80n, 0n]]]], [sym("if"), [sym("!="), sym("immediate"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n], [sym("if"), [sym("=="), sym("detach"), 2n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232n, sym("m")]], [sym("if"), [sym("=="), sym("detach"), 1n], [sym("call-void"), "rt_acr_msg_free", sym("m")]], [sym("if"), [sym("=="), sym("word"), 4n], [sym("let"), [[sym("vc"), sym("val"), [sym("if"), [sym("=="), sym("p_car"), 6n], [sym("true")], [sym("i64->val"), sym("p_car")]]], [sym("vd"), sym("val"), [sym("if"), [sym("=="), sym("p_cdr"), 6n], [sym("true")], [sym("i64->val"), sym("p_cdr")]]]], [sym("ret"), [sym("call"), "rt_b_cons", sym("vc"), sym("vd")], 1n]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1n]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6n], [sym("true")], [sym("i64->val"), sym("word")]], 1n]]]], [sym("if"), [sym("!="), sym("is_green"), 0n], [sym("let"), [[sym("gh"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n]]], [sym("if"), [sym("and"), [sym("!="), [sym("shr"), sym("gh"), 48n], 0n], [sym("=="), [sym("and"), sym("gh"), 1n], 0n]], [sym("let"), [[sym("c"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n, 2n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n], [sym("let"), [[sym("cnt"), sym("i64"), [sym("shr"), sym("c"), 48n]], [sym("f"), sym("i64"), [sym("call"), "rt_acr_mlane_reverse", [sym("and"), sym("c"), 281474976710652n]]]], [sym("if"), [sym("!="), sym("f"), 0n], [sym("let"), [[sym("word"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("f")], 8n]], [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("f")], 0n]]], [sym("if"), [sym("!="), sym("nx"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224n, [sym("-"), sym("cnt"), 1n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232n, [sym("or"), sym("nx"), 1n]]]], [sym("call-void"), "rt_acr_mlane_ret_one", sym("f")], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 0n], [sym("ret"), [sym("i64->val"), sym("word")], 1n]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")], 1n]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6n], [sym("true")], [sym("i64->val"), sym("word")]], 1n]]], [sym("continue")]]]]], [sym("set!"), sym("mseq"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n]]]]]], xaAcrRtAbiMailboxEmpty(), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n], [sym("if"), [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n], [sym("shl"), 1n, 57n]], 0n], [sym("let"), [[sym("av"), sym("val"), [sym("call"), "rt_acr_mv_adopt", sym("m")]]], [sym("ret"), sym("av"), 1n]]], [sym("let-mv"), [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]], [sym("call"), "rt_acr_recv_decode_wire", sym("m")], [sym("if"), [sym("!="), sym("ok"), 0n], [sym("ret"), sym("mv"), 1n]]]]], [sym("ret"), [null], 0n]]]]];
}

/** Emit the current actor PID builtin. */
// local
function xaAcrRtAbiSelf(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_self",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 32n],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [
            sym("nid"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
          ],
          [
            sym("lid"),
            sym("i64"),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n], 4294967295n]
          ],
          [sym("raw"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32n], sym("lid")]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("p"), 0n],
          [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 4168n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("raw")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ]
  ];
}

/** Emit a process-wide correlation reference allocator that saturates rather than recycling ids. */
// local
function xaAcrRtAbiMakeRef(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_make_ref",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 32n],
      [
        sym("let*"),
        [
          [sym("word"), sym("i64"), [sym("sym-addr"), "acr_next_ref"]],
          [sym("next"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("word")], 0n]]
        ],
        [
          sym("while"),
          [sym("<="), sym("next"), 1152921504606846975n],
          [
            sym("let-mv"),
            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
            [
              sym("cas"),
              sym("i64"),
              [sym("i64->ptr"), sym("word")],
              0n,
              sym("next"),
              [sym("+"), sym("next"), 1n]
            ],
            [sym("if"), sym("ok"), [sym("ret"), [sym("fix-word"), [sym("shl"), sym("next"), 3n]]]],
            [sym("set!"), sym("next"), sym("old")]
          ]
        ],
        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_ref_ovf"]],
        [sym("ret"), [null]]
      ]
    ]
  ];
}

/** Build descriptor initialization, publication, and failure cleanup. */
// local
function xaAcrRtAbiSpawnPublish(): unknown {
  return [
    sym("let"),
    [
      [sym("c_fn"), sym("val"), sym("fn_keep")],
      [sym("cap_b"), sym("i64"), 0n],
      [sym("cap_bump"), sym("i64"), 0n],
      [sym("cap_e"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("slab"), 0n], [sym("!="), sym("tc"), 0n]],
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
          [sym("if"), [sym("<"), sym("cap_b"), 0n], 0n, [sym("call"), "rt_acr_desc_alloc"]]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("act"), 0n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), sym("tc"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
              [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
              [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
              [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
              [sym("if"), [sym("!="), sym("slab"), 0n], [sym("call-void"), "rt_acr_tc_put", sym("tc")]]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("cap_b"), 0n],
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
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n],
          [sym("if"), [sym("u>"), sym("amsg"), 15n], [sym("call-void"), "rt_w2p_msg_free", sym("amsg")]],
          [
            sym("if"),
            [sym("and"), [sym("<"), sym("cap_b"), 0n], [sym("!="), sym("cap_b"), -3n]],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_cap_err"]],
            [sym("call-void"), "rt_gc_oom"]
          ],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [sym(">"), sym("cap_b"), 0n],
        [
          sym("let"),
          [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
          [sym("store"), sym("i64"), sym("tp"), 40n, sym("cap_b")],
          [sym("store"), sym("i64"), sym("tp"), 48n, sym("cap_e")],
          [sym("store"), sym("i64"), sym("tp"), 56n, sym("cap_bump")],
          [sym("store"), sym("i64"), sym("tp"), 64n, 0n],
          [sym("store"), sym("i64"), sym("tp"), 72n, 0n]
        ]
      ],
      [
        sym("if"),
        [sym("u>"), sym("amsg"), 15n],
        [sym("set!"), sym("amsg"), [sym("call"), "rt_acr_sarg_compact", sym("amsg")]]
      ],
      [
        sym("let"),
        [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
        [sym("store"), sym("i64"), sym("ap"), 0n, sym("lid")],
        [sym("store"), sym("i64"), sym("ap"), 8n, sym("widx")],
        [sym("store"), sym("i64"), sym("ap"), 16n, 0n],
        [sym("store"), sym("i64"), sym("ap"), 32n, sym("tc")],
        [sym("store"), sym("i64"), sym("ap"), 40n, sym("stk")],
        [sym("store"), sym("i64"), sym("ap"), 48n, sym("stk_bytes")],
        [sym("store-rel"), sym("i64"), sym("ap"), 88n, 1n],
        [sym("store"), sym("val"), sym("ap"), 104n, sym("c_fn")],
        [sym("store"), sym("i64"), sym("ap"), 112n, sym("amsg")],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("amsg"), 0n], [sym("u<="), sym("amsg"), 15n]],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("ap"), 224n, sym("sw0")],
            [sym("store"), sym("i64"), sym("ap"), 232n, sym("sw1")]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("slab"), 0n],
          [sym("store"), sym("i64"), sym("ap"), 24n, 0n],
          [
            sym("let"),
            [
              [
                sym("srsp"),
                sym("i64"),
                [sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("ns0"), sym("rb0")]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24n, sym("srsp")]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("cur_w"), 0n], [sym("=="), sym("w"), sym("cur_w")]],
        [
          sym("let"),
          [[sym("old_cached"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104n]]],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208n, 1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104n, sym("act")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 112n, sym("lid")],
          [
            sym("if"),
            [sym("!="), sym("old_cached"), 0n],
            [sym("call-void"), "rt_acr_desc_release", sym("old_cached")]
          ]
        ]
      ],
      [sym("call-void"), "rt_acr_tbl_insert", sym("act")],
      [sym("call-void"), "rt_acr_spawn_enqueue", sym("w"), sym("cur_w"), sym("act")],
      [sym("ret"), sym("pid_val")]
    ]
  ];
}

/** Emit worker-local live-actor credit reservation, cold reclaim, and sticky peer placement helpers for rt_acr_spawn. */
// local
function xaAcrRtAbiSpawnHelpers(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_live_reclaim_all",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
          ],
          [
            sym("warr"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
          ],
          [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]]],
          [sym("tot"), sym("i64"), 0n],
          [sym("k"), sym("i64"), 0n]
        ],
        [sym("if"), [sym("=="), sym("warr"), 0n], [sym("ret"), 0n]],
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
                  [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("k"), 192n]]],
                  48n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("stc"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("tk"),
                    sym("i64"),
                    [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127592n]], 0n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("tk"), 0n],
                  [
                    sym("progn"),
                    [sym("xadd"), sym("i64"), sym("lp"), 0n, [sym("-"), 0n, sym("tk")]],
                    [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("tk")]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("tot"), 0n],
          [
            sym("let"),
            [
              [
                sym("tc_c"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("<="), [sym("load"), sym("i64"), sym("lp"), 0n], [sym("shr"), sym("tc_c"), 1n]],
                [
                  sym("!="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n],
                  sym("tc_c")
                ]
              ],
              [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                0n,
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
          [sym("!="), sym("cur_w"), 0n],
          [
            sym("let*"),
            [
              [
                sym("cp"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48n], 127592n]
                ]
              ],
              [sym("cr"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("cr"), 0n],
              [
                sym("let-mv"),
                [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                [sym("cas"), sym("i64"), sym("cp"), 0n, sym("cr"), [sym("-"), sym("cr"), 1n]],
                [
                  sym("if"),
                  sym("ok"),
                  [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 0n]]],
                    [
                      sym("ret"),
                      [sym("if"), [sym("<"), sym("v"), sym("max_l")], sym("v"), [sym("-"), sym("max_l"), 1n]]
                    ]
                  ],
                  [sym("set!"), sym("cr"), sym("seen")]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("cur0"), sym("i64"), [sym("load-acq"), sym("i64"), sym("lp"), 0n]]],
              [
                sym("if"),
                [sym("and"), [sym(">"), sym("cur0"), 256n], [sym(">="), sym("max_l"), 1024n]],
                [
                  sym("let*"),
                  [
                    [
                      sym("nw_l"),
                      sym("i64"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
                    ],
                    [sym("guard"), sym("i64"), [sym("*"), sym("nw_l"), 96n]],
                    [
                      sym("efl"),
                      sym("i64"),
                      [sym("if"), [sym(">"), sym("nw_l"), 32n], [sym("shl"), sym("nw_l"), 1n], 64n]
                    ]
                  ],
                  [
                    sym("while"),
                    [
                      sym("and"),
                      [sym(">"), sym("cur0"), 256n],
                      [sym(">"), [sym("-"), sym("max_l"), sym("cur0")], sym("guard")],
                      [sym("<="), [sym("+"), sym("cur0"), 32n], sym("max_l")]
                    ],
                    [
                      sym("let-mv"),
                      [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                      [sym("cas"), sym("i64"), sym("lp"), 0n, sym("cur0"), [sym("+"), sym("cur0"), 32n]],
                      [
                        sym("if"),
                        sym("ok"),
                        [
                          sym("let"),
                          [
                            [
                              sym("tc_c"),
                              sym("i64"),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n]
                            ]
                          ],
                          [sym("xadd"), sym("i64"), sym("cp"), 0n, 31n],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym(">"), sym("tc_c"), sym("efl")],
                              [sym(">"), [sym("+"), sym("cur0"), 32n], [sym("+"), sym("tc_c"), 128n]],
                              [
                                sym(">"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n],
                                sym("efl")
                              ]
                            ],
                            [
                              sym("store-rel"),
                              sym("i64"),
                              [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                              0n,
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
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n]
            ],
            [
              sym("nw_s"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
            ],
            [
              sym("efl"),
              sym("i64"),
              [sym("if"), [sym(">"), sym("nw_s"), 32n], [sym("shl"), sym("nw_s"), 1n], 64n]
            ]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("lp"), 0n]]],
              [
                sym("while"),
                [sym("<"), sym("cur"), sym("max_l")],
                [
                  sym("let-mv"),
                  [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                  [sym("cas"), sym("i64"), sym("lp"), 0n, sym("cur"), [sym("+"), sym("cur"), 1n]],
                  [
                    sym("if"),
                    sym("ok"),
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym(">"), sym("cur"), [sym("+"), sym("tc_c"), 128n]],
                          [sym(">"), sym("tc_c"), sym("efl")],
                          [
                            sym(">"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n],
                            sym("efl")
                          ]
                        ],
                        [
                          sym("store-rel"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                          0n,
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
                  [sym("=="), [sym("call"), "rt_acr_live_reclaim_all"], 0n],
                  [sym(">="), [sym("load-acq"), sym("i64"), sym("lp"), 0n], sym("max_l")]
                ],
                [sym("ret"), -1n]
              ]
            ]
          ]
        ],
        [sym("ret"), -1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_live_put",
      [[sym("stc"), sym("i64")], [sym("flush_all"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127592n]]],
          [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]]]
        ],
        [
          sym("if"),
          [sym("!="), sym("flush_all"), 0n],
          [
            sym("let"),
            [[sym("tk"), sym("i64"), [sym("xchg"), sym("i64"), sym("cp"), 0n, 0n]]],
            [
              sym("if"),
              [sym(">"), sym("tk"), 0n],
              [
                sym("let*"),
                [
                  [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0n, [sym("-"), 0n, sym("tk")]]],
                  [
                    sym("tc_c"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("<="), [sym("-"), sym("prev_r"), sym("tk")], [sym("shr"), sym("tc_c"), 1n]],
                    [
                      sym("!="),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n],
                      sym("tc_c")
                    ]
                  ],
                  [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                    0n,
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
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_live"]], 0n]
            ],
            [
              sym("guard"),
              sym("i64"),
              [
                sym("*"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n],
                96n
              ]
            ],
            [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 0n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("load-acq"), sym("i64"), sym("cp"), 0n], 0n],
              [
                sym("or"),
                [sym("<="), sym("cur"), 256n],
                [sym("<="), [sym("-"), sym("max_l"), sym("cur")], sym("guard")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0n, -1n]],
                [
                  sym("tc_c"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("<="), [sym("-"), sym("prev_r"), 1n], [sym("shr"), sym("tc_c"), 1n]],
                  [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n],
                    sym("tc_c")
                  ]
                ],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                  0n,
                  sym("tc_c")
                ]
              ],
              [sym("ret")]
            ]
          ],
          [
            sym("let"),
            [[sym("cr"), sym("i64"), [sym("+"), [sym("xadd"), sym("i64"), sym("cp"), 0n, 1n], 1n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("max_l"), 1024n],
                [sym("<="), [sym("-"), sym("max_l"), [sym("load"), sym("i64"), sym("lp"), 0n]], sym("guard")]
              ],
              [
                sym("let"),
                [[sym("tk"), sym("i64"), [sym("xchg"), sym("i64"), sym("cp"), 0n, 0n]]],
                [
                  sym("if"),
                  [sym(">"), sym("tk"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0n, [sym("-"), 0n, sym("tk")]]],
                      [
                        sym("tc_c"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("<="), [sym("-"), sym("prev_r"), sym("tk")], [sym("shr"), sym("tc_c"), 1n]],
                        [
                          sym("!="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n],
                          sym("tc_c")
                        ]
                      ],
                      [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                        0n,
                        sym("tc_c")
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("cr"), 64n],
                [
                  sym("let-mv"),
                  [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                  [sym("cas"), sym("i64"), sym("cp"), 0n, sym("cr"), [sym("-"), sym("cr"), 32n]],
                  [
                    sym("if"),
                    sym("ok"),
                    [
                      sym("let*"),
                      [
                        [sym("prev_r"), sym("i64"), [sym("xadd"), sym("i64"), sym("lp"), 0n, -32n]],
                        [
                          sym("tc_c"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("<="), [sym("-"), sym("prev_r"), 32n], [sym("shr"), sym("tc_c"), 1n]],
                          [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n],
                            sym("tc_c")
                          ]
                        ],
                        [
                          sym("store-rel"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]],
                          0n,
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
  ];
}

/** Emit sticky peer worker selection helper for deep green spawners (kept under 150 LOC per def-). */
// local
function xaAcrRtAbiSpawnPick(): unknown {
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
          [sym("moff"), sym("i64"), [sym("if"), [sym("!="), sym("cur_w"), 0n], 152n, 56n]],
          [sym("s"), sym("i64"), 0n],
          [sym("rp"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("cur_w"), 0n],
          [
            sym("progn"),
            [
              sym("set!"),
              sym("rp"),
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48n], 127568n]
            ],
            [
              sym("let*"),
              [
                [sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0n]],
                [sym("rem"), sym("i64"), [sym("and"), sym("st"), 15n]],
                [sym("sw"), sym("i64"), [sym("and"), [sym("shr"), sym("st"), 4n], 255n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), sym("rem"), 0n],
                  [sym("<"), sym("sw"), sym("nw")],
                  [sym("!="), sym("sw"), sym("my_idx")]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0n, [sym("-"), sym("st"), 1n]],
                  [sym("ret"), sym("sw")]
                ]
              ],
              [sym("set!"), sym("s"), [sym("shr"), sym("st"), 12n]]
            ]
          ],
          [
            sym("set!"),
            sym("s"),
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rr_seed"]], 0n, 1n]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("p2"), sym("b1"), [sym("=="), [sym("and"), sym("nw"), [sym("-"), sym("nw"), 1n]], 0n]],
            [
              sym("i1"),
              sym("i64"),
              [
                sym("if"),
                sym("p2"),
                [sym("and"), sym("s"), [sym("-"), sym("nw"), 1n]],
                [sym("urem"), sym("s"), sym("nw")]
              ]
            ],
            [sym("h"), sym("i64"), [sym("shr"), [sym("*"), sym("s"), 2654435761n], 16n]],
            [sym("d"), sym("i64"), [sym("+"), 1n, [sym("urem"), sym("h"), [sym("-"), sym("nw"), 1n]]]],
            [
              sym("i2"),
              sym("i64"),
              [
                sym("if"),
                sym("p2"),
                [sym("and"), [sym("+"), sym("i1"), sym("d")], [sym("-"), sym("nw"), 1n]],
                [sym("urem"), [sym("+"), sym("i1"), sym("d")], sym("nw")]
              ]
            ],
            [
              sym("l1"),
              sym("i64"),
              [
                sym("load-acq"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i1"), 192n]]],
                sym("moff")
              ]
            ],
            [
              sym("l2"),
              sym("i64"),
              [
                sym("load-acq"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i2"), 192n]]],
                sym("moff")
              ]
            ],
            [sym("pick0"), sym("i64"), [sym("if"), [sym("<="), sym("l1"), sym("l2")], sym("i1"), sym("i2")]],
            [
              sym("pick"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("cur_w"), 0n], [sym("=="), sym("pick0"), sym("my_idx")]],
                [
                  sym("if"),
                  sym("p2"),
                  [sym("and"), [sym("+"), sym("pick0"), 1n], [sym("-"), sym("nw"), 1n]],
                  [sym("urem"), [sym("+"), sym("pick0"), 1n], sym("nw")]
                ],
                sym("pick0")
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("rp"), 0n],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("rp")],
              0n,
              [
                sym("or"),
                [sym("shl"), [sym("+"), sym("s"), 1n], 12n],
                [sym("or"), [sym("shl"), sym("pick"), 4n], 15n]
              ]
            ]
          ],
          [sym("ret"), sym("pick")]
        ]
      ]
    ]
  ];
}

/** Assemble the actor spawn builtin with unchanged allocation and cleanup scopes. */
// local
function xaAcrRtAbiSpawn(): unknown {
  return [[sym("routine"), "rt_acr_spawn", [[sym("fn"), sym("val")], [sym("args"), sym("val")]], sym("->"), [sym("val")], [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("progn"), [sym("if"), [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n], [sym("tailcall"), "rt_w2p_sb_cap_err_val"]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_spawn_err"]], [sym("ret"), [null]]]], [sym("if"), [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n], [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]], [sym("let"), [[sym("cur"), sym("i64"), [sym("val->i64"), sym("args")]]], [sym("while"), [sym("=="), [sym("and"), sym("cur"), 7n], 1n], [sym("set!"), sym("cur"), [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]]], [sym("if"), [sym("!="), sym("cur"), 7n], [sym("progn"), [sym("call-void"), "rt_err_expects", [sym("data"), "acr_d_spawn_list"], sym("cur")], [sym("ret"), [null]]]]], [sym("if"), [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n], 2n], 0n], [sym("progn"), [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]], [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("args")]]]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_inited"]], 0n], 0n], [sym("call-void"), "rt_acr_ensure_sched"]], [sym("let*"), [[sym("fn_keep"), sym("val"), sym("fn")], [sym("args_keep"), sym("val"), sym("args")], [sym("live0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n]], [sym("lid"), sym("i64"), [sym("if"), [sym(">"), sym("live0"), 256n], [sym("call"), "rt_acr_alloc_lid"], [sym("call"), "rt_w2p_alloc_local_id"]]]], [sym("if"), [sym("or"), [sym("<="), sym("lid"), 0n], [sym("u>="), sym("lid"), 4294967295n]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_id_ovf"]], [sym("ret"), [null]]]], [sym("let*"), [[sym("nid"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]], [sym("raw_pid"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32n], [sym("and"), sym("lid"), 4294967295n]]], [sym("pid_p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]], [sym("if"), [sym("=="), sym("pid_p"), 0n], [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pid_p")], 0n, 4168n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pid_p")], 8n, sym("raw_pid")], [sym("let"), [[sym("pid_val"), sym("val"), [sym("i64->val"), [sym("or"), sym("pid_p"), 5n]]]], [sym("let-mv"), [[sym("stag"), sym("i64")], [sym("sw0"), sym("i64")], [sym("sw1"), sym("i64")]], [sym("call"), "rt_acr_sarg_try_inline", sym("args_keep")], [sym("let*"), [[sym("amsg"), sym("i64"), [sym("if"), [sym(">="), sym("stag"), 0n], sym("stag"), [sym("call"), "rt_acr_wire_encode", sym("args_keep"), 256n]]], [sym("cur_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]], [sym("max_l"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_live"]], 0n]], [sym("prev_l"), sym("i64"), 0n]], [sym("if"), [sym("and"), [sym("<="), sym("live0"), 256n], [sym(">"), sym("max_l"), 384n], [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n], 256n]], [sym("progn"), [sym("set!"), sym("prev_l"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, 1n]], [sym("if"), [sym(">="), sym("prev_l"), sym("max_l")], [sym("progn"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n], [sym("set!"), sym("prev_l"), [sym("call"), "rt_acr_live_take", sym("cur_w"), sym("max_l")]]]]], [sym("set!"), sym("prev_l"), [sym("call"), "rt_acr_live_take", sym("cur_w"), sym("max_l")]]], [sym("if"), [sym("<"), sym("prev_l"), 0n], [sym("progn"), [sym("if"), [sym("u>"), sym("amsg"), 15n], [sym("call-void"), "rt_acr_msg_free", sym("amsg")]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_max_live"]], [sym("ret"), [null]]]], [sym("let*"), [[sym("nw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]], [sym("warr"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]], [sym("widx"), sym("i64"), [sym("if"), [sym("!="), sym("cur_w"), 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 72n], 0n]]], [sym("let"), [[sym("cdep_s"), sym("i64"), 0n]], [sym("if"), [sym("!="), sym("cur_w"), 0n], [sym("let"), [[sym("cl_ds0"), sym("i64"), 0n]], xaAcrClOwnerDepthForm(sym("cur_w"), sym("cl_ds0")), [sym("set!"), sym("cdep_s"), [sym("+"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 152n], sym("cl_ds0")]]]], [sym("if"), [sym("and"), [sym(">"), sym("nw"), 1n], [sym("or"), [sym("=="), sym("cur_w"), 0n], [sym(">="), sym("cdep_s"), 64n]]], [sym("set!"), sym("widx"), [sym("call"), "rt_acr_spawn_pick_w", sym("cur_w"), sym("nw"), sym("warr"), sym("widx")]]]], [sym("let*"), [[sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192n]]], [sym("stk_bytes"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0n]], [sym("nur_bytes"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]], [sym("slab"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n]], [sym("stk"), sym("i64"), 0n], [sym("tc"), sym("i64"), 0n], [sym("ns0"), sym("i64"), 0n], [sym("rb0"), sym("i64"), 0n]], [sym("if"), [sym("and"), [sym("=="), sym("slab"), 0n], [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0n], 0n]], [sym("let"), [[sym("pk"), sym("i64"), 0n]], [sym("while"), [sym("<"), sym("pk"), sym("nw")], [sym("let"), [[sym("pw"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), [sym("urem"), [sym("+"), sym("widx"), sym("pk")], sym("nw")], 192n]]]], [sym("if"), [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("pw")], 136n], 0n], [sym("let-mv"), [[sym("ptc"), sym("i64")], [sym("psb"), sym("i64")], [sym("pns"), sym("i64")], [sym("prb"), sym("i64")]], [sym("call"), "rt_acr_pool_pop", sym("pw"), sym("stk_bytes")], [sym("if"), [sym("!="), sym("ptc"), 0n], [sym("progn"), [sym("set!"), sym("tc"), sym("ptc")], [sym("set!"), sym("stk"), sym("psb")], [sym("set!"), sym("ns0"), sym("pns")], [sym("set!"), sym("rb0"), sym("prb")], [sym("break")]]]]]], [sym("set!"), sym("pk"), [sym("+"), sym("pk"), 1n]]]]], [sym("if"), [sym("and"), [sym("=="), sym("tc"), 0n], [sym("or"), [sym("=="), sym("slab"), 0n], [sym("<="), sym("prev_l"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n]]]], [sym("let-mv"), [[sym("astk"), sym("i64")], [sym("atc"), sym("i64")], [sym("ans"), sym("i64")], [sym("arb"), sym("i64")]], [sym("call"), "rt_acr_alloc_actor_region"], [sym("set!"), sym("stk"), sym("astk")], [sym("set!"), sym("tc"), sym("atc")], [sym("set!"), sym("ns0"), sym("ans")], [sym("set!"), sym("rb0"), sym("arb")], [sym("if"), [sym("=="), sym("stk"), 0n], [sym("progn"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n], [sym("if"), [sym("u>"), sym("amsg"), 15n], [sym("call-void"), "rt_acr_msg_free", sym("amsg")]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_spawn_err"]], [sym("ret"), [null]]]]]], [sym("if"), [sym("=="), sym("slab"), 0n], [sym("progn"), [sym("set!"), sym("ns0"), [sym("+"), sym("tc"), 123008n]], [sym("set!"), sym("rb0"), [sym("+"), sym("ns0"), sym("nur_bytes")]]], [sym("if"), [sym("!="), [sym("call"), "rt_acr_fn_needs_tc", sym("fn_keep")], 0n], [sym("progn"), [sym("set!"), sym("tc"), [sym("call"), "rt_acr_tc_fresh"]], [sym("if"), [sym("=="), sym("tc"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_free_actor_region", sym("stk"), 0n, sym("ns0"), sym("rb0"), sym("stk_bytes")], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n, -1n], [sym("if"), [sym("u>"), sym("amsg"), 15n], [sym("call-void"), "rt_acr_msg_free", sym("amsg")]], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_spawn_err"]], [sym("ret"), [null]]]]]]], xaAcrRtAbiSpawnPublish()]]]]]]]]];
}

/** Emit local and remote actor message delivery. */
// local
function xaAcrRtAbiSend(): unknown {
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
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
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
            [sym("!="), [sym("and"), sym("wp"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 0n], 248n],
              72n
            ]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("raw_pid"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 8n]
            ],
            [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32n]],
            [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295n]],
            [sym("cur_tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [
              sym("cur_act"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122888n]], 0n]
            ],
            [sym("mw"), sym("i64"), [sym("val->i64"), sym("msg")]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("cur_act"), 0n],
              [sym("=="), sym("dst_node"), 0n],
              [sym("=="), [sym("and"), sym("mw"), 7n], 0n],
              [sym("!="), sym("dst_local"), 1n]
            ],
            [
              sym("let*"),
              [
                [
                  sym("cw0"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122896n]], 0n]
                ],
                [
                  sym("ac0"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944n]], 0n]
                ],
                [
                  sym("ac0_ok"),
                  sym("b1"),
                  [
                    sym("and"),
                    [sym("!="), sym("ac0"), 0n],
                    [
                      sym("=="),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122952n]], 0n],
                      sym("dst_local")
                    ],
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ac0")], 88n], 0n]
                  ]
                ],
                [
                  sym("wc0"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("and"), [sym("not"), sym("ac0_ok")], [sym("!="), sym("cw0"), 0n]],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw0")], 104n],
                    0n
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
                        [sym("!="), sym("wc0"), 0n],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw0")], 112n], sym("dst_local")],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wc0")], 88n], 0n]
                      ],
                      sym("wc0"),
                      0n
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("hit"), 0n],
                [
                  sym("let"),
                  [[sym("d0"), sym("i64"), [sym("call"), "rt_acr_deliver_imm_fast", sym("hit"), sym("mw"), sym("cw0")]]],
                  [
                    sym("if"),
                    [sym("=="), sym("d0"), -2n],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("d0"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [sym("ret"), sym("msg")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("cur_act"), 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
                  0n
                ],
                [sym("call-void"), "rt_w2p_enter_multicore"]
              ],
              [sym("call"), "rt_acr_current_actor"]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("dst_node"), 0n],
            [
              sym("if"),
              [
                sym("!="),
                sym("dst_node"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
              ],
              [
                sym("impl"),
                [
                  sym("acr-no-node"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_no_peer"]],
                  [sym("ret"), [null]]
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
              [sym("pair_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
              [sym("imm"), sym("i64"), 1n],
              [sym("enc"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("mw"), 7n], 0n],
              [sym("set!"), sym("enc"), sym("mw")],
              [
                sym("let"),
                [[sym("true_w"), sym("i64"), [sym("val->i64"), [sym("true")]]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), [sym("and"), sym("mw"), 7n], 3n],
                    [sym("=="), sym("mw"), 7n],
                    [sym("=="), sym("mw"), sym("true_w")]
                  ],
                  [sym("set!"), sym("enc"), [sym("if"), [sym("=="), sym("mw"), sym("true_w")], 6n, sym("mw")]],
                  [
                    sym("progn"),
                    [sym("set!"), sym("imm"), 0n],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("mw"), 7n], 1n],
                      [
                        sym("let"),
                        [
                          [sym("cw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("mw"), 1n]], 8n]],
                          [
                            sym("dw"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("mw"), 1n]], 16n]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [
                              sym("or"),
                              [sym("=="), [sym("and"), sym("cw"), 7n], 0n],
                              [sym("=="), [sym("and"), sym("cw"), 7n], 3n],
                              [sym("=="), sym("cw"), 7n],
                              [sym("=="), sym("cw"), sym("true_w")]
                            ],
                            [
                              sym("or"),
                              [sym("=="), [sym("and"), sym("dw"), 7n], 0n],
                              [sym("=="), [sym("and"), sym("dw"), 7n], 3n],
                              [sym("=="), sym("dw"), 7n],
                              [sym("=="), sym("dw"), sym("true_w")]
                            ]
                          ],
                          [
                            sym("progn"),
                            [
                              sym("store"),
                              sym("i64"),
                              [sym("i64->ptr"), sym("pair_buf")],
                              0n,
                              [sym("if"), [sym("=="), sym("cw"), sym("true_w")], 6n, sym("cw")]
                            ],
                            [
                              sym("store"),
                              sym("i64"),
                              [sym("i64->ptr"), sym("pair_buf")],
                              8n,
                              [sym("if"), [sym("=="), sym("dw"), sym("true_w")], 6n, sym("dw")]
                            ],
                            [sym("set!"), sym("imm"), 2n],
                            [sym("set!"), sym("enc"), sym("pair_buf")]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("imm"), 0n],
                      [sym("set!"), sym("enc"), [sym("call"), "rt_acr_wire_encode", sym("msg"), 256n]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("is_main"), sym("b1"), [sym("=="), sym("dst_local"), 1n]]],
              [
                sym("if"),
                [sym("and"), [sym("not"), sym("is_main")], [sym("!="), sym("cur_act"), 0n]],
                [
                  sym("let"),
                  [
                    [
                      sym("ac0"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944n]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("ac0"), 0n],
                      [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122952n]], 0n],
                        sym("dst_local")
                      ],
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ac0")], 88n], 0n]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("d0"),
                          sym("i64"),
                          [
                            sym("if"),
                            [sym("=="), sym("imm"), 1n],
                            [
                              sym("call"),
                              "rt_acr_deliver_imm_fast",
                              sym("ac0"),
                              sym("enc"),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122896n]], 0n]
                            ],
                            [sym("call"), "rt_acr_deliver_msg", sym("ac0"), sym("enc"), sym("imm")]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("<="), sym("d0"), 0n], [sym("=="), sym("imm"), 0n]],
                        [sym("call-void"), "rt_acr_msg_free", sym("enc")]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("d0"), -2n],
                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("d0"), 0n],
                        [
                          sym("progn"),
                          [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                          [sym("ret"), [null]]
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
                      [sym("and"), [sym("not"), sym("is_main")], [sym("!="), sym("cur_act"), 0n]],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122896n]], 0n],
                      0n
                    ]
                  ],
                  [
                    sym("wc"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("!="), sym("cur_w"), 0n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104n],
                      0n
                    ]
                  ],
                  [
                    sym("wc_hit"),
                    sym("b1"),
                    [
                      sym("and"),
                      [sym("!="), sym("wc"), 0n],
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 112n], sym("dst_local")],
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wc")], 88n], 0n]
                    ]
                  ],
                  [
                    sym("stc"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("cur_w"), 0n], [sym("not"), sym("wc_hit")]],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48n],
                      0n
                    ]
                  ],
                  [
                    sym("sc"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("!="), sym("stc"), 0n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127536n]], 0n],
                      0n
                    ]
                  ],
                  [
                    sym("sc_hit"),
                    sym("b1"),
                    [
                      sym("and"),
                      [sym("!="), sym("sc"), 0n],
                      [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127544n]], 0n],
                        sym("dst_local")
                      ],
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sc")], 88n], 0n]
                    ]
                  ],
                  [sym("cache_hit"), sym("b1"), [sym("or"), sym("wc_hit"), sym("sc_hit")]],
                  [
                    sym("act"),
                    sym("i64"),
                    [
                      sym("if"),
                      sym("is_main"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0n],
                      [
                        sym("if"),
                        sym("wc_hit"),
                        sym("wc"),
                        [sym("if"), sym("sc_hit"), sym("sc"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]
                      ]
                    ]
                  ],
                  [sym("dres"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("act"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      sym("is_main"),
                      [
                        sym("progn"),
                        [
                          sym("if"),
                          [sym("and"), [sym("=="), sym("imm"), 1n], [sym("!="), sym("cur_act"), 0n]],
                          [sym("set!"), sym("dres"), [sym("call"), "rt_acr_mlane_push", sym("act"), sym("enc")]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("dres"), 0n],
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
                          [sym("!="), sym("cur_w"), 0n],
                          [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944n]], 0n],
                            0n
                          ],
                          [
                            sym(">"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n]
                          ]
                        ],
                        [
                          sym("let"),
                          [
                            [
                              sym("lmp"),
                              sym("i64"),
                              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48n], 127584n]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lmp")], 0n], sym("dst_local")],
                            [sym("call-void"), "rt_acr_wsc_set", sym("cur_w"), sym("act"), sym("dst_local")],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("lmp")], 0n, sym("dst_local")],
                              [sym("call-void"), "rt_acr_desc_release", sym("act")]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("cur_act"), 0n],
                          [
                            sym("let"),
                            [
                              [
                                sym("old_ac"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944n]], 0n]
                              ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122944n]], 0n, sym("act")],
                            [
                              sym("store"),
                              sym("i64"),
                              [sym("i64->ptr"), [sym("+"), sym("cur_tc"), 122952n]],
                              0n,
                              sym("dst_local")
                            ],
                            [
                              sym("if"),
                              [sym("!="), sym("old_ac"), 0n],
                              [sym("call-void"), "rt_acr_desc_release", sym("old_ac")]
                            ]
                          ],
                          [sym("call-void"), "rt_acr_desc_release", sym("act")]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("<="), sym("dres"), 0n], [sym("=="), sym("imm"), 0n]],
                  [sym("call-void"), "rt_acr_msg_free", sym("enc")]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("dres"), -2n],
                  [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("dres"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("ret"), sym("msg")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit packed-vector detachment and page-move accounting. */
// local
function xaAcrRtAbiMoveDetach(): unknown {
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
        [sym("if"), [sym("!="), [sym("and"), sym("mw"), 7n], 5n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("mw"), 5n]],
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 255n]],
            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("and"), [sym("!="), sym("sub"), 136n], [sym("!="), sym("sub"), 56n]],
              [sym("u<"), sym("totb"), 65536n],
              [sym("u>"), sym("totb"), 268435472n],
              [
                sym("!="),
                sym("totb"),
                [sym("+"), 16n, [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n], 3n]]
              ]
            ],
            [sym("ret"), 0n]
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
                    [sym("!="), sym("ns"), 0n],
                    [sym("u>="), sym("obj"), sym("ns")],
                    [sym("u<="), [sym("+"), sym("obj"), sym("totb")], sym("ne")]
                  ],
                  [
                    sym("and"),
                    [sym("!="), sym("os"), 0n],
                    [sym("u>="), sym("obj"), sym("os")],
                    [sym("u<="), [sym("+"), sym("obj"), sym("totb")], sym("ob")]
                  ]
                ]
              ],
              [sym("ret"), 0n]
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
                  [sym("=="), [sym("arch-id")], 1n],
                  [sym("and"), [sym("+"), sym("obj"), 16399n], -16384n],
                  [sym("and"), [sym("+"), sym("obj"), 4111n], -4096n]
                ]
              ],
              [
                sym("b"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), [sym("arch-id")], 1n],
                  [sym("and"), [sym("+"), sym("obj"), sym("totb")], -16384n],
                  [sym("and"), [sym("+"), sym("obj"), sym("totb")], -4096n]
                ]
              ],
              [sym("len"), sym("i64"), [sym("-"), sym("b"), sym("a")]],
              [sym("h"), sym("i64"), [sym("-"), sym("a"), sym("obj")]],
              [sym("tl"), sym("i64"), [sym("-"), [sym("+"), sym("obj"), sym("totb")], sym("b")]],
              [
                sym("tok"),
                sym("i64"),
                [sym("call"), "rt_w2p_msg_alloc", [sym("+"), 40n, [sym("+"), sym("h"), sym("tl")]]]
              ],
              [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
              [
                sym("pinned"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("os"), 0n],
                    [sym("u>="), sym("obj"), sym("os")],
                    [sym("u<="), [sym("+"), sym("obj"), sym("totb")], [sym("tc-load"), sym("old-bump")]],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1n], 0n]
                  ],
                  0n,
                  1n
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("tok"), 0n], [sym("ret"), 0n]],
            [
              sym("let"),
              [[sym("pg"), sym("i64"), -1n]],
              [
                sym("impl"),
                [
                  sym("x86-64"),
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_pagesz"], 4096n],
                    [
                      sym("if"),
                      [sym("!="), [sym("call"), "rt_acr_mv_pin_ok", sym("pinned")], 0n],
                      [
                        sym("set!"),
                        sym("pg"),
                        [sym("call"), "rt_acr_sys_mremap", sym("a"), sym("len"), sym("len"), 5n, 0n]
                      ]
                    ]
                  ]
                ],
                [sym("portable"), [sym("set!"), sym("pg"), -1n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<="), sym("pg"), 0n],
                  [sym("u>"), sym("pg"), -4096n],
                  [sym("!="), [sym("and"), sym("pg"), 4095n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("pg"), [sym("sys"), sym("mmap"), 0n, sym("len"), 3n, 34n, -1n, 0n]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("pg"), 0n], [sym("u>"), sym("pg"), -4096n]],
                    [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("tok")], [sym("ret"), 0n]]
                  ],
                  [sym("memcpy"), [sym("i64->ptr"), sym("pg")], [sym("i64->ptr"), sym("a")], sym("len")],
                  [sym("call-void"), "rt_acr_madvise_inward", sym("a"), sym("b")]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("os"), 0n],
                    [sym("u>="), sym("obj"), sym("os")],
                    [sym("u<="), [sym("+"), sym("obj"), sym("totb")], [sym("tc-load"), sym("old-bump")]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 184n]],
                    0n,
                    1n
                  ]
                ]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("tok"), 64n]],
                [sym("i64->ptr"), sym("obj")],
                sym("h")
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tok"), 64n], sym("h")]],
                [sym("i64->ptr"), sym("b")],
                sym("tl")
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n, [sym("or"), 4096n, sym("sub")]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n, 0n],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("obj")],
                16n,
                [sym("or"), [sym("shl"), [sym("-"), sym("totb"), 16n], 8n], 16n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 16n, [sym("shl"), 1n, 57n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 24n, sym("pg")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 32n, sym("len")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 40n, sym("h")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 48n, sym("tl")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tok")], 56n, sym("totb")],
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n]]],
        [
          sym("if"),
          [sym("!="), sym("pg"), 0n],
          [
            sym("sys-void"),
            sym("munmap"),
            sym("pg"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32n]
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
      [sym("if"), [sym("=="), sym("pinned"), 0n], [sym("ret"), 1n]],
      [
        sym("if"),
        [
          sym("<="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mv_pin_budget"]], 0n],
          0n
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("ret"),
        [
          sym("if"),
          [
            sym(">"),
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mv_pin_budget"]], 0n, -1n],
            0n
          ],
          1n,
          0n
        ]
      ]
    ]
  ];
}

/** Emit the old-generation allocation path for adopting packed vectors. */
// local
function xaAcrRtAbiMoveOldSpace(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_mv_old_bump",
      [[sym("sz0"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("u>"), sym("sz0"), 536870912n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("sz0"), 0n], 8n, [sym("and"), [sym("+"), sym("sz0"), 7n], -8n]]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("sz"), sym("mcap")]],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("os"), 0n],
          [
            sym("let*"),
            [
              [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
              [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("alt_s"), 1n], 0n],
              [sym("call-void"), "rt_w1s_ring_leave", 0n, 0n],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("alt_s"), 0n], [sym("u>"), sym("alt_e"), sym("alt_s")]],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]],
                  [sym("tc-store"), sym("old-alt-start"), 0n],
                  [sym("tc-store"), sym("old-alt-end"), 0n]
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
              [sym("if"), [sym("=="), [sym("call"), "rt_w1s_old_try_init", sym("isz")], 0n], [sym("ret"), 0n]]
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
                    [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>="), sym("cur_hp"), sym("ns")]],
                    [sym("-"), sym("cur_hp"), sym("ns")],
                    0n
                  ]
                ],
                [
                  sym("old_used"),
                  sym("i64"),
                  [sym("if"), [sym("u>="), sym("ob"), sym("os1")], [sym("-"), sym("ob"), sym("os1")], 0n]
                ],
                [
                  sym("need0"),
                  sym("i64"),
                  [sym("+"), [sym("+"), [sym("+"), sym("old_used"), sym("used_n")], sym("sz")], 4096n]
                ],
                [sym("min_sz"), sym("i64"), [sym("and"), [sym("+"), sym("need0"), 4095n], -4096n]]
              ],
              [sym("if"), [sym("u>"), sym("min_sz"), 4294967296n], [sym("ret"), 0n]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1n], 0n],
                  [sym("u>"), sym("min_sz"), 1073741824n]
                ],
                [
                  sym("let"),
                  [[sym("pm"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("min_sz"), 3n, 34n, -1n, 0n]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("pm"), 0n], [sym("u>"), sym("pm"), -4096n]],
                    [sym("ret"), 0n]
                  ],
                  [sym("sys-void"), sym("munmap"), sym("pm"), sym("min_sz")]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
                [
                  sym("let"),
                  [
                    [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                    [
                      sym("sbhp"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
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
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u>"), sym("used"), sym("mlft")],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n, 0n],
                          [sym("ret"), 0n]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]],
                        0n,
                        [sym("-"), sym("mlft"), sym("used")]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("cur_hp")]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("orig_hl"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n]
                      ]
                    ],
                    [sym("if"), [sym("!="), sym("orig_hl"), 0n], [sym("hl-set"), sym("orig_hl")]]
                  ]
                ]
              ],
              [sym("tc-store"), sym("is-major"), sym("sz")],
              [sym("call-void"), "rt_gc_entry"],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
                [
                  sym("let*"),
                  [
                    [sym("nhp"), sym("i64"), [sym("hp-get")]],
                    [sym("nhl"), sym("i64"), [sym("hl-get")]],
                    [
                      sym("mlft2"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                    ],
                    [
                      sym("avail2"),
                      sym("i64"),
                      [sym("if"), [sym("u>="), sym("nhl"), sym("nhp")], [sym("-"), sym("nhl"), sym("nhp")], 0n]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n, sym("nhl")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("nhp")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("nhp")],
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
                  [sym("=="), [sym("tc-load"), sym("old-start")], 0n],
                  [sym("u>"), [sym("+"), sym("ob"), sym("sz")], sym("oe")]
                ],
                [sym("ret"), 0n]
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
  ];
}

/** Emit packed-vector adoption and linear send. */
// local
function xaAcrRtAbiMoveAdopt(): unknown {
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
          [sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n]],
          [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 32n]],
          [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 40n]],
          [sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 48n]],
          [sym("totb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 56n]],
          [
            sym("al"),
            sym("i64"),
            [
              sym("if"),
              [sym("u>="), sym("totb"), 4194304n],
              2097152n,
              [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]
            ]
          ],
          [sym("sz"), sym("i64"), [sym("+"), sym("totb"), sym("al")]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("pg")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("len")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n, sym("m")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n]
        ],
        [
          sym("let"),
          [[sym("p"), sym("i64"), [sym("call"), "rt_acr_mv_old_bump", sym("sz")]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n, 0n],
          [
            sym("if"),
            [sym("=="), sym("p"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_acr_mv_drop", sym("m")],
              [sym("call-void"), "rt_gc_oom"],
              [sym("ret"), [null]]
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
                  [sym("and"), [sym("-"), [sym("-"), sym("pg"), sym("h")], sym("p")], [sym("-"), sym("al"), 1n]]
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
              [sym("!="), sym("gap"), 0n],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("p")],
                0n,
                [sym("or"), [sym("shl"), sym("gap"), 8n], 16n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("tail"), 0n],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("q2"), sym("totb")]],
                0n,
                [sym("or"), [sym("shl"), sym("tail"), 8n], 16n]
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
                      [sym("=="), sym("psz"), 0n],
                      [sym("!="), [sym("and"), [sym("or"), sym("dst"), sym("len")], [sym("-"), sym("psz"), 1n]], 0n]
                    ],
                    -22n,
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("call"), "rt_acr_mv_pin_ok", [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1n]],
                        0n
                      ],
                      -22n,
                      [sym("call"), "rt_acr_sys_mremap", sym("pg"), sym("len"), sym("len"), 3n, sym("dst")]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("rc"), sym("dst")],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 184n]], 0n, 1n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n, 0n]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("rc"), -22n],
                      [sym("!="), sym("rc"), -1n],
                      [sym("!="), sym("rc"), -38n],
                      [sym("!="), sym("rc"), -13n]
                    ],
                    [
                      sym("let"),
                      [[sym("rr"), sym("i64"), [sym("sys"), sym("mmap"), sym("dst"), sym("len"), 3n, 1048610n, -1n, 0n]]],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 184n]], 0n, 1n],
                      [
                        sym("if"),
                        [sym("!="), sym("rr"), sym("dst")],
                        [
                          sym("progn"),
                          [
                            sym("if"),
                            [sym("and"), [sym(">"), sym("rr"), 0n], [sym("u<="), sym("rr"), -4096n]],
                            [sym("sys-void"), sym("munmap"), sym("rr"), sym("len")]
                          ],
                          [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1n], 0n],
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
                            [sym("or"), [sym("=="), sym("rc"), -12n], [sym("=="), sym("rr"), -12n]],
                            [sym("call-void"), "rt_gc_oom"],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mv_remap"]]
                          ],
                          [sym("ret"), [null]]
                        ]
                      ]
                    ]
                  ],
                  [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("pg")], sym("len")]
                ]
              ]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), sym("q2")],
              [sym("i64->ptr"), [sym("+"), sym("m"), 64n]],
              sym("h")
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("dst"), sym("len")]],
              [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 64n], sym("h")]],
              sym("tl")
            ],
            [sym("call-void"), "rt_acr_mv_drop", sym("m")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("q2"), 5n]]]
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
      [sym("call-void"), "rt_w1s_chk_cap", 32n],
      [
        sym("let"),
        [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wp"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 0n], 248n],
              72n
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
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 8n]
            ],
            [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32n]],
            [
              sym("my_node"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("dst_node"), sym("my_node")], [sym("!="), sym("dst_node"), 0n]],
            [sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ],
            [sym("call-void"), "rt_w2p_enter_multicore"]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 122888n],
              0n
            ],
            [sym("call"), "rt_acr_current_actor"]
          ],
          [
            sym("let"),
            [[sym("tok"), sym("i64"), [sym("call"), "rt_acr_mv_detach", sym("msg")]]],
            [sym("if"), [sym("=="), sym("tok"), 0n], [sym("tailcall"), "rt_acr_send", sym("pid"), sym("msg")]],
            [
              sym("let*"),
              [
                [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295n]],
                [sym("is_main"), sym("b1"), [sym("=="), sym("dst_local"), 1n]],
                [
                  sym("act"),
                  sym("i64"),
                  [
                    sym("if"),
                    sym("is_main"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0n],
                    [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]
                  ]
                ],
                [sym("dres"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("!="), sym("act"), 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("dres"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("tok"), 0n]],
                  [sym("if"), [sym("not"), sym("is_main")], [sym("call-void"), "rt_acr_desc_release", sym("act")]]
                ]
              ],
              [sym("if"), [sym("<="), sym("dres"), 0n], [sym("call-void"), "rt_acr_mv_drop", sym("tok")]],
              [
                sym("if"),
                [sym("=="), sym("dres"), -2n],
                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("<"), sym("dres"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mbox_full"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("ret"), sym("msg")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit packed-vector receive wrappers and the plain receive fast path. */
// local
function xaAcrRtAbiRecv(): unknown {
  return [[sym("routine"), "rt_acr_recv_vec_kind", [[sym("ms"), sym("val")], [sym("sub"), sym("i64")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 32n], [sym("let"), [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]], [sym("v"), sym("val"), [null]]], [sym("if"), [sym("!="), [sym("and"), sym("wm"), 7n], 0n], [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]], [sym("if"), [sym("<"), sym("wm"), 0n], [sym("set!"), sym("v"), [sym("call"), "rt_acr_recv"]], [sym("let"), [[sym("r"), sym("val"), [sym("call"), "rt_acr_recv_timeout", sym("ms")]]], [sym("if"), [sym("=="), [sym("val->i64"), sym("r")], 7n], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mv_timeout"]], [sym("ret"), [null]]]], [sym("set!"), sym("v"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("r")], 1n]], 16n]]]], [sym("let"), [[sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("vw"), 7n], 5n], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]], 0n], 255n], sym("sub")]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_mv_kind"]], [sym("ret"), [null]]]], [sym("ret"), sym("v")]]]], [sym("routine"), "rt_acr_recv_i64_vec", [[sym("ms"), sym("val")]], sym("->"), [sym("val")], [sym("tailcall"), "rt_acr_recv_vec_kind", sym("ms"), 136n]], [sym("routine"), "rt_acr_recv_f64_vec", [[sym("ms"), sym("val")]], sym("->"), [sym("val")], [sym("tailcall"), "rt_acr_recv_vec_kind", sym("ms"), 56n]], [sym("routine"), "rt_acr_recv_slow", null, sym("->"), [sym("val")], [sym("let-mv"), [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]], [sym("call"), "rt_acr_recv_mbox_impl", -1n], [sym("ret"), sym("mv")]]], [sym("routine"), "rt_acr_recv_pbatch", null, sym("->"), [sym("val")], [sym("let"), [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]]], xaAcrLinksRecvPbatchForm(null), [sym("tailcall"), "rt_acr_recv_slow"]]], [sym("routine"), "rt_acr_recv", null, sym("->"), [sym("val")], [sym("if"), [sym("and"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]], [sym("tailcall"), "rt_w2p_sb_cap_err_val"]], [sym("let"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]], [sym("impl"), [sym("acr-no-recv-stash"), [sym("progn")]], [sym("portable"), [sym("let"), [[sym("chk_st"), sym("i64"), 0n]], [sym("impl"), [sym("acr-open-stash"), [sym("set!"), sym("chk_st"), 1n]], [sym("portable"), [sym("set!"), sym("chk_st"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122968n]], 0n]]]], [sym("if"), [sym("!="), sym("chk_st"), 0n], [sym("let"), [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]], [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7n], 1n], [sym("let"), [[sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 8n]], [sym("tl"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 16n]]], [sym("if"), [sym("!="), [sym("and"), [sym("val->i64"), sym("hd")], 7n], 1n], [sym("tailcall"), "rt_w2p_err_type_val"]], [sym("tc-store"), sym("root-stash"), sym("tl")], [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hd")], 1n]], 8n]]]]]]]]], [sym("let"), [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n]]], [sym("if"), [sym("and"), [sym("!="), sym("act"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n]], [sym("progn"), [sym("let"), [[sym("hw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122960n]], 0n]]], [sym("if"), [sym("!="), sym("hw"), 0n], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("hw"), 3n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122960n]], 0n, 0n], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 0n], [sym("ret"), [sym("i64->val"), sym("word")]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")]]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6n], [sym("true")], [sym("i64->val"), sym("word")]]]]]], [sym("if"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 232n], 0n], [sym("tailcall"), "rt_acr_recv_pbatch"]], [sym("if"), [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0n]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("mlk")]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n], [sym("tailcall"), "rt_acr_recv_slow"]]], [sym("let"), [[sym("iw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 200n]]], [sym("if"), [sym("!="), sym("iw"), 0n], [sym("let"), [[sym("word"), sym("i64"), [sym("xor"), sym("iw"), 3n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 200n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168n], 1n]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 0n], [sym("ret"), [sym("i64->val"), sym("word")]]], [sym("if"), [sym("=="), [sym("and"), sym("word"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word")]]], [sym("ret"), [sym("if"), [sym("=="), sym("word"), 6n], [sym("true")], [sym("i64->val"), sym("word")]]]]]], [sym("if"), [sym("and"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_glane_any"]], 0n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 152n], 0n]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n], [sym("tailcall"), "rt_acr_recv_slow"]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 72n], 0n], [sym("let"), [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122896n]], 0n]]], [sym("if"), [sym("and"), [sym("!="), sym("w"), 0n], [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n], 64n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n], 0n]], [sym("let"), [[sym("next"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, 0n]]], [sym("if"), [sym("!="), sym("next"), 0n], [sym("let"), [[sym("nsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24n]], [sym("ntc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32n]]], [sym("if"), [sym("and"), [sym("!="), sym("nsp"), 0n], [sym("!="), sym("ntc"), 0n]], [sym("let"), [[sym("streak"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 4n], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122896n]], 0n, sym("w")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16n, 1n], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122912n]], 0n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122928n]], 0n, 0n], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("next")], 192n], 2n], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122880n]], 0n, 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88n, sym("next")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 96n, sym("act")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n, [sym("+"), sym("streak"), 1n]], [sym("call-void"), "rt_acr_ctx_switch", [sym("+"), sym("act"), 24n], sym("nsp"), sym("ntc")], [sym("let*"), [[sym("tc2"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("w2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc2"), 122896n]], 0n]]], [sym("if"), [sym("!="), sym("w2"), 0n], [sym("let"), [[sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96n]]], [sym("if"), [sym("!="), sym("prev"), 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 64n, 0n]]]]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n], [sym("let"), [[sym("hw2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc2"), 122960n]], 0n]]], [sym("if"), [sym("!="), sym("hw2"), 0n], [sym("let"), [[sym("word2"), sym("i64"), [sym("xor"), sym("hw2"), 3n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc2"), 122960n]], 0n, 0n], [sym("if"), [sym("=="), [sym("and"), sym("word2"), 7n], 0n], [sym("ret"), [sym("i64->val"), sym("word2")]]], [sym("if"), [sym("=="), [sym("and"), sym("word2"), 7n], 2n], [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("word2")]]], [sym("ret"), [sym("if"), [sym("=="), sym("word2"), 6n], [sym("true")], [sym("i64->val"), sym("word2")]]]]]]]], [sym("tailcall"), "rt_acr_recv_slow"]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, sym("next")]]]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0n, 0n]]]]]], [sym("tailcall"), "rt_acr_recv_slow"]]]];
}

/** Emit timed receive and raw mailbox receive entrypoints. */
// local
function xaAcrRtAbiRecvTimeout(): unknown {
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
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("impl"),
          [sym("acr-no-recv-stash"), [sym("progn")]],
          [
            sym("portable"),
            [
              sym("let"),
              [[sym("chk_st"), sym("i64"), 0n]],
              [
                sym("impl"),
                [sym("acr-open-stash"), [sym("set!"), sym("chk_st"), 1n]],
                [
                  sym("portable"),
                  [
                    sym("set!"),
                    sym("chk_st"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122968n]], 0n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("chk_st"), 0n],
                [
                  sym("let"),
                  [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7n], 1n],
                    [
                      sym("let*"),
                      [
                        [
                          sym("env"),
                          sym("val"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 8n]
                        ],
                        [
                          sym("tl"),
                          sym("val"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 16n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("val->i64"), sym("env")], 7n], 1n],
                        [sym("tailcall"), "rt_w2p_err_type_val"]
                      ],
                      [sym("tc-store"), sym("root-stash"), sym("tl")],
                      [
                        sym("let*"),
                        [
                          [
                            sym("hd"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env")], 1n]], 8n]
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
            [sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3n]],
            [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 4611686018427n], 4611686018427n, sym("m")]],
            [sym("dl"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym(">"), sym("m"), 0n],
            [
              sym("if"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n],
                0n
              ],
              [sym("set!"), sym("dl"), [sym("-"), -2n, [sym("*"), sym("mc"), 1000000n]]],
              [
                sym("let-mv"),
                [[sym("mv0"), sym("val")], [sym("ok0"), sym("i64")]],
                [sym("call"), "rt_acr_recv_mbox_impl", 0n],
                [sym("if"), [sym("!="), sym("ok0"), 0n], [sym("tailcall"), "rt_acr_ok_cons", sym("mv0")]],
                [
                  sym("let"),
                  [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                  [
                    sym("if"),
                    [sym(">="), sym("now"), 0n],
                    [
                      sym("set!"),
                      sym("dl"),
                      [sym("call"), "rt_acr_dl_after", sym("now"), [sym("*"), sym("mc"), 1000000n]]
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
            [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [null]]],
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
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sym_ok"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ok_w"), 0n],
          [
            sym("progn"),
            [
              sym("set!"),
              sym("ok_w"),
              [sym("val->i64"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_ok"]]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("ok_w"), 7n], 3n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sym_ok"]], 0n, sym("ok_w")]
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
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
        [sym("if"), [sym("=="), sym("wm"), 7n], [sym("ret"), [sym("i64->val"), -8n]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3n]]],
          [sym("if"), [sym("<="), sym("m"), 0n], [sym("ret"), [sym("i64->val"), 0n]]],
          [
            sym("let"),
            [
              [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 1000000000n], 1000000000n, sym("m")]],
              [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]
            ],
            [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), [sym("i64->val"), 0n]]],
            [
              sym("let*"),
              [
                [sym("dl"), sym("i64"), [sym("+"), sym("now"), [sym("*"), sym("mc"), 1000000n]]],
                [sym("mx"), sym("i64"), 1152921504606846975n]
              ],
              [
                sym("ret"),
                [
                  sym("fix-word"),
                  [sym("shl"), [sym("if"), [sym("u>"), sym("dl"), sym("mx")], sym("mx"), sym("dl")], 3n]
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
      [sym("call-void"), "rt_w1s_chk_cap", 32n],
      [
        sym("let"),
        [[sym("wd"), sym("i64"), [sym("val->i64"), sym("dl")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wd"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
          [
            sym("call"),
            "rt_acr_recv_mbox_impl",
            [sym("if"), [sym("<"), sym("wd"), 0n], -1n, [sym("sar"), sym("wd"), 3n]]
          ],
          [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [null]]],
          [sym("tailcall"), "rt_acr_ok_cons", sym("mv")]
        ]
      ]
    ]
  ];
}

/** Emit local and remote actor monitoring. */
// local
function xaAcrRtAbiMonitor(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_monitor",
      [[sym("pid"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 32n],
      [
        sym("let"),
        [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wp"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 0n], 248n],
              72n
            ]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
            0n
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
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122888n]], 0n]
            ],
            [
              sym("self_act"),
              sym("i64"),
              [
                sym("if"),
                [sym("!="), sym("self_act0"), 0n],
                sym("self_act0"),
                [sym("call"), "rt_acr_current_actor"]
              ]
            ],
            [
              sym("raw_pid"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pid")], 5n]], 8n]
            ],
            [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32n]],
            [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295n]],
            [
              sym("my_node"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("=="), sym("dst_node"), 0n]],
            [
              sym("progn"),
              [
                sym("let*"),
                [
                  [
                    sym("cur_w"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 122896n]], 0n]
                  ],
                  [
                    sym("cached"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("!="), sym("cur_w"), 0n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 104n],
                      0n
                    ]
                  ],
                  [
                    sym("cache_hit"),
                    sym("b1"),
                    [
                      sym("and"),
                      [sym("!="), sym("cached"), 0n],
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 112n], sym("dst_local")],
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cached")], 88n], 0n]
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
                  [sym("!="), sym("target"), 0n],
                  [
                    sym("let"),
                    [
                      [sym("mlk"), sym("i64"), [sym("+"), sym("target"), 64n]],
                      [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 0n]],
                      [sym("spill"), sym("i64"), 0n]
                    ],
                    [sym("call-void"), "rt_spin_lock", sym("mlk")],
                    [
                      sym("if"),
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88n], 0n],
                      [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 240n], 0n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 240n, sym("wid")],
                          [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                          [
                            sym("if"),
                            [sym("not"), sym("cache_hit")],
                            [sym("call-void"), "rt_acr_desc_release", sym("target")]
                          ],
                          [sym("ret"), [sym("true")]]
                        ],
                        [sym("set!"), sym("spill"), 1n]
                      ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                    [
                      sym("if"),
                      [sym("!="), sym("spill"), 0n],
                      [
                        sym("let"),
                        [[sym("mn"), sym("i64"), [sym("call"), "rt_w2p_mon_alloc"]]],
                        [
                          sym("if"),
                          [sym("=="), sym("mn"), 0n],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("not"), sym("cache_hit")],
                              [sym("call-void"), "rt_acr_desc_release", sym("target")]
                            ],
                            [sym("call-void"), "rt_gc_oom"],
                            [sym("ret"), [null]]
                          ]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("mlk")],
                        [
                          sym("if"),
                          [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88n], 0n],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mn")], 0n, sym("wid")],
                            [
                              sym("store"),
                              sym("i64"),
                              [sym("i64->ptr"), sym("mn")],
                              8n,
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 96n]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 96n, sym("mn")],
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
                  [sym("tail1"), sym("val"), [sym("call"), "rt_b_cons", sym("np"), [null]]],
                  [sym("tail2"), sym("val"), [sym("call"), "rt_b_cons", sym("pid_keep"), sym("tail1")]],
                  [sym("msg_val"), sym("val"), [sym("call"), "rt_b_cons", sym("dn"), sym("tail2")]],
                  [sym("enc"), sym("i64"), [sym("call"), "rt_acr_wire_encode", sym("msg_val"), 0n]]
                ],
                [
                  sym("if"),
                  [sym("<="), [sym("call"), "rt_acr_deliver_msg", sym("self_act"), sym("enc"), 0n], 0n],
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
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rmon_next_ref"]], 0n, 1n]
              ]
            ],
            [
              sym("impl"),
              [
                sym("acr-no-node"),
                [sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3n]
              ],
              [
                sym("portable"),
                [
                  sym("let*"),
                  [
                    [
                      sym("my_lid"),
                      sym("i64"),
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 0n], 4294967295n]
                    ],
                    [sym("peer"), sym("i64"), [sym("call"), "rt_w2p_peer_lookup", sym("dst_node")]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("peer"), 0n],
                      [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n], 0n]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3n],
                      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("ref"), 3n]]]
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
                      [sym("<"), sym("rc"), 0n],
                      [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("rc"), 0n],
                      [sym("call-void"), "rt_acr_deliver_rmon_down", sym("self_act"), sym("ref"), sym("raw_pid"), 3n]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("ref"), 3n]]]
          ]
        ]
      ]
    ]
  ];
}

/** Return Alien-S v2 routines implementing the 7 ACR actor ABI entries and mailbox recv engine. */
// local
function xaAcrRtAbiRoutines(): unknown {
  return [...xaAcrRtAbiParkGcMove(), ...xaAcrRtAbiParkEvac(), ...xaAcrRtAbiParkRestore(), ...xaAcrRtAbiParkTimers(), ...xaAcrRtAbiRecvDecodeWire(), ...xaAcrRtAbiMailboxRecv(), ...xaAcrRtAbiSelf(), ...xaAcrRtAbiMakeRef(), ...xaAcrRtAbiSpawnHelpers(), ...xaAcrRtAbiSpawnPick(), ...xaAcrRtAbiSpawn(), ...xaAcrRtAbiSend(), ...xaAcrRtAbiMoveDetach(), ...xaAcrRtAbiMoveOldSpace(), ...xaAcrRtAbiMoveAdopt(), ...xaAcrRtAbiRecv(), ...xaAcrRtAbiRecvTimeout(), ...xaAcrRtAbiMonitor()];
}

/**
 * Wrap the exit-signal cancellation site, which can only have work once the reactor is reachable.
 * Each pending cell is a singleton visit task or nil to join two rebuilt children.
 */
// local
function xaAcrRtGateCancel(pending: unknown, done: unknown, hits: unknown): unknown {
  if ((pending === null)) {
    if ((hits === 1n)) {
      return head(done);
    } else {
      throw new Error("ACR force-exit reactor hook changed");
    }
  } else {
    const task = head(pending);
    const rest = tail(pending);
    const x = head(task);
    if ((task === null)) {
      return xaAcrRtGateCancel(rest, cons(cons(head(tail(done)), head(done)), tail(tail(done))), hits);
    } else if (al_equal(x, [
      sym("if"),
      [sym("!="), sym("marked"), 0n],
      [sym("call-void"), "rt_acr_reactor_cancel_actor", sym("target")]
    ])) {
      return xaAcrRtGateCancel(rest, cons([sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), x]], done), al_wrap((hits + 1n)));
    } else if (pairp(x)) {
      return xaAcrRtGateCancel(cons([head(x)], cons([tail(x)], cons(null, rest))), done, hits);
    } else {
      return xaAcrRtGateCancel(rest, cons(x, done), hits);
    }
  }
}

/** Preserve the demonitor header and capability check; without a transport no remote registration can exist. */
// local
function xaAcrRtGateDemonitor(xs: unknown, n: unknown, head_2: unknown): unknown {
  if ((n === 0n)) {
    return xaRevPrepend(
      head_2,
      [[sym("impl"), [sym("acr-no-node"), [sym("ret"), [sym("true")]]], cons(sym("portable"), xs)]]
    );
  } else {
    return xaAcrRtGateDemonitor(tail(xs), al_wrap((n - 1n)), cons(head(xs), head_2));
  }
}

/** Attach compile-time gates to the two passive observers supplied by the supervision runtime. */
// local
function xaAcrRtGateLinks(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    const nm = xaAirRtRoutineName(f);
    return xaAcrRtGateLinks(tail(fs), cons(
      (al_equal(nm, "rt_acr_otp_force_exit") ? xaAcrRtGateCancel([[f]], null, 0n) : (al_equal(nm, "rt_acr_demonitor") ? (
        al_equal(nth(5n, f), [sym("call-void"), "rt_w1s_chk_cap", 32n])
          ? xaAcrRtGateDemonitor(f, 6n, null)
          : (() => { throw new Error("ACR demonitor capability guard changed"); })()
      ) : f)),
      acc
    ));
  }
}

/** Return the complete list of trusted Alien-S v2 (data ...) and (routine ...) forms for the ACR runtime. */
export function xaAcrRtForms(): unknown {
  return xaAcrRtConcat([
    xaAcrRtDataForms(),
    xaAcrLinksDataForms(),
    xaAcrRtCoreRoutines(),
    xaAcrRtSchedRoutines(),
    xaAcrRtAbiRoutines(),
    xaAcrRtNurseryRoutines(),
    xaAcrRtGateLinks(xaAcrLinksRoutines(), null),
    [xaAirRtW1sRtGcRunFormFor(true)]
  ]);
}

/** Return signature allowlist entries for fresh-TC, capture-pool, old-gen slab pool, and Linux vDSO helpers. */
// local
function xaAcrRtExpectedSigsW9b(): unknown {
  return [
    ["rt_acr_tc_bump", ["i64"], ["i64"]],
    ["rt_acr_tc_get_ex", null, ["i64", "i64"]],
    ["rt_acr_tc_alloc_ex", null, ["i64", "i64"]],
    ["rt_acr_cap_pgz", null, ["i64"]],
    ["rt_acr_cap_alloc", null, ["i64"]],
    ["rt_acr_cap_release", ["i64", "i64"], null],
    ["rt_acr_cap_reclaim_idle", ["i64", "i64", "i64"], null],
    [
      "rt_acr_cap_copy_one_small",
      ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"],
      ["i64"]
    ],
    ["rt_acr_copy_capture", ["val", "i64"], ["val", "i64", "i64", "i64"]],
    ["rt_acr_old_bucket", ["i64"], ["i64"]],
    ["rt_acr_old_soft_end", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_old_pool_reserve", ["i64", "i64"], ["i64"]],
    ["rt_acr_old_pool_cap", null, ["i64"]],
    ["rt_acr_old_alloc", ["i64"], ["i64"]],
    ["rt_acr_old_dn_zero", ["i64", "i64"], ["i64"]],
    ["rt_acr_old_zero", ["i64", "i64", "i64"], null],
    ["rt_acr_old_free", ["i64", "i64", "i64"], null],
    ["rt_acr_old_keep_floor", null, ["i64"]],
    ["rt_acr_old_pool_trim_idle", ["i64", "i64", "i64", "i64"], null],
    ["rt_acr_old_bkt_idle", ["i64", "i64"], ["i64"]],
    ["rt_acr_old_warm_cap", null, ["i64"]],
    ["rt_acr_old_trim_due", null, ["i64"]],
    ["rt_acr_old_pool_drain", null, null],
    ["rt_acr_gc_run", null, null],
    ["rt_acr_nursery_grow", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_nursery_auto_want", ["i64", "i64"], ["i64"]],
    ["rt_acr_nursery_auto", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_nursery_unspill", ["i64", "i64"], null],
    ["rt_acr_auxv_ehdr", null, ["i64"]],
    ["rt_acr_vdso_cstr_eq", ["i64", "i64"], ["i64"]],
    ["rt_acr_vdso_gnu_nsyms", ["i64"], ["i64"]],
    ["rt_acr_vdso_lookup", ["i64", "i64"], ["i64"]],
    ["rt_acr_vdso_init", null, null],
    ["rt_acr_now_ns", null, ["i64"]],
    ["rt_acr_sys_time_ns", null, ["val"]],
    ["rt_acr_wall_sec", null, ["i64"]],
    ["rt_acr_sys_wall_seconds", null, ["val"]]
  ];
}

/** Return signature allowlist entries for the zero-GC stack-detached wake restore and its ALIEN_ACR_WAKE_STATS counters. */
// local
function xaAcrRtExpectedSigsWake(): unknown {
  return [
    ["rt_acr_rebase_range", ["i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_count_range", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_rebase_pairs", ["i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_park_heap_direct", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_wake_stats_probe", null, ["i64"]],
    ["rt_acr_wake_stat", ["i64"], null],
    ["rt_acr_wake_stat_fb", null, null],
    ["rt_acr_wake_stat_ok", ["i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_wake_stat_k", ["i64"], null],
    ["rt_acr_stpl_alloc", ["i64"], ["i64"]],
    ["rt_acr_stpl_fill", ["i64", "i64", "i64", "i64", "i64", "i64"], null],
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
    ["rt_acr_dimg_restore", ["i64", "i64", "i64", "i64", "i64"], null],
    ["rt_acr_dimg_word", ["i64", "i64", "i64"], ["i64"]],
    ["rt_acr_dimg_hint", ["i64", "i64"], ["i64"]],
    ["rt_acr_park_snap_bytes", ["i64"], ["i64"]],
    ["rt_acr_dimg_learn", ["i64", "i64"], null],
    ["rt_acr_mlane_node", null, ["i64"]],
    ["rt_acr_mlane_free_chain", ["i64", "i64"], null],
    ["rt_acr_mlane_push", ["i64", "i64"], ["i64"]],
    ["rt_acr_mbox_append_imm_locked", ["i64", "i64"], ["i64"]],
    ["rt_acr_mlane_append_chain", ["i64", "i64"], ["i64"]],
    ["rt_acr_mlane_reverse", ["i64"], ["i64"]],
    ["rt_acr_mlane_spill_locked", ["i64"], ["i64"]],
    ["rt_acr_mlane_take_locked", ["i64"], ["i64"]],
    ["rt_acr_mlane_pop", ["i64"], ["i64", "i64"]],
    ["rt_acr_live_reclaim_all", null, ["i64"]],
    ["rt_acr_live_take", ["i64", "i64"], ["i64"]],
    ["rt_acr_live_put", ["i64", "i64"], null],
    ["rt_acr_spawn_pick_w", ["i64", "i64", "i64", "i64"], ["i64"]],
    ["rt_acr_recv_decode_wire", ["i64"], ["val", "i64"]]
  ];
}

/** Return the exact signature allowlist matching every (routine ...) in xa-acr-rt-forms. */
export function xaAcrRtExpectedSigs(): unknown {
  return xaAppendFast(
    xaAppendFast(
      xaAppendFast(xaAcrRtExpectedSigsW9b(), xaAcrRtExpectedSigsWake()),
      [
        ["rt_acr_parse_env_u64", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_parse_sim_seed", null, ["i64"]],
        ["rt_acr_sim_rand", null, ["i64"]],
        ["rt_acr_scrub_qwords", ["i64", "i64"], null],
        ["rt_acr_scrub_tc", ["i64"], null],
        ["rt_acr_tc_ffi_release", ["i64"], null],
        ["rt_acr_slab_cold_push_locked", ["i64"], null],
        ["rt_acr_slab_cold_pop_locked", null, ["i64"]],
        ["rt_acr_alloc_actor_region", null, ["i64", "i64", "i64", "i64"]],
        ["rt_acr_free_actor_region", ["i64", "i64", "i64", "i64", "i64"], null],
        ["rt_acr_slab_warm_add_locked", ["i64"], null],
        ["rt_acr_slab_detach_excess", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_slab_reclaim_yield", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_slab_reclaim_idle", ["i64", "i64", "i64"], null],
        ["rt_acr_tc_get", null, ["i64"]],
        ["rt_acr_tc_alloc", null, ["i64"]],
        ["rt_acr_madvise_pages", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_pagesz", null, ["i64"]],
        ["rt_acr_madvise_inward", ["i64", "i64"], ["i64"]],
        ["rt_acr_tc_drop_cold_pages", ["i64"], null],
        ["rt_acr_tc_put", ["i64"], null],
        ["rt_acr_tc_fresh", null, ["i64"]],
        ["rt_acr_fn_needs_tc", ["val"], ["i64"]],
        ["rt_acr_tc_clean", ["i64"], ["i64"]],
        ["rt_acr_tc_snapshot", ["i64", "i64", "i64"], null],
        ["rt_acr_cblk_alloc", ["i64"], ["i64"]],
        ["rt_acr_cblk_pop_free", ["i64"], ["i64"]],
        ["rt_acr_cblk_shrink", ["i64", "i64", "i64", "i64"], null],
        ["rt_acr_cblk_free", ["i64"], null],
        ["rt_acr_msg_mag", ["i64"], ["i64"]],
        ["rt_acr_msg_node_init", ["i64", "i64"], ["i64"]],
        ["rt_acr_msg_refill", ["i64", "i64"], ["i64"]],
        ["rt_acr_msg_spill", ["i64", "i64", "i64"], null],
        ["rt_acr_msg_alloc", null, ["i64"]],
        ["rt_acr_msg_alloc_fresh", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_msg_free", ["i64"], null],
        ["rt_acr_msg_pool_drain", null, null],
        ["rt_acr_msg_trim_ready", null, ["i64"]],
        ["rt_acr_msg_trim_due", null, ["i64"]],
        ["rt_acr_msg_trim_detach", ["i64"], ["i64"]],
        ["rt_acr_msg_pool_trim_idle", ["i64", "i64", "i64", "i64"], null],
        ["rt_acr_wire_encode", ["val", "i64"], ["i64"]],
        ["rt_acr_nz_range", ["i64", "i64"], ["i64"]],
        ["rt_acr_snap_nnz", ["i64"], ["i64"]],
        ["rt_acr_spk_pack", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_spk_unpack", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_snap_sparse", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_stk_detach", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_snap_word", ["i64", "i64"], ["i64"]],
        ["rt_acr_stk_drop", ["i64"], null],
        ["rt_acr_stk_attach", ["i64"], ["i64"]],
        ["rt_acr_glob_pop", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_sarg_try_inline", ["val"], ["i64", "i64", "i64"]],
        ["rt_acr_sarg_compact", ["i64"], ["i64"]],
        ["rt_acr_sarg_free", ["i64"], null],
        ["rt_acr_mag_slot", ["i64"], ["i64"]],
        ["rt_acr_mag_pop", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_mag_push", ["i64", "i64", "i64", "i64", "i64", "i64"], null],
        ["rt_acr_desc_alloc", null, ["i64"]],
        ["rt_acr_desc_recycle", ["i64"], null],
        ["rt_acr_tbl_ensure", null, ["i64"]],
        ["rt_acr_tbl_insert", ["i64"], null],
        ["rt_acr_tbl_lookup", ["i64"], ["i64"]],
        ["rt_acr_tbl_alive_lf", ["i64"], ["i64"]],
        ["rt_acr_tbl_unlink", ["i64"], null],
        ["rt_acr_theap_up", ["i64", "i64", "i64", "i64"], null],
        ["rt_acr_theap_down", ["i64", "i64", "i64", "i64"], null],
        ["rt_acr_theap_delete", ["i64", "i64"], null],
        ["rt_acr_timer_insert_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_timer_update_locked", ["i64", "i64", "i64"], null],
        ["rt_acr_timer_remove_locked", ["i64", "i64"], null],
        ["rt_acr_runq_push_locked", ["i64", "i64"], null],
        ["rt_acr_runq_dec_locked", ["i64", "i64"], null],
        ["rt_acr_pop_ready", ["i64"], ["i64"]],
        ["rt_acr_wake_sleeping_peer", ["i64"], null],
        ["rt_acr_wake_sleeping_peer_io", ["i64"], null],
        ["rt_acr_sleep_bit", ["i64", "i64"], null],
        ["rt_acr_signal_sleeping_peer", ["i64"], null],
        ["rt_acr_peer_runnext_locked", ["i64"], ["i64"]],
        ["rt_acr_rn_tag", ["i64"], ["i64"]],
        ["rt_acr_try_steal", ["i64", "i64"], ["i64"]],
        ["rt_acr_no_thp_main", null, null],
        ["rt_acr_ensure_main", null, ["i64"]],
        ["rt_acr_current_actor", null, ["i64"]],
        ["rt_acr_claim_worker_wake_ex", ["i64"], ["i64"]],
        ["rt_acr_claim_worker_wake", ["i64"], ["i64"]],
        ["rt_acr_reactor_shard_has_waiters", ["i64"], ["i64"]],
        ["rt_acr_reactor_kick_worker", ["i64"], null],
        ["rt_acr_signal_worker", ["i64", "i64"], null],
        ["rt_acr_wake_local_io", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_wake_batch_on_worker", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_pool_pop", ["i64", "i64"], ["i64", "i64", "i64", "i64"]],
        ["rt_acr_init_tc", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_deliver_msg", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_finish_handoff", null, null],
        ["rt_acr_try_recv_handoff", ["i64"], ["i64"]],
        ["rt_acr_decode_local_down", ["i64"], ["val"]],
        ["rt_acr_deliver_local_down", ["i64", "i64", "i64", "i64"], null],
        ["rt_acr_reap_actor", ["i64", "i64", "i64"], null],
        ["rt_acr_slot_oom", ["i64", "i64"], null],
        ["rt_acr_worker_entry", ["i64"], null],
        ["rt_acr_sim_release", null, null],
        ["rt_acr_park_wait_io", ["i64"], null],
        ["rt_acr_wake_from_io", ["i64"], null],
        ["rt_acr_probe_fsgsbase", null, ["i64"]],
        ["rt_acr_probe_pagesz", null, ["i64"]],
        ["rt_acr_auxv_pagesz", null, ["i64"]],
        ["rt_acr_ensure_sched", null, null],
        ["rt_acr_reclaim_heap_keep_rb", ["i64"], null],
        ["rt_acr_actor_catch", ["val"], null],
        ["rt_acr_apply_list_entry", null, ["val"]],
        ["rt_acr_actor_entry", null, null],
        ["rt_acr_actor_finish", ["i64"], null],
        ["rt_acr_poll_slow", null, null],
        ["rt_acr_park_gc_move", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_park_evac", null, null],
        ["rt_acr_park_restore", null, null],
        ["rt_acr_clock_now", ["i64"], ["i64"]],
        ["rt_acr_dl_after", ["i64", "i64"], ["i64"]],
        ["rt_acr_park_timer_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_park_key", ["i64"], ["i64"]],
        ["rt_acr_arm_pending_locked", ["i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_recv_mbox_impl", ["i64"], ["val", "i64"]],
        ["rt_acr_self", null, ["val"]],
        ["rt_acr_make_ref", null, ["val"]],
        ["rt_acr_spawn", ["val", "val"], ["val"]],
        ["rt_acr_send", ["val", "val"], ["val"]],
        ["rt_acr_mv_detach", ["val"], ["i64"]],
        ["rt_acr_mv_drop", ["i64"], null],
        ["rt_acr_mv_pin_ok", ["i64"], ["i64"]],
        ["rt_acr_mv_old_bump", ["i64"], ["i64"]],
        ["rt_acr_mv_adopt", ["i64"], ["val"]],
        ["rt_acr_send_move", ["val", "val"], ["val"]],
        ["rt_acr_recv_vec_kind", ["val", "i64"], ["val"]],
        ["rt_acr_recv_i64_vec", ["val"], ["val"]],
        ["rt_acr_recv_f64_vec", ["val"], ["val"]],
        ["rt_acr_recv_slow", null, ["val"]],
        ["rt_acr_recv_pbatch", null, ["val"]],
        ["rt_acr_recv", null, ["val"]],
        ["rt_acr_recv_timeout", ["val"], ["val"]],
        ["rt_acr_ok_cons", ["val"], ["val"]],
        ["rt_acr_recv_deadline", ["val"], ["val"]],
        ["rt_acr_recv_mbox_raw", ["val"], ["val"]],
        ["rt_acr_monitor", ["val"], ["val"]]
      ]
    ),
    xaAcrLinksExpectedSigs()
  );
}

/** Extend fn-lbl-map with first-class ACR builtin closure mappings (__acr_b_*). */
export function xaAcrRtBcloFnLbls(fnLblMap: unknown): unknown {
  const __th_1 = fnLblMap;
  const __th_2 = xaSbPut("__acr_b_self", ["rt_acr_self", "rt_acr_clo_self", 0n], __th_1);
  const __th_3 = xaSbPut("__acr_b_spawn", ["rt_acr_spawn", "rt_acr_clo_spawn", 2n], __th_2);
  const __th_4 = xaSbPut("__acr_b_send", ["rt_acr_send", "rt_acr_clo_send", 2n], __th_3);
  const __th_5 = xaSbPut("__acr_b_recv", ["rt_acr_recv", "rt_acr_clo_recv", 0n], __th_4);
  const __th_6 = xaSbPut("__acr_b_recv_timeout", ["rt_acr_recv_timeout", "rt_acr_clo_recv_timeout", 1n], __th_5);
  const __th_7 = xaSbPut("__acr_b_recv_mbox_raw", ["rt_acr_recv_mbox_raw", "rt_acr_clo_recv_mbox_raw", 1n], __th_6);
  return xaSbPut("__acr_b_monitor", ["rt_acr_monitor", "rt_acr_clo_monitor", 1n], __th_7);
}

