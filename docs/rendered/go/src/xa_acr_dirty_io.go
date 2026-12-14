// [Alien pure view (go) | 23 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Tail-recursively reverse-prepend elements of rxs onto acc.
// local
func xaAcrDioRevPrepend(rxs any, acc any) any {
	if (rxs == nil) {
		return acc
	} else {
		return xaAcrDioRevPrepend(alTail(rxs), alCons(alHead(rxs), acc))
	}
}

// Tail-recursively fold a list of form groups into a single reversed accumulator.
// local
func xaAcrDioConcatRev(groups any, acc any) any {
	if (groups == nil) {
		return acc
	} else {
		return xaAcrDioConcatRev(alTail(groups), xaAcrDioRevPrepend(alHead(groups), acc))
	}
}

// Flatten a list of Alien-S v2 form groups preserving declaration order.
// local
func xaAcrDioConcat(groups any) any {
	return reverse(xaAcrDioConcatRev(groups, nil))
}

// Emit forward normalized .data IR for dirty I/O pool state and first-class builtin closures.
func xaAcrDioDataIr() any {
	return reverse(
		func() any {
			__th_1 := xaAsm(
				nil,
				align8(),
				label("acr_dio_inited"),
				quadData(0),
				label("acr_dio_init_lock"),
				quadData(0),
				label("acr_dio_nworkers"),
				quadData(0),
				label("acr_dio_q_lock"),
				quadData(0),
				label("acr_dio_q_head"),
				quadData(0),
				label("acr_dio_q_tail"),
				quadData(0),
				label("acr_dio_q_futex"),
				quadData(0),
				label("acr_dio_d_head"),
				quadData(0),
				label("acr_dio_d_tail"),
				quadData(0),
				label("acr_dio_d_backoff_head"),
				quadData(0),
				label("acr_dio_d_backoff_tail"),
				quadData(0),
				label("acr_dio_deferred"),
				quadData(0),
				label("acr_dio_retry_owner"),
				quadData(0),
				label("acr_dio_base"),
				quadData(0),
				label("acr_dio_queued"),
				quadData(0),
				label("acr_dio_running"),
				quadData(0),
				label("acr_dio_slow"),
				quadData(0),
				label("acr_dio_readers"),
				quadData(0),
				label("acr_dio_stdin_mode"),
				quadData(0),
				label("acr_dio_proc_refs"),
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
				label("acr_dio_fast_inited"),
				quadData(0),
				label("acr_dio_fast_init_lock"),
				quadData(0),
				label("acr_dio_fast_nworkers"),
				quadData(0),
				label("acr_dio_fast_q_lock"),
				quadData(0),
				label("acr_dio_fast_q_head"),
				quadData(0),
				label("acr_dio_fast_q_tail"),
				quadData(0),
				label("acr_dio_fast_q_futex"),
				quadData(0),
				label("acr_dio_fast_base"),
				quadData(0),
				label("acr_dio_fast_queued"),
				quadData(0),
				label("acr_dio_fast_running"),
				quadData(0),
				label("acr_dio_fast_slow"),
				quadData(0),
				label("acr_dio_fast_readers"),
				quadData(0),
			)
			__th_2 := xaRtDataBclo("rt_acr_clo_io_read_file", "rt_acr_io_read_file", 1, __th_1)
			__th_3 := xaRtDataBclo("rt_acr_clo_io_write_file", "rt_acr_io_write_file", 2, __th_2)
			__th_4 := xaRtDataBclo("rt_acr_clo_io_append_file", "rt_acr_io_append_file", 2, __th_3)
			__th_5 := xaRtDataBclo("rt_acr_clo_io_bytes_write_file", "rt_acr_io_bytes_write_file", 3, __th_4)
			__th_6 := xaRtDataBclo("rt_acr_clo_io_sys_stat", "rt_acr_io_sys_stat", 1, __th_5)
			__th_7 := xaRtDataBclo("rt_acr_clo_io_sys_mkdir", "rt_acr_io_sys_mkdir", 1, __th_6)
			__th_8 := xaRtDataBclo("rt_acr_clo_io_sys_rename", "rt_acr_io_sys_rename", 2, __th_7)
			__th_9 := xaRtDataBclo("rt_acr_clo_io_sys_unlink", "rt_acr_io_sys_unlink", 1, __th_8)
			__th_10 := xaRtDataBclo("rt_acr_clo_io_read_line", "rt_acr_io_read_line", 0, __th_9)
			__th_11 := xaRtDataBclo("rt_acr_clo_io_sys_exec", "rt_acr_io_sys_exec", 2, __th_10)
			__th_12 := xaRtDataBclo("rt_acr_clo_io_proc_spawn", "rt_acr_io_proc_spawn", 1, __th_11)
			__th_13 := xaRtDataBclo("rt_acr_clo_io_proc_write", "rt_acr_io_proc_write", 2, __th_12)
			__th_14 := xaRtDataBclo("rt_acr_clo_io_proc_read_line", "rt_acr_io_proc_read_line", 1, __th_13)
			__th_15 := xaRtDataBclo("rt_acr_clo_io_proc_wait", "rt_acr_io_proc_wait", 1, __th_14)
			__th_16 := xaRtDataBclo("rt_acr_clo_io_sys_lstat", "rt_acr_io_sys_lstat", 1, __th_15)
			__th_17 := xaRtDataBclo("rt_acr_clo_io_sys_readlink", "rt_acr_io_sys_readlink", 1, __th_16)
			__th_18 := xaRtDataBclo("rt_acr_clo_io_sys_getcwd", "rt_acr_io_sys_getcwd", 0, __th_17)
			__th_19 := xaRtDataBclo("rt_acr_clo_io_sys_readdir", "rt_acr_io_sys_readdir", 1, __th_18)
			__th_20 := xaRtDataBclo("rt_acr_clo_io_shm_ring_call", "rt_acr_io_shm_ring_call", 3, __th_19)
			__th_21 := xaRtDataBclo("rt_acr_clo_io_fd_flock", "rt_acr_io_fd_flock", 2, __th_20)
			__th_22 := xaRtDataBclo("rt_acr_clo_io_fd_fdatasync", "rt_acr_io_fd_fdatasync", 1, __th_21)
			return xaRtDataBclo("rt_acr_clo_io_fd_fsync_dir", "rt_acr_io_fd_fsync_dir", 1, __th_22)
		}(),
	)
}

