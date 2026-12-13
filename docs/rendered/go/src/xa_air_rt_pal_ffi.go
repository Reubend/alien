// [Alien pure view (go) | 34 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Enforce the foreign-memory capability gate and marshal scalar values.
// local
func xaAirRtPalFfiScalars() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_sb_cap_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_sb_cap_err"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_sb_cap_i64",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_sb_cap_err"},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_trap_msg",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_fatal_str", alSym("msg")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_i64_to_val",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_i64_to_val", alSym("x")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_u64_to_val",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_u64_to_val", alSym("x")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_i64",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_val_to_raw_i64", alSym("v")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_u64",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("n"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("ret"), alSym("n")},
					},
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
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("sign"), 0}, []any{alSym("u>"), alSym("nl"), 2}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("u"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nl"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 24}}}},
								[]any{
									alSym("set!"),
									alSym("u"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("nl"), 2},
									[]any{
										alSym("set!"),
										alSym("u"),
										[]any{
											alSym("or"),
											alSym("u"),
											[]any{
												alSym("shl"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 4}},
												32,
											},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("u")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_i32",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("x"), -2147483648},
						[]any{alSym(">"), alSym("x"), 2147483647},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("ret"), alSym("x")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_u32",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("x"), 4294967295},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("ret"), alSym("x")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_f64",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_f64_unbox", alSym("v")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_f32",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f32")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("d"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("v")}}},
				[]any{alSym("ret"), []any{alSym("f64->f32"), alSym("d")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_bool",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("v")}, 7},
				[]any{alSym("ret"), 0},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_box_f64",
			[]any{[]any{alSym("x"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_f64_box", alSym("x")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_bool_to_val",
			[]any{[]any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("b"), 0},
				[]any{alSym("ret"), []any{nil}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
						0,
					},
				},
			},
		},
	}
}

// Marshal C strings and unwind temporary allocations.
// local
func xaAirRtPalFfiStringsAndCleanup() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_cstr_to_val",
			[]any{[]any{alSym("p"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("p"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), 0}, []any{alSym("found"), alSym("i64"), 0}},
				[]any{
					alSym("impl"),
					[]any{
						alSym("wasm32"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{alSym("shl"), []any{alSym("call"), "rt_wasm_memory_size"}, 16},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("p"), alSym("top")},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("n"), 16777216},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("n"), []any{alSym("-"), alSym("top"), alSym("p")}},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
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
												alSym("i8"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("n")}},
												0,
											},
										},
										0,
									},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("found"), 1}, []any{alSym("break")}},
								},
								[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
							},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("n"), 16777216},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("+"), alSym("p"), alSym("n")}, alSym("p")},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_ptr_ovf"}},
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
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("n")}},
											0,
										},
									},
									0,
								},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("found"), 1}, []any{alSym("break")}},
							},
							[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("found"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_cstr_term"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
						[]any{
							alSym("dst"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("dst")},
							[]any{alSym("i64->ptr"), alSym("p")},
							alSym("n"),
						},
					},
					[]any{alSym("ret"), alSym("s")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_cbytes_to_val",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym(">"), alSym("n"), 1073741824}},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("n"), 0},
				[]any{alSym("tailcall"), "rt_str_alloc", 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("p"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
					[]any{
						alSym("dst"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
					},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("dst")},
					[]any{alSym("i64->ptr"), alSym("p")},
					alSym("n"),
				},
				[]any{alSym("ret"), alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_cstr_buf",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_i64"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 2},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_str"}, []any{alSym("ret"), 0}},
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
						[]any{alSym("src"), alSym("i64"), []any{alSym("+"), alSym("obj"), 16}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("slen"), 268435456},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<="), []any{alSym("+"), alSym("i"), 8}, alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("x"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), alSym("i")}},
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
											[]any{alSym("-"), alSym("x"), 72340172838076673},
											[]any{alSym("xor"), alSym("x"), -1},
										},
										-9187201950435737472,
									},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_cstr_nul"}},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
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
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), alSym("i")}},
										0,
									},
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_cstr_nul"}},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("slen"), 1024},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70080}},
										0,
									},
								},
								[]any{
									alSym("need"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), alSym("slen"), 32}, -16},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("top"), 0},
									[]any{alSym("u<="), []any{alSym("+"), alSym("top"), alSym("need")}, 2048},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("node"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 70144}, alSym("top")},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("node")},
										0,
										[]any{alSym("tc-load"), alSym("ffi-cleanup-top")},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("node")}, 8, 0},
									[]any{alSym("tc-store"), alSym("ffi-cleanup-top"), alSym("node")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70080}},
										0,
										[]any{alSym("+"), alSym("top"), alSym("need")},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("slen"), 0},
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 16}},
											[]any{alSym("i64->ptr"), alSym("src")},
											alSym("slen"),
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("node"), 16}, alSym("slen")}},
										0,
										[]any{alSym("trunc"), alSym("i8"), 0},
									},
									[]any{alSym("ret"), []any{alSym("+"), alSym("node"), 16}},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("tot"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), alSym("slen"), 17}, 4095}, -4096},
							},
							[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon", alSym("tot")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("prev"), alSym("i64"), []any{alSym("tc-load"), alSym("ffi-cleanup-top")}}},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0, alSym("prev")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, alSym("tot")},
							[]any{alSym("tc-store"), alSym("ffi-cleanup-top"), alSym("m")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("slen"), 0},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 16}},
								[]any{alSym("i64->ptr"), alSym("src")},
								alSym("slen"),
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 16}, alSym("slen")}},
							0,
							[]any{alSym("trunc"), alSym("i8"), 0},
						},
						[]any{alSym("ret"), []any{alSym("+"), alSym("m"), 16}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_cleanup_free_node",
			[]any{[]any{alSym("node"), alSym("i64")}, []any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sz"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70080}},
						0,
						[]any{alSym("-"), alSym("node"), []any{alSym("+"), alSym("tc"), 70144}},
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sz"), 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("node")}},
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("np"), 16, 0},
					[]any{alSym("store"), alSym("i64"), alSym("np"), 24, 0},
					[]any{alSym("store"), alSym("i64"), alSym("np"), 32, 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 74224}},
						0,
						[]any{alSym("load"), alSym("i64"), alSym("np"), 40},
					},
					[]any{alSym("ret")},
				},
			},
			[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("node"), alSym("sz")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_cleanup_pop_one",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("tc-load"), alSym("ffi-cleanup-top")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("prev"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{
								alSym("sz"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{alSym("tc-store"), alSym("ffi-cleanup-top"), alSym("prev")},
						[]any{alSym("call-void"), "rt_ffi_cleanup_free_node", alSym("cur"), alSym("sz")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_cleanup_unwind",
			[]any{[]any{alSym("target_top"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("tc-load"), alSym("ffi-cleanup-top")}}},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{alSym("!="), alSym("cur"), alSym("target_top")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("prev"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{
								alSym("sz"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{alSym("tc-store"), alSym("ffi-cleanup-top"), alSym("prev")},
						[]any{alSym("call-void"), "rt_ffi_cleanup_free_node", alSym("cur"), alSym("sz")},
						[]any{alSym("set!"), alSym("cur"), alSym("prev")},
					},
				},
				[]any{alSym("tc-store"), alSym("ffi-cleanup-top"), alSym("target_top")},
			},
		},
	}
}

// Track FFI errors and implement checked pointer arithmetic.
// local
func xaAirRtPalFfiErrorsAndPointers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_err_active_add",
			[]any{[]any{alSym("delta"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("xadd"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_err_active"}},
						0,
						alSym("delta"),
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_set_last_err",
			[]any{[]any{alSym("msg_ptr"), alSym("i64")}, []any{alSym("msg_len"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("dst"), alSym("i64"), []any{alSym("+"), alSym("tc"), 65536}},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("msg_len"), 0},
							0,
							[]any{alSym("if"), []any{alSym(">"), alSym("msg_len"), 1023}, 1023, alSym("msg_len")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("msg_ptr"), 0}, []any{alSym(">"), alSym("n"), 0}},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("dst")},
						[]any{alSym("i64->ptr"), alSym("msg_ptr")},
						alSym("n"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), alSym("n")}},
					0,
					[]any{alSym("trunc"), alSym("i8"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("ffi-last-err")}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("ffi-last-err"), 1},
						[]any{alSym("call-void"), "rt_lib_err_active_add", 1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_clear_last_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("ffi-last-err")}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("tc-store"), alSym("ffi-last-err"), 0},
					[]any{alSym("call-void"), "rt_lib_err_active_add", -1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_set_last_err_val",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_ffi_handle_poison_busy"},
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
						alSym("let*"),
						[]any{
							[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_ffi_set_last_err",
							[]any{alSym("+"), alSym("obj"), 16},
							alSym("slen"),
						},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("fb"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ffi_generic_err"}}, 2},
						},
						[]any{
							alSym("fblen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fb")}, 8},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_ffi_set_last_err",
						[]any{alSym("+"), alSym("fb"), 16},
						alSym("fblen"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_ptr_add_raw",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("off"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("p"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("top"),
								alSym("i64"),
								[]any{alSym("shl"), []any{alSym("call"), "rt_wasm_memory_size"}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("p"), alSym("top")},
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("off"), 0},
									[]any{alSym("u>"), alSym("off"), []any{alSym("-"), alSym("top"), alSym("p")}},
								},
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("off"), 0},
									[]any{alSym("u>"), []any{alSym("-"), 0, alSym("off")}, alSym("p")},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), 0},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("progn")}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("res"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("off")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">="), alSym("off"), 0},
						[]any{alSym("u<"), alSym("res"), alSym("p")},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_ptr_ovf"}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("off"), 0},
						[]any{alSym("u>"), alSym("res"), alSym("p")},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_ptr_ovf"}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_ptr_add",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("progn")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
							[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
								[]any{alSym(">"), alSym("wp"), 0},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("sum"), 0},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("wo"), 0},
											[]any{alSym(">="), alSym("sum"), alSym("wp")},
											[]any{alSym("<="), alSym("sum"), alSym("wp")},
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), alSym("sum")}},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("res"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{alSym("tailcall"), "rt_ffi_u64_to_val", alSym("res")},
			},
		},
	}
}

// Read and write foreign byte buffers and decode foreign strings.
// local
func xaAirRtPalFfiBytesAndStrings() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_bytes",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 7}, -8},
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
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
							[]any{
								alSym("impl"),
								[]any{
									alSym("aarch64"),
									[]any{
										alSym("call"),
										"rt_ffi_memcpy_raw",
										[]any{alSym("+"), alSym("raw"), 16},
										alSym("p"),
										alSym("n"),
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("raw"), 16}},
										[]any{alSym("i64->ptr"), alSym("p")},
										alSym("n"),
									},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("raw"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_bytes",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("capv"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{alSym("tailcall"), "rt_ffi_write_bytes_slow", alSym("pv"), alSym("capv"), alSym("b")},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
							[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("capv")}},
							[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wc")}, 7}, 0},
								[]any{alSym(">"), alSym("wp"), 0},
								[]any{alSym("u<="), alSym("wc"), 2147483648},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("wb"), 7}}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tg"), 2},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("wb"), 2}},
											[]any{
												alSym("n"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u<="), alSym("n"), []any{alSym("shr"), alSym("wc"), 3}},
											[]any{
												alSym("tailcall"),
												"rt_ffi_memcpy_raw",
												[]any{alSym("shr"), alSym("wp"), 3},
												[]any{alSym("+"), alSym("obj"), 16},
												alSym("n"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("tg"), 5},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("wb"), 5}},
												[]any{
													alSym("hdr"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 248},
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
														[]any{alSym("u<="), alSym("n"), []any{alSym("shr"), alSym("wc"), 3}},
														[]any{
															alSym("tailcall"),
															"rt_ffi_memcpy_raw",
															[]any{alSym("shr"), alSym("wp"), 3},
															[]any{alSym("+"), alSym("obj"), 16},
															alSym("n"),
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
			[]any{alSym("tailcall"), "rt_ffi_write_bytes_slow", alSym("pv"), alSym("capv"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_bytes_slow",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("capv"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("capv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
						[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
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
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 248},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_not_u8v_or_str"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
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
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("cap"), 0},
										[]any{alSym("u>"), alSym("n"), alSym("cap")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("n"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), alSym("p")},
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 16}},
											alSym("n"),
										},
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("tg"), 2},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_not_u8v_or_str"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("cap"), 0},
								[]any{alSym("u>"), alSym("n"), alSym("cap")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("n"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("p")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 16}},
									alSym("n"),
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_str",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
						[]any{
							alSym("dst"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("impl"),
							[]any{
								alSym("aarch64"),
								[]any{alSym("call"), "rt_ffi_memcpy_raw", alSym("dst"), alSym("p"), alSym("n")},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{alSym("i64->ptr"), alSym("p")},
									alSym("n"),
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("s")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_cstr",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("maxv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("max_n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("maxv")}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("p"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("max_n"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("lim"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym(">"), alSym("max_n"), 16777216}, 16777216, alSym("max_n")},
						},
						[]any{alSym("top"), alSym("i64"), 0},
						[]any{alSym("n"), alSym("i64"), 0},
						[]any{alSym("found"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("set!"),
								alSym("top"),
								[]any{alSym("shl"), []any{alSym("call"), "rt_wasm_memory_size"}, 16},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("p"), alSym("top")},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
						[]any{alSym("portable"), []any{alSym("progn")}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("n"), alSym("lim")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("addr"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("n")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("n"), 0},
									[]any{alSym("u<"), alSym("addr"), alSym("p")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_ptr_ovf"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("wasm32"),
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("addr"), alSym("top")},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
											[]any{alSym("ret"), []any{nil}},
										},
									},
								},
								[]any{alSym("portable"), []any{alSym("progn")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
									},
									0,
								},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("found"), 1}, []any{alSym("break")}},
							},
						},
						[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("found"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_cstr_term"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
							[]any{
								alSym("dst"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("n"), 0},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("dst")},
								[]any{alSym("i64->ptr"), alSym("p")},
								alSym("n"),
							},
						},
						[]any{alSym("ret"), alSym("s")},
					},
				},
			},
		},
	}
}

// Read and write foreign i64 and f64 values.
// Non-allocating (nogc) fixed-width scalar FFI reads/writes (`ffi-read-i64-fx`, `ffi-read-i32`, `ffi-read-u32`, `ffi-write-i32`).
// Unlike `rt_ffi_read_i64`, `rt_ffi_read_i64_fx` traps on 61-bit fixnum overflow instead of allocating a BigInt,
// preserving `nogc` and `no-heap-regs` across FFI callers.
// local
func xaAirRtPalFfiI32AndFxScalars() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_i64_fx",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
											0,
										},
									},
									[]any{alSym("s"), alSym("i64"), []any{alSym("shl"), alSym("x"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("sar"), alSym("s"), 3}, alSym("x")},
									[]any{alSym("ret"), []any{alSym("i64->val"), alSym("s")}},
								},
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 8},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("x"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
						},
						[]any{alSym("s"), alSym("i64"), []any{alSym("shl"), alSym("x"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("sar"), alSym("s"), 3}, alSym("x")},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), alSym("s")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_i32",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("w"),
										alSym("i32"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
											0,
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("sext"), alSym("i64"), alSym("w")}, 3}},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 4},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i32"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("sext"), alSym("i64"), alSym("w")}, 3}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_u32",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("w"),
										alSym("i32"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
											0,
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("zext"), alSym("i64"), alSym("w")}, 3}},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 4},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i32"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("zext"), alSym("i64"), alSym("w")}, 3}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_i32",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("or"), alSym("wp"), alSym("wo")}, alSym("wv")},
								7,
							},
							0,
						},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}},
							[]any{alSym("iv"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
								[]any{alSym("u<="), []any{alSym("+"), alSym("iv"), 2147483648}, 6442450943},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
									[]any{alSym("trunc"), alSym("i32"), alSym("iv")},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
					[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 4},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("x"), -2147483648},
						[]any{alSym(">"), alSym("x"), 4294967295},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("addr")},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("x")},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
	}
}

// Builtin (ffi-read-i64 p off): signed 64-bit load.
// local
func xaAirRtPalFfiWideScalars() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_i64",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
											0,
										},
									},
									[]any{alSym("s"), alSym("i64"), []any{alSym("shl"), alSym("x"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("sar"), alSym("s"), 3}, alSym("x")},
									[]any{alSym("ret"), []any{alSym("i64->val"), alSym("s")}},
								},
								[]any{alSym("tailcall"), "rt_i64_to_val", alSym("x")},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 8},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("x"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("x")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_i64",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("or"), alSym("wp"), alSym("wo")}, alSym("wv")},
								7,
							},
							0,
						},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
									[]any{alSym("sar"), alSym("wv"), 3},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 8},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("v")}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("addr")}, 0, alSym("x")},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_f64",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_f64_box",
								[]any{
									alSym("load"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 8},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("x"),
							alSym("f64"),
							[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
						},
					},
					[]any{alSym("tailcall"), "rt_f64_box", alSym("x")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_f64",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("x"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("v")}}},
								[]any{
									alSym("store"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
									alSym("x"),
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 8},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("x"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("v")}}},
					[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("addr")}, 0, alSym("x")},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
	}
}

// Secret key storage outside the moving GC heap: a page-aligned anonymous mapping excluded from core dumps and
// dropped from fork children, plus a wipe that the optimizer can never merge, sink or delete.
// local
func xaAirRtPalFfiSecretMemory() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_secret_alloc",
			[]any{[]any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
					[]any{alSym("lk"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("n"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("n"), []any{alSym("-"), 0, alSym("n")}},
						[]any{alSym("set!"), alSym("lk"), 1},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sz"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), alSym("n"), 4095}, -4096},
						},
						[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon", alSym("sz")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{alSym("call"), "rt_pal_madvise", alSym("m"), alSym("sz"), 16},
					[]any{alSym("call"), "rt_pal_madvise", alSym("m"), alSym("sz"), 18},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("lk"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("m")},
							0,
							[]any{alSym("call"), "rt_pal_mlock", alSym("m"), alSym("sz")},
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_u64_to_val", alSym("m")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zeroize",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("d"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("d"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("d"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("i"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("i"), alSym("n")},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("+"), alSym("d"), alSym("i")}, 7}, 0},
								},
								[]any{
									alSym("store-rel"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("i")}},
									0,
									[]any{alSym("trunc"), alSym("i8"), 0},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("n")},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("i")}},
									0,
									0,
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("n")},
								[]any{
									alSym("store-rel"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("i")}},
									0,
									[]any{alSym("trunc"), alSym("i8"), 0},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{alSym("fence")},
					},
				},
				[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("n")},
			},
		},
	}
}

