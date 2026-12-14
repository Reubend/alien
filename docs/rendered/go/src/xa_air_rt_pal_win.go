// [Alien pure view (go) | 16 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Return static (data ...) forms for the Win32 PAL (all Win32 PAL state lives inside rt_pal_futex_table).
func xaAirRtPalWinData() any {
	return nil
}

// Normalize Win32 errors and provide virtual memory wrappers.
// local
func xaAirRtPalWinCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_init_fsgsbase",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{
						alSym("n_avx"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{
									alSym("call-ext-raw"),
									"GetEnvironmentVariableA",
									0,
									[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pal_no_avx2"}}, 14},
									[]any{alSym("ptr->i64"), alSym("buf")},
									4,
								},
							},
						},
					},
					[]any{
						alSym("no_avx"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("n_avx"), 1},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), 0}},
									49,
								},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("n_fma"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{
									alSym("call-ext-raw"),
									"GetEnvironmentVariableA",
									0,
									[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pal_no_fma3"}}, 14},
									[]any{alSym("ptr->i64"), alSym("buf")},
									4,
								},
							},
						},
					},
					[]any{
						alSym("no_fma"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("n_fma"), 1},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), 0}},
									49,
								},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("n_sse"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{
									alSym("call-ext-raw"),
									"GetEnvironmentVariableA",
									0,
									[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pal_no_sse42"}}, 14},
									[]any{alSym("ptr->i64"), alSym("buf")},
									4,
								},
							},
						},
					},
					[]any{
						alSym("no_sse"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("n_sse"), 1},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), 0}},
									49,
								},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("no_sse"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sse42"}},
						0,
						2,
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("no_avx"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sse42"}},
							0,
							8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("no_avx"), 0},
						[]any{alSym("=="), alSym("no_fma"), 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_x64_detect_avx2_fma"},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n_512"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{
												alSym("call-ext-raw"),
												"GetEnvironmentVariableA",
												0,
												[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pal_no_avx512"}}, 14},
												[]any{alSym("ptr->i64"), alSym("buf")},
												4,
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("not"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("n_512"), 1},
										[]any{
											alSym("=="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), 0}},
											49,
										},
									},
								},
								[]any{alSym("call-void"), "rt_x64_detect_avx512vl_dq"},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n_s41"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"GetEnvironmentVariableA",
										0,
										[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pal_no_sse41"}}, 14},
										[]any{alSym("ptr->i64"), alSym("buf")},
										4,
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("n_s41"), 1},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), 0}},
									49,
								},
							},
						},
						[]any{alSym("call-void"), "rt_x64_detect_sse41"},
					},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_map_os_errno",
			[]any{[]any{alSym("e"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("e"), 2}, []any{alSym("=="), alSym("e"), 3}},
				[]any{alSym("ret"), 2},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 4}, []any{alSym("ret"), 24}},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("e"), 5}, []any{alSym("=="), alSym("e"), 32}},
				[]any{alSym("ret"), 13},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 6}, []any{alSym("ret"), 9}},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("e"), 8}, []any{alSym("=="), alSym("e"), 14}},
				[]any{alSym("ret"), 12},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 87}, []any{alSym("ret"), 22}},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("e"), 80}, []any{alSym("=="), alSym("e"), 183}},
				[]any{alSym("ret"), 17},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("e"), 109}, []any{alSym("=="), alSym("e"), 232}},
				[]any{alSym("ret"), 32},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 112}, []any{alSym("ret"), 28}},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("e"), 122}, []any{alSym("=="), alSym("e"), 206}},
				[]any{alSym("ret"), 34},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 145}, []any{alSym("ret"), 39}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 267}, []any{alSym("ret"), 20}},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("e"), 258},
					[]any{alSym("=="), alSym("e"), 1460},
					[]any{alSym("=="), alSym("e"), 10060},
				},
				[]any{alSym("ret"), 110},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10004}, []any{alSym("ret"), 4}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10009}, []any{alSym("ret"), 9}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10013}, []any{alSym("ret"), 13}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10014}, []any{alSym("ret"), 14}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10022}, []any{alSym("ret"), 22}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10024}, []any{alSym("ret"), 24}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10035}, []any{alSym("ret"), 11}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10036}, []any{alSym("ret"), 115}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10037}, []any{alSym("ret"), 114}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10038}, []any{alSym("ret"), 88}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10040}, []any{alSym("ret"), 90}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10042}, []any{alSym("ret"), 92}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10047}, []any{alSym("ret"), 97}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10048}, []any{alSym("ret"), 98}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10049}, []any{alSym("ret"), 99}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10051}, []any{alSym("ret"), 101}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10053}, []any{alSym("ret"), 103}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10054}, []any{alSym("ret"), 104}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10055}, []any{alSym("ret"), 105}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10056}, []any{alSym("ret"), 106}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10057}, []any{alSym("ret"), 107}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10058}, []any{alSym("ret"), 32}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10061}, []any{alSym("ret"), 111}},
			[]any{alSym("if"), []any{alSym("=="), alSym("e"), 10065}, []any{alSym("ret"), 113}},
			[]any{alSym("ret"), 5},
		},
		[]any{
			alSym("routine"),
			"rt_pal_neg_errno",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "GetLastError", 0}},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("e")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_neg_errno_raw",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "GetLastError", 0}},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("e")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_mmap_anon",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{alSym("call-ext-raw"), "VirtualAlloc", 0, 0, alSym("sz"), 12288, 4},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{alSym("ret"), -12},
					[]any{alSym("ret"), alSym("p")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_mmap_anon_raw",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{alSym("call-ext-raw"), "VirtualAlloc", 0, 0, alSym("sz"), 12288, 4},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{alSym("ret"), -12},
					[]any{alSym("ret"), alSym("p")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_munmap",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ok"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "VirtualFree", 0, alSym("addr"), 0, 32768},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ok"), 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_munmap_raw",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ok"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "VirtualFree", 0, alSym("addr"), 0, 32768},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ok"), 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno_raw"}},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_win_prot",
			[]any{[]any{alSym("prot"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("p"), alSym("i64"), []any{alSym("and"), alSym("prot"), 7}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("p"), 0}, []any{alSym("ret"), 1}},
				[]any{alSym("if"), []any{alSym("=="), alSym("p"), 1}, []any{alSym("ret"), 2}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("p"), 2}, []any{alSym("=="), alSym("p"), 3}},
					[]any{alSym("ret"), 4},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("p"), 4}, []any{alSym("ret"), 16}},
				[]any{alSym("if"), []any{alSym("=="), alSym("p"), 5}, []any{alSym("ret"), 32}},
				[]any{alSym("ret"), 64},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_mprotect",
			[]any{
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
				[]any{alSym("prot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("i64"), []any{alSym("call"), "rt_pal_win_prot", alSym("prot")}},
					[]any{alSym("oldp"), alSym("ptr"), []any{alSym("alloca"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ok"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"VirtualProtect",
										0,
										alSym("addr"),
										alSym("sz"),
										alSym("wp"),
										[]any{alSym("ptr->i64"), alSym("oldp")},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_mmap_file_ro",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_jit_wx",
			[]any{[]any{alSym("write_p"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
	}
}

// Store native handles and sockets behind PAL descriptors.
// local
func xaAirRtPalWinFdTable() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_win_fdt",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("sym-addr"), "rt_pal_futex_table"}, 1568},
						},
					},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("cur"), 0}, []any{alSym("ret"), alSym("cur")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nt"),
							alSym("i64"),
							[]any{alSym("call-ext-raw"), "VirtualAlloc", 0, 0, 65536, 12288, 4},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("nt"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
						[]any{alSym("cas"), alSym("i64"), alSym("sp"), 0, 0, alSym("nt")},
						[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), alSym("nt")}},
						[]any{alSym("call-ext-raw-void"), "VirtualFree", 0, alSym("nt"), 0, 32768},
						[]any{alSym("ret"), alSym("old")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_win_fd_alloc",
			[]any{[]any{alSym("h"), alSym("i64")}, []any{alSym("kind"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ft"), alSym("i64"), []any{alSym("call"), "rt_win_fdt"}},
					[]any{alSym("i"), alSym("i64"), 3},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("ft"), 0}, []any{alSym("ret"), -12}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 4096},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("kp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("ft"), []any{alSym("+"), []any{alSym("shl"), alSym("i"), 4}, 8}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("kp"), 0}, 0},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{alSym("cas"), alSym("i64"), alSym("kp"), 0, 0, -1},
								[]any{
									alSym("if"),
									alSym("ok"),
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ft"), []any{alSym("shl"), alSym("i"), 4}}},
											0,
											alSym("h"),
										},
										[]any{alSym("store-rel"), alSym("i64"), alSym("kp"), 0, alSym("kind")},
										[]any{alSym("ret"), alSym("i")},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), -24},
			},
		},
		[]any{
			alSym("routine"),
			"rt_win_fd_kind",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym(">="), alSym("fd"), 0}, []any{alSym("<"), alSym("fd"), 3}},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 3}, []any{alSym(">="), alSym("fd"), 4096}},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ft"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("sym-addr"), "rt_pal_futex_table"}, 1568},
							},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("ft"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("k"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("ft"), []any{alSym("+"), []any{alSym("shl"), alSym("fd"), 4}, 8}},
								},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("k"), 0},
						[]any{alSym("ret"), 0},
						[]any{alSym("ret"), alSym("k")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_win_fd_to_handle",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("fd"), 0},
				[]any{alSym("ret"), []any{alSym("call-ext-raw"), "GetStdHandle", 0, -10}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("fd"), 1},
				[]any{alSym("ret"), []any{alSym("call-ext-raw"), "GetStdHandle", 0, -11}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("fd"), 2},
				[]any{alSym("ret"), []any{alSym("call-ext-raw"), "GetStdHandle", 0, -12}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_win_fd_kind", alSym("fd")}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ft"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("sym-addr"), "rt_pal_futex_table"}, 1568},
							},
							0,
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ft"), []any{alSym("shl"), alSym("fd"), 4}}},
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_win_fd_release",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 3}, []any{alSym(">="), alSym("fd"), 4096}},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ft"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("sym-addr"), "rt_pal_futex_table"}, 1568},
							},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("ft"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ft"), []any{alSym("shl"), alSym("fd"), 4}}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), alSym("ft"), []any{alSym("+"), []any{alSym("shl"), alSym("fd"), 4}, 8}},
					},
					0,
					0,
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Open, close, read, write, and stat Win32 files and console handles.
// local
func xaAirRtPalWinFdIo() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_open",
			[]any{
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("pal_flags"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("amode"), alSym("i64"), []any{alSym("and"), alSym("pal_flags"), 3}},
					[]any{alSym("access"), alSym("i64"), 2147483648},
					[]any{alSym("disp"), alSym("i64"), 3},
					[]any{alSym("kind"), alSym("i64"), 1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("amode"), 1},
					[]any{alSym("set!"), alSym("access"), 1073741824},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("amode"), 2},
					[]any{alSym("set!"), alSym("access"), 3221225472},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("creat"), alSym("i64"), []any{alSym("and"), alSym("pal_flags"), 4}},
						[]any{alSym("trunc_f"), alSym("i64"), []any{alSym("and"), alSym("pal_flags"), 8}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pal_flags"), 16}, 0},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("trunc_f"), 0},
							[]any{
								alSym("set!"),
								alSym("access"),
								[]any{
									alSym("or"),
									[]any{alSym("if"), []any{alSym("=="), alSym("amode"), 2}, 2147483648, 0},
									1048580,
								},
							},
							[]any{alSym("set!"), alSym("kind"), 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("creat"), 0},
							[]any{alSym("!="), alSym("trunc_f"), 0},
						},
						[]any{alSym("set!"), alSym("disp"), 2},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("creat"), 0},
							[]any{alSym("set!"), alSym("disp"), 4},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("trunc_f"), 0},
								[]any{alSym("set!"), alSym("disp"), 5},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("h"),
							alSym("i64"),
							[]any{
								alSym("call-ext-raw"),
								"CreateFileA",
								0,
								alSym("path"),
								alSym("access"),
								7,
								0,
								alSym("disp"),
								128,
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("h"), -1},
						[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fd"),
								alSym("i64"),
								[]any{alSym("call"), "rt_win_fd_alloc", alSym("h"), alSym("kind")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("fd"), 0},
							[]any{alSym("call-ext-raw-void"), "CloseHandle", 0, alSym("h")},
						},
						[]any{alSym("ret"), alSym("fd")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_close",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym(">="), alSym("fd"), 0}, []any{alSym("<"), alSym("fd"), 3}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_win_fd_to_handle", alSym("fd")}}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "CloseHandle", 0, alSym("h")}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ok"), 0},
							[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
						},
						[]any{alSym("ret"), 0},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 3}, []any{alSym(">="), alSym("fd"), 4096}},
				[]any{alSym("ret"), -9},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ft"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("sym-addr"), "rt_pal_futex_table"}, 1568},
							},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("ft"), 0}, []any{alSym("ret"), -9}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("kp"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("ft"), []any{alSym("+"), []any{alSym("shl"), alSym("fd"), 4}, 8}},
							},
						},
						[]any{alSym("k"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("kp"), 0}},
					},
					[]any{alSym("if"), []any{alSym("<="), alSym("k"), 0}, []any{alSym("ret"), -9}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok_cas"), alSym("b1")}},
						[]any{alSym("cas"), alSym("i64"), alSym("kp"), 0, alSym("k"), -1},
						[]any{alSym("if"), []any{alSym("not"), alSym("ok_cas")}, []any{alSym("ret"), -9}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ft"), []any{alSym("shl"), alSym("fd"), 4}}},
									0,
								},
							},
							[]any{alSym("res"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("k"), 2},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "closesocket", 0, alSym("h")}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rc"), 0},
									[]any{alSym("set!"), alSym("res"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ok"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "CloseHandle", 0, alSym("h")}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ok"), 0},
									[]any{alSym("set!"), alSym("res"), []any{alSym("call"), "rt_pal_neg_errno"}},
								},
							},
						},
						[]any{alSym("call-void"), "rt_win_fd_release", alSym("fd")},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_read",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -22}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("call"), "rt_win_fd_kind", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("k"), 0}, []any{alSym("ret"), -9}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("k"), 2},
					[]any{
						alSym("ret"),
						[]any{alSym("call"), "rt_pal_recvfrom", alSym("fd"), alSym("buf"), alSym("n"), 0, 0, 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_win_fd_to_handle", alSym("fd")}},
						[]any{alSym("nr"), alSym("ptr"), []any{alSym("alloca"), 8}},
						[]any{alSym("cnt"), alSym("i64"), alSym("n")},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("cnt"), 2147483647},
						[]any{alSym("set!"), alSym("cnt"), 2147483647},
					},
					[]any{alSym("store"), alSym("i64"), alSym("nr"), 0, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("call-ext-raw"),
											"ReadFile",
											0,
											alSym("h"),
											alSym("buf"),
											alSym("cnt"),
											[]any{alSym("ptr->i64"), alSym("nr")},
											0,
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ok"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("e"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "GetLastError", 0}},
										},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("e"), 109}, []any{alSym("ret"), 0}},
								[]any{
									alSym("ret"),
									[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("e")}},
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("nr"), 0}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_write",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -22}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("call"), "rt_win_fd_kind", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("k"), 0}, []any{alSym("ret"), -9}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("k"), 2},
					[]any{
						alSym("ret"),
						[]any{alSym("call"), "rt_pal_sendto", alSym("fd"), alSym("buf"), alSym("n"), 0, 0, 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_win_fd_to_handle", alSym("fd")}},
						[]any{alSym("nw"), alSym("ptr"), []any{alSym("alloca"), 8}},
						[]any{alSym("cnt"), alSym("i64"), alSym("n")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("k"), 3},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sk"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "SetFilePointerEx", 0, alSym("h"), 0, 0, 2},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sk"), 0},
								[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("cnt"), 2147483647},
						[]any{alSym("set!"), alSym("cnt"), 2147483647},
					},
					[]any{alSym("store"), alSym("i64"), alSym("nw"), 0, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("call-ext-raw"),
											"WriteFile",
											0,
											alSym("h"),
											alSym("buf"),
											alSym("cnt"),
											[]any{alSym("ptr->i64"), alSym("nw")},
											0,
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ok"), 0},
							[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("nw"), 0}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_stat",
			[]any{
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("nofollow"), alSym("i64")},
				[]any{alSym("out_i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fad"), alSym("ptr"), []any{alSym("alloca"), 40}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ok"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"GetFileAttributesExA",
										0,
										alSym("path"),
										0,
										[]any{alSym("ptr->i64"), alSym("fad")},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("attrs"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("fad"), 0}},
							},
							[]any{
								alSym("sz_hi"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("fad"), 28}},
							},
							[]any{
								alSym("sz_lo"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("fad"), 32}},
							},
							[]any{
								alSym("sz"),
								alSym("i64"),
								[]any{alSym("or"), []any{alSym("shl"), alSym("sz_hi"), 32}, alSym("sz_lo")},
							},
							[]any{
								alSym("ft_lo"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("fad"), 20}},
							},
							[]any{
								alSym("ft_hi"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("fad"), 24}},
							},
							[]any{
								alSym("ft"),
								alSym("i64"),
								[]any{alSym("or"), []any{alSym("shl"), alSym("ft_hi"), 32}, alSym("ft_lo")},
							},
							[]any{alSym("unix_100ns"), alSym("i64"), []any{alSym("-"), alSym("ft"), 116444736000000000}},
							[]any{alSym("mtime_ns"), alSym("i64"), []any{alSym("*"), alSym("unix_100ns"), 100}},
							[]any{
								alSym("mode"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("attrs"), 16}, 0}, 16877, 33188},
							},
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out_i")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 0, alSym("sz")},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 8, alSym("mode")},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 16, alSym("mtime_ns")},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_fstat",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("out_i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_win_fd_kind", alSym("fd")}, 0},
				[]any{alSym("ret"), -9},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_win_fd_to_handle", alSym("fd")}},
					[]any{alSym("szp"), alSym("ptr"), []any{alSym("alloca"), 8}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("szp"), 0, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ok"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"GetFileSizeEx",
										0,
										alSym("h"),
										[]any{alSym("ptr->i64"), alSym("szp")},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out_i")}}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("op"),
							0,
							[]any{alSym("load"), alSym("i64"), alSym("szp"), 0},
						},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 8, 33188},
						[]any{alSym("store"), alSym("i64"), alSym("op"), 16, 0},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
	}
}

