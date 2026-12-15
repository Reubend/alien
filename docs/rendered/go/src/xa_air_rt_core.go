// [Alien pure view (go) | 27 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Returns M4a core portable runtime static (data ...) forms: formatting tokens, type names, and error messages.
func xaAirRtCoreData() any {
	return []any{
		[]any{alSym("data"), "rt_d_err_pfx", "string", "LispError: "},
		[]any{alSym("data"), "rt_d_bt_hdr", "string", "Backtrace:\n"},
		[]any{alSym("data"), "rt_d_bt_at", "string", "  at "},
		[]any{alSym("data"), "rt_d_nl", "string", "\n"},
		[]any{alSym("data"), "rt_d_sp", "string", " "},
		[]any{alSym("data"), "rt_d_dot", "string", " . "},
		[]any{alSym("data"), "rt_d_lparen", "string", "("},
		[]any{alSym("data"), "rt_d_rparen", "string", ")"},
		[]any{alSym("data"), "rt_d_vec_open", "string", "#("},
		[]any{alSym("data"), "rt_d_nil", "string", "nil"},
		[]any{alSym("data"), "rt_d_t", "string", "t"},
		[]any{
			alSym("data"),
			"rt_d_sym_t_obj",
			"raw",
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
			},
		},
		[]any{alSym("data"), "rt_d_empty", "string", ""},
		[]any{alSym("data"), "rt_d_quote", "string", "\""},
		[]any{alSym("data"), "rt_d_esc_q", "string", "\\\""},
		[]any{alSym("data"), "rt_d_esc_bs", "string", "\\\\"},
		[]any{alSym("data"), "rt_d_clo_str", "string", "#<fn>"},
		[]any{alSym("data"), "rt_d_f64_str", "string", "#<f64>"},
		[]any{alSym("data"), "rt_d_big_str", "string", "#<bigint>"},
		[]any{alSym("data"), "rt_d_obj_str", "string", "#<obj>"},
		[]any{alSym("data"), "rt_d_msg_pair", "string", "Expected pair\n"},
		[]any{alSym("data"), "rt_d_msg_not_num", "string", "Expected integer\n"},
		[]any{alSym("data"), "rt_d_msg_not_str", "string", "Expected string\n"},
		[]any{alSym("data"), "rt_d_msg_not_vec", "string", "Expected vector\n"},
		[]any{alSym("data"), "rt_d_msg_div_zero", "string", "Division by zero\n"},
		[]any{alSym("data"), "rt_d_msg_oob", "string", "Index out of bounds\n"},
		[]any{
			alSym("data"),
			"rt_d_msg_str_big",
			"string",
			"String length limit exceeded (limit 67108864 bytes)\n",
		},
		[]any{alSym("data"), "rt_d_msg_arity", "string", "Arity mismatch\n"},
		[]any{alSym("data"), "rt_d_msg_notfn", "string", "Not callable\n"},
		[]any{
			alSym("data"),
			"rt_d_msg_gc_oom",
			"string",
			"Out of memory: heap size limit exceeded or cannot map more heap\n",
		},
		[]any{alSym("data"), "rt_d_msg_stk_ovf", "string", "Stack overflow\n"},
		[]any{alSym("data"), "rt_d_msg_append_arg", "string", "append expects lists, got "},
		[]any{alSym("data"), "rt_d_type_nil", "string", "nil"},
		[]any{alSym("data"), "rt_d_type_int", "string", "integer"},
		[]any{alSym("data"), "rt_d_type_pair", "string", "pair"},
		[]any{alSym("data"), "rt_d_type_str", "string", "string"},
		[]any{alSym("data"), "rt_d_type_sym", "string", "symbol"},
		[]any{alSym("data"), "rt_d_type_fn", "string", "function"},
		[]any{alSym("data"), "rt_d_type_obj", "string", "object"},
		[]any{alSym("data"), "rt_d_type_vec", "string", "vec"},
		[]any{alSym("data"), "rt_d_type_f32v", "string", "f32-vec"},
		[]any{alSym("data"), "rt_d_type_i64v", "string", "i64-vec"},
		[]any{alSym("data"), "rt_d_type_map", "string", "map"},
		[]any{alSym("data"), "rt_d_type_i32v", "string", "i32-vec"},
		[]any{alSym("data"), "rt_d_type_slice", "string", "slice"},
		[]any{alSym("data"), "rt_d_type_strbuf", "string", "strbuf"},
		[]any{alSym("data"), "rt_d_type_eb", "string", "ext-bytes"},
		[]any{alSym("data"), "rt_d_type_mb", "string", "mut-bytes"},
		[]any{alSym("data"), "rt_d_type_f64", "string", "f64"},
		[]any{alSym("data"), "rt_d_type_u8v", "string", "u8-vec"},
		[]any{alSym("data"), "rt_d_type_f64v", "string", "f64-vec"},
		[]any{alSym("data"), "rt_d_type_pid", "string", "pid"},
		[]any{alSym("data"), "rt_d_type_struct", "string", "struct"},
		[]any{alSym("data"), "rt_d_msg_user", "string", "Runtime error"},
		[]any{alSym("data"), "rt_d_msg_error", "string", "error"},
		[]any{alSym("data"), "rt_d_msg_type", "string", "Runtime type error\n"},
		[]any{
			alSym("data"),
			"rt_d_msg_i64raw_ovf",
			"string",
			"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_msg_i64ovf",
			"string",
			"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n",
		},
		[]any{alSym("data"), "rt_d_msg_i64ty_pair", "string", "Type error: expected i64, got pair\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_str", "string", "Type error: expected i64, got string\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_sym", "string", "Type error: expected i64, got symbol\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_fn", "string", "Type error: expected i64, got function\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_vec", "string", "Type error: expected i64, got vec\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_f32v", "string", "Type error: expected i64, got f32-vec\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_i64v", "string", "Type error: expected i64, got i64-vec\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_map", "string", "Type error: expected i64, got map\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_i32v", "string", "Type error: expected i64, got i32-vec\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_slice", "string", "Type error: expected i64, got slice\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_f64", "string", "Type error: expected i64, got f64\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_u8v", "string", "Type error: expected i64, got u8-vec\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_f64v", "string", "Type error: expected i64, got f64-vec\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_pid", "string", "Type error: expected i64, got pid\n"},
		[]any{
			alSym("data"),
			"rt_d_msg_i64ty_struct",
			"string",
			"Type error: expected i64, got struct\n",
		},
		[]any{alSym("data"), "rt_d_msg_i64ty_obj", "string", "Type error: expected i64, got object\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_nil", "string", "Type error: expected i64, got nil\n"},
		[]any{alSym("data"), "rt_d_msg_i64ty_int", "string", "Type error: expected i64, got integer\n"},
		[]any{alSym("data"), "rt_d_ar_pfx", "string", "Arity mismatch: "},
		[]any{alSym("data"), "rt_d_ar_expects", "string", " expects "},
		[]any{alSym("data"), "rt_d_ar_arg", "string", " argument"},
		[]any{alSym("data"), "rt_d_ar_s", "string", "s"},
		[]any{alSym("data"), "rt_d_ar_got", "string", ", got "},
		[]any{alSym("data"), "rt_d_msg_sb_cap", "string", "Capability violation"},
		[]any{alSym("data"), "rt_d_msg_fuel", "string", "Sandbox fuel exhausted"},
		[]any{alSym("data"), "rt_d_msg_catch_depth", "string", "Catch-return nesting depth exceeded"},
		[]any{alSym("data"), "rt_d_efs_sapp", "string", "string-append expects strings, got "},
		[]any{alSym("data"), "rt_d_ef_len", "string", "len expects str, vec, map, slice, or list, got "},
		[]any{
			alSym("data"),
			"rt_d_ef_at",
			"string",
			"at expects str, list, vec, typed vec, or slice, got ",
		},
		[]any{
			alSym("data"),
			"rt_d_ef_put",
			"string",
			"put expects vec, typed vec, f64-vec, or map, got ",
		},
		[]any{alSym("data"), "rt_d_ef_int", "string", "int expects integer, str, or f64, got "},
		[]any{alSym("data"), "rt_d_ef_sym", "string", "sym expects str, sym, or slice, got "},
		[]any{alSym("data"), "rt_d_ef_vref", "string", "vec-ref expects vec, got "},
		[]any{alSym("data"), "rt_d_ef_vset", "string", "vec-set expects vec, got "},
		[]any{alSym("data"), "rt_d_ef_f64", "string", "expected an f64 value, got "},
		[]any{alSym("data"), "rt_d_ef_f64v", "string", "f64-vec operation expects an f64-vec, got "},
		[]any{alSym("data"), "rt_d_ef_f32v", "string", "f32-vec operation expects an f32-vec, got "},
		[]any{alSym("data"), "rt_d_ef_i32v", "string", "i32-vec operation expects an i32-vec, got "},
		[]any{alSym("data"), "rt_d_ef_u8v", "string", "u8-vec operation expects a u8-vec, got "},
		[]any{alSym("data"), "rt_d_ef_i64v", "string", "i64-vec operation expects an i64-vec, got "},
		[]any{
			alSym("data"),
			"rt_d_ef_aplist",
			"string",
			"apply expects a proper list as its last argument, got ",
		},
		[]any{
			alSym("data"),
			"rt_d_ef_vsz1",
			"string",
			"Vector size out of range (valid sizes are 0 to ",
		},
		[]any{alSym("data"), "rt_d_ef_vsz2", "string", " elements)\n"},
		[]any{
			alSym("data"),
			"rt_d_ef_vsz_33m",
			"string",
			"Vector size out of range (valid sizes are 0 to 33554432 elements)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_ef_vsz_134m",
			"string",
			"Vector size out of range (valid sizes are 0 to 134217724 elements)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_ef_vsz_268m",
			"string",
			"Vector size out of range (valid sizes are 0 to 268435456 elements)\n",
		},
		[]any{alSym("data"), "rt_d_prof_hdr", "string", "PROFILE_TOP:\n"},
		[]any{alSym("data"), "rt_d_prof_at", "string", "  at "},
		[]any{alSym("data"), "rt_d_prof_calls", "string", " calls="},
		[]any{alSym("data"), "rt_d_prof_cyc", "string", " cycles="},
		[]any{alSym("data"), "rt_d_profj_hdr", "string", "{\"profile\":["},
		[]any{alSym("data"), "rt_d_profj_fn", "string", "{\"fn\":\""},
		[]any{alSym("data"), "rt_d_profj_calls", "string", "\",\"calls\":"},
		[]any{alSym("data"), "rt_d_profj_cyc", "string", ",\"cycles\":"},
		[]any{alSym("data"), "rt_d_profj_rbrace", "string", "}"},
		[]any{alSym("data"), "rt_d_profj_comma", "string", ","},
		[]any{alSym("data"), "rt_d_profj_end", "string", "]}\n"},
		[]any{alSym("data"), "rt_d_profj_esc_q", "string", "\\\""},
		[]any{alSym("data"), "rt_d_profj_esc_bs", "string", "\\\\"},
		[]any{alSym("data"), "rt_d_profj_ufffd", "string", "\\ufffd"},
		[]any{alSym("data"), "rt_d_env_profjson", "string", "ALIEN_PROFILE_JSON="},
		[]any{alSym("data"), "rt_d_env_gcstats", "string", "ALIEN_GC_STATS="},
		[]any{alSym("data"), "rt_d_env_noavx2", "string", "ALIEN_NO_AVX2="},
	}
}