// Read and write foreign u8 values and provide byte copy and fill.
// local
func xaAirRtPalFfiByteMemory() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_u8",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("b"),
										alSym("i8"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
											0,
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("zext"), alSym("i64"), alSym("b")}, 3}},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("b"),
							alSym("i8"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("zext"), alSym("i64"), alSym("b")}, 3}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_u8",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("bv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("bv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("or"), alSym("wp"), alSym("wo")}, alSym("wb")},
								7,
							},
							0,
						},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}},
							[]any{alSym("bi"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("sum"), 0},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("wo"), 0},
										[]any{alSym(">="), alSym("sum"), alSym("wp")},
										[]any{alSym("<="), alSym("sum"), alSym("wp")},
									},
								},
								[]any{alSym("and"), []any{alSym(">="), alSym("bi"), 0}, []any{alSym("<="), alSym("bi"), 255}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
									[]any{alSym("trunc"), alSym("i8"), alSym("bi")},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
					[]any{alSym("bi"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("bv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("bi"), 0}, []any{alSym(">"), alSym("bi"), 255}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					[]any{alSym("i64->ptr"), alSym("addr")},
					0,
					[]any{alSym("trunc"), alSym("i8"), alSym("bi")},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_memcpy",
			[]any{
				[]any{alSym("dstv"), alSym("val")},
				[]any{alSym("srcv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dstv")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("srcv")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("or"), alSym("wd"), alSym("ws")}, alSym("wn")},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("wd"), 0},
						[]any{alSym("<="), alSym("ws"), 0},
						[]any{alSym("u>"), alSym("wn"), 2147483648},
					},
					[]any{alSym("tailcall"), "rt_ffi_memcpy_slow", alSym("dstv"), alSym("srcv"), alSym("nv")},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_memcpy_raw",
					[]any{alSym("shr"), alSym("wd"), 3},
					[]any{alSym("shr"), alSym("ws"), 3},
					[]any{alSym("shr"), alSym("wn"), 3},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_memset",
			[]any{
				[]any{alSym("dstv"), alSym("val")},
				[]any{alSym("bv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("d"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("dstv")}},
					[]any{alSym("bi"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("bv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("d"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("bi"), 0}, []any{alSym(">"), alSym("bi"), 255}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_int_ovf"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("d"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("i"), alSym("i64"), 0},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
								[]any{alSym("bb"), alSym("i8"), []any{alSym("trunc"), alSym("i8"), alSym("bi")}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("n")},
								[]any{alSym("store"), alSym("i8"), alSym("dp"), alSym("i"), alSym("bb")},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("n")},
			},
		},
	}
}

// Copy foreign f64 arrays to and from runtime vectors.
// local
func xaAirRtPalFfiF64Vectors() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_f64_vec",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 33554432}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), []any{alSym("shl"), alSym("n"), 3}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
						[]any{alSym("raw"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("raw")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("impl"),
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("call"),
									"rt_ffi_memcpy_raw",
									[]any{alSym("+"), alSym("raw"), 16},
									alSym("p"),
									[]any{alSym("shl"), alSym("n"), 3},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("raw"), 16}},
									[]any{alSym("i64->ptr"), alSym("p")},
									[]any{alSym("shl"), alSym("n"), 3},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("raw"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_f64_vec_into",
			[]any{
				[]any{alSym("dstv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dstv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wd")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("wd"), 5}},
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 56},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wd")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("nchk"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
							[]any{
								alSym("dlen0"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("nchk"), 0},
								[]any{alSym("!="), alSym("nchk"), alSym("dlen0")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_read_f64_vec", alSym("pv"), alSym("nv")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_ffi_read_f64_vec_into",
			[]any{
				[]any{alSym("dstv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dstv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wd")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("wd"), 5}},
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 56},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wd")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("nchk"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
							[]any{
								alSym("dlen0"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wd"), 5}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("nchk"), 0},
								[]any{alSym("!="), alSym("nchk"), alSym("dlen0")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("ov"), alSym("lo")},
									[]any{alSym("u>="), alSym("ov"), alSym("ne")},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ab"), 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
									},
									[]any{alSym("u<"), alSym("ov"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("u>="), alSym("ov"), []any{alSym("tc-load"), alSym("old-bump")}},
								},
							},
							[]any{alSym("tailcall"), "rt_ffi_read_f64_vec", alSym("pv"), alSym("nv")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
							[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
							[]any{
								alSym("dlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("p"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("n"), 0},
								[]any{alSym("!="), alSym("n"), alSym("dlen")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("n"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), []any{alSym("shl"), alSym("n"), 3}},
								[]any{
									alSym("impl"),
									[]any{
										alSym("aarch64"),
										[]any{
											alSym("call"),
											"rt_ffi_memcpy_raw",
											[]any{alSym("+"), alSym("ov"), 16},
											alSym("p"),
											[]any{alSym("shl"), alSym("n"), 3},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 16}},
											[]any{alSym("i64->ptr"), alSym("p")},
											[]any{alSym("shl"), alSym("n"), 3},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("dstv")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_f64_vec",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("capv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("capv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 56},
							[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("cap"), 0},
									[]any{alSym("u>"), alSym("n"), alSym("cap")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("n"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), []any{alSym("shl"), alSym("n"), 3}},
									[]any{
										alSym("impl"),
										[]any{
											alSym("aarch64"),
											[]any{
												alSym("call"),
												"rt_ffi_memcpy_raw",
												alSym("p"),
												[]any{alSym("+"), alSym("ov"), 16},
												[]any{alSym("shl"), alSym("n"), 3},
											},
										},
										[]any{
											alSym("portable"),
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("p")},
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 16}},
												[]any{alSym("shl"), alSym("n"), 3},
											},
										},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("n")},
						},
					},
				},
			},
		},
	}
}

// Copy foreign i64 arrays to and from runtime vectors.
// local
func xaAirRtPalFfiI64Vectors() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_i64_vec",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 33554432}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), []any{alSym("shl"), alSym("n"), 3}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
						[]any{alSym("raw"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("raw")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 136},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("impl"),
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("call"),
									"rt_ffi_memcpy_raw",
									[]any{alSym("+"), alSym("raw"), 16},
									alSym("p"),
									[]any{alSym("shl"), alSym("n"), 3},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("raw"), 16}},
									[]any{alSym("i64->ptr"), alSym("p")},
									[]any{alSym("shl"), alSym("n"), 3},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("raw"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_i64_vec",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("capv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("capv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 136},
							[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("cap"), 0},
									[]any{alSym("u>"), alSym("n"), alSym("cap")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("n"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), []any{alSym("shl"), alSym("n"), 3}},
									[]any{
										alSym("impl"),
										[]any{
											alSym("aarch64"),
											[]any{
												alSym("call"),
												"rt_ffi_memcpy_raw",
												alSym("p"),
												[]any{alSym("+"), alSym("ov"), 16},
												[]any{alSym("shl"), alSym("n"), 3},
											},
										},
										[]any{
											alSym("portable"),
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("p")},
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 16}},
												[]any{alSym("shl"), alSym("n"), 3},
											},
										},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("n")},
						},
					},
				},
			},
		},
	}
}