// Wrap Windows path operations and descriptor flags; stub unsupported calls.
// local
func xaAirRtPalWinPathsAndFlags() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_mkdir",
			[]any{[]any{alSym("path"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ok"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "CreateDirectoryA", 0, alSym("path"), 0},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ok"), 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_unlink",
			[]any{[]any{alSym("path"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ok"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "DeleteFileA", 0, alSym("path")},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ok"), 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_rename",
			[]any{[]any{alSym("src"), alSym("i64")}, []any{alSym("dst"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ok"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "MoveFileExA", 0, alSym("src"), alSym("dst"), 1},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ok"), 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_getcwd",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("buflen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "GetCurrentDirectoryA", 0, alSym("buflen"), alSym("buf")},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
				},
				[]any{alSym("if"), []any{alSym(">="), alSym("n"), alSym("buflen")}, []any{alSym("ret"), -34}},
				[]any{alSym("ret"), []any{alSym("+"), alSym("n"), 1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_self_exe",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("buflen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("call-ext-raw"), "GetModuleFileNameA", 0, 0, alSym("buf"), alSym("buflen")},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
				},
				[]any{alSym("if"), []any{alSym(">="), alSym("n"), alSym("buflen")}, []any{alSym("ret"), -34}},
				[]any{alSym("ret"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_readlink",
			[]any{
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("buflen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_chmod",
			[]any{[]any{alSym("path"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_fcntl_cloexec",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_pal_pipe",
			[]any{[]any{alSym("fds_ptr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_posix_spawn",
			[]any{
				[]any{alSym("pid_out"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("file_actions"), alSym("i64")},
				[]any{alSym("attrp"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
				[]any{alSym("envp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_fcntl_nonblock",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("on"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_win_fd_kind", alSym("fd")}, 2},
				[]any{alSym("ret"), -38},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("argp"), alSym("ptr"), []any{alSym("alloca"), 8}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("argp"),
					0,
					[]any{alSym("if"), []any{alSym("!="), alSym("on"), 0}, 1, 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"ioctlsocket",
										0,
										[]any{alSym("call"), "rt_win_fd_to_handle", alSym("fd")},
										2147772030,
										[]any{alSym("ptr->i64"), alSym("argp")},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
	}
}

// Provide clocks, RNG, process operations, and thread stack bounds.
// local
func xaAirRtPalWinProcessAndThreads() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_clock_ns",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("fp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("sym-addr"), "rt_pal_futex_table"}, 1032},
						},
					},
					[]any{alSym("freq"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("freq"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("fbuf"), alSym("ptr"), []any{alSym("alloca"), 8}}},
						[]any{
							alSym("call-ext-raw-void"),
							"QueryPerformanceFrequency",
							0,
							[]any{alSym("ptr->i64"), alSym("fbuf")},
						},
						[]any{alSym("set!"), alSym("freq"), []any{alSym("load"), alSym("i64"), alSym("fbuf"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("freq"), 0},
							[]any{alSym("set!"), alSym("freq"), 10000000},
						},
						[]any{alSym("store"), alSym("i64"), alSym("fp"), 0, alSym("freq")},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cbuf"), alSym("ptr"), []any{alSym("alloca"), 8}}},
					[]any{
						alSym("call-ext-raw-void"),
						"QueryPerformanceCounter",
						0,
						[]any{alSym("ptr->i64"), alSym("cbuf")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cbuf"), 0}},
							[]any{alSym("sec"), alSym("i64"), []any{alSym("sdiv"), alSym("cnt"), alSym("freq")}},
							[]any{alSym("rem"), alSym("i64"), []any{alSym("srem"), alSym("cnt"), alSym("freq")}},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("sec"), 1000000000},
								[]any{alSym("sdiv"), []any{alSym("*"), alSym("rem"), 1000000000}, alSym("freq")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_nanosleep",
			[]any{[]any{alSym("ns"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("ns"), 0},
				[]any{alSym("progn"), []any{alSym("call-ext-raw-void"), "Sleep", 0, 0}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ms"), alSym("i64"), []any{alSym("sdiv"), alSym("ns"), 1000000}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("ms"), 0}, []any{alSym("set!"), alSym("ms"), 1}},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("ms"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("chunk"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("ms"), 2147483647}, 2147483647, alSym("ms")},
							},
						},
						[]any{alSym("call-ext-raw-void"), "Sleep", 0, alSym("chunk")},
						[]any{alSym("set!"), alSym("ms"), []any{alSym("-"), alSym("ms"), alSym("chunk")}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_getrandom",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -22}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("off"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("off")}},
							[]any{
								alSym("chunk"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("rem"), 2147483647}, 2147483647, alSym("rem")},
							},
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("call-ext-raw"),
											"BCryptGenRandom",
											0,
											0,
											[]any{alSym("+"), alSym("buf"), alSym("off")},
											alSym("chunk"),
											2,
										},
									},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("st"), 0}, []any{alSym("ret"), -5}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("chunk")}},
					},
				},
				[]any{alSym("ret"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_exit",
			[]any{[]any{alSym("code"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-ext-raw-void"), "ExitProcess", 0, alSym("code")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_pal_tid",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "GetCurrentThreadId", 0}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sched_yield",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-ext-raw-void"), "SwitchToThread", 0},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_pal_stack_limit",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lo"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{alSym("hi"), alSym("ptr"), []any{alSym("alloca"), 8}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("lo"), 0, 0},
				[]any{
					alSym("call-ext-raw-void"),
					"GetCurrentThreadStackLimits",
					0,
					[]any{alSym("ptr->i64"), alSym("lo")},
					[]any{alSym("ptr->i64"), alSym("hi")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lo"), 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("v"), 0},
						[]any{alSym("ret"), 0},
						[]any{alSym("ret"), []any{alSym("+"), alSym("v"), 65536}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_stack_limit_raw",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lo"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{alSym("hi"), alSym("ptr"), []any{alSym("alloca"), 8}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("lo"), 0, 0},
				[]any{
					alSym("call-ext-raw-void"),
					"GetCurrentThreadStackLimits",
					0,
					[]any{alSym("ptr->i64"), alSym("lo")},
					[]any{alSym("ptr->i64"), alSym("hi")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lo"), 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("v"), 0},
						[]any{alSym("ret"), 0},
						[]any{alSym("ret"), []any{alSym("+"), alSym("v"), 65536}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_spawn_thread",
			[]any{
				[]any{alSym("entry"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
				[]any{alSym("sbase"), alSym("i64")},
				[]any{alSym("ssz"), alSym("i64")},
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("counted"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_thread_handle",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "GetCurrentThreadId", 0}},
				},
			},
		},
	}
}

// Provide Win32 futex waits and wakes using SRW locks and condition variables.
// local
func xaAirRtPalWinFutex() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_futex_table_init",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_pal_futex_table_destroy",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_pal_futex_wait",
			[]any{
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("expected"), alSym("i64")},
				[]any{alSym("timeout_ns"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("timeout_ns"), -1}, []any{alSym("ret"), -22}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("sym-addr"), "rt_pal_futex_table"}},
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("xor"),
								[]any{alSym("shr"), alSym("addr"), 3},
								[]any{alSym("shr"), alSym("addr"), 11},
							},
							63,
						},
					},
					[]any{
						alSym("srw"),
						alSym("i64"),
						[]any{alSym("+"), alSym("tbl"), []any{alSym("*"), alSym("b"), 8}},
					},
					[]any{
						alSym("cv"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("tbl"), 512}, []any{alSym("*"), alSym("b"), 8}},
					},
					[]any{
						alSym("wc"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), alSym("tbl"), 2048}, []any{alSym("*"), alSym("b"), 8}},
						},
					},
				},
				[]any{alSym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0, alSym("srw")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cur"), []any{alSym("and"), alSym("expected"), 4294967295}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, alSym("srw")},
							[]any{alSym("ret"), -11},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("timeout_ns"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, alSym("srw")},
						[]any{alSym("ret"), -110},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tms"), alSym("i64"), 4294967295}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("timeout_ns"), 0},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("timeout_ns"), 4294967294000000},
							[]any{alSym("set!"), alSym("tms"), 4294967294},
							[]any{
								alSym("set!"),
								alSym("tms"),
								[]any{alSym("sdiv"), []any{alSym("+"), alSym("timeout_ns"), 999999}, 1000000},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("wc"),
						0,
						[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("wc"), 0}, 1},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("call-ext-raw"),
											"SleepConditionVariableSRW",
											0,
											alSym("cv"),
											alSym("srw"),
											alSym("tms"),
											0,
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ok"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("e"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "GetLastError", 0}},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("wc"),
									0,
									[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("wc"), 0}, 1},
								},
								[]any{alSym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, alSym("srw")},
								[]any{alSym("if"), []any{alSym("=="), alSym("e"), 1460}, []any{alSym("ret"), -110}},
								[]any{
									alSym("ret"),
									[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("e")}},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("wc"),
							0,
							[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("wc"), 0}, 1},
						},
						[]any{alSym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, alSym("srw")},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_futex_wake",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("count"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("count"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("sym-addr"), "rt_pal_futex_table"}},
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("xor"),
								[]any{alSym("shr"), alSym("addr"), 3},
								[]any{alSym("shr"), alSym("addr"), 11},
							},
							63,
						},
					},
					[]any{
						alSym("srw"),
						alSym("i64"),
						[]any{alSym("+"), alSym("tbl"), []any{alSym("*"), alSym("b"), 8}},
					},
					[]any{
						alSym("cv"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("tbl"), 512}, []any{alSym("*"), alSym("b"), 8}},
					},
					[]any{
						alSym("wc"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), alSym("tbl"), 2048}, []any{alSym("*"), alSym("b"), 8}},
						},
					},
				},
				[]any{alSym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0, alSym("srw")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("wc"), 0}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("w"), 0},
						[]any{alSym("call-ext-raw-void"), "WakeAllConditionVariable", 0, alSym("cv")},
					},
					[]any{alSym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, alSym("srw")},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("w"), alSym("count")},
						[]any{alSym("ret"), alSym("w")},
						[]any{alSym("ret"), alSym("count")},
					},
				},
			},
		},
	}
}