// Return the exact list of static .data labels defined by xa-acr-dio-data-ir.
func xaAcrDioDataLabels() any {
	return []any{
		"acr_dio_inited",
		"acr_dio_init_lock",
		"acr_dio_nworkers",
		"acr_dio_q_lock",
		"acr_dio_q_head",
		"acr_dio_q_tail",
		"acr_dio_q_futex",
		"acr_dio_d_head",
		"acr_dio_d_tail",
		"acr_dio_d_backoff_head",
		"acr_dio_d_backoff_tail",
		"acr_dio_deferred",
		"acr_dio_retry_owner",
		"acr_dio_base",
		"acr_dio_queued",
		"acr_dio_running",
		"acr_dio_slow",
		"acr_dio_readers",
		"acr_dio_stdin_mode",
		"acr_dio_proc_refs",
		"acr_dio_fast_inited",
		"acr_dio_fast_init_lock",
		"acr_dio_fast_nworkers",
		"acr_dio_fast_q_lock",
		"acr_dio_fast_q_head",
		"acr_dio_fast_q_tail",
		"acr_dio_fast_q_futex",
		"acr_dio_fast_base",
		"acr_dio_fast_queued",
		"acr_dio_fast_running",
		"acr_dio_fast_slow",
		"acr_dio_fast_readers",
		"rt_acr_clo_io_read_file",
		"rt_acr_clo_io_write_file",
		"rt_acr_clo_io_append_file",
		"rt_acr_clo_io_bytes_write_file",
		"rt_acr_clo_io_sys_stat",
		"rt_acr_clo_io_sys_mkdir",
		"rt_acr_clo_io_sys_rename",
		"rt_acr_clo_io_sys_unlink",
		"rt_acr_clo_io_read_line",
		"rt_acr_clo_io_sys_exec",
		"rt_acr_clo_io_proc_spawn",
		"rt_acr_clo_io_proc_write",
		"rt_acr_clo_io_proc_read_line",
		"rt_acr_clo_io_proc_wait",
		"rt_acr_clo_io_sys_lstat",
		"rt_acr_clo_io_sys_readlink",
		"rt_acr_clo_io_sys_getcwd",
		"rt_acr_clo_io_sys_readdir",
		"rt_acr_clo_io_shm_ring_call",
		"rt_acr_clo_io_fd_flock",
		"rt_acr_clo_io_fd_fdatasync",
		"rt_acr_clo_io_fd_fsync_dir",
	}
}

// Return the exact quad-label relocation targets referenced by xa-acr-dio-data-ir.
func xaAcrDioRelocTargets() any {
	return []any{
		"rt_acr_io_read_file",
		"rt_acr_io_write_file",
		"rt_acr_io_append_file",
		"rt_acr_io_bytes_write_file",
		"rt_acr_io_sys_stat",
		"rt_acr_io_sys_mkdir",
		"rt_acr_io_sys_rename",
		"rt_acr_io_sys_unlink",
		"rt_acr_io_read_line",
		"rt_acr_io_sys_exec",
		"rt_acr_io_proc_spawn",
		"rt_acr_io_proc_write",
		"rt_acr_io_proc_read_line",
		"rt_acr_io_proc_wait",
		"rt_acr_io_sys_lstat",
		"rt_acr_io_sys_readlink",
		"rt_acr_io_sys_getcwd",
		"rt_acr_io_sys_readdir",
		"rt_acr_io_shm_ring_call",
		"rt_acr_io_fd_flock",
		"rt_acr_io_fd_fdatasync",
		"rt_acr_io_fd_fsync_dir",
	}
}

// Return static AIR (data ...) forms for dirty I/O env key, empty string, and errors.
// local
func xaAcrDioDataForms() any {
	return []any{
		[]any{alSym("data"), "acr_d_env_dirty_workers", "raw", "ALIEN_ACR_DIRTY_WORKERS="},
		[]any{alSym("data"), "acr_d_dio_empty", "string", ""},
		[]any{alSym("data"), "acr_d_dio_stdin_path", "raw", "/proc/self/fd/0"},
		[]any{
			alSym("data"),
			"acr_d_msg_dio_init_err",
			"string",
			"ACR dirty I/O pool initialization error\n",
		},
		[]any{alSym("data"), "acr_d_dio_usrbin", "string", "/usr/bin/"},
		[]any{alSym("data"), "acr_d_dio_bin", "string", "/bin/"},
		[]any{alSym("data"), "acr_d_dio_usrlocbin", "string", "/usr/local/bin/"},
		[]any{alSym("data"), "acr_d_dio_sexec_pre", "string", "sys-exec: cannot execute '"},
		[]any{alSym("data"), "acr_d_dio_pspawn_pre", "string", "proc-spawn: cannot execute '"},
		[]any{
			alSym("data"),
			"acr_d_dio_sexec_post",
			"string",
			"' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)",
		},
		[]any{alSym("data"), "acr_d_dio_sexec_post2", "string", "'"},
		[]any{alSym("data"), "acr_d_dio_nl", "string", "\n"},
		[]any{alSym("data"), "acr_d_dio_rl_toolarge", "string", "read-line exceeded 16 MiB limit\n"},
		[]any{alSym("data"), "acr_d_dio_proc_handle", "string", "proc: invalid or closed handle\n"},
		[]any{alSym("data"), "acr_d_dio_proc_full", "string", "proc-spawn: process table full\n"},
		[]any{
			alSym("data"),
			"acr_d_dio_argv_big",
			"string",
			"sys-exec/proc-spawn: argv exceeds 1048576 entries\n",
		},
		[]any{
			alSym("data"),
			"acr_d_dio_argv_bytes",
			"string",
			"sys-exec/proc-spawn: argv exceeds 16777216 bytes\n",
		},
	}
}