// Core I/O and error-trap routines rt_write_all through rt_fatal_str (part 1 of 4 of xa-air-rt-core-io-err-routines).
// local
func xaAirRtCoreIoErrPart1() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_write_all",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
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
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -4},
							[]any{alSym("continue")},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("rc"), 0},
								[]any{alSym("break")},
								[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_write_cstr",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			nil,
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
					[]any{alSym("buf"), alSym("i64"), []any{alSym("+"), alSym("obj"), 16}},
				},
				[]any{alSym("call-void"), "rt_write_all", alSym("fd"), alSym("buf"), alSym("slen")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_write_raw_cstr",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("p"), alSym("i64")}},
			alSym("->"),
			nil,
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
				[]any{alSym("call-void"), "rt_write_all", alSym("fd"), alSym("p"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_bt_scan_tbl",
			[]any{
				[]any{alSym("ret_addr"), alSym("i64")},
				[]any{alSym("tbl"), alSym("i64")},
				[]any{alSym("end_addr"), alSym("i64")},
				[]any{alSym("best"), alSym("ptr")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("tbl"), 0},
					[]any{alSym("u>="), alSym("ret_addr"), alSym("end_addr")},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("best_start"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("best"), 0}},
					[]any{alSym("best_name"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("best"), 8}},
					[]any{alSym("cur"), alSym("i64"), alSym("tbl")},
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
								alSym("name"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{
								alSym("clo"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("clo"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("fn_start"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("clo")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u<"), alSym("fn_start"), alSym("ret_addr")},
										[]any{alSym("u>"), alSym("fn_start"), alSym("best_start")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("best_start"), alSym("fn_start")},
										[]any{alSym("set!"), alSym("best_name"), alSym("name")},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("bar_va"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("bar_va"), 0},
										[]any{alSym("u<"), alSym("bar_va"), alSym("ret_addr")},
										[]any{alSym("u>"), alSym("bar_va"), alSym("best_start")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("best_start"), alSym("bar_va")},
										[]any{alSym("set!"), alSym("best_name"), 0},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 24}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("best"), 0, alSym("best_start")},
				[]any{alSym("store"), alSym("i64"), alSym("best"), 8, alSym("best_name")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_bt_scan_tbl2",
			[]any{
				[]any{alSym("ret_addr"), alSym("i64")},
				[]any{alSym("tbl"), alSym("i64")},
				[]any{alSym("end_addr"), alSym("i64")},
				[]any{alSym("best"), alSym("ptr")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("tbl"), 0},
					[]any{alSym("u>="), alSym("ret_addr"), alSym("end_addr")},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("best_start"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("best"), 0}},
					[]any{alSym("best_name"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("best"), 8}},
					[]any{alSym("cur"), alSym("i64"), alSym("tbl")},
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
								alSym("name"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{
								alSym("fn_start"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("fn_start"), 0},
								[]any{alSym("u<"), alSym("fn_start"), alSym("ret_addr")},
								[]any{alSym("u>"), alSym("fn_start"), alSym("best_start")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("best_start"), alSym("fn_start")},
								[]any{
									alSym("set!"),
									alSym("best_name"),
									[]any{alSym("if"), []any{alSym("=="), alSym("name"), 1}, 0, alSym("name")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 16}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("best"), 0, alSym("best_start")},
				[]any{alSym("store"), alSym("i64"), alSym("best"), 8, alSym("best_name")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_bt_scan_any",
			[]any{
				[]any{alSym("ret_addr"), alSym("i64")},
				[]any{alSym("tbl"), alSym("i64")},
				[]any{alSym("end_addr"), alSym("i64")},
				[]any{alSym("best"), alSym("ptr")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("tbl"), 0},
					[]any{alSym("u>="), alSym("ret_addr"), alSym("end_addr")},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), alSym("tbl")}},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						0,
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 24}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("magic"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("magic"), 1112817987},
						[]any{
							alSym("tailcall"),
							"rt_bt_scan_tbl2",
							alSym("ret_addr"),
							[]any{alSym("+"), alSym("cur"), 24},
							alSym("end_addr"),
							alSym("best"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("magic"), 1112817986},
							[]any{
								alSym("tailcall"),
								"rt_bt_scan_tbl",
								alSym("ret_addr"),
								[]any{alSym("+"), alSym("cur"), 24},
								alSym("end_addr"),
								alSym("best"),
							},
							[]any{
								alSym("tailcall"),
								"rt_bt_scan_tbl",
								alSym("ret_addr"),
								alSym("tbl"),
								alSym("end_addr"),
								alSym("best"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_print_backtrace",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fp"), alSym("i64"), []any{alSym("fp-get")}},
					[]any{alSym("depth"), alSym("i64"), 0},
					[]any{alSym("printed"), alSym("i64"), 0},
					[]any{alSym("steps"), alSym("i64"), 0},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("aot_exp"), alSym("i64"), []any{alSym("sym-addr"), "xa_exports_table"}},
					[]any{alSym("aot_end"), alSym("i64"), []any{alSym("sym-addr"), "xa_init_program"}},
					[]any{alSym("best"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("u>="), alSym("fp"), 4096},
						[]any{alSym("=="), []any{alSym("and"), alSym("fp"), 7}, 0},
						[]any{alSym("<"), alSym("depth"), 24},
						[]any{alSym("<"), alSym("steps"), 4096},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ret_addr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 8},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("best"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("best"), 8, 0},
						[]any{
							alSym("call-void"),
							"rt_bt_scan_any",
							alSym("ret_addr"),
							alSym("aot_exp"),
							alSym("aot_end"),
							alSym("best"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("tc"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("jit_exp"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
											0,
										},
									},
									[]any{
										alSym("jit_end"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("jit_exp"), 0},
									[]any{
										alSym("call-void"),
										"rt_bt_scan_any",
										alSym("ret_addr"),
										alSym("jit_exp"),
										alSym("jit_end"),
										alSym("best"),
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("name"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("best"), 8}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("name"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("printed"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("printed"), 1},
											[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_bt_hdr"}},
										},
									},
									[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_bt_at"}},
									[]any{alSym("call-void"), "rt_write_raw_cstr", 2, alSym("name")},
									[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_nl"}},
									[]any{alSym("set!"), alSym("depth"), []any{alSym("+"), alSym("depth"), 1}},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("prev_fp"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u<="), alSym("prev_fp"), alSym("fp")},
									[]any{alSym("u>"), []any{alSym("-"), alSym("prev_fp"), alSym("fp")}, 16777216},
									[]any{alSym("!="), []any{alSym("and"), alSym("prev_fp"), 7}, 0},
								},
								[]any{alSym("break")},
							},
							[]any{alSym("set!"), alSym("fp"), alSym("prev_fp")},
							[]any{alSym("set!"), alSym("steps"), []any{alSym("+"), alSym("steps"), 1}},
						},
					},
				},
				[]any{alSym("ret"), alSym("printed")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fatal_nl",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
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
									[]any{alSym("i64->ptr"), alSym("obj")},
									[]any{alSym("+"), 15, alSym("n")},
								},
							},
							10,
						},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_nl"}},
			},
		},
	}
}

// Core I/O and error-trap routines rt_restore_heap_regs and rt_fatal_str (part 1b of xa-air-rt-core-io-err-routines).
// local
func xaAirRtCoreIoErrPart1b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_restore_heap_regs",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("aarch64"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("sb_fp"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("tc"), 0},
										[]any{
											alSym("!="),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
												0,
											},
											0,
										},
									},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 344}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("ct"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("tc"), 0},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 208}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("ct_fp"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("ct"), 4096},
										[]any{alSym("=="), []any{alSym("and"), alSym("ct"), 7}, 0},
									},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ct")}, 8},
									0,
								},
							},
							[]any{alSym("cur_fp"), alSym("i64"), []any{alSym("fp-get")}},
							[]any{alSym("child_fp"), alSym("i64"), 0},
							[]any{
								alSym("stop0"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u>"), alSym("sb_fp"), alSym("cur_fp")}, alSym("sb_fp"), 0},
							},
							[]any{
								alSym("stop_fp"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>"), alSym("ct_fp"), alSym("cur_fp")},
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("stop0"), 0},
											[]any{alSym("u<"), alSym("ct_fp"), alSym("stop0")},
										},
									},
									alSym("ct_fp"),
									alSym("stop0"),
								},
							},
							[]any{alSym("steps"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("cur_fp"), 4096},
								[]any{alSym("=="), []any{alSym("and"), alSym("cur_fp"), 7}, 0},
								[]any{alSym("<"), alSym("steps"), 65536},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("stop_fp"), 0},
									[]any{alSym("u<"), alSym("cur_fp"), alSym("stop_fp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hdr"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur_fp"), 8}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("shr"), alSym("hdr"), 8}, 5921370},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("q12"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("hdr"), 4}, 15}},
											[]any{alSym("q13"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 15}},
											[]any{
												alSym("q12_ok"),
												alSym("b1"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("q12"), 0},
													[]any{alSym("and"), []any{alSym(">="), alSym("q12"), 2}, []any{alSym("<="), alSym("q12"), 6}},
												},
											},
											[]any{
												alSym("q13_ok"),
												alSym("b1"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("q13"), 0},
													[]any{alSym("and"), []any{alSym(">="), alSym("q13"), 2}, []any{alSym("<="), alSym("q13"), 6}},
												},
											},
											[]any{
												alSym("max_q"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym(">"), alSym("q12"), alSym("q13")}, alSym("q12"), alSym("q13")},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												alSym("q12_ok"),
												alSym("q13_ok"),
												[]any{alSym("or"), []any{alSym("!="), alSym("q12"), 0}, []any{alSym("!="), alSym("q13"), 0}},
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("q12"), 0},
													[]any{alSym("!="), alSym("q12"), alSym("q13")},
												},
												[]any{alSym("!="), alSym("child_fp"), 0},
												[]any{
													alSym("u>="),
													[]any{alSym("-"), alSym("cur_fp"), alSym("child_fp")},
													[]any{alSym("+"), []any{alSym("shl"), alSym("max_q"), 3}, 8},
												},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur_fp"), 8}},
													0,
													0,
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("q12"), 0},
													[]any{
														alSym("hp-set"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{
																alSym("i64->ptr"),
																[]any{alSym("-"), alSym("cur_fp"), []any{alSym("shl"), alSym("q12"), 3}},
															},
															0,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("q13"), 0},
													[]any{
														alSym("hl-set"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{
																alSym("i64->ptr"),
																[]any{alSym("-"), alSym("cur_fp"), []any{alSym("shl"), alSym("q13"), 3}},
															},
															0,
														},
													},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("prev_fp"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_fp")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<="), alSym("prev_fp"), alSym("cur_fp")},
										[]any{alSym("u>"), []any{alSym("-"), alSym("prev_fp"), alSym("cur_fp")}, 16777216},
										[]any{alSym("!="), []any{alSym("and"), alSym("prev_fp"), 7}, 0},
									},
									[]any{alSym("break")},
								},
								[]any{alSym("set!"), alSym("child_fp"), alSym("cur_fp")},
								[]any{alSym("set!"), alSym("cur_fp"), alSym("prev_fp")},
								[]any{alSym("set!"), alSym("steps"), []any{alSym("+"), alSym("steps"), 1}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fatal_str",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_restore_heap_regs"},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
			[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("msg")},
			[]any{alSym("call-void"), "rt_fatal_nl", alSym("msg")},
			[]any{alSym("call-void"), "rt_print_backtrace"},
			[]any{alSym("sys-void"), alSym("exit_group"), 1},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_fatal_str_plain",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_restore_heap_regs"},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
			[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("msg")},
			[]any{alSym("call-void"), "rt_fatal_nl", alSym("msg")},
			[]any{alSym("call-void"), "rt_print_backtrace"},
			[]any{alSym("sys-void"), alSym("exit_group"), 1},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_freeze_noop",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_cli_noop_id",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), alSym("x")},
		},
		[]any{
			alSym("routine"),
			"rt_apply_list_zero",
			[]any{[]any{alSym("clo"), alSym("val")}, []any{alSym("args"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("val->i64"), alSym("args")}, 7},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_arity"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("tailcall"), "rt_call_clo", alSym("clo"), 0, 0},
		},
		[]any{
			alSym("routine"),
			"rt_intern_t_only",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sym_t_obj"}}},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 8216},
				[]any{alSym("store"), alSym("val"), alSym("p"), 8, []any{alSym("data"), "rt_d_t"}},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 16, 0},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 24, 0},
				[]any{
					alSym("ret"),
					[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("ptr->i64"), alSym("p")}, 3}},
				},
			},
		},
	}
}

// Core I/O and error-trap routines rt_type_name through rt_err_i64raw_ovf (part 2 of 4 of xa-air-rt-core-io-err-routines).
// local
func xaAirRtCoreIoErrPart2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_type_name",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("word"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tag"), alSym("i64"), []any{alSym("and"), alSym("word"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tag"), 0}, []any{alSym("=="), alSym("tag"), 6}},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_int"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tag"), 1},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_pair"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tag"), 2},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_str"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tag"), 3},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_sym"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tag"), 4},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_fn"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tag"), 5},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("word"), 4096},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_obj"}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("kind"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("word"), 5}},
											0,
										},
										248,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 104},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_vec"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 88},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_f32v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 136},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_i64v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 168},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_map"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 184},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_i32v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 200},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_slice"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 208},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_strbuf"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 64},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_eb"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 96},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_mb"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 216},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_f64"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 248},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_u8v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 56},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_f64v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("kind"), 72},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_pid"}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("kind"), 120},
									[]any{alSym("=="), alSym("kind"), 152},
								},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_struct"}},
							},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_obj"}},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_nil"}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_err_pair",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_pair"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_pair_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_pair"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_err_not_num",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_not_num"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_not_str",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_not_str"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_not_vec",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_not_vec"}},
		},
		[]any{
			alSym("routine"),
			"rt_div_zero",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_div_zero"}},
		},
		[]any{
			alSym("routine"),
			"rt_prim_oob",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_oob"}},
		},
		[]any{
			alSym("routine"),
			"rt_prim_oob_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_prim_oob"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_err_str_big",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_str_big"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_str_big_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_str_big"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_err_arity",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_arity"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_notfn",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_notfn"}},
		},
		[]any{
			alSym("routine"),
			"rt_gc_oom",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_gc_oom"}},
		},
		[]any{
			alSym("routine"),
			"rt_sb_stack_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_stk_ovf"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_user",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_user"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_type",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_type"}},
		},
		[]any{
			alSym("routine"),
			"rt_err_type_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_type"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_err_not_str_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_not_str"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_err_not_num_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_err_i64raw_ovf",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_i64raw_ovf"}},
		},
	}
}