// Initialize Winsock and translate PAL socket handles, addresses, and flags.
// local
func xaAirRtPalWinSocketHelpers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_win_wsa_ensure",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("sym-addr"), "rt_pal_futex_table"}},
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl"), 1040}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}, 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("wsa"), alSym("ptr"), []any{alSym("alloca"), 408}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "WSAStartup", 0, 514, []any{alSym("ptr->i64"), alSym("wsa")}},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("sp"), 0, 1},
						},
					},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_win_wsa_neg_errno",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "WSAGetLastError", 0}},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("e")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_win_sock_of",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_win_fd_kind", alSym("fd")}, 2},
				[]any{alSym("ret"), -1},
			},
			[]any{alSym("ret"), []any{alSym("call"), "rt_win_fd_to_handle", alSym("fd")}},
		},
		[]any{
			alSym("routine"),
			"rt_win_sa_in",
			[]any{
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("len"), alSym("i64")},
				[]any{alSym("tmp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("addr"), 0},
					[]any{alSym("<"), alSym("len"), 2},
					[]any{alSym(">"), alSym("len"), 128},
				},
				[]any{alSym("ret"), alSym("addr")},
			},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), alSym("tmp")},
				[]any{alSym("i64->ptr"), alSym("addr")},
				alSym("len"),
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("tmp")}, 0},
					},
					10,
				},
				[]any{
					alSym("store"),
					alSym("i16"),
					[]any{alSym("i64->ptr"), alSym("tmp")},
					0,
					[]any{alSym("trunc"), alSym("i16"), 23},
				},
			},
			[]any{alSym("ret"), alSym("tmp")},
		},
		[]any{
			alSym("routine"),
			"rt_win_sa_out",
			[]any{[]any{alSym("addr"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("addr"), 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("addr")}, 0},
						},
						23,
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("addr")},
						0,
						[]any{alSym("trunc"), alSym("i16"), 10},
					},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_win_msg_flags",
			[]any{[]any{alSym("fl"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("and"), alSym("fl"), 3}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 256}, 0},
					[]any{alSym("set!"), alSym("w"), []any{alSym("or"), alSym("w"), 8}},
				},
				[]any{alSym("ret"), alSym("w")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_win_sock_ready",
			[]any{[]any{alSym("s"), alSym("i64")}, []any{alSym("want"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("alloca"), 16}}},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("s")},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("p"),
					8,
					[]any{alSym("trunc"), alSym("i16"), alSym("want")},
				},
				[]any{alSym("store"), alSym("i16"), alSym("p"), 10, []any{alSym("trunc"), alSym("i16"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{alSym("call-ext-raw"), "WSAPoll", 0, []any{alSym("ptr->i64"), alSym("p")}, 1, 0},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("rc"), 0},
						[]any{alSym("ret"), 1},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_win_sock_flags",
			[]any{[]any{alSym("s"), alSym("i64")}, []any{alSym("fl"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2048}, 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("argp"), alSym("ptr"), []any{alSym("alloca"), 8}}},
					[]any{alSym("store"), alSym("i64"), alSym("argp"), 0, 1},
					[]any{
						alSym("call-ext-raw-void"),
						"ioctlsocket",
						0,
						alSym("s"),
						2147772030,
						[]any{alSym("ptr->i64"), alSym("argp")},
					},
				},
			},
			[]any{alSym("ret")},
		},
	}
}

