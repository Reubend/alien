// [Alien pure view (go) | 30 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }

// Piece 1 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form.
// local
func xaAirRtW1sRtBSysExecPiece1() any {
	return []any{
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
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("argv")}, 7}, 1},
			[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
		},
	}
}

// Piece 2 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form; builds the char*[] argv (rt_w1s_argv_build) and constructs the top-level `(let* ...)` with same-shard sub-helpers for the pipe setup, fd/fork, parent I/O loop and result-build so each `def-` stays <= 140 LOC.
// local
func xaAirRtW1sRtBSysExecPiece2() any {
	return []any{
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("av_stk"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2064}}},
				[]any{
					alSym("av_buf"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w1s_argv_build", alSym("argv"), alSym("av_stk")},
				},
			},
			xaAirRtW1sRtBSysExecPipesForm(),
		},
	}
}

// `rt_b_sys_exec` pipes form: allocates p1/p2/p3 + r1, checks each `pipe2` result (cleaning up earlier fds on failure), then delegates the fd/fork/parent sequence to `-fd-form`.
// local
func xaAirRtW1sRtBSysExecPipesForm() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("p1"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("p2"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("p3"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("r1"), alSym("i64"), []any{alSym("sys"), alSym("pipe2"), alSym("p1"), 524288}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("r1"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w1s_io_err"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("r2"), alSym("i64"), []any{alSym("sys"), alSym("pipe2"), alSym("p2"), 524288}}},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("r2"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("sys-void"),
						alSym("close"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 0},
						},
					},
					[]any{
						alSym("sys-void"),
						alSym("close"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 4},
						},
					},
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("r3"), alSym("i64"), []any{alSym("sys"), alSym("pipe2"), alSym("p3"), 524288}}},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("r3"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("sys-void"),
						alSym("close"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 0},
						},
					},
					[]any{
						alSym("sys-void"),
						alSym("close"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 4},
						},
					},
					[]any{
						alSym("sys-void"),
						alSym("close"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p2")}, 0},
						},
					},
					[]any{
						alSym("sys-void"),
						alSym("close"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p2")}, 4},
						},
					},
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		xaAirRtW1sRtBSysExecFdForm(),
	}
}

// `rt_b_sys_exec` fd/fork form: destructures the 6 fds from p1/p2/p3, clones a child (or posix_spawns on macOS), runs the full child path inline, and after the child case closes the three inherited fds and hands off to `-parent-state-form`.
// local
func xaAirRtW1sRtBSysExecFdForm() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("in_rd"),
				alSym("i64"),
				[]any{
					alSym("sext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 0},
				},
			},
			[]any{
				alSym("in_wr"),
				alSym("i64"),
				[]any{
					alSym("sext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 4},
				},
			},
			[]any{
				alSym("out_rd"),
				alSym("i64"),
				[]any{
					alSym("sext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p2")}, 0},
				},
			},
			[]any{
				alSym("out_wr"),
				alSym("i64"),
				[]any{
					alSym("sext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p2")}, 4},
				},
			},
			[]any{
				alSym("err_rd"),
				alSym("i64"),
				[]any{
					alSym("sext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p3")}, 0},
				},
			},
			[]any{
				alSym("err_wr"),
				alSym("i64"),
				[]any{
					alSym("sext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p3")}, 4},
				},
			},
			[]any{alSym("pid"), alSym("i64"), []any{alSym("sys"), alSym("clone"), 17, 0, 0, 0, 0}},
		},
		[]any{
			alSym("impl"),
			[]any{
				alSym("darwin"),
				[]any{
					alSym("set!"),
					alSym("pid"),
					[]any{
						alSym("call"),
						"rt_pal_spawn_exec_search",
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("av_buf")}, 0},
						alSym("av_buf"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_envp"}},
							0,
						},
						alSym("in_rd"),
						alSym("out_wr"),
						alSym("err_wr"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_w1s_exec_fail_p", alSym("pid")}, 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("mb"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4608}}},
							[]any{
								alSym("ml"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1s_exec_fail_text",
									alSym("mb"),
									4608,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("av_buf")}, 0},
								},
							},
						},
						[]any{alSym("sys-void"), alSym("close"), alSym("in_rd")},
						[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
						[]any{alSym("sys-void"), alSym("close"), alSym("out_rd")},
						[]any{alSym("sys-void"), alSym("close"), alSym("out_wr")},
						[]any{alSym("sys-void"), alSym("close"), alSym("err_rd")},
						[]any{alSym("sys-void"), alSym("close"), alSym("err_wr")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("err_s"),
									alSym("val"),
									[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("mb"), alSym("ml")},
								},
								[]any{alSym("l1"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("err_s"), []any{nil}}},
								[]any{
									alSym("l2"),
									alSym("val"),
									[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_empty"}, alSym("l1")},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("call"),
									"rt_b_cons",
									[]any{alSym("fix-word"), []any{alSym("shl"), 127, 3}},
									alSym("l2"),
								},
							},
						},
					},
				},
			},
			[]any{alSym("portable")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("pid"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("close"), alSym("in_rd")},
				[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
				[]any{alSym("sys-void"), alSym("close"), alSym("out_rd")},
				[]any{alSym("sys-void"), alSym("close"), alSym("out_wr")},
				[]any{alSym("sys-void"), alSym("close"), alSym("err_rd")},
				[]any{alSym("sys-void"), alSym("close"), alSym("err_wr")},
				[]any{alSym("call-void"), "rt_w1s_io_err"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("pid"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cmd0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("av_buf")}, 0},
					},
					[]any{
						alSym("envp"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_envp"}},
							0,
						},
					},
					[]any{alSym("pbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}},
				},
				[]any{alSym("call-void"), "rt_w1s_sig_dfl_child"},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("in_rd"), 0},
					[]any{alSym("sys-void"), alSym("fcntl"), 0, 2, 0},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("sys"), alSym("dup3"), alSym("in_rd"), 0, 0}, -4},
						[]any{alSym("set!"), alSym("in_rd"), alSym("in_rd")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("out_wr"), 1},
					[]any{alSym("sys-void"), alSym("fcntl"), 1, 2, 0},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("sys"), alSym("dup3"), alSym("out_wr"), 1, 0}, -4},
						[]any{alSym("set!"), alSym("out_wr"), alSym("out_wr")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("err_wr"), 2},
					[]any{alSym("sys-void"), alSym("fcntl"), 2, 2, 0},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("sys"), alSym("dup3"), alSym("err_wr"), 2, 0}, -4},
						[]any{alSym("set!"), alSym("err_wr"), alSym("err_wr")},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("in_rd")},
				[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("in_wr")},
				[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("out_rd")},
				[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("out_wr")},
				[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("err_rd")},
				[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("err_wr")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("has_slash"), alSym("i64"), 0}, []any{alSym("clen"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("clen"), 480},
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cmd0")}, alSym("clen")},
								},
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cmd0")}, alSym("clen")},
								},
								47,
							},
							[]any{alSym("set!"), alSym("has_slash"), 1},
						},
						[]any{alSym("set!"), alSym("clen"), []any{alSym("+"), alSym("clen"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("has_slash"), 0},
						[]any{alSym("sys-void"), alSym("execve"), alSym("cmd0"), alSym("av_buf"), alSym("envp")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("clen"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1s_exec_try_pfx",
									[]any{alSym("data"), "rt_d_w1s_usrbin"},
									alSym("cmd0"),
									alSym("pbuf"),
									alSym("av_buf"),
									alSym("envp"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1s_exec_try_pfx",
									[]any{alSym("data"), "rt_d_w1s_bin"},
									alSym("cmd0"),
									alSym("pbuf"),
									alSym("av_buf"),
									alSym("envp"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1s_exec_try_pfx",
									[]any{alSym("data"), "rt_d_w1s_usrlocbin"},
									alSym("cmd0"),
									alSym("pbuf"),
									alSym("av_buf"),
									alSym("envp"),
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_w1s_sexec_pre"}},
					[]any{alSym("call-void"), "rt_write_all", 2, alSym("cmd0"), alSym("clen")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("has_slash"), 0},
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_w1s_sexec_post2"}},
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_w1s_sexec_post"}},
					},
					[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_nl"}},
					[]any{alSym("sys-void"), alSym("exit_group"), 127},
				},
			},
		},
		[]any{alSym("sys-void"), alSym("close"), alSym("in_rd")},
		[]any{alSym("sys-void"), alSym("close"), alSym("out_wr")},
		[]any{alSym("sys-void"), alSym("close"), alSym("err_wr")},
		xaAirRtW1sRtBSysExecParentStateForm(),
	}
}

// `rt_b_sys_exec` parent-state form: binds every parent-side state slot (stdin cursor, open flags, mmapped out/err buffers, grow_rc, pfd/wst), runs the poll pump, cleans leftover fds, handles grow_rc<0, reaps the child, and hands off to `-result-form`.
// local
func xaAirRtW1sRtBSysExecParentStateForm() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("sobj0"),
				alSym("i64"),
				[]any{alSym("-"), []any{alSym("val->i64"), alSym("stdin_str")}, 2},
			},
			[]any{
				alSym("sin_len"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sobj0")}, 8},
			},
			[]any{alSym("sin_off"), alSym("i64"), 0},
			[]any{alSym("in_open"), alSym("i64"), 0},
			[]any{alSym("out_open"), alSym("i64"), 1},
			[]any{alSym("err_open"), alSym("i64"), 1},
			[]any{alSym("out_buf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", 65536, 0}},
			[]any{alSym("out_used"), alSym("i64"), 0},
			[]any{alSym("out_cap"), alSym("i64"), 65536},
			[]any{alSym("err_buf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", 65536, 0}},
			[]any{alSym("err_used"), alSym("i64"), 0},
			[]any{alSym("err_cap"), alSym("i64"), 65536},
			[]any{alSym("grow_rc"), alSym("i64"), 0},
			[]any{alSym("pfd"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
			[]any{alSym("wst"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
		},
		[]any{
			alSym("if"),
			[]any{alSym(">"), alSym("sin_len"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("fcntl"), alSym("in_wr"), 4, 2048},
				[]any{alSym("set!"), alSym("in_open"), 1},
			},
			[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("<="), alSym("out_buf"), 0},
				[]any{alSym("<="), alSym("err_buf"), 0},
			},
			[]any{alSym("set!"), alSym("grow_rc"), -1},
			xaAirRtW1sRtBSysExecPollLoopForm(),
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("in_open"), 0},
			[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("out_open"), 0},
			[]any{alSym("sys-void"), alSym("close"), alSym("out_rd")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("err_open"), 0},
			[]any{alSym("sys-void"), alSym("close"), alSym("err_rd")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("grow_rc"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("sys"), alSym("wait4"), alSym("pid"), alSym("wst"), 0, 0}, -4},
					[]any{alSym("set!"), alSym("grow_rc"), alSym("grow_rc")},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("out_buf"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("out_buf"), alSym("out_cap")},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("err_buf"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("err_buf"), alSym("err_cap")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("grow_rc"), -2},
					[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
					[]any{alSym("call-void"), "rt_w1s_io_err"},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wst")}, 0, 0},
		[]any{
			alSym("while"),
			[]any{alSym("=="), []any{alSym("sys"), alSym("wait4"), alSym("pid"), alSym("wst"), 0, 0}, -4},
			[]any{alSym("set!"), alSym("pid"), alSym("pid")},
		},
		xaAirRtW1sRtBSysExecResultForm(),
	}
}

// `rt_b_sys_exec` poll-pump form: drains stdin into `in_wr`, reads stdout/stderr through `rt_w1s_grow_buf`-backed buffers until all three fds are closed, and records a negative `grow_rc` on allocator failure.
// local
func xaAirRtW1sRtBSysExecPollLoopForm() any {
	return []any{
		alSym("while"),
		[]any{
			alSym("!="),
			[]any{alSym("or"), alSym("out_open"), alSym("err_open"), alSym("in_open")},
			0,
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			0,
			[]any{
				alSym("trunc"),
				alSym("i32"),
				[]any{alSym("if"), []any{alSym("!="), alSym("out_open"), 0}, alSym("out_rd"), -1},
			},
		},
		[]any{
			alSym("store"),
			alSym("i16"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			4,
			[]any{
				alSym("trunc"),
				alSym("i16"),
				[]any{alSym("if"), []any{alSym("!="), alSym("out_open"), 0}, 1, 0},
			},
		},
		[]any{
			alSym("store"),
			alSym("i16"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			6,
			[]any{alSym("trunc"), alSym("i16"), 0},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			8,
			[]any{
				alSym("trunc"),
				alSym("i32"),
				[]any{alSym("if"), []any{alSym("!="), alSym("err_open"), 0}, alSym("err_rd"), -1},
			},
		},
		[]any{
			alSym("store"),
			alSym("i16"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			12,
			[]any{
				alSym("trunc"),
				alSym("i16"),
				[]any{alSym("if"), []any{alSym("!="), alSym("err_open"), 0}, 1, 0},
			},
		},
		[]any{
			alSym("store"),
			alSym("i16"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			14,
			[]any{alSym("trunc"), alSym("i16"), 0},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			16,
			[]any{
				alSym("trunc"),
				alSym("i32"),
				[]any{alSym("if"), []any{alSym("!="), alSym("in_open"), 0}, alSym("in_wr"), -1},
			},
		},
		[]any{
			alSym("store"),
			alSym("i16"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			20,
			[]any{
				alSym("trunc"),
				alSym("i16"),
				[]any{alSym("if"), []any{alSym("!="), alSym("in_open"), 0}, 4, 0},
			},
		},
		[]any{
			alSym("store"),
			alSym("i16"),
			[]any{alSym("i64->ptr"), alSym("pfd")},
			22,
			[]any{alSym("trunc"), alSym("i16"), 0},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("prc"), alSym("i64"), []any{alSym("sys"), alSym("ppoll"), alSym("pfd"), 3, 0, 0, 8}}},
			[]any{alSym("if"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym("continue")}},
			[]any{alSym("if"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("break")}},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("in_open"), 0},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("pfd")}, 22},
							},
							65535,
						},
						0,
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rem_in"), alSym("i64"), []any{alSym("-"), alSym("sin_len"), alSym("sin_off")}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("rem_in"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
							[]any{alSym("set!"), alSym("in_open"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("wrc"),
									alSym("i64"),
									[]any{
										alSym("sys"),
										alSym("write"),
										alSym("in_wr"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("stdin_str")}, 2},
											16,
											alSym("sin_off"),
										},
										alSym("rem_in"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("wrc"), -4}, []any{alSym("!="), alSym("wrc"), -11}},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("wrc"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
										[]any{alSym("set!"), alSym("in_open"), 0},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("sin_off"), []any{alSym("+"), alSym("sin_off"), alSym("wrc")}},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("sin_off"), alSym("sin_len")},
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
												[]any{alSym("set!"), alSym("in_open"), 0},
											},
										},
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("out_open"), 0},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("pfd")}, 6},
							},
							65535,
						},
						0,
					},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("u>"), []any{alSym("+"), alSym("out_used"), 4096}, alSym("out_cap")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nb"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_grow_buf",
										alSym("out_buf"),
										alSym("out_used"),
										alSym("out_cap"),
										alSym("err_cap"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("nb"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("grow_rc"), alSym("nb")},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("set!"), alSym("out_buf"), alSym("nb")},
							[]any{alSym("set!"), alSym("out_cap"), []any{alSym("shl"), alSym("out_cap"), 1}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rrc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("read"),
									alSym("out_rd"),
									[]any{alSym("+"), alSym("out_buf"), alSym("out_used")},
									4096,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rrc"), -4},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("rrc"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("out_rd")},
									[]any{alSym("set!"), alSym("out_open"), 0},
								},
								[]any{alSym("set!"), alSym("out_used"), []any{alSym("+"), alSym("out_used"), alSym("rrc")}},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("err_open"), 0},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("pfd")}, 14},
							},
							65535,
						},
						0,
					},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("u>"), []any{alSym("+"), alSym("err_used"), 4096}, alSym("err_cap")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nb"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_grow_buf",
										alSym("err_buf"),
										alSym("err_used"),
										alSym("err_cap"),
										alSym("out_cap"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("nb"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("grow_rc"), alSym("nb")},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("set!"), alSym("err_buf"), alSym("nb")},
							[]any{alSym("set!"), alSym("err_cap"), []any{alSym("shl"), alSym("err_cap"), 1}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rrc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("read"),
									alSym("err_rd"),
									[]any{alSym("+"), alSym("err_buf"), alSym("err_used")},
									4096,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rrc"), -4},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("rrc"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("err_rd")},
									[]any{alSym("set!"), alSym("err_open"), 0},
								},
								[]any{alSym("set!"), alSym("err_used"), []any{alSym("+"), alSym("err_used"), alSym("rrc")}},
							},
						},
					},
				},
			},
		},
	}
}