// Supply the AVX2 and NEON variants of the foreign f64 dot kernel.
// local
func xaAirRtPalFfiDotAvx() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_f64_dot_avx",
			[]any{
				[]any{alSym("pa"), alSym("ptr")},
				[]any{alSym("pb"), alSym("ptr")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("y0"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("y1"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("y2"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("y3"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("m"), -16}},
							[]any{alSym("lim32"), alSym("i64"), []any{alSym("and"), alSym("m"), -32}},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim32")},
							[]any{
								alSym("set!"),
								alSym("y0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 0},
									alSym("y0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("y1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 32},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 32},
									alSym("y1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("y2"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 64},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 64},
									alSym("y2"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("y3"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 96},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 96},
									alSym("y3"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("y0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 128},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 128},
									alSym("y0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("y1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 160},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 160},
									alSym("y1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("y2"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 192},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 192},
									alSym("y2"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("y3"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 224},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 224},
									alSym("y3"),
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 256}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 256}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 32}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("k"), alSym("lim16")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("y0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 0},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 0},
										alSym("y0"),
									},
								},
								[]any{
									alSym("set!"),
									alSym("y1"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 32},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 32},
										alSym("y1"),
									},
								},
								[]any{
									alSym("set!"),
									alSym("y2"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 64},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 64},
										alSym("y2"),
									},
								},
								[]any{
									alSym("set!"),
									alSym("y3"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 96},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 96},
										alSym("y3"),
									},
								},
								[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 128}},
								[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 128}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
							},
						},
						[]any{alSym("set!"), alSym("y0"), []any{alSym("vadd"), alSym("y0"), alSym("y1")}},
						[]any{alSym("set!"), alSym("y2"), []any{alSym("vadd"), alSym("y2"), alSym("y3")}},
						[]any{alSym("set!"), alSym("y0"), []any{alSym("vadd"), alSym("y0"), alSym("y2")}},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
							[]any{
								alSym("set!"),
								alSym("y0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 0},
									alSym("y0"),
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 32}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hi"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("y0"), 1},
								},
								[]any{
									alSym("lo"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("y0"), 0},
								},
							},
							[]any{alSym("vzeroupper")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("x"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vadd"), alSym("lo"), alSym("hi")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("x"),
											[]any{
												alSym("vadd"),
												alSym("x"),
												[]any{
													alSym("vmul"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
												},
											},
										},
										[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
										[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
									},
								},
								[]any{
									alSym("set!"),
									alSym("res"),
									[]any{
										alSym("fadd"),
										[]any{alSym("vget"), alSym("f64"), alSym("x"), 0},
										[]any{alSym("vget"), alSym("f64"), alSym("x"), 1},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("res"),
										[]any{
											alSym("fadd"),
											alSym("res"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
											},
										},
									},
								},
							},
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
								alSym("a0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("a1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("a2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("a3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("m"), -16}},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim16")},
							[]any{
								alSym("set!"),
								alSym("a0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									alSym("a0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									alSym("b0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("a1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 32},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 32},
									alSym("a1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 48},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 48},
									alSym("b1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("a2"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 64},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 64},
									alSym("a2"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b2"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 80},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 80},
									alSym("b2"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("a3"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 96},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 96},
									alSym("a3"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b3"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 112},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 112},
									alSym("b3"),
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 128}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 128}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
						},
						[]any{alSym("set!"), alSym("a0"), []any{alSym("vadd"), alSym("a0"), alSym("a1")}},
						[]any{alSym("set!"), alSym("b0"), []any{alSym("vadd"), alSym("b0"), alSym("b1")}},
						[]any{alSym("set!"), alSym("a2"), []any{alSym("vadd"), alSym("a2"), alSym("a3")}},
						[]any{alSym("set!"), alSym("b2"), []any{alSym("vadd"), alSym("b2"), alSym("b3")}},
						[]any{alSym("set!"), alSym("a0"), []any{alSym("vadd"), alSym("a0"), alSym("a2")}},
						[]any{alSym("set!"), alSym("b0"), []any{alSym("vadd"), alSym("b0"), alSym("b2")}},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
							[]any{
								alSym("set!"),
								alSym("a0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									alSym("a0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									alSym("b0"),
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 32}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("x"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("a0"), alSym("b0")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("x"),
										[]any{
											alSym("vadd"),
											alSym("x"),
											[]any{
												alSym("vmul"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
											},
										},
									},
									[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
									[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("res"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("x"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("x"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("k"), alSym("m")},
								[]any{
									alSym("set!"),
									alSym("res"),
									[]any{
										alSym("fadd"),
										alSym("res"),
										[]any{
											alSym("fmul"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("set!"),
								alSym("res"),
								[]any{
									alSym("fadd"),
									alSym("res"),
									[]any{
										alSym("fmul"),
										[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
										[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 8}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
	}
}

// Supply the SSE and portable variants of the foreign f64 dot kernel.
// local
func xaAirRtPalFfiDotSse() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_f64_dot_sse",
			[]any{
				[]any{alSym("pa"), alSym("ptr")},
				[]any{alSym("pb"), alSym("ptr")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("x0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("x1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("x2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("x3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("m"), -8}},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim8")},
							[]any{
								alSym("set!"),
								alSym("x0"),
								[]any{
									alSym("vadd"),
									alSym("x0"),
									[]any{
										alSym("vmul"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("x1"),
								[]any{
									alSym("vadd"),
									alSym("x1"),
									[]any{
										alSym("vmul"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("x2"),
								[]any{
									alSym("vadd"),
									alSym("x2"),
									[]any{
										alSym("vmul"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 32},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 32},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("x3"),
								[]any{
									alSym("vadd"),
									alSym("x3"),
									[]any{
										alSym("vmul"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 48},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 48},
									},
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 64}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
						[]any{alSym("set!"), alSym("x0"), []any{alSym("vadd"), alSym("x0"), alSym("x1")}},
						[]any{alSym("set!"), alSym("x2"), []any{alSym("vadd"), alSym("x2"), alSym("x3")}},
						[]any{alSym("set!"), alSym("x0"), []any{alSym("vadd"), alSym("x0"), alSym("x2")}},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
							[]any{
								alSym("set!"),
								alSym("x0"),
								[]any{
									alSym("vadd"),
									alSym("x0"),
									[]any{
										alSym("vmul"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
						},
						[]any{
							alSym("set!"),
							alSym("res"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("x0"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("x0"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("set!"),
								alSym("res"),
								[]any{
									alSym("fadd"),
									alSym("res"),
									[]any{
										alSym("fmul"),
										[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
										[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
									},
								},
							},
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
								alSym("a0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("a1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("a2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("a3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("b3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("m"), -16}},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim16")},
							[]any{
								alSym("set!"),
								alSym("a0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									alSym("a0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									alSym("b0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("a1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 32},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 32},
									alSym("a1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 48},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 48},
									alSym("b1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("a2"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 64},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 64},
									alSym("a2"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b2"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 80},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 80},
									alSym("b2"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("a3"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 96},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 96},
									alSym("a3"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b3"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 112},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 112},
									alSym("b3"),
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 128}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 128}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
						},
						[]any{alSym("set!"), alSym("a0"), []any{alSym("vadd"), alSym("a0"), alSym("a1")}},
						[]any{alSym("set!"), alSym("b0"), []any{alSym("vadd"), alSym("b0"), alSym("b1")}},
						[]any{alSym("set!"), alSym("a2"), []any{alSym("vadd"), alSym("a2"), alSym("a3")}},
						[]any{alSym("set!"), alSym("b2"), []any{alSym("vadd"), alSym("b2"), alSym("b3")}},
						[]any{alSym("set!"), alSym("a0"), []any{alSym("vadd"), alSym("a0"), alSym("a2")}},
						[]any{alSym("set!"), alSym("b0"), []any{alSym("vadd"), alSym("b0"), alSym("b2")}},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
							[]any{
								alSym("set!"),
								alSym("a0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									alSym("a0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									alSym("b0"),
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 32}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("x"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("a0"), alSym("b0")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("x"),
										[]any{
											alSym("vadd"),
											alSym("x"),
											[]any{
												alSym("vmul"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
											},
										},
									},
									[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
									[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("res"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("x"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("x"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("k"), alSym("m")},
								[]any{
									alSym("set!"),
									alSym("res"),
									[]any{
										alSym("fadd"),
										alSym("res"),
										[]any{
											alSym("fmul"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("set!"),
								alSym("res"),
								[]any{
									alSym("fadd"),
									alSym("res"),
									[]any{
										alSym("fmul"),
										[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
										[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 8}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
	}
}

// Single-pass AVX2+FMA3 (x86-64) / NEON (AArch64) fused dot(a,b) and norm2(b) kernel (m >= 4).
// Loads b[i] once into vector registers and drives 4 independent FMA chains for dot and 4 for norm2.
// Win64 allocates only xmm0..xmm5, too few for those eight live 256-bit accumulators, so it runs the 4-chain
// rt_pal_f64_dot_avx twice (dot(a,b), then dot(b,b)): same lane split and summation order, bit-identical results.
// local
func xaAirRtPalFfiDotNormAvx() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_f64_dot_norm_avx",
			[]any{
				[]any{alSym("pa"), alSym("ptr")},
				[]any{alSym("pb"), alSym("ptr")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64"), alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64-pc-windows-msvc"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("dres"),
								alSym("f64"),
								[]any{alSym("call"), "rt_pal_f64_dot_avx", alSym("pa"), alSym("pb"), alSym("m")},
							},
							[]any{
								alSym("nres"),
								alSym("f64"),
								[]any{alSym("call"), "rt_pal_f64_dot_avx", alSym("pb"), alSym("pb"), alSym("m")},
							},
						},
						[]any{alSym("ret"), alSym("dres"), alSym("nres")},
					},
				},
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d0"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("d1"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("d2"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("d3"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("n0"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("n1"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("n2"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{
								alSym("n3"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 4}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("m"), -16}},
							[]any{alSym("dres"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("nres"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim16")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb0"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 0},
										alSym("vb0"),
										alSym("d0"),
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("vb0"), alSym("vb0"), alSym("n0")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb1"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 32},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d1"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 32},
										alSym("vb1"),
										alSym("d1"),
									},
								},
								[]any{alSym("set!"), alSym("n1"), []any{alSym("vfma"), alSym("vb1"), alSym("vb1"), alSym("n1")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb2"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 64},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d2"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 64},
										alSym("vb2"),
										alSym("d2"),
									},
								},
								[]any{alSym("set!"), alSym("n2"), []any{alSym("vfma"), alSym("vb2"), alSym("vb2"), alSym("n2")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb3"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 96},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d3"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 96},
										alSym("vb3"),
										alSym("d3"),
									},
								},
								[]any{alSym("set!"), alSym("n3"), []any{alSym("vfma"), alSym("vb3"), alSym("vb3"), alSym("n3")}},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 128}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 128}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
						},
						[]any{alSym("set!"), alSym("d0"), []any{alSym("vadd"), alSym("d0"), alSym("d1")}},
						[]any{alSym("set!"), alSym("d2"), []any{alSym("vadd"), alSym("d2"), alSym("d3")}},
						[]any{alSym("set!"), alSym("d0"), []any{alSym("vadd"), alSym("d0"), alSym("d2")}},
						[]any{alSym("set!"), alSym("n0"), []any{alSym("vadd"), alSym("n0"), alSym("n1")}},
						[]any{alSym("set!"), alSym("n2"), []any{alSym("vadd"), alSym("n2"), alSym("n3")}},
						[]any{alSym("set!"), alSym("n0"), []any{alSym("vadd"), alSym("n0"), alSym("n2")}},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 4}, alSym("ca"), 0},
										alSym("vb"),
										alSym("d0"),
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("vb"), alSym("vb"), alSym("n0")}},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 32}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("dhi"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("d0"), 1},
								},
								[]any{
									alSym("dlo"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("d0"), 0},
								},
								[]any{
									alSym("nhi"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("n0"), 1},
								},
								[]any{
									alSym("nlo"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("n0"), 0},
								},
							},
							[]any{alSym("vzeroupper")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dx"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vadd"), alSym("dlo"), alSym("dhi")},
									},
									[]any{
										alSym("nx"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vadd"), alSym("nlo"), alSym("nhi")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("vb"),
												[]any{alSym("vec"), alSym("f64"), 2},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
											},
										},
										[]any{
											alSym("set!"),
											alSym("dx"),
											[]any{
												alSym("vadd"),
												alSym("dx"),
												[]any{
													alSym("vmul"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
													alSym("vb"),
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("nx"),
											[]any{alSym("vadd"), alSym("nx"), []any{alSym("vmul"), alSym("vb"), alSym("vb")}},
										},
										[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
										[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
									},
								},
								[]any{
									alSym("set!"),
									alSym("dres"),
									[]any{
										alSym("fadd"),
										[]any{alSym("vget"), alSym("f64"), alSym("dx"), 0},
										[]any{alSym("vget"), alSym("f64"), alSym("dx"), 1},
									},
								},
								[]any{
									alSym("set!"),
									alSym("nres"),
									[]any{
										alSym("fadd"),
										[]any{alSym("vget"), alSym("f64"), alSym("nx"), 0},
										[]any{alSym("vget"), alSym("f64"), alSym("nx"), 1},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("sb"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("cb"), 0}}},
										[]any{
											alSym("set!"),
											alSym("dres"),
											[]any{
												alSym("fadd"),
												alSym("dres"),
												[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("ca"), 0}, alSym("sb")},
											},
										},
										[]any{
											alSym("set!"),
											alSym("nres"),
											[]any{alSym("fadd"), alSym("nres"), []any{alSym("fmul"), alSym("sb"), alSym("sb")}},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("dres"), alSym("nres")},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("d1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("d2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("d3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("m"), -8}},
							[]any{alSym("dres"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("nres"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim8")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb0"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
										alSym("vb0"),
										alSym("d0"),
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("vb0"), alSym("vb0"), alSym("n0")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb1"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d1"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
										alSym("vb1"),
										alSym("d1"),
									},
								},
								[]any{alSym("set!"), alSym("n1"), []any{alSym("vfma"), alSym("vb1"), alSym("vb1"), alSym("n1")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb2"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 32},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d2"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 32},
										alSym("vb2"),
										alSym("d2"),
									},
								},
								[]any{alSym("set!"), alSym("n2"), []any{alSym("vfma"), alSym("vb2"), alSym("vb2"), alSym("n2")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb3"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 48},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d3"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 48},
										alSym("vb3"),
										alSym("d3"),
									},
								},
								[]any{alSym("set!"), alSym("n3"), []any{alSym("vfma"), alSym("vb3"), alSym("vb3"), alSym("n3")}},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 64}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
						[]any{alSym("set!"), alSym("d0"), []any{alSym("vadd"), alSym("d0"), alSym("d1")}},
						[]any{alSym("set!"), alSym("d2"), []any{alSym("vadd"), alSym("d2"), alSym("d3")}},
						[]any{alSym("set!"), alSym("d0"), []any{alSym("vadd"), alSym("d0"), alSym("d2")}},
						[]any{alSym("set!"), alSym("n0"), []any{alSym("vadd"), alSym("n0"), alSym("n1")}},
						[]any{alSym("set!"), alSym("n2"), []any{alSym("vadd"), alSym("n2"), alSym("n3")}},
						[]any{alSym("set!"), alSym("n0"), []any{alSym("vadd"), alSym("n0"), alSym("n2")}},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
										alSym("vb"),
										alSym("d0"),
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("vb"), alSym("vb"), alSym("n0")}},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
						},
						[]any{
							alSym("set!"),
							alSym("dres"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("d0"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("d0"), 1},
							},
						},
						[]any{
							alSym("set!"),
							alSym("nres"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("n0"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("n0"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sb"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("cb"), 0}}},
								[]any{
									alSym("set!"),
									alSym("dres"),
									[]any{
										alSym("fadd"),
										alSym("dres"),
										[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("ca"), 0}, alSym("sb")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("nres"),
									[]any{alSym("fadd"), alSym("nres"), []any{alSym("fmul"), alSym("sb"), alSym("sb")}},
								},
							},
						},
						[]any{alSym("ret"), alSym("dres"), alSym("nres")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("dres"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("nres"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sb"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("cb"), 0}}},
								[]any{
									alSym("set!"),
									alSym("dres"),
									[]any{
										alSym("fadd"),
										alSym("dres"),
										[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("ca"), 0}, alSym("sb")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("nres"),
									[]any{alSym("fadd"), alSym("nres"), []any{alSym("fmul"), alSym("sb"), alSym("sb")}},
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 8}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("dres"), alSym("nres")},
					},
				},
			},
		},
	}
}

// Supply the SSE and portable fused dot and norm kernel and its result boxing.
// local
func xaAirRtPalFfiDotNormSse() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_f64_dot_norm_sse",
			[]any{
				[]any{alSym("pa"), alSym("ptr")},
				[]any{alSym("pb"), alSym("ptr")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64"), alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("d1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim4"), alSym("i64"), []any{alSym("and"), alSym("m"), -4}},
							[]any{alSym("dres"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("nres"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim4")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb0"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vadd"),
										alSym("d0"),
										[]any{
											alSym("vmul"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
											alSym("vb0"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("n0"),
									[]any{alSym("vadd"), alSym("n0"), []any{alSym("vmul"), alSym("vb0"), alSym("vb0")}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb1"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d1"),
									[]any{
										alSym("vadd"),
										alSym("d1"),
										[]any{
											alSym("vmul"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
											alSym("vb1"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("n1"),
									[]any{alSym("vadd"), alSym("n1"), []any{alSym("vmul"), alSym("vb1"), alSym("vb1")}},
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 32}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
						},
						[]any{alSym("set!"), alSym("d0"), []any{alSym("vadd"), alSym("d0"), alSym("d1")}},
						[]any{alSym("set!"), alSym("n0"), []any{alSym("vadd"), alSym("n0"), alSym("n1")}},
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vadd"),
										alSym("d0"),
										[]any{
											alSym("vmul"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
											alSym("vb"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("n0"),
									[]any{alSym("vadd"), alSym("n0"), []any{alSym("vmul"), alSym("vb"), alSym("vb")}},
								},
								[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
								[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("dres"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("d0"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("d0"), 1},
							},
						},
						[]any{
							alSym("set!"),
							alSym("nres"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("n0"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("n0"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sb"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("cb"), 0}}},
								[]any{
									alSym("set!"),
									alSym("dres"),
									[]any{
										alSym("fadd"),
										alSym("dres"),
										[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("ca"), 0}, alSym("sb")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("nres"),
									[]any{alSym("fadd"), alSym("nres"), []any{alSym("fmul"), alSym("sb"), alSym("sb")}},
								},
							},
						},
						[]any{alSym("ret"), alSym("dres"), alSym("nres")},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("d1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("d2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("d3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n0"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n1"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n2"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{
								alSym("n3"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vzero"), []any{alSym("vec"), alSym("f64"), 2}},
							},
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("m"), -8}},
							[]any{alSym("dres"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("nres"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim8")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb0"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
										alSym("vb0"),
										alSym("d0"),
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("vb0"), alSym("vb0"), alSym("n0")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb1"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 16},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d1"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 16},
										alSym("vb1"),
										alSym("d1"),
									},
								},
								[]any{alSym("set!"), alSym("n1"), []any{alSym("vfma"), alSym("vb1"), alSym("vb1"), alSym("n1")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb2"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 32},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d2"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 32},
										alSym("vb2"),
										alSym("d2"),
									},
								},
								[]any{alSym("set!"), alSym("n2"), []any{alSym("vfma"), alSym("vb2"), alSym("vb2"), alSym("n2")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb3"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 48},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d3"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 48},
										alSym("vb3"),
										alSym("d3"),
									},
								},
								[]any{alSym("set!"), alSym("n3"), []any{alSym("vfma"), alSym("vb3"), alSym("vb3"), alSym("n3")}},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 64}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
						[]any{alSym("set!"), alSym("d0"), []any{alSym("vadd"), alSym("d0"), alSym("d1")}},
						[]any{alSym("set!"), alSym("d2"), []any{alSym("vadd"), alSym("d2"), alSym("d3")}},
						[]any{alSym("set!"), alSym("d0"), []any{alSym("vadd"), alSym("d0"), alSym("d2")}},
						[]any{alSym("set!"), alSym("n0"), []any{alSym("vadd"), alSym("n0"), alSym("n1")}},
						[]any{alSym("set!"), alSym("n2"), []any{alSym("vadd"), alSym("n2"), alSym("n3")}},
						[]any{alSym("set!"), alSym("n0"), []any{alSym("vadd"), alSym("n0"), alSym("n2")}},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vb"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("cb"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("d0"),
									[]any{
										alSym("vfma"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("f64"), 2}, alSym("ca"), 0},
										alSym("vb"),
										alSym("d0"),
									},
								},
								[]any{alSym("set!"), alSym("n0"), []any{alSym("vfma"), alSym("vb"), alSym("vb"), alSym("n0")}},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
						},
						[]any{
							alSym("set!"),
							alSym("dres"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("d0"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("d0"), 1},
							},
						},
						[]any{
							alSym("set!"),
							alSym("nres"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("n0"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("n0"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sb"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("cb"), 0}}},
								[]any{
									alSym("set!"),
									alSym("dres"),
									[]any{
										alSym("fadd"),
										alSym("dres"),
										[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("ca"), 0}, alSym("sb")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("nres"),
									[]any{alSym("fadd"), alSym("nres"), []any{alSym("fmul"), alSym("sb"), alSym("sb")}},
								},
							},
						},
						[]any{alSym("ret"), alSym("dres"), alSym("nres")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ca"), alSym("ptr"), alSym("pa")},
							[]any{alSym("cb"), alSym("ptr"), alSym("pb")},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("dres"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("nres"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("m")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sb"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("cb"), 0}}},
								[]any{
									alSym("set!"),
									alSym("dres"),
									[]any{
										alSym("fadd"),
										alSym("dres"),
										[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("ca"), 0}, alSym("sb")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("nres"),
									[]any{alSym("fadd"), alSym("nres"), []any{alSym("fmul"), alSym("sb"), alSym("sb")}},
								},
							},
							[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 8}},
							[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("dres"), alSym("nres")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_f64_box2",
			[]any{[]any{alSym("x"), alSym("f64")}, []any{alSym("y"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("val"), alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 32}},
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
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 4312},
							[]any{alSym("store"), alSym("f64"), alSym("pp"), 8, alSym("x")},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, 4312},
							[]any{alSym("store"), alSym("f64"), alSym("pp"), 24, alSym("y")},
							[]any{
								alSym("ret"),
								[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
								[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 16}, 5}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("xb"), alSym("i64"), []any{alSym("f64->bits"), alSym("x")}},
							[]any{alSym("yb"), alSym("i64"), []any{alSym("f64->bits"), alSym("y")}},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 32}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 4312},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("xb")},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, 4312},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, alSym("yb")},
						[]any{
							alSym("ret"),
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
							[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("p"), 16}, 5}},
						},
					},
				},
			},
		},
	}
}

// Expose pointer-based dot operations and foreign buffer allocation.
// local
func xaAirRtPalFfiDotAndAllocation() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_f64_dot_ptr_u",
			[]any{
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("bp"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
				[]any{alSym("call-void"), "rt_w1s_chk_cap", 512},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("ap")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("bp")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), alSym("wa"), []any{alSym("or"), alSym("wb"), alSym("wn")}},
								7,
							},
							0,
						},
						[]any{alSym(">="), []any{alSym("or"), alSym("wa"), alSym("wb")}, 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), []any{alSym("f"), 0.0}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 0},
							[]any{alSym("ret"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("a"), alSym("i64"), []any{alSym("sar"), alSym("wa"), 3}},
								[]any{alSym("b"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("=="), alSym("b"), 0}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
									[]any{alSym("ret"), []any{alSym("f"), 0.0}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("n"), 4},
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
									alSym("tailcall"),
									"rt_pal_f64_dot_avx",
									[]any{alSym("i64->ptr"), alSym("a")},
									[]any{alSym("i64->ptr"), alSym("b")},
									alSym("n"),
								},
								[]any{
									alSym("tailcall"),
									"rt_pal_f64_dot_sse",
									[]any{alSym("i64->ptr"), alSym("a")},
									[]any{alSym("i64->ptr"), alSym("b")},
									alSym("n"),
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("a"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ap")}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("bp")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("ret"), []any{alSym("f"), 0.0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("=="), alSym("b"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{alSym("f"), 0.0}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("a"), []any{alSym("shl"), alSym("n"), 3}},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("b"), []any{alSym("shl"), alSym("n"), 3}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">="), alSym("n"), 4},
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
						alSym("tailcall"),
						"rt_pal_f64_dot_avx",
						[]any{alSym("i64->ptr"), alSym("a")},
						[]any{alSym("i64->ptr"), alSym("b")},
						alSym("n"),
					},
					[]any{
						alSym("tailcall"),
						"rt_pal_f64_dot_sse",
						[]any{alSym("i64->ptr"), alSym("a")},
						[]any{alSym("i64->ptr"), alSym("b")},
						alSym("n"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_f64_dot_ptr",
			[]any{
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("bp"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_f64_box",
				[]any{alSym("call"), "rt_ffi_f64_dot_ptr_u", alSym("ap"), alSym("bp"), alSym("nv")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_f64_dot_norm_ptr",
			[]any{
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("bp"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val"), alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
				[]any{alSym("call-void"), "rt_w1s_chk_cap", 512},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("ap")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("bp")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), alSym("wa"), []any{alSym("or"), alSym("wb"), alSym("wn")}},
								7,
							},
							0,
						},
						[]any{alSym(">="), []any{alSym("or"), alSym("wa"), alSym("wb")}, 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), []any{nil}, []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 0},
							[]any{alSym("tailcall"), "rt_pal_f64_box2", []any{alSym("f"), 0.0}, []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("a"), alSym("i64"), []any{alSym("sar"), alSym("wa"), 3}},
								[]any{alSym("b"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("=="), alSym("b"), 0}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
									[]any{alSym("ret"), []any{nil}, []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("n"), 4},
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
									alSym("let-mv"),
									[]any{[]any{alSym("d"), alSym("f64")}, []any{alSym("n2"), alSym("f64")}},
									[]any{
										alSym("call"),
										"rt_pal_f64_dot_norm_avx",
										[]any{alSym("i64->ptr"), alSym("a")},
										[]any{alSym("i64->ptr"), alSym("b")},
										alSym("n"),
									},
									[]any{alSym("tailcall"), "rt_pal_f64_box2", alSym("d"), alSym("n2")},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("d"), alSym("f64")}, []any{alSym("n2"), alSym("f64")}},
									[]any{
										alSym("call"),
										"rt_pal_f64_dot_norm_sse",
										[]any{alSym("i64->ptr"), alSym("a")},
										[]any{alSym("i64->ptr"), alSym("b")},
										alSym("n"),
									},
									[]any{alSym("tailcall"), "rt_pal_f64_box2", alSym("d"), alSym("n2")},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("a"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ap")}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("bp")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}, []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("tailcall"), "rt_pal_f64_box2", []any{alSym("f"), 0.0}, []any{alSym("f"), 0.0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("=="), alSym("b"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}, []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("a"), []any{alSym("shl"), alSym("n"), 3}},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("b"), []any{alSym("shl"), alSym("n"), 3}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">="), alSym("n"), 4},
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
						alSym("let-mv"),
						[]any{[]any{alSym("d"), alSym("f64")}, []any{alSym("n2"), alSym("f64")}},
						[]any{
							alSym("call"),
							"rt_pal_f64_dot_norm_avx",
							[]any{alSym("i64->ptr"), alSym("a")},
							[]any{alSym("i64->ptr"), alSym("b")},
							alSym("n"),
						},
						[]any{alSym("tailcall"), "rt_pal_f64_box2", alSym("d"), alSym("n2")},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("d"), alSym("f64")}, []any{alSym("n2"), alSym("f64")}},
						[]any{
							alSym("call"),
							"rt_pal_f64_dot_norm_sse",
							[]any{alSym("i64->ptr"), alSym("a")},
							[]any{alSym("i64->ptr"), alSym("b")},
							alSym("n"),
						},
						[]any{alSym("tailcall"), "rt_pal_f64_box2", alSym("d"), alSym("n2")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_alloc_buf",
			[]any{[]any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sz"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), alSym("n"), 4095}, -4096},
						},
						[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon", alSym("sz")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{alSym("tailcall"), "rt_ffi_u64_to_val", alSym("m")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_free_buf",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("nv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sz"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), alSym("n"), 4095}, -4096},
						},
					},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("sz")},
					[]any{alSym("call"), "rt_pal_munmap", alSym("p"), alSym("sz")},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
	}
}

// Read and write file descriptors directly into foreign memory.
// local
func xaAirRtPalFfiFdBuffers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_sys_fd_read_ptr",
			[]any{
				[]any{alSym("fdv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("fdv")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{alSym(">"), alSym("fd"), 2147483647},
					},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", -9},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", 0},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), -4}},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("r"), -4},
						[]any{
							alSym("set!"),
							alSym("r"),
							[]any{alSym("call"), "rt_pal_read", alSym("fd"), alSym("p"), alSym("n")},
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("r")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_fd_read_exact_ptr",
			[]any{
				[]any{alSym("fdv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("fdv")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{alSym(">"), alSym("fd"), 2147483647},
					},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", -9},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", 0},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("got"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("got"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("r"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_pal_read",
										alSym("fd"),
										[]any{alSym("+"), alSym("p"), alSym("got")},
										[]any{alSym("-"), alSym("n"), alSym("got")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("r"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("r"), 0},
								[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("r")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("r"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("got"), 0},
									[]any{alSym("tailcall"), "rt_ffi_i64_to_val", 0},
									[]any{alSym("tailcall"), "rt_ffi_i64_to_val", -1},
								},
							},
							[]any{alSym("set!"), alSym("got"), []any{alSym("+"), alSym("got"), alSym("r")}},
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("got")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_fd_write_ptr",
			[]any{
				[]any{alSym("fdv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("fdv")}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{alSym(">"), alSym("fd"), 2147483647},
					},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", -9},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", 0},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("n")},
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
									alSym("w"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_pal_write",
										alSym("fd"),
										[]any{alSym("+"), alSym("p"), alSym("sent")},
										[]any{alSym("-"), alSym("n"), alSym("sent")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("w"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("w"), 0},
								[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("w")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("w"), 0},
								[]any{alSym("tailcall"), "rt_ffi_i64_to_val", -5},
							},
							[]any{alSym("set!"), alSym("sent"), []any{alSym("+"), alSym("sent"), alSym("w")}},
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_i64_to_val", alSym("sent")},
				},
			},
		},
	}
}

// GC-rooted single-instance FFI state cell (rt_ffi_state_root in rt_static_roots_start..end).
// local
func xaAirRtPalFfiState() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_state_get",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_state_thread"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("load"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ffi_state_root"}},
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_state_set",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_state_thread"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("depth"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("arr"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 63424},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("depth")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ent"),
										alSym("i64"),
										[]any{alSym("+"), alSym("arr"), []any{alSym("shl"), alSym("i"), 5}},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ent")},
									16,
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
										1,
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("val"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ffi_state_root"}},
				0,
				alSym("v"),
			},
			[]any{alSym("ret"), alSym("v")},
		},
	}
}

// Return FFI value marshaling, cleanup unwind, error buffer, and foreign-memory builtins (§3.2). Every builtin that
// reads, writes, copies, allocates or frees foreign memory (and the raw-pointer sys-fd-*-ptr ones) starts with the
// Tier-1 gate (sandbox == 2 tail-calls rt_ffi_sb_cap_val): a host closure handed to a sandbox reaches these entries
// past every static check. So do the c-str marshalers (rt_ffi_val_to_cstr_buf, rt_ffi_cstr_to_val), behind the gate
// air-lower emits ahead of every extern-c call and ffi-callback address. ffi-ptr-add, ffi-null-ptr, ffi-ptr-null?
// and the scalar marshalers only compute, compare or convert integers and floats.
func xaAirRtPalFfiRoutines() any {
	__th_1 := xaAirRtPalFfiFdBuffers()
	__th_2 := xaAppendFast(xaAirRtPalFfiState(), __th_1)
	__th_3 := xaAppendFast(xaAirRtPalFfiDotAndAllocation(), __th_2)
	__th_4 := xaAppendFast(xaAirRtPalFfiDotNormSse(), __th_3)
	__th_5 := xaAppendFast(xaAirRtPalFfiDotNormAvx(), __th_4)
	__th_6 := xaAppendFast(xaAirRtPalFfiDotSse(), __th_5)
	__th_7 := xaAppendFast(xaAirRtPalFfiDotAvx(), __th_6)
	__th_8 := xaAppendFast(xaAirRtPalFfiI64Vectors(), __th_7)
	__th_9 := xaAppendFast(xaAirRtPalFfiF64Vectors(), __th_8)
	__th_10 := xaAppendFast(xaAirRtPalFfiByteMemory(), __th_9)
	__th_11 := xaAppendFast(xaAirRtPalFfiSecretMemory(), __th_10)
	__th_12 := xaAppendFast(xaAirRtPalFfiI32AndFxScalars(), __th_11)
	__th_13 := xaAppendFast(xaAirRtPalFfiWideScalars(), __th_12)
	__th_14 := xaAppendFast(xaAirRtPalFfiBytesAndStrings(), __th_13)
	__th_15 := xaAppendFast(xaAirRtPalFfiErrorsAndPointers(), __th_14)
	__th_16 := xaAppendFast(xaAirRtPalFfiStringsAndCleanup(), __th_15)
	return xaAppendFast(xaAirRtPalFfiScalars(), __th_16)
}

// Scan the remaining JSON string with bounded word loads, then copy only after validation.
// local
func xaAirRtPalFfiJsonLong() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_scan_copy_json_str_long",
			[]any{
				[]any{alSym("d"), alSym("i64")},
				[]any{alSym("room"), alSym("i64")},
				[]any{alSym("s"), alSym("i64")},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("end"), alSym("i64")},
				[]any{alSym("j"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}}},
				[]any{
					alSym("impl"),
					[]any{
						alSym("x86-64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("j"), 16}, alSym("end")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("v32"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 32},
									},
									[]any{
										alSym("q"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
									},
									[]any{
										alSym("b"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 92},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("j"), 16}, alSym("end")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("w"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("j")},
											},
											[]any{
												alSym("hit"),
												alSym("i64"),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("vor"),
														[]any{alSym("vgt"), alSym("v32"), alSym("w")},
														[]any{
															alSym("vor"),
															[]any{alSym("veq"), alSym("w"), alSym("q")},
															[]any{alSym("veq"), alSym("w"), alSym("b")},
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hit"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("set!"),
													alSym("j"),
													[]any{alSym("+"), alSym("j"), []any{alSym("ctz"), alSym("hit")}},
												},
												[]any{alSym("break")},
											},
										},
										[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 16}},
									},
								},
							},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("j"), 8}, alSym("end")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), alSym("j")}},
									[]any{alSym("q"), alSym("i64"), []any{alSym("xor"), alSym("w"), 2459565876494606882}},
									[]any{alSym("b"), alSym("i64"), []any{alSym("xor"), alSym("w"), 6655295901103053916}},
									[]any{
										alSym("low"),
										alSym("i64"),
										[]any{alSym("or"), alSym("w"), []any{alSym("-"), alSym("w"), 2314885530818453536}},
									},
									[]any{
										alSym("m"),
										alSym("i64"),
										[]any{
											alSym("or"),
											alSym("low"),
											[]any{
												alSym("or"),
												[]any{
													alSym("and"),
													[]any{alSym("-"), alSym("q"), 72340172838076673},
													[]any{alSym("xor"), alSym("q"), -1},
												},
												[]any{
													alSym("and"),
													[]any{alSym("-"), alSym("b"), 72340172838076673},
													[]any{alSym("xor"), alSym("b"), -1},
												},
											},
										},
									},
									[]any{alSym("hit"), alSym("i64"), []any{alSym("and"), alSym("m"), -9187201950435737472}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("hit"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("j"),
											[]any{alSym("+"), alSym("j"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hit")}, 3}},
										},
										[]any{alSym("break")},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("end")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("j")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("b"), 32},
								[]any{alSym(">="), alSym("b"), 128},
								[]any{alSym("=="), alSym("b"), 34},
								[]any{alSym("=="), alSym("b"), 92},
							},
							[]any{alSym("break")},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("j"), alSym("end")},
					[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("j")}},
						34,
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("-"), alSym("j"), alSym("start")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), alSym("room")},
						[]any{alSym("ret"), []any{alSym("fix-word"), -32}},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_json_copy_span",
						alSym("d"),
						[]any{alSym("+"), alSym("s"), alSym("start")},
						alSym("n"),
						[]any{alSym("+"), alSym("j"), 1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_json_copy_span",
			[]any{
				[]any{alSym("d"), alSym("i64")},
				[]any{alSym("s"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("next"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("=="), alSym("d"), alSym("s")},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("next"), 3}}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<="), []any{alSym("+"), alSym("s"), alSym("n")}, alSym("d")},
						[]any{alSym("u<="), []any{alSym("+"), alSym("d"), alSym("n")}, alSym("s")},
					},
					[]any{alSym("memcpy"), alSym("dp"), alSym("sp"), alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("d"), alSym("s")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("while"),
								[]any{alSym(">="), alSym("n"), 8},
								[]any{alSym("set!"), alSym("n"), []any{alSym("-"), alSym("n"), 8}},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									alSym("n"),
									[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("n")},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("n"), 0},
								[]any{alSym("set!"), alSym("n"), []any{alSym("-"), alSym("n"), 1}},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("dp"),
									alSym("n"),
									[]any{alSym("load"), alSym("i8"), alSym("sp"), alSym("n")},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("i"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("n")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									alSym("i"),
									[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("n")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("dp"),
									alSym("i"),
									[]any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("next"), 3}}},
		},
	}
}

// Emit the gated JSON scan-copy entry and its cold checked BigInt path.
// local
func xaAirRtPalFfiJsonEntry() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_scan_copy_json_str",
			[]any{
				[]any{alSym("dpv"), alSym("val")},
				[]any{alSym("dov"), alSym("val")},
				[]any{alSym("dcv"), alSym("val")},
				[]any{alSym("spv"), alSym("val")},
				[]any{alSym("sov"), alSym("val")},
				[]any{alSym("sev"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dpv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("dov")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("dcv")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("spv")}},
					[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("sov")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("sev")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), []any{alSym("or"), alSym("wd"), alSym("wo")}, alSym("wc")},
									[]any{alSym("or"), []any{alSym("or"), alSym("ws"), alSym("wl")}, alSym("we")},
								},
								7,
							},
							0,
						},
						[]any{
							alSym("<"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), []any{alSym("-"), alSym("wd"), 8}, alSym("wd")},
								[]any{alSym("or"), []any{alSym("-"), alSym("ws"), 8}, alSym("ws")},
							},
							0,
						},
						[]any{alSym("u>"), alSym("wo"), alSym("wc")},
						[]any{alSym("u>="), []any{alSym("or"), alSym("wc"), alSym("we")}, 2147483648},
						[]any{alSym("u>"), alSym("wl"), alSym("we")},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_scan_copy_json_str_slow",
						alSym("dpv"),
						alSym("dov"),
						alSym("dcv"),
						alSym("spv"),
						alSym("sov"),
						alSym("sev"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wl"), alSym("we")},
					[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("s_cur"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("+"), alSym("ws"), alSym("wl")}, 3},
						},
						[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s_cur")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), 0}},
							34,
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("+"), alSym("wd"), alSym("wo")}, 3},
							},
							[]any{
								alSym("room"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("-"), alSym("wc"), alSym("wo")}, 3},
							},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), []any{alSym("-"), alSym("we"), alSym("wl")}, 136},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("w"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 1},
											},
											[]any{
												alSym("v32"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 32},
											},
											[]any{
												alSym("q"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
											},
											[]any{
												alSym("b"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 92},
											},
											[]any{
												alSym("hit"),
												alSym("i64"),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("vor"),
														[]any{alSym("vgt"), alSym("v32"), alSym("w")},
														[]any{
															alSym("vor"),
															[]any{alSym("veq"), alSym("w"), alSym("q")},
															[]any{alSym("veq"), alSym("w"), alSym("b")},
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("hit"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("s"), alSym("i64"), []any{alSym("shr"), alSym("ws"), 3}},
													[]any{alSym("start"), alSym("i64"), []any{alSym("+"), []any{alSym("shr"), alSym("wl"), 3}, 1}},
												},
												[]any{
													alSym("tailcall"),
													"rt_ffi_scan_copy_json_str_long",
													alSym("d"),
													alSym("room"),
													alSym("s"),
													alSym("start"),
													[]any{alSym("shr"), alSym("we"), 3},
													[]any{alSym("+"), alSym("start"), 16},
												},
											},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("ctz"), alSym("hit")}}},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("n"), 1}},
													},
													34,
												},
												[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("n"), alSym("room")},
												[]any{alSym("ret"), []any{alSym("fix-word"), -32}},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("n"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
														[]any{alSym("p"), alSym("ptr"), []any{alSym("ptr+"), alSym("sp"), 1}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("n"), 1},
														[]any{
															alSym("store"),
															alSym("i8"),
															alSym("dp"),
															0,
															[]any{alSym("load"), alSym("i8"), alSym("p"), 0},
														},
														[]any{
															alSym("if"),
															[]any{alSym("<"), alSym("n"), 4},
															[]any{
																alSym("let"),
																[]any{
																	[]any{alSym("a"), alSym("i16"), []any{alSym("load"), alSym("i16"), alSym("p"), 0}},
																	[]any{
																		alSym("z"),
																		alSym("i16"),
																		[]any{alSym("load"), alSym("i16"), alSym("p"), []any{alSym("-"), alSym("n"), 2}},
																	},
																},
																[]any{alSym("store"), alSym("i16"), alSym("dp"), 0, alSym("a")},
																[]any{alSym("store"), alSym("i16"), alSym("dp"), []any{alSym("-"), alSym("n"), 2}, alSym("z")},
															},
															[]any{
																alSym("if"),
																[]any{alSym("<"), alSym("n"), 8},
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{alSym("a"), alSym("i32"), []any{alSym("load"), alSym("i32"), alSym("p"), 0}},
																		[]any{
																			alSym("z"),
																			alSym("i32"),
																			[]any{alSym("load"), alSym("i32"), alSym("p"), []any{alSym("-"), alSym("n"), 4}},
																		},
																	},
																	[]any{alSym("store"), alSym("i32"), alSym("dp"), 0, alSym("a")},
																	[]any{alSym("store"), alSym("i32"), alSym("dp"), []any{alSym("-"), alSym("n"), 4}, alSym("z")},
																},
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{alSym("a"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
																		[]any{
																			alSym("z"),
																			alSym("i64"),
																			[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("-"), alSym("n"), 8}},
																		},
																	},
																	[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("a")},
																	[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 8}, alSym("z")},
																},
															},
														},
													},
												},
											},
											[]any{
												alSym("ret"),
												[]any{
													alSym("fix-word"),
													[]any{alSym("+"), alSym("wl"), []any{alSym("shl"), []any{alSym("+"), alSym("n"), 2}, 3}},
												},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("s"), alSym("i64"), []any{alSym("shr"), alSym("ws"), 3}},
										[]any{alSym("start"), alSym("i64"), []any{alSym("+"), []any{alSym("shr"), alSym("wl"), 3}, 1}},
									},
									[]any{
										alSym("tailcall"),
										"rt_ffi_scan_copy_json_str_long",
										alSym("d"),
										alSym("room"),
										alSym("s"),
										alSym("start"),
										[]any{alSym("shr"), alSym("we"), 3},
										alSym("start"),
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("s"), alSym("i64"), []any{alSym("shr"), alSym("ws"), 3}},
										[]any{alSym("start"), alSym("i64"), []any{alSym("+"), []any{alSym("shr"), alSym("wl"), 3}, 1}},
									},
									[]any{
										alSym("tailcall"),
										"rt_ffi_scan_copy_json_str_long",
										alSym("d"),
										alSym("room"),
										alSym("s"),
										alSym("start"),
										[]any{alSym("shr"), alSym("we"), 3},
										alSym("start"),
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
			"rt_ffi_scan_copy_json_str_slow",
			[]any{
				[]any{alSym("dpv"), alSym("val")},
				[]any{alSym("dov"), alSym("val")},
				[]any{alSym("dcv"), alSym("val")},
				[]any{alSym("spv"), alSym("val")},
				[]any{alSym("sov"), alSym("val")},
				[]any{alSym("sev"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("d"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("dpv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("dov")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("dcv")}},
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("spv")}},
					[]any{alSym("lo"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("sov")}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("sev")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("d"), 0}, []any{alSym("=="), alSym("s"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("off"), alSym("cap")},
						[]any{alSym("u>"), alSym("cap"), 268435456},
						[]any{alSym("u>"), alSym("lo"), alSym("end")},
						[]any{alSym("u>"), alSym("end"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("d"), alSym("cap")},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("end")},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("lo"), alSym("end")},
						[]any{
							alSym("!="),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("lo")},
							},
							34,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_scan_copy_json_str_long",
					[]any{alSym("+"), alSym("d"), alSym("off")},
					[]any{alSym("-"), alSym("cap"), alSym("off")},
					alSym("s"),
					[]any{alSym("+"), alSym("lo"), 1},
					alSym("end"),
					[]any{alSym("+"), alSym("lo"), 1},
				},
			},
		},
	}
}