// Provide Winsock connection setup and datagram I/O.
// local
func xaAirRtPalWinSocketIo() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_socket",
			[]any{
				[]any{alSym("domain"), alSym("i64")},
				[]any{alSym("stype"), alSym("i64")},
				[]any{alSym("proto"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_win_wsa_ensure"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("wd"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("domain"), 10}, 23, alSym("domain")},
					},
					[]any{
						alSym("s"),
						alSym("i64"),
						[]any{
							alSym("call-ext-raw"),
							"socket",
							0,
							alSym("wd"),
							[]any{alSym("and"), alSym("stype"), 15},
							alSym("proto"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("s"), -1},
					[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
				},
				[]any{alSym("call-void"), "rt_win_sock_flags", alSym("s"), alSym("stype")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_win_fd_alloc", alSym("s"), 2}}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{alSym("call-ext-raw-void"), "closesocket", 0, alSym("s")},
					},
					[]any{alSym("ret"), alSym("fd")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_bind",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 128}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"bind",
										0,
										alSym("s"),
										[]any{
											alSym("call"),
											"rt_win_sa_in",
											alSym("addr"),
											alSym("addrlen"),
											[]any{alSym("ptr->i64"), alSym("tmp")},
										},
										alSym("addrlen"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_listen",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("backlog"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{alSym("call-ext-raw"), "listen", 0, alSym("s"), alSym("backlog")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_accept",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen_ptr"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ls"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("ls"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("s"),
							alSym("i64"),
							[]any{alSym("call-ext-raw"), "accept", 0, alSym("ls"), alSym("addr"), alSym("addrlen_ptr")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("s"), -1},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
					},
					[]any{alSym("call-void"), "rt_win_sa_out", alSym("addr")},
					[]any{alSym("call-void"), "rt_win_sock_flags", alSym("s"), alSym("flags")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nfd"), alSym("i64"), []any{alSym("call"), "rt_win_fd_alloc", alSym("s"), 2}}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("nfd"), 0},
							[]any{alSym("call-ext-raw-void"), "closesocket", 0, alSym("s")},
						},
						[]any{alSym("ret"), alSym("nfd")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_connect",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 128}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"connect",
										0,
										alSym("s"),
										[]any{
											alSym("call"),
											"rt_win_sa_in",
											alSym("addr"),
											alSym("addrlen"),
											[]any{alSym("ptr->i64"), alSym("tmp")},
										},
										alSym("addrlen"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sendto",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -22}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("cnt"), alSym("i64"), alSym("n")},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("cnt"), 2147483647},
					[]any{alSym("set!"), alSym("cnt"), 2147483647},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 64}, 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_win_sock_ready", alSym("s"), 16}, 0},
						[]any{alSym("ret"), -11},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"sendto",
										0,
										alSym("s"),
										alSym("buf"),
										alSym("cnt"),
										[]any{alSym("call"), "rt_win_msg_flags", alSym("flags")},
										[]any{
											alSym("call"),
											"rt_win_sa_in",
											alSym("addr"),
											alSym("addrlen"),
											[]any{alSym("ptr->i64"), alSym("tmp")},
										},
										alSym("addrlen"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
						[]any{alSym("ret"), alSym("rc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_recvfrom",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen_ptr"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -22}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}},
					[]any{alSym("cnt"), alSym("i64"), alSym("n")},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("cnt"), 2147483647},
					[]any{alSym("set!"), alSym("cnt"), 2147483647},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 64}, 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_win_sock_ready", alSym("s"), 256}, 0},
						[]any{alSym("ret"), -11},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"recvfrom",
										0,
										alSym("s"),
										alSym("buf"),
										alSym("cnt"),
										[]any{alSym("call"), "rt_win_msg_flags", alSym("flags")},
										alSym("addr"),
										alSym("addrlen_ptr"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
					},
					[]any{alSym("call-void"), "rt_win_sa_out", alSym("addr")},
					[]any{alSym("ret"), alSym("rc")},
				},
			},
		},
	}
}

// Translate socket options and provide option access and shutdown.
// local
func xaAirRtPalWinSocketOptions() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_win_sol_opt",
			[]any{[]any{alSym("opt"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 2}, []any{alSym("ret"), 4}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 3}, []any{alSym("ret"), 4104}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 4}, []any{alSym("ret"), 4103}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 6}, []any{alSym("ret"), 32}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 7}, []any{alSym("ret"), 4097}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 8}, []any{alSym("ret"), 4098}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 9}, []any{alSym("ret"), 8}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 13}, []any{alSym("ret"), 128}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 20}, []any{alSym("ret"), 4102}},
			[]any{alSym("if"), []any{alSym("=="), alSym("opt"), 21}, []any{alSym("ret"), 4101}},
			[]any{alSym("ret"), -1},
		},
		[]any{
			alSym("routine"),
			"rt_pal_setsockopt",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("level"), alSym("i64")},
				[]any{alSym("optname"), alSym("i64")},
				[]any{alSym("optval"), alSym("i64")},
				[]any{alSym("optlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}},
					[]any{alSym("wl"), alSym("i64"), alSym("level")},
					[]any{alSym("wo"), alSym("i64"), alSym("optname")},
					[]any{alSym("vp"), alSym("i64"), alSym("optval")},
					[]any{alSym("vl"), alSym("i64"), alSym("optlen")},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("level"), 1},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("wl"), 65535},
						[]any{alSym("set!"), alSym("wo"), []any{alSym("call"), "rt_win_sol_opt", alSym("optname")}},
						[]any{alSym("if"), []any{alSym("<"), alSym("wo"), 0}, []any{alSym("ret"), -92}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("optname"), 20},
									[]any{alSym("=="), alSym("optname"), 21},
								},
								[]any{alSym(">="), alSym("optlen"), 16},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("tv"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("optval")}},
									[]any{
										alSym("ms"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("tv"), 0}, 1000},
											[]any{alSym("sdiv"), []any{alSym("load"), alSym("i64"), alSym("tv"), 8}, 1000},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("ms"), 0},
										[]any{alSym(">"), []any{alSym("load"), alSym("i64"), alSym("tv"), 8}, 0},
									},
									[]any{alSym("set!"), alSym("ms"), 1},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									alSym("tmp"),
									0,
									[]any{alSym("trunc"), alSym("i32"), alSym("ms")},
								},
								[]any{alSym("set!"), alSym("vp"), []any{alSym("ptr->i64"), alSym("tmp")}},
								[]any{alSym("set!"), alSym("vl"), 4},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("optname"), 13},
								[]any{alSym(">="), alSym("optlen"), 8},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("optval")}}},
								[]any{
									alSym("store"),
									alSym("i16"),
									alSym("tmp"),
									0,
									[]any{alSym("trunc"), alSym("i16"), []any{alSym("load"), alSym("i32"), alSym("lp"), 0}},
								},
								[]any{
									alSym("store"),
									alSym("i16"),
									alSym("tmp"),
									2,
									[]any{alSym("trunc"), alSym("i16"), []any{alSym("load"), alSym("i32"), alSym("lp"), 4}},
								},
								[]any{alSym("set!"), alSym("vp"), []any{alSym("ptr->i64"), alSym("tmp")}},
								[]any{alSym("set!"), alSym("vl"), 4},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("level"), 41},
						[]any{alSym("=="), alSym("optname"), 26},
					},
					[]any{alSym("set!"), alSym("wo"), 27},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"setsockopt",
										0,
										alSym("s"),
										alSym("wl"),
										alSym("wo"),
										alSym("vp"),
										alSym("vl"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_getsockopt",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("level"), alSym("i64")},
				[]any{alSym("optname"), alSym("i64")},
				[]any{alSym("optval"), alSym("i64")},
				[]any{alSym("optlen_ptr"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}},
					[]any{alSym("wl"), alSym("i64"), alSym("level")},
					[]any{alSym("wo"), alSym("i64"), alSym("optname")},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("level"), 1},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("wl"), 65535},
						[]any{alSym("set!"), alSym("wo"), []any{alSym("call"), "rt_win_sol_opt", alSym("optname")}},
						[]any{alSym("if"), []any{alSym("<"), alSym("wo"), 0}, []any{alSym("ret"), -92}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("level"), 41},
						[]any{alSym("=="), alSym("optname"), 26},
					},
					[]any{alSym("set!"), alSym("wo"), 27},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"getsockopt",
										0,
										alSym("s"),
										alSym("wl"),
										alSym("wo"),
										alSym("optval"),
										alSym("optlen_ptr"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("level"), 1},
							[]any{alSym("=="), alSym("optname"), 4},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ev"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("optval")}, 0},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("optval")},
								0,
								[]any{alSym("trunc"), alSym("i32"), []any{alSym("call"), "rt_pal_map_os_errno", alSym("ev")}},
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_getsockname",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen_ptr"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{alSym("call-ext-raw"), "getsockname", 0, alSym("s"), alSym("addr"), alSym("addrlen_ptr")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
					},
					[]any{alSym("call-void"), "rt_win_sa_out", alSym("addr")},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_getpeername",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen_ptr"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{alSym("call-ext-raw"), "getpeername", 0, alSym("s"), alSym("addr"), alSym("addrlen_ptr")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
					},
					[]any{alSym("call-void"), "rt_win_sa_out", alSym("addr")},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_shutdown",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("how"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_win_sock_of", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("s"), -1}, []any{alSym("ret"), -88}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{alSym("call-ext-raw"), "shutdown", 0, alSym("s"), alSym("how")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
	}
}