// Emit the actor-side read-file wrapper that parks the caller during blocking reads.
// local
func xaAcrDioAbiRead() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_read_file",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("rstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pbuf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 1},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("rstack")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, alSym("sb")},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
							7,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sfd"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 21},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("sfd")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("rstack")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, alSym("sb")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
							[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
							0,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rbuf"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							},
							[]any{
								alSym("rlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
							},
							[]any{
								alSym("rcap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rlen"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("rbuf"), alSym("rcap")},
								[]any{alSym("ret"), []any{alSym("data"), "acr_d_dio_empty"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sb"), 2},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
									[]any{
										alSym("totb"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), alSym("rlen"), 24}, -8},
									},
									[]any{
										alSym("used_sb"),
										alSym("i64"),
										[]any{
											alSym("-"),
											[]any{alSym("hp-get")},
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
												0,
											},
										},
									},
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
									[]any{
										alSym("or"),
										[]any{alSym("u>"), alSym("used_sb"), alSym("mlft")},
										[]any{alSym("u>"), alSym("totb"), []any{alSym("-"), alSym("mlft"), alSym("used_sb")}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("rbuf"), alSym("rcap")},
										[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{alSym("call"), "rt_w1s_str_alloc_large", alSym("rlen"), 0},
								},
								[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
							},
							[]any{
								alSym("call-void"),
								"rt_acr_dio_memcpy",
								[]any{alSym("+"), alSym("oo"), 16},
								alSym("rbuf"),
								alSym("rlen"),
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oo")}, 8, alSym("rlen")},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
								alSym("rlen"),
								[]any{alSym("trunc"), alSym("i8"), 0},
							},
							[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("rbuf"), alSym("rcap")},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
	}
}

// Emit the shared slow-lane handoff and the write/append wrappers.
// local
func xaAcrDioAbiWrite() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_finish_write_handoff",
			[]any{
				[]any{alSym("act"), alSym("i64")},
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("pbuf"), alSym("i64")},
				[]any{alSym("dbuf"), alSym("i64")},
				[]any{alSym("dlen"), alSym("i64")},
				[]any{alSym("mflags"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sfd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
					},
					[]any{
						alSym("oflags"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 104},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("sfd"), 0},
								[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
							[]any{alSym("ret")},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 22},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("sfd")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("job")},
						32,
						[]any{alSym("+"), alSym("dbuf"), alSym("soff")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("job")},
						40,
						[]any{alSym("-"), alSym("dlen"), alSym("soff")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, alSym("mflags")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, -1},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 96, alSym("pbuf")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("job")},
						104,
						alSym("oflags"),
					},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("err"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("err"), 8}, []any{alSym("ret")}},
						[]any{
							alSym("set!"),
							alSym("sfd"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
						},
						[]any{
							alSym("set!"),
							alSym("soff"),
							[]any{
								alSym("+"),
								alSym("soff"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_write_file",
			[]any{[]any{alSym("path"), alSym("val")}, []any{alSym("content"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("path")}, 7}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("content")}, 7}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{
						alSym("co"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("content")}, 2},
					},
					[]any{
						alSym("clen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("co")}, 8},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("dstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pbuf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("dbuf"), alSym("i64")}, []any{alSym("dcap"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_dio_detach_bytes",
							[]any{alSym("+"), alSym("co"), 16},
							alSym("clen"),
							alSym("dstack"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dbuf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 2},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("dbuf")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, alSym("clen")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, alSym("sb")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
						[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
								7,
							},
							[]any{
								alSym("call-void"),
								"rt_acr_dio_finish_write_handoff",
								alSym("act"),
								alSym("job"),
								alSym("pbuf"),
								alSym("dbuf"),
								alSym("clen"),
								420,
							},
						},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("dbuf"), alSym("dcap")},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_append_file",
			[]any{[]any{alSym("path"), alSym("val")}, []any{alSym("content"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("path")}, 7}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("content")}, 7}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{
						alSym("co"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("content")}, 2},
					},
					[]any{
						alSym("clen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("co")}, 8},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("dstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pbuf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("dbuf"), alSym("i64")}, []any{alSym("dcap"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_dio_detach_bytes",
							[]any{alSym("+"), alSym("co"), 16},
							alSym("clen"),
							alSym("dstack"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dbuf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 3},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("dbuf")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, alSym("clen")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, alSym("sb")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
						[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
								7,
							},
							[]any{
								alSym("call-void"),
								"rt_acr_dio_finish_write_handoff",
								alSym("act"),
								alSym("job"),
								alSym("pbuf"),
								alSym("dbuf"),
								alSym("clen"),
								420,
							},
						},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("dbuf"), alSym("dcap")},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
				},
			},
		},
	}
}