// `rt_b_sys_exec` result form: decodes the wait4 status into (status, sig, code), enforces output-size/sandbox caps, publishes the mmapped out/err buffers to the tc GC slots, and tail-cons-returns `(code out_s err_s)`.
// local
func xaAirRtW1sRtBSysExecResultForm() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("status"),
				alSym("i64"),
				[]any{
					alSym("and"),
					[]any{
						alSym("sext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wst")}, 0},
					},
					65535,
				},
			},
			[]any{alSym("sig"), alSym("i64"), []any{alSym("and"), alSym("status"), 127}},
			[]any{
				alSym("code"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sig"), 0},
					[]any{alSym("and"), []any{alSym("shr"), alSym("status"), 8}, 255},
					[]any{alSym("-"), 0, alSym("sig")},
				},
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
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("out_buf"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("out_buf"), alSym("out_cap")},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("err_buf"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("err_buf"), alSym("err_cap")},
				},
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
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("out_used"), alSym("err_used"), 256}},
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
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("out_buf"), 0},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("out_buf"), alSym("out_cap")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("err_buf"), 0},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("err_buf"), alSym("err_cap")},
						},
						[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("err_used"), 0},
					[]any{alSym(">"), alSym("err_buf"), 0},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("munmap"), alSym("err_buf"), alSym("err_cap")},
					[]any{alSym("set!"), alSym("err_buf"), 0},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("out_buf"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
						0,
						alSym("out_buf"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
						0,
						alSym("out_cap"),
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("err_buf"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
						0,
						alSym("err_buf"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
						0,
						alSym("err_cap"),
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("out_s"),
						alSym("val"),
						[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("out_buf"), alSym("out_used")},
					},
				},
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
					alSym("if"),
					[]any{alSym(">"), alSym("out_buf"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("out_buf"), alSym("out_cap")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("err_s"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("err_used"), 0},
								[]any{alSym("data"), "rt_d_empty"},
								[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("err_buf"), alSym("err_used")},
							},
						},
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
						[]any{alSym(">"), alSym("err_buf"), 0},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("err_buf"), alSym("err_cap")},
					},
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
	}
}

// Rebuilds the oversized `rt_b_sys_exec` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
func xaAirRtW1sRtBSysExecForm() any {
	return append(
		[]any{
			alSym("routine"),
			"rt_b_sys_exec",
			[]any{[]any{alSym("argv"), alSym("val")}, []any{alSym("stdin_str"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
		},
		xaAirRtW1sRtBSysExecPiece1(),
		xaAirRtW1sRtBSysExecPiece2(),
	)
}

// Part 1 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 10 routines.
// local
func xaAirRtW1sOsIoRoutinesPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_io_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_io"}},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_chk_cap",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("need"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, alSym("need")},
							alSym("need"),
						},
					},
					[]any{alSym("call-void"), "rt_sb_cap_err"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sb_tick",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_sandbox_tick"},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_str_check_no_nul",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 2},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_str"}, []any{alSym("ret")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
						},
						[]any{alSym("base"), alSym("i64"), []any{alSym("+"), alSym("obj"), 16}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("q"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("i")}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{
											alSym("and"),
											[]any{alSym("-"), alSym("q"), 72340172838076673},
											[]any{alSym("xor"), alSym("q"), -1},
										},
										-9187201950435737472,
									},
									0,
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1s_io_err"}, []any{alSym("ret")}},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("slen")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base")}, alSym("i")},
								},
								0,
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1s_io_err"}, []any{alSym("ret")}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_file_str_storage",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1s_pfree_large_alloc", alSym("sz")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_str_alloc_large",
			[]any{[]any{alSym("nbytes"), alSym("i64")}, []any{alSym("file_snapshot"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("nbytes"), 0},
					[]any{alSym("u>"), alSym("nbytes"), 536870888},
				},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("nbytes"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("nbytes"), 24}, -8},
					},
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("file_snapshot"), 0},
							[]any{alSym("call"), "rt_w1s_file_str_storage", alSym("totb")},
							[]any{alSym("call"), "rt_alloc", alSym("totb")},
						},
					},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 16},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nbytes")},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("pp"),
					[]any{alSym("+"), 16, alSym("nbytes")},
					[]any{alSym("trunc"), alSym("i8"), 0},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_str_from_buf",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("n"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("n"), 67108864},
							[]any{alSym("call"), "rt_w1s_str_alloc_large", alSym("n"), 0},
							[]any{alSym("call"), "rt_str_alloc", alSym("n")},
						},
					},
				},
				[]any{
					alSym("memcpy"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
					},
					[]any{alSym("i64->ptr"), alSym("buf")},
					alSym("n"),
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_str_from_cstr",
			[]any{[]any{alSym("p"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, alSym("n")},
						},
						0,
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
				},
				[]any{alSym("tailcall"), "rt_w1s_str_from_buf", alSym("p"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_write_all_chk",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("off"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("write"),
									alSym("fd"),
									[]any{alSym("+"), alSym("buf"), alSym("off")},
									[]any{alSym("-"), alSym("n"), alSym("off")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), -1}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_out_oflags",
			[]any{[]any{alSym("sb"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, []any{alSym("ret"), 526913}},
			[]any{
				alSym("impl"),
				[]any{alSym("linux-kernel"), []any{alSym("ret"), 524353}},
				[]any{alSym("portable"), []any{alSym("ret"), 524865}},
			},
		},
	}
}

// Part 2 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
func xaAirRtW1sOsIoRoutinesPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_trunc_tail",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("wrc"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("wrc"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("zrc"), alSym("i64"), -4}},
							[]any{
								alSym("while"),
								[]any{alSym("=="), alSym("zrc"), -4},
								[]any{alSym("set!"), alSym("zrc"), []any{alSym("sys"), alSym("ftruncate"), alSym("fd"), 0}},
							},
							[]any{alSym("ret"), alSym("wrc")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rc"), alSym("i64"), -4}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("rc"), -4},
							[]any{
								alSym("set!"),
								alSym("rc"),
								[]any{alSym("sys"), alSym("ftruncate"), alSym("fd"), alSym("n")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("ret"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("src"), 0},
								[]any{
									alSym("!="),
									[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}, 61440},
									32768,
								},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("ret"), -1},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), alSym("wrc")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_mmap_anon",
			[]any{[]any{alSym("nbytes"), alSym("i64")}, []any{alSym("noreserve"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("flags"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("noreserve"), 0}, 16418, 34},
					},
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("nbytes"), 3, alSym("flags"), -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
					[]any{alSym("ret"), -1},
				},
				[]any{alSym("ret"), alSym("m")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_grow_buf",
			[]any{
				[]any{alSym("old_p"), alSym("i64")},
				[]any{alSym("used"), alSym("i64")},
				[]any{alSym("cap"), alSym("i64")},
				[]any{alSym("other_cap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("cap"), 1}}},
				[]any{alSym("if"), []any{alSym("<="), alSym("ncap"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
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
						[]any{alSym("if"), []any{alSym("u>"), alSym("used_sb"), alSym("mlft")}, []any{alSym("ret"), -2}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("mlft"), alSym("used_sb")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>"), alSym("ncap"), alSym("rem")},
									[]any{alSym("u>"), alSym("other_cap"), alSym("rem")},
									[]any{alSym("u>"), []any{alSym("+"), alSym("ncap"), alSym("other_cap")}, alSym("rem")},
								},
								[]any{alSym("ret"), -2},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nbuf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", alSym("ncap"), 0}}},
					[]any{alSym("if"), []any{alSym("<="), alSym("nbuf"), 0}, []any{alSym("ret"), -1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("used"), 0},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("nbuf")},
							[]any{alSym("i64->ptr"), alSym("old_p")},
							alSym("used"),
						},
					},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("old_p"), alSym("cap")},
					[]any{alSym("ret"), alSym("nbuf")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_read_stream",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("sbuf"), alSym("ptr"), []any{alSym("alloca"), 4096}},
					[]any{alSym("off"), alSym("i64"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
					0,
					[]any{alSym("+"), alSym("fd"), 1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sb_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("sbuf")}}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("off"), 4096},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sys"),
										alSym("read"),
										alSym("fd"),
										[]any{alSym("+"), alSym("sb_i"), alSym("off")},
										[]any{alSym("-"), 4096, alSym("off")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
										0,
										0,
									},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
										0,
										0,
									},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("off"), 0},
										[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
										[]any{alSym("ret"), []any{alSym("call"), "rt_w1s_str_from_buf", alSym("sb_i"), alSym("off")}},
									},
								},
							},
							[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", 67112960, 1}}},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("m"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
									0,
									0,
								},
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
							0,
							alSym("m"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
							0,
							67112960,
						},
						[]any{alSym("memcpy"), []any{alSym("i64->ptr"), alSym("m")}, alSym("sbuf"), alSym("off")},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), 67108865, alSym("off")}},
									[]any{
										alSym("chunk"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("rem"), 65536}, 65536, alSym("rem")},
									},
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{
											alSym("sys"),
											alSym("read"),
											alSym("fd"),
											[]any{alSym("+"), alSym("m"), alSym("off")},
											alSym("chunk"),
										},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("rc"), 0},
									[]any{
										alSym("progn"),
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
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
											0,
											0,
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), 67112960},
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
								[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("off"), 67108864},
									[]any{
										alSym("progn"),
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
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
											0,
											0,
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), 67112960},
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_rf_toolarge"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
							0,
							0,
						},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("s"),
									alSym("val"),
									[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("m"), alSym("off")},
								},
							},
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
							[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), 67112960},
							[]any{alSym("ret"), alSym("s")},
						},
					},
				},
			},
		},
	}
}