// Translate poll event masks and poll Win32 sockets.
// local
func xaAirRtPalWinPoll() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_win_poll_rev",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("r"), alSym("i64"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 768}, 0},
					[]any{alSym("set!"), alSym("r"), []any{alSym("or"), alSym("r"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 1024}, 0},
					[]any{alSym("set!"), alSym("r"), []any{alSym("or"), alSym("r"), 2}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 48}, 0},
					[]any{alSym("set!"), alSym("r"), []any{alSym("or"), alSym("r"), 4}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 1}, 0},
					[]any{alSym("set!"), alSym("r"), []any{alSym("or"), alSym("r"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 2}, 0},
					[]any{alSym("set!"), alSym("r"), []any{alSym("or"), alSym("r"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 4}, 0},
					[]any{alSym("set!"), alSym("r"), []any{alSym("or"), alSym("r"), 32}},
				},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_poll",
			[]any{
				[]any{alSym("fds"), alSym("i64")},
				[]any{alSym("nfds"), alSym("i64")},
				[]any{alSym("timeout_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("nfds"), 0}, []any{alSym(">"), alSym("nfds"), 64}},
				[]any{alSym("ret"), -22},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wp"), alSym("ptr"), []any{alSym("alloca"), 1024}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("nsock"), alSym("i64"), 0},
					[]any{alSym("nready"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("nfds")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("lp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fds"), []any{alSym("*"), alSym("i"), 8}}},
							},
							[]any{
								alSym("fd"),
								alSym("i64"),
								[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 0}},
							},
							[]any{
								alSym("ev"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("lp"), 4}},
							},
							[]any{
								alSym("wq"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("wp")}, []any{alSym("*"), alSym("i"), 16}},
								},
							},
						},
						[]any{alSym("store"), alSym("i16"), alSym("lp"), 6, []any{alSym("trunc"), alSym("i16"), 0}},
						[]any{alSym("store"), alSym("i64"), alSym("wq"), 0, -1},
						[]any{alSym("store"), alSym("i16"), alSym("wq"), 8, []any{alSym("trunc"), alSym("i16"), 0}},
						[]any{alSym("store"), alSym("i16"), alSym("wq"), 10, []any{alSym("trunc"), alSym("i16"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("fd"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("call"), "rt_win_fd_kind", alSym("fd")}}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("k"), 2},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("wev"), alSym("i64"), 0}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("ev"), 1}, 0},
											[]any{alSym("set!"), alSym("wev"), []any{alSym("or"), alSym("wev"), 256}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("ev"), 4}, 0},
											[]any{alSym("set!"), alSym("wev"), []any{alSym("or"), alSym("wev"), 16}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("wq"),
											0,
											[]any{alSym("call"), "rt_win_fd_to_handle", alSym("fd")},
										},
										[]any{
											alSym("store"),
											alSym("i16"),
											alSym("wq"),
											8,
											[]any{alSym("trunc"), alSym("i16"), alSym("wev")},
										},
										[]any{alSym("set!"), alSym("nsock"), []any{alSym("+"), alSym("nsock"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("k"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i16"), alSym("lp"), 6, []any{alSym("trunc"), alSym("i16"), 32}},
											[]any{alSym("set!"), alSym("nready"), []any{alSym("+"), alSym("nready"), 1}},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("rv"), alSym("i64"), []any{alSym("and"), alSym("ev"), 5}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("rv"), 0},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i16"),
														alSym("lp"),
														6,
														[]any{alSym("trunc"), alSym("i16"), alSym("rv")},
													},
													[]any{alSym("set!"), alSym("nready"), []any{alSym("+"), alSym("nready"), 1}},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nsock"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("nready"), 0},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("timeout_ms"), 0},
								[]any{alSym("call-ext-raw-void"), "Sleep", 0, alSym("timeout_ms")},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("timeout_ms"), 0},
									[]any{alSym("call-ext-raw-void"), "Sleep", 0, 4294967295},
								},
							},
						},
						[]any{alSym("ret"), alSym("nready")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("call-ext-raw"),
										"WSAPoll",
										0,
										[]any{alSym("ptr->i64"), alSym("wp")},
										alSym("nfds"),
										[]any{alSym("if"), []any{alSym(">"), alSym("nready"), 0}, 0, alSym("timeout_ms")},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_win_wsa_neg_errno"}},
					},
					[]any{alSym("set!"), alSym("i"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("nfds")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("wq"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("wp")}, []any{alSym("*"), alSym("i"), 16}},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("wq"), 0}, -1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("lr"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_win_poll_rev",
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("wq"), 10}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("lr"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i16"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fds"), []any{alSym("*"), alSym("i"), 8}}},
												6,
												[]any{alSym("trunc"), alSym("i16"), alSym("lr")},
											},
											[]any{alSym("set!"), alSym("nready"), []any{alSym("+"), alSym("nready"), 1}},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), alSym("nready")},
				},
			},
		},
	}
}