// Share the unchecked decimal loop after both fast and cold paths have validated the spans.
// local
func xaAirRtPalFfiParseI64Body() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("pos"), alSym("end")},
			[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
				[]any{
					alSym("b"),
					alSym("i64"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
				},
				[]any{alSym("neg"), alSym("i64"), 0},
				[]any{alSym("acc"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("b"), 45},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("neg"), 1},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pos"), alSym("end")},
						[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
					},
					[]any{
						alSym("set!"),
						alSym("b"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
					},
				},
			},
			[]any{alSym("set!"), alSym("b"), []any{alSym("-"), alSym("b"), 48}},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("b"), 9},
				[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("u<="), alSym("b"), 9},
				[]any{
					alSym("set!"),
					alSym("acc"),
					[]any{alSym("+"), []any{alSym("*"), alSym("acc"), 10}, alSym("b")},
				},
				[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
				[]any{alSym("if"), []any{alSym("=="), alSym("pos"), alSym("end")}, []any{alSym("break")}},
				[]any{
					alSym("set!"),
					alSym("b"),
					[]any{
						alSym("-"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
						48,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("neg"), 0},
				[]any{alSym("set!"), alSym("acc"), []any{alSym("-"), 0, alSym("acc")}},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out")}, 0, alSym("acc")},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
		},
	}
}