// Core I/O and error-trap routines rt_err_i64_msg through rt_clo_name (part 3 of 4 of xa-air-rt-core-io-err-routines).
// local
func xaAirRtCoreIoErrPart3() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_err_i64_msg",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ovf"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_int"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 1},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_pair"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_str"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 3},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_sym"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 4},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_fn"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("w"), 4096},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_obj"}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sub"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											0,
										},
										248,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_vec"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 88},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_f32v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 136},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_i64v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 168},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_map"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 184},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_i32v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 200},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_slice"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 96},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_type_mb"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 216},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_f64"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 248},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_u8v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 56},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_f64v"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 72},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_pid"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_struct"}},
							},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_obj"}},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_nil"}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_err_i64_val",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("call"), "rt_err_i64_msg", alSym("w")}},
		},
		[]any{
			alSym("routine"),
			"rt_sb_cap_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_sb_cap"}},
		},
		[]any{
			alSym("routine"),
			"rt_sandbox_fuel_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_fuel"}},
		},
		[]any{
			alSym("routine"),
			"rt_sb_charge",
			[]any{[]any{alSym("cost"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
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
							[]any{
								alSym("cur"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("cur"), alSym("cost")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
									0,
									-1,
								},
								[]any{alSym("call-void"), "rt_sandbox_fuel_err"},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
							0,
							[]any{alSym("-"), alSym("cur"), alSym("cost")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_err_catch_depth",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_catch_depth"}},
		},
		[]any{
			alSym("routine"),
			"rt_rem_slot",
			[]any{[]any{alSym("slot_addr"), alSym("i64")}, []any{alSym("vw"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_arena_unwind_to",
			[]any{[]any{alSym("fp"), alSym("i64")}, []any{alSym("cb"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_val_to_i64",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{alSym("ret"), []any{alSym("sar"), alSym("w"), 3}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_val_to_raw_i64",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_val_to_i64", alSym("x")},
		},
		[]any{
			alSym("routine"),
			"rt_i64_to_val",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("shl"), alSym("x"), 3}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("sar"), alSym("s"), 3}, alSym("x")},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_i64raw_ovf"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), alSym("s")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_err_expects",
			[]any{[]any{alSym("pfx"), alSym("val")}, []any{alSym("w"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_restore_heap_regs"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("pfx")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 2},
						[]any{alSym("u<"), alSym("pw"), 4096},
					},
					[]any{alSym("tailcall"), "rt_err_type"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("pw"), 2}},
								0,
							},
						},
						[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pw"), 6}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 255}, 16},
							[]any{alSym("!="), []any{alSym("and"), alSym("totb"), 7}, 0},
							[]any{alSym("u>"), alSym("slen"), 256},
							[]any{alSym("u<"), alSym("totb"), []any{alSym("+"), alSym("slen"), 16}},
						},
						[]any{alSym("tailcall"), "rt_err_type"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ty"),
								alSym("val"),
								[]any{alSym("call"), "rt_type_name", []any{alSym("i64->val"), alSym("w")}},
							},
							[]any{
								alSym("m1"),
								alSym("val"),
								[]any{alSym("call"), "rt_str_append2", alSym("pfx"), alSym("ty")},
							},
							[]any{
								alSym("m2"),
								alSym("val"),
								[]any{alSym("call"), "rt_str_append2", alSym("m1"), []any{alSym("data"), "rt_d_nl"}},
							},
						},
						[]any{alSym("tailcall"), "rt_fatal_str", alSym("m2")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_clo_name_in_table",
			[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("tbl"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), alSym("tbl")}},
				[]any{alSym("if"), []any{alSym("=="), alSym("cur"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						0,
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
								4,
							},
							alSym("w"),
						},
						[]any{
							alSym("ret"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 24}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_clo_name",
			[]any{[]any{alSym("clo"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("clo")}},
					[]any{
						alSym("name"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_clo_name_in_table",
							alSym("w"),
							[]any{alSym("sym-addr"), "xa_exports_table"},
						},
					},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("name"), 0}, []any{alSym("!="), alSym("tc"), 0}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("name"),
							[]any{
								alSym("call"),
								"rt_clo_name_in_table",
								alSym("w"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
									0,
								},
							},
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
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
										0,
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("and"), []any{alSym("=="), alSym("name"), 0}, []any{alSym("!="), alSym("node"), 0}},
								[]any{
									alSym("set!"),
									alSym("name"),
									[]any{
										alSym("call"),
										"rt_clo_name_in_table",
										alSym("w"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554376}},
											0,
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
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nm"), alSym("val"), []any{alSym("data"), "rt_d_type_fn"}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("name"), 0},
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
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name")}, alSym("n")},
									},
									0,
								},
								[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("n"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("nm"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
									[]any{
										alSym("memcpy"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nm")}, 2}, 16},
										},
										[]any{alSym("i64->ptr"), alSym("name")},
										alSym("n"),
									},
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("nm")},
				},
			},
		},
	}
}

// Core I/O and error-trap routines rt_core_fmt_u64 through rt_err_len_type (part 4 of 4 of xa-air-rt-core-io-err-routines).
// local
func xaAirRtCoreIoErrPart4() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_core_fmt_u64",
			[]any{[]any{alSym("u"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("buf_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
					[]any{alSym("i"), alSym("i64"), 24},
					[]any{alSym("v"), alSym("i64"), alSym("u")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("v"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("i"), 23},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("buf_i")},
							23,
							[]any{alSym("trunc"), alSym("i8"), 48},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("v"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("q"), alSym("i64"), []any{alSym("udiv"), alSym("v"), 10}},
								[]any{alSym("r"), alSym("i64"), []any{alSym("urem"), alSym("v"), 10}},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("buf_i")},
								alSym("i"),
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), 48, alSym("r")}},
							},
							[]any{alSym("set!"), alSym("v"), alSym("q")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("n"), alSym("i64"), []any{alSym("-"), 24, alSym("i")}},
						[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
					},
					[]any{
						alSym("memcpy"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
						},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf_i"), alSym("i")}},
						alSym("n"),
					},
					[]any{alSym("ret"), alSym("s")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_err_arity_clo",
			[]any{[]any{alSym("clo"), alSym("val")}, []any{alSym("got"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_restore_heap_regs"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("clo")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 4},
						[]any{alSym("u<"), alSym("w"), 4096},
						[]any{alSym("u>"), alSym("got"), 1030},
					},
					[]any{alSym("tailcall"), "rt_err_arity"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 4}},
								0,
							},
						},
						[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
						[]any{
							alSym("ar"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), 12}},
								0,
							},
						},
						[]any{
							alSym("nenv"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), 20}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 255}, 32},
							[]any{alSym("!="), []any{alSym("and"), alSym("totb"), 7}, 0},
							[]any{alSym("u>"), alSym("ar"), 1030},
							[]any{
								alSym("not"),
								[]any{
									alSym("or"),
									[]any{alSym("and"), []any{alSym("=="), alSym("totb"), 32}, []any{alSym("=="), alSym("nenv"), 0}},
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("totb"), 40},
										[]any{alSym("u<="), alSym("nenv"), 67108864},
										[]any{alSym("=="), alSym("totb"), []any{alSym("+"), 40, []any{alSym("shl"), alSym("nenv"), 3}}},
									},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_err_arity"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nm"), alSym("val"), []any{alSym("call"), "rt_clo_name", alSym("clo")}}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("m1"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_append2", []any{alSym("data"), "rt_d_ar_pfx"}, alSym("nm")},
								},
								[]any{
									alSym("m2"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_append2", alSym("m1"), []any{alSym("data"), "rt_d_ar_expects"}},
								},
								[]any{
									alSym("m3"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_str_append2",
										alSym("m2"),
										[]any{alSym("call"), "rt_core_fmt_u64", alSym("ar")},
									},
								},
								[]any{
									alSym("m4"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_append2", alSym("m3"), []any{alSym("data"), "rt_d_ar_arg"}},
								},
								[]any{
									alSym("m5"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("ar"), 1},
										alSym("m4"),
										[]any{alSym("call"), "rt_str_append2", alSym("m4"), []any{alSym("data"), "rt_d_ar_s"}},
									},
								},
								[]any{
									alSym("m6"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_append2", alSym("m5"), []any{alSym("data"), "rt_d_ar_got"}},
								},
								[]any{
									alSym("m7"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_str_append2",
										alSym("m6"),
										[]any{alSym("call"), "rt_core_fmt_u64", alSym("got")},
									},
								},
								[]any{
									alSym("m8"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_append2", alSym("m7"), []any{alSym("data"), "rt_d_nl"}},
								},
							},
							[]any{alSym("tailcall"), "rt_fatal_str", alSym("m8")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_err_len_type",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noreturn")},
			[]any{
				alSym("tailcall"),
				"rt_err_expects",
				[]any{alSym("data"), "rt_d_ef_len"},
				[]any{alSym("val->i64"), alSym("x")},
			},
		},
	}
}

// Returns M4a core low-level write helpers, fatal/type/arity/OOB error traps, and stub GC/arena/i64 helpers.
func xaAirRtCoreIoErrRoutines() any {
	__th_1 := xaAirRtCoreIoErrPart4()
	__th_2 := xaAppendFast(xaAirRtCoreIoErrPart3(), __th_1)
	__th_3 := xaAppendFast(xaAirRtCoreIoErrPart2(), __th_2)
	__th_4 := xaAppendFast(xaAirRtCoreIoErrPart1b(), __th_3)
	return xaAppendFast(xaAirRtCoreIoErrPart1(), __th_4)
}

// Core allocator and copying-GC routines rt_alloc through rt_gc_sweep_syms (part 1 of 2 of xa-air-rt-core-gc-routines).
// local
func xaAirRtCoreGcPart1() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_alloc",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), []any{alSym("-"), alSym("nbytes"), 1}, 536870911},
				[]any{alSym("tailcall"), "rt_alloc_slow", alSym("nbytes")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sz"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("nbytes"), 7}, -8}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("sz")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{alSym("progn"), []any{alSym("hp-set"), alSym("nxt")}, []any{alSym("ret"), alSym("cur")}},
					[]any{alSym("tailcall"), "rt_alloc_slow", alSym("sz")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_alloc_slow",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("nbytes"), 536870912},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("nbytes"), 0},
							8,
							[]any{alSym("and"), []any{alSym("+"), alSym("nbytes"), 7}, -8},
						},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("np"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("sz")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("not"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("np"), alSym("p")},
							[]any{alSym("u<="), alSym("np"), []any{alSym("hl-get")}},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_gc_entry"},
						[]any{alSym("set!"), alSym("p"), []any{alSym("hp-get")}},
						[]any{alSym("set!"), alSym("np"), []any{alSym("+"), alSym("p"), alSym("sz")}},
						[]any{
							alSym("if"),
							[]any{
								alSym("not"),
								[]any{
									alSym("and"),
									[]any{alSym("u>="), alSym("np"), alSym("p")},
									[]any{alSym("u<="), alSym("np"), []any{alSym("hl-get")}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_gc_grow_for", alSym("sz")},
								[]any{alSym("set!"), alSym("p"), []any{alSym("hp-get")}},
								[]any{alSym("set!"), alSym("np"), []any{alSym("+"), alSym("p"), alSym("sz")}},
								[]any{
									alSym("if"),
									[]any{
										alSym("not"),
										[]any{
											alSym("and"),
											[]any{alSym("u>="), alSym("np"), alSym("p")},
											[]any{alSym("u<="), alSym("np"), []any{alSym("hl-get")}},
										},
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
								},
							},
						},
					},
				},
				[]any{alSym("hp-set"), alSym("np")},
				[]any{alSym("ret"), alSym("p")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_gc_copy",
			[]any{
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("from_s"), alSym("i64")},
				[]any{alSym("from_e"), alSym("i64")},
				[]any{alSym("to_ptr_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("v"), 7}},
					[]any{alSym("ret"), alSym("v")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("and"), alSym("v"), -8}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("obj"), alSym("from_s")},
							[]any{alSym("u>="), alSym("obj"), alSym("from_e")},
						},
						[]any{alSym("ret"), alSym("v")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
							[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
							[]any{alSym("ret"), []any{alSym("or"), []any{alSym("-"), alSym("hdr"), 1}, alSym("tg")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
								[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("to_ptr_slot")}},
								[]any{alSym("dst"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tp"), 0}},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("tp"),
								0,
								[]any{alSym("+"), alSym("dst"), alSym("totb")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("totb"), 24},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("hdr")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dp"),
										8,
										[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dp"),
										16,
										[]any{alSym("load"), alSym("i64"), alSym("op"), 16},
									},
								},
								[]any{alSym("memcpy"), alSym("dp"), alSym("op"), alSym("totb")},
							},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 0, []any{alSym("or"), alSym("dst"), 1}},
							[]any{alSym("ret"), []any{alSym("or"), alSym("dst"), alSym("tg")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_gc_scan_range",
			[]any{
				[]any{alSym("start_i"), alSym("i64")},
				[]any{alSym("end_i"), alSym("i64")},
				[]any{alSym("from_s"), alSym("i64")},
				[]any{alSym("from_e"), alSym("i64")},
				[]any{alSym("to_ptr_slot"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), alSym("start_i")}},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("cur"), alSym("end_i")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("old_v"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("old_v"), 7}, 0},
								[]any{alSym("!="), alSym("old_v"), 7},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("new_v"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_gc_copy",
											alSym("old_v"),
											alSym("from_s"),
											alSym("from_e"),
											alSym("to_ptr_slot"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("new_v"), alSym("old_v")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("new_v")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 8}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_gc_scan_obj",
			[]any{
				[]any{alSym("p"), alSym("i64")},
				[]any{alSym("from_s"), alSym("i64")},
				[]any{alSym("from_e"), alSym("i64")},
				[]any{alSym("to_ptr_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 0}},
					[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 8},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("a"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 8}},
							[]any{alSym("b"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 16}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("a"), 7}, 0},
								[]any{alSym("!="), alSym("a"), 7},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("na"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_gc_copy",
											alSym("a"),
											alSym("from_s"),
											alSym("from_e"),
											alSym("to_ptr_slot"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("na"), alSym("a")},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("na")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("b"), 7}, 0},
								[]any{alSym("!="), alSym("b"), 7},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nb"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_gc_copy",
											alSym("b"),
											alSym("from_s"),
											alSym("from_e"),
											alSym("to_ptr_slot"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("nb"), alSym("b")},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("nb")},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("+"), alSym("p"), 24}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("next"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("totb")}}},
					[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 16}, []any{alSym("ret"), alSym("next")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 104},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 8}}},
							[]any{
								alSym("call-void"),
								"rt_gc_scan_range",
								[]any{alSym("+"), alSym("p"), 16},
								[]any{alSym("+"), alSym("p"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
								alSym("from_s"),
								alSym("from_e"),
								alSym("to_ptr_slot"),
							},
							[]any{alSym("ret"), alSym("next")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 32},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_gc_scan_range",
								[]any{alSym("+"), alSym("p"), 32},
								alSym("next"),
								alSym("from_s"),
								alSym("from_e"),
								alSym("to_ptr_slot"),
							},
							[]any{alSym("ret"), alSym("next")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("shr"), 38306088, []any{alSym("shr"), alSym("sub"), 3}}, 1},
							0,
						},
						[]any{
							alSym("call-void"),
							"rt_gc_scan_range",
							[]any{alSym("+"), alSym("p"), 8},
							[]any{alSym("+"), alSym("p"), 16},
							alSym("from_s"),
							alSym("from_e"),
							alSym("to_ptr_slot"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 168},
							[]any{
								alSym("call-void"),
								"rt_gc_scan_range",
								[]any{alSym("+"), alSym("p"), 16},
								[]any{alSym("+"), alSym("p"), 24},
								alSym("from_s"),
								alSym("from_e"),
								alSym("to_ptr_slot"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 232},
								[]any{
									alSym("call-void"),
									"rt_gc_scan_range",
									[]any{alSym("+"), alSym("p"), 16},
									alSym("next"),
									alSym("from_s"),
									alSym("from_e"),
									alSym("to_ptr_slot"),
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("next")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_gc_sweep_syms",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("from_s"), alSym("i64")},
				[]any{alSym("from_e"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("prev_addr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 104}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("tc-load"), alSym("weak-sym-head")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 24}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("cur"), alSym("from_s")},
								[]any{alSym("u<"), alSym("cur"), alSym("from_e")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hdr"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("moved"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}}},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("prev_addr")},
											0,
											alSym("moved"),
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("moved"), 24}},
											0,
											alSym("nxt"),
										},
										[]any{alSym("set!"), alSym("prev_addr"), []any{alSym("+"), alSym("moved"), 24}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("prev_addr")},
										0,
										alSym("nxt"),
									},
								},
							},
							[]any{alSym("set!"), alSym("prev_addr"), []any{alSym("+"), alSym("cur"), 24}},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
			},
		},
	}
}