// Bridge the legacy Linux syscall surface or report unsupported calls.
// local
func xaAirRtPalWinCompat() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_sys_mmap",
			[]any{
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
				[]any{alSym("prot"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 32}, 0},
				[]any{alSym("ret"), []any{alSym("call"), "rt_pal_mmap_anon", alSym("sz")}},
			},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_openat",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("lfl"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("pf"), alSym("i64"), []any{alSym("and"), alSym("lfl"), 3}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("lfl"), 64}, 0},
					[]any{alSym("set!"), alSym("pf"), []any{alSym("or"), alSym("pf"), 4}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("lfl"), 512}, 0},
					[]any{alSym("set!"), alSym("pf"), []any{alSym("or"), alSym("pf"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("lfl"), 1024}, 0},
					[]any{alSym("set!"), alSym("pf"), []any{alSym("or"), alSym("pf"), 16}},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("call"), "rt_pal_open", alSym("path"), alSym("pf"), alSym("mode")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_getrandom",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), []any{alSym("call"), "rt_pal_getrandom", alSym("buf"), alSym("n")}},
		},
		[]any{
			alSym("routine"),
			"rt_win_ft_sum_ns",
			[]any{[]any{alSym("kp"), alSym("i64")}, []any{alSym("up"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("*"),
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kp")}, 0},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("up")}, 0},
					},
					100,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_clock_gettime",
			[]any{[]any{alSym("clk"), alSym("i64")}, []any{alSym("ts_i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ns"), alSym("i64"), 0},
					[]any{alSym("fb"), alSym("ptr"), []any{alSym("alloca"), 32}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("clk"), 0}, []any{alSym("=="), alSym("clk"), 5}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-ext-raw-void"),
							"GetSystemTimePreciseAsFileTime",
							0,
							[]any{alSym("ptr->i64"), alSym("fb")},
						},
						[]any{
							alSym("set!"),
							alSym("ns"),
							[]any{
								alSym("*"),
								[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("fb"), 0}, 116444736000000000},
								100,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("clk"), 1},
							[]any{alSym("=="), alSym("clk"), 4},
							[]any{alSym("=="), alSym("clk"), 6},
							[]any{alSym("=="), alSym("clk"), 7},
						},
						[]any{alSym("set!"), alSym("ns"), []any{alSym("call"), "rt_pal_clock_ns"}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("clk"), 2}, []any{alSym("=="), alSym("clk"), 3}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("hp"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("=="), alSym("clk"), 2}, -1, -2},
									},
									[]any{alSym("b"), alSym("i64"), []any{alSym("ptr->i64"), alSym("fb")}},
									[]any{
										alSym("ok"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("clk"), 2},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("trunc"),
													alSym("i32"),
													[]any{
														alSym("call-ext-raw"),
														"GetProcessTimes",
														0,
														alSym("hp"),
														alSym("b"),
														[]any{alSym("+"), alSym("b"), 8},
														[]any{alSym("+"), alSym("b"), 16},
														[]any{alSym("+"), alSym("b"), 24},
													},
												},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("trunc"),
													alSym("i32"),
													[]any{
														alSym("call-ext-raw"),
														"GetThreadTimes",
														0,
														alSym("hp"),
														alSym("b"),
														[]any{alSym("+"), alSym("b"), 8},
														[]any{alSym("+"), alSym("b"), 16},
														[]any{alSym("+"), alSym("b"), 24},
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ok"), 0},
									[]any{alSym("ret"), []any{alSym("call"), "rt_pal_neg_errno"}},
								},
								[]any{
									alSym("set!"),
									alSym("ns"),
									[]any{
										alSym("call"),
										"rt_win_ft_sum_ns",
										[]any{alSym("+"), alSym("b"), 16},
										[]any{alSym("+"), alSym("b"), 24},
									},
								},
							},
							[]any{alSym("ret"), -22},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tsp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ts_i")}}},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("tsp"),
						0,
						[]any{alSym("sdiv"), alSym("ns"), 1000000000},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("tsp"),
						8,
						[]any{alSym("srem"), alSym("ns"), 1000000000},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_nanosleep",
			[]any{[]any{alSym("req"), alSym("i64")}, []any{alSym("rem"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("req")}},
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("rp"), 0}, 1000000000},
							[]any{alSym("load"), alSym("i64"), alSym("rp"), 8},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_pal_nanosleep", alSym("ns")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_futex",
			[]any{
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("val"), alSym("i64")},
				[]any{alSym("ts_i"), alSym("i64")},
				[]any{alSym("u2"), alSym("i64")},
				[]any{alSym("v3"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cmd"), alSym("i64"), []any{alSym("and"), alSym("op"), 127}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cmd"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tns"), alSym("i64"), -1}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("ts_i"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ts_i")}},
									[]any{alSym("sec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tp"), 0}},
									[]any{alSym("nsec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tp"), 8}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("sec"), 0},
										[]any{alSym("<"), alSym("nsec"), 0},
										[]any{alSym(">="), alSym("nsec"), 1000000000},
									},
									[]any{alSym("ret"), -22},
								},
								[]any{
									alSym("set!"),
									alSym("tns"),
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym(">"), alSym("sec"), 9223372036},
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("sec"), 9223372036},
												[]any{alSym(">"), alSym("nsec"), 854775807},
											},
										},
										9223372036854775807,
										[]any{alSym("+"), []any{alSym("*"), alSym("sec"), 1000000000}, alSym("nsec")},
									},
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("call"), "rt_pal_futex_wait", alSym("addr"), alSym("val"), alSym("tns")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cmd"), 1},
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_futex_wake", alSym("addr"), alSym("val")}},
				},
				[]any{alSym("ret"), -38},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_fcntl",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("cmd"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_accept4",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("addrlen"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("call"),
					"rt_pal_accept",
					alSym("fd"),
					alSym("addr"),
					alSym("addrlen"),
					alSym("flags"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_ppoll",
			[]any{
				[]any{alSym("fds"), alSym("i64")},
				[]any{alSym("nfds"), alSym("i64")},
				[]any{alSym("ts_i"), alSym("i64")},
				[]any{alSym("sm"), alSym("i64")},
				[]any{alSym("ssz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ms"), alSym("i64"), -1}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("ts_i"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ts_i")}}},
						[]any{
							alSym("set!"),
							alSym("ms"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("tp"), 0}, 1000},
								[]any{alSym("sdiv"), []any{alSym("load"), alSym("i64"), alSym("tp"), 8}, 1000000},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("call"), "rt_pal_poll", alSym("fds"), alSym("nfds"), alSym("ms")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_pipe2",
			[]any{[]any{alSym("fds"), alSym("i64")}, []any{alSym("flags"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_mkdirat",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), []any{alSym("call"), "rt_pal_mkdir", alSym("path"), alSym("mode")}},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_unlinkat",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), []any{alSym("call"), "rt_pal_unlink", alSym("path")}},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_renameat",
			[]any{
				[]any{alSym("d1"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("d2"), alSym("i64")},
				[]any{alSym("dst"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), []any{alSym("call"), "rt_pal_rename", alSym("src"), alSym("dst")}},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_readlinkat",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("buflen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_fchmod",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_fchmodat",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_wait4",
			[]any{
				[]any{alSym("pid"), alSym("i64")},
				[]any{alSym("st_ptr"), alSym("i64")},
				[]any{alSym("opts"), alSym("i64")},
				[]any{alSym("ru"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_kill",
			[]any{[]any{alSym("pid"), alSym("i64")}, []any{alSym("sig"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_dup3",
			[]any{
				[]any{alSym("oldfd"), alSym("i64")},
				[]any{alSym("newfd"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_ioctl",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("req"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_sigaction",
			[]any{
				[]any{alSym("sig"), alSym("i64")},
				[]any{alSym("act"), alSym("i64")},
				[]any{alSym("oldact"), alSym("i64")},
				[]any{alSym("sigsetsize"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_prlimit64",
			[]any{
				[]any{alSym("pid"), alSym("i64")},
				[]any{alSym("res"), alSym("i64")},
				[]any{alSym("newlim"), alSym("i64")},
				[]any{alSym("oldlim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_getrlimit",
			[]any{[]any{alSym("res"), alSym("i64")}, []any{alSym("rlim"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_statx",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("mask"), alSym("i64")},
				[]any{alSym("out_buf"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sys_fstatat",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("out_buf"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -38},
		},
	}
}

// Initialize library TLS and attach caller threads under the lifecycle lock.
// local
func xaAirRtPalWinInitAndAttach() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_ensure_init_locked",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("st"), 1}, []any{alSym("ret"), 0}},
				[]any{alSym("if"), []any{alSym("!="), alSym("st"), 0}, []any{alSym("ret"), -1}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("frc"), alSym("i64"), []any{alSym("call"), "rt_pal_futex_table_init"}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("frc"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_lib_set_init_err",
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
								16,
							},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
							-1,
						},
						[]any{alSym("ret"), -1},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("itc"), alSym("i64"), []any{alSym("call"), "rt_lib_alloc_tc_raw", 1}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("itc"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_pal_futex_table_destroy"},
						[]any{
							alSym("call-void"),
							"rt_lib_set_init_err",
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
								16,
							},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
							-1,
						},
						[]any{alSym("ret"), -1},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("irc"), alSym("i64"), []any{alSym("call"), "rt_lib_run_init_on_tc", alSym("itc")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("irc"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("itc"), 65536}},
											0,
										},
									},
									0,
								},
								[]any{alSym("call-void"), "rt_lib_set_init_err", []any{alSym("+"), alSym("itc"), 65536}},
								[]any{
									alSym("call-void"),
									"rt_lib_set_init_err",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
										16,
									},
								},
							},
							[]any{alSym("call-void"), "rt_lib_tc_free", alSym("itc")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sb"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("sb"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
											0,
											0,
										},
										[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sb"), 135168},
									},
								},
							},
							[]any{alSym("call-void"), "rt_lib_free_perm_slabs"},
							[]any{alSym("call-void"), "rt_pal_futex_table_destroy"},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
								-1,
							},
							[]any{alSym("ret"), -1},
						},
					},
				},
				[]any{alSym("call-void"), "rt_lib_tc_free", alSym("itc")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tidx"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "TlsAlloc", 0}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tidx"), 4294967295},
					[]any{
						alSym("progn"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("sb"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
										0,
										0,
									},
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sb"), 135168},
								},
							},
						},
						[]any{alSym("call-void"), "rt_pal_futex_table_destroy"},
						[]any{alSym("call-void"), "rt_lib_free_perm_slabs"},
						[]any{
							alSym("call-void"),
							"rt_lib_set_init_err",
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
								16,
							},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
							-1,
						},
						[]any{alSym("ret"), -1},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
					0,
					alSym("tidx"),
				},
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
				0,
				1,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
				0,
				1,
			},
			[]any{
				alSym("store"),
				alSym("i8"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}},
				0,
				[]any{alSym("trunc"), alSym("i8"), 0},
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
				0,
				1,
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_lib_init",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("call-void"), "rt_lib_lock_acquire"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("call"), "rt_lib_ensure_init_locked"}}},
				[]any{alSym("call-void"), "rt_lib_lock_release"},
				[]any{alSym("ret"), alSym("rc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_attach_tc_slow",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("call-void"), "rt_lib_lock_acquire"},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("st"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("irc"), alSym("i64"), []any{alSym("call"), "rt_lib_ensure_init_locked"}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("irc"), 0},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("st"), 1},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("st"), -2},
								[]any{
									alSym("call-void"),
									"rt_lib_set_init_err",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_shutdown_msg"}}, 2},
										16,
									},
								},
							},
							[]any{alSym("call-void"), "rt_lib_lock_release"},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("key"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
							0,
						},
					},
					[]any{alSym("tc0"), alSym("i64"), []any{alSym("call-ext-raw"), "TlsGetValue", 0, alSym("key")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tc0"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_lib_lock_release"},
						[]any{alSym("ret"), alSym("tc0")},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_alloc_tc_raw", 1}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tc"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_lib_set_init_err",
								[]any{
									alSym("+"),
									[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_attach_fail"}}, 2},
									16,
								},
							},
							[]any{alSym("call-void"), "rt_lib_lock_release"},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "TlsSetValue", 0, alSym("key"), alSym("tc")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ok"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
								[]any{
									alSym("call-void"),
									"rt_lib_set_init_err",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_attach_fail"}}, 2},
										16,
									},
								},
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{alSym("ret"), 0},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("cp"),
							0,
							[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}, 1},
						},
					},
					[]any{alSym("call-void"), "rt_lib_lock_release"},
					[]any{alSym("ret"), alSym("tc")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_attach_tc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
						0,
					},
					1,
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("key"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
								0,
							},
						},
						[]any{alSym("tc"), alSym("i64"), []any{alSym("call-ext-raw"), "TlsGetValue", 0, alSym("key")}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("tc"), 0}, []any{alSym("ret"), alSym("tc")}},
				},
			},
			[]any{alSym("tailcall"), "rt_lib_attach_tc_slow"},
		},
	}
}