// Part 3 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
func xaAirRtW1sOsIoRoutinesPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_stat_at",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("cpath"), alSym("i64")},
				[]any{alSym("stx_flags"), alSym("i64")},
				[]any{alSym("fstat_flags"), alSym("i64")},
				[]any{alSym("out"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("android"),
					[]any{
						alSym("tailcall"),
						"rt_w1s_fstatat_out",
						alSym("dirfd"),
						alSym("cpath"),
						alSym("fstat_flags"),
						alSym("out"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 256}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("statx"),
									alSym("dirfd"),
									alSym("cpath"),
									alSym("stx_flags"),
									2047,
									[]any{alSym("ptr->i64"), alSym("buf")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("out"),
									0,
									[]any{
										alSym("and"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("buf"), 28}},
										65535,
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("out"),
									8,
									[]any{alSym("load"), alSym("i64"), alSym("buf"), 40},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("out"),
									16,
									[]any{alSym("load"), alSym("i64"), alSym("buf"), 112},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("out"),
									24,
									[]any{alSym("load"), alSym("i64"), alSym("buf"), 32},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("out"),
									32,
									[]any{
										alSym("or"),
										[]any{
											alSym("shl"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("buf"), 136}},
											32,
										},
										[]any{
											alSym("and"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("buf"), 140}},
											4294967295,
										},
									},
								},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("rc"), -38}, []any{alSym("=="), alSym("rc"), -1}},
							[]any{
								alSym("tailcall"),
								"rt_w1s_fstatat_out",
								alSym("dirfd"),
								alSym("cpath"),
								alSym("fstat_flags"),
								alSym("out"),
							},
						},
						[]any{alSym("ret"), alSym("rc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fstatat_out",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("cpath"), alSym("i64")},
				[]any{alSym("fstat_flags"), alSym("i64")},
				[]any{alSym("out"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 256}},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("newfstatat"),
							alSym("dirfd"),
							alSym("cpath"),
							[]any{alSym("ptr->i64"), alSym("buf")},
							alSym("fstat_flags"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("st_dev"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("buf"), 0}},
						[]any{
							alSym("maj"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), []any{alSym("shr"), alSym("st_dev"), 8}, 4095},
								[]any{alSym("and"), []any{alSym("shr"), alSym("st_dev"), 32}, 4294963200},
							},
						},
						[]any{
							alSym("min"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("st_dev"), 255},
								[]any{alSym("and"), []any{alSym("shr"), alSym("st_dev"), 12}, 4294967040},
							},
						},
						[]any{
							alSym("mode"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("arch-id")}, 0},
								[]any{
									alSym("and"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("buf"), 24}},
									4294967295,
								},
								[]any{
									alSym("and"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("buf"), 16}},
									4294967295,
								},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("out"), 0, alSym("mode")},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("out"),
						8,
						[]any{alSym("load"), alSym("i64"), alSym("buf"), 48},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("out"),
						16,
						[]any{alSym("load"), alSym("i64"), alSym("buf"), 88},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("out"),
						24,
						[]any{alSym("load"), alSym("i64"), alSym("buf"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("out"),
						32,
						[]any{alSym("or"), []any{alSym("shl"), alSym("maj"), 32}, alSym("min")},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_stat_fd",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("out"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ps"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_pal_fstat", alSym("fd"), []any{alSym("ptr->i64"), alSym("ps")}},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							0,
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("ps"), 0}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							8,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 8},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							16,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 16},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							24,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 32},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							32,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 40},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("emp_c"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_empty"}}, 2},
									16,
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1s_stat_at",
							alSym("fd"),
							alSym("emp_c"),
							4096,
							4096,
							alSym("out"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_stat_path",
			[]any{
				[]any{alSym("cpath"), alSym("i64")},
				[]any{alSym("nofollow"), alSym("i64")},
				[]any{alSym("out"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ps"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_pal_stat",
									alSym("cpath"),
									alSym("nofollow"),
									[]any{alSym("ptr->i64"), alSym("ps")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							0,
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("ps"), 0}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							8,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 8},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							16,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 16},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							24,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 32},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("out"),
							32,
							[]any{alSym("load"), alSym("i64"), alSym("ps"), 40},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("stx_fl"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("!="), alSym("nofollow"), 0}, 2304, 2048},
							},
							[]any{
								alSym("fstat_fl"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("!="), alSym("nofollow"), 0}, 256, 0},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1s_stat_at",
							-100,
							alSym("cpath"),
							alSym("stx_fl"),
							alSym("fstat_fl"),
							alSym("out"),
						},
					},
				},
			},
		},
	}
}

// Part 4 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
func xaAirRtW1sOsIoRoutinesPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_read_file",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 2}, 2},
						[]any{alSym("call-void"), "rt_sb_cap_err"},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("oflags"),
							alSym("i64"),
							[]any{alSym("+"), 524288, []any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, 2048, 0}},
						},
						[]any{
							alSym("fd"),
							alSym("i64"),
							[]any{
								alSym("sys"),
								alSym("openat"),
								-100,
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
								alSym("oflags"),
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
							},
							[]any{
								alSym("mode"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("src"), 0},
									0,
									[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
								},
							},
							[]any{
								alSym("fsize"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("src"), 0},
									0,
									[]any{alSym("load"), alSym("i64"), alSym("st"), 8},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("src"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("mode"), 61440}, 16384},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sb"), 2},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("tailcall"), "rt_w1s_read_stream", alSym("fd")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("fsize"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sb"), 2},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
										[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
									},
								},
								[]any{alSym("tailcall"), "rt_w1s_read_stream", alSym("fd")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("fsize"), 268435456},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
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
										[]any{alSym("and"), []any{alSym("+"), alSym("fsize"), 24}, -8},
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
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
										[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
								0,
								[]any{alSym("+"), alSym("fd"), 1},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("out"),
										alSym("val"),
										[]any{alSym("call"), "rt_w1s_str_alloc_large", alSym("fsize"), 1},
									},
									[]any{alSym("off"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("off"), alSym("fsize")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("buf"),
												alSym("i64"),
												[]any{
													alSym("+"),
													[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2},
													16,
													alSym("off"),
												},
											},
											[]any{
												alSym("rc"),
												alSym("i64"),
												[]any{
													alSym("sys"),
													alSym("read"),
													alSym("fd"),
													alSym("buf"),
													[]any{alSym("-"), alSym("fsize"), alSym("off")},
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("rc"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
													0,
													0,
												},
												[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
												[]any{alSym("call-void"), "rt_w1s_io_err"},
												[]any{alSym("ret"), []any{nil}},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
										[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("off"), alSym("fsize")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}}},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oo")}, 8, alSym("off")},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
											alSym("off"),
											[]any{alSym("trunc"), alSym("i8"), 0},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
									0,
									0,
								},
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_write_file",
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
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{
						alSym("oflags"),
						alSym("i64"),
						[]any{alSym("+"), 524865, []any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, 2048, 0}},
					},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("openat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
							alSym("oflags"),
							420,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("fd"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
							},
							[]any{
								alSym("mode"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("src"), 0},
									0,
									[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("src"), 0},
								[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("co"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("val->i64"), alSym("content")}, 2},
						},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("co")}, 8},
						},
						[]any{
							alSym("wrc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1s_write_all_chk",
								alSym("fd"),
								[]any{alSym("+"), alSym("co"), 16},
								alSym("slen"),
							},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wrc"), 0},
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
			alSym("routine"),
			"rt_b_append_file",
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
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{
						alSym("base_flags"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 656449, 558145},
					},
					[]any{
						alSym("oflags"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("base_flags"),
							[]any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, 2048, 0},
						},
					},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("openat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
							alSym("oflags"),
							420,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("fd"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
							},
							[]any{
								alSym("mode"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("src"), 0},
									0,
									[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("src"), 0},
								[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("co"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("val->i64"), alSym("content")}, 2},
						},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("co")}, 8},
						},
						[]any{
							alSym("wrc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1s_write_all_chk",
								alSym("fd"),
								[]any{alSym("+"), alSym("co"), 16},
								alSym("slen"),
							},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wrc"), 0},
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
	}
}

// Part 5 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
func xaAirRtW1sOsIoRoutinesPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_mmap_file",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_sb_mmap"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("openat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
							526336,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("fd"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
						[]any{
							alSym("src"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
						},
						[]any{
							alSym("mode"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("src"), 0},
								0,
								[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
							},
						},
						[]any{
							alSym("fsize"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("src"), 0},
								0,
								[]any{alSym("load"), alSym("i64"), alSym("st"), 8},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("src"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_mmf_notreg"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("fsize"), 536870888},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("fsize"), 0},
						[]any{alSym("tailcall"), "rt_w1s_read_stream", alSym("fd")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
							0,
							[]any{alSym("+"), alSym("fd"), 1},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{alSym("call"), "rt_w1s_str_alloc_large", alSym("fsize"), 1},
								},
								[]any{alSym("off"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("off"), alSym("fsize")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("buf"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2},
												16,
												alSym("off"),
											},
										},
										[]any{
											alSym("rc"),
											alSym("i64"),
											[]any{
												alSym("sys"),
												alSym("read"),
												alSym("fd"),
												alSym("buf"),
												[]any{alSym("-"), alSym("fsize"), alSym("off")},
											},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("rc"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
												0,
												0,
											},
											[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
											[]any{alSym("call-void"), "rt_w1s_io_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
									[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}}},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oo")}, 8, alSym("off")},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
									alSym("off"),
									[]any{alSym("trunc"), alSym("i8"), 0},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
								0,
								0,
							},
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_rl_lookahead",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("bp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("seen_cr"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("read"), alSym("fd"), alSym("bp"), 1},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), 0},
							[]any{alSym("ret"), []any{alSym("if"), []any{alSym("!="), alSym("seen_cr"), 0}, 2, 1}},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), 4}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("b"), 10},
								[]any{alSym("ret"), []any{alSym("if"), []any{alSym("!="), alSym("seen_cr"), 0}, 2, 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("!="), alSym("b"), 13}, []any{alSym("!="), alSym("seen_cr"), 0}},
								[]any{alSym("ret"), 3},
							},
							[]any{alSym("set!"), alSym("seen_cr"), 1},
						},
					},
				},
				[]any{alSym("ret"), 3},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_rl_poison",
			[]any{[]any{alSym("ctx"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("call-void"), "rt_w1s_proc_lock"},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("ctx"), 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_rl_stdin_poison"}},
					0,
					1,
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sp"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "rt_proc_tab"},
									[]any{alSym("shl"), []any{alSym("and"), alSym("ctx"), 63}, 5},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("ctx")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ofd"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("ofd"), 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("sp"),
									24,
									[]any{alSym("or"), alSym("ofd"), 4294967296},
								},
							},
						},
					},
				},
			},
			[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
		},
	}
}

// Part 6 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sOsIoRoutinesPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_fd_read_line",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("ctx"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("ctx"), 0},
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
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_rl_toolarge"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("let*"),
						[]any{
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
								[]any{alSym("u>"), 65536, []any{alSym("-"), alSym("mlft"), alSym("used_sb")}},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_sandbox_mem_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("buf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", 65536, 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("buf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("cap"), alSym("i64"), 65536},
							[]any{alSym("n"), alSym("i64"), 0},
							[]any{alSym("got"), alSym("i64"), 0},
							[]any{alSym("lim"), alSym("i64"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
							0,
							alSym("buf"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
							0,
							alSym("cap"),
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("n"), alSym("cap")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("cap"), 16777216},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("lim"), []any{alSym("call"), "rt_w1s_rl_lookahead", alSym("fd")}},
											[]any{alSym("break")},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("cap"), 1}}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
											[]any{
												alSym("let*"),
												[]any{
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
															[]any{alSym("+"), alSym("cap"), alSym("ncap")},
															[]any{alSym("-"), alSym("mlft"), alSym("used_sb")},
														},
													},
													[]any{
														alSym("progn"),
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
														[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
														[]any{alSym("call-void"), "rt_sandbox_mem_err"},
														[]any{alSym("ret"), []any{nil}},
													},
												},
											},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("nbuf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", alSym("ncap"), 0}}},
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("nbuf"), 0},
												[]any{
													alSym("progn"),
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
													[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
													[]any{alSym("call-void"), "rt_w1s_io_err"},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("nbuf")},
												[]any{alSym("i64->ptr"), alSym("buf")},
												alSym("n"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
												0,
												alSym("nbuf"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
												0,
												alSym("ncap"),
											},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
											[]any{alSym("set!"), alSym("buf"), alSym("nbuf")},
											[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("read"), alSym("fd"), []any{alSym("+"), alSym("buf"), alSym("n")}, 1},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("rc"), 0},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("got"), 0}, []any{alSym("break")}},
								},
								[]any{alSym("set!"), alSym("got"), 1},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("n")},
										},
										10,
									},
									[]any{alSym("break")},
								},
								[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("lim"), 3},
							[]any{
								alSym("progn"),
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
								[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
								[]any{alSym("call-void"), "rt_w1s_rl_poison", alSym("ctx")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_rl_toolarge"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("lim"), 4}, []any{alSym("set!"), alSym("got"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("got"), 0},
							[]any{
								alSym("progn"),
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
								[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("lim"), 2},
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("n"), 0},
									[]any{
										alSym("=="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("buf")},
												[]any{alSym("-"), alSym("n"), 1},
											},
										},
										13,
									},
								},
							},
							[]any{alSym("set!"), alSym("n"), []any{alSym("-"), alSym("n"), 1}},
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
										[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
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
									[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf"), alSym("n")},
								},
							},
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
							[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
							[]any{alSym("ret"), alSym("s")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_read_line",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{alSym("tailcall"), "rt_w1s_fd_read_line", 0, 0},
		},
	}
}