// Core allocator and copying-GC routines rt_gc_run through rt_gc_grow_for (part 2 of 2 of xa-air-rt-core-gc-routines).
// local
func xaAirRtCoreGcPart2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_gc_run",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("from_s"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("from_e"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("sz0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sz0"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("from_e"), alSym("from_s")},
								[]any{alSym("-"), alSym("from_e"), alSym("from_s")},
								65536,
							},
							alSym("sz0"),
						},
					},
					[]any{alSym("to_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
					[]any{alSym("to_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("to_s"), 0},
						[]any{alSym("u<"), []any{alSym("-"), alSym("to_e"), alSym("to_s")}, alSym("sz")},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("to_s"), 0},
								[]any{alSym("u>"), alSym("to_e"), alSym("to_s")},
							},
							[]any{
								alSym("sys-void"),
								alSym("munmap"),
								alSym("to_s"),
								[]any{alSym("-"), alSym("to_e"), alSym("to_s")},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("sz"), 3, 34, -1, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
							},
							[]any{alSym("set!"), alSym("to_s"), alSym("m")},
							[]any{alSym("set!"), alSym("to_e"), []any{alSym("+"), alSym("m"), alSym("sz")}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("to_slot"), alSym("i64"), []any{alSym("+"), alSym("tc"), 56}}},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("to_slot")},
						0,
						alSym("to_s"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("from_s"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("cur_fp"), alSym("i64"), []any{alSym("fp-get")}}},
								[]any{
									alSym("while"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("cur_fp"), 0},
										[]any{alSym("=="), []any{alSym("and"), alSym("cur_fp"), 7}, 0},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("nslots"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur_fp"), 8}},
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym(">"), alSym("nslots"), 0},
												[]any{alSym("<"), alSym("nslots"), 65536},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("s_beg"),
														alSym("i64"),
														[]any{alSym("-"), alSym("cur_fp"), []any{alSym("*"), []any{alSym("+"), alSym("nslots"), 1}, 8}},
													},
													[]any{alSym("s_end"), alSym("i64"), []any{alSym("-"), alSym("cur_fp"), 8}},
												},
												[]any{
													alSym("call-void"),
													"rt_gc_scan_range",
													alSym("s_beg"),
													alSym("s_end"),
													alSym("from_s"),
													alSym("from_e"),
													alSym("to_slot"),
												},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("cur_fp"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_fp")}, 0},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("seg"), alSym("i64"), []any{alSym("tc-load"), alSym("ffi-saved-fp")}}},
								[]any{
									alSym("while"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("seg"), 0},
										[]any{alSym("=="), []any{alSym("and"), alSym("seg"), 7}, 0},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sfp"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 8},
											},
										},
										[]any{
											alSym("while"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("sfp"), 0},
												[]any{alSym("=="), []any{alSym("and"), alSym("sfp"), 7}, 0},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("nslots"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sfp"), 8}},
															0,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym(">"), alSym("nslots"), 0},
														[]any{alSym("<"), alSym("nslots"), 65536},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("s_beg"),
																alSym("i64"),
																[]any{alSym("-"), alSym("sfp"), []any{alSym("*"), []any{alSym("+"), alSym("nslots"), 1}, 8}},
															},
															[]any{alSym("s_end"), alSym("i64"), []any{alSym("-"), alSym("sfp"), 8}},
														},
														[]any{
															alSym("call-void"),
															"rt_gc_scan_range",
															alSym("s_beg"),
															alSym("s_end"),
															alSym("from_s"),
															alSym("from_e"),
															alSym("to_slot"),
														},
													},
												},
											},
											[]any{
												alSym("set!"),
												alSym("sfp"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sfp")}, 0},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("seg"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 0},
									},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_gc_scan_range",
								[]any{alSym("+"), alSym("tc"), 232},
								[]any{alSym("+"), alSym("tc"), 264},
								alSym("from_s"),
								alSym("from_e"),
								alSym("to_slot"),
							},
							[]any{
								alSym("call-void"),
								"rt_gc_scan_range",
								[]any{alSym("+"), alSym("tc"), 65480},
								[]any{alSym("+"), alSym("tc"), 65488},
								alSym("from_s"),
								alSym("from_e"),
								alSym("to_slot"),
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("jrs"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
											0,
										},
									},
									[]any{
										alSym("jre"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("jrs"), 0},
										[]any{alSym("u<"), alSym("jrs"), alSym("jre")},
									},
									[]any{
										alSym("call-void"),
										"rt_gc_scan_range",
										alSym("jrs"),
										alSym("jre"),
										alSym("from_s"),
										alSym("from_e"),
										alSym("to_slot"),
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("eargc"), alSym("i64"), []any{alSym("tc-load"), alSym("extra-argc")}}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("eargc"), 0},
									[]any{
										alSym("call-void"),
										"rt_gc_scan_range",
										[]any{alSym("+"), alSym("tc"), 512},
										[]any{alSym("+"), alSym("tc"), []any{alSym("+"), 512, []any{alSym("*"), alSym("eargc"), 8}}},
										alSym("from_s"),
										alSym("from_e"),
										alSym("to_slot"),
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("scan"), alSym("i64"), alSym("to_s")}},
								[]any{
									alSym("while"),
									[]any{
										alSym("u<"),
										alSym("scan"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
									},
									[]any{
										alSym("set!"),
										alSym("scan"),
										[]any{
											alSym("call"),
											"rt_gc_scan_obj",
											alSym("scan"),
											alSym("from_s"),
											alSym("from_e"),
											alSym("to_slot"),
										},
									},
								},
							},
							[]any{alSym("call-void"), "rt_gc_sweep_syms", alSym("tc"), alSym("from_s"), alSym("from_e")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("new_hp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
							},
						},
						[]any{alSym("tc-store"), alSym("nursery-start"), alSym("to_s")},
						[]any{alSym("tc-store"), alSym("nursery-end"), alSym("to_e")},
						[]any{alSym("tc-store"), alSym("nursery-size"), []any{alSym("-"), alSym("to_e"), alSym("to_s")}},
						[]any{alSym("tc-store"), alSym("old-alt-start"), alSym("from_s")},
						[]any{alSym("tc-store"), alSym("old-alt-end"), alSym("from_e")},
						[]any{
							alSym("tc-store"),
							alSym("gc-minor-cnt"),
							[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-minor-cnt")}, 1},
						},
						[]any{
							alSym("tc-store"),
							alSym("gc-bytes-live"),
							[]any{alSym("-"), alSym("new_hp"), alSym("to_s")},
						},
						[]any{alSym("hp-set"), alSym("new_hp")},
						[]any{alSym("hl-set"), alSym("to_e")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_gc_grow_for",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur_s"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("cur_e"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{
						alSym("live"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cur_s"), 0},
								[]any{alSym("u>="), alSym("cur_hp"), alSym("cur_s")},
							},
							[]any{alSym("-"), alSym("cur_hp"), alSym("cur_s")},
							0,
						},
					},
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("live"), alSym("nbytes")}},
					[]any{
						alSym("cur_sz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cur_s"), 0},
								[]any{alSym("u>"), alSym("cur_e"), alSym("cur_s")},
							},
							[]any{alSym("-"), alSym("cur_e"), alSym("cur_s")},
							65536,
						},
					},
					[]any{
						alSym("new_sz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("u<"), alSym("cur_sz"), 65536}, 65536, alSym("cur_sz")},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("new_sz"), alSym("need")},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("new_sz"), 2147483648},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
					},
					[]any{alSym("set!"), alSym("new_sz"), []any{alSym("shl"), alSym("new_sz"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
						[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
					},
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
							alSym("m"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_sz"), 3, 34, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("cur_s"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("nursery-start"), alSym("m")},
							[]any{alSym("tc-store"), alSym("nursery-end"), []any{alSym("+"), alSym("m"), alSym("new_sz")}},
							[]any{alSym("tc-store"), alSym("nursery-size"), alSym("new_sz")},
							[]any{alSym("hp-set"), alSym("m")},
							[]any{alSym("hl-set"), []any{alSym("+"), alSym("m"), alSym("new_sz")}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("old-alt-start"), alSym("m")},
							[]any{alSym("tc-store"), alSym("old-alt-end"), []any{alSym("+"), alSym("m"), alSym("new_sz")}},
							[]any{alSym("call-void"), "rt_gc_entry"},
						},
					},
				},
			},
		},
	}
}

// Returns M4a core noguard copying-GC routines (rt_alloc, rt_alloc_slow, copy, scan, sweep, run, grow_for).
func xaAirRtCoreGcRoutines() any {
	__th_1 := xaAirRtCoreGcPart2()
	return xaAppendFast(xaAirRtCoreGcPart1(), __th_1)
}

// Core number and predicate routines rt_add2 through rt_b_fx_ge (part 1 of 3 of xa-air-rt-core-num-routines).
// local
func xaAirRtCoreNumPart1() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_add2",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wa"), alSym("wb")}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_sub2",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("-"), alSym("wa"), alSym("wb")}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_mul2",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("i64->val"), []any{alSym("*"), []any{alSym("sar"), alSym("wa"), 3}, alSym("wb")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_div2",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wb"), 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_div_zero"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ax"), alSym("i64"), []any{alSym("sar"), alSym("wa"), 3}},
						[]any{alSym("bx"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
						[]any{alSym("q"), alSym("i64"), []any{alSym("sdiv"), alSym("ax"), alSym("bx")}},
						[]any{alSym("r"), alSym("i64"), []any{alSym("srem"), alSym("ax"), alSym("bx")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("r"), 0},
							[]any{alSym("<"), []any{alSym("xor"), alSym("r"), alSym("bx")}, 0},
						},
						[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("q"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_mod2",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wb"), 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_div_zero"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ax"), alSym("i64"), []any{alSym("sar"), alSym("wa"), 3}},
						[]any{alSym("bx"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
						[]any{alSym("r"), alSym("i64"), []any{alSym("srem"), alSym("ax"), alSym("bx")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("r"), 0},
							[]any{alSym("<"), []any{alSym("xor"), alSym("r"), alSym("bx")}, 0},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), alSym("bx")}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("r"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_lt",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_gt",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_le",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_ge",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_num_eq",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_add",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_add2", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_sub",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_sub2", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_mul",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_mul2", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_div",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_div2", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_mod",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_mod2", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_lt",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_b_lt", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_gt",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_b_gt", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_le",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_b_le", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_ge",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_b_ge", alSym("a"), alSym("b")},
		},
	}
}

// Core number and predicate routines rt_b_fx_eq through rt_b_add (part 2 of 3 of xa-air-rt-core-num-routines).
// local
func xaAirRtCoreNumPart2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_fx_eq",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_b_num_eq", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_b_fxand",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_err_not_num_val"},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("and"), alSym("wa"), alSym("wb")}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fxor",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_err_not_num_val"},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("wa"), alSym("wb")}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fxxor",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_err_not_num_val"},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("xor"), alSym("wa"), alSym("wb")}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fxshl",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_err_not_num_val"},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("i64->val"), []any{alSym("shl"), alSym("wa"), []any{alSym("sar"), alSym("wb"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fxshr",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_err_not_num_val"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("i64->val"),
						[]any{
							alSym("shl"),
							[]any{alSym("sar"), []any{alSym("sar"), alSym("wa"), 3}, []any{alSym("sar"), alSym("wb"), 3}},
							3,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fxmulhi",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_err_not_num_val"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("fix-word"),
						[]any{alSym("and"), []any{alSym("shl"), []any{alSym("mulh"), alSym("wa"), alSym("wb")}, 1}, -8},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_numberp",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 6}},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_null",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), []any{alSym("entry"), "rt_b_not"}},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("x")}, 7},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_pairp",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}, 1},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_symbolp",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}, 3},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_stringp",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}, 2},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_functionp",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}, 4},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_vecp",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									0,
								},
								248,
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{alSym("=="), alSym("sub"), 120},
								[]any{alSym("=="), alSym("sub"), 152},
							},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_eq",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("a")}, []any{alSym("val->i64"), alSym("b")}},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_variadic_arg",
			[]any{
				[]any{alSym("args"), alSym("val")},
				[]any{alSym("argv"), alSym("i64")},
				[]any{alSym("i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("args")}, 7},
				[]any{
					alSym("ret"),
					[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("argv")}, alSym("i"), 8, 0},
				},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("loadx"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("args")}, 5}},
					alSym("i"),
					8,
					16,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_variadic_f64p",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									0,
								},
								248,
							},
							216,
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_add",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("acc"), alSym("i64"), 0}, []any{alSym("i"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("argc")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("val->i64"), []any{alSym("loadx"), alSym("val"), alSym("argv"), alSym("i"), 8, 0}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
							[]any{
								alSym("tailcall"),
								"rt_variadic_add",
								[]any{nil},
								alSym("argc"),
								[]any{alSym("ptr->i64"), alSym("argv")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("+"), alSym("acc"), alSym("w")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{
										alSym("and"),
										[]any{alSym("xor"), alSym("s"), alSym("acc")},
										[]any{alSym("xor"), alSym("s"), alSym("w")},
									},
									0,
								},
								[]any{
									alSym("tailcall"),
									"rt_variadic_add",
									[]any{nil},
									alSym("argc"),
									[]any{alSym("ptr->i64"), alSym("argv")},
								},
							},
							[]any{alSym("set!"), alSym("acc"), alSym("s")},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), alSym("acc")}},
			},
		},
	}
}

// Core number and predicate routines rt_variadic_add through rt_mul2_fold (part 3 of 3 of xa-air-rt-core-num-routines).
// local
func xaAirRtCoreNumPart3() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_variadic_add",
			[]any{
				[]any{alSym("args"), alSym("val")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av"), alSym("i64"), alSym("argv")},
					[]any{alSym("acc"), alSym("val"), []any{alSym("i64->val"), 0}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("argc"), 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("a0"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), 0},
							},
							[]any{
								alSym("a1"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("a0")}, 0},
								[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("a1")}, 0},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("facc"), alSym("val"), []any{alSym("call"), "rt_add2", alSym("a0"), alSym("a1")}},
									[]any{alSym("j"), alSym("i64"), 2},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("argc")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fe"),
												alSym("val"),
												[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("j")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("call"), "rt_variadic_f64p", alSym("fe")}, 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_err_expects",
													[]any{alSym("data"), "rt_d_ef_f64"},
													[]any{alSym("val->i64"), alSym("fe")},
												},
												[]any{alSym("ret"), []any{nil}},
											},
										},
										[]any{alSym("set!"), alSym("facc"), []any{alSym("call"), "rt_add2", alSym("facc"), alSym("fe")}},
										[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
									},
								},
								[]any{alSym("ret"), alSym("facc")},
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("argc")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("elem"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("i")},
							},
						},
						[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_add2", alSym("acc"), alSym("elem")}},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_mul",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_variadic_mul",
				[]any{nil},
				alSym("argc"),
				[]any{alSym("ptr->i64"), alSym("argv")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_variadic_mul",
			[]any{
				[]any{alSym("args"), alSym("val")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av"), alSym("i64"), alSym("argv")},
					[]any{alSym("acc"), alSym("val"), []any{alSym("i64->val"), 8}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("argc"), 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("a0"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), 0},
							},
							[]any{
								alSym("a1"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("a0")}, 0},
								[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("a1")}, 0},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("facc"), alSym("val"), []any{alSym("call"), "rt_mul2", alSym("a0"), alSym("a1")}},
									[]any{alSym("j"), alSym("i64"), 2},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("argc")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fe"),
												alSym("val"),
												[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("j")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("call"), "rt_variadic_f64p", alSym("fe")}, 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_err_expects",
													[]any{alSym("data"), "rt_d_ef_f64"},
													[]any{alSym("val->i64"), alSym("fe")},
												},
												[]any{alSym("ret"), []any{nil}},
											},
										},
										[]any{alSym("set!"), alSym("facc"), []any{alSym("call"), "rt_mul2", alSym("facc"), alSym("fe")}},
										[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
									},
								},
								[]any{alSym("ret"), alSym("facc")},
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("argc")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("elem"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("i")},
							},
						},
						[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_mul2", alSym("acc"), alSym("elem")}},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sub",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("argc"), 1},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_arity"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
					[]any{
						alSym("first"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 0, 8, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("argc"), 1},
					[]any{alSym("tailcall"), "rt_sub2", []any{alSym("i64->val"), 0}, alSym("first")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("acc"), alSym("val"), alSym("first")},
						[]any{alSym("f64_fold"), alSym("i64"), 0},
						[]any{alSym("i"), alSym("i64"), 1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("argc"), 3},
							[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("first")}, 0},
						},
						[]any{
							alSym("set!"),
							alSym("f64_fold"),
							[]any{
								alSym("call"),
								"rt_variadic_f64p",
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 1, 8, 0},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("argc")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("elem"),
									alSym("val"),
									[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("i"), 8, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("f64_fold"), 0},
									[]any{alSym("=="), []any{alSym("call"), "rt_variadic_f64p", alSym("elem")}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_err_expects",
										[]any{alSym("data"), "rt_d_ef_f64"},
										[]any{alSym("val->i64"), alSym("elem")},
									},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_sub2", alSym("acc"), alSym("elem")}},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret"), alSym("acc")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_add2_fold",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("a")}, 0},
					[]any{alSym("=="), []any{alSym("call"), "rt_variadic_f64p", alSym("b")}, 0},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("call-void"),
						"rt_err_expects",
						[]any{alSym("data"), "rt_d_ef_f64"},
						[]any{alSym("val->i64"), alSym("b")},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("tailcall"), "rt_add2", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_sub2_fold",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("a")}, 0},
					[]any{alSym("=="), []any{alSym("call"), "rt_variadic_f64p", alSym("b")}, 0},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("call-void"),
						"rt_err_expects",
						[]any{alSym("data"), "rt_d_ef_f64"},
						[]any{alSym("val->i64"), alSym("b")},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("tailcall"), "rt_sub2", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_mul2_fold",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), []any{alSym("call"), "rt_variadic_f64p", alSym("a")}, 0},
					[]any{alSym("=="), []any{alSym("call"), "rt_variadic_f64p", alSym("b")}, 0},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("call-void"),
						"rt_err_expects",
						[]any{alSym("data"), "rt_d_ef_f64"},
						[]any{alSym("val->i64"), alSym("b")},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("tailcall"), "rt_mul2", alSym("a"), alSym("b")},
		},
	}
}

