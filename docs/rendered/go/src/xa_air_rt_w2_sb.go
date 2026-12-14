// [Alien pure view (go) | 33 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Tail-recursively flattens reversed routine-group lists while preserving routine order.
func xaAirRtW2sConcatRev(revLists any, acc any) any {
	if (revLists == nil) {
		return acc
	} else {
		return xaAirRtW2sConcatRev(alTail(revLists), xaObjWasmBs(reverse(alHead(revLists)), acc))
	}
}

// Concatenates a list of routine-form lists in order; each shard-local part aggregator uses it to splice
// per-part `def-` helpers back into one bundle `equal` to the original single quoted list.
func xaAirRtW2sConcat(parts any) any {
	return xaAirRtW2sConcatRev(reverse(parts), nil)
}

// Public export returning Wave 2 Sandbox static (data ...) forms: fuel/mem/stack/capability traps,
// isolated-sandbox diagnostics, worker exec flags, and ok/err result tags.
func xaAirRtW2sData() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_vdso_clock_clo",
			"raw",
			[]any{
				32,
				32,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				2,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
			},
		},
		[]any{alSym("data"), "rt_d_vdso_clock_x64", "raw", "__vdso_clock_gettime"},
		[]any{alSym("data"), "rt_d_vdso_clock_a64", "raw", "__kernel_clock_gettime"},
		[]any{alSym("data"), "rt_d_w2s_ok", "string", "ok"},
		[]any{alSym("data"), "rt_d_w2s_err", "string", "err"},
		[]any{alSym("data"), "rt_d_w2s_jit_comp", "string", "xa-jit-compile"},
		[]any{alSym("data"), "rt_d_w2s_jit_dem", "string", "xa-jit-compile-demand"},
		[]any{alSym("data"), "rt_d_w2s_jit_sb", "string", "xa-jit-compile-sandbox"},
		[]any{alSym("data"), "rt_d_w2s_msg_sb_fuel", "string", "Sandbox fuel limit exceeded"},
		[]any{alSym("data"), "rt_d_w2s_msg_sb_mem", "string", "Sandbox memory limit exceeded"},
		[]any{alSym("data"), "rt_d_w2s_msg_sb_stack", "string", "Sandbox stack limit exceeded"},
		[]any{alSym("data"), "rt_d_w2s_msg_sb_cap", "string", "Capability violation"},
		[]any{alSym("data"), "rt_d_w2s_msg_sb_lim", "string", "Sandbox invalid limits"},
		[]any{alSym("data"), "rt_d_w2s_msg_sb_arity", "string", "xa-jit-sandbox expects 6 arguments"},
		[]any{alSym("data"), "rt_d_w2s_msg_sb_err", "string", "Sandbox runtime error"},
		[]any{
			alSym("data"),
			"rt_d_w2s_msg_sb_jitcall",
			"string",
			"xa-jit-call is not allowed inside a sandbox",
		},
		[]any{
			alSym("data"),
			"rt_d_w2s_msg_sb_nested",
			"string",
			"xa-jit-sandbox cannot be nested inside a sandbox or xa-try",
		},
		[]any{
			alSym("data"),
			"rt_d_w2s_msg_sb_try",
			"string",
			"xa-try is not available inside a sandbox",
		},
		[]any{alSym("data"), "rt_d_w2s_msg_jit_oom", "string", "JIT compilation or mmap failed"},
		[]any{alSym("data"), "rt_d_w2s_msg_notfound", "string", "Function not found"},
		[]any{
			alSym("data"),
			"rt_d_w2s_msg_nojit",
			"string",
			"JIT compiler is not available in this binary (JIT needs the embedded compiler)",
		},
		[]any{alSym("data"), "rt_d_w2s_msg_clo_jit", "string", "JIT function cannot return closure"},
		[]any{alSym("data"), "rt_d_w2s_msg_depth", "string", "Maximum recursion depth exceeded\n"},
		[]any{alSym("data"), "rt_d_w2s_iso_self_exe", "string", "/proc/self/exe"},
		[]any{alSym("data"), "rt_d_w2s_iso_worker_flag", "string", "--sandbox-worker"},
		[]any{alSym("data"), "rt_d_w2s_iso_notc_flag", "string", "--no-typecheck"},
		[]any{alSym("data"), "rt_d_w2s_iso_strict_flag", "string", "--strict-types"},
		[]any{alSym("data"), "rt_d_w2s_iso_dashdash", "string", "--"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_call", "string", "--call"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_args", "string", "--args"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_arg", "string", "--arg"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_intarg", "string", "--int-arg"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_farg", "string", "--file-arg"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_farg2", "string", "--file-arg2"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_larg", "string", "--aln-file-arg"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_lman", "string", "--aln-manifest"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_out", "string", "--out"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_oelf", "string", "--out-elf"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_ohex", "string", "--out-elf-hex"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_jit", "string", "--jit-aln"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_gcsz", "string", "--gc-size"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_gcth", "string", "--gc-thresh"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_bench", "string", "--bench"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_rinit", "string", "--repl-init"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_rstep", "string", "--repl-step"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_rrep", "string", "--repl-reply"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_tsep", "string", "--turn-sep"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_sfile", "string", "--script-file"},
		[]any{alSym("data"), "rt_d_w2s_iso_f_s", "string", "-s"},
		[]any{alSym("data"), "rt_d_w2s_iso_none", "string", "none"},
		[]any{
			alSym("data"),
			"rt_d_w2s_iso_arity",
			"string",
			"xa-jit-sandbox-isolated expects 6 or 7 arguments",
		},
		[]any{alSym("data"), "rt_d_w2s_iso_fn", "string", "Isolated sandbox invalid fn-name"},
		[]any{alSym("data"), "rt_d_w2s_iso_args", "string", "Isolated sandbox invalid args"},
		[]any{alSym("data"), "rt_d_w2s_iso_caps", "string", "Isolated sandbox requires caps=none"},
		[]any{alSym("data"), "rt_d_w2s_iso_limits", "string", "Isolated sandbox invalid limits"},
		[]any{alSym("data"), "rt_d_w2s_iso_enc", "string", "Isolated sandbox request encode failed"},
		[]any{alSym("data"), "rt_d_w2s_iso_pipe", "string", "Isolated sandbox pipe failed"},
		[]any{alSym("data"), "rt_d_w2s_iso_fork", "string", "Isolated sandbox fork failed"},
		[]any{alSym("data"), "rt_d_w2s_iso_timeout", "string", "Isolated sandbox timeout"},
		[]any{alSym("data"), "rt_d_w2s_iso_seccomp", "string", "Isolated sandbox seccomp violation"},
		[]any{alSym("data"), "rt_d_w2s_iso_xcpu", "string", "Isolated sandbox CPU limit exceeded"},
		[]any{alSym("data"), "rt_d_w2s_iso_segv", "string", "Isolated sandbox memory/stack fault"},
		[]any{alSym("data"), "rt_d_w2s_iso_term", "string", "Isolated sandbox terminated"},
		[]any{alSym("data"), "rt_d_w2s_iso_inv_rep", "string", "Isolated sandbox invalid reply"},
		[]any{alSym("data"), "rt_d_w2s_iso_mal_rep", "string", "Isolated sandbox malformed reply"},
		[]any{alSym("data"), "rt_d_w2s_iso_rep_big", "string", "Isolated sandbox reply too large"},
		[]any{alSym("data"), "rt_d_w2s_iso_forms", "string", "Isolated sandbox invalid forms"},
		[]any{
			alSym("data"),
			"rt_d_w2s_jit_cache",
			"bytes",
			[]any{
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
				0,
			},
		},
	}
}