// Part 7 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sOsIoRoutinesPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_unpack_i64pair",
			[]any{
				[]any{alSym("p_in"), alSym("i64")},
				[]any{alSym("dst_end"), alSym("i64")},
				[]any{alSym("pobj"), alSym("i64")},
				[]any{alSym("robj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pobj")}, 8},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("robj")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("plen"), 0},
						[]any{alSym("<"), alSym("rlen"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("rlen"), 1}, 0},
						[]any{alSym("u>"), alSym("plen"), 67108864},
						[]any{alSym("u>"), alSym("rlen"), 67108864},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("p"), alSym("i64"), alSym("p_in")},
						[]any{alSym("pi"), alSym("i64"), 0},
						[]any{alSym("ri"), alSym("i64"), 0},
						[]any{
							alSym("next_rel"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), 0, alSym("rlen")},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("robj")}, 16},
								-1,
							},
						},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("pobj"), 16}}},
						[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("robj"), 16}}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("pi"), alSym("plen")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("v"), alSym("i64"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pi"), alSym("next_rel")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("v"),
										[]any{alSym("loadx"), alSym("i64"), alSym("rp"), []any{alSym("+"), alSym("ri"), 1}, 8, 0},
									},
									[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 2}},
									[]any{
										alSym("set!"),
										alSym("next_rel"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("ri"), alSym("rlen")},
											[]any{alSym("loadx"), alSym("i64"), alSym("rp"), alSym("ri"), 8, 0},
											-1,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("v"),
									[]any{alSym("loadx"), alSym("i64"), alSym("pp"), alSym("pi"), 8, 0},
								},
							},
							[]any{alSym("set!"), alSym("pi"), []any{alSym("+"), alSym("pi"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("v"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("zc"), alSym("i64"), []any{alSym("-"), 0, alSym("v")}}},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("zc"), []any{alSym("-"), alSym("dst_end"), alSym("p")}},
										[]any{alSym("ret"), -1},
									},
									[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("zc")}},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("shr"), alSym("v"), 56}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("u>"), alSym("cnt"), 7},
											[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dst_end"), alSym("p")}},
										},
										[]any{alSym("ret"), -1},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("val_u"),
												alSym("i64"),
												[]any{
													alSym("and"),
													alSym("v"),
													[]any{alSym("-"), []any{alSym("shl"), 1, []any{alSym("shl"), alSym("cnt"), 3}}, 1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), []any{alSym("-"), alSym("dst_end"), alSym("p")}, 8},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, alSym("val_u")},
												[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("cnt")}},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k"), alSym("i64"), 0}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), alSym("cnt")},
													[]any{
														alSym("store"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("p")},
														0,
														[]any{alSym("trunc"), alSym("i8"), alSym("val_u")},
													},
													[]any{alSym("set!"), alSym("val_u"), []any{alSym("shr"), alSym("val_u"), 8}},
													[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("ri"), alSym("rlen")}, []any{alSym("ret"), -1}},
					[]any{alSym("ret"), alSym("p")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_unpack_chunks",
			[]any{
				[]any{alSym("dst_start"), alSym("i64")},
				[]any{alSym("chunks"), alSym("val")},
				[]any{alSym("dst_end"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("i64"), alSym("dst_start")},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("chunks")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("el"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 7},
							},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("el"), 7}, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("sar"), alSym("el"), 3}}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("v"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("zc"), alSym("i64"), []any{alSym("-"), 0, alSym("v")}}},
										[]any{
											alSym("if"),
											[]any{alSym("u>"), alSym("zc"), []any{alSym("-"), alSym("dst_end"), alSym("p")}},
											[]any{alSym("ret"), -1},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("zc")}},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("shr"), alSym("v"), 56}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("u>"), alSym("cnt"), 7},
												[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dst_end"), alSym("p")}},
											},
											[]any{alSym("ret"), -1},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("val_u"),
													alSym("i64"),
													[]any{
														alSym("and"),
														alSym("v"),
														[]any{alSym("-"), []any{alSym("shl"), 1, []any{alSym("shl"), alSym("cnt"), 3}}, 1},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">="), []any{alSym("-"), alSym("dst_end"), alSym("p")}, 8},
												[]any{
													alSym("progn"),
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, alSym("val_u")},
													[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("cnt")}},
												},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("k"), alSym("i64"), 0}},
													[]any{
														alSym("while"),
														[]any{alSym("<"), alSym("k"), alSym("cnt")},
														[]any{
															alSym("store"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("p")},
															0,
															[]any{alSym("trunc"), alSym("i8"), alSym("val_u")},
														},
														[]any{alSym("set!"), alSym("val_u"), []any{alSym("shr"), alSym("val_u"), 8}},
														[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
														[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
													},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("el"), 7}, 2},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("sobj"), alSym("i64"), []any{alSym("-"), alSym("el"), 2}},
										[]any{
											alSym("slen"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sobj")}, 8},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("slen"), []any{alSym("-"), alSym("dst_end"), alSym("p")}},
										[]any{alSym("ret"), -1},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("slen"), 0},
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), alSym("p")},
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sobj"), 16}},
											alSym("slen"),
										},
									},
									[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("slen")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("el"), 7}, 5},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("vobj"), alSym("i64"), []any{alSym("-"), alSym("el"), 5}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("and"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vobj")}, 0},
													248,
												},
												104,
											},
											[]any{alSym("ret"), -1},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vobj")}, 8},
												2,
											},
											[]any{alSym("ret"), -1},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pv"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vobj")}, 16},
												},
												[]any{
													alSym("rv"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vobj")}, 24},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("!="), []any{alSym("and"), alSym("pv"), 7}, 5},
													[]any{alSym("!="), []any{alSym("and"), alSym("rv"), 7}, 5},
												},
												[]any{alSym("ret"), -1},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("pobj"), alSym("i64"), []any{alSym("-"), alSym("pv"), 5}},
													[]any{alSym("robj"), alSym("i64"), []any{alSym("-"), alSym("rv"), 5}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{
															alSym("!="),
															[]any{
																alSym("and"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pobj")}, 0},
																248,
															},
															136,
														},
														[]any{
															alSym("!="),
															[]any{
																alSym("and"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("robj")}, 0},
																248,
															},
															136,
														},
													},
													[]any{alSym("ret"), -1},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("np"),
															alSym("i64"),
															[]any{
																alSym("call"),
																"rt_w1s_unpack_i64pair",
																alSym("p"),
																alSym("dst_end"),
																alSym("pobj"),
																alSym("robj"),
															},
														},
													},
													[]any{alSym("if"), []any{alSym("<"), alSym("np"), 0}, []any{alSym("ret"), -1}},
													[]any{alSym("set!"), alSym("p"), alSym("np")},
												},
											},
										},
									},
									[]any{alSym("ret"), -1},
								},
							},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("cur"), 7}, []any{alSym("ret"), -1}},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Part 8 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sOsIoRoutinesPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_write_elf_raw",
			[]any{[]any{alSym("path"), alSym("val")}, []any{alSym("chunks"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("chunks")}, 7}, 1},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("co"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("chunks")}, 1},
					},
					[]any{
						alSym("hdr_w"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("co")}, 8},
					},
					[]any{
						alSym("tail"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("co")}, 16},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hdr_w"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tsz"), alSym("i64"), []any{alSym("sar"), alSym("hdr_w"), 3}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("tsz"), 0},
							[]any{alSym("u>"), alSym("tsz"), 268435456},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("msz"), alSym("i64"), []any{alSym("+"), alSym("tsz"), 4096}},
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("let*"),
								[]any{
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
										[]any{alSym("u>"), alSym("msz"), []any{alSym("-"), alSym("mlft"), alSym("used_sb")}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_sandbox_mem_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("buf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", alSym("msz"), 0}}},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("buf"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
								0,
								alSym("buf"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
								0,
								alSym("msz"),
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w1s_unpack_chunks",
										alSym("buf"),
										alSym("tail"),
										[]any{alSym("+"), alSym("buf"), alSym("tsz")},
									},
									0,
								},
								[]any{
									alSym("progn"),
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
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("msz")},
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
									[]any{alSym("oflags"), alSym("i64"), []any{alSym("call"), "rt_w1s_out_oflags", alSym("sb")}},
									[]any{
										alSym("fd"),
										alSym("i64"),
										[]any{
											alSym("sys"),
											alSym("openat"),
											-100,
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
											alSym("oflags"),
											493,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("fd"), 0},
									[]any{
										alSym("progn"),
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
										[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("msz")},
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sb"), 2},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
											[]any{
												alSym("src"),
												alSym("i64"),
												[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
											},
											[]any{
												alSym("mode"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("<"), alSym("src"), 0},
													0,
													[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("<"), alSym("src"), 0},
												[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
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
												[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("msz")},
												[]any{alSym("call-void"), "rt_w1s_io_err"},
												[]any{alSym("ret"), []any{nil}},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("wrc"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w1s_write_all_chk", alSym("fd"), alSym("buf"), alSym("tsz")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("oflags"), 512}, 0},
										[]any{
											alSym("set!"),
											alSym("wrc"),
											[]any{
												alSym("call"),
												"rt_w1s_trunc_tail",
												alSym("fd"),
												[]any{alSym("if"), []any{alSym("=="), alSym("wrc"), 0}, alSym("tsz"), 0},
												alSym("wrc"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("wrc"), 0},
										[]any{alSym("sys-void"), alSym("fchmod"), alSym("fd"), 493},
									},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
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
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("msz")},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("wrc"), 0},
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
		[]any{
			alSym("routine"),
			"rt_b_sys_stat",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 2}, 2},
					[]any{alSym("call-void"), "rt_sb_cap_err"},
				},
			},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{
						alSym("cpath"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
					},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_stat_path", alSym("cpath"), 0, alSym("st")},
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
						[]any{alSym("mode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
						[]any{alSym("fsize"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
						[]any{alSym("mtime"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 16}},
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
						[]any{
							alSym("mt_v"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("mtime"), -1152921504606846976},
									[]any{alSym("<="), alSym("mtime"), 1152921504606846975},
								},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("mtime"), 3}},
								[]any{alSym("call"), "rt_i64_to_val", alSym("mtime")},
							},
						},
						[]any{alSym("l3"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("mt_v"), alSym("l2")}},
						[]any{
							alSym("sz_v"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("fsize"), -1152921504606846976},
									[]any{alSym("<="), alSym("fsize"), 1152921504606846975},
								},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("fsize"), 3}},
								[]any{alSym("call"), "rt_i64_to_val", alSym("fsize")},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_b_cons", alSym("sz_v"), alSym("l3")},
				},
			},
		},
	}
}