// Detach threads, tear down library TLS, and report the last error.
// local
func xaAirRtPalWinShutdownAndError() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_thread_detach",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("call-void"), "rt_lib_lock_acquire"},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
						0,
					},
					1,
				},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("key"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
							0,
						},
					},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("call-ext-raw"), "TlsGetValue", 0, alSym("key")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tc"), 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70040}},
								0,
							},
							0,
						},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70072}},
								0,
							},
							0,
						},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ok"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{alSym("call-ext-raw"), "TlsSetValue", 0, alSym("key"), 0},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 0},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
					},
				},
				[]any{alSym("call-void"), "rt_lib_lock_release"},
				[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
				[]any{alSym("call-void"), "rt_lib_lock_acquire"},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("cp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
						},
						[]any{alSym("c"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("c"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("-"), alSym("c"), 1}},
					},
				},
				[]any{alSym("call-void"), "rt_lib_lock_release"},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_shutdown",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("call-void"), "rt_lib_lock_acquire"},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("st"), -2},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("st"), 1},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
							-2,
						},
						[]any{alSym("call-void"), "rt_lib_lock_release"},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
							0,
						},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
					0,
					-2,
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("key"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
								0,
							},
						},
					},
					[]any{alSym("call-ext-raw-void"), "TlsFree", 0, alSym("key")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sb"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
								0,
								0,
							},
							[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sb"), 135168},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
					0,
					0,
				},
				[]any{alSym("call-void"), "rt_lib_free_perm_slabs"},
				[]any{alSym("call-void"), "rt_pal_futex_table_destroy"},
				[]any{alSym("call-void"), "rt_lib_lock_release"},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_last_error",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("call-void"), "rt_lib_lock_acquire"},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
						},
					},
					[]any{alSym("res"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("st"), 0},
					[]any{alSym("set!"), alSym("res"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("st"), 1},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("eb"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("eb")}, 0},
									},
									0,
								},
								[]any{alSym("set!"), alSym("res"), alSym("eb")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("key"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
										0,
									},
								},
								[]any{alSym("tc"), alSym("i64"), []any{alSym("call-ext-raw"), "TlsGetValue", 0, alSym("key")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tc"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("eb"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("eb")}, 0},
											},
											0,
										},
										[]any{alSym("set!"), alSym("res"), alSym("eb")},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70048}},
											0,
										},
										0,
									},
									[]any{alSym("set!"), alSym("res"), []any{alSym("+"), alSym("tc"), 65536}},
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_lib_lock_release"},
				[]any{alSym("ret"), alSym("res")},
			},
		},
	}
}