// Part 01 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_u8/u32/i64/bytes, count_hnode, enc_hnode.
// local
func xaAirRtW2sIsoCodecPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_enc_u8",
			[]any{[]any{alSym("cur_ptr"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{alSym("if"), []any{alSym("u>="), alSym("p"), alSym("e")}, []any{alSym("ret"), -1}},
				[]any{
					alSym("store"),
					alSym("i8"),
					[]any{alSym("i64->ptr"), alSym("p")},
					0,
					[]any{alSym("trunc"), alSym("i8"), alSym("b")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), 1}},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_enc_u32",
			[]any{[]any{alSym("cur_ptr"), alSym("i64")}, []any{alSym("v"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("p"), 4}, alSym("e")},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("p")},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("v")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), 4}},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_enc_i64",
			[]any{[]any{alSym("cur_ptr"), alSym("i64")}, []any{alSym("v"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("p"), 8}, alSym("e")},
					[]any{alSym("ret"), -1},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, alSym("v")},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), 8}},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_enc_bytes",
			[]any{
				[]any{alSym("cur_ptr"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("n"), []any{alSym("-"), alSym("e"), alSym("p")}},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("p")},
						[]any{alSym("i64->ptr"), alSym("src")},
						alSym("n"),
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), alSym("n")}},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_count_hnode",
			[]any{[]any{alSym("hn"), alSym("val")}, []any{alSym("d"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym(">"), alSym("d"), 64}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("op"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
					},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}, 8},
					},
					[]any{
						alSym("nslots"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), alSym("totb"), 16}, 3},
					},
					[]any{alSym("cnt"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("nslots")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), alSym("op"), alSym("i"), 8, 16},
							},
							[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 1},
							[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 5},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sub"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w2s_iso_count_hnode", alSym("el"), []any{alSym("+"), alSym("d"), 1}},
										},
									},
									[]any{alSym("if"), []any{alSym("<"), alSym("sub"), 0}, []any{alSym("ret"), -1}},
									[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), alSym("sub")}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("cnt")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_enc_hnode",
			[]any{
				[]any{alSym("cur_ptr"), alSym("i64")},
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("d"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym(">"), alSym("d"), 64}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("op"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
					},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}, 8},
					},
					[]any{
						alSym("nslots"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), alSym("totb"), 16}, 3},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("nslots")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), alSym("op"), alSym("i"), 8, 16},
							},
							[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 1}}},
									[]any{alSym("k"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
									[]any{alSym("v"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{
											alSym("call"),
											"rt_w2s_iso_enc_val",
											alSym("cur_ptr"),
											alSym("k"),
											[]any{alSym("+"), alSym("d"), 1},
										},
										0,
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{
											alSym("call"),
											"rt_w2s_iso_enc_val",
											alSym("cur_ptr"),
											alSym("v"),
											[]any{alSym("+"), alSym("d"), 1},
										},
										0,
									},
									[]any{alSym("ret"), -1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 5},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{
											alSym("call"),
											"rt_w2s_iso_enc_hnode",
											alSym("cur_ptr"),
											alSym("el"),
											[]any{alSym("+"), alSym("d"), 1},
										},
										0,
									},
									[]any{alSym("ret"), -1},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Part 02 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_enc_val, iso_encode_into.
// local
func xaAirRtW2sIsoCodecPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_enc_val",
			[]any{
				[]any{alSym("cur_ptr"), alSym("i64")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("d"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym(">"), alSym("d"), 256}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("w"), 7},
					[]any{alSym("tailcall"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 1}, 0},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("tailcall"),
							"rt_w2s_iso_enc_i64",
							alSym("cur_ptr"),
							[]any{alSym("sar"), alSym("w"), 3},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("slen"), 0},
								[]any{alSym("u>"), alSym("slen"), 4194304},
							},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 3}, 0},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("slen")},
								0,
							},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("tailcall"),
							"rt_w2s_iso_enc_bytes",
							alSym("cur_ptr"),
							[]any{alSym("+"), alSym("so"), 16},
							alSym("slen"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 3},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sv"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 3}},
									8,
								},
							},
							[]any{alSym("so"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sv")}, 2}},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("slen"), 0}, []any{alSym("u>"), alSym("slen"), 4096}},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 4}, 0},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("slen")},
								0,
							},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("tailcall"),
							"rt_w2s_iso_enc_bytes",
							alSym("cur_ptr"),
							[]any{alSym("+"), alSym("so"), 16},
							alSym("slen"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("bo"), alSym("i64"), []any{alSym("-"), alSym("w"), 6}},
							[]any{
								alSym("sign"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bo")}, 8},
							},
							[]any{
								alSym("nl"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bo")}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("nl"), 0}, []any{alSym("u>"), alSym("nl"), 65536}},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 2}, 0},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{alSym("call"), "rt_w2s_iso_enc_i64", alSym("cur_ptr"), alSym("sign")},
								0,
							},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("nl")}, 0},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("tailcall"),
							"rt_w2s_iso_enc_bytes",
							alSym("cur_ptr"),
							[]any{alSym("+"), alSym("bo"), 24},
							[]any{alSym("shl"), alSym("nl"), 2},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cur"), alSym("val"), alSym("v")}, []any{alSym("n_el"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
							[]any{alSym("set!"), alSym("n_el"), []any{alSym("+"), alSym("n_el"), 1}},
							[]any{alSym("if"), []any{alSym(">"), alSym("n_el"), 65536}, []any{alSym("ret"), -1}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 5}, 0},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hd"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											8,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{
											alSym("call"),
											"rt_w2s_iso_enc_val",
											alSym("cur_ptr"),
											alSym("hd"),
											[]any{alSym("+"), alSym("d"), 1},
										},
										0,
									},
									[]any{alSym("ret"), -1},
								},
							},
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
							alSym("tailcall"),
							"rt_w2s_iso_enc_val",
							alSym("cur_ptr"),
							alSym("cur"),
							[]any{alSym("+"), alSym("d"), 1},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
							},
							[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 216},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 11}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w2s_iso_enc_i64",
									alSym("cur_ptr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
									[]any{alSym("nf"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("totb"), 16}, 3}},
									[]any{
										alSym("tcode"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 120}, 13, 14},
									},
									[]any{
										alSym("tval"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<"), alSym("nf"), 0}, []any{alSym("u>"), alSym("nf"), 65536}},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), alSym("tcode")},
										0,
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("nf")}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{
											alSym("call"),
											"rt_w2s_iso_enc_val",
											alSym("cur_ptr"),
											alSym("tval"),
											[]any{alSym("+"), alSym("d"), 1},
										},
										0,
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w2s_iso_enc_bytes",
									alSym("cur_ptr"),
									[]any{alSym("+"), alSym("obj"), 16},
									[]any{alSym("shl"), alSym("nf"), 3},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 65536}},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 6}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("n")}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("n")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("el"),
												alSym("val"),
												[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, alSym("i"), 8, 16},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("<"),
												[]any{
													alSym("call"),
													"rt_w2s_iso_enc_val",
													alSym("cur_ptr"),
													alSym("el"),
													[]any{alSym("+"), alSym("d"), 1},
												},
												0,
											},
											[]any{alSym("ret"), -1},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 168},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("root"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 7}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
									[]any{alSym("tailcall"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), 0},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cnt"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w2s_iso_count_hnode", alSym("root"), 0},
										},
									},
									[]any{alSym("if"), []any{alSym("<"), alSym("cnt"), 0}, []any{alSym("ret"), -1}},
									[]any{
										alSym("if"),
										[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("cnt")}, 0},
										[]any{alSym("ret"), -1},
									},
									[]any{alSym("tailcall"), "rt_w2s_iso_enc_hnode", alSym("cur_ptr"), alSym("root"), 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 136}, []any{alSym("=="), alSym("sub"), 56}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									},
									[]any{
										alSym("tcode"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 136}, 12, 21},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 524288}},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), alSym("tcode")},
										0,
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("n")}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w2s_iso_enc_bytes",
									alSym("cur_ptr"),
									[]any{alSym("+"), alSym("obj"), 16},
									[]any{alSym("shl"), alSym("n"), 3},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 88}, []any{alSym("=="), alSym("sub"), 184}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									},
									[]any{
										alSym("tcode"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 88}, 16, 17},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 1048576}},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), alSym("tcode")},
										0,
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("n")}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w2s_iso_enc_bytes",
									alSym("cur_ptr"),
									[]any{alSym("+"), alSym("obj"), 16},
									[]any{alSym("shl"), alSym("n"), 2},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 248},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 4194304}},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 18}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("n")}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w2s_iso_enc_bytes",
									alSym("cur_ptr"),
									[]any{alSym("+"), alSym("obj"), 16},
									alSym("n"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 64},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("bk"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("bk"), 7}, []any{alSym("ret"), -1}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("off"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
										},
										[]any{
											alSym("slen"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 24},
										},
										[]any{alSym("bko"), alSym("i64"), []any{alSym("-"), alSym("bk"), 2}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("<"), alSym("slen"), 0},
											[]any{alSym("u>"), alSym("slen"), 4194304},
										},
										[]any{alSym("ret"), -1},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 22}, 0},
										[]any{alSym("ret"), -1},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("<"),
											[]any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("slen")},
											0,
										},
										[]any{alSym("ret"), -1},
									},
									[]any{
										alSym("tailcall"),
										"rt_w2s_iso_enc_bytes",
										alSym("cur_ptr"),
										[]any{alSym("+"), alSym("bko"), 16, alSym("off")},
										alSym("slen"),
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 200},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("bk"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
									},
									[]any{
										alSym("off"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
									},
									[]any{
										alSym("slen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 24},
									},
									[]any{alSym("bko"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bk")}, 2}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("slen"), 0},
										[]any{alSym("u>"), alSym("slen"), 4194304},
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_enc_u8", alSym("cur_ptr"), 3}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{alSym("call"), "rt_w2s_iso_enc_u32", alSym("cur_ptr"), alSym("slen")},
										0,
									},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w2s_iso_enc_bytes",
									alSym("cur_ptr"),
									[]any{alSym("+"), alSym("bko"), 16, alSym("off")},
									alSym("slen"),
								},
							},
						},
					},
				},
				[]any{alSym("ret"), -1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_encode_into",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("max_len"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cp"), alSym("ptr"), []any{alSym("alloca"), 16}}},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, alSym("buf")},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("cp"),
					8,
					[]any{alSym("+"), alSym("buf"), alSym("max_len")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("<"),
						[]any{alSym("call"), "rt_w2s_iso_enc_val", []any{alSym("ptr->i64"), alSym("cp")}, alSym("v"), 0},
						0,
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}, alSym("buf")},
				},
			},
		},
	}
}

// Part 03 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_u8/u32/i64.
// local
func xaAirRtW2sIsoCodecPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_dec_u8",
			[]any{[]any{alSym("cur_ptr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("p"), alSym("e")},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("b"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), 1}},
					[]any{alSym("ret"), alSym("b")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_dec_u32",
			[]any{[]any{alSym("cur_ptr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("p"), 4}, alSym("e")},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("v"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), 4}},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_dec_i64",
			[]any{[]any{alSym("cur_ptr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("p"), 8}, alSym("e")},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("v"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), 8}},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
	}
}

// First half of iso_dec_val's inner tag-dispatch body (tags 0, 1, 11, 13/14, 3, 4, 2);
// returned as a quoted list of body expressions spliced via append so part-04 stays composable.
// local
func xaAirRtW2sIsoDecValTagsA() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{
				alSym("=="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
				0,
			},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{alSym("if"), []any{alSym("=="), alSym("tag"), 0}, []any{alSym("ret"), []any{nil}}},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 1},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_i64", alSym("cur_ptr")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("sar"), []any{alSym("shl"), alSym("x"), 3}, 3}, alSym("x")},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("x"), 3}}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 11},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("bits"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_i64", alSym("cur_ptr")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 4312},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("bits")},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("tag"), 13}, []any{alSym("=="), alSym("tag"), 14}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("nf"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}},
					[]any{
						alSym("sub"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("tag"), 13}, 120, 152},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
							0,
						},
						[]any{alSym("u>"), alSym("nf"), 65536},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tval"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2s_iso_dec_val", alSym("cur_ptr"), []any{alSym("+"), alSym("d"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
								0,
							},
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("tval")}, 7}, 3},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16, 0},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
							[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
							[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
							[]any{alSym("dbytes"), alSym("i64"), []any{alSym("shl"), alSym("nf"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("dbytes"), []any{alSym("-"), alSym("e"), alSym("p")}},
								[]any{alSym("u>"), alSym("dbytes"), 4194304},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("cp"),
							0,
							[]any{alSym("+"), alSym("p"), alSym("dbytes")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, alSym("dbytes")}},
								[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("vp")},
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("sub")},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("vp")}, 8, alSym("tval")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("dbytes"), 0},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("vp"), 16}},
									[]any{alSym("i64->ptr"), alSym("p")},
									alSym("dbytes"),
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 22},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("slen"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}},
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}, 0},
						[]any{alSym("u>"), alSym("slen"), []any{alSym("-"), alSym("e"), alSym("p")}},
						[]any{alSym("u>"), alSym("slen"), 4194304},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("cp"),
					0,
					[]any{alSym("+"), alSym("p"), alSym("slen")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sv"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2s_str_from_buf", alSym("p"), alSym("slen")},
						},
					},
					[]any{alSym("ret"), []any{alSym("call"), "rt_ext_bytes_from_str", alSym("sv")}},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 3},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("slen"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}},
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}, 0},
						[]any{alSym("u>"), alSym("slen"), []any{alSym("-"), alSym("e"), alSym("p")}},
						[]any{alSym("u>"), alSym("slen"), 4194304},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("cp"),
					0,
					[]any{alSym("+"), alSym("p"), alSym("slen")},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_w2s_str_from_buf", alSym("p"), alSym("slen")}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 4},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("slen"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}},
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}, 0},
						[]any{alSym("u>"), alSym("slen"), []any{alSym("-"), alSym("e"), alSym("p")}},
						[]any{alSym("u>"), alSym("slen"), 4096},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("k"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("slen")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, alSym("k")},
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("cp"),
					0,
					[]any{alSym("+"), alSym("p"), alSym("slen")},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_intern_buf", alSym("p"), alSym("slen")}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 2},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sign"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_i64", alSym("cur_ptr")}},
					[]any{alSym("nl"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}},
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
					[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 2}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}, 0},
						[]any{alSym("and"), []any{alSym("!="), alSym("sign"), 1}, []any{alSym("!="), alSym("sign"), -1}},
						[]any{alSym("<="), alSym("nl"), 0},
						[]any{alSym("u>"), alSym("nl"), 65536},
						[]any{alSym("u>"), alSym("nbytes"), []any{alSym("-"), alSym("e"), alSym("p")}},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("p")},
								[]any{alSym("*"), []any{alSym("-"), alSym("nl"), 1}, 4},
							},
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("cp"),
					0,
					[]any{alSym("+"), alSym("p"), alSym("nbytes")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), 24, alSym("nbytes"), 7}, -8},
						},
						[]any{alSym("bp"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("bpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("bpp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 48},
					},
					[]any{alSym("store"), alSym("i64"), alSym("bpp"), 8, alSym("sign")},
					[]any{alSym("store"), alSym("i64"), alSym("bpp"), 16, alSym("nl")},
					[]any{alSym("store"), alSym("i64"), alSym("bpp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 24}},
						[]any{alSym("i64->ptr"), alSym("p")},
						alSym("nbytes"),
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("call"),
							"rt_big_norm",
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("bp"), 6}},
						},
					},
				},
			},
		},
	}
}