// Core 64-bit bit-manipulation routines (`i64-popcnt`, `i64-ctz`, `i64-clz`, plus `rt_b_i64_bit_raw`).
// local
func xaAirRtCoreBitopRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i64_bit_raw",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{alSym("ret"), []any{alSym("sar"), alSym("w"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tg"), 6},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 6}},
						[]any{
							alSym("sign"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
						},
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
						},
						[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 24}}},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("nl"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										alSym("lp"),
										[]any{alSym("*"), []any{alSym("-"), alSym("nl"), 1}, 4},
									},
								},
								0,
							},
							[]any{alSym("break")},
							[]any{alSym("set!"), alSym("nl"), []any{alSym("-"), alSym("nl"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nl"), 2},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_i64raw_ovf"}, []any{alSym("ret"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("nl"), 1},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 0}},
									0,
								},
							},
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("nl"), 2},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 4}},
									0,
								},
							},
							[]any{
								alSym("u"),
								alSym("i64"),
								[]any{alSym("or"), alSym("lo"), []any{alSym("shl"), alSym("hi"), 32}},
							},
						},
						[]any{alSym("if"), []any{alSym(">="), alSym("sign"), 0}, []any{alSym("ret"), alSym("u")}},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("u"), -9223372036854775808},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_i64raw_ovf"}, []any{alSym("ret"), 0}},
						},
						[]any{alSym("ret"), []any{alSym("-"), 0, alSym("u")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_popcnt",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("popcnt"), []any{alSym("sar"), alSym("w"), 3}}, 3},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("u"), alSym("i64"), []any{alSym("call"), "rt_b_i64_bit_raw", alSym("x")}}},
					[]any{
						alSym("ret"),
						[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("popcnt"), alSym("u")}, 3}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_ctz",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("ctz"), []any{alSym("sar"), alSym("w"), 3}}, 3},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("u"), alSym("i64"), []any{alSym("call"), "rt_b_i64_bit_raw", alSym("x")}}},
					[]any{
						alSym("ret"),
						[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("ctz"), alSym("u")}, 3}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_clz",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("clz"), []any{alSym("sar"), alSym("w"), 3}}, 3},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("u"), alSym("i64"), []any{alSym("call"), "rt_b_i64_bit_raw", alSym("x")}}},
					[]any{
						alSym("ret"),
						[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("clz"), alSym("u")}, 3}},
					},
				},
			},
		},
	}
}

// Returns M4a core fixnum/variadic arithmetic, bitwise fx* ops, 64-bit bitops, comparisons, eq, and type predicates.
func xaAirRtCoreNumRoutines() any {
	__th_1 := xaAirRtCoreBitopRoutines()
	__th_2 := xaAppendFast(xaAirRtCoreNumPart3(), __th_1)
	__th_3 := xaAppendFast(xaAirRtCoreNumPart2(), __th_2)
	return xaAppendFast(xaAirRtCoreNumPart1(), __th_3)
}

// Core pair and list routines rt_cons_slow through rt_b_elt (part 1 of 6 of xa-air-rt-core-list-routines).
// local
func xaAirRtCoreListPart1() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_cons_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("a")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("b")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 1}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_cons",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{
						alSym("progn"),
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
							[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("a")},
							[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("b")},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 1}}},
						},
					},
					[]any{alSym("tailcall"), "rt_cons_slow", alSym("a"), alSym("b")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_car",
			[]any{[]any{alSym("p"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("p")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("w"), 7}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 1},
					[]any{alSym("tailcall"), "rt_err_pair_val"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 1}},
						8,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_cdr",
			[]any{[]any{alSym("p"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("p")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("w"), 7}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 1},
					[]any{alSym("tailcall"), "rt_err_pair_val"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 1}},
						16,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_length",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 2}},
									8,
								},
								3,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									0,
								},
							},
							[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											8,
										},
										3,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
							[]any{
								alSym("ret"),
								[]any{alSym("fix-word"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_length_slow", alSym("v")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cur"), alSym("i64"), alSym("w")}, []any{alSym("cnt"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
						[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
									16,
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cnt"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_length_slow",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("cnt"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
					[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cnt"), 63}, 0},
						[]any{alSym("call-void"), "rt_sb_charge", 1},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
								16,
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cnt"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_nth",
			[]any{[]any{alSym("idx"), alSym("val")}, []any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("tailcall"), "rt_nth_slow", alSym("idx"), alSym("lst")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("i"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("i"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("cur"), 7}, 1},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
									16,
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
						[]any{
							alSym("ret"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
								8,
							},
						},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_nth_slow",
			[]any{[]any{alSym("idx"), alSym("val")}, []any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("i"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("i"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("i"), 63}, 0},
								[]any{alSym("call-void"), "rt_sb_charge", 1},
							},
							[]any{
								alSym("set!"),
								alSym("cur"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
										16,
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("i"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
							},
							[]any{
								alSym("set!"),
								alSym("cur"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
										16,
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
						[]any{
							alSym("ret"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
								8,
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_elt",
			[]any{[]any{alSym("col"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("idx")}, 7}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_num"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("col")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("tailcall"), "rt_b_string_ref", alSym("col"), alSym("idx")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 104},
							[]any{alSym("tailcall"), "rt_b_vec_ref", alSym("col"), alSym("idx")},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_b_nth", alSym("idx"), alSym("col")},
			},
		},
	}
}

// Core pair and list routines rt_reverse_slow through rt_b_append (part 2 of 6 of xa-air-rt-core-list-routines).
// local
func xaAirRtCoreListPart2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_reverse_slow",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_reverse_onto", alSym("lst"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_reverse_onto",
			[]any{[]any{alSym("lst"), alSym("val")}, []any{alSym("acc"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("lst")},
					[]any{alSym("out"), alSym("val"), alSym("acc")},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("sb"), 2},
					[]any{
						alSym("progn"),
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("cp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
									},
									[]any{alSym("hd"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
									[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
									[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 24}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
									[]any{
										alSym("progn"),
										[]any{alSym("hp-set"), alSym("nxt")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}}},
											[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
											[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("hd")},
											[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("out")},
										},
										[]any{
											alSym("set!"),
											alSym("out"),
											[]any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 1}},
										},
									},
									[]any{alSym("set!"), alSym("out"), []any{alSym("call"), "rt_b_cons", alSym("hd"), alSym("out")}},
								},
								[]any{alSym("set!"), alSym("cur"), alSym("tl")},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
				[]any{alSym("call-void"), "rt_sandbox_tick"},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{alSym("call-void"), "rt_sandbox_tick"},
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
							[]any{
								alSym("tl"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
									16,
								},
							},
						},
						[]any{alSym("set!"), alSym("out"), []any{alSym("call"), "rt_b_cons", alSym("hd"), alSym("out")}},
						[]any{alSym("set!"), alSym("cur"), alSym("tl")},
					},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_reverse",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_reverse_onto", alSym("lst"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("c"), 1}, 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cur0"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt0"), alSym("i64"), []any{alSym("+"), alSym("cur0"), 24}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nxt0"), []any{alSym("hl-get")}},
						[]any{alSym("tailcall"), "rt_reverse_onto", alSym("lst"), []any{nil}},
					},
					[]any{alSym("hp-set"), alSym("nxt0")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur0")}, 0, 6152},
					[]any{
						alSym("store"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("cur0")},
						8,
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 7},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur0")}, 16, 7},
				},
				[]any{
					alSym("set!"),
					alSym("c"),
					[]any{
						alSym("val->i64"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 15},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("-"), alSym("c"), 1}, 7}, 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
							[]any{
								alSym("tailcall"),
								"rt_reverse_onto",
								[]any{alSym("i64->val"), alSym("c")},
								[]any{alSym("i64->val"), []any{alSym("-"), alSym("cur"), 23}},
							},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, 6152},
						[]any{
							alSym("store"),
							alSym("val"),
							[]any{alSym("i64->ptr"), alSym("cur")},
							8,
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 7},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cur")},
							16,
							[]any{alSym("-"), alSym("cur"), 23},
						},
						[]any{
							alSym("set!"),
							alSym("c"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 15},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("-"), []any{alSym("hp-get")}, 23}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_list",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("argc"), 0}, []any{alSym("ret"), []any{nil}}},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("argc"), 33554432},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("*"), alSym("argc"), 24}},
						[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), alSym("totb")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
						[]any{
							alSym("progn"),
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("wp"), alSym("i64"), alSym("hp0")},
									[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
									[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("argc"), 1}},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("last")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("nwp"), alSym("i64"), []any{alSym("+"), alSym("wp"), 24}}},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0, 6152},
										[]any{
											alSym("store"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("wp")},
											8,
											[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("i"), 8, 0},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("wp")},
											16,
											[]any{alSym("or"), alSym("nwp"), 1},
										},
										[]any{alSym("set!"), alSym("wp"), alSym("nwp")},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0, 6152},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), alSym("wp")},
									8,
									[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("last"), 8, 0},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 16, 7},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 1}}},
							},
						},
					},
				},
			},
			[]any{
				alSym("tailcall"),
				"rt_variadic_list",
				[]any{nil},
				alSym("argc"),
				[]any{alSym("ptr->i64"), alSym("argv")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_variadic_list",
			[]any{
				[]any{alSym("args"), alSym("val")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av"), alSym("i64"), alSym("argv")},
					[]any{alSym("acc"), alSym("val"), []any{nil}},
					[]any{alSym("i"), alSym("i64"), []any{alSym("-"), alSym("argc"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("i"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("elem"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("i")},
							},
						},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{alSym("call"), "rt_b_cons", alSym("elem"), alSym("acc")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_append",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_variadic_append",
				[]any{nil},
				alSym("argc"),
				[]any{alSym("ptr->i64"), alSym("argv")},
			},
		},
	}
}

// Core pair and list routines rt_variadic_append through rt_core_nan_cand (part 3 of 6 of xa-air-rt-core-list-routines).
// local
func xaAirRtCoreListPart3() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_variadic_append",
			[]any{
				[]any{alSym("args"), alSym("val")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("if"), []any{alSym("<="), alSym("argc"), 0}, []any{alSym("ret"), []any{nil}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("argc"), 1},
				[]any{alSym("ret"), []any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("argv"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av"), alSym("i64"), alSym("argv")},
					[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("argc"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("args")}, 7},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), 0}, []any{alSym("i0"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("i0"), alSym("lim")},
								[]any{alSym("<="), alSym("n"), 33554432},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c0"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("i0"), 8, 0},
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("and"), alSym("c0"), 7}, 1},
										[]any{alSym("<="), alSym("n"), 33554432},
									},
									[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
									[]any{
										alSym("set!"),
										alSym("c0"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("c0"), 1}},
												16,
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i0"), []any{alSym("+"), alSym("i0"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 0},
							[]any{
								alSym("ret"),
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("lim"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("n"), 33554432},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("totb"), alSym("i64"), []any{alSym("*"), alSym("n"), 24}},
									[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("hlim"), alSym("i64"), []any{alSym("hl-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), alSym("totb")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("nxt"), alSym("hp0")},
										[]any{alSym("u<="), alSym("nxt"), alSym("hlim")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("hp-set"), alSym("nxt")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("wp"), alSym("i64"), alSym("hp0")}, []any{alSym("i1"), alSym("i64"), 0}},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("i1"), alSym("lim")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("c1"),
															alSym("i64"),
															[]any{
																alSym("val->i64"),
																[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("i1"), 8, 0},
															},
														},
													},
													[]any{
														alSym("while"),
														[]any{alSym("=="), []any{alSym("and"), alSym("c1"), 7}, 1},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("c1"), 1}}},
																[]any{alSym("hd"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
																[]any{
																	alSym("tl"),
																	alSym("i64"),
																	[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
																},
																[]any{alSym("wpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("wp")}},
																[]any{alSym("nwp"), alSym("i64"), []any{alSym("+"), alSym("wp"), 24}},
															},
															[]any{alSym("store"), alSym("i64"), alSym("wpp"), 0, 6152},
															[]any{alSym("store"), alSym("val"), alSym("wpp"), 8, alSym("hd")},
															[]any{
																alSym("store"),
																alSym("val"),
																alSym("wpp"),
																16,
																[]any{alSym("i64->val"), []any{alSym("or"), alSym("nwp"), 1}},
															},
															[]any{alSym("set!"), alSym("wp"), alSym("nwp")},
															[]any{alSym("set!"), alSym("c1"), alSym("tl")},
														},
													},
												},
												[]any{alSym("set!"), alSym("i1"), []any{alSym("+"), alSym("i1"), 1}},
											},
											[]any{
												alSym("store"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 24}},
												16,
												[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("lim"), 8, 0},
											},
											[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 1}}},
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("head"), alSym("val"), []any{nil}},
						[]any{alSym("tail"), alSym("val"), []any{nil}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("val->i64"), alSym("args")}, 7},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("j"), alSym("i64"), []any{alSym("-"), alSym("lim"), 1}}},
							[]any{
								alSym("while"),
								[]any{alSym(">="), alSym("j"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("arg"),
											alSym("val"),
											[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("j")},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), []any{alSym("val->i64"), alSym("arg")}, 7},
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("arg")}, 7}, 1},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("call-void"),
												"rt_fatal_str",
												[]any{
													alSym("call"),
													"rt_str_append2",
													[]any{
														alSym("call"),
														"rt_str_append2",
														[]any{alSym("data"), "rt_d_msg_append_arg"},
														[]any{alSym("call"), "rt_type_name", alSym("arg")},
													},
													[]any{alSym("data"), "rt_d_nl"},
												},
											},
											[]any{alSym("ret"), []any{nil}},
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("lim")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cur"),
									alSym("val"),
									[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("i")},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("cp"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
										[]any{
											alSym("hd"),
											alSym("val"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cp")}, 8},
										},
										[]any{
											alSym("nxt"),
											alSym("val"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cp")}, 16},
										},
										[]any{alSym("node"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("hd"), []any{nil}}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("val->i64"), alSym("tail")}, 7},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("head"), alSym("node")},
											[]any{alSym("set!"), alSym("tail"), alSym("node")},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("slot"),
													alSym("i64"),
													[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("tail")}, 1}, 16},
												},
											},
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("slot")}, 0, alSym("node")},
											[]any{alSym("call-void"), "rt_rem_slot", alSym("slot"), []any{alSym("val->i64"), alSym("node")}},
											[]any{alSym("set!"), alSym("tail"), alSym("node")},
										},
									},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("last"),
								alSym("val"),
								[]any{alSym("call"), "rt_variadic_arg", alSym("args"), alSym("av"), alSym("lim")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("tail")}, 7},
							[]any{alSym("ret"), alSym("last")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("slot"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("tail")}, 1}, 16},
									},
								},
								[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("slot")}, 0, alSym("last")},
								[]any{alSym("call-void"), "rt_rem_slot", alSym("slot"), []any{alSym("val->i64"), alSym("last")}},
								[]any{alSym("ret"), alSym("head")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_core_eq_self_kind",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("ret"), 2}},
				[]any{alSym("if"), []any{alSym("!="), alSym("tg"), 5}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									0,
								},
								248,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sub"), 216},
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{alSym("=="), alSym("sub"), 120},
						},
						[]any{alSym("ret"), 1},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("ret"), 2}},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_core_nan_cand",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("ret"), 1}},
				[]any{alSym("if"), []any{alSym("!="), alSym("tg"), 5}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}, 248},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 216},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("op"), 8}}},
							[]any{alSym("ret"), []any{alSym("if"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}, 0, 2}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{alSym("=="), alSym("sub"), 120},
						},
						[]any{alSym("ret"), 1},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
	}
}