// Emit the bytes-write-file wrapper, which preserves the requested file mode.
// local
func xaAcrDioAbiBytesWrite() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_bytes_write_file",
			[]any{
				[]any{alSym("data_v"), alSym("val")},
				[]any{alSym("path"), alSym("val")},
				[]any{alSym("mode"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_sb_chk_cap", 4},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("path")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("data_v")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("mode")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("po"), alSym("i64"), []any{alSym("-"), alSym("wp"), 2}},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("plen")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("po"), 16}},
										alSym("i"),
									},
								},
								0,
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_nul"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
							[]any{alSym("do_"), alSym("i64"), []any{alSym("-"), alSym("wd"), 2}},
							[]any{
								alSym("dlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("do_")}, 8},
							},
							[]any{alSym("m"), alSym("i64"), []any{alSym("and"), []any{alSym("sar"), alSym("wm"), 3}, 4095}},
							[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
							[]any{alSym("dstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
							[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
							[]any{
								alSym("call"),
								"rt_acr_dio_detach_cstr",
								[]any{alSym("+"), alSym("po"), 16},
								alSym("plen"),
								alSym("pstack"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pbuf"), 0},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_io"}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("dbuf"), alSym("i64")}, []any{alSym("dcap"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_acr_dio_detach_bytes",
									[]any{alSym("+"), alSym("do_"), 16},
									alSym("dlen"),
									alSym("dstack"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dbuf"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
										[]any{alSym("call-void"), "rt_err_io"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 4},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("dbuf")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, alSym("dlen")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("job")},
									48,
									[]any{alSym("or"), alSym("m"), []any{alSym("shl"), alSym("sb"), 16}},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
								[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
										7,
									},
									[]any{
										alSym("call-void"),
										"rt_acr_dio_finish_write_handoff",
										alSym("act"),
										alSym("job"),
										alSym("pbuf"),
										alSym("dbuf"),
										alSym("dlen"),
										[]any{alSym("or"), alSym("m"), 65536},
									},
								},
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("dbuf"), alSym("dcap")},
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
										0,
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_io"}, []any{alSym("ret"), []any{nil}}},
								},
								[]any{alSym("ret"), []any{alSym("true")}},
							},
						},
					},
				},
			},
		},
	}
}

// Emit the stat, mkdir, rename, and unlink wrappers.
// local
func xaAcrDioAbiMetadata() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_stat",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pbuf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 5},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("rc"), -2},
									[]any{alSym("=="), alSym("rc"), -20},
									[]any{alSym("=="), alSym("rc"), -36},
								},
								[]any{alSym("ret"), []any{nil}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("mode"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
								},
								[]any{
									alSym("fsize"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72},
								},
								[]any{
									alSym("mtime"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80},
								},
								[]any{
									alSym("dir_v"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("mode"), 61440}, 16384},
										[]any{alSym("true")},
										[]any{nil},
									},
								},
								[]any{alSym("l1"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("dir_v"), []any{nil}}},
								[]any{
									alSym("l2"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_b_cons",
										[]any{alSym("fix-word"), []any{alSym("shl"), alSym("mode"), 3}},
										alSym("l1"),
									},
								},
								[]any{alSym("mt_v"), alSym("val"), []any{alSym("call"), "rt_i64_to_val", alSym("mtime")}},
								[]any{alSym("l3"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("mt_v"), alSym("l2")}},
								[]any{alSym("sz_v"), alSym("val"), []any{alSym("call"), "rt_i64_to_val", alSym("fsize")}},
							},
							[]any{alSym("tailcall"), "rt_b_cons", alSym("sz_v"), alSym("l3")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_mkdir",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("pbuf"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 6},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("=="), alSym("rc"), -17}},
								[]any{alSym("true")},
								[]any{nil},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_rename",
			[]any{[]any{alSym("src"), alSym("val")}, []any{alSym("dst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("src")},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("dst")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("so"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
					},
					[]any{alSym("do_"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 2}},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("do_")}, 8},
					},
					[]any{alSym("sstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("dstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("sbuf"), alSym("i64")}, []any{alSym("scap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("so"), 16},
						alSym("slen"),
						alSym("sstack"),
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("sbuf"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("dbuf"), alSym("i64")}, []any{alSym("dcap"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_dio_detach_cstr",
							[]any{alSym("+"), alSym("do_"), 16},
							alSym("dlen"),
							alSym("dstack"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dbuf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("sbuf"), alSym("scap")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 7},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("sbuf")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("dbuf")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
						[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("dbuf"), alSym("dcap")},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("sbuf"), alSym("scap")},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
									0,
								},
								[]any{alSym("true")},
								[]any{nil},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_unlink",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("pbuf"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 8},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
								0,
							},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
			},
		},
	}
}

// Emit the lstat, readlink, and getcwd wrappers.
// local
func xaAcrDioAbiPaths() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_lstat",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pbuf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 10},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("rc"), -2},
									[]any{alSym("=="), alSym("rc"), -20},
									[]any{alSym("=="), alSym("rc"), -36},
								},
								[]any{alSym("ret"), []any{nil}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("mode"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
								},
								[]any{
									alSym("fsize"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72},
								},
								[]any{
									alSym("mtime"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80},
								},
								[]any{
									alSym("dir_v"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("mode"), 61440}, 16384},
										[]any{alSym("true")},
										[]any{nil},
									},
								},
								[]any{alSym("l1"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("dir_v"), []any{nil}}},
								[]any{
									alSym("l2"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_b_cons",
										[]any{alSym("fix-word"), []any{alSym("shl"), alSym("mode"), 3}},
										alSym("l1"),
									},
								},
								[]any{alSym("mt_v"), alSym("val"), []any{alSym("call"), "rt_i64_to_val", alSym("mtime")}},
								[]any{alSym("l3"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("mt_v"), alSym("l2")}},
								[]any{alSym("sz_v"), alSym("val"), []any{alSym("call"), "rt_i64_to_val", alSym("fsize")}},
							},
							[]any{alSym("tailcall"), "rt_b_cons", alSym("sz_v"), alSym("l3")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_readlink",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("ostack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("pbuf"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 11},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("ostack")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym(">="), alSym("rc"), 4096}},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w1s_str_from_buf", alSym("ostack"), alSym("rc")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_getcwd",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("ostack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 12},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("ostack")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
				[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("rc"), 2},
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ostack")}, 0},
								},
								47,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("ostack"), []any{alSym("-"), alSym("rc"), 1}},
					},
				},
			},
		},
	}
}