// Second half of iso_dec_val's inner tag-dispatch body (tags 5, 6, 7, 12/21/16/17/18 plus
// the terminal fallthrough that marks the cursor invalid and returns nil).
// local
func xaAirRtW2sIsoDecValTagsB() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 5},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rev"), alSym("val"), []any{nil}}, []any{alSym("cnt"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("cnt"), 65536},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16, 0},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hd"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2s_iso_dec_val", alSym("cur_ptr"), []any{alSym("+"), alSym("d"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
								0,
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{alSym("set!"), alSym("rev"), []any{alSym("call"), "rt_b_cons", alSym("hd"), alSym("rev")}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
							[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
							[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("p"), alSym("e")},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
								},
								5,
							},
							[]any{alSym("break")},
						},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("p"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("acc"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2s_iso_dec_val", alSym("cur_ptr"), []any{alSym("+"), alSym("d"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
							0,
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rev")}, 7}, 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hd"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rev")}, 1}},
										8,
									},
								},
								[]any{
									alSym("tl"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rev")}, 1}},
										16,
									},
								},
							},
							[]any{alSym("set!"), alSym("rev"), alSym("tl")},
							[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("hd"), alSym("acc")}},
						},
					},
					[]any{alSym("ret"), alSym("acc")},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 6},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
							0,
						},
						[]any{alSym("u>"), alSym("n"), 65536},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rev"), alSym("val"), []any{nil}}, []any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("el"),
									alSym("val"),
									[]any{alSym("call"), "rt_w2s_iso_dec_val", alSym("cur_ptr"), []any{alSym("+"), alSym("d"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
									0,
								},
								[]any{alSym("ret"), []any{nil}},
							},
							[]any{alSym("set!"), alSym("rev"), []any{alSym("call"), "rt_b_cons", alSym("el"), alSym("rev")}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
							[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							[]any{alSym("vpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("-"), alSym("n"), 1}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("vpp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 104},
						},
						[]any{alSym("store"), alSym("i64"), alSym("vpp"), 8, alSym("n")},
						[]any{
							alSym("while"),
							[]any{alSym(">="), alSym("k"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hd"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rev")}, 1}},
											8,
										},
									},
									[]any{
										alSym("tl"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rev")}, 1}},
											16,
										},
									},
								},
								[]any{alSym("set!"), alSym("rev"), alSym("tl")},
								[]any{alSym("storex"), alSym("val"), alSym("vpp"), alSym("k"), 8, 16, alSym("hd")},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tag"), 7},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
							0,
						},
						[]any{alSym("u>"), alSym("cnt"), 65536},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("m"), alSym("val"), []any{alSym("call-rt"), "rt_b_make_map"}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("cnt")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("k"),
									alSym("val"),
									[]any{alSym("call"), "rt_w2s_iso_dec_val", alSym("cur_ptr"), []any{alSym("+"), alSym("d"), 1}},
								},
								[]any{
									alSym("v"),
									alSym("val"),
									[]any{alSym("call"), "rt_w2s_iso_dec_val", alSym("cur_ptr"), []any{alSym("+"), alSym("d"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16},
									0,
								},
								[]any{alSym("ret"), []any{nil}},
							},
							[]any{
								alSym("set!"),
								alSym("m"),
								[]any{alSym("call-rt"), "rt_b_map_put", alSym("m"), alSym("k"), alSym("v")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), alSym("m")},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), alSym("tag"), 12},
				[]any{alSym("=="), alSym("tag"), 21},
				[]any{alSym("=="), alSym("tag"), 16},
				[]any{alSym("=="), alSym("tag"), 17},
				[]any{alSym("=="), alSym("tag"), 18},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u32", alSym("cur_ptr")}},
					[]any{
						alSym("shift"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("tag"), 12}, []any{alSym("=="), alSym("tag"), 21}},
							3,
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("tag"), 16}, []any{alSym("=="), alSym("tag"), 17}},
								2,
								0,
							},
						},
					},
					[]any{
						alSym("sub"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tag"), 12},
							136,
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tag"), 21},
								56,
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tag"), 16},
									88,
									[]any{alSym("if"), []any{alSym("=="), alSym("tag"), 17}, 184, 248},
								},
							},
						},
					},
					[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("n"), alSym("shift")}},
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}, 0},
						[]any{alSym("u>"), alSym("nbytes"), []any{alSym("-"), alSym("e"), alSym("p")}},
						[]any{alSym("u>"), alSym("nbytes"), 4194304},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("cp"),
					0,
					[]any{alSym("+"), alSym("p"), alSym("nbytes")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), 16, alSym("nbytes"), 7}, -8},
						},
						[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("vpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("vpp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("sub")},
					},
					[]any{alSym("store"), alSym("i64"), alSym("vpp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("totb"), 16},
						[]any{alSym("store"), alSym("i64"), alSym("vpp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nbytes"), 0},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("vp"), 16}},
							[]any{alSym("i64->ptr"), alSym("p")},
							alSym("nbytes"),
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}}},
				},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_ptr")}, 16, 0},
		[]any{alSym("ret"), []any{nil}},
	}
}

// Part 04 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_dec_val.
// Assembled via list/append so the inner tag-dispatch body splits across two helpers while the
// emitted (routine ...) s-expression stays byte-identical to the pre-split form.
// local
func xaAirRtW2sIsoCodecPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_dec_val",
			[]any{[]any{alSym("cur_ptr"), alSym("i64")}, []any{alSym("d"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cp0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_ptr")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp0"), 16}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("d"), 256},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("cp0"), 16, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				append(
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tag"), alSym("i64"), []any{alSym("call"), "rt_w2s_iso_dec_u8", alSym("cur_ptr")}}},
					},
					xaAirRtW2sIsoDecValTagsA(),
					xaAirRtW2sIsoDecValTagsB(),
				),
			},
		},
	}
}

// Part 05 of the iso-codec routine bundle assembled by xa-air-rt-w2s-iso-codec-routines: iso_decode_from.
// local
func xaAirRtW2sIsoCodecPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_decode_from",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("nbytes"), alSym("i64")},
				[]any{alSym("ok_out"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cp"), alSym("ptr"), []any{alSym("alloca"), 24}},
					[]any{alSym("cp_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("cp")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, alSym("buf")},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("cp"),
					8,
					[]any{alSym("+"), alSym("buf"), alSym("nbytes")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 1},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("v"), alSym("val"), []any{alSym("call"), "rt_w2s_iso_dec_val", alSym("cp_i"), 0}},
						[]any{
							alSym("ok"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp_i")}, 16},
						},
						[]any{
							alSym("endp"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp_i")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("ok"), 0},
							[]any{alSym("!="), alSym("endp"), []any{alSym("+"), alSym("buf"), alSym("nbytes")}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok_out")}, 0, 0},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok_out")}, 0, 1},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
	}
}

// Returns Wave 2 Sandbox self-contained bounded wire codec: encoders and decoders for
// the isolated-sandbox IPC request/reply protocol.
func xaAirRtW2sIsoCodecRoutines() any {
	return xaAirRtW2sConcat(
		[]any{
			xaAirRtW2sIsoCodecPart01(),
			xaAirRtW2sIsoCodecPart02(),
			xaAirRtW2sIsoCodecPart03(),
			xaAirRtW2sIsoCodecPart04(),
			xaAirRtW2sIsoCodecPart05(),
		},
	)
}

// Part 01 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: emit_bpf_ins, build_seccomp_bpf.
// local
func xaAirRtW2sIsoPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_emit_bpf_ins",
			[]any{
				[]any{alSym("buf_i64"), alSym("i64")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("code"), alSym("i64")},
				[]any{alSym("jt"), alSym("i64")},
				[]any{alSym("jf"), alSym("i64")},
				[]any{alSym("k"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("buf_i64"), []any{alSym("*"), alSym("idx"), 8}},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("p"),
					0,
					[]any{alSym("trunc"), alSym("i16"), alSym("code")},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("p"),
					2,
					[]any{alSym("trunc"), alSym("i8"), alSym("jt")},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("p"),
					3,
					[]any{alSym("trunc"), alSym("i8"), alSym("jf")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("p"),
					4,
					[]any{alSym("trunc"), alSym("i32"), alSym("k")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_build_seccomp_bpf",
			[]any{[]any{alSym("buf"), alSym("ptr")}, []any{alSym("is_a64"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bi"), alSym("i64"), []any{alSym("ptr->i64"), alSym("buf")}},
					[]any{alSym("a64"), alSym("b1"), []any{alSym("!="), alSym("is_a64"), 0}},
					[]any{alSym("arch_c"), alSym("i64"), []any{alSym("if"), alSym("a64"), 3221225655, 3221225534}},
					[]any{alSym("nr_rd"), alSym("i64"), []any{alSym("if"), alSym("a64"), 63, 0}},
					[]any{alSym("nr_wr"), alSym("i64"), []any{alSym("if"), alSym("a64"), 64, 1}},
					[]any{alSym("nr_mp"), alSym("i64"), []any{alSym("if"), alSym("a64"), 222, 9}},
					[]any{alSym("nr_pr"), alSym("i64"), []any{alSym("if"), alSym("a64"), 226, 10}},
					[]any{alSym("nr_mu"), alSym("i64"), []any{alSym("if"), alSym("a64"), 215, 11}},
					[]any{alSym("nr_ex"), alSym("i64"), []any{alSym("if"), alSym("a64"), 93, 60}},
					[]any{alSym("nr_eg"), alSym("i64"), []any{alSym("if"), alSym("a64"), 94, 231}},
				},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 0, 32, 0, 0, 4},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 1, 21, 0, 32, alSym("arch_c")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 2, 32, 0, 0, 0},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 3, 21, 6, 0, alSym("nr_rd")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 4, 21, 9, 0, alSym("nr_wr")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 5, 21, 12, 0, alSym("nr_mp")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 6, 21, 21, 0, alSym("nr_pr")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 7, 21, 25, 0, alSym("nr_mu")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 8, 21, 24, 0, alSym("nr_ex")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 9, 21, 23, 24, alSym("nr_eg")},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 10, 32, 0, 0, 20},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 11, 21, 0, 22, 0},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 12, 32, 0, 0, 16},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 13, 21, 19, 20, 0},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 14, 32, 0, 0, 20},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 15, 21, 0, 18, 0},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 16, 32, 0, 0, 16},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 17, 21, 15, 16, 1},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 18, 32, 0, 0, 36},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 19, 21, 0, 14, 0},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 20, 32, 0, 0, 32},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 21, 69, 12, 0, 4},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 22, 32, 0, 0, 40},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 23, 69, 0, 10, 32},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 24, 32, 0, 0, 52},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 25, 21, 0, 8, 4294967295},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 26, 32, 0, 0, 48},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 27, 21, 5, 6, 4294967295},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 28, 32, 0, 0, 36},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 29, 21, 0, 4, 0},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 30, 32, 0, 0, 32},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 31, 69, 0, 1, 2},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 32, 69, 1, 0, 4},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 33, 6, 0, 0, 2147418112},
				[]any{alSym("call-void"), "rt_w2s_emit_bpf_ins", alSym("bi"), 34, 6, 0, 0, 2147483648},
				[]any{alSym("ret"), 35},
			},
		},
	}
}

// Part 02 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_mk_pair/mk_err/now_ms, iso_write_timed, iso_read_timed.
// local
func xaAirRtW2sIsoPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_mk_pair",
			[]any{[]any{alSym("tag"), alSym("val")}, []any{alSym("payload"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 32}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8296},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 2},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("tag")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 24, alSym("payload")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_mk_err",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("esym"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_intern_buf",
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_err"}}, 2},
								16,
							},
							3,
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w2s_iso_mk_pair", alSym("esym"), alSym("msg")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_now_ms",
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
				[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("+"),
						[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("ts"), 0}, 1000},
						[]any{alSym("sdiv"), []any{alSym("load"), alSym("i64"), alSym("ts"), 8}, 1000000},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_write_timed",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf_in"), alSym("i64")},
				[]any{alSym("n_in"), alSym("i64")},
				[]any{alSym("deadline_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), alSym("buf_in")},
					[]any{alSym("rem"), alSym("i64"), alSym("n_in")},
					[]any{alSym("pfd"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("rem"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("left_ms"),
								alSym("i64"),
								[]any{alSym("-"), alSym("deadline_ms"), []any{alSym("call"), "rt_w2s_iso_now_ms"}},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("left_ms"), 0}, []any{alSym("ret"), -2}},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("pfd")},
							0,
							[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
						},
						[]any{
							alSym("store"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), alSym("pfd")},
							4,
							[]any{alSym("trunc"), alSym("i16"), 4},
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
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ts")},
							0,
							[]any{alSym("sdiv"), alSym("left_ms"), 1000},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ts")},
							8,
							[]any{alSym("*"), []any{alSym("srem"), alSym("left_ms"), 1000}, 1000000},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("prc"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("ppoll"), alSym("pfd"), 1, alSym("ts"), 0, 8},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym("continue")}},
							[]any{alSym("if"), []any{alSym("=="), alSym("prc"), 0}, []any{alSym("ret"), -2}},
							[]any{alSym("if"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("ret"), -1}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rev"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("pfd")}, 6},
											},
											65535,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 56}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("rev"), 4}, 0},
									[]any{alSym("continue")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("chunk"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("rem"), 4096}, 4096, alSym("rem")},
									},
									[]any{
										alSym("wrc"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("write"), alSym("fd"), alSym("buf"), alSym("chunk")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("wrc"), -4}, []any{alSym("=="), alSym("wrc"), -11}},
									[]any{alSym("continue")},
								},
								[]any{alSym("if"), []any{alSym("<="), alSym("wrc"), 0}, []any{alSym("ret"), -1}},
								[]any{alSym("set!"), alSym("buf"), []any{alSym("+"), alSym("buf"), alSym("wrc")}},
								[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("wrc")}},
							},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_read_timed",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf_in"), alSym("i64")},
				[]any{alSym("n_in"), alSym("i64")},
				[]any{alSym("deadline_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), alSym("buf_in")},
					[]any{alSym("rem"), alSym("i64"), alSym("n_in")},
					[]any{alSym("pfd"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("rem"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("left_ms"),
								alSym("i64"),
								[]any{alSym("-"), alSym("deadline_ms"), []any{alSym("call"), "rt_w2s_iso_now_ms"}},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("left_ms"), 0}, []any{alSym("ret"), -2}},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("pfd")},
							0,
							[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
						},
						[]any{
							alSym("store"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), alSym("pfd")},
							4,
							[]any{alSym("trunc"), alSym("i16"), 1},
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
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ts")},
							0,
							[]any{alSym("sdiv"), alSym("left_ms"), 1000},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ts")},
							8,
							[]any{alSym("*"), []any{alSym("srem"), alSym("left_ms"), 1000}, 1000000},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("prc"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("ppoll"), alSym("pfd"), 1, alSym("ts"), 0, 8},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym("continue")}},
							[]any{alSym("if"), []any{alSym("=="), alSym("prc"), 0}, []any{alSym("ret"), -2}},
							[]any{alSym("if"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("ret"), -1}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rev"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("pfd")}, 6},
											},
											65535,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("rev"), 1}, 0},
									[]any{alSym("ret"), -1},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rrc"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("read"), alSym("fd"), alSym("buf"), alSym("rem")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("rrc"), -4}, []any{alSym("=="), alSym("rrc"), -11}},
									[]any{alSym("continue")},
								},
								[]any{alSym("if"), []any{alSym("<="), alSym("rrc"), 0}, []any{alSym("ret"), -1}},
								[]any{alSym("set!"), alSym("buf"), []any{alSym("+"), alSym("buf"), alSym("rrc")}},
								[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("rrc")}},
							},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Part 03 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_read_exact .. iso_dup3_retry.