// Return Win32 PAL (routine ...) overrides for x86-64-pc-windows-msvc.
func xaAirRtPalWinRoutines() any {
	__th_1 := xaAirRtPalWinShutdownAndError()
	__th_2 := xaAppendFast(xaAirRtPalWinInitAndAttach(), __th_1)
	__th_3 := xaAppendFast(xaAirRtPalWinCompat(), __th_2)
	__th_4 := xaAppendFast(xaAirRtPalWinPoll(), __th_3)
	__th_5 := xaAppendFast(xaAirRtPalWinSocketOptions(), __th_4)
	__th_6 := xaAppendFast(xaAirRtPalWinSocketIo(), __th_5)
	__th_7 := xaAppendFast(xaAirRtPalWinSocketHelpers(), __th_6)
	__th_8 := xaAppendFast(xaAirRtPalWinFutex(), __th_7)
	__th_9 := xaAppendFast(xaAirRtPalWinProcessAndThreads(), __th_8)
	__th_10 := xaAppendFast(xaAirRtPalWinPathsAndFlags(), __th_9)
	__th_11 := xaAppendFast(xaAirRtPalWinFdIo(), __th_10)
	__th_12 := xaAppendFast(xaAirRtPalWinFdTable(), __th_11)
	return xaAppendFast(xaAirRtPalWinCore(), __th_12)
}

// Return the deduplicated Win32 symbols the Windows PAL overrides import (every call-ext target): the extra legitimate
// external references of a Windows relocatable object.
func xaAirRtPalWinImportNames() any {
	return xaAirRtPalExtNamesLoop(xaAirRtPalWinRoutines(), nil)
}