// Part 9 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
func xaAirRtW1sOsIoRoutinesPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_sys_lstat",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 2}, 2},
					[]any{alSym("call-void"), "rt_sb_cap_err"},
				},
			},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{
						alSym("cpath"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
					},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_stat_path", alSym("cpath"), 1, alSym("st")},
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
						[]any{alSym("mode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
						[]any{alSym("fsize"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
						[]any{alSym("mtime"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 16}},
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
						[]any{
							alSym("mt_v"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("mtime"), -1152921504606846976},
									[]any{alSym("<="), alSym("mtime"), 1152921504606846975},
								},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("mtime"), 3}},
								[]any{alSym("call"), "rt_i64_to_val", alSym("mtime")},
							},
						},
						[]any{alSym("l3"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("mt_v"), alSym("l2")}},
						[]any{
							alSym("sz_v"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("fsize"), -1152921504606846976},
									[]any{alSym("<="), alSym("fsize"), 1152921504606846975},
								},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("fsize"), 3}},
								[]any{alSym("call"), "rt_i64_to_val", alSym("fsize")},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_b_cons", alSym("sz_v"), alSym("l3")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_readlink",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 4096}},
					[]any{alSym("buf_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("buf")}},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("readlinkat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
							alSym("buf_i"),
							4096,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym(">="), alSym("rc"), 4096}},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf_i"), alSym("rc")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_getcwd",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 4096}},
					[]any{alSym("buf_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("buf")}},
					[]any{alSym("rc"), alSym("i64"), []any{alSym("sys"), alSym("getcwd"), alSym("buf_i"), 4096}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("rc"), 2},
						[]any{
							alSym("!="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), 0}},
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
					[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf_i"), []any{alSym("-"), alSym("rc"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_write_stdout",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("ws"), 2}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
						},
						[]any{
							alSym("wrc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1s_write_all_chk",
								1,
								[]any{alSym("+"), alSym("so"), 16},
								alSym("slen"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wrc"), 0},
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
	}
}

// Part 10 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
func xaAirRtW1sOsIoRoutinesPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_sys_fd_read_bytes",
			[]any{[]any{alSym("fdv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_val_to_raw_i64", alSym("fdv")}},
					[]any{alSym("max_n"), alSym("i64"), []any{alSym("call"), "rt_val_to_raw_i64", alSym("nv")}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1s_chk_cap",
					[]any{alSym("if"), []any{alSym("u<="), alSym("fd"), 2}, 1, 3},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{alSym(">"), alSym("fd"), 2147483647},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("max_n"), 0},
						[]any{alSym("u>"), alSym("max_n"), 268435456},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("max_n"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("raw"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("raw")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), 16, 8}, 248},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("raw"), 5}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("max_n"), 4096},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
							[]any{alSym("r"), alSym("i64"), -4},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("r"), -4},
							[]any{
								alSym("set!"),
								alSym("r"),
								[]any{alSym("call"), "rt_pal_read", alSym("fd"), alSym("sbuf"), alSym("max_n")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("r"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("totb"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("r")}, 7}, -8},
								},
								[]any{alSym("raw"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("raw")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("r")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("r"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("raw"), 16}},
										[]any{alSym("i64->ptr"), alSym("sbuf")},
										alSym("r"),
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("raw"), 5}}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sz"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), alSym("max_n"), 4095}, -4096},
						},
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("let*"),
							[]any{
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
									[]any{alSym("u>"), alSym("sz"), []any{alSym("-"), alSym("mlft"), alSym("used_sb")}},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_sandbox_mem_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("buf"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon", alSym("sz")}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
							0,
							alSym("buf"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
							0,
							alSym("sz"),
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("r"), alSym("i64"), -4}},
							[]any{
								alSym("while"),
								[]any{alSym("=="), alSym("r"), -4},
								[]any{
									alSym("set!"),
									alSym("r"),
									[]any{alSym("call"), "rt_pal_read", alSym("fd"), alSym("buf"), alSym("max_n")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("r"), 0},
								[]any{
									alSym("progn"),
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
									[]any{alSym("call"), "rt_pal_munmap", alSym("buf"), alSym("sz")},
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("totb"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("r")}, 7}, -8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{
										alSym("let*"),
										[]any{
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
													[]any{alSym("+"), alSym("sz"), alSym("totb")},
													[]any{alSym("-"), alSym("mlft"), alSym("used_sb")},
												},
											},
											[]any{
												alSym("progn"),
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
												[]any{alSym("call"), "rt_pal_munmap", alSym("buf"), alSym("sz")},
												[]any{alSym("call-void"), "rt_sandbox_mem_err"},
												[]any{alSym("ret"), []any{nil}},
											},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("raw"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("raw")}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("r")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("r"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("raw"), 16}},
												[]any{alSym("i64->ptr"), alSym("buf")},
												alSym("r"),
											},
										},
									},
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
									[]any{alSym("call"), "rt_pal_munmap", alSym("buf"), alSym("sz")},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("raw"), 5}}},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_fd_write_bytes",
			[]any{
				[]any{alSym("fdv"), alSym("val")},
				[]any{alSym("buf"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("lenv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_val_to_raw_i64", alSym("fdv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_val_to_raw_i64", alSym("offv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_val_to_raw_i64", alSym("lenv")}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1s_chk_cap",
					[]any{alSym("if"), []any{alSym("u<="), alSym("fd"), 2}, 1, 5},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{alSym(">"), alSym("fd"), 2147483647},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("buf")}},
						[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
						[]any{alSym("obj"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), 2},
						[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), alSym("w"), 2}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 5},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("o5"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("o5")}, 0},
											248,
										},
										248,
									},
									[]any{alSym("set!"), alSym("obj"), alSym("o5")},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
								},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("blen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("off"), 0},
								[]any{alSym("<"), alSym("n"), 0},
								[]any{alSym(">"), alSym("off"), alSym("blen")},
								[]any{alSym(">"), alSym("n"), []any{alSym("-"), alSym("blen"), alSym("off")}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("sent"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("sent"), alSym("n")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("wrc"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_pal_write",
												alSym("fd"),
												[]any{
													alSym("+"),
													[]any{alSym("+"), alSym("obj"), 16},
													[]any{alSym("+"), alSym("off"), alSym("sent")},
												},
												[]any{alSym("-"), alSym("n"), alSym("sent")},
											},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("wrc"), -4}, []any{alSym("continue")}},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("wrc"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1s_io_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("set!"), alSym("sent"), []any{alSym("+"), alSym("sent"), alSym("wrc")}},
								},
							},
							[]any{alSym("tailcall"), "rt_i64_to_val", alSym("sent")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_mkdir",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("mkdirat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
							493,
						},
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
	}
}

// Part 11 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 7 routines.
// local
func xaAirRtW1sOsIoRoutinesPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_sys_rename",
			[]any{[]any{alSym("src"), alSym("val")}, []any{alSym("dst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("src")},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("dst")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("renameat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 2}, 16},
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 2}, 16},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("true")}, []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_unlink",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("unlinkat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
							0,
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("true")}, []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_readdir",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("tailcall"),
						"rt_pal_dir_list",
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
					},
				},
				[]any{alSym("portable")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oflags"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 540672, 589824},
					},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("openat"),
							-100,
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
							alSym("oflags"),
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("buf_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
						[]any{alSym("acc"), alSym("val"), []any{nil}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
						0,
						[]any{alSym("+"), alSym("fd"), 1},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nread"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("getdents64"), alSym("fd"), alSym("buf_i"), 4096},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("nread"), -4}, []any{alSym("continue")}},
							[]any{alSym("if"), []any{alSym("<="), alSym("nread"), 0}, []any{alSym("break")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("pos"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("pos"), alSym("nread")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("ent"), alSym("i64"), []any{alSym("+"), alSym("buf_i"), alSym("pos")}},
											[]any{
												alSym("b0"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
												},
											},
											[]any{
												alSym("b1"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ent")}, 17},
												},
											},
											[]any{
												alSym("reclen"),
												alSym("i64"),
												[]any{alSym("or"), alSym("b0"), []any{alSym("shl"), alSym("b1"), 8}},
											},
										},
										[]any{alSym("if"), []any{alSym("<="), alSym("reclen"), 0}, []any{alSym("break")}},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("reclen")}},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("name_p"), alSym("i64"), []any{alSym("+"), alSym("ent"), 19}},
												[]any{
													alSym("c0"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 0},
													},
												},
												[]any{alSym("skip"), alSym("i64"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("c0"), 46},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("c1"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 1},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("c1"), 0},
														[]any{alSym("set!"), alSym("skip"), 1},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("=="), alSym("c1"), 46},
																[]any{
																	alSym("=="),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 2},
																	},
																	0,
																},
															},
															[]any{alSym("set!"), alSym("skip"), 1},
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("skip"), 0},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_w1s_str_from_cstr", alSym("name_p")}}},
													[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("s"), alSym("acc")}},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
						0,
						0,
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("ret"), alSym("acc")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_close_gt2",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("fd"), 2},
				[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_exec_fail_p",
			[]any{[]any{alSym("rc"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("rc"), -2},
					[]any{alSym("=="), alSym("rc"), -13},
					[]any{alSym("=="), alSym("rc"), -8},
					[]any{alSym("=="), alSym("rc"), -20},
					[]any{alSym("=="), alSym("rc"), -40},
				},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("rc"), -36},
					[]any{alSym("=="), alSym("rc"), -21},
					[]any{alSym("=="), alSym("rc"), -7},
					[]any{alSym("=="), alSym("rc"), -26},
					[]any{alSym("=="), alSym("rc"), -5},
				},
				[]any{alSym("ret"), 1},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_exec_fail_text",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("cap"), alSym("i64")},
				[]any{alSym("cmd0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("clen"), alSym("i64"), 0},
					[]any{alSym("has_slash"), alSym("i64"), 0},
					[]any{alSym("n"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("clen"), 4096},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cmd0")}, alSym("clen")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("c"), 0}, []any{alSym("break")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("c"), 47},
							[]any{alSym("set!"), alSym("has_slash"), 1},
						},
					},
					[]any{alSym("set!"), alSym("clen"), []any{alSym("+"), alSym("clen"), 1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("pre"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1s_sexec_pre"}}, 2},
						},
						[]any{
							alSym("post"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("has_slash"), 0},
										[]any{alSym("data"), "rt_d_w1s_sexec_post2"},
										[]any{alSym("data"), "rt_d_w1s_sexec_post"},
									},
								},
								2,
							},
						},
						[]any{
							alSym("prel"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pre")}, 8},
						},
						[]any{
							alSym("postl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("post")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym(">"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("prel"), alSym("clen")},
								[]any{alSym("+"), alSym("postl"), 1},
							},
							alSym("cap"),
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("buf")},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pre"), 16}},
						alSym("prel"),
					},
					[]any{alSym("set!"), alSym("n"), alSym("prel")},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("n")}},
						[]any{alSym("i64->ptr"), alSym("cmd0")},
						alSym("clen"),
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), alSym("clen")}},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("n")}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("post"), 16}},
						alSym("postl"),
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), alSym("postl")}},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("n")}},
						0,
						[]any{alSym("trunc"), alSym("i8"), 10},
					},
					[]any{alSym("ret"), []any{alSym("+"), alSym("n"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_exec_try_pfx",
			[]any{
				[]any{alSym("pfx"), alSym("val")},
				[]any{alSym("cmd_cstr"), alSym("i64")},
				[]any{alSym("pbuf"), alSym("i64")},
				[]any{alSym("av_ptr"), alSym("i64")},
				[]any{alSym("envp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pfx")}, 2}},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
					[]any{alSym("clen"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cmd_cstr")}, alSym("clen")},
						},
						0,
					},
					[]any{alSym("set!"), alSym("clen"), []any{alSym("+"), alSym("clen"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("+"), alSym("plen"), alSym("clen"), 1}, 512},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("pbuf")},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("po"), 16}},
					alSym("plen"),
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pbuf"), alSym("plen")}},
					[]any{alSym("i64->ptr"), alSym("cmd_cstr")},
					[]any{alSym("+"), alSym("clen"), 1},
				},
				[]any{alSym("sys-void"), alSym("execve"), alSym("pbuf"), alSym("av_ptr"), alSym("envp")},
			},
		},
	}
}

// Part 12 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: the argv builder shared by sys-exec and
// proc-spawn, then the oversized `rt_b_sys_exec` factored via xa-air-rt-w1s-rt-b-sys-exec-form.
// local
func xaAirRtW1sOsIoRoutinesPart12() any {
	return alCons([]any{
		alSym("routine"),
		"rt_w1s_argv_build",
		[]any{[]any{alSym("argv"), alSym("val")}, []any{alSym("stk"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("cur"), alSym("val"), alSym("argv")},
				[]any{alSym("argc"), alSym("i64"), 0},
				[]any{alSym("tot"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("argc"), 1048576},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_argv_big"}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("elem"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
								8,
							},
						},
					},
					[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("elem")},
					[]any{
						alSym("set!"),
						alSym("tot"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								alSym("tot"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("elem")}, 2}},
									8,
								},
							},
							1,
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tot"), 16777216},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_argv_bytes"}},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{alSym("set!"), alSym("argc"), []any{alSym("+"), alSym("argc"), 1}},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
						16,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("buf"), alSym("i64"), alSym("stk")}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("argc"), 256},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hb"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_str_alloc",
									[]any{alSym("shl"), []any{alSym("+"), alSym("argc"), 1}, 3},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("buf"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hb")}, 2}, 16},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c2"), alSym("val"), alSym("argv")}, []any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("argc")},
						[]any{
							alSym("storex"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("buf")},
							alSym("i"),
							8,
							0,
							[]any{
								alSym("+"),
								[]any{
									alSym("-"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
											8,
										},
									},
									2,
								},
								16,
							},
						},
						[]any{
							alSym("set!"),
							alSym("c2"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
								16,
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("buf")},
					alSym("argc"),
					8,
					0,
					0,
				},
				[]any{alSym("ret"), alSym("buf")},
			},
		},
	}, []any{xaAirRtW1sRtBSysExecForm()})
}

// Assembles the os-io-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
func xaAirRtW1sOsIoRoutines() any {
	return append(
		xaAirRtW1sOsIoRoutinesPart01(),
		xaAirRtW1sOsIoRoutinesPart02(),
		xaAirRtW1sOsIoRoutinesPart03(),
		xaAirRtW1sOsIoRoutinesPart04(),
		xaAirRtW1sOsIoRoutinesPart05(),
		xaAirRtW1sOsIoRoutinesPart06(),
		xaAirRtW1sOsIoRoutinesPart07(),
		xaAirRtW1sOsIoRoutinesPart08(),
		xaAirRtW1sOsIoRoutinesPart09(),
		xaAirRtW1sOsIoRoutinesPart10(),
		xaAirRtW1sOsIoRoutinesPart11(),
		xaAirRtW1sOsIoRoutinesPart12(),
	)
}