// local
func xaAirRtW2sIsoPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_read_exact",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf_in"), alSym("i64")},
				[]any{alSym("n_in"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), alSym("buf_in")},
					[]any{alSym("rem"), alSym("i64"), alSym("n_in")},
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
								[]any{alSym("sys"), alSym("read"), alSym("fd"), alSym("buf"), alSym("rem")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), 0}},
						[]any{alSym("set!"), alSym("buf"), []any{alSym("+"), alSym("buf"), alSym("rc")}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_write_all_chk",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf_in"), alSym("i64")},
				[]any{alSym("n_in"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), alSym("buf_in")},
					[]any{alSym("rem"), alSym("i64"), alSym("n_in")},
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
								[]any{alSym("sys"), alSym("write"), alSym("fd"), alSym("buf"), alSym("rem")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), -1}},
						[]any{alSym("set!"), alSym("buf"), []any{alSym("+"), alSym("buf"), alSym("rc")}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_wait_reap",
			[]any{[]any{alSym("pid"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wst"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}}},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wst")}, 0, 0},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("sys"), alSym("wait4"), alSym("pid"), alSym("wst"), 0, 0}, -4},
					[]any{alSym("set!"), alSym("pid"), alSym("pid")},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wst")}, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_reap_err",
			[]any{[]any{alSym("pid"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wst"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("tries"), alSym("i64"), 10},
					[]any{alSym("status"), alSym("i64"), 0},
					[]any{alSym("got"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("tries"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wst")}, 0, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("wrc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("wait4"), alSym("pid"), alSym("wst"), 1, 0},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("wrc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("wrc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("status"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wst")}, 0},
									},
								},
								[]any{alSym("set!"), alSym("got"), 1},
								[]any{alSym("break")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("wrc"), 0},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("got"), 1}, []any{alSym("break")}},
						},
					},
					[]any{alSym("set!"), alSym("tries"), []any{alSym("-"), alSym("tries"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tries"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 5000000},
							[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("got"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
						[]any{
							alSym("set!"),
							alSym("status"),
							[]any{alSym("call"), "rt_w2s_iso_wait_reap", alSym("pid")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sig"), alSym("i64"), []any{alSym("and"), alSym("status"), 127}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sig"), 31},
						[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_seccomp"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sig"), 24},
						[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_xcpu"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sig"), 11},
						[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_segv"}},
					},
					[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_term"}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_move_fd_ge2",
			[]any{[]any{alSym("fd_in"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym(">="), alSym("fd_in"), 2}, []any{alSym("ret"), alSym("fd_in")}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nfd"), alSym("i64"), []any{alSym("sys"), alSym("fcntl"), alSym("fd_in"), 0, 3}}},
				[]any{alSym("ret"), alSym("nfd")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_dup3_retry",
			[]any{[]any{alSym("oldfd"), alSym("i64")}, []any{alSym("newfd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("oldfd"), alSym("newfd")}, []any{alSym("ret"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("dup3"), alSym("oldfd"), alSym("newfd"), 0},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
					[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), -1}},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{alSym("ret"), -1},
		},
	}
}

// Dead indexer anchor so sync-doc-links can resolve the `xa-jit-sandbox-isolated` builtin
// (`rt_b_xa_jit_sandbox_isolated`) back to this split routine assembled by xa-air-rt-w2s-iso-part-04 below.
// local
func xaAirRtW2sIsoJitSbAnchor() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_xa_jit_sandbox_isolated",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
		},
	}
}

// Child-process branch of rt_b_xa_jit_sandbox_isolated as a single quoted (if (== pid 0) ...)
// sexp spliced into part-04. Keeps the exec argv/env setup logic in one place.
// local
func xaAirRtW2sIsoJitSbChild() any {
	return []any{
		alSym("if"),
		[]any{alSym("=="), alSym("pid"), 0},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("fd_in"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w2s_iso_move_fd_ge2", alSym("p0_rd")},
				},
				[]any{
					alSym("fd_out"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w2s_iso_move_fd_ge2", alSym("p1_wr")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("fd_in"), 0},
					[]any{alSym("<"), alSym("fd_out"), 0},
					[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_dup3_retry", alSym("fd_in"), 0}, 0},
					[]any{alSym("<"), []any{alSym("call"), "rt_w2s_iso_dup3_retry", alSym("fd_out"), 1}, 0},
				},
				[]any{alSym("sys-void"), alSym("exit_group"), 127},
			},
			[]any{alSym("sys-void"), alSym("close"), 2},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("fd_in"), 2},
				[]any{alSym("sys-void"), alSym("close"), alSym("fd_in")},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("fd_out"), 2},
				[]any{alSym("sys-void"), alSym("close"), alSym("fd_out")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), []any{alSym("sys"), alSym("close_range"), 3, 4294967295, 0}, 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cfd"), alSym("i64"), 3}},
					[]any{
						alSym("while"),
						[]any{alSym("<="), alSym("cfd"), 1024},
						[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
						[]any{alSym("set!"), alSym("cfd"), []any{alSym("+"), alSym("cfd"), 1}},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av_exec"), alSym("ptr"), []any{alSym("alloca"), 40}},
					[]any{alSym("ev_exec"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{alSym("notc"), alSym("i64"), 0},
					[]any{
						alSym("argc"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argc"}},
							0,
						},
					},
					[]any{
						alSym("argv_base"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argv"}},
							0,
						},
					},
					[]any{alSym("ai"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("ai"), alSym("argc")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ap"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("argv_base"), []any{alSym("shl"), alSym("ai"), 3}},
									},
									0,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("ap"), 0}, []any{alSym("break")}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w2s_cstr_eq",
									alSym("ap"),
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_dashdash"}}, 2},
										16,
									},
								},
								0,
							},
							[]any{alSym("break")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w2s_cstr_eq",
									alSym("ap"),
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_notc_flag"}}, 2},
										16,
									},
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("notc"), []any{alSym("or"), alSym("notc"), 1}},
								[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w2s_cstr_eq",
									alSym("ap"),
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_strict_flag"}}, 2},
										16,
									},
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("notc"), []any{alSym("or"), alSym("notc"), 2}},
								[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_call"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_args"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_arg"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_intarg"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_farg"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_farg2"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_larg"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_lman"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_out"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_oelf"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_ohex"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_jit"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_gcsz"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_gcth"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_bench"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_rinit"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_rstep"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_rrep"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_tsep"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_sfile"}}, 2},
											16,
										},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w2s_cstr_eq",
										alSym("ap"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_f_s"}}, 2},
											16,
										},
									},
									0,
								},
							},
							[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 2}},
							[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("av_exec"),
					0,
					[]any{
						alSym("+"),
						[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_self_exe"}}, 2},
						16,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("av_exec"),
					8,
					[]any{
						alSym("+"),
						[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_worker_flag"}}, 2},
						16,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("notc"), 3},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("av_exec"),
							16,
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_notc_flag"}}, 2},
								16,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("av_exec"),
							24,
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_strict_flag"}}, 2},
								16,
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("av_exec"), 32, 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("notc"), 1},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("av_exec"),
								16,
								[]any{
									alSym("+"),
									[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_notc_flag"}}, 2},
									16,
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("av_exec"), 24, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("notc"), 2},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("av_exec"),
									16,
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_iso_strict_flag"}}, 2},
										16,
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("av_exec"), 24, 0},
							},
							[]any{alSym("store"), alSym("i64"), alSym("av_exec"), 16, 0},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ev_exec"), 0, 0},
				[]any{
					alSym("sys-void"),
					alSym("execve"),
					[]any{alSym("load"), alSym("i64"), alSym("av_exec"), 0},
					[]any{alSym("ptr->i64"), alSym("av_exec")},
					[]any{alSym("ptr->i64"), alSym("ev_exec")},
				},
				[]any{alSym("sys-void"), alSym("exit_group"), 127},
			},
		},
	}
}

// First three body expressions of the parent coordinator's (let ((deadline ...)) ...) block:
// write encoded request length + payload, then read the 4-byte reply length prefix.
// local
func xaAirRtW2sIsoJitSbParentIo() any {
	return []any{
		[]any{
			alSym("store"),
			alSym("i32"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ipc_buf"), 20}},
			0,
			[]any{alSym("trunc"), alSym("i32"), alSym("enc_len")},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("wrc"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_w2s_iso_write_timed",
						alSym("p0_wr"),
						[]any{alSym("+"), alSym("ipc_buf"), 20},
						[]any{alSym("+"), alSym("enc_len"), 4},
						alSym("deadline"),
					},
				},
			},
			[]any{alSym("sys-void"), alSym("close"), alSym("p0_wr")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("wrc"), -2},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("close"), alSym("p1_rd")},
					[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
					[]any{alSym("call-void"), "rt_w2s_iso_wait_reap", alSym("pid")},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
					[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_timeout"}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("wrc"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("close"), alSym("p1_rd")},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
					[]any{alSym("tailcall"), "rt_w2s_iso_reap_err", alSym("pid")},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("rrc"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_w2s_iso_read_timed",
						alSym("p1_rd"),
						[]any{alSym("+"), alSym("ipc_buf"), 20},
						4,
						alSym("deadline"),
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("rrc"), -2},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("close"), alSym("p1_rd")},
					[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
					[]any{alSym("call-void"), "rt_w2s_iso_wait_reap", alSym("pid")},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
					[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_timeout"}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("rrc"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("close"), alSym("p1_rd")},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
					[]any{alSym("tailcall"), "rt_w2s_iso_reap_err", alSym("pid")},
				},
			},
		},
	}
}