// Returns the tag-5 (boxed object) step of rt_core_has_nan, spliced into its scan loop: it checks f64 boxes and unboxed
// float payloads directly and pushes NaN candidates from generic vectors onto the explicit stack.
// local
func xaAirRtCoreHasNanBoxedStep() any {
	return []any{
		alSym("if"),
		[]any{alSym("=="), alSym("tg"), 5},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 5}}},
				[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
				[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 216},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("op"), 8}}},
					[]any{
						alSym("if"),
						[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
						[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
					},
					[]any{alSym("set!"), alSym("cur"), 0},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 56},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fv"),
									alSym("f64"),
									[]any{alSym("loadx"), alSym("f64"), alSym("op"), alSym("k"), 8, 16},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
					[]any{alSym("set!"), alSym("cur"), 0},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 88},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fv"),
									alSym("f64"),
									[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("op"), alSym("k"), 4, 16}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
					[]any{alSym("set!"), alSym("cur"), 0},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 120},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
						},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fv"),
									alSym("f64"),
									[]any{alSym("loadx"), alSym("f64"), alSym("op"), alSym("k"), 8, 16},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
					[]any{alSym("set!"), alSym("cur"), 0},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 104},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("el"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("op"), alSym("k"), 8, 16},
								},
								[]any{alSym("ec"), alSym("i64"), []any{alSym("call"), "rt_core_nan_cand", alSym("el")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ec"), 2},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ec"), 1},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("s_len"), alSym("s_cap")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("ncap"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("s_cap"), 64},
														512,
														[]any{alSym("shl"), alSym("s_cap"), 1},
													},
												},
												[]any{
													alSym("ns"),
													alSym("i64"),
													[]any{alSym("sys"), alSym("mmap"), 0, []any{alSym("shl"), alSym("ncap"), 3}, 3, 34, -1, 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("u>"), alSym("ns"), -4096}},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
											},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("ns")},
												[]any{alSym("i64->ptr"), alSym("s_ptr")},
												[]any{alSym("shl"), alSym("s_len"), 3},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("s_cap"), 64},
												[]any{
													alSym("sys-void"),
													alSym("munmap"),
													alSym("s_ptr"),
													[]any{alSym("shl"), alSym("s_cap"), 3},
												},
											},
											[]any{alSym("set!"), alSym("s_ptr"), alSym("ns")},
											[]any{alSym("set!"), alSym("s_cap"), alSym("ncap")},
										},
									},
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("s_ptr")},
										alSym("s_len"),
										8,
										0,
										alSym("el"),
									},
									[]any{alSym("set!"), alSym("s_len"), []any{alSym("+"), alSym("s_len"), 1}},
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
					[]any{alSym("set!"), alSym("cur"), 0},
					[]any{alSym("continue")},
				},
			},
		},
	}
}

// Core pair and list routines rt_core_has_nan (part 4 of 6 of xa-air-rt-core-list-routines).
// local
func xaAirRtCoreListPart4() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_core_has_nan", alList(alList(alSym("root_w"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let*"), alList(alList(alSym("v_ptr"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 512))), alList(alSym("s_ptr"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 512))), alList(alSym("v_cap"), alSym("i64"), 64), alList(alSym("v_len"), alSym("i64"), 0), alList(alSym("s_cap"), alSym("i64"), 64), alList(alSym("s_len"), alSym("i64"), 0), alList(alSym("cur"), alSym("i64"), alSym("root_w")), alList(alSym("res"), alSym("i64"), 0), alList(alSym("zi"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("<"), alSym("zi"), 64), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alSym("v_ptr")), alSym("zi"), 8, 0, 0), alList(alSym("set!"), alSym("zi"), alList(alSym("+"), alSym("zi"), 1))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("if"), alList(alSym("=="), alSym("cur"), 0), alList(alSym("progn"), alList(alSym("if"), alList(alSym("=="), alSym("s_len"), 0), alList(alSym("break"))), alList(alSym("set!"), alSym("s_len"), alList(alSym("-"), alSym("s_len"), 1)), alList(alSym("set!"), alSym("cur"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("s_ptr")), alSym("s_len"), 8, 0)))), alList(alSym("let*"), alList(alList(alSym("mask"), alSym("i64"), alList(alSym("-"), alSym("v_cap"), 1)), alList(alSym("hk"), alSym("i64"), alList(alSym("shr"), alSym("cur"), 3)), alList(alSym("idx"), alSym("i64"), alList(alSym("and"), alList(alSym("*"), alList(alSym("xor"), alSym("hk"), alList(alSym("shr"), alSym("hk"), 30)), -7046029254386353131), alSym("mask"))), alList(alSym("seen"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("let"), alList(alList(alSym("ek"), alSym("i64"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("v_ptr")), alSym("idx"), 8, 0))), alList(alSym("if"), alList(alSym("=="), alSym("ek"), alSym("cur")), alList(alSym("progn"), alList(alSym("set!"), alSym("seen"), 1), alList(alSym("break")))), alList(alSym("if"), alList(alSym("=="), alSym("ek"), 0), alList(alSym("break"))), alList(alSym("set!"), alSym("idx"), alList(alSym("and"), alList(alSym("+"), alSym("idx"), 1), alSym("mask"))))), alList(alSym("if"), alList(alSym("!="), alSym("seen"), 0), alList(alSym("progn"), alList(alSym("set!"), alSym("cur"), 0), alList(alSym("continue")))), alList(alSym("if"), alList(alSym(">="), alList(alSym("shl"), alSym("v_len"), 1), alSym("v_cap")), alList(alSym("let*"), alList(alList(alSym("ncap"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alSym("v_cap"), 64), 512, alList(alSym("shl"), alSym("v_cap"), 1))), alList(alSym("nbytes"), alSym("i64"), alList(alSym("shl"), alSym("ncap"), 3)), alList(alSym("nv"), alSym("i64"), alList(alSym("sys"), alSym("mmap"), 0, alSym("nbytes"), 3, 34, -1, 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("nv"), 0), alList(alSym("u>"), alSym("nv"), -4096)), alList(alSym("progn"), alList(alSym("set!"), alSym("res"), 4), alList(alSym("break")))), alList(alSym("let"), alList(alList(alSym("nmask"), alSym("i64"), alList(alSym("-"), alSym("ncap"), 1)), alList(alSym("ri"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("<"), alSym("ri"), alSym("v_cap")), alList(alSym("let"), alList(alList(alSym("ek"), alSym("i64"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("v_ptr")), alSym("ri"), 8, 0))), alList(alSym("if"), alList(alSym("!="), alSym("ek"), 0), alList(alSym("let*"), alList(alList(alSym("rk"), alSym("i64"), alList(alSym("shr"), alSym("ek"), 3)), alList(alSym("rj"), alSym("i64"), alList(alSym("and"), alList(alSym("*"), alList(alSym("xor"), alSym("rk"), alList(alSym("shr"), alSym("rk"), 30)), -7046029254386353131), alSym("nmask")))), alList(alSym("while"), alList(alSym("!="), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nv")), alSym("rj"), 8, 0), 0), alList(alSym("set!"), alSym("rj"), alList(alSym("and"), alList(alSym("+"), alSym("rj"), 1), alSym("nmask")))), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nv")), alSym("rj"), 8, 0, alSym("ek"))))), alList(alSym("set!"), alSym("ri"), alList(alSym("+"), alSym("ri"), 1))), alList(alSym("if"), alList(alSym("!="), alSym("v_cap"), 64), alList(alSym("sys-void"), alSym("munmap"), alSym("v_ptr"), alList(alSym("shl"), alSym("v_cap"), 3))), alList(alSym("set!"), alSym("v_ptr"), alSym("nv")), alList(alSym("set!"), alSym("v_cap"), alSym("ncap")), alList(alSym("set!"), alSym("idx"), alList(alSym("and"), alList(alSym("*"), alList(alSym("xor"), alSym("hk"), alList(alSym("shr"), alSym("hk"), 30)), -7046029254386353131), alSym("nmask"))), alList(alSym("while"), alList(alSym("!="), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alSym("v_ptr")), alSym("idx"), 8, 0), 0), alList(alSym("set!"), alSym("idx"), alList(alSym("and"), alList(alSym("+"), alSym("idx"), 1), alSym("nmask"))))))), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alSym("v_ptr")), alSym("idx"), 8, 0, alSym("cur")), alList(alSym("set!"), alSym("v_len"), alList(alSym("+"), alSym("v_len"), 1))), alList(alSym("let"), alList(alList(alSym("tg"), alSym("i64"), alList(alSym("and"), alSym("cur"), 7))), alList(alSym("if"), alList(alSym("=="), alSym("tg"), 1), alList(alSym("let*"), alList(alList(alSym("op"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("-"), alSym("cur"), 1))), alList(alSym("hd"), alSym("i64"), alList(alSym("load"), alSym("i64"), alSym("op"), 8)), alList(alSym("tl"), alSym("i64"), alList(alSym("load"), alSym("i64"), alSym("op"), 16)), alList(alSym("hc"), alSym("i64"), alList(alSym("call"), "rt_core_nan_cand", alSym("hd")))), alList(alSym("if"), alList(alSym("=="), alSym("hc"), 2), alList(alSym("progn"), alList(alSym("set!"), alSym("res"), 1), alList(alSym("break")))), alList(alSym("if"), alList(alSym("=="), alSym("hc"), 1), alList(alSym("progn"), alList(alSym("if"), alList(alSym(">="), alSym("s_len"), alSym("s_cap")), alList(alSym("let*"), alList(alList(alSym("ncap"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alSym("s_cap"), 64), 512, alList(alSym("shl"), alSym("s_cap"), 1))), alList(alSym("ns"), alSym("i64"), alList(alSym("sys"), alSym("mmap"), 0, alList(alSym("shl"), alSym("ncap"), 3), 3, 34, -1, 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("ns"), 0), alList(alSym("u>"), alSym("ns"), -4096)), alList(alSym("progn"), alList(alSym("set!"), alSym("res"), 4), alList(alSym("break")))), alList(alSym("memcpy"), alList(alSym("i64->ptr"), alSym("ns")), alList(alSym("i64->ptr"), alSym("s_ptr")), alList(alSym("shl"), alSym("s_len"), 3)), alList(alSym("if"), alList(alSym("!="), alSym("s_cap"), 64), alList(alSym("sys-void"), alSym("munmap"), alSym("s_ptr"), alList(alSym("shl"), alSym("s_cap"), 3))), alList(alSym("set!"), alSym("s_ptr"), alSym("ns")), alList(alSym("set!"), alSym("s_cap"), alSym("ncap")))), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alSym("s_ptr")), alSym("s_len"), 8, 0, alSym("hd")), alList(alSym("set!"), alSym("s_len"), alList(alSym("+"), alSym("s_len"), 1)))), alList(alSym("let"), alList(alList(alSym("tc_c"), alSym("i64"), alList(alSym("call"), "rt_core_nan_cand", alSym("tl")))), alList(alSym("if"), alList(alSym("=="), alSym("tc_c"), 2), alList(alSym("progn"), alList(alSym("set!"), alSym("res"), 1), alList(alSym("break")))), alList(alSym("if"), alList(alSym("=="), alSym("tc_c"), 1), alList(alSym("progn"), alList(alSym("set!"), alSym("cur"), alSym("tl")), alList(alSym("continue"))))), alList(alSym("set!"), alSym("cur"), 0), alList(alSym("continue")))), alUnquote(xaAirRtCoreHasNanBoxedStep()), alList(alSym("set!"), alSym("cur"), 0))), alList(alSym("if"), alList(alSym("!="), alSym("v_cap"), 64), alList(alSym("sys-void"), alSym("munmap"), alSym("v_ptr"), alList(alSym("shl"), alSym("v_cap"), 3))), alList(alSym("if"), alList(alSym("!="), alSym("s_cap"), 64), alList(alSym("sys-void"), alSym("munmap"), alSym("s_ptr"), alList(alSym("shl"), alSym("s_cap"), 3))), alList(alSym("if"), alList(alSym("=="), alSym("res"), 4), alList(alSym("progn"), alList(alSym("call-void"), "rt_gc_oom"), alList(alSym("ret"), 0))), alList(alSym("ret"), alSym("res"))))))
}