// Part 1 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 8 routines.
// local
func xaAirRtW1sUnixRoutinesPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_ux_sb_chk",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1s_chk_cap", 8},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sb_fits",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("ret"), 1},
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
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("used_sb"), alSym("mlft")},
							[]any{alSym("u>"), alSym("need"), []any{alSym("-"), alSym("mlft"), alSym("used_sb")}},
						},
						0,
						1,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ux_lock",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ux_fd_lock"}},
					},
					[]any{
						alSym("lkp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
						[]any{alSym("cas"), alSym("i64"), alSym("lp"), 0, 0, 1},
						[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
					},
					[]any{alSym("spin-hint")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("lkp"),
					0,
					[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, 16},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ux_unlock",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lkp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("lkp"),
					0,
					[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, -17},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ux_fd_lock"}},
					0,
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ux_fd_publish",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("u>="), alSym("fd"), 4096}},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("fd"), 0},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("call-void"), "rt_w1s_ux_lock"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("gp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ux_fd_generation"}},
					},
					[]any{alSym("gen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("gp"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("gen"), 281474976710655},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("set!"), alSym("gen"), []any{alSym("+"), alSym("gen"), 1}},
				[]any{alSym("store"), alSym("i64"), alSym("gp"), 0, alSym("gen")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("handle"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 12}, alSym("fd")},
						},
					},
					[]any{
						alSym("storex"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_unix_fd_tab"}},
						alSym("fd"),
						8,
						0,
						alSym("handle"),
					},
					[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("handle"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ux_fd_get",
			[]any{[]any{alSym("handle_i"), alSym("i64")}, []any{alSym("remove_p"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("handle_i"), 4096}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("and"), alSym("handle_i"), 4095}}},
				[]any{alSym("call-void"), "rt_w1s_ux_lock"},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("tab"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_unix_fd_tab"}},
						},
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i64"), alSym("tab"), alSym("fd"), 8, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cur"), alSym("handle_i")},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1s_ux_unlock"}, []any{alSym("ret"), -1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("remove_p"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("storex"), alSym("i64"), alSym("tab"), alSym("fd"), 8, 0, 0},
							[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
							[]any{alSym("ret"), alSym("fd")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("dupfd"), alSym("i64"), []any{alSym("sys"), alSym("fcntl"), alSym("fd"), 1030, 0}}},
							[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
							[]any{alSym("ret"), alSym("dupfd")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fill_sockaddr",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("path"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("addr")}, 0, 112},
			[]any{
				alSym("store"),
				alSym("i16"),
				[]any{alSym("i64->ptr"), alSym("addr")},
				0,
				[]any{alSym("trunc"), alSym("i16"), 1},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("slen"), 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("addr"), 2}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("po"), 16}},
						alSym("slen"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_now_ns",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("clock_gettime"), 1, []any{alSym("ptr->i64"), alSym("ts")}},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("+"),
						[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("ts"), 0}, 1000000000},
						[]any{alSym("load"), alSym("i64"), alSym("ts"), 8},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ppoll_fd",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events"), alSym("i64")},
				[]any{alSym("tmo_ns"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("pfd"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("pfd"),
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
				},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("pfd"),
					4,
					[]any{alSym("trunc"), alSym("i16"), alSym("events")},
				},
				[]any{alSym("store"), alSym("i16"), alSym("pfd"), 6, []any{alSym("trunc"), alSym("i16"), 0}},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("ts"),
					0,
					[]any{alSym("sdiv"), alSym("tmo_ns"), 1000000000},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("ts"),
					8,
					[]any{alSym("srem"), alSym("tmo_ns"), 1000000000},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("sys"),
						alSym("ppoll"),
						[]any{alSym("ptr->i64"), alSym("pfd")},
						1,
						[]any{alSym("ptr->i64"), alSym("ts")},
						0,
						8,
					},
				},
			},
		},
	}
}

// Part 2 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
// local
func xaAirRtW1sUnixRoutinesPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_unix_listen",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("path")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("slen"), 1}, []any{alSym(">"), alSym("slen"), 107}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 1, 524289, 0}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("sfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("sfd"), 4096},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("sa"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 112}}},
								[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
								[]any{
									alSym("path_cstr"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
								},
							},
							[]any{alSym("call-void"), "rt_w1s_fill_sockaddr", alSym("sa"), alSym("path")},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("bind"), alSym("sfd"), alSym("sa"), 110}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{alSym("call"), "rt_w1s_stat_path", alSym("path_cstr"), 1, alSym("st")},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("mode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
									[]any{alSym("ino"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
									[]any{alSym("dev"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 49152},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), []any{alSym("sys"), alSym("fchmodat"), -100, alSym("path_cstr"), 384, 0}, 0},
										[]any{alSym("<"), []any{alSym("sys"), alSym("listen"), alSym("sfd"), 16}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("call"), "rt_w1s_stat_path", alSym("path_cstr"), 1, alSym("st")},
												0,
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("cur_mode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
													[]any{alSym("cur_ino"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
													[]any{alSym("cur_dev"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), []any{alSym("and"), alSym("cur_mode"), 61440}, 49152},
														[]any{alSym("=="), alSym("cur_ino"), alSym("ino")},
														[]any{alSym("=="), alSym("cur_dev"), alSym("dev")},
													},
													[]any{alSym("sys-void"), alSym("unlinkat"), -100, alSym("path_cstr"), 0},
												},
											},
										},
										[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("pub"), alSym("val"), []any{alSym("call"), "rt_w1s_ux_fd_publish", alSym("sfd")}}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("val->i64"), alSym("pub")}, 7},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pc2"),
													alSym("i64"),
													[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("call"), "rt_w1s_stat_path", alSym("pc2"), 1, alSym("st")}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("cur_mode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
														[]any{alSym("cur_ino"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
														[]any{alSym("cur_dev"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), []any{alSym("and"), alSym("cur_mode"), 61440}, 49152},
															[]any{alSym("=="), alSym("cur_ino"), alSym("ino")},
															[]any{alSym("=="), alSym("cur_dev"), alSym("dev")},
														},
														[]any{alSym("sys-void"), alSym("unlinkat"), -100, alSym("pc2"), 0},
													},
												},
											},
										},
									},
									[]any{alSym("ret"), alSym("pub")},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_unix_connect",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("path")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("slen"), 1}, []any{alSym(">"), alSym("slen"), 107}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 1, 524289, 0}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("sfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("sfd"), 4096},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("sa"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 112}}},
								[]any{alSym("rc"), alSym("i64"), -4},
							},
							[]any{alSym("call-void"), "rt_w1s_fill_sockaddr", alSym("sa"), alSym("path")},
							[]any{
								alSym("while"),
								[]any{alSym("=="), alSym("rc"), -4},
								[]any{
									alSym("set!"),
									alSym("rc"),
									[]any{alSym("sys"), alSym("connect"), alSym("sfd"), alSym("sa"), 110},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("tailcall"), "rt_w1s_ux_fd_publish", alSym("sfd")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_unix_accept",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{alSym("call-void"), "rt_w1s_helper_reap", 100},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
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
							alSym("lfd"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_ux_fd_get", []any{alSym("sar"), alSym("hw"), 3}, 0},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("lfd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cfd"), alSym("i64"), -4}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("cfd"), -4},
							[]any{
								alSym("set!"),
								alSym("cfd"),
								[]any{alSym("sys"), alSym("accept4"), alSym("lfd"), 0, 0, 524288},
							},
						},
						[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
						[]any{alSym("if"), []any{alSym("<"), alSym("cfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{alSym("tailcall"), "rt_w1s_ux_fd_publish", alSym("cfd")},
					},
				},
			},
		},
	}
}

// Part 3 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sUnixRoutinesPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_ux_read_line_impl",
			[]any{
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("max_b"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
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
							[]any{alSym("call"), "rt_w1s_ux_fd_get", []any{alSym("sar"), alSym("hw"), 3}, 0},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{alSym("deadline"), alSym("i64"), -1},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
							0,
							[]any{alSym("+"), alSym("fd"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("tmo_ms"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("now"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
											0,
											0,
										},
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("dl"), alSym("i64")}, []any{alSym("ovf"), alSym("b1")}},
									[]any{alSym("add-ovf"), alSym("now"), []any{alSym("*"), alSym("tmo_ms"), 1000000}},
									[]any{
										alSym("if"),
										alSym("ovf"),
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
												0,
												0,
											},
											[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("set!"), alSym("deadline"), alSym("dl")},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cap"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("tmo_ms"), 0},
										[]any{alSym("+"), alSym("max_b"), 1},
										alSym("max_b"),
									},
								},
								[]any{alSym("buf"), alSym("i64"), 0},
								[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
							},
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
								alSym("let"),
								[]any{
									[]any{alSym("n"), alSym("i64"), 0},
									[]any{alSym("got"), alSym("i64"), 0},
									[]any{alSym("failed"), alSym("i64"), 0},
									[]any{alSym("peek_buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
									[]any{
										alSym("pflags"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">="), alSym("deadline"), 0}, 66, 2},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("=="), 1, 1},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("deadline"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("left"),
													alSym("i64"),
													[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_w1s_now_ns"}},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("left"), 0},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("failed"), 1}, []any{alSym("break")}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("n"), alSym("cap")},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("failed"), 1}, []any{alSym("break")}},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("rem_cap"), alSym("i64"), []any{alSym("-"), alSym("cap"), alSym("n")}},
											[]any{
												alSym("want"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym(">"), alSym("rem_cap"), 4096}, 4096, alSym("rem_cap")},
											},
											[]any{
												alSym("rc"),
												alSym("i64"),
												[]any{
													alSym("sys"),
													alSym("recvfrom"),
													alSym("fd"),
													alSym("peek_buf"),
													alSym("want"),
													alSym("pflags"),
													0,
													0,
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym(">="), alSym("deadline"), 0},
												[]any{alSym("=="), alSym("rc"), -11},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("left"),
														alSym("i64"),
														[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_w1s_now_ns"}},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("<="), alSym("left"), 0},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("failed"), 1}, []any{alSym("break")}},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("prc"),
															alSym("i64"),
															[]any{alSym("call"), "rt_w1s_ppoll_fd", alSym("fd"), 1, alSym("left")},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("or"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym(">"), alSym("prc"), 0}},
														[]any{alSym("continue")},
													},
													[]any{alSym("set!"), alSym("failed"), 1},
													[]any{alSym("break")},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("rc"), 0},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("failed"), 1}, []any{alSym("break")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("rc"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("deadline"), 0},
													[]any{alSym("set!"), alSym("failed"), 1},
												},
												[]any{alSym("break")},
											},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("j"), alSym("i64"), 0}, []any{alSym("found_nl"), alSym("i64"), 0}},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("rc")},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("peek_buf")}, alSym("j")},
														},
														10,
													},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("found_nl"), 1}, []any{alSym("break")}},
												},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("consume"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("found_nl"), 0},
															[]any{alSym("+"), alSym("j"), 1},
															alSym("rc"),
														},
													},
													[]any{
														alSym("cflags"),
														alSym("i64"),
														[]any{alSym("if"), []any{alSym(">="), alSym("deadline"), 0}, 64, 0},
													},
													[]any{alSym("off"), alSym("i64"), 0},
													[]any{alSym("c_err"), alSym("i64"), 0},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), alSym("buf"), 0},
														[]any{alSym(">"), []any{alSym("+"), alSym("n"), alSym("consume")}, 4096},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("call"), "rt_w1s_sb_fits", alSym("cap")}, 0},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
																	0,
																	0,
																},
																[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
																[]any{alSym("call-void"), "rt_sandbox_mem_err"},
																[]any{alSym("ret"), []any{nil}},
															},
														},
														[]any{
															alSym("let"),
															[]any{[]any{alSym("mb"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", alSym("cap"), 0}}},
															[]any{
																alSym("if"),
																[]any{alSym("<="), alSym("mb"), 0},
																[]any{alSym("progn"), []any{alSym("set!"), alSym("failed"), 1}, []any{alSym("break")}},
															},
															[]any{alSym("set!"), alSym("buf"), alSym("mb")},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
																0,
																alSym("buf"),
															},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
																0,
																alSym("cap"),
															},
															[]any{
																alSym("let"),
																[]any{[]any{alSym("ci"), alSym("i64"), 0}},
																[]any{
																	alSym("while"),
																	[]any{alSym("<"), alSym("ci"), alSym("n")},
																	[]any{
																		alSym("store"),
																		alSym("i8"),
																		[]any{alSym("i64->ptr"), alSym("buf")},
																		alSym("ci"),
																		[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sbuf")}, alSym("ci")},
																	},
																	[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
																},
															},
														},
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("dst"),
															alSym("i64"),
															[]any{alSym("if"), []any{alSym("!="), alSym("buf"), 0}, alSym("buf"), alSym("sbuf")},
														},
													},
													[]any{
														alSym("while"),
														[]any{alSym("<"), alSym("off"), alSym("consume")},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("crc"),
																	alSym("i64"),
																	[]any{
																		alSym("sys"),
																		alSym("recvfrom"),
																		alSym("fd"),
																		[]any{alSym("+"), []any{alSym("+"), alSym("dst"), alSym("n")}, alSym("off")},
																		[]any{alSym("-"), alSym("consume"), alSym("off")},
																		alSym("cflags"),
																		0,
																		0,
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("crc"), -4},
																[]any{
																	alSym("progn"),
																	[]any{
																		alSym("if"),
																		[]any{
																			alSym("and"),
																			[]any{alSym(">="), alSym("deadline"), 0},
																			[]any{
																				alSym("<="),
																				[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_w1s_now_ns"}},
																				0,
																			},
																		},
																		[]any{alSym("progn"), []any{alSym("set!"), alSym("c_err"), 1}, []any{alSym("break")}},
																	},
																	[]any{alSym("continue")},
																},
															},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym(">="), alSym("deadline"), 0},
																	[]any{alSym("=="), alSym("crc"), -11},
																},
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{
																			alSym("left"),
																			alSym("i64"),
																			[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_w1s_now_ns"}},
																		},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("<="), alSym("left"), 0},
																		[]any{alSym("progn"), []any{alSym("set!"), alSym("c_err"), 1}, []any{alSym("break")}},
																	},
																	[]any{
																		alSym("let"),
																		[]any{
																			[]any{
																				alSym("prc"),
																				alSym("i64"),
																				[]any{alSym("call"), "rt_w1s_ppoll_fd", alSym("fd"), 1, alSym("left")},
																			},
																		},
																		[]any{
																			alSym("if"),
																			[]any{alSym("or"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym(">"), alSym("prc"), 0}},
																			[]any{alSym("continue")},
																		},
																		[]any{alSym("set!"), alSym("c_err"), 1},
																		[]any{alSym("break")},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("<="), alSym("crc"), 0},
																[]any{alSym("progn"), []any{alSym("set!"), alSym("c_err"), 1}, []any{alSym("break")}},
															},
															[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("crc")}},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("c_err"), 0},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("failed"), 1}, []any{alSym("break")}},
												},
												[]any{alSym("set!"), alSym("got"), 1},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("found_nl"), 0},
													[]any{
														alSym("progn"),
														[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), alSym("j")}},
														[]any{alSym("break")},
													},
												},
												[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), alSym("consume")}},
											},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
									0,
									0,
								},
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("!="), alSym("failed"), 0}, []any{alSym("=="), alSym("got"), 0}},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("buf"), 0},
											[]any{
												alSym("progn"),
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
												[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
											},
										},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("src"),
											alSym("i64"),
											[]any{alSym("if"), []any{alSym("!="), alSym("buf"), 0}, alSym("buf"), alSym("sbuf")},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">"), alSym("n"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("src")},
														[]any{alSym("-"), alSym("n"), 1},
													},
												},
												13,
											},
										},
										[]any{alSym("set!"), alSym("n"), []any{alSym("-"), alSym("n"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("buf"), 0},
											[]any{alSym(">"), alSym("n"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("call"),
													"rt_w1s_sb_fits",
													[]any{alSym("+"), alSym("cap"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 24}, -8}},
												},
												0,
											},
										},
										[]any{
											alSym("progn"),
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
											[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
											[]any{alSym("call-void"), "rt_sandbox_mem_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("s"),
												alSym("val"),
												[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("src"), alSym("n")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("buf"), 0},
											[]any{
												alSym("progn"),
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
												[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
											},
										},
										[]any{alSym("ret"), alSym("s")},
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

// Part 4 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 7 routines.
// local
func xaAirRtW1sUnixRoutinesPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_unix_read_line",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w1s_ux_read_line_impl", alSym("h"), 16777216, -1},
		},
		[]any{
			alSym("routine"),
			"rt_b_unix_read_line_bounded",
			[]any{
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("max_bytes"), alSym("val")},
				[]any{alSym("timeout_ms"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("max_bytes")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("mb"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
						[]any{alSym("tm"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("mb"), 1},
							[]any{alSym(">"), alSym("mb"), 16777216},
							[]any{alSym("<"), alSym("tm"), 1},
							[]any{alSym(">"), alSym("tm"), 60000},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{alSym("tailcall"), "rt_w1s_ux_read_line_impl", alSym("h"), alSym("mb"), alSym("tm")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_unix_write",
			[]any{[]any{alSym("h"), alSym("val")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}},
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fd"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_ux_fd_get", []any{alSym("sar"), alSym("hw"), 3}, 0},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("sw"), 2}},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
							},
							[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("so"), 16}},
							[]any{alSym("rem"), alSym("i64"), alSym("slen")},
							[]any{alSym("ok"), alSym("i64"), 1},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("rem"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("sendto"), alSym("fd"), alSym("p"), alSym("rem"), 16384, 0, 0},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("rc"), 0},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
								},
								[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("rc")}},
								[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("rc")}},
							},
						},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{
							alSym("ret"),
							[]any{alSym("if"), []any{alSym("!="), alSym("ok"), 0}, []any{alSym("true")}, []any{nil}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_unix_write_bounded",
			[]any{
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("timeout_ms"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}},
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tm"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("tm"), 1}, []any{alSym(">"), alSym("tm"), 60000}},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fd"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_ux_fd_get", []any{alSym("sar"), alSym("hw"), 3}, 0},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("now"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("deadline"), alSym("i64"), 0}},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("dl"), alSym("i64")}, []any{alSym("ovf"), alSym("b1")}},
									[]any{alSym("add-ovf"), alSym("now"), []any{alSym("*"), alSym("tm"), 1000000}},
									[]any{
										alSym("if"),
										alSym("ovf"),
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("set!"), alSym("deadline"), alSym("dl")},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("sw"), 2}},
										[]any{
											alSym("rem"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
										},
										[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("so"), 16}},
										[]any{alSym("ok"), alSym("i64"), 1},
									},
									[]any{
										alSym("while"),
										[]any{alSym(">"), alSym("rem"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("left"),
													alSym("i64"),
													[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_w1s_now_ns"}},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("left"), 0},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("rc"),
													alSym("i64"),
													[]any{alSym("sys"), alSym("sendto"), alSym("fd"), alSym("p"), alSym("rem"), 16448, 0, 0},
												},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("rc"), -11},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("left"),
															alSym("i64"),
															[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_w1s_now_ns"}},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("<="), alSym("left"), 0},
														[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("prc"),
																alSym("i64"),
																[]any{alSym("call"), "rt_w1s_ppoll_fd", alSym("fd"), 4, alSym("left")},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("or"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym(">"), alSym("prc"), 0}},
															[]any{alSym("continue")},
														},
														[]any{alSym("set!"), alSym("ok"), 0},
														[]any{alSym("break")},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("rc"), 0},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
											},
											[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("rc")}},
											[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("rc")}},
										},
									},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{
										alSym("ret"),
										[]any{alSym("if"), []any{alSym("!="), alSym("ok"), 0}, []any{alSym("true")}, []any{nil}},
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
			"rt_b_unix_close",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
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
							[]any{alSym("call"), "rt_w1s_ux_fd_get", []any{alSym("sar"), alSym("hw"), 3}, 1},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_shm_sb_chk",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_sb_cap_err"},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_shm_unmap",
			[]any{
				[]any{alSym("base"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
				[]any{alSym("fd1"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym(">"), alSym("base"), 0}, []any{alSym(">"), alSym("sz"), 0}},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("base"), alSym("sz")},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("fd1"), 0},
				[]any{alSym("sys-void"), alSym("close"), []any{alSym("-"), alSym("fd1"), 1}},
			},
		},
	}
}