// Fourth (final) body expression of the parent coordinator's (let ((deadline ...)) ...) block:
// read reply payload, validate the wire packet, decode, and classify ok/err tag.
// local
func xaAirRtW2sIsoJitSbParentDecode() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("rep_len"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ipc_buf"), 20}},
						0,
					},
				},
			},
			[]any{
				alSym("rep_cap"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("mb"), 4096},
					4096,
					[]any{alSym("if"), []any{alSym(">"), alSym("mb"), 4194304}, 4194304, alSym("mb")},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("<"), alSym("rep_len"), 1},
				[]any{alSym("u>"), alSym("rep_len"), alSym("rep_cap")},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("close"), alSym("p1_rd")},
				[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
				[]any{alSym("call-void"), "rt_w2s_iso_wait_reap", alSym("pid")},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
				[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_inv_rep"}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("rrc2"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_w2s_iso_read_timed",
						alSym("p1_rd"),
						[]any{alSym("+"), alSym("ipc_buf"), 24},
						alSym("rep_len"),
						alSym("deadline"),
					},
				},
			},
			[]any{alSym("sys-void"), alSym("close"), alSym("p1_rd")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("rrc2"), -2},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
					[]any{alSym("call-void"), "rt_w2s_iso_wait_reap", alSym("pid")},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
					[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_timeout"}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("rrc2"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
					[]any{alSym("tailcall"), "rt_w2s_iso_reap_err", alSym("pid")},
				},
			},
		},
		[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
		[]any{alSym("call-void"), "rt_w2s_iso_wait_reap", alSym("pid")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("bgt"), alSym("ptr"), []any{alSym("alloca"), 24}},
				[]any{alSym("nb0"), alSym("i64"), []any{alSym("shr"), alSym("mb"), 3}},
				[]any{
					alSym("nb1"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("nb0"), 512},
						512,
						[]any{alSym("if"), []any{alSym(">"), alSym("nb0"), 262144}, 262144, alSym("nb0")},
					},
				},
				[]any{alSym("mb0"), alSym("i64"), []any{alSym("shr"), alSym("mb"), 8}},
				[]any{
					alSym("mb1"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("mb0"), 64},
						64,
						[]any{alSym("if"), []any{alSym(">"), alSym("mb0"), 65536}, 65536, alSym("mb0")},
					},
				},
				[]any{alSym("rbuf"), alSym("i64"), []any{alSym("+"), alSym("ipc_buf"), 24}},
				[]any{alSym("rend"), alSym("i64"), []any{alSym("+"), alSym("rbuf"), alSym("rep_len")}},
			},
			[]any{alSym("store"), alSym("i64"), alSym("bgt"), 0, 1024},
			[]any{alSym("store"), alSym("i64"), alSym("bgt"), 8, alSym("nb1")},
			[]any{alSym("store"), alSym("i64"), alSym("bgt"), 16, alSym("mb1")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("call"),
						"rt_w2p_validate_wire",
						alSym("rbuf"),
						alSym("rend"),
						0,
						[]any{alSym("ptr->i64"), alSym("bgt")},
					},
					alSym("rend"),
				},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
					[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_inv_rep"}},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				[]any{alSym("ok_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
				0,
				alSym("ipc_buf"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
				0,
				4198400,
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rep"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_w2s_iso_decode_from",
							[]any{alSym("+"), alSym("ipc_buf"), 24},
							alSym("rep_len"),
							alSym("ok_i"),
						},
					},
					[]any{
						alSym("ok"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok_i")}, 0},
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
				[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ok"), 0},
					[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_inv_rep"}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("rep")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
						[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_mal_rep"}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("rw"), 5}}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("rp"), 0}, 248},
									104,
								},
								[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("rp"), 8}, 2},
							},
							[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_mal_rep"}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tag_v"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 16}},
								[]any{
									alSym("ok_sym"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_intern_buf",
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_ok"}}, 2},
											16,
										},
										2,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("val->i64"), alSym("tag_v")},
									[]any{alSym("val->i64"), alSym("ok_sym")},
								},
								[]any{alSym("ret"), alSym("rep")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("rp2"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rep")}, 5}},
									},
									[]any{alSym("tag2"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp2"), 16}},
									[]any{
										alSym("err_sym"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_intern_buf",
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_err"}}, 2},
												16,
											},
											3,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("val->i64"), alSym("tag2")},
										[]any{alSym("val->i64"), alSym("err_sym")},
									},
									[]any{alSym("ret"), alSym("rep")},
								},
							},
							[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_mal_rep"}},
						},
					},
				},
			},
		},
	}
}

// Parent coordinator block (let ((deadline ...)) ...) assembled from the I/O prelude and
// the reply decode tail. Byte-identical to the pre-split single-let form.
// local
func xaAirRtW2sIsoJitSbParent() any {
	return append(
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("deadline"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("call"), "rt_w2s_iso_now_ms"}, alSym("tmo_ms")},
				},
			},
		},
		xaAirRtW2sIsoJitSbParentIo(),
		[]any{xaAirRtW2sIsoJitSbParentDecode()},
	)
}

// Part 04 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_b_xa_jit_sandbox_isolated.
// Assembled via list/cons/append over 4 same-shard helpers (child branch, parent I/O prelude, parent
// decode tail, and the parent (let ((deadline ...)) ...) wrapper); the emitted (routine ...) s-expression
// is byte-identical to the pre-split form so wire/seccomp semantics and syscall numbers are preserved.
// local
func xaAirRtW2sIsoPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_xa_jit_sandbox_isolated",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("sb"), 2}, []any{alSym("=="), alSym("sb"), 1}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_sb_cap_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("!="), alSym("argc"), 6}, []any{alSym("!="), alSym("argc"), 7}},
				[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_arity"}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
					[]any{
						alSym("forms"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 0, 8, 0},
					},
					[]any{
						alSym("fn_name"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 1, 8, 0},
					},
					[]any{
						alSym("fn_args"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 2, 8, 0},
					},
					[]any{
						alSym("caps"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 3, 8, 0},
					},
					[]any{
						alSym("mem_v"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 4, 8, 0},
					},
					[]any{
						alSym("steps_v"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 5, 8, 0},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("forms")}},
						[]any{alSym("ftg"), alSym("i64"), []any{alSym("and"), alSym("fw"), 7}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("fw"), 7}, []any{alSym("!="), alSym("ftg"), 1}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("ftg"), 2},
								[]any{
									alSym("u>"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("fw"), 2}},
										8,
									},
									1048576,
								},
							},
							[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_forms"}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("fnw"), alSym("i64"), []any{alSym("val->i64"), alSym("fn_name")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fnw"), 7}, 2},
						[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_fn"}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("fno"), alSym("i64"), []any{alSym("-"), alSym("fnw"), 2}},
							[]any{
								alSym("fnlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fno")}, 8},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("fnlen"), 1}, []any{alSym(">"), alSym("fnlen"), 255}},
							[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_fn"}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("fnlen")},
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
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fno"), 16}},
											alSym("i"),
										},
									},
									0,
								},
								[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_fn"}},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("aw"), alSym("i64"), []any{alSym("val->i64"), alSym("fn_args")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("aw"), 7},
							[]any{alSym("!="), []any{alSym("and"), alSym("aw"), 7}, 1},
						},
						[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_args"}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cw"), alSym("i64"), []any{alSym("val->i64"), alSym("caps")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cw"), 7},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("cw"), 7}, 2},
								[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_caps"}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("co"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("cw"), 2}}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("co"), 8}, 4},
										[]any{
											alSym("!="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("co"), 16}},
											1701736302,
										},
									},
									[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_caps"}},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("mem_v")}},
						[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("steps_v")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 0},
						},
						[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_limits"}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("mb"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
							[]any{alSym("ms"), alSym("i64"), []any{alSym("sar"), alSym("sw"), 3}},
							[]any{alSym("tmo_ms"), alSym("i64"), 5000},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("mb"), 1},
								[]any{alSym(">"), alSym("mb"), 67108864},
								[]any{alSym("<"), alSym("ms"), 1},
								[]any{alSym(">"), alSym("ms"), 1000000000},
							},
							[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_limits"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("argc"), 7},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("tw"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 6, 8, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
									[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_limits"}},
								},
								[]any{alSym("set!"), alSym("tmo_ms"), []any{alSym("sar"), alSym("tw"), 3}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("tmo_ms"), 1},
										[]any{alSym(">"), alSym("tmo_ms"), 60000},
									},
									[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_limits"}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("req_p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 56}},
								[]any{alSym("req_pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("req_p")}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("req_pp"), 0, 14440},
							[]any{alSym("store"), alSym("i64"), alSym("req_pp"), 8, 5},
							[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 0, 8, 16, alSym("forms")},
							[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 1, 8, 16, alSym("fn_name")},
							[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 2, 8, 16, alSym("fn_args")},
							[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 3, 8, 16, alSym("mem_v")},
							[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 4, 8, 16, alSym("steps_v")},
							[]any{
								alSym("call-void"),
								"rt_ext_bytes_prescan_no_host",
								[]any{alSym("val->i64"), alSym("fn_args")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("req"),
										alSym("val"),
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("req_p"), 5}},
									},
									[]any{
										alSym("ipc_buf"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, 4198400, 3, 34, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<="), alSym("ipc_buf"), 0},
										[]any{alSym("u>"), alSym("ipc_buf"), -4096},
									},
									[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_enc"}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("enc_len"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_w2s_iso_encode_into",
												alSym("req"),
												[]any{alSym("+"), alSym("ipc_buf"), 24},
												4194304,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("<="), alSym("enc_len"), 0},
											[]any{alSym("u>"), alSym("enc_len"), 4194304},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
											[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_enc"}},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("p0"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
											[]any{alSym("p1"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), []any{alSym("sys"), alSym("pipe2"), alSym("p0"), 524288}, 0},
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
												[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_pipe"}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), []any{alSym("sys"), alSym("pipe2"), alSym("p1"), 524288}, 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("sys-void"),
													alSym("close"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p0")}, 0},
													},
												},
												[]any{
													alSym("sys-void"),
													alSym("close"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p0")}, 4},
													},
												},
												[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
												[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_pipe"}},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("p0_rd"),
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p0")}, 0},
													},
												},
												[]any{
													alSym("p0_wr"),
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p0")}, 4},
													},
												},
												[]any{
													alSym("p1_rd"),
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 0},
													},
												},
												[]any{
													alSym("p1_wr"),
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p1")}, 4},
													},
												},
												[]any{alSym("pid"), alSym("i64"), []any{alSym("sys"), alSym("clone"), 17, 0, 0, 0, 0}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("pid"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("close"), alSym("p0_rd")},
													[]any{alSym("sys-void"), alSym("close"), alSym("p0_wr")},
													[]any{alSym("sys-void"), alSym("close"), alSym("p1_rd")},
													[]any{alSym("sys-void"), alSym("close"), alSym("p1_wr")},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("ipc_buf"), 4198400},
													[]any{alSym("tailcall"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_fork"}},
												},
											},
											xaAirRtW2sIsoJitSbChild(),
											[]any{alSym("sys-void"), alSym("close"), alSym("p0_rd")},
											[]any{alSym("sys-void"), alSym("close"), alSym("p1_wr")},
											xaAirRtW2sIsoJitSbParent(),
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

// Part 05 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: iso_set_rlimit, iso_prctl.
// local
func xaAirRtW2sIsoPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_iso_set_rlimit",
			[]any{[]any{alSym("res"), alSym("i64")}, []any{alSym("lim_in"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rl"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("rl_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("rl")}},
					[]any{alSym("lim"), alSym("i64"), alSym("lim_in")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("sys"), alSym("prlimit64"), 0, alSym("res"), 0, alSym("rl_i")},
						0,
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hmax"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rl"), 8}}},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("hmax"), alSym("lim")},
							[]any{alSym("set!"), alSym("lim"), alSym("hmax")},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("rl"), 0, alSym("lim")},
				[]any{alSym("store"), alSym("i64"), alSym("rl"), 8, alSym("lim")},
				[]any{
					alSym("if"),
					[]any{alSym("<"), []any{alSym("sys"), alSym("prlimit64"), 0, alSym("res"), alSym("rl_i"), 0}, 0},
					[]any{alSym("sys-void"), alSym("exit_group"), 125},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_iso_prctl",
			[]any{[]any{alSym("opt"), alSym("i64")}, []any{alSym("a2"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<"), []any{alSym("sys"), alSym("prctl"), alSym("opt"), alSym("a2"), 0, 0, 0}, 0},
				[]any{alSym("sys-void"), alSym("exit_group"), 124},
			},
		},
	}
}