// Emit the gated decimal parser with no calls on the fixnum path and checked pointer math otherwise.
// local
func xaAirRtPalFfiParseI64Routines() any {
	return []any{
		xaAppendFast(
			[]any{
				alSym("routine"),
				"rt_ffi_parse_i64_to",
				[]any{
					[]any{alSym("sv"), alSym("val")},
					[]any{alSym("pv"), alSym("val")},
					[]any{alSym("ev"), alSym("val")},
					[]any{alSym("ov"), alSym("val")},
					[]any{alSym("ofv"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
				},
			},
			[]any{
				xaAppendFast(
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
							[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
							[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("ev")}},
							[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
							[]any{alSym("wf"), alSym("i64"), []any{alSym("val->i64"), alSym("ofv")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{
											alSym("or"),
											[]any{alSym("or"), alSym("ws"), alSym("wp")},
											[]any{alSym("or"), alSym("we"), []any{alSym("or"), alSym("wo"), alSym("wf")}},
										},
										7,
									},
									0,
								},
								[]any{
									alSym("<"),
									[]any{
										alSym("or"),
										[]any{alSym("or"), []any{alSym("-"), alSym("ws"), 8}, alSym("ws")},
										[]any{alSym("or"), []any{alSym("-"), alSym("wo"), 8}, alSym("wo")},
									},
									0,
								},
								[]any{alSym("u>"), alSym("wp"), alSym("we")},
								[]any{alSym("u>"), alSym("we"), 2147483648},
								[]any{alSym("<="), alSym("wf"), []any{alSym("-"), 0, alSym("wo")}},
							},
							[]any{
								alSym("tailcall"),
								"rt_ffi_parse_i64_to_slow",
								alSym("sv"),
								alSym("pv"),
								alSym("ev"),
								alSym("ov"),
								alSym("ofv"),
							},
						},
					},
					[]any{
						xaAppendFast(
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("s"), alSym("i64"), []any{alSym("shr"), alSym("ws"), 3}},
									[]any{alSym("pos"), alSym("i64"), []any{alSym("shr"), alSym("wp"), 3}},
									[]any{alSym("end"), alSym("i64"), []any{alSym("shr"), alSym("we"), 3}},
									[]any{
										alSym("out"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("shr"), alSym("wo"), 3}, []any{alSym("sar"), alSym("wf"), 3}},
									},
								},
							},
							xaAirRtPalFfiParseI64Body(),
						),
					},
				),
			},
		),
		xaAppendFast(
			[]any{
				alSym("routine"),
				"rt_ffi_parse_i64_to_slow",
				[]any{
					[]any{alSym("sv"), alSym("val")},
					[]any{alSym("pv"), alSym("val")},
					[]any{alSym("ev"), alSym("val")},
					[]any{alSym("ov"), alSym("val")},
					[]any{alSym("ofv"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
			},
			[]any{
				xaAppendFast(
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("sv")}},
							[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
							[]any{alSym("end"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ev")}},
							[]any{alSym("base"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ov")}},
							[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ofv")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("s"), 0}, []any{alSym("=="), alSym("base"), 0}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("pos"), alSym("end")},
								[]any{alSym("u>"), alSym("end"), 268435456},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("end")},
					},
					[]any{
						xaAppendFast(
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("out"),
										alSym("i64"),
										[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("base"), alSym("off")},
									},
								},
								[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("out"), 8},
							},
							xaAirRtPalFfiParseI64Body(),
						),
					},
				),
			},
		),
	}
}

// Shared JSON float parser kernel reached via `tailcall` from both the fast and cold entrypoints.
// Validates `[-]DIGITS[.DIGITS][(e|E)[+|-]DIGITS]`, accumulates up to 18 significant digits into
// an unboxed i64 mantissa, scales by 10^|e10| computed inline via IEEE-754 square-and-multiply with
// saturating short-circuit to +/-Inf or +/-0.0, and stores raw 8 bytes at `out`. Returns `(fix-word -16)`
// (user-visible `-2`) on any syntax error without writing to `out`, else `(fix-word (shl pos 3))`.
// Kept in an out-of-line helper so the fast/slow entrypoints compile 100% frameless.
// local
func xaAirRtPalFfiParseF64CoreBody() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("pos"), alSym("end")},
			[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
				[]any{
					alSym("b"),
					alSym("i64"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
				},
				[]any{alSym("neg"), alSym("i64"), 0},
				[]any{alSym("m"), alSym("i64"), 0},
				[]any{alSym("ndig"), alSym("i64"), 0},
				[]any{alSym("e10"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("b"), 45},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("neg"), 1},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pos"), alSym("end")},
						[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
					},
					[]any{
						alSym("set!"),
						alSym("b"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), []any{alSym("-"), alSym("b"), 48}, 9},
				[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("pos"), alSym("end")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("d"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
								48,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("ndig"), 18},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("!="), alSym("m"), 0}, []any{alSym("!="), alSym("d"), 0}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("m"),
									[]any{alSym("+"), []any{alSym("*"), alSym("m"), 10}, alSym("d")},
								},
								[]any{alSym("set!"), alSym("ndig"), []any{alSym("+"), alSym("ndig"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("e10"), []any{alSym("+"), alSym("e10"), 1}},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("pos"), alSym("end")},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
						46,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("frac_start"), alSym("i64"), alSym("pos")}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("pos"), alSym("end")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
											[]any{
												alSym("-"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
												48,
											},
										},
									},
									[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("ndig"), 18},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym("!="), alSym("m"), 0}, []any{alSym("!="), alSym("d"), 0}},
												[]any{
													alSym("progn"),
													[]any{
														alSym("set!"),
														alSym("m"),
														[]any{alSym("+"), []any{alSym("*"), alSym("m"), 10}, alSym("d")},
													},
													[]any{alSym("set!"), alSym("ndig"), []any{alSym("+"), alSym("ndig"), 1}},
												},
											},
											[]any{alSym("set!"), alSym("e10"), []any{alSym("-"), alSym("e10"), 1}},
										},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pos"), alSym("frac_start")},
								[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("pos"), alSym("end")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ec"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("ec"), 101}, []any{alSym("=="), alSym("ec"), 69}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("es"), alSym("i64"), 0},
								[]any{alSym("ev"), alSym("i64"), 0},
								[]any{alSym("esaw"), alSym("i64"), 0},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pos"), alSym("end")},
								[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eb"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("eb"), 45},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("es"), 1},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("eb"), 43},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pos"), alSym("end")},
								[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("pos"), alSym("end")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
											[]any{
												alSym("-"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
												48,
											},
										},
									},
									[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
									[]any{alSym("set!"), alSym("esaw"), 1},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("ev"), 1000000000},
										[]any{
											alSym("set!"),
											alSym("ev"),
											[]any{alSym("+"), []any{alSym("*"), alSym("ev"), 10}, alSym("d")},
										},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("esaw"), 0},
								[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("es"), 0},
								[]any{alSym("set!"), alSym("ev"), []any{alSym("-"), 0, alSym("ev")}},
							},
							[]any{alSym("set!"), alSym("e10"), []any{alSym("+"), alSym("e10"), alSym("ev")}},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("m"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("out")},
						0,
						[]any{
							alSym("bits->f64"),
							[]any{alSym("if"), []any{alSym("!="), alSym("neg"), 0}, -9223372036854775808, 0},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("val"), alSym("f64"), []any{alSym("i64->f64"), alSym("m")}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("e10"), 309},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("f64"),
							[]any{alSym("i64->ptr"), alSym("out")},
							0,
							[]any{
								alSym("bits->f64"),
								[]any{alSym("if"), []any{alSym("!="), alSym("neg"), 0}, -4503599627370496, 9218868437227405312},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("e10"), -342},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("f64"),
							[]any{alSym("i64->ptr"), alSym("out")},
							0,
							[]any{
								alSym("bits->f64"),
								[]any{alSym("if"), []any{alSym("!="), alSym("neg"), 0}, -9223372036854775808, 0},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("e10"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ae"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("e10"), 0},
									[]any{alSym("-"), 0, alSym("e10")},
									alSym("e10"),
								},
							},
							[]any{alSym("pow"), alSym("f64"), []any{alSym("bits->f64"), 4607182418800017408}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("e10"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("ae"), 256},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("val"),
											[]any{alSym("fdiv"), alSym("val"), []any{alSym("bits->f64"), 8436737289693151036}},
										},
										[]any{alSym("set!"), alSym("ae"), []any{alSym("-"), alSym("ae"), 256}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 1}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4621819117588971520}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 2}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4636737291354636288}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 4}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4666723172467343360}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 8}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4726483295884279808}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 16}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4846369599423283200}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 32}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 5085611494797045271}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 64}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 5564284217833028085}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 128}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 6521906365687930162}},
									},
								},
								[]any{alSym("set!"), alSym("val"), []any{alSym("fdiv"), alSym("val"), alSym("pow")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("big256"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("ae"), 256}, 1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("big256"), 0},
									[]any{alSym("set!"), alSym("ae"), []any{alSym("-"), alSym("ae"), 256}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 1}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4621819117588971520}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 2}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4636737291354636288}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 4}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4666723172467343360}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 8}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4726483295884279808}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 16}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 4846369599423283200}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 32}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 5085611494797045271}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 64}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 5564284217833028085}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 128}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 6521906365687930162}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ae"), 256}, 0},
									[]any{
										alSym("set!"),
										alSym("pow"),
										[]any{alSym("fmul"), alSym("pow"), []any{alSym("bits->f64"), 8436737289693151036}},
									},
								},
								[]any{alSym("set!"), alSym("val"), []any{alSym("fmul"), alSym("val"), alSym("pow")}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("big256"), 0},
									[]any{
										alSym("set!"),
										alSym("val"),
										[]any{alSym("fmul"), alSym("val"), []any{alSym("bits->f64"), 8436737289693151036}},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("neg"), 0},
					[]any{
						alSym("set!"),
						alSym("val"),
						[]any{
							alSym("bits->f64"),
							[]any{alSym("xor"), []any{alSym("f64->bits"), alSym("val")}, -9223372036854775808},
						},
					},
				},
				[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 0, alSym("val")},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
			},
		},
	}
}

// Emit the gated f64 decimal parser: a frameless common-case inline fast path (1..15 digits,
// optional fraction, no exponent, 1-load `rt_d_pow10_16` scaling), a cold slow path, and the
// full-range out-of-line parse kernel (`rt_ffi_parse_f64_core`).
// local
func xaAirRtPalFfiParseF64Routines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_parse_f64_to",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("ofv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("ev")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wf"), alSym("i64"), []any{alSym("val->i64"), alSym("ofv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("ws"), alSym("wp")},
									[]any{alSym("or"), alSym("we"), []any{alSym("or"), alSym("wo"), alSym("wf")}},
								},
								7,
							},
							0,
						},
						[]any{
							alSym("<"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), []any{alSym("-"), alSym("ws"), 8}, alSym("ws")},
								[]any{alSym("or"), []any{alSym("-"), alSym("wo"), 8}, alSym("wo")},
							},
							0,
						},
						[]any{alSym("u>"), alSym("wp"), alSym("we")},
						[]any{alSym("u>"), alSym("we"), 2147483648},
						[]any{alSym("<="), alSym("wf"), []any{alSym("-"), 0, alSym("wo")}},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_parse_f64_to_slow",
						alSym("sv"),
						alSym("pv"),
						alSym("ev"),
						alSym("ov"),
						alSym("ofv"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("s"), alSym("i64"), []any{alSym("shr"), alSym("ws"), 3}},
						[]any{alSym("pos0"), alSym("i64"), []any{alSym("shr"), alSym("wp"), 3}},
						[]any{alSym("end"), alSym("i64"), []any{alSym("shr"), alSym("we"), 3}},
						[]any{
							alSym("out"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("shr"), alSym("wo"), 3}, []any{alSym("sar"), alSym("wf"), 3}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pos0"), alSym("end")},
						[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("cur"), alSym("i64"), alSym("pos0")},
							[]any{alSym("m"), alSym("i64"), 0},
							[]any{alSym("nf"), alSym("i64"), 0},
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
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("cur")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("b"), 45},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("nf"), 1},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 1}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("cur"), alSym("end")},
										[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
									},
									[]any{
										alSym("set!"),
										alSym("b"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("cur")},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), []any{alSym("-"), alSym("b"), 48}, 9},
								[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("cur"), alSym("end")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d"),
										alSym("i64"),
										[]any{
											alSym("-"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("cur")},
											},
											48,
										},
									},
								},
								[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
								[]any{
									alSym("set!"),
									alSym("m"),
									[]any{alSym("+"), []any{alSym("*"), alSym("m"), 10}, alSym("d")},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("m"), 1000000000000000},
									[]any{
										alSym("tailcall"),
										"rt_ffi_parse_f64_core",
										alSym("s"),
										alSym("pos0"),
										alSym("end"),
										alSym("out"),
									},
								},
								[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("cur"), alSym("end")},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("cur")},
									},
									46,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 1}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("cur"), alSym("end")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("d"),
													alSym("i64"),
													[]any{
														alSym("-"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("cur")},
														},
														48,
													},
												},
											},
											[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
											[]any{
												alSym("set!"),
												alSym("m"),
												[]any{alSym("+"), []any{alSym("*"), alSym("m"), 10}, alSym("d")},
											},
											[]any{alSym("set!"), alSym("nf"), []any{alSym("+"), alSym("nf"), 2}},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym(">="), alSym("m"), 1000000000000000},
													[]any{alSym(">="), alSym("nf"), 32},
												},
												[]any{
													alSym("tailcall"),
													"rt_ffi_parse_f64_core",
													alSym("s"),
													alSym("pos0"),
													alSym("end"),
													alSym("out"),
												},
											},
											[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 1}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("nf"), 2},
										[]any{alSym("ret"), []any{alSym("fix-word"), -16}},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("cur"), alSym("end")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ec"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("cur")},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("ec"), 101}, []any{alSym("=="), alSym("ec"), 69}},
									[]any{
										alSym("tailcall"),
										"rt_ffi_parse_f64_core",
										alSym("s"),
										alSym("pos0"),
										alSym("end"),
										alSym("out"),
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("val"), alSym("f64"), []any{alSym("i64->f64"), alSym("m")}},
								[]any{alSym("fdig"), alSym("i64"), []any{alSym("shr"), alSym("nf"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("fdig"), 0},
								[]any{
									alSym("set!"),
									alSym("val"),
									[]any{
										alSym("fdiv"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("f64"),
											[]any{
												alSym("i64->ptr"),
												[]any{
													alSym("+"),
													[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_pow10_16"}},
													[]any{alSym("shl"), alSym("fdig"), 3},
												},
											},
											0,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("nf"), 1}, 0},
								[]any{
									alSym("set!"),
									alSym("val"),
									[]any{
										alSym("bits->f64"),
										[]any{alSym("xor"), []any{alSym("f64->bits"), alSym("val")}, -9223372036854775808},
									},
								},
							},
							[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 0, alSym("val")},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cur"), 3}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_parse_f64_to_slow",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("ofv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("sv")}},
					[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ev")}},
					[]any{alSym("base"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ov")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ofv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("s"), 0}, []any{alSym("=="), alSym("base"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("pos"), alSym("end")},
						[]any{alSym("u>"), alSym("end"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("end")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("out"),
							alSym("i64"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("base"), alSym("off")},
						},
					},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("out"), 8},
					[]any{
						alSym("tailcall"),
						"rt_ffi_parse_f64_core",
						alSym("s"),
						alSym("pos"),
						alSym("end"),
						alSym("out"),
					},
				},
			},
		},
		xaAppendFast(
			[]any{
				alSym("routine"),
				"rt_ffi_parse_f64_core",
				[]any{
					[]any{alSym("s"), alSym("i64")},
					[]any{alSym("pos"), alSym("i64")},
					[]any{alSym("end"), alSym("i64")},
					[]any{alSym("out"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
			},
			xaAirRtPalFfiParseF64CoreBody(),
		),
	}
}

// Cold slow paths for the zero-copy FFI scan, span-eq, copy-at, and memcpy entrypoints.
// Kept out-of-line so the hot entrypoints contain zero calls and compile 100% frameless.
// local
func xaAirRtPalFfiScanSlowRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_scan_slow",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("lo"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("sv")}},
					[]any{alSym("hi"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ev")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("lo"), 0},
							[]any{alSym("<"), alSym("hi"), alSym("lo")},
						},
						[]any{alSym("u>"), alSym("hi"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("hi"), 0},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("hi")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 0},
					[]any{alSym("tailcall"), "rt_w1d_json_special", alSym("p"), alSym("lo"), alSym("hi")},
					[]any{alSym("tailcall"), "rt_w1d_skip_ws_rest", alSym("p"), alSym("lo"), alSym("hi")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_span_eq_slow",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("litv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("litv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wl"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wl"), 2}},
								8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
						[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("p"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("off"), 0},
							[]any{alSym("u>"), alSym("n"), 268435456},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("addr"),
								alSym("i64"),
								[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("n"), 0},
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), alSym("n")},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_eq_bytes_val",
							alSym("addr"),
							alSym("n"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("litv")}, 2}, 16},
							alSym("n"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_copy_at_slow",
			[]any{
				[]any{alSym("dpv"), alSym("val")},
				[]any{alSym("dov"), alSym("val")},
				[]any{alSym("spv"), alSym("val")},
				[]any{alSym("sov"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("dp"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("dpv")}},
					[]any{alSym("doff"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("dov")}},
					[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("spv")}},
					[]any{alSym("soff"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("sov")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("dp"), 0}, []any{alSym("=="), alSym("sp"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("d"),
							alSym("i64"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("dp"), alSym("doff")},
						},
						[]any{
							alSym("s"),
							alSym("i64"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("sp"), alSym("soff")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("d"), 0}, []any{alSym("=="), alSym("s"), 0}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("d"), alSym("n")},
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("n")},
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_memcpy_raw", alSym("d"), alSym("s"), alSym("n")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_memcpy_slow",
			[]any{
				[]any{alSym("dstv"), alSym("val")},
				[]any{alSym("srcv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("d"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("dstv")}},
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("srcv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("d"), 0}, []any{alSym("=="), alSym("s"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("d"), alSym("n")},
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("n")},
					},
				},
				[]any{alSym("tailcall"), "rt_ffi_memcpy_raw", alSym("d"), alSym("s"), alSym("n")},
			},
		},
	}
}

// Zero-copy FFI scan, span-eq & short-span memcpy routines (tier-1 sandbox=2 gated, bounds/wrap checked).
// Frameless foreign-buffer byte-equality comparison (`ffi-memeq p1 o1 p2 o2 n`) delegating to SIMD `rt_w1d_eq_bytes_val`.
// local
func xaAirRtPalFfiMemeqRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_memeq_slow",
			[]any{
				[]any{alSym("p1v"), alSym("val")},
				[]any{alSym("o1v"), alSym("val")},
				[]any{alSym("p2v"), alSym("val")},
				[]any{alSym("o2v"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p1"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("p1v")}},
					[]any{alSym("o1"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("o1v")}},
					[]any{alSym("p2"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("p2v")}},
					[]any{alSym("o2"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("o2v")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("p1"), 0}, []any{alSym("=="), alSym("p2"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("u>"), alSym("n"), 268435456}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("a1"),
							alSym("i64"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p1"), alSym("o1")},
						},
						[]any{
							alSym("a2"),
							alSym("i64"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p2"), alSym("o2")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("a1"), 0}, []any{alSym("=="), alSym("a2"), 0}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("a1"), alSym("n")},
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("a2"), alSym("n")},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret"), []any{alSym("true")}}},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_bytes_val",
						alSym("a1"),
						alSym("n"),
						alSym("a2"),
						alSym("n"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_memeq",
			[]any{
				[]any{alSym("p1v"), alSym("val")},
				[]any{alSym("o1v"), alSym("val")},
				[]any{alSym("p2v"), alSym("val")},
				[]any{alSym("o2v"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp1"), alSym("i64"), []any{alSym("val->i64"), alSym("p1v")}},
					[]any{alSym("wo1"), alSym("i64"), []any{alSym("val->i64"), alSym("o1v")}},
					[]any{alSym("wp2"), alSym("i64"), []any{alSym("val->i64"), alSym("p2v")}},
					[]any{alSym("wo2"), alSym("i64"), []any{alSym("val->i64"), alSym("o2v")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("wp1"), alSym("wo1")},
									[]any{alSym("or"), alSym("wp2"), []any{alSym("or"), alSym("wo2"), alSym("wn")}},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("wp1"), 0},
						[]any{alSym("<="), alSym("wp2"), 0},
						[]any{alSym("<="), alSym("wo1"), []any{alSym("-"), 0, alSym("wp1")}},
						[]any{alSym("<="), alSym("wo2"), []any{alSym("-"), 0, alSym("wp2")}},
						[]any{alSym("u>"), alSym("wn"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_memeq_slow",
						alSym("p1v"),
						alSym("o1v"),
						alSym("p2v"),
						alSym("o2v"),
						alSym("nv"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("n"), alSym("i64"), []any{alSym("shr"), alSym("wn"), 3}},
						[]any{
							alSym("a1"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("shr"), alSym("wp1"), 3}, []any{alSym("sar"), alSym("wo1"), 3}},
						},
						[]any{
							alSym("a2"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("shr"), alSym("wp2"), 3}, []any{alSym("sar"), alSym("wo2"), 3}},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret"), []any{alSym("true")}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 4},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("a1")}, 0},
									},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("a2")}, 0},
									},
								},
								[]any{alSym("true")},
								[]any{nil},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("n"), 8},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("n"), 4},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("a1")}, 0},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("a2")}, 0},
												},
											},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("a1")},
														[]any{alSym("-"), alSym("n"), 4},
													},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("a2")},
														[]any{alSym("-"), alSym("n"), 4},
													},
												},
											},
										},
										[]any{alSym("true")},
										[]any{nil},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("n"), 2},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("a1")}, 0},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("a2")}, 0},
												},
											},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i16"),
														[]any{alSym("i64->ptr"), alSym("a1")},
														[]any{alSym("-"), alSym("n"), 2},
													},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i16"),
														[]any{alSym("i64->ptr"), alSym("a2")},
														[]any{alSym("-"), alSym("n"), 2},
													},
												},
											},
										},
										[]any{alSym("true")},
										[]any{nil},
									},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("a1")}, 0},
										},
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("a2")}, 0},
										},
									},
									[]any{alSym("true")},
									[]any{nil},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("n"), 32},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("p1"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("a1")}},
								[]any{alSym("p2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("a2")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("n"), 16},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), alSym("p1"), 0},
													[]any{alSym("load"), alSym("i64"), alSym("p2"), 0},
												},
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), alSym("p1"), []any{alSym("-"), alSym("n"), 8}},
													[]any{alSym("load"), alSym("i64"), alSym("p2"), []any{alSym("-"), alSym("n"), 8}},
												},
											},
											0,
										},
										[]any{alSym("true")},
										[]any{nil},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("or"),
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("p1"), 0},
														[]any{alSym("load"), alSym("i64"), alSym("p2"), 0},
													},
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("p1"), 8},
														[]any{alSym("load"), alSym("i64"), alSym("p2"), 8},
													},
												},
												[]any{
													alSym("or"),
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("p1"), []any{alSym("-"), alSym("n"), 16}},
														[]any{alSym("load"), alSym("i64"), alSym("p2"), []any{alSym("-"), alSym("n"), 16}},
													},
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("p1"), []any{alSym("-"), alSym("n"), 8}},
														[]any{alSym("load"), alSym("i64"), alSym("p2"), []any{alSym("-"), alSym("n"), 8}},
													},
												},
											},
											0,
										},
										[]any{alSym("true")},
										[]any{nil},
									},
								},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_bytes_val",
						alSym("a1"),
						alSym("n"),
						alSym("a2"),
						alSym("n"),
					},
				},
			},
		},
	}
}