// Core pair and list routines rt_equal_bool through rt_equal_slow (part 5 of 6 of xa-air-rt-core-list-routines).
// local
func xaAirRtCoreListPart5() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_equal_bool",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ca"), alSym("val"), alSym("a")},
					[]any{alSym("cb"), alSym("val"), alSym("b")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("ca")}},
							[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("cb")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("wa"), alSym("wb")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("t0"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}}},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("t0"), 1}, []any{alSym("!="), alSym("t0"), 5}},
									[]any{alSym("ret"), 1},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("sk"), alSym("i64"), []any{alSym("call"), "rt_core_eq_self_kind", alSym("wa")}}},
									[]any{alSym("if"), []any{alSym("=="), alSym("sk"), 0}, []any{alSym("ret"), 1}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sk"), 2},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("call"), "rt_core_has_nan", alSym("wa")}, 0},
												1,
												0,
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}},
								[]any{alSym("tb"), alSym("i64"), []any{alSym("and"), alSym("wb"), 7}},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("ta"), alSym("tb")}, []any{alSym("ret"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ta"), 2},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("oa"), alSym("i64"), []any{alSym("-"), alSym("wa"), 2}},
										[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), alSym("wb"), 2}},
										[]any{
											alSym("la"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oa")}, 8},
										},
										[]any{
											alSym("lb"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob")}, 8},
										},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("pa"), alSym("i64"), []any{alSym("+"), alSym("oa"), 16}},
											[]any{alSym("pb"), alSym("i64"), []any{alSym("+"), alSym("ob"), 16}},
											[]any{alSym("k"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("la"), 8},
											[]any{
												alSym("progn"),
												[]any{
													alSym("while"),
													[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("la")},
													[]any{
														alSym("if"),
														[]any{
															alSym("!="),
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pa"), alSym("k")}},
																0,
															},
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pb"), alSym("k")}},
																0,
															},
														},
														[]any{alSym("ret"), 0},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pa"), []any{alSym("-"), alSym("la"), 8}}},
															0,
														},
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pb"), []any{alSym("-"), alSym("la"), 8}}},
															0,
														},
													},
													[]any{alSym("ret"), 0},
												},
												[]any{alSym("ret"), 1},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("la"), 4},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pa")}, 0},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pb")}, 0},
														},
													},
													[]any{alSym("ret"), 0},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pa"), []any{alSym("-"), alSym("la"), 4}}},
																0,
															},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pb"), []any{alSym("-"), alSym("la"), 4}}},
																0,
															},
														},
													},
													[]any{alSym("ret"), 0},
												},
												[]any{alSym("ret"), 1},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("la")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ba"),
														alSym("i8"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pa")}, alSym("k")},
													},
													[]any{
														alSym("bb"),
														alSym("i8"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pb")}, alSym("k")},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("zext"), alSym("i64"), alSym("ba")},
														[]any{alSym("zext"), alSym("i64"), alSym("bb")},
													},
													[]any{alSym("ret"), 0},
												},
												[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
											},
										},
									},
									[]any{alSym("ret"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ta"), 3},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("sa"), alSym("val"), []any{alSym("call"), "rt_b_symbol_to_string", alSym("ca")}},
										[]any{alSym("sb"), alSym("val"), []any{alSym("call"), "rt_b_symbol_to_string", alSym("cb")}},
									},
									[]any{alSym("tailcall"), "rt_equal_bool", alSym("sa"), alSym("sb")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ta"), 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("ha"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 1}},
												8,
											},
										},
										[]any{
											alSym("hb"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 1}},
												8,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("call"), "rt_equal_bool", alSym("ha"), alSym("hb")}, 0},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("set!"),
										alSym("ca"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 1}},
											16,
										},
									},
									[]any{
										alSym("set!"),
										alSym("cb"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 1}},
											16,
										},
									},
									[]any{alSym("continue")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ta"), 5},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("pa_i"), alSym("i64"), []any{alSym("-"), alSym("wa"), 5}},
										[]any{alSym("pb_i"), alSym("i64"), []any{alSym("-"), alSym("wb"), 5}},
										[]any{
											alSym("ha"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 0},
										},
										[]any{
											alSym("hb"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 0},
										},
										[]any{alSym("suba"), alSym("i64"), []any{alSym("and"), alSym("ha"), 248}},
										[]any{alSym("subb"), alSym("i64"), []any{alSym("and"), alSym("hb"), 248}},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("suba"), alSym("subb")}, []any{alSym("ret"), 0}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("suba"), 216},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{
													alSym("f=="),
													[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
													[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
												1,
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("suba"), 56},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("la"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
												},
												[]any{
													alSym("lb"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
											},
											[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k"), alSym("i64"), 0}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), alSym("la")},
													[]any{
														alSym("if"),
														[]any{
															alSym("not"),
															[]any{
																alSym("f=="),
																[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pa_i")}, alSym("k"), 8, 16},
																[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pb_i")}, alSym("k"), 8, 16},
															},
														},
														[]any{alSym("ret"), 0},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
												[]any{alSym("ret"), 1},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("suba"), 88},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("la"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
												},
												[]any{
													alSym("lb"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
											},
											[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k"), alSym("i64"), 0}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), alSym("la")},
													[]any{
														alSym("if"),
														[]any{
															alSym("not"),
															[]any{
																alSym("f=="),
																[]any{
																	alSym("f32->f64"),
																	[]any{alSym("loadx"), alSym("f32"), []any{alSym("i64->ptr"), alSym("pa_i")}, alSym("k"), 4, 16},
																},
																[]any{
																	alSym("f32->f64"),
																	[]any{alSym("loadx"), alSym("f32"), []any{alSym("i64->ptr"), alSym("pb_i")}, alSym("k"), 4, 16},
																},
															},
														},
														[]any{alSym("ret"), 0},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
												[]any{alSym("ret"), 1},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("suba"), 120},
										[]any{
											alSym("progn"),
											[]any{alSym("if"), []any{alSym("!="), alSym("ha"), alSym("hb")}, []any{alSym("ret"), 0}},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("s0a"),
														alSym("val"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
													},
													[]any{
														alSym("s0b"),
														alSym("val"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("val->i64"), alSym("s0a")},
														[]any{alSym("val->i64"), alSym("s0b")},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_equal_bool", alSym("s0a"), alSym("s0b")}, 0},
														[]any{alSym("ret"), 0},
													},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("n"),
														alSym("i64"),
														[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("ha"), 8}, 16}, 3},
													},
													[]any{alSym("k"), alSym("i64"), 0},
												},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), alSym("n")},
													[]any{
														alSym("let"),
														[]any{
															[]any{alSym("pa_c"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 5}},
															[]any{alSym("pb_c"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 5}},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("not"),
																[]any{
																	alSym("f=="),
																	[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pa_c")}, alSym("k"), 8, 16},
																	[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pb_c")}, alSym("k"), 8, 16},
																},
															},
															[]any{alSym("ret"), 0},
														},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
												[]any{alSym("ret"), 1},
											},
										},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("suba"), 104}, []any{alSym("ret"), 0}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("la"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
											},
											[]any{
												alSym("lb"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
											},
										},
										[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("k"), alSym("i64"), 0}},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("k"), alSym("la")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("ea"),
															alSym("val"),
															[]any{
																alSym("loadx"),
																alSym("val"),
																[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 5}},
																alSym("k"),
																8,
																16,
															},
														},
														[]any{
															alSym("eb"),
															alSym("val"),
															[]any{
																alSym("loadx"),
																alSym("val"),
																[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 5}},
																alSym("k"),
																8,
																16,
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_equal_bool", alSym("ea"), alSym("eb")}, 0},
														[]any{alSym("ret"), 0},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
											},
										},
										[]any{alSym("ret"), 1},
									},
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_equal_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_equal_bool", alSym("a"), alSym("b")}, 0},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
	}
}

// Core pair and list routines rt_b_equal (part 6 of 6 of xa-air-rt-core-list-routines).
// local
func xaAirRtCoreListPart6() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_equal",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wa"), alSym("wb")},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 3}, 1},
							[]any{alSym("ret"), []any{alSym("true")}},
						},
						[]any{alSym("tailcall"), "rt_equal_slow", alSym("a"), alSym("b")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("xor"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ta"), 2},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("tailcall"), "rt_equal_slow", alSym("a"), alSym("b")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("la"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 6},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										alSym("la"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 6},
									},
									[]any{alSym("ret"), []any{nil}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("la"), 0},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("la"), 8},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("diff"),
												alSym("i64"),
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
												},
											},
											[]any{
												alSym("mask"),
												alSym("i64"),
												[]any{alSym("shr"), -1, []any{alSym("shl"), []any{alSym("-"), 8, alSym("la")}, 3}},
											},
										},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("and"), alSym("diff"), alSym("mask")}, 0},
												[]any{alSym("true")},
												[]any{nil},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("la"), 16},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d0"),
												alSym("i64"),
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
												},
											},
											[]any{
												alSym("d1"),
												alSym("i64"),
												[]any{
													alSym("xor"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
														6,
													},
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
														6,
													},
												},
											},
										},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("or"), alSym("d0"), alSym("d1")}, 0},
												[]any{alSym("true")},
												[]any{nil},
											},
										},
									},
								},
								[]any{
									alSym("impl"),
									[]any{
										alSym("x86-64"),
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), 14}}},
												[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), 14}}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u<="), alSym("la"), 32},
												[]any{
													alSym("ret"),
													[]any{
														alSym("select"),
														[]any{
															alSym("=="),
															[]any{
																alSym("and"),
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pa"), 0},
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pb"), 0},
																	},
																},
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("pa"),
																			[]any{alSym("-"), alSym("la"), 16},
																		},
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("pb"),
																			[]any{alSym("-"), alSym("la"), 16},
																		},
																	},
																},
															},
															65535,
														},
														[]any{alSym("true")},
														[]any{nil},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("u>="), alSym("la"), 64},
													[]any{
														alSym("!="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
															0,
														},
														0,
													},
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("if"),
														[]any{
															alSym("!="),
															[]any{
																alSym("and"),
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 32},
																			alSym("pa"),
																			[]any{alSym("-"), alSym("la"), 64},
																		},
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 32},
																			alSym("pb"),
																			[]any{alSym("-"), alSym("la"), 64},
																		},
																	},
																},
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 32},
																			alSym("pa"),
																			[]any{alSym("-"), alSym("la"), 32},
																		},
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 32},
																			alSym("pb"),
																			[]any{alSym("-"), alSym("la"), 32},
																		},
																	},
																},
															},
															4294967295,
														},
														[]any{alSym("progn"), []any{alSym("vzeroupper")}, []any{alSym("ret"), []any{nil}}},
													},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("la"), 1}, 6}}},
														[]any{
															alSym("while"),
															[]any{alSym(">"), alSym("k"), 0},
															[]any{
																alSym("if"),
																[]any{
																	alSym("!="),
																	[]any{
																		alSym("and"),
																		[]any{
																			alSym("vmask"),
																			[]any{
																				alSym("veq"),
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("pa"), 0},
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("pb"), 0},
																			},
																		},
																		[]any{
																			alSym("vmask"),
																			[]any{
																				alSym("veq"),
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("pa"), 32},
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("pb"), 32},
																			},
																		},
																	},
																	4294967295,
																},
																[]any{alSym("progn"), []any{alSym("vzeroupper")}, []any{alSym("ret"), []any{nil}}},
															},
															[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
															[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
															[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
														},
													},
													[]any{alSym("vzeroupper")},
													[]any{alSym("ret"), []any{alSym("true")}},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("and"),
														[]any{
															alSym("vmask"),
															[]any{
																alSym("veq"),
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pa"),
																	[]any{alSym("-"), alSym("la"), 32},
																},
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pb"),
																	[]any{alSym("-"), alSym("la"), 32},
																},
															},
														},
														[]any{
															alSym("vmask"),
															[]any{
																alSym("veq"),
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pa"),
																	[]any{alSym("-"), alSym("la"), 16},
																},
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pb"),
																	[]any{alSym("-"), alSym("la"), 16},
																},
															},
														},
													},
													65535,
												},
												[]any{alSym("ret"), []any{nil}},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("la"), 1}, 5}}},
												[]any{
													alSym("while"),
													[]any{alSym(">"), alSym("k"), 0},
													[]any{
														alSym("if"),
														[]any{
															alSym("!="),
															[]any{
																alSym("and"),
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pa"), 0},
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pb"), 0},
																	},
																},
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pa"), 16},
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pb"), 16},
																	},
																},
															},
															65535,
														},
														[]any{alSym("ret"), []any{nil}},
													},
													[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
													[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
													[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
												},
											},
											[]any{alSym("ret"), []any{alSym("true")}},
										},
									},
									[]any{
										alSym("aarch64"),
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), 14}}},
												[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), 14}}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u<="), alSym("la"), 32},
												[]any{
													alSym("ret"),
													[]any{
														alSym("select"),
														[]any{
															alSym("=="),
															[]any{
																alSym("vred"),
																alSym("max"),
																[]any{
																	alSym("vadd"),
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pa"), 0},
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pb"), 0},
																	},
																	[]any{
																		alSym("veq"),
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("pa"),
																			[]any{alSym("-"), alSym("la"), 16},
																		},
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("pb"),
																			[]any{alSym("-"), alSym("la"), 16},
																		},
																	},
																},
															},
															-2,
														},
														[]any{alSym("true")},
														[]any{nil},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("vred"),
														alSym("max"),
														[]any{
															alSym("vadd"),
															[]any{
																alSym("veq"),
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pa"),
																	[]any{alSym("-"), alSym("la"), 32},
																},
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pb"),
																	[]any{alSym("-"), alSym("la"), 32},
																},
															},
															[]any{
																alSym("veq"),
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pa"),
																	[]any{alSym("-"), alSym("la"), 16},
																},
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("pb"),
																	[]any{alSym("-"), alSym("la"), 16},
																},
															},
														},
													},
													-2,
												},
												[]any{alSym("ret"), []any{nil}},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("la"), 1}, 5}}},
												[]any{
													alSym("while"),
													[]any{alSym(">"), alSym("k"), 0},
													[]any{
														alSym("if"),
														[]any{
															alSym("!="),
															[]any{
																alSym("vred"),
																alSym("max"),
																[]any{
																	alSym("vadd"),
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pa"), 0},
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pb"), 0},
																	},
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pa"), 16},
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("pb"), 16},
																	},
																},
															},
															-2,
														},
														[]any{alSym("ret"), []any{nil}},
													},
													[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
													[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
													[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
												},
											},
											[]any{alSym("ret"), []any{alSym("true")}},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("if"),
											[]any{alSym("u<="), alSym("la"), 32},
											[]any{
												alSym("ret"),
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{
															alSym("=="),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
														},
														[]any{
															alSym("=="),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 22},
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 22},
														},
														[]any{
															alSym("=="),
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
																-2,
															},
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
																-2,
															},
														},
														[]any{
															alSym("=="),
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
																6,
															},
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
																6,
															},
														},
													},
													[]any{alSym("true")},
													[]any{nil},
												},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("k"), alSym("i64"), 0},
												[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("la"), 8}},
											},
											[]any{
												alSym("while"),
												[]any{alSym("u<"), alSym("k"), alSym("lim")},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("k")}},
															14,
														},
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("k")}},
															14,
														},
													},
													[]any{alSym("ret"), []any{nil}},
												},
												[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
											},
											[]any{
												alSym("ret"),
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("lim")}},
															14,
														},
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("lim")}},
															14,
														},
													},
													[]any{alSym("true")},
													[]any{nil},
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
							[]any{alSym("=="), alSym("ta"), 5},
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sub"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
										248,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{
										alSym("=="),
										alSym("sub"),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, -5},
											248,
										},
									},
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("sub"), 136},
										[]any{alSym("=="), alSym("sub"), 184},
										[]any{alSym("=="), alSym("sub"), 248},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("n"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											alSym("n"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
										},
										[]any{alSym("ret"), []any{nil}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("nb"),
												alSym("i64"),
												[]any{
													alSym("shl"),
													alSym("n"),
													[]any{
														alSym("select"),
														[]any{alSym("=="), alSym("sub"), 136},
														3,
														[]any{alSym("select"), []any{alSym("=="), alSym("sub"), 184}, 2, 0},
													},
												},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_eq_bytes_val",
											[]any{alSym("+"), alSym("wa"), 11},
											alSym("nb"),
											[]any{alSym("+"), alSym("wb"), 11},
											alSym("nb"),
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("shr"), 98, alSym("ta")}, 1}, 0},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{alSym("tailcall"), "rt_equal_slow", alSym("a"), alSym("b")},
				},
			},
		},
	}
}