// Part 06 of the iso routine bundle assembled by xa-air-rt-w2s-iso-routines: rt_sandbox_worker_main.
// local
func xaAirRtW2sIsoPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_sandbox_worker_main",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_w2s_iso_set_rlimit", 4, 0},
			[]any{alSym("call-void"), "rt_w2s_iso_set_rlimit", 1, 0},
			[]any{alSym("call-void"), "rt_w2s_iso_set_rlimit", 6, 0},
			[]any{alSym("call-void"), "rt_w2s_iso_set_rlimit", 7, 4},
			[]any{alSym("call-void"), "rt_w2s_iso_set_rlimit", 0, 60},
			[]any{alSym("call-void"), "rt_w2s_iso_set_rlimit", 9, 536870912},
			[]any{alSym("call-void"), "rt_w2s_iso_prctl", 1, 9},
			[]any{alSym("call-void"), "rt_w2s_iso_prctl", 4, 0},
			[]any{alSym("call-void"), "rt_w2s_iso_prctl", 38, 1},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bpf_buf"), alSym("ptr"), []any{alSym("alloca"), 512}},
					[]any{
						alSym("n_insns"),
						alSym("i64"),
						[]any{alSym("call"), "rt_build_seccomp_bpf", alSym("bpf_buf"), []any{alSym("arch-id")}},
					},
					[]any{alSym("prog"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("prog"),
					0,
					[]any{alSym("trunc"), alSym("i16"), alSym("n_insns")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("prog"),
					8,
					[]any{alSym("ptr->i64"), alSym("bpf_buf")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("sys"), alSym("seccomp"), 1, 0, []any{alSym("ptr->i64"), alSym("prog")}},
						0,
					},
					[]any{alSym("sys-void"), alSym("exit_group"), 123},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ipc_buf"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, 4198400, 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("ipc_buf"), 0},
						[]any{alSym("u>"), alSym("ipc_buf"), -4096},
					},
					[]any{alSym("sys-void"), alSym("exit_group"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_w2s_iso_read_exact", 0, []any{alSym("+"), alSym("ipc_buf"), 20}, 4},
						0,
					},
					[]any{alSym("sys-void"), alSym("exit_group"), 1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("req_len"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ipc_buf"), 20}},
									0,
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("req_len"), 1},
							[]any{alSym("u>"), alSym("req_len"), 4194304},
						},
						[]any{alSym("sys-void"), alSym("exit_group"), 1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_w2s_iso_read_exact",
								0,
								[]any{alSym("+"), alSym("ipc_buf"), 24},
								alSym("req_len"),
							},
							0,
						},
						[]any{alSym("sys-void"), alSym("exit_group"), 1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ok_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("req"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_w2s_iso_decode_from",
									[]any{alSym("+"), alSym("ipc_buf"), 24},
									alSym("req_len"),
									alSym("ok_i"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok_i")}, 0},
								0,
							},
							[]any{alSym("sys-void"), alSym("exit_group"), 1},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("req")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
								[]any{alSym("sys-void"), alSym("exit_group"), 1},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("rw"), 5}}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("rp"), 0}, 248},
											104,
										},
										[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("rp"), 8}, 5},
									},
									[]any{alSym("sys-void"), alSym("exit_group"), 1},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("forms"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 16}},
										[]any{alSym("fn_name"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 24}},
										[]any{alSym("fn_args"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 32}},
										[]any{alSym("mem_v"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 40}},
										[]any{alSym("mem_v_orig"), alSym("val"), alSym("mem_v")},
										[]any{alSym("steps_v"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 48}},
										[]any{alSym("rep"), alSym("val"), []any{nil}},
										[]any{alSym("parse_err"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("forms")}, 7}, 2},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("fo"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("forms")}, 2}},
												},
												[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("mem_v")}},
												[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("steps_v")}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("u>"), []any{alSym("load"), alSym("i64"), alSym("fo"), 8}, 1048576},
													[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 0},
													[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 0},
												},
												[]any{alSym("sys-void"), alSym("exit_group"), 1},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("mb"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
													[]any{alSym("ms"), alSym("i64"), []any{alSym("sar"), alSym("sw"), 3}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("<"), alSym("mb"), 1},
														[]any{alSym(">"), alSym("mb"), 67108864},
														[]any{alSym("<"), alSym("ms"), 1},
														[]any{alSym(">"), alSym("ms"), 1000000000},
													},
													[]any{alSym("sys-void"), alSym("exit_group"), 1},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("pav"), alSym("ptr"), []any{alSym("alloca"), 8}},
														[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
														[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
														[]any{alSym("cur_hl"), alSym("i64"), []any{alSym("hl-get")}},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
														0,
														alSym("cur_hp"),
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
														0,
														alSym("cur_hl"),
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
														0,
														0,
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 424}},
														0,
														0,
													},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("end_mb"), alSym("i64"), []any{alSym("+"), alSym("cur_hp"), alSym("mb")}}},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("u>="), alSym("end_mb"), alSym("cur_hp")},
																[]any{alSym("u<"), alSym("end_mb"), alSym("cur_hl")},
															},
															[]any{alSym("hl-set"), alSym("end_mb")},
														},
													},
													[]any{alSym("store"), alSym("val"), alSym("pav"), 0, alSym("forms")},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("pres"),
																alSym("val"),
																[]any{
																	alSym("call-rt"),
																	"rt_jit_invoke_tramp",
																	[]any{alSym("sym-addr"), "rt_parse_lisp"},
																	1,
																	[]any{alSym("ptr->i64"), alSym("pav")},
																	2,
																	alSym("ms"),
																	alSym("mb"),
																	0,
																},
															},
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
														[]any{
															alSym("let*"),
															[]any{
																[]any{
																	alSym("prp"),
																	alSym("ptr"),
																	[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pres")}, 5}},
																},
																[]any{alSym("ptag"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("prp"), 16}},
																[]any{alSym("pval"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("prp"), 24}},
																[]any{
																	alSym("ok_sym"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_intern_buf",
																		[]any{
																			alSym("+"),
																			[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_ok"}}, 2},
																			16,
																		},
																		2,
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{
																	alSym("=="),
																	[]any{alSym("val->i64"), alSym("ptag")},
																	[]any{alSym("val->i64"), alSym("ok_sym")},
																},
																[]any{
																	alSym("let*"),
																	[]any{
																		[]any{
																			alSym("rem_ms"),
																			alSym("i64"),
																			[]any{
																				alSym("load"),
																				alSym("i64"),
																				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
																				0,
																			},
																		},
																		[]any{
																			alSym("rem_m"),
																			alSym("i64"),
																			[]any{
																				alSym("load"),
																				alSym("i64"),
																				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
																				0,
																			},
																		},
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
																		[]any{
																			alSym("oom_f"),
																			alSym("i64"),
																			[]any{
																				alSym("load"),
																				alSym("i64"),
																				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 424}},
																				0,
																			},
																		},
																		[]any{alSym("cur_hp2"), alSym("i64"), []any{alSym("hp-get")}},
																		[]any{
																			alSym("cur_used"),
																			alSym("i64"),
																			[]any{
																				alSym("if"),
																				[]any{alSym("u>"), alSym("cur_hp2"), alSym("sbhp")},
																				[]any{alSym("-"), alSym("cur_hp2"), alSym("sbhp")},
																				0,
																			},
																		},
																		[]any{
																			alSym("rem_mb"),
																			alSym("i64"),
																			[]any{
																				alSym("if"),
																				[]any{alSym("!="), alSym("oom_f"), 0},
																				0,
																				[]any{alSym("-"), alSym("rem_m"), alSym("cur_used")},
																			},
																		},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("<="), alSym("rem_mb"), 0},
																		[]any{
																			alSym("progn"),
																			[]any{
																				alSym("set!"),
																				alSym("rep"),
																				[]any{alSym("call"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_msg_sb_mem"}},
																			},
																			[]any{alSym("set!"), alSym("parse_err"), 1},
																		},
																		[]any{
																			alSym("if"),
																			[]any{alSym("<="), alSym("rem_ms"), 0},
																			[]any{
																				alSym("progn"),
																				[]any{
																					alSym("set!"),
																					alSym("rep"),
																					[]any{alSym("call"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_msg_sb_fuel"}},
																				},
																				[]any{alSym("set!"), alSym("parse_err"), 1},
																			},
																			[]any{
																				alSym("progn"),
																				[]any{
																					alSym("set!"),
																					alSym("mem_v"),
																					[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rem_mb"), 3}},
																				},
																				[]any{
																					alSym("set!"),
																					alSym("steps_v"),
																					[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rem_ms"), 3}},
																				},
																				[]any{alSym("set!"), alSym("forms"), alSym("pval")},
																			},
																		},
																	},
																},
																[]any{
																	alSym("progn"),
																	[]any{alSym("set!"), alSym("rep"), alSym("pres")},
																	[]any{alSym("set!"), alSym("parse_err"), 1},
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
										[]any{alSym("=="), alSym("parse_err"), 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("sba"), alSym("ptr"), []any{alSym("alloca"), 48}}},
											[]any{alSym("storex"), alSym("val"), alSym("sba"), 0, 8, 0, alSym("forms")},
											[]any{alSym("storex"), alSym("val"), alSym("sba"), 1, 8, 0, alSym("fn_name")},
											[]any{alSym("storex"), alSym("val"), alSym("sba"), 2, 8, 0, alSym("fn_args")},
											[]any{
												alSym("storex"),
												alSym("val"),
												alSym("sba"),
												3,
												8,
												0,
												[]any{alSym("data"), "rt_d_w2s_iso_none"},
											},
											[]any{alSym("storex"), alSym("val"), alSym("sba"), 4, 8, 0, alSym("mem_v")},
											[]any{alSym("storex"), alSym("val"), alSym("sba"), 5, 8, 0, alSym("steps_v")},
											[]any{alSym("set!"), alSym("rep"), []any{alSym("call"), "rt_w2s_sb_common", 6, alSym("sba"), 0}},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("mw_o"), alSym("i64"), []any{alSym("val->i64"), alSym("mem_v_orig")}},
											[]any{
												alSym("mb_o"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), alSym("mw_o"), 7}, 0},
													[]any{alSym("sar"), alSym("mw_o"), 3},
													4194304,
												},
											},
											[]any{
												alSym("rep_cap"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("<"), alSym("mb_o"), 4096},
													4096,
													[]any{alSym("if"), []any{alSym(">"), alSym("mb_o"), 4194304}, 4194304, alSym("mb_o")},
												},
											},
											[]any{
												alSym("rep_len"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w2s_iso_encode_into",
													alSym("rep"),
													[]any{alSym("+"), alSym("ipc_buf"), 24},
													alSym("rep_cap"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("<="), alSym("rep_len"), 0},
												[]any{alSym("u>"), alSym("rep_len"), alSym("rep_cap")},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("er"),
														alSym("val"),
														[]any{alSym("call"), "rt_w2s_iso_mk_err", []any{alSym("data"), "rt_d_w2s_iso_rep_big"}},
													},
												},
												[]any{
													alSym("set!"),
													alSym("rep_len"),
													[]any{
														alSym("call"),
														"rt_w2s_iso_encode_into",
														alSym("er"),
														[]any{alSym("+"), alSym("ipc_buf"), 24},
														4096,
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("<="), alSym("rep_len"), 0},
														[]any{alSym("u>"), alSym("rep_len"), 4096},
													},
													[]any{alSym("sys-void"), alSym("exit_group"), 1},
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ipc_buf"), 20}},
											0,
											[]any{alSym("trunc"), alSym("i32"), alSym("rep_len")},
										},
										[]any{
											alSym("call-void"),
											"rt_w2s_iso_write_all_chk",
											1,
											[]any{alSym("+"), alSym("ipc_buf"), 20},
											[]any{alSym("+"), alSym("rep_len"), 4},
										},
										[]any{alSym("sys-void"), alSym("exit_group"), 0},
										[]any{alSym("ret")},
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

// Returns Wave 2 Sandbox arch-aware seccomp-BPF filter builder, timed pipe IPC,
// fork/exec xa-jit-sandbox-isolated, rlimit/prctl lockdown, and the worker main.
func xaAirRtW2sIsoRoutines() any {
	return xaAirRtW2sConcat(
		[]any{
			xaAirRtW2sIsoPart01(),
			xaAirRtW2sIsoPart02(),
			xaAirRtW2sIsoPart03(),
			xaAirRtW2sIsoPart04(),
			xaAirRtW2sIsoPart05(),
			xaAirRtW2sIsoPart06(),
		},
	)
}

// Part 01 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_cstr_len .. rt_jit_lookup_sym.
// local
func xaAirRtW2sJitHelpersPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_cstr_len",
			[]any{[]any{alSym("p"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
				[]any{alSym("ret"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_cstr_eq",
			[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ca"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("a")}, alSym("i")},
								},
							},
							[]any{
								alSym("cb"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("b")}, alSym("i")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("ca"), alSym("cb")}, []any{alSym("ret"), 0}},
						[]any{alSym("if"), []any{alSym("=="), alSym("ca"), 0}, []any{alSym("ret"), 1}},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_str_has_nul",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
					},
					[]any{alSym("i"), alSym("i64"), 0},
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
								[]any{
									alSym("load"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 16}},
									alSym("i"),
								},
							},
							0,
						},
						[]any{alSym("ret"), 1},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_check_no_nul",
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_w2s_str_has_nul", alSym("s")}, 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1s_io_err"}, []any{alSym("ret")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_str_from_buf",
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
				[]any{[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}}},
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
			"rt_w2s_str_from_cstr",
			[]any{[]any{alSym("p"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_w2s_cstr_len", alSym("p")}}},
				[]any{alSym("tailcall"), "rt_w2s_str_from_buf", alSym("p"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_find_export",
			[]any{[]any{alSym("tbl"), alSym("i64")}, []any{alSym("name_cstr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tbl")}},
					[]any{alSym("name_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("name_cstr")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tbl"), 0},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cur"), 0}, 0},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("first"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("name_p"), 0}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("nm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cur"), 0}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("nm"), 0},
								[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("nm_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("nm")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										alSym("first"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("nm_p"), 0}},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("i"), alSym("i64"), 1}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("first"), 0},
											[]any{
												alSym("ret"),
												[]any{
													alSym("i64->val"),
													[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cur"), 8}, 4},
												},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("=="), 1, 1},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ch"),
														alSym("i64"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("nm_p"), alSym("i")}},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														alSym("ch"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), alSym("name_p"), alSym("i")},
														},
													},
													[]any{alSym("break")},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("ch"), 0},
													[]any{
														alSym("ret"),
														[]any{
															alSym("i64->val"),
															[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cur"), 8}, 4},
														},
													},
												},
												[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
											},
										},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("cur"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("cur")}, 24}},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jit_cache_cells",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("+"),
					[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_jit_cache"}}, 2},
					16,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_host_export_cached",
			[]any{[]any{alSym("cell"), alSym("i64")}, []any{alSym("name_cstr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slot"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("call"), "rt_w2s_jit_cache_cells"}, alSym("cell")},
					},
					[]any{
						alSym("c"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("c"), 0},
					[]any{alSym("ret"), []any{alSym("i64->val"), alSym("c")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("clo"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_find_export",
								[]any{alSym("sym-addr"), "xa_exports_table"},
								alSym("name_cstr"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("val->i64"), alSym("clo")}, 0},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("slot")},
							0,
							[]any{alSym("val->i64"), alSym("clo")},
						},
					},
					[]any{alSym("ret"), alSym("clo")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_jit_lookup_sym",
			[]any{[]any{alSym("symtab"), alSym("i64")}, []any{alSym("name_cstr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), alSym("symtab")}},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("nm"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w2s_cstr_eq", alSym("nm"), alSym("name_cstr")}, 0},
							[]any{
								alSym("ret"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 16}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Part 02 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_build_jit_symalist .. rt_w2s_unpack_chunks.
// local
func xaAirRtW2sJitHelpersPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_build_jit_symalist",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("static"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("slot"), alSym("i64"), []any{alSym("call"), "rt_w2s_jit_cache_cells"}},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("c"), 0},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("c")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("tailcall"), "rt_w2s_symalist_heap"},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_w2s_symalist_perm"}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("p"), 0},
								[]any{alSym("tailcall"), "rt_w2s_symalist_heap"},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0, 0, alSym("p")},
								[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), []any{alSym("i64->val"), alSym("p")}}},
								[]any{alSym("ret"), []any{alSym("i64->val"), alSym("old")}},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("tailcall"), "rt_w2s_symalist_heap"}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_symalist_perm",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("sym-addr"), "rt_jit_symtab"}},
					[]any{alSym("total"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						0,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w2s_cstr_len",
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("-"), alSym("n"), 1}, 67108863},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("set!"),
							alSym("total"),
							[]any{
								alSym("+"),
								alSym("total"),
								[]any{alSym("+"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 24}, -8}, 48},
							},
						},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 16}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("total"), 0}, []any{alSym("ret"), 7}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc_try", alSym("total")}},
						[]any{alSym("acc"), alSym("i64"), 7},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("p"), 0}, []any{alSym("ret"), 0}},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("sym-addr"), "rt_jit_symtab"}},
					[]any{
						alSym("while"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							0,
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nm"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
								[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_w2s_cstr_len", alSym("nm")}},
								[]any{alSym("sbytes"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 24}, -8}},
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
								[]any{alSym("pair"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("sbytes")}},
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pair")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("sp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("sbytes"), 8}, 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("sp"), 8, alSym("n")},
							[]any{alSym("store"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("sbytes"), 8}, 0},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
								[]any{alSym("i64->ptr"), alSym("nm")},
								alSym("n"),
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, []any{alSym("or"), alSym("p"), 2}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								16,
								[]any{
									alSym("shl"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									3,
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 6152},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, []any{alSym("or"), alSym("pair"), 1}},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 40, alSym("acc")},
							[]any{alSym("set!"), alSym("acc"), []any{alSym("or"), []any{alSym("+"), alSym("pair"), 24}, 1}},
							[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("pair"), 48}},
						},
						[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 16}},
					},
					[]any{alSym("ret"), alSym("acc")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_symalist_heap",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("acc"), alSym("val"), []any{nil}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("sym-addr"), "rt_jit_symtab"}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("nm"), 0}, []any{alSym("ret"), alSym("acc")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("addr"),
									alSym("val"),
									[]any{
										alSym("fix-word"),
										[]any{
											alSym("shl"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
											3,
										},
									},
								},
								[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_w2s_cstr_len", alSym("nm")}},
								[]any{alSym("sbytes"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 24}, -8}},
								[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{
									alSym("next"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("hp"), alSym("sbytes")}, 48},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u<="), []any{alSym("-"), alSym("n"), 1}, 67108863},
									[]any{alSym("u<="), alSym("next"), []any{alSym("hl-get")}},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}},
										[]any{alSym("pair"), alSym("i64"), []any{alSym("+"), alSym("hp"), alSym("sbytes")}},
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pair")}},
									},
									[]any{alSym("hp-set"), alSym("next")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("sp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("sbytes"), 8}, 16},
									},
									[]any{alSym("store"), alSym("i64"), alSym("sp"), 8, alSym("n")},
									[]any{alSym("store"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("sbytes"), 8}, 0},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("hp"), 16}},
										[]any{alSym("i64->ptr"), alSym("nm")},
										alSym("n"),
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("pp"),
										8,
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}},
									},
									[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("addr")},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 6152},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("pp"),
										32,
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("pair"), 1}},
									},
									[]any{alSym("store"), alSym("val"), alSym("pp"), 40, alSym("acc")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("pair"), 24}, 1}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("s"),
											alSym("val"),
											[]any{alSym("call"), "rt_w2s_str_from_buf", alSym("nm"), alSym("n")},
										},
										[]any{
											alSym("entry"),
											alSym("val"),
											[]any{alSym("call"), "rt_b_cons", alSym("s"), alSym("addr")},
										},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{alSym("call"), "rt_b_cons", alSym("entry"), alSym("acc")},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 16}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_apply_list",
			[]any{[]any{alSym("clo"), alSym("val")}, []any{alSym("args"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("clo")}, 7}, 4},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_notfn"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("tailcall"), "rt_w1s_apply", alSym("clo"), alSym("args"), 0, 0, 0},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_unpack_chunks",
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
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
									8,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
								16,
							},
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
											alSym("let*"),
											[]any{
												[]any{alSym("wide"), alSym("i64"), []any{alSym("and"), alSym("cnt"), 4}},
												[]any{alSym("mid"), alSym("i64"), []any{alSym("and"), alSym("cnt"), 2}},
												[]any{alSym("tail"), alSym("i64"), []any{alSym("+"), alSym("wide"), alSym("mid")}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("wide"), 0},
												[]any{
													alSym("store"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("p")},
													0,
													[]any{alSym("trunc"), alSym("i32"), alSym("v")},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("mid"), 0},
												[]any{
													alSym("store"),
													alSym("i16"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("wide")}},
													0,
													[]any{
														alSym("trunc"),
														alSym("i16"),
														[]any{alSym("shr"), alSym("v"), []any{alSym("shl"), alSym("wide"), 3}},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("cnt"), 1}, 0},
												[]any{
													alSym("store"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("tail")}},
													0,
													[]any{
														alSym("trunc"),
														alSym("i8"),
														[]any{alSym("shr"), alSym("v"), []any{alSym("shl"), alSym("tail"), 3}},
													},
												},
											},
											[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), alSym("cnt")}},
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
								[]any{alSym("ret"), -1},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("cur"), 7},
						[]any{alSym("!="), alSym("p"), alSym("dst_end")},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Part 03 of the jit-helpers routine bundle assembled by xa-air-rt-w2s-jit-helpers: rt_w2s_install_jit, rt_w2s_jit_mmap, rt_w2s_now_ns.