// Portable stubs for the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaves on non-x86-64-SysV targets.
func xaAirRtPalFfiBmi2Nonx64Stubs() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_bmi2_probe",
			[]any{[]any{alSym("dummy"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 2},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_leb128_dec_bmi2",
			[]any{
				[]any{alSym("s"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("end"), alSym("i64")},
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("mc"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_leb128_enc_bmi2",
			[]any{
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("mc"), alSym("i64")},
				[]any{alSym("out"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("cap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
		},
	}
}

// Frameless LEB128 and ZigZag varint decoders writing full 64-bit words directly to foreign memory. Every
// `(data "rt_d_ffi_bmi2_flags")` site lowers to its own 8-byte cell, so only the `_core` routines read the BMI2 flag
// (each probes once and keeps its own copy); the builtins tail-call them instead of testing a cell nothing writes.
// local
func xaAirRtPalFfiLeb128ReadRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_leb128_core",
			[]any{
				[]any{alSym("s"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("end"), alSym("i64")},
				[]any{alSym("out"), alSym("i64")},
				[]any{alSym("zz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("fp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ffi_bmi2_flags"}}},
							},
							[]any{alSym("bf"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("bf"), []any{alSym("call"), "rt_ffi_bmi2_probe", 0}},
								[]any{alSym("store"), alSym("i64"), alSym("fp"), 0, alSym("bf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 1},
							[]any{
								alSym("tailcall"),
								"rt_ffi_leb128_dec_bmi2",
								alSym("s"),
								alSym("pos"),
								alSym("end"),
								alSym("out"),
								[]any{alSym("if"), []any{alSym("=="), alSym("zz"), 0}, -1, -2},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("progn")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("pos"), alSym("end")},
				[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("b0"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("pos")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("b0"), 128},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v0"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("zz"), 0},
									alSym("b0"),
									[]any{
										alSym("xor"),
										[]any{alSym("shr"), alSym("b0"), 1},
										[]any{alSym("-"), 0, []any{alSym("and"), alSym("b0"), 1}},
									},
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out")}, 0, alSym("v0")},
						[]any{
							alSym("ret"),
							[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 1}, 3}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("acc"), alSym("i64"), []any{alSym("and"), alSym("b0"), 127}},
						[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("pos"), 1}},
						[]any{alSym("sh"), alSym("i64"), 7},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), []any{alSym("-"), alSym("end"), alSym("pos")}, 10},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{
										alSym("shr"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s")}, alSym("pos")},
										8,
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("sh"), 56},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("b"), alSym("i64"), []any{alSym("and"), alSym("w"), 255}}},
									[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("or"),
											alSym("acc"),
											[]any{alSym("shl"), []any{alSym("and"), alSym("b"), 127}, alSym("sh")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("b"), 128},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("zz"), 0},
												[]any{
													alSym("set!"),
													alSym("acc"),
													[]any{
														alSym("xor"),
														[]any{alSym("shr"), alSym("acc"), 1},
														[]any{alSym("-"), 0, []any{alSym("and"), alSym("acc"), 1}},
													},
												},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out")}, 0, alSym("acc")},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p"), 3}}},
										},
									},
									[]any{alSym("set!"), alSym("w"), []any{alSym("shr"), alSym("w"), 8}},
									[]any{alSym("set!"), alSym("sh"), []any{alSym("+"), alSym("sh"), 7}},
								},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("sh"), 63},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("p"), alSym("end")},
							[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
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
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
									},
								},
							},
							[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("or"),
									alSym("acc"),
									[]any{alSym("shl"), []any{alSym("and"), alSym("b"), 127}, alSym("sh")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("b"), 128}, 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("zz"), 0},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{
												alSym("xor"),
												[]any{alSym("shr"), alSym("acc"), 1},
												[]any{alSym("-"), 0, []any{alSym("and"), alSym("acc"), 1}},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out")}, 0, alSym("acc")},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p"), 3}}},
								},
							},
							[]any{alSym("set!"), alSym("sh"), []any{alSym("+"), alSym("sh"), 7}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("p"), alSym("end")},
						[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("b9"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("b9"), 1},
							[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
						},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{alSym("or"), alSym("acc"), []any{alSym("shl"), alSym("b9"), 63}},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("zz"), 0},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("xor"),
									[]any{alSym("shr"), alSym("acc"), 1},
									[]any{alSym("-"), 0, []any{alSym("and"), alSym("acc"), 1}},
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out")}, 0, alSym("acc")},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_leb128_slow",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("ofv"), alSym("val")},
				[]any{alSym("zz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("sv")}},
					[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ev")}},
					[]any{alSym("base"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ov")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ofv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("s"), 0}, []any{alSym("=="), alSym("base"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("u>"), alSym("pos"), alSym("end")},
						[]any{alSym("u>"), alSym("end"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("end")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("out"),
							alSym("i64"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("base"), alSym("off")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("out"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("out"), 8},
					[]any{
						alSym("tailcall"),
						"rt_ffi_read_leb128_core",
						alSym("s"),
						alSym("pos"),
						alSym("end"),
						alSym("out"),
						alSym("zz"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_leb128_to",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("ofv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("ev")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wf"), alSym("i64"), []any{alSym("val->i64"), alSym("ofv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("ws"), alSym("wp")},
									[]any{alSym("or"), alSym("we"), []any{alSym("or"), alSym("wo"), alSym("wf")}},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("ws"), 0},
						[]any{alSym("<="), alSym("wo"), 0},
						[]any{alSym("<="), alSym("wf"), []any{alSym("-"), 0, alSym("wo")}},
						[]any{alSym("u>"), alSym("wp"), alSym("we")},
						[]any{alSym("u>"), alSym("we"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_read_leb128_slow",
						alSym("sv"),
						alSym("pv"),
						alSym("ev"),
						alSym("ov"),
						alSym("ofv"),
						0,
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_read_leb128_core",
					[]any{alSym("shr"), alSym("ws"), 3},
					[]any{alSym("shr"), alSym("wp"), 3},
					[]any{alSym("shr"), alSym("we"), 3},
					[]any{alSym("+"), []any{alSym("shr"), alSym("wo"), 3}, []any{alSym("sar"), alSym("wf"), 3}},
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_zigzag_to",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("ofv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("ev")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wf"), alSym("i64"), []any{alSym("val->i64"), alSym("ofv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("ws"), alSym("wp")},
									[]any{alSym("or"), alSym("we"), []any{alSym("or"), alSym("wo"), alSym("wf")}},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("ws"), 0},
						[]any{alSym("<="), alSym("wo"), 0},
						[]any{alSym("<="), alSym("wf"), []any{alSym("-"), 0, alSym("wo")}},
						[]any{alSym("u>"), alSym("wp"), alSym("we")},
						[]any{alSym("u>"), alSym("we"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_read_leb128_slow",
						alSym("sv"),
						alSym("pv"),
						alSym("ev"),
						alSym("ov"),
						alSym("ofv"),
						1,
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_read_leb128_core",
					[]any{alSym("shr"), alSym("ws"), 3},
					[]any{alSym("shr"), alSym("wp"), 3},
					[]any{alSym("shr"), alSym("we"), 3},
					[]any{alSym("+"), []any{alSym("shr"), alSym("wo"), 3}, []any{alSym("sar"), alSym("wf"), 3}},
					1,
				},
			},
		},
	}
}

// Frameless LEB128 and ZigZag varint encoders writing directly to foreign buffers (atomic on buffer full).
// local
func xaAirRtPalFfiLeb128WriteRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_write_leb128_core",
			[]any{
				[]any{alSym("out"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("cap"), alSym("i64")},
				[]any{alSym("u"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("fp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ffi_bmi2_flags"}}},
							},
							[]any{alSym("bf"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("bf"), []any{alSym("call"), "rt_ffi_bmi2_probe", 0}},
								[]any{alSym("store"), alSym("i64"), alSym("fp"), 0, alSym("bf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 1},
							[]any{
								alSym("tailcall"),
								"rt_ffi_leb128_enc_bmi2",
								alSym("u"),
								-1,
								alSym("out"),
								alSym("pos"),
								alSym("cap"),
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("progn")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("pos"), alSym("cap")},
				[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), alSym("u"), 128},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("out")},
						alSym("pos"),
						[]any{alSym("trunc"), alSym("i8"), alSym("u")},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 1}, 3}},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), []any{alSym("-"), alSym("cap"), alSym("pos")}, 10},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("p"), alSym("i64"), alSym("pos")},
						[]any{alSym("v"), alSym("i64"), alSym("u")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u>="), alSym("v"), 128},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("out")},
							alSym("p"),
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{alSym("or"), []any{alSym("and"), alSym("v"), 127}, 128},
							},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
						[]any{alSym("set!"), alSym("v"), []any{alSym("shr"), alSym("v"), 7}},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("out")},
						alSym("p"),
						[]any{alSym("trunc"), alSym("i8"), alSym("v")},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("p"), 1}, 3}},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{true, alSym("i64"), alSym("u")}, []any{alSym("need"), alSym("i64"), 1}},
				[]any{
					alSym("while"),
					[]any{alSym("u>="), true, 128},
					[]any{alSym("set!"), true, []any{alSym("shr"), true, 7}},
					[]any{alSym("set!"), alSym("need"), []any{alSym("+"), alSym("need"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), []any{alSym("+"), alSym("pos"), alSym("need")}, alSym("cap")},
					[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("p"), alSym("i64"), alSym("pos")},
						[]any{alSym("v"), alSym("i64"), alSym("u")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u>="), alSym("v"), 128},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("out")},
							alSym("p"),
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{alSym("or"), []any{alSym("and"), alSym("v"), 127}, 128},
							},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
						[]any{alSym("set!"), alSym("v"), []any{alSym("shr"), alSym("v"), 7}},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("out")},
						alSym("p"),
						[]any{alSym("trunc"), alSym("i8"), alSym("v")},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("p"), 1}, 3}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_leb128_slow",
			[]any{
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("vv"), alSym("val")},
				[]any{alSym("zz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ov")}},
					[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("cv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("out"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("u>"), alSym("pos"), alSym("cap")},
						[]any{alSym("u>"), alSym("cap"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("out"), alSym("cap")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("zz"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("u"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("vv")}}},
						[]any{
							alSym("tailcall"),
							"rt_ffi_write_leb128_core",
							alSym("out"),
							alSym("pos"),
							alSym("cap"),
							alSym("u"),
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("vv")}}},
						[]any{
							alSym("tailcall"),
							"rt_ffi_write_leb128_core",
							alSym("out"),
							alSym("pos"),
							alSym("cap"),
							[]any{alSym("xor"), []any{alSym("shl"), alSym("v"), 1}, []any{alSym("sar"), alSym("v"), 63}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_leb128",
			[]any{
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("vv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cv")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("vv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("wo"), alSym("wp")},
									[]any{alSym("or"), alSym("wc"), alSym("wv")},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("wo"), 0},
						[]any{alSym("<"), alSym("wv"), 0},
						[]any{alSym("u>"), alSym("wp"), alSym("wc")},
						[]any{alSym("u>"), alSym("wc"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_leb128_slow",
						alSym("ov"),
						alSym("pv"),
						alSym("cv"),
						alSym("vv"),
						0,
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_write_leb128_core",
					[]any{alSym("shr"), alSym("wo"), 3},
					[]any{alSym("shr"), alSym("wp"), 3},
					[]any{alSym("shr"), alSym("wc"), 3},
					[]any{alSym("shr"), alSym("wv"), 3},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_zigzag",
			[]any{
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("vv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cv")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("vv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("wo"), alSym("wp")},
									[]any{alSym("or"), alSym("wc"), alSym("wv")},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("wo"), 0},
						[]any{alSym("u>"), alSym("wp"), alSym("wc")},
						[]any{alSym("u>"), alSym("wc"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_leb128_slow",
						alSym("ov"),
						alSym("pv"),
						alSym("cv"),
						alSym("vv"),
						1,
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}}},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_leb128_core",
						[]any{alSym("shr"), alSym("wo"), 3},
						[]any{alSym("shr"), alSym("wp"), 3},
						[]any{alSym("shr"), alSym("wc"), 3},
						[]any{alSym("xor"), []any{alSym("shl"), alSym("v"), 1}, []any{alSym("sar"), alSym("v"), 63}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_zigzag_from_slow",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("sfv"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("sv")}},
					[]any{alSym("sf"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("sfv")}},
					[]any{alSym("out"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ov")}},
					[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("cv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("s"), 0}, []any{alSym("=="), alSym("out"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("u>"), alSym("pos"), alSym("cap")},
						[]any{alSym("u>"), alSym("cap"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("out"), alSym("cap")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("saddr"),
							alSym("i64"),
							[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("sf")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("saddr"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("saddr"), 8},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("saddr")}, 0},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_ffi_write_leb128_core",
							alSym("out"),
							alSym("pos"),
							alSym("cap"),
							[]any{alSym("xor"), []any{alSym("shl"), alSym("v"), 1}, []any{alSym("sar"), alSym("v"), 63}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_zigzag_from",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("sfv"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wsf"), alSym("i64"), []any{alSym("val->i64"), alSym("sfv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("ws"), alSym("wsf")},
									[]any{alSym("or"), alSym("wo"), []any{alSym("or"), alSym("wp"), alSym("wc")}},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("ws"), 0},
						[]any{alSym("<="), alSym("wo"), 0},
						[]any{alSym("<="), alSym("wsf"), []any{alSym("-"), 0, alSym("ws")}},
						[]any{alSym("u>"), alSym("wp"), alSym("wc")},
						[]any{alSym("u>"), alSym("wc"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_zigzag_from_slow",
						alSym("sv"),
						alSym("sfv"),
						alSym("ov"),
						alSym("pv"),
						alSym("cv"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("v"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("shr"), alSym("ws"), 3}, []any{alSym("sar"), alSym("wsf"), 3}},
								},
								0,
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_leb128_core",
						[]any{alSym("shr"), alSym("wo"), 3},
						[]any{alSym("shr"), alSym("wp"), 3},
						[]any{alSym("shr"), alSym("wc"), 3},
						[]any{alSym("xor"), []any{alSym("shl"), alSym("v"), 1}, []any{alSym("sar"), alSym("v"), 63}},
					},
				},
			},
		},
	}
}

// Bulk frameless non-overlapping ZigZag LEB128 array decoder (`ffi-read-zigzag-array`).
// Source and destination buffers must not overlap (same contract as `ffi-memcpy` / `ffi-copy-at`).
// local
func xaAirRtPalFfiLeb128ReadArrayRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_zigzag_arr_core",
			[]any{
				[]any{alSym("s"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("end"), alSym("i64")},
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("fp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ffi_bmi2_flags"}}},
							},
							[]any{alSym("bf"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("bf"), []any{alSym("call"), "rt_ffi_bmi2_probe", 0}},
								[]any{alSym("store"), alSym("i64"), alSym("fp"), 0, alSym("bf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 1},
							[]any{
								alSym("tailcall"),
								"rt_ffi_leb128_dec_bmi2",
								alSym("s"),
								alSym("pos"),
								alSym("end"),
								alSym("dst"),
								alSym("cnt"),
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("progn")}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("i64"), alSym("pos")},
					[]any{alSym("d"), alSym("i64"), alSym("dst")},
					[]any{alSym("rem"), alSym("i64"), alSym("cnt")},
					[]any{alSym("safe"), alSym("i64"), []any{alSym("-"), alSym("end"), 10}},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("rem"), 0},
						[]any{alSym("<="), alSym("p"), alSym("safe")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("w"), 128}, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("b0"), alSym("i64"), []any{alSym("and"), alSym("w"), 127}}},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("d")},
									0,
									[]any{
										alSym("xor"),
										[]any{alSym("shr"), alSym("b0"), 1},
										[]any{alSym("-"), 0, []any{alSym("and"), alSym("b0"), 1}},
									},
								},
								[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("acc"), alSym("i64"), []any{alSym("and"), alSym("w"), 127}},
									[]any{alSym("rw"), alSym("i64"), []any{alSym("shr"), alSym("w"), 8}},
									[]any{alSym("sh"), alSym("i64"), 7},
									[]any{alSym("done"), alSym("i64"), 0},
								},
								[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("and"), []any{alSym("<"), alSym("sh"), 56}, []any{alSym("=="), alSym("done"), 0}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("b"), alSym("i64"), []any{alSym("and"), alSym("rw"), 255}}},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{
												alSym("or"),
												alSym("acc"),
												[]any{alSym("shl"), []any{alSym("and"), alSym("b"), 127}, alSym("sh")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("b"), 128},
											[]any{alSym("set!"), alSym("done"), 1},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("rw"), []any{alSym("shr"), alSym("rw"), 8}},
												[]any{alSym("set!"), alSym("sh"), []any{alSym("+"), alSym("sh"), 7}},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("done"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("b8"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
												},
											},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{alSym("or"), alSym("acc"), []any{alSym("shl"), []any{alSym("and"), alSym("b8"), 127}, 56}},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("b8"), 128},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("b9"),
														alSym("i64"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("u>"), alSym("b9"), 1},
													[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
												},
												[]any{
													alSym("set!"),
													alSym("acc"),
													[]any{alSym("or"), alSym("acc"), []any{alSym("shl"), alSym("b9"), 63}},
												},
												[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
											},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("d")},
									0,
									[]any{
										alSym("xor"),
										[]any{alSym("shr"), alSym("acc"), 1},
										[]any{alSym("-"), 0, []any{alSym("and"), alSym("acc"), 1}},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), 8}},
					[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("rem"), 0},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("p"), alSym("end")},
						[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("b0"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
								},
							},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("b0"), 128},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("d")},
								0,
								[]any{
									alSym("xor"),
									[]any{alSym("shr"), alSym("b0"), 1},
									[]any{alSym("-"), 0, []any{alSym("and"), alSym("b0"), 1}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("acc"), alSym("i64"), []any{alSym("and"), alSym("b0"), 127}},
									[]any{alSym("sh"), alSym("i64"), 7},
									[]any{alSym("done"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("and"), []any{alSym("<"), alSym("sh"), 63}, []any{alSym("=="), alSym("done"), 0}},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("p"), alSym("end")},
										[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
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
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
												},
											},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{
												alSym("or"),
												alSym("acc"),
												[]any{alSym("shl"), []any{alSym("and"), alSym("b"), 127}, alSym("sh")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("b"), 128}, 0},
											[]any{alSym("set!"), alSym("done"), 1},
											[]any{alSym("set!"), alSym("sh"), []any{alSym("+"), alSym("sh"), 7}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("done"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("p"), alSym("end")},
											[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("b9"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s")}, alSym("p")},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("b9"), 1},
												[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
											},
											[]any{
												alSym("set!"),
												alSym("acc"),
												[]any{alSym("or"), alSym("acc"), []any{alSym("shl"), alSym("b9"), 63}},
											},
											[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("d")},
									0,
									[]any{
										alSym("xor"),
										[]any{alSym("shr"), alSym("acc"), 1},
										[]any{alSym("-"), 0, []any{alSym("and"), alSym("acc"), 1}},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), 8}},
					[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_zigzag_arr_slow",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("dv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("sv")}},
					[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ev")}},
					[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("dv")}},
					[]any{alSym("cnt"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("cv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("s"), 0}, []any{alSym("=="), alSym("dst"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("u>"), alSym("pos"), alSym("end")},
						[]any{alSym("u>"), alSym("end"), 268435456},
						[]any{alSym("<"), alSym("cnt"), 0},
						[]any{alSym("u>"), alSym("cnt"), 33554432},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), alSym("end")},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("cnt"), 0},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("dst"), []any{alSym("shl"), alSym("cnt"), 3}},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_read_zigzag_arr_core",
					alSym("s"),
					alSym("pos"),
					alSym("end"),
					alSym("dst"),
					alSym("cnt"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_zigzag_array",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("ev"), alSym("val")},
				[]any{alSym("dv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("ev")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dv")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("ws"), alSym("wp")},
									[]any{alSym("or"), alSym("we"), []any{alSym("or"), alSym("wd"), alSym("wc")}},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("ws"), 0},
						[]any{alSym("<="), alSym("wd"), 0},
						[]any{alSym("u>"), alSym("wp"), alSym("we")},
						[]any{alSym("u>"), alSym("we"), 2147483648},
						[]any{alSym("u>"), alSym("wc"), 268435456},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_read_zigzag_arr_slow",
						alSym("sv"),
						alSym("pv"),
						alSym("ev"),
						alSym("dv"),
						alSym("cv"),
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_read_zigzag_arr_core",
					[]any{alSym("shr"), alSym("ws"), 3},
					[]any{alSym("shr"), alSym("wp"), 3},
					[]any{alSym("shr"), alSym("we"), 3},
					[]any{alSym("shr"), alSym("wd"), 3},
					[]any{alSym("shr"), alSym("wc"), 3},
				},
			},
		},
	}
}