// Emit the readdir wrapper that unpacks names on the actor heap.
// local
func xaAcrDioAbiDirectory() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_readdir",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("ostack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbuf"), alSym("i64")}, []any{alSym("pcap"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_dio_detach_cstr",
						[]any{alSym("+"), alSym("po"), 16},
						alSym("plen"),
						alSym("pstack"),
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("pbuf"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 13},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("pbuf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("ostack")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("pbuf"), alSym("pcap")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("err"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
							},
							[]any{
								alSym("rbuf"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							},
							[]any{
								alSym("rused"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
							},
							[]any{
								alSym("rcap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("err"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("rbuf"), alSym("rcap")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("acc"), alSym("val"), []any{nil}}, []any{alSym("off"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("off"), alSym("rused")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("nlen"), alSym("i64"), 0},
										[]any{alSym("np"), alSym("i64"), []any{alSym("+"), alSym("rbuf"), alSym("off")}},
									},
									[]any{
										alSym("while"),
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("np")}, alSym("nlen")},
											},
											0,
										},
										[]any{alSym("set!"), alSym("nlen"), []any{alSym("+"), alSym("nlen"), 1}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("s"),
												alSym("val"),
												[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("np"), alSym("nlen")},
											},
										},
										[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("s"), alSym("acc")}},
									},
									[]any{
										alSym("set!"),
										alSym("off"),
										[]any{alSym("+"), []any{alSym("+"), alSym("off"), alSym("nlen")}, 1},
									},
								},
							},
							[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("rbuf"), alSym("rcap")},
							[]any{alSym("ret"), alSym("acc")},
						},
					},
				},
			},
		},
	}
}

// Emit stdin read-line and the shared result conversion for subprocess pipes.
// local
func xaAcrDioAbiReadLine() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_finish_read_line",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("err"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
					},
					[]any{
						alSym("buf"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
					},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72},
					},
					[]any{
						alSym("got"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("err"), 5},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("err"), 3},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_rl_toolarge"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("err"), 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_sandbox_mem_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("err"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("got"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("buf"), alSym("cap")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("used_sb"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{alSym("hp-get")},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
										0,
									},
								},
							},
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
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("used_sb"), alSym("mlft")},
								[]any{
									alSym("u>"),
									[]any{alSym("+"), alSym("cap"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 24}, -8}},
									[]any{alSym("-"), alSym("mlft"), alSym("used_sb")},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("buf"), alSym("cap")},
								[]any{alSym("call-void"), "rt_sandbox_mem_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("s"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("n"), 0},
								[]any{alSym("data"), "acr_d_dio_empty"},
								[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf"), alSym("n")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("buf"), alSym("cap")},
					[]any{alSym("ret"), alSym("s")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_read_line",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_rl_stdin_poison"}},
						0,
					},
					0,
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_rl_toolarge"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("sb_rem"), alSym("i64"), []any{alSym("call"), "rt_acr_dio_sb_rem"}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 14},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("sb_rem")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80, 0},
				[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
				[]any{alSym("ret"), []any{alSym("call"), "rt_acr_dio_finish_read_line", alSym("job")}},
			},
		},
	}
}