// local
func xaAirRtW2sJitHelpersPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_install_jit",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("pkg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64"), alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("pkg")}},
					[]any{alSym("fields"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 6},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("cur"), 7}, 1},
						[]any{alSym("ret"), 0, 0, 0, 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cell"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}}},
							[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cell"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
							[]any{alSym("ret"), 0, 0, 0, 0},
						},
						[]any{
							alSym("storex"),
							alSym("i64"),
							alSym("fields"),
							alSym("i"),
							8,
							0,
							[]any{alSym("sar"), alSym("w"), 3},
						},
						[]any{alSym("set!"), alSym("cur"), []any{alSym("load"), alSym("i64"), alSym("cell"), 16}},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("cur"), 7}, 1},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
								16,
							},
							7,
						},
					},
					[]any{alSym("ret"), 0, 0, 0, 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("total"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fields"), 0}},
						[]any{alSym("code"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fields"), 8}},
						[]any{alSym("entry"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fields"), 16}},
						[]any{alSym("exports"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fields"), 24}},
						[]any{alSym("roots_lo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fields"), 32}},
						[]any{alSym("roots_hi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fields"), 40}},
						[]any{
							alSym("align_mask"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 65535, 4095},
						},
						[]any{alSym("data_lo"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("code")}},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("total")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<="), alSym("code"), 0},
							[]any{alSym("u>"), alSym("code"), 33488896},
							[]any{alSym("u>"), alSym("total"), 33554344},
							[]any{alSym("u>"), alSym("code"), alSym("total")},
							[]any{alSym("!="), []any{alSym("and"), alSym("code"), alSym("align_mask")}, 0},
							[]any{alSym("u>="), []any{alSym("-"), alSym("entry"), alSym("base")}, alSym("code")},
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("arch-id")}, 1},
								[]any{alSym("!="), []any{alSym("and"), alSym("entry"), 3}, 0},
							},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("exports"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("exports"), alSym("data_lo")},
									[]any{alSym("u>"), alSym("exports"), alSym("end")},
									[]any{alSym("u<"), []any{alSym("-"), alSym("end"), alSym("exports")}, 24},
									[]any{alSym("!="), []any{alSym("and"), alSym("exports"), 7}, 0},
								},
							},
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("roots_lo"), 0},
									[]any{alSym("!="), alSym("roots_hi"), 0},
								},
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("roots_lo"), alSym("data_lo")},
									[]any{alSym("u>"), alSym("roots_lo"), alSym("roots_hi")},
									[]any{alSym("u>"), alSym("roots_hi"), alSym("end")},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("or"), alSym("roots_lo"), alSym("roots_hi")}, 7},
										0,
									},
								},
							},
						},
						[]any{alSym("ret"), 0, 0, 0, 0},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("darwin"),
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("mj"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("base")}, 33554344},
									},
									[]any{
										alSym("chunks"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
											8,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("mj"), 0},
										[]any{alSym("u<"), alSym("code"), 33488896},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("sys"),
												alSym("mmap"),
												[]any{alSym("+"), alSym("base"), alSym("code")},
												[]any{alSym("-"), 33488896, alSym("code")},
												3,
												50,
												-1,
												0,
											},
											[]any{alSym("+"), alSym("base"), alSym("code")},
										},
										[]any{alSym("ret"), 0, 0, 0, 0},
									},
								},
								[]any{alSym("call-void"), "rt_pal_jit_write_protect", 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("urc"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w2s_unpack_chunks", alSym("base"), alSym("chunks"), alSym("end")},
										},
									},
									[]any{alSym("call-void"), "rt_pal_jit_write_protect", 0},
									[]any{alSym("if"), []any{alSym("!="), alSym("urc"), 0}, []any{alSym("ret"), 0, 0, 0, 0}},
								},
								[]any{alSym("call-void"), "rt_pal_jit_icache_invalidate", alSym("base"), alSym("code")},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mj"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("base"), alSym("code"), 5}, 0},
										[]any{alSym("ret"), 0, 0, 0, 0},
									},
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("base")},
								33554344,
								alSym("total"),
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("chunks"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
											8,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("call"), "rt_w2s_unpack_chunks", alSym("base"), alSym("chunks"), alSym("end")},
										0,
									},
									[]any{alSym("ret"), 0, 0, 0, 0},
								},
							},
							[]any{alSym("icache-flush"), alSym("base"), alSym("code")},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("base"), alSym("code"), 5}, 0},
								[]any{alSym("ret"), 0, 0, 0, 0},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("base")},
						33554408,
						alSym("roots_lo"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("base")},
						33554416,
						alSym("roots_hi"),
					},
					[]any{alSym("ret"), alSym("entry"), alSym("exports"), alSym("roots_lo"), alSym("roots_hi")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jit_mmap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("darwin"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("mj"), alSym("i64"), []any{alSym("call"), "rt_pal_jit_alloc", 33554432}}},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym(">"), alSym("mj"), 0}, []any{alSym("u<="), alSym("mj"), -4096}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("sys"),
											alSym("mmap"),
											[]any{alSym("+"), alSym("mj"), 33488896},
											65536,
											3,
											50,
											-1,
											0,
										},
										[]any{alSym("+"), alSym("mj"), 33488896},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mj")}, 33554344, 1},
										[]any{alSym("ret"), alSym("mj")},
									},
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("mj"), 33554432},
							},
						},
					},
				},
				[]any{alSym("portable")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("arch-id")}, 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 33554432, 3, 98, -1, 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym(">"), alSym("m"), 0}, []any{alSym("u<="), alSym("m"), -4096}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<="), alSym("m"), 1515870975},
								[]any{alSym("u>"), []any{alSym("+"), alSym("m"), 33554432}, 1515870720},
							},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), 33554432},
							[]any{alSym("ret"), alSym("m")},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("m2"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 33554432, 3, 34, -1, 0}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("m2"), 0}, []any{alSym("u>"), alSym("m2"), -4096}},
					[]any{alSym("ret"), -1},
				},
				[]any{alSym("ret"), alSym("m2")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_now_ns",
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
				[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("sec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ts"), 0}},
						[]any{alSym("nsec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ts"), 8}},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("+"), []any{alSym("*"), alSym("sec"), 1000000000}, alSym("nsec")},
					},
				},
			},
		},
	}
}