// Bulk frameless non-overlapping ZigZag LEB128 array encoder (`ffi-write-zigzag-array`).
// local
func xaAirRtPalFfiLeb128WriteArrayRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_write_zigzag_arr_core",
			[]any{
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("out"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("cap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("fp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ffi_bmi2_flags"}}},
							},
							[]any{alSym("bf"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("bf"), []any{alSym("call"), "rt_ffi_bmi2_probe", 0}},
								[]any{alSym("store"), alSym("i64"), alSym("fp"), 0, alSym("bf")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bf"), 1},
							[]any{
								alSym("tailcall"),
								"rt_ffi_leb128_enc_bmi2",
								alSym("src"),
								alSym("cnt"),
								alSym("out"),
								alSym("pos"),
								alSym("cap"),
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("progn")}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s"), alSym("i64"), alSym("src")},
					[]any{alSym("rem"), alSym("i64"), alSym("cnt")},
					[]any{alSym("p"), alSym("i64"), alSym("pos")},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("rem"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sv"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s")}, 0},
							},
							[]any{
								alSym("u"),
								alSym("i64"),
								[]any{alSym("xor"), []any{alSym("shl"), alSym("sv"), 1}, []any{alSym("sar"), alSym("sv"), 63}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("p"), alSym("cap")},
								[]any{alSym("u<"), alSym("u"), 128},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("out")},
									alSym("p"),
									[]any{alSym("trunc"), alSym("i8"), alSym("u")},
								},
								[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), []any{alSym("-"), alSym("cap"), alSym("p")}, 10},
								[]any{
									alSym("progn"),
									[]any{
										alSym("while"),
										[]any{alSym("u>="), alSym("u"), 128},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("out")},
											alSym("p"),
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{alSym("or"), []any{alSym("and"), alSym("u"), 127}, 128},
											},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
										[]any{alSym("set!"), alSym("u"), []any{alSym("shr"), alSym("u"), 7}},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("out")},
										alSym("p"),
										[]any{alSym("trunc"), alSym("i8"), alSym("u")},
									},
									[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
								},
								[]any{
									alSym("let"),
									[]any{[]any{true, alSym("i64"), alSym("u")}, []any{alSym("need"), alSym("i64"), 1}},
									[]any{
										alSym("while"),
										[]any{alSym("u>="), true, 128},
										[]any{alSym("set!"), true, []any{alSym("shr"), true, 7}},
										[]any{alSym("set!"), alSym("need"), []any{alSym("+"), alSym("need"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), []any{alSym("+"), alSym("p"), alSym("need")}, alSym("cap")},
										[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("u>="), alSym("u"), 128},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("out")},
											alSym("p"),
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{alSym("or"), []any{alSym("and"), alSym("u"), 127}, 128},
											},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
										[]any{alSym("set!"), alSym("u"), []any{alSym("shr"), alSym("u"), 7}},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("out")},
										alSym("p"),
										[]any{alSym("trunc"), alSym("i8"), alSym("u")},
									},
									[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 8}},
					[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_zigzag_arr_slow",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("capv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("sv")}},
					[]any{alSym("cnt"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("cv")}},
					[]any{alSym("out"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ov")}},
					[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("capv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("s"), 0}, []any{alSym("=="), alSym("out"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("cnt"), 0},
						[]any{alSym("u>"), alSym("cnt"), 33554432},
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("u>"), alSym("pos"), alSym("cap")},
						[]any{alSym("u>"), alSym("cap"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("cnt"), 0},
					[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("s"), []any{alSym("shl"), alSym("cnt"), 3}},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("out"), alSym("cap")},
				[]any{
					alSym("tailcall"),
					"rt_ffi_write_zigzag_arr_core",
					alSym("s"),
					alSym("cnt"),
					alSym("out"),
					alSym("pos"),
					alSym("cap"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_zigzag_array",
			[]any{
				[]any{alSym("sv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("capv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wcap"), alSym("i64"), []any{alSym("val->i64"), alSym("capv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("ws"), alSym("wc")},
									[]any{alSym("or"), alSym("wo"), []any{alSym("or"), alSym("wp"), alSym("wcap")}},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("ws"), 0},
						[]any{alSym("<="), alSym("wo"), 0},
						[]any{alSym("u>"), alSym("wc"), 268435456},
						[]any{alSym("u>"), alSym("wp"), alSym("wcap")},
						[]any{alSym("u>"), alSym("wcap"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_zigzag_arr_slow",
						alSym("sv"),
						alSym("cv"),
						alSym("ov"),
						alSym("pv"),
						alSym("capv"),
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_write_zigzag_arr_core",
					[]any{alSym("shr"), alSym("ws"), 3},
					[]any{alSym("shr"), alSym("wc"), 3},
					[]any{alSym("shr"), alSym("wo"), 3},
					[]any{alSym("shr"), alSym("wp"), 3},
					[]any{alSym("shr"), alSym("wcap"), 3},
				},
			},
		},
	}
}

// Zero-division SWAR8 decimal i64 formatter writing signed 64-bit ASCII digits into foreign memory (`ffi-write-i64-dec`).
// local
func xaAirRtPalFfiWriteI64DecRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_write_i64_dec_core",
			[]any{
				[]any{alSym("out"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("cap"), alSym("i64")},
				[]any{alSym("v"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("neg"), alSym("i64"), []any{alSym("if"), []any{alSym("<"), alSym("v"), 0}, 1, 0}},
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("v"), 0},
							[]any{alSym("-"), 0, alSym("v")},
							alSym("v"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("m"), 100000000},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("d"), alSym("i64"), xaAirRtW1nDlen8(alSym("m"))},
							[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("d"), alSym("neg")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), []any{alSym("+"), alSym("pos"), alSym("need")}, alSym("cap")},
							[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("p"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("out"), alSym("pos")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("neg"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i8"), alSym("p"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
									[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 1}},
								},
							},
							xaAirRtW1nPutD8(alSym("p"), alSym("m"), alSym("d")),
							[]any{
								alSym("ret"),
								[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), alSym("need")}, 3}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("m"), 10000000000000000},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hi"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("m"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("lo"),
									alSym("i64"),
									[]any{alSym("-"), alSym("m"), []any{alSym("*"), alSym("hi"), 100000000}},
								},
								[]any{alSym("hd"), alSym("i64"), xaAirRtW1nDlen8(alSym("hi"))},
								[]any{
									alSym("need"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("hd"), 8}, alSym("neg")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), []any{alSym("+"), alSym("pos"), alSym("need")}, alSym("cap")},
								[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("p"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("out"), alSym("pos")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i8"), alSym("p"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
										[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 1}},
									},
								},
								xaAirRtW1nPutD8(alSym("p"), alSym("hi"), alSym("hd")),
								[]any{
									alSym("let*"),
									xaAirRtW1nSwar8Binds(alSym("lo"), alSym("dw_lo")),
									[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("hd"), alSym("dw_lo")},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), alSym("need")}, 3}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("q1"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("m"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("lo"),
									alSym("i64"),
									[]any{alSym("-"), alSym("m"), []any{alSym("*"), alSym("q1"), 100000000}},
								},
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("q1"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("mid"),
									alSym("i64"),
									[]any{alSym("-"), alSym("q1"), []any{alSym("*"), alSym("top"), 100000000}},
								},
								[]any{
									alSym("td"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("top"), 100},
										[]any{alSym("if"), []any{alSym("u<"), alSym("top"), 10}, 1, 2},
										[]any{alSym("if"), []any{alSym("u<"), alSym("top"), 1000}, 3, 4},
									},
								},
								[]any{
									alSym("need"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("td"), 16}, alSym("neg")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), []any{alSym("+"), alSym("pos"), alSym("need")}, alSym("cap")},
								[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("p"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("out"), alSym("pos")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i8"), alSym("p"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
										[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 1}},
									},
								},
								xaAirRtW1nPutD8(alSym("p"), alSym("top"), alSym("td")),
								[]any{
									alSym("let*"),
									xaAirRtW1nSwar8Binds(alSym("mid"), alSym("dw_mid")),
									[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("td"), alSym("dw_mid")},
								},
								[]any{
									alSym("let*"),
									xaAirRtW1nSwar8Binds(alSym("lo"), alSym("dw_lo")),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										[]any{alSym("+"), alSym("td"), 8},
										alSym("dw_lo"),
									},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), alSym("need")}, 3}},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_i64_dec_slow",
			[]any{
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("vv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("ov")}},
					[]any{alSym("pos"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("pv")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("cv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("out"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("u>"), alSym("pos"), alSym("cap")},
						[]any{alSym("u>"), alSym("cap"), 268435456},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_oob"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("out"), alSym("cap")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("vv")}}},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_i64_dec_core",
						alSym("out"),
						alSym("pos"),
						alSym("cap"),
						alSym("v"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_i64_dec",
			[]any{
				[]any{alSym("ov"), alSym("val")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("vv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("ov")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cv")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("vv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("wo"), alSym("wp")},
									[]any{alSym("or"), alSym("wc"), alSym("wv")},
								},
								7,
							},
							0,
						},
						[]any{alSym("<="), alSym("wo"), 0},
						[]any{alSym("u>"), alSym("wp"), alSym("wc")},
						[]any{alSym("u>"), alSym("wc"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_ffi_write_i64_dec_slow",
						alSym("ov"),
						alSym("pv"),
						alSym("cv"),
						alSym("vv"),
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_ffi_write_i64_dec_core",
					[]any{alSym("shr"), alSym("wo"), 3},
					[]any{alSym("shr"), alSym("wp"), 3},
					[]any{alSym("shr"), alSym("wc"), 3},
					[]any{alSym("sar"), alSym("wv"), 3},
				},
			},
		},
	}
}

// Builtins (ffi-read/write-f32, ffi-read/write-u32-be, ffi-read/write-u64-be): IEEE-754 binary32 & big-endian scalar FFI.
// local
func xaAirRtPalFfiBeF32Routines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_read_f32",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_f64_box",
								[]any{
									alSym("f32->f64"),
									[]any{
										alSym("load"),
										alSym("f32"),
										[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
										0,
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
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 4},
				[]any{
					alSym("tailcall"),
					"rt_f64_box",
					[]any{
						alSym("f32->f64"),
						[]any{alSym("load"), alSym("f32"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_f32",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("bits"), alSym("i32"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("v")}}},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
									alSym("bits"),
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 4},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("bits"), alSym("i32"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("v")}}},
					[]any{alSym("store"), alSym("i32"), []any{alSym("i64->ptr"), alSym("addr")}, 0, alSym("bits")},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_u32_be",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("i64->val"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("bswap32"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
													0,
												},
											},
										},
										3,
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
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 4},
				[]any{
					alSym("ret"),
					[]any{
						alSym("i64->val"),
						[]any{
							alSym("shl"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("bswap32"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
								},
							},
							3,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_u32_be",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("or"), alSym("wp"), alSym("wo")}, alSym("wv")},
								7,
							},
							0,
						},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}},
							[]any{alSym("iv"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
								[]any{alSym("u<="), alSym("iv"), 4294967295},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
									[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("iv")}},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
					[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u32", alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 4},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("addr")},
					0,
					[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("x")}},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_read_u64_be",
			[]any{[]any{alSym("pv"), alSym("val")}, []any{alSym("offv"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
						[]any{alSym(">"), alSym("wp"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{
											alSym("bswap64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
												0,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<"), alSym("x"), 1152921504606846976},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("x"), 3}}},
								},
								[]any{alSym("tailcall"), "rt_u64_to_val", alSym("x")},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 8},
				[]any{
					alSym("tailcall"),
					"rt_ffi_u64_to_val",
					[]any{
						alSym("bswap64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_write_u64_be",
			[]any{
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("offv"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("or"), alSym("wp"), alSym("wo")}, alSym("wv")},
								7,
							},
							0,
						},
						[]any{alSym(">"), alSym("wp"), 0},
						[]any{alSym(">="), alSym("wv"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sum"), alSym("i64"), []any{alSym("+"), alSym("wp"), alSym("wo")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sum"), 0},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("wo"), 0},
									[]any{alSym(">="), alSym("sum"), alSym("wp")},
									[]any{alSym("<="), alSym("sum"), alSym("wp")},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sar"), alSym("sum"), 3}},
									0,
									[]any{alSym("bswap64"), []any{alSym("shr"), alSym("wv"), 3}},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("offv")}},
					[]any{
						alSym("addr"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("p"), alSym("off")},
					},
					[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_null_ptr"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call"), "rt_ffi_ptr_add_raw", alSym("addr"), 8},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("addr")},
					0,
					[]any{alSym("bswap64"), alSym("x")},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
	}
}

// Scan routines for foreign-memory JSON parsing, copy-at, memeq, and LEB128/ZigZag codecs.
func xaAirRtPalFfiScanRoutines() any {
	return xaAppendFast(
		[]any{
			[]any{
				alSym("routine"),
				"rt_ffi_memcpy_raw",
				[]any{
					[]any{alSym("d"), alSym("i64")},
					[]any{alSym("s"), alSym("i64")},
					[]any{alSym("n"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("n"), 64},
					[]any{
						alSym("impl"),
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dp"), alSym("i64"), alSym("d")},
									[]any{alSym("sp"), alSym("i64"), alSym("s")},
									[]any{alSym("rem"), alSym("i64"), alSym("n")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u>="), alSym("rem"), 64},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("sv"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
											[]any{alSym("dv"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
											[]any{
												alSym("v0"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 0},
											},
											[]any{
												alSym("v1"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 16},
											},
											[]any{
												alSym("v2"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 32},
											},
											[]any{
												alSym("v3"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 48},
											},
										},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 0, alSym("v0")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 16, alSym("v1")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 32, alSym("v2")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 48, alSym("v3")},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 64}},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("+"), alSym("dp"), 64}},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 64}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("rem"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("sv"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("+"), alSym("s"), alSym("n")}, 64}},
											},
											[]any{
												alSym("dv"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("+"), alSym("d"), alSym("n")}, 64}},
											},
											[]any{
												alSym("v0"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 0},
											},
											[]any{
												alSym("v1"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 16},
											},
											[]any{
												alSym("v2"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 32},
											},
											[]any{
												alSym("v3"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sv"), 48},
											},
										},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 0, alSym("v0")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 16, alSym("v1")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 32, alSym("v2")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dv"), 48, alSym("v3")},
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("d")},
									[]any{alSym("i64->ptr"), alSym("s")},
									alSym("n"),
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("n"), 0},
					[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
						[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("n"), 8},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("n"), 4},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("a0"), alSym("i32"), []any{alSym("load"), alSym("i32"), alSym("sp"), 0}},
									[]any{
										alSym("a1"),
										alSym("i32"),
										[]any{alSym("load"), alSym("i32"), alSym("sp"), []any{alSym("-"), alSym("n"), 4}},
									},
								},
								[]any{alSym("store"), alSym("i32"), alSym("dp"), 0, alSym("a0")},
								[]any{alSym("store"), alSym("i32"), alSym("dp"), []any{alSym("-"), alSym("n"), 4}, alSym("a1")},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("n"), 2},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("a0"), alSym("i16"), []any{alSym("load"), alSym("i16"), alSym("sp"), 0}},
										[]any{
											alSym("a1"),
											alSym("i16"),
											[]any{alSym("load"), alSym("i16"), alSym("sp"), []any{alSym("-"), alSym("n"), 2}},
										},
									},
									[]any{alSym("store"), alSym("i16"), alSym("dp"), 0, alSym("a0")},
									[]any{alSym("store"), alSym("i16"), alSym("dp"), []any{alSym("-"), alSym("n"), 2}, alSym("a1")},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dp"),
										0,
										[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
									},
									[]any{alSym("ret"), []any{alSym("fix-word"), 8}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("n"), 16},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("b0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}},
								[]any{
									alSym("b1"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 8}},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("b0")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 8}, alSym("b1")},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("n"), 32},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("v0"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 0},
										},
										[]any{
											alSym("v1"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("sp"),
												[]any{alSym("-"), alSym("n"), 16},
											},
										},
									},
									[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dp"), 0, alSym("v0")},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										[]any{alSym("-"), alSym("n"), 16},
										alSym("v1"),
									},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
								},
							},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("v0"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 0},
										},
										[]any{
											alSym("v1"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("sp"),
												[]any{alSym("-"), alSym("n"), 16},
											},
										},
									},
									[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dp"), 0, alSym("v0")},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										[]any{alSym("-"), alSym("n"), 16},
										alSym("v1"),
									},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("q0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}},
										[]any{alSym("q1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
										[]any{
											alSym("q2"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 16}},
										},
										[]any{
											alSym("q3"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 8}},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("q0")},
									[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("q1")},
									[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 16}, alSym("q2")},
									[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 8}, alSym("q3")},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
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
									[]any{
										alSym("v0"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 0},
									},
									[]any{
										alSym("v1"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
									},
									[]any{
										alSym("v2"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("sp"),
											[]any{alSym("-"), alSym("n"), 32},
										},
									},
									[]any{
										alSym("v3"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("sp"),
											[]any{alSym("-"), alSym("n"), 16},
										},
									},
								},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dp"), 0, alSym("v0")},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dp"), 16, alSym("v1")},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("n"), 32},
									alSym("v2"),
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("n"), 16},
									alSym("v3"),
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
							},
						},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("v0"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 0},
									},
									[]any{
										alSym("v1"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
									},
									[]any{
										alSym("v2"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("sp"),
											[]any{alSym("-"), alSym("n"), 32},
										},
									},
									[]any{
										alSym("v3"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("sp"),
											[]any{alSym("-"), alSym("n"), 16},
										},
									},
								},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dp"), 0, alSym("v0")},
								[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dp"), 16, alSym("v1")},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("n"), 32},
									alSym("v2"),
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("n"), 16},
									alSym("v3"),
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("q0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}},
									[]any{alSym("q1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
									[]any{alSym("q2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
									[]any{alSym("q3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
									[]any{
										alSym("q4"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 32}},
									},
									[]any{
										alSym("q5"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 24}},
									},
									[]any{
										alSym("q6"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 16}},
									},
									[]any{
										alSym("q7"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 8}},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("q0")},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("q1")},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("q2")},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("q3")},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 32}, alSym("q4")},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 24}, alSym("q5")},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 16}, alSym("q6")},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 8}, alSym("q7")},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
							},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_ffi_find_json_special",
				[]any{
					[]any{alSym("pv"), alSym("val")},
					[]any{alSym("sv"), alSym("val")},
					[]any{alSym("ev"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
						[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("ev")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("or"), alSym("wp"), alSym("ws")}, alSym("we")},
									7,
								},
								0,
							},
							[]any{alSym("<="), alSym("wp"), 0},
							[]any{alSym("<"), alSym("ws"), 0},
							[]any{alSym("<"), alSym("we"), alSym("ws")},
							[]any{alSym("u>"), alSym("we"), 2147483648},
						},
						[]any{alSym("tailcall"), "rt_ffi_scan_slow", alSym("pv"), alSym("sv"), alSym("ev"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("p"), alSym("i64"), []any{alSym("shr"), alSym("wp"), 3}},
							[]any{alSym("lo"), alSym("i64"), []any{alSym("shr"), alSym("ws"), 3}},
							[]any{alSym("hi"), alSym("i64"), []any{alSym("shr"), alSym("we"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("lo"), alSym("hi")},
							[]any{alSym("ret"), alSym("ev")},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("lo"), 16}, alSym("hi")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("w"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													[]any{alSym("i64->ptr"), alSym("p")},
													alSym("lo"),
												},
											},
											[]any{
												alSym("v32"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 32},
											},
											[]any{
												alSym("qv"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
											},
											[]any{
												alSym("sv2"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 92},
											},
											[]any{
												alSym("hit"),
												alSym("i64"),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("vor"),
														[]any{alSym("vgt"), alSym("v32"), alSym("w")},
														[]any{
															alSym("vor"),
															[]any{alSym("veq"), alSym("w"), alSym("qv")},
															[]any{alSym("veq"), alSym("w"), alSym("sv2")},
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hit"), 0},
											[]any{
												alSym("ret"),
												[]any{
													alSym("fix-word"),
													[]any{alSym("shl"), []any{alSym("+"), alSym("lo"), []any{alSym("ctz"), alSym("hit")}}, 3},
												},
											},
										},
										[]any{alSym("set!"), alSym("lo"), []any{alSym("+"), alSym("lo"), 16}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("lo"), alSym("hi")},
											[]any{alSym("ret"), alSym("ev")},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_json_special", alSym("p"), alSym("lo"), alSym("hi")},
							},
							[]any{
								alSym("portable"),
								[]any{alSym("tailcall"), "rt_w1d_json_special", alSym("p"), alSym("lo"), alSym("hi")},
							},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_ffi_skip_json_ws",
				[]any{
					[]any{alSym("pv"), alSym("val")},
					[]any{alSym("sv"), alSym("val")},
					[]any{alSym("ev"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sv")}},
						[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("ev")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("or"), alSym("wp"), alSym("ws")}, alSym("we")},
									7,
								},
								0,
							},
							[]any{alSym("<="), alSym("wp"), 0},
							[]any{alSym("<"), alSym("ws"), 0},
							[]any{alSym("<"), alSym("we"), alSym("ws")},
							[]any{alSym("u>"), alSym("we"), 2147483648},
						},
						[]any{alSym("tailcall"), "rt_ffi_scan_slow", alSym("pv"), alSym("sv"), alSym("ev"), 1},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("p"), alSym("i64"), []any{alSym("shr"), alSym("wp"), 3}},
							[]any{alSym("lo"), alSym("i64"), []any{alSym("shr"), alSym("ws"), 3}},
							[]any{alSym("hi"), alSym("i64"), []any{alSym("shr"), alSym("we"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("lo"), alSym("hi")},
							[]any{alSym("ret"), alSym("sv")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym(">"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, alSym("lo")},
								},
								32,
							},
							[]any{alSym("ret"), alSym("sv")},
						},
						[]any{alSym("tailcall"), "rt_w1d_skip_ws_rest", alSym("p"), alSym("lo"), alSym("hi")},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_ffi_span_eq",
				[]any{
					[]any{alSym("pv"), alSym("val")},
					[]any{alSym("offv"), alSym("val")},
					[]any{alSym("litv"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
						[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("offv")}},
						[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("litv")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wl"), 7}, 2},
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wp"), alSym("wo")}, 7}, 0},
							[]any{alSym("<="), alSym("wp"), 0},
							[]any{alSym("<"), alSym("wo"), 0},
						},
						[]any{alSym("tailcall"), "rt_ffi_span_eq_slow", alSym("pv"), alSym("offv"), alSym("litv")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("lobj"), alSym("i64"), []any{alSym("-"), alSym("wl"), 2}},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lobj")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("n"), 268435456},
							[]any{alSym("tailcall"), "rt_ffi_span_eq_slow", alSym("pv"), alSym("offv"), alSym("litv")},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_eq_bytes_val",
							[]any{alSym("+"), []any{alSym("shr"), alSym("wp"), 3}, []any{alSym("shr"), alSym("wo"), 3}},
							alSym("n"),
							[]any{alSym("+"), alSym("lobj"), 16},
							alSym("n"),
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_ffi_copy_at",
				[]any{
					[]any{alSym("dpv"), alSym("val")},
					[]any{alSym("dov"), alSym("val")},
					[]any{alSym("spv"), alSym("val")},
					[]any{alSym("sov"), alSym("val")},
					[]any{alSym("nv"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wdp"), alSym("i64"), []any{alSym("val->i64"), alSym("dpv")}},
						[]any{alSym("wdo"), alSym("i64"), []any{alSym("val->i64"), alSym("dov")}},
						[]any{alSym("wsp"), alSym("i64"), []any{alSym("val->i64"), alSym("spv")}},
						[]any{alSym("wso"), alSym("i64"), []any{alSym("val->i64"), alSym("sov")}},
						[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nv")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{
										alSym("or"),
										[]any{
											alSym("or"),
											[]any{alSym("or"), alSym("wdp"), alSym("wdo")},
											[]any{alSym("or"), alSym("wsp"), alSym("wso")},
										},
										alSym("wn"),
									},
									7,
								},
								0,
							},
							[]any{
								alSym("<"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), []any{alSym("-"), alSym("wdp"), 8}, alSym("wdp")},
									[]any{alSym("or"), []any{alSym("-"), alSym("wsp"), 8}, alSym("wsp")},
								},
								0,
							},
							[]any{alSym("u>"), alSym("wn"), 2147483648},
						},
						[]any{
							alSym("tailcall"),
							"rt_ffi_copy_at_slow",
							alSym("dpv"),
							alSym("dov"),
							alSym("spv"),
							alSym("sov"),
							alSym("nv"),
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("shr"), alSym("wdp"), 3}, []any{alSym("sar"), alSym("wdo"), 3}},
							},
							[]any{
								alSym("s"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("shr"), alSym("wsp"), 3}, []any{alSym("sar"), alSym("wso"), 3}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("d"), 0}, []any{alSym("<="), alSym("s"), 0}},
							[]any{
								alSym("tailcall"),
								"rt_ffi_copy_at_slow",
								alSym("dpv"),
								alSym("dov"),
								alSym("spv"),
								alSym("sov"),
								alSym("nv"),
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("shr"), alSym("wn"), 3}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("n"), 0},
								[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("n"), 16},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
										[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<="), alSym("n"), 8},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("n"), 4},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("a0"), alSym("i32"), []any{alSym("load"), alSym("i32"), alSym("sp"), 0}},
													[]any{
														alSym("a1"),
														alSym("i32"),
														[]any{alSym("load"), alSym("i32"), alSym("sp"), []any{alSym("-"), alSym("n"), 4}},
													},
												},
												[]any{alSym("store"), alSym("i32"), alSym("dp"), 0, alSym("a0")},
												[]any{alSym("store"), alSym("i32"), alSym("dp"), []any{alSym("-"), alSym("n"), 4}, alSym("a1")},
												[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>="), alSym("n"), 2},
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("a0"), alSym("i16"), []any{alSym("load"), alSym("i16"), alSym("sp"), 0}},
														[]any{
															alSym("a1"),
															alSym("i16"),
															[]any{alSym("load"), alSym("i16"), alSym("sp"), []any{alSym("-"), alSym("n"), 2}},
														},
													},
													[]any{alSym("store"), alSym("i16"), alSym("dp"), 0, alSym("a0")},
													[]any{alSym("store"), alSym("i16"), alSym("dp"), []any{alSym("-"), alSym("n"), 2}, alSym("a1")},
													[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i8"),
														alSym("dp"),
														0,
														[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
													},
													[]any{alSym("ret"), []any{alSym("fix-word"), 8}},
												},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("b0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}},
											[]any{
												alSym("b1"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 8}},
											},
										},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("b0")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 8}, alSym("b1")},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_ffi_memcpy_raw", alSym("d"), alSym("s"), alSym("n")},
						},
					},
				},
			},
		},
		func() any {
			__th_1 := xaAirRtPalFfiBeF32Routines()
			__th_2 := xaAppendFast(xaAirRtPalFfiWriteI64DecRoutines(), __th_1)
			__th_3 := xaAppendFast(xaAirRtPalFfiLeb128WriteArrayRoutines(), __th_2)
			__th_4 := xaAppendFast(xaAirRtPalFfiLeb128ReadArrayRoutines(), __th_3)
			__th_5 := xaAppendFast(xaAirRtPalFfiLeb128WriteRoutines(), __th_4)
			__th_6 := xaAppendFast(xaAirRtPalFfiLeb128ReadRoutines(), __th_5)
			__th_7 := xaAppendFast(xaAirRtPalFfiMemeqRoutines(), __th_6)
			__th_8 := xaAppendFast(xaAirRtPalFfiParseI64Routines(), __th_7)
			__th_9 := xaAppendFast(xaAirRtPalFfiParseF64Routines(), __th_8)
			__th_10 := xaAppendFast(xaAirRtPalFfiJsonLong(), __th_9)
			__th_11 := xaAppendFast(xaAirRtPalFfiJsonEntry(), __th_10)
			return xaAppendFast(xaAirRtPalFfiScanSlowRoutines(), __th_11)
		}(),
	)
}