// Returns M4a core pair/list routines (cons, car, cdr, length, nth, elt, reverse, list, append, equal).
func xaAirRtCoreListRoutines() any {
	__th_1 := xaAirRtCoreListPart6()
	__th_2 := xaAppendFast(xaAirRtCoreListPart5(), __th_1)
	__th_3 := xaAppendFast(xaAirRtCoreListPart4(), __th_2)
	__th_4 := xaAppendFast(xaAirRtCoreListPart3(), __th_3)
	__th_5 := xaAppendFast(xaAirRtCoreListPart2(), __th_4)
	return xaAppendFast(xaAirRtCoreListPart1(), __th_5)
}

// Concatenates all six M4a core portable runtime routine groups in canonical order.
func xaAirRtCoreRoutines() any {
	__th_1 := xaAirRtCoreVecIoRoutines()
	__th_2 := xaAppendFast(xaAirRtCoreStrRoutines(), __th_1)
	__th_3 := xaAppendFast(xaAirRtCoreListRoutines(), __th_2)
	__th_4 := xaAppendFast(xaAirRtCoreNumRoutines(), __th_3)
	__th_5 := xaAppendFast(xaAirRtCoreGcRoutines(), __th_4)
	return xaAppendFast(xaAirRtCoreIoErrRoutines(), __th_5)
}

// Lowers the standalone M4a core runtime module (xa_rt_core) for a given target architecture.
func xaAirRtCoreMod(target any) any {
	forms := xaAppendFast(xaAirRtCoreData(), xaAirRtCoreRoutines())
	return xaAirRtLowerMod("xa_rt_core", forms, target)
}

// AVX2 byte-range equality (`rt_w1x_eq_bytes_avx_val`) and SIMD 64-bit word fill (`rt_w1x_fill64`).
func xaAirRtW1dSimdExtraA() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1x_eq_bytes_avx_val",
			[]any{
				[]any{alSym("a"), alSym("ptr")},
				[]any{alSym("b"), alSym("ptr")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("x64-hw-leaf")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ae"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("a"), []any{alSym("-"), alSym("n"), 32}},
							},
							[]any{
								alSym("be"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("b"), []any{alSym("-"), alSym("n"), 32}},
							},
							[]any{
								alSym("z"),
								[]any{alSym("vec"), alSym("i8"), 32},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("i8"), 32}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("shl"),
									[]any{
										alSym("+"),
										[]any{
											alSym("vmask"),
											[]any{
												alSym("veq"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), 0},
											},
										},
										1,
									},
									32,
								},
								0,
							},
							[]any{alSym("progn"), []any{alSym("vzeroupper")}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("adv"),
									alSym("i64"),
									[]any{alSym("-"), 32, []any{alSym("and"), []any{alSym("ptr->i64"), alSym("a")}, 31}},
								},
								[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("adv")}},
							},
							[]any{alSym("set!"), alSym("a"), []any{alSym("ptr+"), alSym("a"), alSym("adv")}},
							[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), alSym("adv")}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("rem"), 256},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("a"), []any{alSym("ptr+"), alSym("a"), 128}},
									[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), 128}},
									[]any{
										alSym("while"),
										[]any{alSym(">="), alSym("rem"), 256},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("m0"),
													[]any{alSym("vec"), alSym("i8"), 32},
													[]any{
														alSym("vor"),
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), -128},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), -128},
														},
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), -96},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), -96},
														},
													},
												},
												[]any{
													alSym("m1"),
													[]any{alSym("vec"), alSym("i8"), 32},
													[]any{
														alSym("vor"),
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), -64},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), -64},
														},
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), -32},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), -32},
														},
													},
												},
												[]any{
													alSym("m01"),
													[]any{alSym("vec"), alSym("i8"), 32},
													[]any{alSym("vor"), alSym("m0"), alSym("m1")},
												},
												[]any{
													alSym("m2"),
													[]any{alSym("vec"), alSym("i8"), 32},
													[]any{
														alSym("vor"),
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), 0},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), 0},
														},
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), 32},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), 32},
														},
													},
												},
												[]any{
													alSym("m3"),
													[]any{alSym("vec"), alSym("i8"), 32},
													[]any{
														alSym("vor"),
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), 64},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), 64},
														},
														[]any{
															alSym("vxor"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), 96},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), 96},
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("shl"),
														[]any{
															alSym("+"),
															[]any{
																alSym("vmask"),
																[]any{
																	alSym("veq"),
																	[]any{alSym("vor"), alSym("m01"), []any{alSym("vor"), alSym("m2"), alSym("m3")}},
																	alSym("z"),
																},
															},
															1,
														},
														32,
													},
													0,
												},
												[]any{alSym("progn"), []any{alSym("vzeroupper")}, []any{alSym("ret"), []any{nil}}},
											},
										},
										[]any{alSym("set!"), alSym("a"), []any{alSym("ptr+"), alSym("a"), 256}},
										[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), 256}},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 256}},
									},
									[]any{alSym("set!"), alSym("a"), []any{alSym("ptr+"), alSym("a"), -128}},
									[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), -128}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">="), alSym("rem"), 32},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("shl"),
											[]any{
												alSym("+"),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("veq"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("a"), 0},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("b"), 0},
													},
												},
												1,
											},
											32,
										},
										0,
									},
									[]any{alSym("progn"), []any{alSym("vzeroupper")}, []any{alSym("ret"), []any{nil}}},
								},
								[]any{alSym("set!"), alSym("a"), []any{alSym("ptr+"), alSym("a"), 32}},
								[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), 32}},
								[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("rem"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("shl"),
											[]any{
												alSym("+"),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("veq"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("ae"), 0},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("be"), 0},
													},
												},
												1,
											},
											32,
										},
										0,
									},
									[]any{alSym("progn"), []any{alSym("vzeroupper")}, []any{alSym("ret"), []any{nil}}},
								},
							},
						},
						[]any{alSym("vzeroupper")},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_bytes_val",
						[]any{alSym("ptr->i64"), alSym("a")},
						alSym("n"),
						[]any{alSym("ptr->i64"), alSym("b")},
						alSym("n"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1x_eq_bytes_avx",
			[]any{
				[]any{alSym("pa"), alSym("i64")},
				[]any{alSym("pb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("select"),
					[]any{
						alSym("=="),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("call"),
								"rt_w1x_eq_bytes_avx_val",
								[]any{alSym("i64->ptr"), alSym("pa")},
								[]any{alSym("i64->ptr"), alSym("pb")},
								alSym("n"),
							},
						},
						7,
					},
					0,
					1,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1x_fill64",
			[]any{
				[]any{alSym("dp"), alSym("ptr")},
				[]any{alSym("nw"), alSym("i64")},
				[]any{alSym("w64"), alSym("i64")},
				[]any{alSym("res"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("nw"), 16},
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
								0,
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("v"),
									[]any{alSym("vec"), alSym("i64"), 4},
									[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i64"), 4}, alSym("w64")},
								},
								[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("nw"), 4}},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("k"), 0},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 0, alSym("v")},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 32, alSym("v")},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 64, alSym("v")},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 96, alSym("v")},
								[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 128}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("and"), []any{alSym("shr"), alSym("nw"), 2}, 3}},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("k"), 0},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 0, alSym("v")},
								[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
							},
							[]any{alSym("vzeroupper")},
							[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("nw"), 3}},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("k"), 0},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
								[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
							},
							[]any{alSym("ret"), alSym("res")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v"),
								[]any{alSym("vec"), alSym("i64"), 2},
								[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i64"), 2}, alSym("w64")},
							},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("nw"), 3}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 0, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 16, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 32, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 48, alSym("v")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), []any{alSym("shr"), alSym("nw"), 1}, 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 0, alSym("v")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 16}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("nw"), 1}, 0},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v"),
								[]any{alSym("vec"), alSym("i64"), 2},
								[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i64"), 2}, alSym("w64")},
							},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("nw"), 3}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 0, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 16, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 32, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 48, alSym("v")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), []any{alSym("shr"), alSym("nw"), 1}, 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 0, alSym("v")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 16}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("nw"), 1}, 0},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("nw"), 2}}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("w64")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("w64")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("w64")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("nw"), 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
	}
}

// AVX2 exact 128-bit i64-vec sum kernel (`rt_w1x_i64_sum_avx`): sums sign-extended lo32/hi32 lanes via vpmovsxdq +
// vpaddq and counts negative low halves via vmovmskps + popcnt, then folds to an inline fixnum or BigInt.
func xaAirRtW1dSimdExtraB() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1x_i64_sum_avx",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("s0"),
								[]any{alSym("vec"), alSym("i64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("i64"), 4}},
							},
							[]any{
								alSym("s1"),
								[]any{alSym("vec"), alSym("i64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("i64"), 4}},
							},
							[]any{
								alSym("s2"),
								[]any{alSym("vec"), alSym("i64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("i64"), 4}},
							},
							[]any{
								alSym("s3"),
								[]any{alSym("vec"), alSym("i64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("i64"), 4}},
							},
							[]any{alSym("c"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 4}},
							[]any{alSym("neg_cnt"), alSym("i64"), 0},
							[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 32}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("m0"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{
												alSym("vmask"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("c"), 0},
											},
											[]any{
												alSym("shl"),
												[]any{
													alSym("vmask"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("c"), 32},
												},
												8,
											},
										},
									},
									[]any{
										alSym("m1"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{
												alSym("vmask"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("c"), 64},
											},
											[]any{
												alSym("shl"),
												[]any{
													alSym("vmask"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("c"), 96},
												},
												8,
											},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("neg_cnt"),
									[]any{
										alSym("+"),
										alSym("neg_cnt"),
										[]any{
											alSym("popcnt"),
											[]any{
												alSym("and"),
												[]any{alSym("or"), alSym("m0"), []any{alSym("shl"), alSym("m1"), 16}},
												1431655765,
											},
										},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s0"),
								[]any{
									alSym("vadd"),
									alSym("s0"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 0},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s1"),
								[]any{
									alSym("vadd"),
									alSym("s1"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 16},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s2"),
								[]any{
									alSym("vadd"),
									alSym("s2"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 32},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s3"),
								[]any{
									alSym("vadd"),
									alSym("s3"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 48},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s0"),
								[]any{
									alSym("vadd"),
									alSym("s0"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 64},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s1"),
								[]any{
									alSym("vadd"),
									alSym("s1"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 80},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s2"),
								[]any{
									alSym("vadd"),
									alSym("s2"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 96},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s3"),
								[]any{
									alSym("vadd"),
									alSym("s3"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 112},
									},
								},
							},
							[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 128}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("n"), 8}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("m0"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{
													alSym("vmask"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("c"), 0},
												},
												[]any{
													alSym("shl"),
													[]any{
														alSym("vmask"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("c"), 32},
													},
													8,
												},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("neg_cnt"),
										[]any{
											alSym("+"),
											alSym("neg_cnt"),
											[]any{alSym("popcnt"), []any{alSym("and"), alSym("m0"), 21845}},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("s0"),
									[]any{
										alSym("vadd"),
										alSym("s0"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("i64"), 4},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 0},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("s1"),
									[]any{
										alSym("vadd"),
										alSym("s1"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("i64"), 4},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 16},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("s2"),
									[]any{
										alSym("vadd"),
										alSym("s2"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("i64"), 4},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 32},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("s3"),
									[]any{
										alSym("vadd"),
										alSym("s3"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("i64"), 4},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 48},
										},
									},
								},
								[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 64}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("n"), 4}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("neg_cnt"),
									[]any{
										alSym("+"),
										alSym("neg_cnt"),
										[]any{
											alSym("popcnt"),
											[]any{
												alSym("and"),
												[]any{
													alSym("vmask"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("c"), 0},
												},
												85,
											},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("s0"),
									[]any{
										alSym("vadd"),
										alSym("s0"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("i64"), 4},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 0},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("s1"),
									[]any{
										alSym("vadd"),
										alSym("s1"),
										[]any{
											alSym("vwiden"),
											[]any{alSym("vec"), alSym("i64"), 4},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("c"), 16},
										},
									},
								},
								[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 32}},
							},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i64"), 4},
							alSym("buf"),
							0,
							[]any{
								alSym("vadd"),
								[]any{alSym("vadd"), alSym("s0"), alSym("s1")},
								[]any{alSym("vadd"), alSym("s2"), alSym("s3")},
							},
						},
						[]any{alSym("vzeroupper")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sl"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), alSym("buf"), 0},
										[]any{alSym("load"), alSym("i64"), alSym("buf"), 16},
									},
								},
								[]any{
									alSym("sh"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("load"), alSym("i64"), alSym("buf"), 8},
											[]any{alSym("load"), alSym("i64"), alSym("buf"), 24},
										},
										alSym("neg_cnt"),
									},
								},
								[]any{alSym("r"), alSym("i64"), []any{alSym("and"), alSym("n"), 3}},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("r"), 0},
								[]any{
									alSym("set!"),
									alSym("sl"),
									[]any{
										alSym("+"),
										alSym("sl"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 0}},
									},
								},
								[]any{
									alSym("set!"),
									alSym("sh"),
									[]any{
										alSym("+"),
										alSym("sh"),
										[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 4}},
									},
								},
								[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 8}},
								[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("r"), 1}},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("l1"), alSym("i64"), []any{alSym("shl"), alSym("sh"), 32}},
									[]any{alSym("lo"), alSym("i64"), []any{alSym("+"), alSym("l1"), alSym("sl")}},
									[]any{
										alSym("hi"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("sar"), alSym("sh"), 32}, []any{alSym("sar"), alSym("sl"), 63}},
											[]any{alSym("if"), []any{alSym("u<"), alSym("lo"), alSym("l1")}, 1, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("hi"), []any{alSym("sar"), alSym("lo"), 63}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("sx"), alSym("i64"), []any{alSym("shl"), alSym("lo"), 3}}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("sar"), alSym("sx"), 3}, alSym("lo")},
											[]any{alSym("ret"), []any{alSym("fix-word"), alSym("sx")}},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_i128_to_val", alSym("lo"), alSym("hi")},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), []any{alSym("fix-word"), 0}}},
			},
		},
	}
}