// Returns Wave 2 Sandbox JIT export/symbol-table lookup, NUL-safe string builders,
// code-chunk unpacking, W^X mmap helpers, and monotonic timestamp utilities.
func xaAirRtW2sJitHelpers() any {
	return xaAirRtW2sConcat([]any{xaAirRtW2sJitHelpersPart01(), xaAirRtW2sJitHelpersPart02(), xaAirRtW2sJitHelpersPart03()})
}

// Part 01 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_acquire, jit_release, freeze_chain_roots/gc, cli_freeze.
// local
func xaAirRtW2sPoolPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_jit_acquire",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("static"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("cells"), alSym("i64"), []any{alSym("call"), "rt_w2s_jit_cache_cells"}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 2},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("cells"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("i"), 3}}},
									},
									[]any{
										alSym("r"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("r"), 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, alSym("r"), 0},
										[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), alSym("r")}},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("tailcall"), "rt_w2s_jit_mmap"},
					},
				},
				[]any{alSym("portable"), []any{alSym("tailcall"), "rt_w2s_jit_mmap"}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jit_release",
			[]any{[]any{alSym("base"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("static"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("base")}, 33554344},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("ext"), 1048576},
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("ext"), 0},
									[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("base"), alSym("ext"), 3}, 0},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("base"), 33554432},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("ext"), 0},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("base")}, 0, alSym("ext")},
						},
						[]any{
							alSym("memset"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), 33554344}},
							0,
							88,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cells"), alSym("i64"), []any{alSym("call"), "rt_w2s_jit_cache_cells"}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), 2},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("cells"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("i"), 3}}},
										},
										0,
										0,
										alSym("base"),
									},
									[]any{alSym("if"), alSym("ok"), []any{alSym("ret")}},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("base"), 33554432},
					},
				},
				[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("base"), 33554432}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_freeze_chain_roots",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("node"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 400}},
							0,
						},
					},
					[]any{alSym("changed"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("node"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554408}},
									0,
								},
							},
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554416}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cur"), 0},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), alSym("cur"), alSym("hi")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("v"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
										},
										[]any{alSym("fv"), alSym("i64"), []any{alSym("call"), "rt_w1s_freeze_val", alSym("v")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("fv"), alSym("v")},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("fv")},
											[]any{alSym("set!"), alSym("changed"), 1},
										},
									},
								},
								[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 8}},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("node"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554424}},
							0,
						},
					},
				},
				[]any{alSym("ret"), alSym("changed")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_freeze_chain_gc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sb"), alSym("i64"), []any{alSym("call"), "rt_w2s_freeze_enter"}},
					[]any{alSym("gc"), alSym("i64"), []any{alSym("call"), "rt_w2s_freeze_chain_roots"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("gc"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("is-major"), 1},
						[]any{alSym("call-void"), "rt_gc_entry"},
					},
				},
				[]any{alSym("call-void"), "rt_w2s_freeze_leave", alSym("sb"), alSym("gc")},
				[]any{alSym("ret"), alSym("gc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_cli_freeze",
			[]any{[]any{alSym("late"), alSym("i64")}},
			alSym("->"),
			nil,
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
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("node"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 400}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("node"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554352}},
							0,
						},
						2,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sb"), alSym("i64"), []any{alSym("call"), "rt_w2s_freeze_enter"}},
						[]any{alSym("moved"), alSym("i64"), []any{alSym("call"), "rt_w2s_freeze_chain_roots"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("moved"), 0}, []any{alSym("!="), alSym("late"), 0}},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("is-major"), 1},
							[]any{alSym("call-void"), "rt_gc_entry"},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("moved"), 0}, []any{alSym("=="), alSym("late"), 0}},
						[]any{alSym("call-void"), "rt_w1s_fwd_all_roots"},
					},
					[]any{
						alSym("tailcall"),
						"rt_w2s_freeze_leave",
						alSym("sb"),
						[]any{alSym("if"), []any{alSym("=="), alSym("late"), 0}, 0, alSym("moved")},
					},
				},
			},
		},
	}
}

// Part 02 of the pool routine bundle assembled by xa-air-rt-w2s-pool-routines: jit_init_freeze, freeze_enter, freeze_leave.
// local
func xaAirRtW2sPoolPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_jit_init_freeze",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w2s_cli_freeze", 0},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_freeze_enter",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("sb"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("slim"), alSym("i64"), []any{alSym("tc-load"), alSym("stack-limit")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("slim"), 0},
							[]any{alSym("u<="), []any{alSym("-"), []any{alSym("fp-get")}, 16384}, alSym("slim")},
						},
						[]any{alSym("call-void"), "rt_sb_stack_err"},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("tc_p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
							},
							[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("sbhp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 408}},
							[]any{
								alSym("used"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("cur_hp"), alSym("sbhp")},
									[]any{alSym("-"), alSym("cur_hp"), alSym("sbhp")},
									0,
								},
							},
							[]any{alSym("mlft"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 336}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("tc_p"),
							336,
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("used"), alSym("mlft")},
								0,
								[]any{alSym("-"), alSym("mlft"), alSym("used")},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 408, alSym("cur_hp")},
						[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 416, alSym("cur_hp")},
					},
				},
				[]any{alSym("tc-store"), alSym("sandbox"), 0},
				[]any{alSym("ret"), alSym("sb")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_freeze_leave",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("gc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("sb"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("=="), alSym("sb"), 2}, []any{alSym("!="), alSym("gc"), 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("tc_p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
						},
						[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("cur_hl"), alSym("i64"), []any{alSym("hl-get")}},
						[]any{alSym("mlft"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 336}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 368, alSym("cur_hl")},
					[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 408, alSym("cur_hp")},
					[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 416, alSym("cur_hp")},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("mlft"), []any{alSym("-"), alSym("cur_hl"), alSym("cur_hp")}},
						[]any{alSym("hl-set"), []any{alSym("+"), alSym("cur_hp"), alSym("mlft")}},
					},
				},
			},
			[]any{alSym("tc-store"), alSym("sandbox"), alSym("sb")},
		},
	}
}

// Returns the Wave 2 Sandbox region cache (rt_w2s_jit_acquire / rt_w2s_jit_release) and the
// JIT-unit constant freeze hooks (rt_w2s_freeze_chain_roots, rt_w2s_freeze_chain_gc, rt_w2s_cli_freeze, rt_w2s_jit_init_freeze).
func xaAirRtW2sPoolRoutines() any {
	return xaAirRtW2sConcat([]any{xaAirRtW2sPoolPart01(), xaAirRtW2sPoolPart02()})
}

// Returns the soft main-nursery huge-page routines: the soft young space of a program that stays small keeps 4 KiB
// pages instead of faulting a partly used 2 MiB page past the hinted boundary of the main nursery reservation.
func xaAirRtW2sNurseryThpRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_nursery_soft_init",
			[]any{
				[]any{alSym("base"), alSym("i64")},
				[]any{alSym("nb"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{alSym("+"), alSym("nb"), []any{alSym("call"), "rt_w1s_nursery_soft0", alSym("nsz")}},
					},
					[]any{
						alSym("thp"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("base"), 4194303}, -2097152},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<="), alSym("e"), alSym("thp")},
						[]any{alSym("u>="), alSym("e"), []any{alSym("+"), alSym("nb"), alSym("nsz")}},
					},
					[]any{alSym("ret"), alSym("e")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("thp"), []any{alSym("+"), alSym("nb"), 65536}},
					[]any{alSym("ret"), alSym("thp")},
				},
				[]any{
					alSym("call-void"),
					"rt_w2s_thp_advise",
					[]any{alSym("and"), []any{alSym("+"), alSym("nb"), 2097151}, -2097152},
					[]any{alSym("and"), []any{alSym("+"), alSym("e"), 2097151}, -2097152},
					15,
				},
				[]any{alSym("ret"), alSym("e")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_thp_advise",
			[]any{
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
				[]any{alSym("advice"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tcb"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<"), alSym("lo"), alSym("hi")},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 122888}},
										0,
									},
									0,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 123000}},
										0,
									},
									0,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_opt_sbworker"}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("sys-void"),
								alSym("madvise"),
								alSym("lo"),
								[]any{alSym("-"), alSym("hi"), alSym("lo")},
								alSym("advice"),
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Returns the static quote image prefault routines that a program's `xa-qs-prefault-ir` / `xa_qs_chk` stubs call.
func xaAirRtW2sQsPrefaultRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_qs_prefault",
			[]any{
				[]any{alSym("pf"), alSym("i64")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_opt_sbworker"}},
							0,
						},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_w1s_env_flag1", []any{alSym("data"), "rt_d_w1s_env_noprefault"}, 18},
						0,
					},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 176}},
				0,
				1,
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_base"}},
							0,
						},
					},
					[]any{
						alSym("re"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_end"}},
							0,
						},
					},
					[]any{alSym("start"), alSym("i64"), []any{alSym("+"), alSym("rb"), 524288}},
					[]any{
						alSym("e0"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								alSym("rb"),
								[]any{alSym("call"), "rt_w1s_nursery_soft0", []any{alSym("tc-load"), alSym("nursery-size")}},
							},
							1048576,
						},
					},
					[]any{
						alSym("e1"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("u<"), alSym("e0"), alSym("re")}, alSym("e0"), alSym("re")},
					},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), []any{alSym("+"), alSym("start"), 67108864}, alSym("e1")},
							[]any{alSym("+"), alSym("start"), 67108864},
							alSym("e1"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("rb"), 0},
						[]any{alSym("u<"), alSym("start"), alSym("end")},
						[]any{alSym("=="), []any{alSym("call"), "rt_w1s_init_code_span"}, 0},
					},
					[]any{alSym("call-void"), "rt_w1s_helper_spawn", 1, alSym("start"), alSym("end")},
				},
			},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pf")}, 0, 1},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_w1s_compile_run_p"}, 0},
				[]any{alSym("call-void"), "rt_w2s_qs_pf_kick", alSym("pf"), alSym("lo"), alSym("hi")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_qs_pf_kick",
			[]any{
				[]any{alSym("pf"), alSym("i64")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pf")}, 0},
						1,
					},
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
					[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pf")}, 0, 1, 2},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("old"), 1},
						[]any{alSym("call-void"), "rt_w1s_helper_spawn", 1, alSym("lo"), alSym("hi")},
					},
				},
			},
			[]any{alSym("ret")},
		},
	}
}

// Public export concatenating all Wave 2 Sandbox Alien-S v2 routine groups for AIR runtime assembly.
// Groups guard, jev, and sb live in xa_air_rt_w2_sb_iso.aln; the rest live here.
func xaAirRtW2sRoutines() any {
	return xaAirRtW2sConcatRev(
		reverse(
			[]any{
				xaAirRtW2sGuardRoutines(),
				xaAirRtW2sJitHelpers(),
				xaAirRtW2sJevRoutines(),
				xaAirRtW2sSbRoutines(),
				xaAirRtW2sIsoCodecRoutines(),
				xaAirRtW2sIsoRoutines(),
				xaAirRtW2sPoolRoutines(),
				xaAirRtW2sNurseryThpRoutines(),
				xaAirRtW2sQsPrefaultRoutines(),
			},
		),
		nil,
	)
}