// Part 5 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sUnixRoutinesPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_shm_peer_dead",
			[]any{[]any{alSym("fd1"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("fd1"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("flock"), []any{alSym("-"), alSym("fd1"), 1}, 5},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("flock"), []any{alSym("-"), alSym("fd1"), 1}, 8},
								[]any{alSym("ret"), 1},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_shm_release",
			[]any{[]any{alSym("idx"), alSym("i64")}, []any{alSym("poison"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_w1s_ux_lock"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("sym-addr"), "rt_shm_tab"}, []any{alSym("shl"), alSym("idx"), 6}},
						},
					},
					[]any{alSym("st"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("st"), 1}, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("base"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
							[]any{alSym("sz"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
							[]any{alSym("fd1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 48}},
						},
						[]any{alSym("memset"), alSym("sp"), 0, 64},
						[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
						[]any{alSym("call-void"), "rt_w1s_shm_unmap", alSym("base"), alSym("sz"), alSym("fd1")},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("sp"),
							24,
							[]any{alSym("if"), []any{alSym("!="), alSym("poison"), 0}, 4, 0},
						},
						[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
					},
				},
			},
		},
	}
}

// Part 6 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sUnixRoutinesPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_shm_ring_attach",
			[]any{[]any{alSym("path"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_shm_sb_chk"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("path")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 2}},
								8,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("slen"), 1}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
					[]any{
						alSym("impl"),
						[]any{alSym("apple"), []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("oflags"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 655362, 557058},
									},
									[]any{
										alSym("p_cstr"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
									},
									[]any{alSym("fd"), alSym("i64"), -4},
								},
								[]any{
									alSym("while"),
									[]any{alSym("=="), alSym("fd"), -4},
									[]any{
										alSym("set!"),
										alSym("fd"),
										[]any{alSym("sys"), alSym("openat"), -100, alSym("p_cstr"), alSym("oflags"), 0},
									},
								},
								[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("stb"), alSym("ptr"), []any{alSym("alloca"), 48}},
										[]any{
											alSym("src"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("stb")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("src"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("mode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("stb"), 0}},
											[]any{alSym("fsize"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("stb"), 8}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
												[]any{alSym("<"), alSym("fsize"), 65536},
												[]any{alSym(">"), alSym("fsize"), 268435456},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
												[]any{alSym("ret"), []any{nil}},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("base"),
													alSym("i64"),
													[]any{alSym("sys"), alSym("mmap"), 0, alSym("fsize"), 3, 1, alSym("fd"), 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<="), alSym("base"), 0},
													[]any{alSym("u>"), alSym("base"), -4096},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("base")}},
													[]any{
														alSym("m_lo"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}},
													},
													[]any{
														alSym("m_hi"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 4}},
													},
													[]any{
														alSym("ver"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 8}},
													},
													[]any{
														alSym("hflags"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 12}},
													},
													[]any{
														alSym("req_off"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 16}},
													},
													[]any{
														alSym("req_cap"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 20}},
													},
													[]any{
														alSym("resp_off"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 24}},
													},
													[]any{
														alSym("resp_cap"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 28}},
													},
													[]any{
														alSym("rq_seq"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 32}},
													},
													[]any{
														alSym("rs_seq"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
													},
													[]any{alSym("req_end"), alSym("i64"), []any{alSym("+"), alSym("req_off"), alSym("req_cap")}},
													[]any{alSym("resp_end"), alSym("i64"), []any{alSym("+"), alSym("resp_off"), alSym("resp_cap")}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("!="), alSym("m_lo"), 1313620312},
														[]any{alSym("!="), alSym("m_hi"), 827148371},
														[]any{alSym("!="), alSym("ver"), 2},
														[]any{alSym("!="), []any{alSym("and"), alSym("hflags"), 1}, 0},
														[]any{alSym("!="), alSym("rs_seq"), alSym("rq_seq")},
														[]any{alSym("u>"), alSym("rq_seq"), 2147483647},
														[]any{alSym("<"), alSym("req_off"), 64},
														[]any{alSym("!="), []any{alSym("and"), alSym("req_off"), 63}, 0},
														[]any{alSym("<"), alSym("req_cap"), 4096},
														[]any{alSym(">"), alSym("req_end"), alSym("fsize")},
														[]any{alSym("<"), alSym("resp_off"), 64},
														[]any{alSym("!="), []any{alSym("and"), alSym("resp_off"), 63}, 0},
														[]any{alSym("<"), alSym("resp_cap"), 4096},
														[]any{alSym(">"), alSym("resp_end"), alSym("fsize")},
														[]any{
															alSym("and"),
															[]any{alSym(">"), alSym("req_end"), alSym("resp_off")},
															[]any{alSym(">"), alSym("resp_end"), alSym("req_off")},
														},
													},
													[]any{
														alSym("progn"),
														[]any{alSym("sys-void"), alSym("munmap"), alSym("base"), alSym("fsize")},
														[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
														[]any{alSym("ret"), []any{nil}},
													},
												},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("fd1"), alSym("i64"), 0}},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("and"), alSym("hflags"), 2}, 0},
														[]any{alSym("set!"), alSym("fd1"), []any{alSym("+"), alSym("fd"), 1}},
														[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("call"), "rt_w1s_shm_peer_dead", alSym("fd1")}, 0},
														[]any{
															alSym("progn"),
															[]any{alSym("call-void"), "rt_w1s_shm_unmap", alSym("base"), alSym("fsize"), alSym("fd1")},
															[]any{alSym("ret"), []any{nil}},
														},
													},
													[]any{alSym("call-void"), "rt_w1s_ux_lock"},
													[]any{
														alSym("let"),
														[]any{
															[]any{alSym("tab"), alSym("i64"), []any{alSym("sym-addr"), "rt_shm_tab"}},
															[]any{alSym("idx"), alSym("i64"), -1},
															[]any{alSym("i"), alSym("i64"), 0},
														},
														[]any{
															alSym("while"),
															[]any{alSym("<"), alSym("i"), 32},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("ep"),
																		alSym("ptr"),
																		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 6}}},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("and"),
																		[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}, 0},
																		[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ep"), 24}, 0},
																	},
																	[]any{alSym("progn"), []any{alSym("set!"), alSym("idx"), alSym("i")}, []any{alSym("break")}},
																},
															},
															[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("<"), alSym("idx"), 0},
															[]any{
																alSym("progn"),
																[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
																[]any{alSym("call-void"), "rt_w1s_shm_unmap", alSym("base"), alSym("fsize"), alSym("fd1")},
																[]any{alSym("ret"), []any{nil}},
															},
														},
														[]any{
															alSym("let*"),
															[]any{
																[]any{
																	alSym("gp"),
																	alSym("ptr"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_shm_generation"}},
																},
																[]any{alSym("gen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("gp"), 0}},
															},
															[]any{
																alSym("if"),
																[]any{alSym("u>="), alSym("gen"), 18014398509481983},
																[]any{
																	alSym("progn"),
																	[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
																	[]any{alSym("call-void"), "rt_w1s_shm_unmap", alSym("base"), alSym("fsize"), alSym("fd1")},
																	[]any{alSym("ret"), []any{nil}},
																},
															},
															[]any{alSym("set!"), alSym("gen"), []any{alSym("+"), alSym("gen"), 1}},
															[]any{alSym("store"), alSym("i64"), alSym("gp"), 0, alSym("gen")},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("handle"),
																		alSym("i64"),
																		[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 5}, alSym("idx")},
																	},
																	[]any{
																		alSym("sp"),
																		alSym("ptr"),
																		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("idx"), 6}}},
																	},
																},
																[]any{alSym("store"), alSym("i64"), alSym("sp"), 0, alSym("handle")},
																[]any{alSym("store"), alSym("i64"), alSym("sp"), 8, alSym("base")},
																[]any{alSym("store"), alSym("i64"), alSym("sp"), 16, alSym("fsize")},
																[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, 0},
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	alSym("sp"),
																	32,
																	[]any{alSym("or"), alSym("req_off"), []any{alSym("shl"), alSym("req_cap"), 32}},
																},
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	alSym("sp"),
																	40,
																	[]any{alSym("or"), alSym("resp_off"), []any{alSym("shl"), alSym("resp_cap"), 32}},
																},
																[]any{alSym("store"), alSym("i64"), alSym("sp"), 48, alSym("fd1")},
																[]any{alSym("store"), alSym("i64"), alSym("sp"), 56, 0},
																[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
																[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("handle"), 3}}},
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
				},
			},
		},
	}
}