// Emit the sys-exec wrapper that marshals input and reconstructs the result.
// local
func xaAcrDioAbiExec() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_sys_exec",
			[]any{[]any{alSym("argv"), alSym("val")}, []any{alSym("stdin_str"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 16},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("stdin_str")}, 7}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{
						alSym("so"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("stdin_str")}, 2},
					},
					[]any{
						alSym("sin_len"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
					},
					[]any{alSym("sb_rem"), alSym("i64"), []any{alSym("call"), "rt_acr_dio_sb_rem"}},
					[]any{alSym("avstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("instack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("av_buf"), alSym("i64")}, []any{alSym("av_cap"), alSym("i64")}},
					[]any{alSym("call"), "rt_acr_dio_detach_argv", alSym("argv"), alSym("avstack")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("av_buf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("in_buf"), alSym("i64")}, []any{alSym("in_cap"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_dio_detach_bytes",
							[]any{alSym("+"), alSym("so"), 16},
							alSym("sin_len"),
							alSym("instack"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("in_buf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("av_buf"), alSym("av_cap")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 15},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("av_buf")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("in_buf")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("job")},
							40,
							alSym("sin_len"),
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, alSym("sb_rem")},
						[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("in_buf"), alSym("in_cap")},
						[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("av_buf"), alSym("av_cap")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("err"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("err"), 2},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("err"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("code"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
									},
									[]any{
										alSym("out_buf"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64},
									},
									[]any{
										alSym("out_used"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72},
									},
									[]any{
										alSym("out_cap"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80},
									},
									[]any{
										alSym("err_buf"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 96},
									},
									[]any{
										alSym("err_used"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 104},
									},
									[]any{
										alSym("err_cap"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 112},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u>"), alSym("out_used"), 536870880},
										[]any{alSym("u>"), alSym("err_used"), 536870880},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("out_buf"), alSym("out_cap")},
										[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("err_buf"), alSym("err_cap")},
										[]any{alSym("call-void"), "rt_prim_oob"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
											[]any{
												alSym("need"),
												alSym("i64"),
												[]any{alSym("+"), []any{alSym("+"), alSym("out_used"), alSym("err_used")}, 256},
											},
											[]any{
												alSym("used_sb"),
												alSym("i64"),
												[]any{
													alSym("-"),
													[]any{alSym("hp-get")},
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
														0,
													},
												},
											},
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
											[]any{
												alSym("or"),
												[]any{alSym("u>"), alSym("used_sb"), alSym("mlft")},
												[]any{alSym("u>"), alSym("need"), []any{alSym("-"), alSym("mlft"), alSym("used_sb")}},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("out_buf"), alSym("out_cap")},
												[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("err_buf"), alSym("err_cap")},
												[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
												[]any{alSym("ret"), []any{nil}},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("out_s"),
											alSym("val"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("out_used"), 0},
												[]any{alSym("data"), "acr_d_dio_empty"},
												[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("out_buf"), alSym("out_used")},
											},
										},
									},
									[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("out_buf"), alSym("out_cap")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("err_s"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("err_used"), 0},
													[]any{alSym("data"), "acr_d_dio_empty"},
													[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("err_buf"), alSym("err_used")},
												},
											},
										},
										[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("err_buf"), alSym("err_cap")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("l1"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("err_s"), []any{nil}}},
												[]any{alSym("l2"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("out_s"), alSym("l1")}},
											},
											[]any{
												alSym("tailcall"),
												"rt_b_cons",
												[]any{alSym("fix-word"), []any{alSym("shl"), alSym("code"), 3}},
												alSym("l2"),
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

// Emit the proc-spawn and proc-write wrappers.
// local
func xaAcrDioAbiProcInput() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_proc_spawn",
			[]any{[]any{alSym("argv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 16},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("avstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("av_buf"), alSym("i64")}, []any{alSym("av_cap"), alSym("i64")}},
					[]any{alSym("call"), "rt_acr_dio_detach_argv", alSym("argv"), alSym("avstack")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("av_buf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 16},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("av_buf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
					[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("av_buf"), alSym("av_cap")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("err"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("err"), 4},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_full"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("err"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
									3,
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_proc_write",
			[]any{[]any{alSym("h"), alSym("val")}, []any{alSym("data"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 16},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}},
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("data")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("hi"), 64},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
							[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dw"), 7},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 17},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("hi")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, -1},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
								[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("err"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("err"), 5},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("err"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1s_io_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 2},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_str"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("dw"), 2}},
								[]any{
									alSym("slen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
								},
								[]any{alSym("dstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("dbuf"), alSym("i64")}, []any{alSym("dcap"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_acr_dio_detach_bytes",
									[]any{alSym("+"), alSym("so"), 16},
									alSym("slen"),
									alSym("dstack"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dbuf"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 17},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("hi")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("dbuf")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, alSym("slen")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
								[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
								[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("dbuf"), alSym("dcap")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("err"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("err"), 5},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("err"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1s_io_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Emit the proc-read-line and proc-wait wrappers.
// local
func xaAcrDioAbiProcOutput() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_proc_read_line",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 16},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("hi"), 64},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
							[]any{alSym("sb_rem"), alSym("i64"), []any{alSym("call"), "rt_acr_dio_sb_rem"}},
							[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 18},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("hi")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("sb_rem")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80, 0},
						[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
						[]any{alSym("ret"), []any{alSym("call"), "rt_acr_dio_finish_read_line", alSym("job")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_proc_wait",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 16},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("hi"), 64},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
							[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 19},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("hi")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
						[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("err"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("err"), 5},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_proc_handle"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("err"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
										3,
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

// Emit the SHM call wrapper that parks the actor only for a pending response.
// local
func xaAcrDioAbiShm() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_io_shm_ring_call",
			[]any{
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("req"), alSym("val")},
				[]any{alSym("timeout_ms"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{
						alSym("idx"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_shm_call_begin", alSym("h"), alSym("req"), alSym("timeout_ms")},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("idx"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("dl"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1s_shm_deadline",
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("timeout_ms")}, 3},
							},
						},
						[]any{
							alSym("wst"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_shm_call_wait", alSym("idx"), 256, -1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("wst"), 0}, []any{alSym(">="), alSym("dl"), 0}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}}},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 20},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("idx")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("dl")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
							[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
							[]any{
								alSym("set!"),
								alSym("wst"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1s_shm_call_finish",
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("h")}, 3},
						alSym("idx"),
						alSym("wst"),
					},
				},
			},
		},
	}
}

// Emit the fd job submission helper and actor-side fast paths.
// local
func xaAcrDioAbiFd() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_fd_job",
			[]any{
				[]any{alSym("act"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("arg0"), alSym("i64")},
				[]any{alSym("arg1"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("job"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}}},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, alSym("op")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("arg0")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32, alSym("arg1")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 23},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("call"), "rt_acr_dio_flock_identity", alSym("job"), alSym("arg0"), 1},
								0,
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 104, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, 0},
					},
				},
				[]any{alSym("call-void"), "rt_acr_dio_submit_and_wait", alSym("act"), alSym("job")},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("op"), 23},
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
							2,
						},
					},
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_killed"}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("fix-word"),
						[]any{
							alSym("shl"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
							3,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_fd_flock",
			[]any{[]any{alSym("fd_v"), alSym("val")}, []any{alSym("op_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
							0,
						},
					},
					[]any{alSym("opw"), alSym("i64"), []any{alSym("val->i64"), alSym("op_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("act"), 0},
						[]any{alSym("and"), []any{alSym("!="), alSym("opw"), 8}, []any{alSym("!="), alSym("opw"), 16}},
					},
					[]any{alSym("tailcall"), "rt_b_fd_flock", alSym("fd_v"), alSym("op_v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("nb"), alSym("i64"), []any{alSym("or"), alSym("opw"), 32}},
						[]any{
							alSym("probe"),
							alSym("val"),
							[]any{alSym("call"), "rt_b_fd_flock", alSym("fd_v"), []any{alSym("fix-word"), alSym("nb")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("val->i64"), alSym("probe")}, []any{alSym("shl"), -11, 3}},
						[]any{alSym("ret"), alSym("probe")},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_dio_fd_job",
						alSym("act"),
						23,
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
						[]any{alSym("sar"), alSym("nb"), 3},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_fd_fdatasync",
			[]any{[]any{alSym("fd_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("tailcall"), "rt_b_fd_fdatasync", alSym("fd_v")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("act"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("act"), 0},
							[]any{alSym("tailcall"), "rt_b_fd_fdatasync", alSym("fd_v")},
						},
						[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_num"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fd"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("fd"), 2147483647},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
							},
							[]any{alSym("tailcall"), "rt_acr_dio_fd_job", alSym("act"), 24, alSym("fd"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_io_fd_fsync_dir",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("tailcall"), "rt_b_fd_fsync_dir", alSym("path")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("act"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("act"), 0},
							[]any{alSym("tailcall"), "rt_b_fd_fsync_dir", alSym("path")},
						},
						[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
						[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
								[]any{alSym("scratch"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("cap"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_acr_dio_detach_cstr",
									[]any{alSym("+"), alSym("obj"), 16},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									alSym("scratch"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("buf"), 0},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -12, 3}}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("res"),
											alSym("val"),
											[]any{alSym("call"), "rt_acr_dio_fd_job", alSym("act"), 25, alSym("buf"), 0},
										},
									},
									[]any{alSym("call-void"), "rt_acr_dio_free_buf", alSym("buf"), alSym("cap")},
									[]any{alSym("ret"), alSym("res")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Collect actor-side wrappers in declaration order for both runtime manifests.
// local
func xaAcrDioAbiRoutines() any {
	return xaAcrDioConcat(
		[]any{
			xaAcrDioAbiRead(),
			xaAcrDioAbiWrite(),
			xaAcrDioAbiBytesWrite(),
			xaAcrDioAbiMetadata(),
			xaAcrDioAbiPaths(),
			xaAcrDioAbiDirectory(),
			xaAcrDioAbiReadLine(),
			xaAcrDioAbiExec(),
			xaAcrDioAbiProcInput(),
			xaAcrDioAbiProcOutput(),
			xaAcrDioAbiShm(),
			xaAcrDioAbiFd(),
		},
	)
}

// Return the complete list of trusted Alien-S v2 forms for the ACR dirty I/O module.
func xaAcrDioForms() any {
	return xaAcrDioConcat([]any{xaAcrDioDataForms(), xaAcrDioPoolRoutines(), xaAcrDioAbiRoutines()})
}

// Return the exact signature allowlist matching every (routine ...) in xa-acr-dio-forms.
func xaAcrDioExpectedSigs() any {
	return []any{
		[]any{"rt_acr_dio_memcpy", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_dio_detach_cstr", []any{"i64", "i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_dio_detach_bytes", []any{"i64", "i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_dio_free_buf", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_dio_read_stream", []any{"i64", "i64"}, []any{"i64", "i64", "i64", "i64"}},
		[]any{
			"rt_acr_dio_read_stream_slow",
			[]any{"i64", "i64", "i64"},
			[]any{"i64", "i64", "i64", "i64"},
		},
		[]any{"rt_acr_dio_stat_at", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_stat_fd", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_stat_path", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_sb_rem", nil, []any{"i64"}},
		[]any{"rt_acr_dio_detach_argv", []any{"val", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_dio_grow_buf", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_wait_fd", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_rl_lookahead", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_stdin_mode", nil, []any{"i64"}},
		[]any{"rt_acr_dio_stdin_read1", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_rl_poison", []any{"i64"}, nil},
		[]any{"rt_acr_dio_fd_read_line", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_dio_exec_readdir", []any{"i64", "i64", "i64"}, nil},
		[]any{
			"rt_acr_dio_exec_fail_job",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"},
			nil,
		},
		[]any{"rt_acr_dio_exec_sys_exec", []any{"i64"}, nil},
		[]any{"rt_acr_dio_publish_child", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_cancelled", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_unpublish_child", []any{"i64"}, nil},
		[]any{"rt_acr_dio_reap_child", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_write_nonblock", []any{"i64", "i64", "i64"}, []any{"i64", "i64"}},
		[]any{"rt_acr_dio_write_all", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_cancel_proc", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_dio_exec_proc_spawn", []any{"i64"}, nil},
		[]any{"rt_acr_dio_exec_proc_write", []any{"i64"}, nil},
		[]any{"rt_acr_dio_exec_proc_read_line", []any{"i64"}, nil},
		[]any{"rt_acr_dio_exec_proc_wait", []any{"i64"}, nil},
		[]any{"rt_acr_dio_exec_write_slow", []any{"i64"}, nil},
		[]any{"rt_acr_dio_flock_identity", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_flock_wait", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_sync_dir", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_exec_fd", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_dio_exec_job", []any{"i64"}, nil},
		[]any{"rt_acr_dio_op_is_fast", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_spawn_worker", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_maybe_grow", nil, nil},
		[]any{"rt_acr_dio_blocked_maybe_grow", nil, nil},
		[]any{"rt_acr_dio_fast_maybe_grow", nil, nil},
		[]any{"rt_acr_dio_job_blocking", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_cancel_job", []any{"i64"}, nil},
		[]any{"rt_acr_dio_append_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_dio_unlink_locked", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_dio_retry_head_locked", nil, []any{"i64", "i64", "i64"}},
		[]any{"rt_acr_dio_defer_flock", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_dio_worker_loop", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_dio_worker_entry", []any{"i64"}, nil},
		[]any{"rt_acr_dio_fast_worker_entry", []any{"i64"}, nil},
		[]any{"rt_acr_dio_ensure", nil, nil},
		[]any{"rt_acr_dio_fast_ensure", nil, nil},
		[]any{"rt_acr_dio_enqueue", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_dio_submit_and_wait", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_io_read_file", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_dio_finish_write_handoff", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_io_write_file", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_io_append_file", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_io_bytes_write_file", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_io_sys_stat", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_sys_mkdir", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_sys_rename", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_io_sys_unlink", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_sys_lstat", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_sys_readlink", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_sys_getcwd", nil, []any{"val"}},
		[]any{"rt_acr_io_sys_readdir", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_dio_finish_read_line", []any{"i64"}, []any{"val"}},
		[]any{"rt_acr_io_read_line", nil, []any{"val"}},
		[]any{"rt_acr_io_sys_exec", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_io_proc_spawn", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_proc_write", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_io_proc_read_line", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_proc_wait", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_shm_ring_call", []any{"val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_dio_fd_job", []any{"i64", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_io_fd_flock", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_io_fd_fdatasync", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_io_fd_fsync_dir", []any{"val"}, []any{"val"}},
	}
}

// Extend fn-lbl-map with first-class ACR dirty I/O builtin closure mappings.
func xaAcrDioBcloFnLbls(fnLblMap any) any {
	__th_1 := fnLblMap
	__th_2 := xaSbPut("__acr_b_read_file", []any{"rt_acr_io_read_file", "rt_acr_clo_io_read_file", 1}, __th_1)
	__th_3 := xaSbPut(
		"__acr_b_write_file",
		[]any{"rt_acr_io_write_file", "rt_acr_clo_io_write_file", 2},
		__th_2,
	)
	__th_4 := xaSbPut(
		"__acr_b_append_file",
		[]any{"rt_acr_io_append_file", "rt_acr_clo_io_append_file", 2},
		__th_3,
	)
	__th_5 := xaSbPut(
		"__acr_b_bytes_write_file",
		[]any{"rt_acr_io_bytes_write_file", "rt_acr_clo_io_bytes_write_file", 3},
		__th_4,
	)
	__th_6 := xaSbPut("__acr_b_sys_stat", []any{"rt_acr_io_sys_stat", "rt_acr_clo_io_sys_stat", 1}, __th_5)
	__th_7 := xaSbPut("__acr_b_sys_mkdir", []any{"rt_acr_io_sys_mkdir", "rt_acr_clo_io_sys_mkdir", 1}, __th_6)
	__th_8 := xaSbPut(
		"__acr_b_sys_rename",
		[]any{"rt_acr_io_sys_rename", "rt_acr_clo_io_sys_rename", 2},
		__th_7,
	)
	__th_9 := xaSbPut(
		"__acr_b_sys_unlink",
		[]any{"rt_acr_io_sys_unlink", "rt_acr_clo_io_sys_unlink", 1},
		__th_8,
	)
	__th_10 := xaSbPut("__acr_b_read_line", []any{"rt_acr_io_read_line", "rt_acr_clo_io_read_line", 0}, __th_9)
	__th_11 := xaSbPut("__acr_b_sys_exec", []any{"rt_acr_io_sys_exec", "rt_acr_clo_io_sys_exec", 2}, __th_10)
	__th_12 := xaSbPut(
		"__acr_b_proc_spawn",
		[]any{"rt_acr_io_proc_spawn", "rt_acr_clo_io_proc_spawn", 1},
		__th_11,
	)
	__th_13 := xaSbPut(
		"__acr_b_proc_write",
		[]any{"rt_acr_io_proc_write", "rt_acr_clo_io_proc_write", 2},
		__th_12,
	)
	__th_14 := xaSbPut(
		"__acr_b_proc_read_line",
		[]any{"rt_acr_io_proc_read_line", "rt_acr_clo_io_proc_read_line", 1},
		__th_13,
	)
	__th_15 := xaSbPut(
		"__acr_b_proc_wait",
		[]any{"rt_acr_io_proc_wait", "rt_acr_clo_io_proc_wait", 1},
		__th_14,
	)
	__th_16 := xaSbPut(
		"__acr_b_sys_lstat",
		[]any{"rt_acr_io_sys_lstat", "rt_acr_clo_io_sys_lstat", 1},
		__th_15,
	)
	__th_17 := xaSbPut(
		"__acr_b_sys_readlink",
		[]any{"rt_acr_io_sys_readlink", "rt_acr_clo_io_sys_readlink", 1},
		__th_16,
	)
	__th_18 := xaSbPut(
		"__acr_b_sys_getcwd",
		[]any{"rt_acr_io_sys_getcwd", "rt_acr_clo_io_sys_getcwd", 0},
		__th_17,
	)
	__th_19 := xaSbPut(
		"__acr_b_sys_readdir",
		[]any{"rt_acr_io_sys_readdir", "rt_acr_clo_io_sys_readdir", 1},
		__th_18,
	)
	__th_20 := xaSbPut(
		"__acr_b_shm_ring_call",
		[]any{"rt_acr_io_shm_ring_call", "rt_acr_clo_io_shm_ring_call", 3},
		__th_19,
	)
	__th_21 := xaSbPut("__acr_b_fd_flock", []any{"rt_acr_io_fd_flock", "rt_acr_clo_io_fd_flock", 2}, __th_20)
	__th_22 := xaSbPut(
		"__acr_b_fd_fdatasync",
		[]any{"rt_acr_io_fd_fdatasync", "rt_acr_clo_io_fd_fdatasync", 1},
		__th_21,
	)
	return xaSbPut(
		"__acr_b_fd_fsync_dir",
		[]any{"rt_acr_io_fd_fsync_dir", "rt_acr_clo_io_fd_fsync_dir", 1},
		__th_22,
	)
}