// Part 7 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 4 routines.
// local
func xaAirRtW1sUnixRoutinesPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_shm_classify",
			[]any{
				[]any{alSym("bp"), alSym("ptr")},
				[]any{alSym("want"), alSym("i64")},
				[]any{alSym("rs"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("rs"), 2147483647}, alSym("want")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("rs"), 2147483648}, 0},
				[]any{alSym("ret"), 2},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 12}},
						1,
					},
					0,
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
							2147483647,
						},
						alSym("want"),
					},
					[]any{alSym("ret"), 1},
					[]any{alSym("ret"), 2},
				},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_shm_deadline",
			[]any{[]any{alSym("tmo"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("tmo"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("dl"), alSym("i64")}, []any{alSym("ovf"), alSym("b1")}},
					[]any{alSym("add-ovf"), alSym("now"), []any{alSym("*"), alSym("tmo"), 1000000}},
					[]any{alSym("ret"), []any{alSym("if"), alSym("ovf"), 9223372036854775807, alSym("dl")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_shm_call_begin",
			[]any{
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("req"), alSym("val")},
				[]any{alSym("timeout_ms"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("call-void"), "rt_w1s_shm_sb_chk"},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}},
					[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("req")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), -1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 2},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_str"}, []any{alSym("ret"), -1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
						[]any{alSym("tmo"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
						[]any{alSym("ro"), alSym("i64"), []any{alSym("-"), alSym("rw"), 2}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("hi"), 32},
							[]any{alSym("<"), alSym("tmo"), 0},
							[]any{alSym(">"), alSym("tmo"), 3600000},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("hi"), 31}},
							[]any{
								alSym("rlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ro")}, 8},
							},
							[]any{alSym("base"), alSym("i64"), 0},
							[]any{alSym("reqw"), alSym("i64"), 0},
						},
						[]any{alSym("call-void"), "rt_w1s_ux_lock"},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sp"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("sym-addr"), "rt_shm_tab"}, []any{alSym("shl"), alSym("idx"), 6}},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("hi")},
									[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}, 0},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1s_ux_unlock"}, []any{alSym("ret"), -1}},
							},
							[]any{alSym("set!"), alSym("reqw"), []any{alSym("load"), alSym("i64"), alSym("sp"), 32}},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("rlen"), []any{alSym("shr"), alSym("reqw"), 32}},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1s_ux_unlock"}, []any{alSym("ret"), -1}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, 2},
							[]any{alSym("set!"), alSym("base"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
							[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("base")}},
									[]any{
										alSym("cur_req"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 32}},
									},
									[]any{
										alSym("rs"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{
												alSym("and"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 12}},
												1,
											},
											0,
										},
										[]any{alSym("u>"), alSym("cur_req"), 2147483647},
										[]any{alSym("!="), alSym("rs"), alSym("cur_req")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1s_shm_release", alSym("idx"), 1},
										[]any{alSym("ret"), -1},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("rlen"), 0},
									[]any{
										alSym("memcpy"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("base"), []any{alSym("and"), alSym("reqw"), 4294967295}},
										},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ro"), 16}},
										alSym("rlen"),
									},
								},
								[]any{
									alSym("store-rel"),
									alSym("i32"),
									alSym("bp"),
									36,
									[]any{alSym("trunc"), alSym("i32"), alSym("rlen")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("new_req"),
											alSym("i64"),
											[]any{alSym("and"), []any{alSym("+"), alSym("cur_req"), 1}, 2147483647},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("sp"), 56, alSym("new_req")},
									[]any{
										alSym("store-rel"),
										alSym("i32"),
										alSym("bp"),
										32,
										[]any{alSym("trunc"), alSym("i32"), alSym("new_req")},
									},
									[]any{alSym("fence")},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 40}},
											0,
										},
										[]any{alSym("sys-void"), alSym("futex"), []any{alSym("+"), alSym("base"), 32}, 1, 1, 0, 0, 0},
									},
									[]any{alSym("ret"), alSym("idx")},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_shm_call_wait",
			[]any{
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("spin_iters"), alSym("i64")},
				[]any{alSym("deadline_ns"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("sym-addr"), "rt_shm_tab"}, []any{alSym("shl"), alSym("idx"), 6}},
						},
					},
					[]any{alSym("base"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
					[]any{alSym("fd1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 48}},
					[]any{alSym("want"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 56}},
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("base")}},
					[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{
						alSym("fast_lim"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("deadline_ns"), 0},
								[]any{alSym(">"), alSym("spin_iters"), 1024},
							},
							1024,
							alSym("spin_iters"),
						},
					},
					[]any{alSym("spin"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("spin"), alSym("fast_lim")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("s0"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1s_shm_classify",
									alSym("bp"),
									alSym("want"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("s0"), 0}, []any{alSym("ret"), alSym("s0")}},
					},
					[]any{alSym("spin-hint")},
					[]any{alSym("set!"), alSym("spin"), []any{alSym("+"), alSym("spin"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("s1"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1s_shm_classify",
								alSym("bp"),
								alSym("want"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("s1"), 0},
							[]any{alSym("<"), alSym("deadline_ns"), 0},
						},
						[]any{alSym("ret"), alSym("s1")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("spin_iters"), 4000},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("t0"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("t0"), 0},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("t0"), alSym("deadline_ns")},
								[]any{
									alSym("ret"),
									[]any{
										alSym("call"),
										"rt_w1s_shm_classify",
										alSym("bp"),
										alSym("want"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
									},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("spin_dl"), alSym("i64")}, []any{alSym("ovf"), alSym("b1")}},
									[]any{alSym("add-ovf"), alSym("t0"), 4000000},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("cap_dl"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("or"), alSym("ovf"), []any{alSym(">="), alSym("spin_dl"), alSym("deadline_ns")}},
													alSym("deadline_ns"),
													alSym("spin_dl"),
												},
											},
											[]any{alSym("keep"), alSym("i64"), 1},
										},
										[]any{
											alSym("while"),
											[]any{alSym("=="), alSym("keep"), 1},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k"), alSym("i64"), 0}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), 1024},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("sk"),
																alSym("i64"),
																[]any{
																	alSym("call"),
																	"rt_w1s_shm_classify",
																	alSym("bp"),
																	alSym("want"),
																	[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
																},
															},
														},
														[]any{alSym("if"), []any{alSym("!="), alSym("sk"), 0}, []any{alSym("ret"), alSym("sk")}},
													},
													[]any{alSym("spin-hint")},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("tn"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}}},
												[]any{
													alSym("if"),
													[]any{alSym("<"), alSym("tn"), 0},
													[]any{alSym("set!"), alSym("keep"), 0},
													[]any{
														alSym("if"),
														[]any{alSym(">="), alSym("tn"), alSym("deadline_ns")},
														[]any{
															alSym("ret"),
															[]any{
																alSym("call"),
																"rt_w1s_shm_classify",
																alSym("bp"),
																alSym("want"),
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym(">="), alSym("tn"), alSym("cap_dl")},
															[]any{alSym("set!"), alSym("keep"), 0},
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
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{alSym("store-rel"), alSym("i32"), alSym("bp"), 52, []any{alSym("trunc"), alSym("i32"), 1}},
					[]any{alSym("fence")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("rs"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
							},
							[]any{
								alSym("s2"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_shm_classify", alSym("bp"), alSym("want"), alSym("rs")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("s2"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("store-rel"), alSym("i32"), alSym("bp"), 52, []any{alSym("trunc"), alSym("i32"), 0}},
								[]any{alSym("ret"), alSym("s2")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("now"), 0},
									[]any{alSym(">="), alSym("now"), alSym("deadline_ns")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("store-rel"), alSym("i32"), alSym("bp"), 52, []any{alSym("trunc"), alSym("i32"), 0}},
									[]any{
										alSym("ret"),
										[]any{
											alSym("call"),
											"rt_w1s_shm_classify",
											alSym("bp"),
											alSym("want"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("slice"), alSym("i64"), []any{alSym("-"), alSym("deadline_ns"), alSym("now")}}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("slice"), 100000000},
									[]any{alSym("set!"), alSym("slice"), 100000000},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ts"),
									0,
									[]any{alSym("sdiv"), alSym("slice"), 1000000000},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ts"),
									8,
									[]any{alSym("srem"), alSym("slice"), 1000000000},
								},
								[]any{
									alSym("sys-void"),
									alSym("futex"),
									[]any{alSym("+"), alSym("base"), 44},
									0,
									alSym("rs"),
									[]any{alSym("ptr->i64"), alSym("ts")},
									0,
									0,
								},
								[]any{alSym("store-rel"), alSym("i32"), alSym("bp"), 52, []any{alSym("trunc"), alSym("i32"), 0}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("s3"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_w1s_shm_classify",
												alSym("bp"),
												alSym("want"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
											},
										},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("s3"), 0}, []any{alSym("ret"), alSym("s3")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("call"), "rt_w1s_shm_peer_dead", alSym("fd1")}, 0},
									[]any{alSym("ret"), 3},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Part 8 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
// local
func xaAirRtW1sUnixRoutinesPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_shm_call_finish",
			[]any{
				[]any{alSym("hi"), alSym("i64")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("st"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("st"), 1},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_shm_release", alSym("idx"), 1},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ent"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("sym-addr"), "rt_shm_tab"}, []any{alSym("shl"), alSym("idx"), 6}},
					},
					[]any{
						alSym("base"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 8},
					},
					[]any{
						alSym("want"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 56},
					},
					[]any{
						alSym("respw"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 40},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("base")}, 48},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("rlen"), []any{alSym("shr"), alSym("respw"), 32}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_shm_release", alSym("idx"), 1},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_shm_release", alSym("idx"), 0},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("rlen"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("rlen"), 67108864},
								[]any{alSym("call"), "rt_w1s_str_alloc_large", alSym("rlen"), 0},
								[]any{alSym("call"), "rt_str_alloc", alSym("rlen")},
							},
						},
						[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ent")}},
						[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("base")}},
					},
					[]any{alSym("call-void"), "rt_w1s_ux_lock"},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, alSym("hi")},
							[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}, 0},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 32}},
								alSym("want"),
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("bp"), 44}},
									2147483647,
								},
								alSym("want"),
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, 2},
					[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
					[]any{
						alSym("memcpy"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
						},
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("base"), []any{alSym("and"), alSym("respw"), 4294967295}},
						},
						alSym("rlen"),
					},
					[]any{alSym("call-void"), "rt_w1s_shm_release", alSym("idx"), 0},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_shm_ring_call",
			[]any{
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("req"), alSym("val")},
				[]any{alSym("timeout_ms"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("idx"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_shm_call_begin", alSym("h"), alSym("req"), alSym("timeout_ms")},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("idx"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_shm_call_wait", alSym("idx"), 256, -1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("st"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tmo"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("val->i64"), alSym("timeout_ms")}, 3},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("tmo"), 0},
								[]any{
									alSym("set!"),
									alSym("st"),
									[]any{alSym("call"), "rt_w1s_shm_call_wait", alSym("idx"), 3744, -1},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("dl"), alSym("i64"), []any{alSym("call"), "rt_w1s_shm_deadline", alSym("tmo")}}},
									[]any{
										alSym("set!"),
										alSym("st"),
										[]any{alSym("call"), "rt_w1s_shm_call_wait", alSym("idx"), 4000, alSym("dl")},
									},
								},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1s_shm_call_finish",
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("h")}, 3},
						alSym("idx"),
						alSym("st"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_shm_ring_close",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_shm_sb_chk"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}}},
					[]any{alSym("if"), []any{alSym("<"), alSym("hi"), 32}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("hi"), 31}}},
						[]any{alSym("call-void"), "rt_w1s_ux_lock"},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sp"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("sym-addr"), "rt_shm_tab"}, []any{alSym("shl"), alSym("idx"), 6}},
									},
								},
								[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}},
								[]any{alSym("st"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("cur"), alSym("hi")},
									[]any{alSym("!="), []any{alSym("and"), alSym("st"), 1}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), alSym("sp"), 0, 0},
									[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, []any{alSym("or"), alSym("st"), 1}},
									[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("base"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
										[]any{alSym("sz"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
										[]any{alSym("fd1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 48}},
									},
									[]any{alSym("memset"), alSym("sp"), 0, 64},
									[]any{alSym("call-void"), "rt_w1s_ux_unlock"},
									[]any{alSym("call-void"), "rt_w1s_shm_unmap", alSym("base"), alSym("sz"), alSym("fd1")},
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

// Assembles the unix-routines Alien-S v2 routine bundle by appending its 8 decomposed parts.
func xaAirRtW1sUnixRoutines() any {
	return append(
		xaAirRtW1sUnixRoutinesPart01(),
		xaAirRtW1sUnixRoutinesPart02(),
		xaAirRtW1sUnixRoutinesPart03(),
		xaAirRtW1sUnixRoutinesPart04(),
		xaAirRtW1sUnixRoutinesPart05(),
		xaAirRtW1sUnixRoutinesPart06(),
		xaAirRtW1sUnixRoutinesPart07(),
		xaAirRtW1sUnixRoutinesPart08(),
	)
}

