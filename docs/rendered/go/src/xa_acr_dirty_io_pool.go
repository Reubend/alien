// [Alien pure view (go) | 33 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Emit off-heap copy, detach, and free helpers.
// local
func xaAcrDioPoolBuffers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_memcpy",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), alSym("dst")},
				[]any{alSym("i64->ptr"), alSym("src")},
				alSym("n"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_detach_cstr",
			[]any{
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("stack_buf"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("src")}, alSym("k")},
							},
							0,
						},
						[]any{alSym("ret"), 0, 0},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("slen"), 4096},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("stack_buf"), alSym("src"), alSym("slen")},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("stack_buf")},
						alSym("slen"),
						[]any{alSym("trunc"), alSym("i8"), 0},
					},
					[]any{alSym("ret"), alSym("stack_buf"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), alSym("slen"), 1}, 4095}, -4096},
						},
						[]any{
							alSym("buf"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
						[]any{alSym("ret"), 0, 0},
					},
					[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("buf"), alSym("src"), alSym("slen")},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("buf")},
						alSym("slen"),
						[]any{alSym("trunc"), alSym("i8"), 0},
					},
					[]any{alSym("ret"), alSym("buf"), alSym("cap")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_detach_bytes",
			[]any{
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("dlen"), alSym("i64")},
				[]any{alSym("stack_buf"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("dlen"), 4096},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("stack_buf"), alSym("src"), alSym("dlen")},
					[]any{alSym("ret"), alSym("stack_buf"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), alSym("dlen"), 4095}, -4096},
						},
						[]any{
							alSym("buf"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
						[]any{alSym("ret"), 0, 0},
					},
					[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("buf"), alSym("src"), alSym("dlen")},
					[]any{alSym("ret"), alSym("buf"), alSym("cap")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_free_buf",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("cap"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("!="), alSym("buf"), 0}, []any{alSym(">"), alSym("cap"), 0}},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
			},
		},
	}
}

// Emit the fast and slow stream readers.
// local
func xaAcrDioPoolStreams() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_read_stream",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("scratch"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64"), alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cap"), alSym("i64"), 4096},
					[]any{alSym("buf"), alSym("i64"), alSym("scratch")},
					[]any{alSym("is_mmap"), alSym("i64"), 0},
					[]any{alSym("off"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("buf"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("buf"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
							[]any{alSym("ret"), 0, 0, 0, 1},
						},
						[]any{alSym("set!"), alSym("is_mmap"), 1},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("off"), alSym("cap")},
						[]any{
							alSym("let*"),
							[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("*"), alSym("cap"), 2}}},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("ncap"), 268435456},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("is_mmap"), 0},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
									},
									[]any{alSym("ret"), 0, 0, 0, 1},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nbuf"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("ncap"), 3, 34, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<="), alSym("nbuf"), 0},
										[]any{alSym("u>"), alSym("nbuf"), -4096},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("is_mmap"), 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
										},
										[]any{alSym("ret"), 0, 0, 0, 1},
									},
								},
								[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("nbuf"), alSym("buf"), alSym("off")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("is_mmap"), 0},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
								},
								[]any{alSym("set!"), alSym("buf"), alSym("nbuf")},
								[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
								[]any{alSym("set!"), alSym("is_mmap"), 1},
							},
						},
					},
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
									[]any{alSym("+"), alSym("buf"), alSym("off")},
									[]any{alSym("-"), alSym("cap"), alSym("off")},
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
									alSym("if"),
									[]any{alSym("!="), alSym("is_mmap"), 0},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
								},
								[]any{alSym("ret"), 0, 0, 0, 1},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{
					alSym("ret"),
					alSym("buf"),
					alSym("off"),
					[]any{alSym("if"), []any{alSym("!="), alSym("is_mmap"), 0}, alSym("cap"), 0},
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_read_stream_slow",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("scratch"), alSym("i64")},
				[]any{alSym("job"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64"), alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_wait_fd", alSym("fd"), 1, alSym("job")}, 0},
				[]any{alSym("ret"), 0, 0, 0, 1},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cap"), alSym("i64"), 4096},
					[]any{alSym("buf"), alSym("i64"), alSym("scratch")},
					[]any{alSym("is_mmap"), alSym("i64"), 0},
					[]any{alSym("off"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("buf"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("buf"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
							[]any{alSym("ret"), 0, 0, 0, 1},
						},
						[]any{alSym("set!"), alSym("is_mmap"), 1},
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
								[]any{alSym("!="), alSym("is_mmap"), 0},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
							},
							[]any{alSym("ret"), 0, 0, 0, 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("off"), alSym("cap")},
						[]any{
							alSym("let*"),
							[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("*"), alSym("cap"), 2}}},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("ncap"), 268435456},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("is_mmap"), 0},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
									},
									[]any{alSym("ret"), 0, 0, 0, 1},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nbuf"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("ncap"), 3, 34, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<="), alSym("nbuf"), 0},
										[]any{alSym("u>"), alSym("nbuf"), -4096},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("is_mmap"), 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
										},
										[]any{alSym("ret"), 0, 0, 0, 1},
									},
								},
								[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("nbuf"), alSym("buf"), alSym("off")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("is_mmap"), 0},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
								},
								[]any{alSym("set!"), alSym("buf"), alSym("nbuf")},
								[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
								[]any{alSym("set!"), alSym("is_mmap"), 1},
							},
						},
					},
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
									[]any{alSym("+"), alSym("buf"), alSym("off")},
									[]any{alSym("-"), alSym("cap"), alSym("off")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -11},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_wait_fd", alSym("fd"), 1, alSym("job")}, 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("is_mmap"), 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
										},
										[]any{alSym("ret"), 0, 0, 0, 1},
									},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("is_mmap"), 0},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
								},
								[]any{alSym("ret"), 0, 0, 0, 1},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{
					alSym("ret"),
					alSym("buf"),
					alSym("off"),
					[]any{alSym("if"), []any{alSym("!="), alSym("is_mmap"), 0}, alSym("cap"), 0},
					0,
				},
			},
		},
	}
}

// Emit the normalized stat helpers and remaining sandbox budget lookup.
// local
func xaAcrDioPoolStat() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_stat_at",
			[]any{
				[]any{alSym("dirfd"), alSym("i64")},
				[]any{alSym("cpath"), alSym("i64")},
				[]any{alSym("stx_flags"), alSym("i64")},
				[]any{alSym("fstat_flags"), alSym("i64")},
				[]any{alSym("out_i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("android"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 256}}},
						[]any{alSym("memset"), alSym("buf"), 0, 256},
						[]any{
							alSym("let"),
							[]any{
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
								alSym("let"),
								[]any{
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
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_i")}, 0, alSym("mode")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("out_i")},
									8,
									[]any{alSym("load"), alSym("i64"), alSym("buf"), 48},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("out_i")},
									16,
									[]any{alSym("load"), alSym("i64"), alSym("buf"), 88},
								},
								[]any{alSym("ret"), 0},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 256}}},
						[]any{alSym("memset"), alSym("buf"), 0, 256},
						[]any{
							alSym("let"),
							[]any{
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
										[]any{alSym("i64->ptr"), alSym("out_i")},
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
										[]any{alSym("i64->ptr"), alSym("out_i")},
										8,
										[]any{alSym("load"), alSym("i64"), alSym("buf"), 40},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("out_i")},
										16,
										[]any{alSym("load"), alSym("i64"), alSym("buf"), 112},
									},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("rc"), -38}, []any{alSym("=="), alSym("rc"), -1}},
								[]any{
									alSym("progn"),
									[]any{alSym("memset"), alSym("buf"), 0, 256},
									[]any{
										alSym("set!"),
										alSym("rc"),
										[]any{
											alSym("sys"),
											alSym("newfstatat"),
											alSym("dirfd"),
											alSym("cpath"),
											[]any{alSym("ptr->i64"), alSym("buf")},
											alSym("fstat_flags"),
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), 0},
										[]any{
											alSym("let"),
											[]any{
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
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_i")}, 0, alSym("mode")},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("out_i")},
												8,
												[]any{alSym("load"), alSym("i64"), alSym("buf"), 48},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("out_i")},
												16,
												[]any{alSym("load"), alSym("i64"), alSym("buf"), 88},
											},
											[]any{alSym("ret"), 0},
										},
									},
								},
							},
							[]any{alSym("ret"), alSym("rc")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_stat_fd",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("out_i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("emp_c"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "acr_d_dio_empty"}}, 2},
							16,
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_acr_dio_stat_at",
					alSym("fd"),
					alSym("emp_c"),
					4096,
					4096,
					alSym("out_i"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_stat_path",
			[]any{[]any{alSym("cpath"), alSym("i64")}, []any{alSym("out_i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_acr_dio_stat_at", -100, alSym("cpath"), 2048, 0, alSym("out_i")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_sb_rem",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("ret"), -1},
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
				[]any{alSym("if"), []any{alSym("u>"), alSym("used_sb"), alSym("mlft")}, []any{alSym("ret"), 0}},
				[]any{alSym("ret"), []any{alSym("-"), alSym("mlft"), alSym("used_sb")}},
			},
		},
	}
}

// Emit argv detachment and buffer growth for sys-exec.
// local
func xaAcrDioPoolExecBuffers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_detach_argv",
			[]any{[]any{alSym("argv"), alSym("val")}, []any{alSym("stack_buf"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("argv")}, 7}, 1},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), 0, 0}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("argv")},
					[]any{alSym("argc"), alSym("i64"), 0},
					[]any{alSym("str_tot"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("argc"), 1048576},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_argv_big"}},
							[]any{alSym("ret"), 0, 0},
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
							alSym("let"),
							[]any{
								[]any{
									alSym("slen"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("elem")}, 2}},
										8,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("argc"), 0},
									[]any{alSym(">="), alSym("slen"), 480},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0, 0}},
							},
							[]any{
								alSym("set!"),
								alSym("str_tot"),
								[]any{alSym("+"), []any{alSym("+"), alSym("str_tot"), alSym("slen")}, 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("str_tot"), 16777216},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_dio_argv_bytes"}},
									[]any{alSym("ret"), 0, 0},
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
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), 0, 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hdr_bytes"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("+"), alSym("argc"), 1}, 3},
						},
						[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("hdr_bytes"), alSym("str_tot")}},
						[]any{alSym("buf"), alSym("i64"), 0},
						[]any{alSym("cap"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("need"), 4096},
						[]any{alSym("set!"), alSym("buf"), alSym("stack_buf")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("cap"),
								[]any{alSym("and"), []any{alSym("+"), alSym("need"), 4095}, -4096},
							},
							[]any{
								alSym("set!"),
								alSym("buf"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
								[]any{alSym("ret"), 0, 0},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("c2"), alSym("val"), alSym("argv")},
							[]any{alSym("idx"), alSym("i64"), 0},
							[]any{alSym("off"), alSym("i64"), alSym("hdr_bytes")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("idx"), alSym("argc")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
											8,
										},
									},
									[]any{alSym("eo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 2}},
									[]any{
										alSym("slen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("eo")}, 8},
									},
									[]any{alSym("dst"), alSym("i64"), []any{alSym("+"), alSym("buf"), alSym("off")}},
								},
								[]any{
									alSym("call-void"),
									"rt_acr_dio_memcpy",
									alSym("dst"),
									[]any{alSym("+"), alSym("eo"), 16},
									alSym("slen"),
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									alSym("slen"),
									[]any{alSym("trunc"), alSym("i8"), 0},
								},
								[]any{
									alSym("storex"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("buf")},
									alSym("idx"),
									8,
									0,
									alSym("dst"),
								},
								[]any{
									alSym("set!"),
									alSym("off"),
									[]any{alSym("+"), []any{alSym("+"), alSym("off"), alSym("slen")}, 1},
								},
								[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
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
						[]any{alSym("ret"), alSym("buf"), alSym("cap")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_grow_buf",
			[]any{
				[]any{alSym("old_p"), alSym("i64")},
				[]any{alSym("used"), alSym("i64")},
				[]any{alSym("cap"), alSym("i64")},
				[]any{alSym("other_cap"), alSym("i64")},
				[]any{alSym("sb_rem"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("cap"), 1}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("ncap"), 0},
						[]any{alSym("u>"), alSym("ncap"), 536870880},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("sb_rem"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("ncap"), alSym("sb_rem")},
							[]any{alSym("u>"), alSym("other_cap"), alSym("sb_rem")},
							[]any{alSym("u>"), []any{alSym("+"), alSym("ncap"), alSym("other_cap")}, alSym("sb_rem")},
						},
						[]any{alSym("ret"), -2},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nbuf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", alSym("ncap"), 0}}},
					[]any{alSym("if"), []any{alSym("<="), alSym("nbuf"), 0}, []any{alSym("ret"), -1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("used"), 0},
						[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("nbuf"), alSym("old_p"), alSym("used")},
					},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("old_p"), alSym("cap")},
					[]any{alSym("ret"), alSym("nbuf")},
				},
			},
		},
	}
}

// Emit readiness waits, lookahead, and stdin mode probing.
// local
func xaAcrDioPoolLineReadiness() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_wait_fd",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events"), alSym("i64")},
				[]any{alSym("job"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("pfd"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("scnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_slow"}},
					[]any{alSym("blocked"), alSym("i64"), 0},
					[]any{alSym("rc"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
						[]any{alSym("progn"), []any{alSym("set!"), alSym("rc"), 0}, []any{alSym("break")}},
					},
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
						[]any{alSym("trunc"), alSym("i16"), alSym("events")},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("pfd")},
						6,
						[]any{alSym("trunc"), alSym("i16"), 0},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 20000000},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("prc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("ppoll"), alSym("pfd"), 1, alSym("ts"), 0, 8},
							},
						},
						[]any{alSym("if"), []any{alSym(">"), alSym("prc"), 0}, []any{alSym("break")}},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("!="), alSym("prc"), -4}},
							[]any{alSym("break")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("prc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("blocked"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("blocked"), 1},
										[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, 1},
									},
								},
								[]any{alSym("call-void"), "rt_acr_dio_blocked_maybe_grow"},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("blocked"), 0},
					[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
				},
				[]any{alSym("ret"), alSym("rc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_rl_lookahead",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("job"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("fd"), 0},
									[]any{alSym("call"), "rt_acr_dio_stdin_read1", alSym("bp"), alSym("job")},
									[]any{alSym("sys"), alSym("read"), alSym("fd"), alSym("bp"), 1},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -2}, []any{alSym("ret"), 4}},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -11},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_wait_fd", alSym("fd"), 1, alSym("job")}, 0},
									[]any{alSym("ret"), 4},
								},
								[]any{alSym("continue")},
							},
						},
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
			"rt_acr_dio_stdin_mode",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cell"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_stdin_mode"}},
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_init_lock"}},
					[]any{alSym("m"), alSym("i64"), 0},
				},
				[]any{
					alSym("set!"),
					alSym("m"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 0},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("m"), 0}, []any{alSym("ret"), alSym("m")}},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("set!"),
					alSym("m"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("m"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
							[]any{alSym("src"), alSym("i64"), []any{alSym("call"), "rt_acr_dio_stat_fd", 0, alSym("st_i")}},
							[]any{
								alSym("fmt"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("src"), 0},
									-1,
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
										61440,
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("m"), 4},
						[]any{alSym("if"), []any{alSym("=="), alSym("fmt"), 49152}, []any{alSym("set!"), alSym("m"), 3}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("fmt"), 4096},
								[]any{alSym("=="), alSym("fmt"), 8192},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("sys"), alSym("fcntl"), 0, 3, 0}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("fl"), 0},
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2048}, 0},
									},
									[]any{alSym("set!"), alSym("m"), 2},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("nfd"),
												alSym("i64"),
												[]any{
													alSym("sys"),
													alSym("openat"),
													-100,
													[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_dio_stdin_path"}},
													526592,
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("nfd"), 0},
											[]any{alSym("set!"), alSym("m"), []any{alSym("or"), []any{alSym("shl"), alSym("nfd"), 8}, 2}},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("fmt"), 0},
								[]any{alSym("!="), alSym("fmt"), 49152},
								[]any{alSym("!="), alSym("fmt"), 4096},
								[]any{alSym("!="), alSym("fmt"), 8192},
							},
							[]any{alSym("set!"), alSym("m"), 1},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 0, alSym("m")},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{alSym("ret"), alSym("m")},
			},
		},
	}
}

// Emit byte reads, poisoning, and line extraction.
// local
func xaAcrDioPoolLines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_stdin_read1",
			[]any{[]any{alSym("bp"), alSym("i64")}, []any{alSym("job"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_acr_dio_stdin_mode"}},
					[]any{alSym("kind"), alSym("i64"), []any{alSym("and"), alSym("m"), 255}},
					[]any{alSym("fd"), alSym("i64"), []any{alSym("shr"), alSym("m"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kind"), 4},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_wait_fd", 0, 1, alSym("job")}, 0},
								[]any{alSym("ret"), -2},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("kind"), 3},
									[]any{alSym("sys"), alSym("recvfrom"), alSym("fd"), alSym("bp"), 1, 64, 0, 0},
									[]any{alSym("sys"), alSym("read"), alSym("fd"), alSym("bp"), 1},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -11},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_wait_fd", alSym("fd"), 1, alSym("job")}, 0},
									[]any{alSym("ret"), -2},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("if"), []any{alSym(">"), alSym("rc"), 0}, []any{alSym("ret"), 1}},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("ret"), 0}},
						[]any{alSym("ret"), -1},
					},
				},
				[]any{alSym("ret"), -1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_rl_poison",
			[]any{[]any{alSym("ctx"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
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
		[]any{
			alSym("routine"),
			"rt_acr_dio_fd_read_line",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("ctx"), alSym("i64")},
				[]any{alSym("sb_rem"), alSym("i64")},
				[]any{alSym("job"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">="), alSym("sb_rem"), 0},
					[]any{alSym("u>"), 65536, alSym("sb_rem")},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 2},
					[]any{alSym("ret")},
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
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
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
										[]any{
											alSym("set!"),
											alSym("lim"),
											[]any{alSym("call"), "rt_acr_dio_rl_lookahead", alSym("fd"), alSym("job")},
										},
										[]any{alSym("break")},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("cap"), 1}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("sb_rem"), 0},
											[]any{alSym("u>"), []any{alSym("+"), alSym("cap"), alSym("ncap")}, alSym("sb_rem")},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 2},
											[]any{alSym("ret")},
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
												[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
												[]any{alSym("ret")},
											},
										},
										[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("nbuf"), alSym("buf"), alSym("n")},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
										[]any{alSym("set!"), alSym("buf"), alSym("nbuf")},
										[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), alSym("n"), 4095}, 0},
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
							},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("got"), 0}, []any{alSym("break")}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("ctx"), 0},
										[]any{
											alSym("call"),
											"rt_acr_dio_stdin_read1",
											[]any{alSym("+"), alSym("buf"), alSym("n")},
											alSym("job"),
										},
										[]any{alSym("sys"), alSym("read"), alSym("fd"), []any{alSym("+"), alSym("buf"), alSym("n")}, 1},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), -2},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("got"), 0}, []any{alSym("break")}},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), -11},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_wait_fd", alSym("fd"), 1, alSym("job")}, 0},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("got"), 0}, []any{alSym("break")}},
									},
									[]any{alSym("continue")},
								},
							},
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
							[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
							[]any{alSym("call-void"), "rt_acr_dio_rl_poison", alSym("ctx")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 3},
							[]any{alSym("ret")},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("lim"), 4}, []any{alSym("set!"), alSym("got"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("got"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
							[]any{alSym("ret")},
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
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("buf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("n")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, alSym("cap")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80, 1},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				},
			},
		},
	}
}

// Emit the Darwin directory scan, which uses libSystem rather than getdents64.
// local
func xaAcrDioReaddirApple() any {
	return []any{
		alSym("apple"),
		[]any{
			alSym("let"),
			[]any{[]any{alSym("dirp"), alSym("i64"), []any{alSym("call-ext-raw"), "opendir", 0, alSym("cpath")}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("dirp"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cap"), alSym("i64"), 4096},
					[]any{alSym("out"), alSym("i64"), alSym("scratch")},
					[]any{alSym("is_mmap"), alSym("i64"), 0},
					[]any{alSym("used"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("out"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("out"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("out"), 0}, []any{alSym("u>"), alSym("out"), -4096}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-ext-raw-void"), "closedir", 0, alSym("dirp")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("set!"), alSym("is_mmap"), 1},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ent"), alSym("i64"), []any{alSym("call-ext-raw"), "readdir", 0, alSym("dirp")}}},
						[]any{alSym("if"), []any{alSym("=="), alSym("ent"), 0}, []any{alSym("break")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nlen"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("ent")}, 18},
									},
								},
								[]any{alSym("name_p"), alSym("i64"), []any{alSym("+"), alSym("ent"), 21}},
								[]any{alSym("skip"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("nlen"), 1},
									[]any{
										alSym("=="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 0},
										},
										46,
									},
								},
								[]any{alSym("set!"), alSym("skip"), 1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("nlen"), 2},
									[]any{
										alSym("=="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 0},
										},
										46,
									},
									[]any{
										alSym("=="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 1},
										},
										46,
									},
								},
								[]any{alSym("set!"), alSym("skip"), 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("skip"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("need"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("+"), alSym("used"), alSym("nlen")}, 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("need"), alSym("cap")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("cap"), 1}}},
											[]any{
												alSym("while"),
												[]any{alSym("u<"), alSym("ncap"), alSym("need")},
												[]any{alSym("set!"), alSym("ncap"), []any{alSym("shl"), alSym("ncap"), 1}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("ncap"), 268435456},
												[]any{
													alSym("progn"),
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("is_mmap"), 0},
														[]any{alSym("sys-void"), alSym("munmap"), alSym("out"), alSym("cap")},
													},
													[]any{alSym("call-ext-raw-void"), "closedir", 0, alSym("dirp")},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
													[]any{alSym("ret")},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("nout"),
														alSym("i64"),
														[]any{alSym("sys"), alSym("mmap"), 0, alSym("ncap"), 3, 34, -1, 0},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("<="), alSym("nout"), 0},
														[]any{alSym("u>"), alSym("nout"), -4096},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("is_mmap"), 0},
															[]any{alSym("sys-void"), alSym("munmap"), alSym("out"), alSym("cap")},
														},
														[]any{alSym("call-ext-raw-void"), "closedir", 0, alSym("dirp")},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
														[]any{alSym("ret")},
													},
												},
												[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("nout"), alSym("out"), alSym("used")},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("is_mmap"), 0},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("out"), alSym("cap")},
												},
												[]any{alSym("set!"), alSym("out"), alSym("nout")},
												[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
												[]any{alSym("set!"), alSym("is_mmap"), 1},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("nlen"), 0},
										[]any{
											alSym("call-void"),
											"rt_acr_dio_memcpy",
											[]any{alSym("+"), alSym("out"), alSym("used")},
											alSym("name_p"),
											alSym("nlen"),
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("out"), []any{alSym("+"), alSym("used"), alSym("nlen")}},
										},
										0,
										[]any{alSym("trunc"), alSym("i8"), 0},
									},
									[]any{alSym("set!"), alSym("used"), alSym("need")},
								},
							},
						},
					},
				},
				[]any{alSym("call-ext-raw-void"), "closedir", 0, alSym("dirp")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("out")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("used")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("job")},
					72,
					[]any{alSym("if"), []any{alSym("!="), alSym("is_mmap"), 0}, alSym("cap"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
	}
}

// Emit the getdents64 directory scan for the portable branch.
// local
func xaAcrDioReaddirPortable() any {
	return []any{alSym("portable"), []any{alSym("let*"), []any{
		[]any{
			alSym("oflags"),
			alSym("i64"),
			[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 540672, 589824},
		},
		[]any{
			alSym("fd"),
			alSym("i64"),
			[]any{alSym("sys"), alSym("openat"), -100, alSym("cpath"), alSym("oflags"), 0},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("<"), alSym("fd"), 0},
		[]any{
			alSym("progn"),
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
			[]any{alSym("ret")},
		},
	}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("dbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
			[]any{alSym("cap"), alSym("i64"), 4096},
			[]any{alSym("out"), alSym("i64"), alSym("scratch")},
			[]any{alSym("is_mmap"), alSym("i64"), 0},
			[]any{alSym("used"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("out"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("set!"),
					alSym("out"),
					[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("out"), 0}, []any{alSym("u>"), alSym("out"), -4096}},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("set!"), alSym("is_mmap"), 1},
			},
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
						[]any{alSym("sys"), alSym("getdents64"), alSym("fd"), alSym("dbuf"), 4096},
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
								[]any{alSym("ent"), alSym("i64"), []any{alSym("+"), alSym("dbuf"), alSym("pos")}},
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
										[]any{[]any{alSym("nlen"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{
												alSym("!="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, alSym("nlen")},
												},
												0,
											},
											[]any{alSym("set!"), alSym("nlen"), []any{alSym("+"), alSym("nlen"), 1}},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("need"),
													alSym("i64"),
													[]any{alSym("+"), []any{alSym("+"), alSym("used"), alSym("nlen")}, 1},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("need"), alSym("cap")},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("cap"), 1}}},
													[]any{
														alSym("while"),
														[]any{alSym("u<"), alSym("ncap"), alSym("need")},
														[]any{alSym("set!"), alSym("ncap"), []any{alSym("shl"), alSym("ncap"), 1}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("u>"), alSym("ncap"), 268435456},
														[]any{
															alSym("progn"),
															[]any{alSym("if"), []any{alSym("!="), alSym("is_mmap"), 0}, []any{alSym("sys-void"), alSym("munmap"), alSym("out"), alSym("cap")}},
															[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
															[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
															[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
															[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
															[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
															[]any{alSym("ret")},
														},
													},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("nout"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, alSym("ncap"), 3, 34, -1, 0}}},
														[]any{
															alSym("if"),
															[]any{alSym("or"), []any{alSym("<="), alSym("nout"), 0}, []any{alSym("u>"), alSym("nout"), -4096}},
															[]any{alSym("progn"), []any{alSym("if"), []any{alSym("!="), alSym("is_mmap"), 0}, []any{alSym("sys-void"), alSym("munmap"), alSym("out"), alSym("cap")}}, []any{alSym("sys-void"), alSym("close"), alSym("fd")}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1}, []any{alSym("ret")}},
														},
														[]any{alSym("call-void"), "rt_acr_dio_memcpy", alSym("nout"), alSym("out"), alSym("used")},
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("is_mmap"), 0},
															[]any{alSym("sys-void"), alSym("munmap"), alSym("out"), alSym("cap")},
														},
														[]any{alSym("set!"), alSym("out"), alSym("nout")},
														[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
														[]any{alSym("set!"), alSym("is_mmap"), 1},
													},
												},
											},
										},
										[]any{
											alSym("call-void"),
											"rt_acr_dio_memcpy",
											[]any{alSym("+"), alSym("out"), alSym("used")},
											alSym("name_p"),
											[]any{alSym("+"), alSym("nlen"), 1},
										},
										[]any{
											alSym("set!"),
											alSym("used"),
											[]any{alSym("+"), []any{alSym("+"), alSym("used"), alSym("nlen")}, 1},
										},
									},
								},
							},
						},
					},
				},
			},
		},
		[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("out")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("used")},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("job")},
			72,
			[]any{alSym("if"), []any{alSym("!="), alSym("is_mmap"), 0}, alSym("cap"), 0},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
	}}}
}

// Emit the directory job with both target branches in the original impl.
// local
func xaAcrDioPoolReaddir() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_dio_exec_readdir", alList(alList(alSym("cpath"), alSym("i64")), alList(alSym("scratch"), alSym("i64")), alList(alSym("job"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("impl"), alUnquote(xaAcrDioReaddirApple()), alUnquote(xaAcrDioReaddirPortable())))))
}

// Emit cleanup for macOS image-activation failure.
// local
func xaAcrDioPoolExecFailure() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_exec_fail_job",
			[]any{
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("cmd0"), alSym("i64")},
				[]any{alSym("in_rd"), alSym("i64")},
				[]any{alSym("in_wr"), alSym("i64")},
				[]any{alSym("out_rd"), alSym("i64")},
				[]any{alSym("out_wr"), alSym("i64")},
				[]any{alSym("err_rd"), alSym("i64")},
				[]any{alSym("err_wr"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("sys-void"), alSym("close"), alSym("in_rd")},
			[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
			[]any{alSym("sys-void"), alSym("close"), alSym("out_rd")},
			[]any{alSym("sys-void"), alSym("close"), alSym("out_wr")},
			[]any{alSym("sys-void"), alSym("close"), alSym("err_rd")},
			[]any{alSym("sys-void"), alSym("close"), alSym("err_wr")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ob"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", 65536, 0}},
					[]any{alSym("eb"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", 65536, 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("ob"), 0}, []any{alSym("<="), alSym("eb"), 0}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("ob"), 0},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("ob"), 65536},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("eb"), 0},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("eb"), 65536},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("el"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_exec_fail_text", alSym("eb"), 65536, alSym("cmd0")},
						},
						[]any{alSym("jp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("job")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 56, 127},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 64, alSym("ob")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 72, 0},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 80, 65536},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 96, alSym("eb")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 104, alSym("el")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 112, 65536},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 88, 0},
				},
			},
		},
	}
}

// Emit the parent-side pipe polling, result collection, and child reaping.
// local
func xaAcrDioExecCapture() any {
	return []any{alSym("let"), []any{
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
		[]any{alSym("blocked"), alSym("i64"), 0},
		[]any{alSym("scnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_slow"}},
		[]any{alSym("pfd"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
		[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
		[]any{alSym("wst"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
	}, []any{
		alSym("if"),
		[]any{alSym(">"), alSym("sin_len"), 0},
		[]any{
			alSym("progn"),
			[]any{alSym("sys-void"), alSym("fcntl"), alSym("in_wr"), 4, 2048},
			[]any{alSym("set!"), alSym("in_open"), 1},
		},
		[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
	}, []any{alSym("if"), []any{
		alSym("or"),
		[]any{alSym("<="), alSym("out_buf"), 0},
		[]any{alSym("<="), alSym("err_buf"), 0},
	}, []any{alSym("set!"), alSym("grow_rc"), -1}, []any{
		alSym("while"),
		[]any{
			alSym("!="),
			[]any{alSym("or"), []any{alSym("or"), alSym("out_open"), alSym("err_open")}, alSym("in_open")},
			0,
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
			[]any{alSym("break")},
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
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 20000000},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("prc"),
					alSym("i64"),
					[]any{alSym("sys"), alSym("ppoll"), alSym("pfd"), 3, alSym("ts"), 0, 8},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym("continue")}},
			[]any{alSym("if"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("break")}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("prc"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("blocked"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("blocked"), 1},
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, 1},
						},
					},
					[]any{alSym("call-void"), "rt_acr_dio_blocked_maybe_grow"},
					[]any{alSym("continue")},
				},
			},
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
										[]any{alSym("+"), alSym("in_buf"), alSym("sin_off")},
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
										"rt_acr_dio_grow_buf",
										alSym("out_buf"),
										alSym("out_used"),
										alSym("out_cap"),
										alSym("err_cap"),
										alSym("sb_rem"),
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
										"rt_acr_dio_grow_buf",
										alSym("err_buf"),
										alSym("err_used"),
										alSym("err_cap"),
										alSym("out_cap"),
										alSym("sb_rem"),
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
	}}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("blocked"), 0},
		[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("in_open"), 0},
		[]any{alSym("sys-void"), alSym("close"), alSym("in_wr")},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("out_open"), 0},
		[]any{alSym("sys-void"), alSym("close"), alSym("out_rd")},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("err_open"), 0},
		[]any{alSym("sys-void"), alSym("close"), alSym("err_rd")},
	}, []any{
		alSym("if"),
		[]any{alSym("<"), alSym("grow_rc"), 0},
		[]any{
			alSym("progn"),
			[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
			[]any{alSym("call"), "rt_acr_dio_reap_child", alSym("job"), alSym("pid"), alSym("wst"), -1},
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
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("job")},
				88,
				[]any{alSym("if"), []any{alSym("=="), alSym("grow_rc"), -2}, 2, 1},
			},
			[]any{alSym("ret")},
		},
	}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wst")}, 0, 0}, []any{alSym("call"), "rt_acr_dio_reap_child", alSym("job"), alSym("pid"), alSym("wst"), -1}, []any{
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
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("code")},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("job")},
			64,
			alSym("out_buf"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("job")},
			72,
			alSym("out_used"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("job")},
			80,
			alSym("out_cap"),
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("job")},
			96,
			alSym("err_buf"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("job")},
			104,
			alSym("err_used"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("job")},
			112,
			alSym("err_cap"),
		},
	}}
}

// Emit the sys-exec worker path with capture in the original parent scope.
// local
func xaAcrDioPoolExec() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_dio_exec_sys_exec", alList(alList(alSym("job"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("let*"), alList(alList(alSym("av_buf"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 24)), alList(alSym("in_buf"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 32)), alList(alSym("sin_len"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 40)), alList(alSym("sb_rem"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 48)), alList(alSym("p1"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 8))), alList(alSym("p2"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 8))), alList(alSym("p3"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 8))), alList(alSym("r1"), alSym("i64"), alList(alSym("sys"), alSym("pipe2"), alSym("p1"), 524288))), alList(alSym("if"), alList(alSym("<"), alSym("r1"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 88, 1), alList(alSym("ret")))), alList(alSym("let"), alList(alList(alSym("r2"), alSym("i64"), alList(alSym("sys"), alSym("pipe2"), alSym("p2"), 524288))), alList(alSym("if"), alList(alSym("<"), alSym("r2"), 0), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p1")), 0))), alList(alSym("sys-void"), alSym("close"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p1")), 4))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 88, 1), alList(alSym("ret"))))), alList(alSym("let"), alList(alList(alSym("r3"), alSym("i64"), alList(alSym("sys"), alSym("pipe2"), alSym("p3"), 524288))), alList(alSym("if"), alList(alSym("<"), alSym("r3"), 0), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p1")), 0))), alList(alSym("sys-void"), alSym("close"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p1")), 4))), alList(alSym("sys-void"), alSym("close"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p2")), 0))), alList(alSym("sys-void"), alSym("close"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p2")), 4))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 88, 1), alList(alSym("ret"))))), alList(alSym("let*"), alList(alList(alSym("in_rd"), alSym("i64"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p1")), 0))), alList(alSym("in_wr"), alSym("i64"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p1")), 4))), alList(alSym("out_rd"), alSym("i64"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p2")), 0))), alList(alSym("out_wr"), alSym("i64"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p2")), 4))), alList(alSym("err_rd"), alSym("i64"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p3")), 0))), alList(alSym("err_wr"), alSym("i64"), alList(alSym("sext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("p3")), 4))), alList(alSym("pid"), alSym("i64"), alList(alSym("sys"), alSym("clone"), 17, 0, 0, 0, 0))), alList(alSym("impl"), alList(alSym("darwin"), alList(alSym("let"), alList(alList(alSym("cmd0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("av_buf")), 0))), alList(alSym("set!"), alSym("pid"), alList(alSym("call"), "rt_pal_spawn_exec_search", alSym("cmd0"), alSym("av_buf"), 0, alSym("in_rd"), alSym("out_wr"), alSym("err_wr"))), alList(alSym("if"), alList(alSym("!="), alList(alSym("call"), "rt_w1s_exec_fail_p", alSym("pid")), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_dio_exec_fail_job", alSym("job"), alSym("cmd0"), alSym("in_rd"), alSym("in_wr"), alSym("out_rd"), alSym("out_wr"), alSym("err_rd"), alSym("err_wr")), alList(alSym("ret")))))), alList(alSym("portable"))), alList(alSym("if"), alList(alSym("<"), alSym("pid"), 0), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alSym("in_rd")), alList(alSym("sys-void"), alSym("close"), alSym("in_wr")), alList(alSym("sys-void"), alSym("close"), alSym("out_rd")), alList(alSym("sys-void"), alSym("close"), alSym("out_wr")), alList(alSym("sys-void"), alSym("close"), alSym("err_rd")), alList(alSym("sys-void"), alSym("close"), alSym("err_wr")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 88, 1), alList(alSym("ret")))), alList(alSym("if"), alList(alSym("=="), alSym("pid"), 0), alList(alSym("let"), alList(alList(alSym("cmd0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("av_buf")), 0)), alList(alSym("envp"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_cli_envp")), 0)), alList(alSym("pbuf"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 512)))), alList(alSym("call-void"), "rt_w1s_sig_dfl_child"), alList(alSym("if"), alList(alSym("!="), alSym("in_rd"), 0), alList(alSym("sys-void"), alSym("dup3"), alSym("in_rd"), 0, 0), alList(alSym("sys-void"), alSym("fcntl"), 0, 2, 0)), alList(alSym("if"), alList(alSym("!="), alSym("out_wr"), 1), alList(alSym("sys-void"), alSym("dup3"), alSym("out_wr"), 1, 0), alList(alSym("sys-void"), alSym("fcntl"), 1, 2, 0)), alList(alSym("if"), alList(alSym("!="), alSym("err_wr"), 2), alList(alSym("sys-void"), alSym("dup3"), alSym("err_wr"), 2, 0), alList(alSym("sys-void"), alSym("fcntl"), 2, 2, 0)), alList(alSym("call-void"), "rt_w1s_close_gt2", alSym("in_rd")), alList(alSym("call-void"), "rt_w1s_close_gt2", alSym("in_wr")), alList(alSym("call-void"), "rt_w1s_close_gt2", alSym("out_rd")), alList(alSym("call-void"), "rt_w1s_close_gt2", alSym("out_wr")), alList(alSym("call-void"), "rt_w1s_close_gt2", alSym("err_rd")), alList(alSym("call-void"), "rt_w1s_close_gt2", alSym("err_wr")), alList(alSym("let"), alList(alList(alSym("has_slash"), alSym("i64"), 0), alList(alSym("clen"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("and"), alList(alSym("<"), alSym("clen"), 480), alList(alSym("!="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alList(alSym("i64->ptr"), alSym("cmd0")), alSym("clen"))), 0)), alList(alSym("if"), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alList(alSym("i64->ptr"), alSym("cmd0")), alSym("clen"))), 47), alList(alSym("set!"), alSym("has_slash"), 1)), alList(alSym("set!"), alSym("clen"), alList(alSym("+"), alSym("clen"), 1))), alList(alSym("if"), alList(alSym("!="), alSym("has_slash"), 0), alList(alSym("sys-void"), alSym("execve"), alSym("cmd0"), alSym("av_buf"), alSym("envp")), alList(alSym("if"), alList(alSym(">"), alSym("clen"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_w1s_exec_try_pfx", alList(alSym("data"), "acr_d_dio_usrbin"), alSym("cmd0"), alSym("pbuf"), alSym("av_buf"), alSym("envp")), alList(alSym("call-void"), "rt_w1s_exec_try_pfx", alList(alSym("data"), "acr_d_dio_bin"), alSym("cmd0"), alSym("pbuf"), alSym("av_buf"), alSym("envp")), alList(alSym("call-void"), "rt_w1s_exec_try_pfx", alList(alSym("data"), "acr_d_dio_usrlocbin"), alSym("cmd0"), alSym("pbuf"), alSym("av_buf"), alSym("envp"))))), alList(alSym("call-void"), "rt_write_cstr", 2, alList(alSym("data"), "acr_d_dio_sexec_pre")), alList(alSym("call-void"), "rt_write_all", 2, alSym("cmd0"), alSym("clen")), alList(alSym("if"), alList(alSym("!="), alSym("has_slash"), 0), alList(alSym("call-void"), "rt_write_cstr", 2, alList(alSym("data"), "acr_d_dio_sexec_post2")), alList(alSym("call-void"), "rt_write_cstr", 2, alList(alSym("data"), "acr_d_dio_sexec_post"))), alList(alSym("call-void"), "rt_write_cstr", 2, alList(alSym("data"), "acr_d_dio_nl")), alList(alSym("sys-void"), alSym("exit_group"), 127)))), alList(alSym("call"), "rt_acr_dio_publish_child", alSym("job"), alSym("pid")), alList(alSym("sys-void"), alSym("close"), alSym("in_rd")), alList(alSym("sys-void"), alSym("close"), alSym("out_wr")), alList(alSym("sys-void"), alSym("close"), alSym("err_wr")), alUnquote(xaAcrDioExecCapture()))))))
}

// Emit child PID publication, cancellation checks, and reaping.
// local
func xaAcrDioPoolChildState() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_publish_child",
			[]any{[]any{alSym("job"), alSym("i64")}, []any{alSym("pid"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 8},
					},
					[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("act"), 64}},
					[]any{alSym("marked"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("job")},
					120,
					alSym("pid"),
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
						2,
					},
					[]any{alSym("set!"), alSym("marked"), 1},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("marked"), 0},
					[]any{alSym("sys-void"), alSym("kill"), alSym("pid"), 9},
				},
				[]any{alSym("ret"), alSym("marked")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_cancelled",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("act"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
							2,
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_unpublish_child",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 120, -1},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("act"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("act"), 64}}},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_reap_child",
			[]any{
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("pid"), alSym("i64")},
				[]any{alSym("wst"), alSym("i64")},
				[]any{alSym("slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("si"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
					[]any{alSym("wrc"), alSym("i64"), 0},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("apple"),
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("si")},
							0,
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("si")},
							12,
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nh"),
									alSym("i64"),
									[]any{alSym("call"), "rt_pal_waitid_exited_nowait_nohang", alSym("pid"), alSym("si")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("nh"), -4},
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("nh"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("si")}, 12},
											[]any{alSym("trunc"), alSym("i32"), 0},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("scnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_slow"}}},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, 1},
									[]any{alSym("call-void"), "rt_acr_dio_blocked_maybe_grow"},
									[]any{
										alSym("while"),
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_pal_waitid_exited_nowait", alSym("pid"), alSym("si")},
											-4,
										},
										[]any{alSym("set!"), alSym("pid"), alSym("pid")},
									},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
								},
							},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("si")},
							0,
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nh"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("waitid"), 1, alSym("pid"), alSym("si"), 16777221, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("nh"), -4},
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("nh"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("si")}, 0},
											[]any{alSym("trunc"), alSym("i32"), 0},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("scnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_slow"}}},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, 1},
									[]any{alSym("call-void"), "rt_acr_dio_blocked_maybe_grow"},
									[]any{
										alSym("while"),
										[]any{
											alSym("=="),
											[]any{alSym("sys"), alSym("waitid"), 1, alSym("pid"), alSym("si"), 16777220, 0},
											-4,
										},
										[]any{alSym("set!"), alSym("pid"), alSym("pid")},
									},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_acr_dio_unpublish_child", alSym("job")},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("slot"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ref_addr"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_dio_proc_refs"},
									[]any{alSym("shl"), alSym("slot"), 3},
								},
							},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 1000000},
						[]any{
							alSym("while"),
							[]any{
								alSym(">"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ref_addr")}, 0},
								0,
							},
							[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("set!"),
						alSym("wrc"),
						[]any{alSym("sys"), alSym("wait4"), alSym("pid"), alSym("wst"), 0, 0},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("wrc"), -4}, []any{alSym("break")}},
				},
				[]any{alSym("ret"), alSym("wrc")},
			},
		},
	}
}

// Emit the worker-side proc-spawn operation.
// local
func xaAcrDioPoolProcSpawn() any {
	return []any{[]any{alSym("routine"), "rt_acr_dio_exec_proc_spawn", []any{[]any{alSym("job"), alSym("i64")}}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let"), []any{
		[]any{
			alSym("av_buf"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24},
		},
		[]any{alSym("slot_idx"), alSym("i64"), -1},
		[]any{alSym("handle_i"), alSym("i64"), 0},
		[]any{alSym("tab"), alSym("i64"), []any{alSym("sym-addr"), "rt_proc_tab"}},
	}, []any{alSym("call-void"), "rt_w1s_proc_lock"}, []any{
		alSym("let"),
		[]any{[]any{alSym("i"), alSym("i64"), 0}},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("i"), 64},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 5}}},
						0,
					},
					0,
				},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("slot_idx"), alSym("i")},
					[]any{alSym("break")},
				},
			},
			[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("<"), alSym("slot_idx"), 0},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 4},
			[]any{alSym("ret")},
		},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("gp"),
				alSym("ptr"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_proc_generation"}},
			},
			[]any{alSym("gen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("gp"), 0}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("u>="), alSym("gen"), 281474976710655},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 4},
				[]any{alSym("ret")},
			},
		},
		[]any{alSym("set!"), alSym("gen"), []any{alSym("+"), alSym("gen"), 1}},
		[]any{alSym("store"), alSym("i64"), alSym("gp"), 0, alSym("gen")},
		[]any{
			alSym("set!"),
			alSym("handle_i"),
			[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 6}, alSym("slot_idx")},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("sp"),
					alSym("ptr"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("slot_idx"), 5}},
					},
				},
			},
			[]any{alSym("store"), alSym("i64"), alSym("sp"), 0, -1},
			[]any{alSym("store"), alSym("i64"), alSym("sp"), 8, 0},
			[]any{alSym("store"), alSym("i64"), alSym("sp"), 16, -1},
			[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, -1},
		},
	}, []any{alSym("call-void"), "rt_w1s_proc_unlock"}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("p_in"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("p_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("r1"), alSym("i64"), []any{alSym("sys"), alSym("pipe2"), alSym("p_in"), 524288}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("r1"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w1s_proc_lock"},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("slot_idx"), 5}},
					},
					0,
					0,
				},
				[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("r2"), alSym("i64"), []any{alSym("sys"), alSym("pipe2"), alSym("p_out"), 524288}}},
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
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p_in")}, 0},
						},
					},
					[]any{
						alSym("sys-void"),
						alSym("close"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p_in")}, 4},
						},
					},
					[]any{alSym("call-void"), "rt_w1s_proc_lock"},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("slot_idx"), 5}},
						},
						0,
						0,
					},
					[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("in_rd"),
					alSym("i64"),
					[]any{
						alSym("sext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p_in")}, 0},
					},
				},
				[]any{
					alSym("in_wr"),
					alSym("i64"),
					[]any{
						alSym("sext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p_in")}, 4},
					},
				},
				[]any{
					alSym("out_rd"),
					alSym("i64"),
					[]any{
						alSym("sext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p_out")}, 0},
					},
				},
				[]any{
					alSym("out_wr"),
					alSym("i64"),
					[]any{
						alSym("sext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p_out")}, 4},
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
							0,
							alSym("in_rd"),
							alSym("out_wr"),
							-1,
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
					[]any{alSym("call-void"), "rt_w1s_proc_lock"},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("slot_idx"), 5}},
						},
						0,
						0,
					},
					[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
					[]any{alSym("ret")},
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
						[]any{alSym("sys-void"), alSym("dup3"), alSym("in_rd"), 0, 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("out_wr"), 1},
						[]any{alSym("sys-void"), alSym("fcntl"), 1, 2, 0},
						[]any{alSym("sys-void"), alSym("dup3"), alSym("out_wr"), 1, 0},
					},
					[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("in_rd")},
					[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("in_wr")},
					[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("out_rd")},
					[]any{alSym("call-void"), "rt_w1s_close_gt2", alSym("out_wr")},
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
										[]any{alSym("data"), "acr_d_dio_usrbin"},
										alSym("cmd0"),
										alSym("pbuf"),
										alSym("av_buf"),
										alSym("envp"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1s_exec_try_pfx",
										[]any{alSym("data"), "acr_d_dio_bin"},
										alSym("cmd0"),
										alSym("pbuf"),
										alSym("av_buf"),
										alSym("envp"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1s_exec_try_pfx",
										[]any{alSym("data"), "acr_d_dio_usrlocbin"},
										alSym("cmd0"),
										alSym("pbuf"),
										alSym("av_buf"),
										alSym("envp"),
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "acr_d_dio_pspawn_pre"}},
						[]any{alSym("call-void"), "rt_write_all", 2, alSym("cmd0"), alSym("clen")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("has_slash"), 0},
							[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "acr_d_dio_sexec_post2"}},
							[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "acr_d_dio_sexec_post"}},
						},
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "acr_d_dio_nl"}},
						[]any{alSym("sys-void"), alSym("exit_group"), 127},
					},
				},
			},
			[]any{alSym("sys-void"), alSym("close"), alSym("in_rd")},
			[]any{alSym("sys-void"), alSym("close"), alSym("out_wr")},
			[]any{alSym("sys-void"), alSym("fcntl"), alSym("in_wr"), 4, 2048},
			[]any{alSym("sys-void"), alSym("fcntl"), alSym("out_rd"), 4, 2048},
			[]any{alSym("call-void"), "rt_w1s_proc_lock"},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("slot_idx"), 5}},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("sp"), 8, alSym("pid")},
				[]any{alSym("store"), alSym("i64"), alSym("sp"), 16, alSym("in_wr")},
				[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, alSym("out_rd")},
				[]any{alSym("store"), alSym("i64"), alSym("sp"), 0, alSym("handle_i")},
				[]any{
					alSym("xadd"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{
							alSym("+"),
							[]any{alSym("sym-addr"), "acr_dio_proc_refs"},
							[]any{alSym("shl"), alSym("slot_idx"), 3},
						},
					},
					0,
					1,
				},
			},
			[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
			[]any{alSym("call"), "rt_acr_dio_publish_child", alSym("job"), alSym("pid")},
			[]any{alSym("call-void"), "rt_acr_dio_unpublish_child", alSym("job")},
			[]any{
				alSym("xadd"),
				alSym("i64"),
				[]any{
					alSym("i64->ptr"),
					[]any{
						alSym("+"),
						[]any{alSym("sym-addr"), "acr_dio_proc_refs"},
						[]any{alSym("shl"), alSym("slot_idx"), 3},
					},
				},
				0,
				-1,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("job")},
				56,
				alSym("handle_i"),
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_dio_cancel_proc", alSym("job"), alSym("handle_i")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 6},
				},
			},
		},
	}}}}
}

// Emit worker operations that read and write subprocess pipes.
// local
func xaAcrDioPoolProcPipes() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_exec_proc_write",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24},
					},
					[]any{
						alSym("dbuf"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
					},
					[]any{alSym("slot"), alSym("i64"), []any{alSym("and"), alSym("hi"), 63}},
					[]any{
						alSym("sp_i"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("sym-addr"), "rt_proc_tab"},
							[]any{alSym("shl"), alSym("slot"), 5},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("dlen"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_proc_lock"},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 0},
								alSym("hi"),
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 5},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("old_fd"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 16},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 16, -1},
							[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("old_fd"), 0},
								[]any{alSym("sys-void"), alSym("close"), alSym("old_fd")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_proc_lock"},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 0},
						alSym("hi"),
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 5},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fd"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 16},
						},
						[]any{
							alSym("pid"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("dupfd"), alSym("i64"), []any{alSym("sys"), alSym("fcntl"), alSym("fd"), 1030, 0}}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("dupfd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_dio_proc_refs"},
									[]any{alSym("shl"), alSym("slot"), 3},
								},
							},
							0,
							1,
						},
						[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
						[]any{alSym("call"), "rt_acr_dio_publish_child", alSym("job"), alSym("pid")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_acr_dio_write_all",
										alSym("dupfd"),
										alSym("dbuf"),
										alSym("dlen"),
										alSym("job"),
									},
								},
							},
							[]any{alSym("sys-void"), alSym("close"), alSym("dupfd")},
							[]any{alSym("call-void"), "rt_acr_dio_unpublish_child", alSym("job")},
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("sym-addr"), "acr_dio_proc_refs"},
										[]any{alSym("shl"), alSym("slot"), 3},
									},
								},
								0,
								-1,
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("job")},
								88,
								[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, 1, 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_acr_dio_cancel_proc", alSym("job"), alSym("hi")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 6},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_exec_proc_read_line",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24},
					},
					[]any{
						alSym("sb_rem"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
					},
					[]any{alSym("slot"), alSym("i64"), []any{alSym("and"), alSym("hi"), 63}},
					[]any{
						alSym("sp_i"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("sym-addr"), "rt_proc_tab"},
							[]any{alSym("shl"), alSym("slot"), 5},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_proc_lock"},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 0},
						alSym("hi"),
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 5},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fd"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 24},
						},
						[]any{
							alSym("pid"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("shr"), alSym("fd"), 32}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 3},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("dupfd"), alSym("i64"), []any{alSym("sys"), alSym("fcntl"), alSym("fd"), 1030, 0}}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("dupfd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_dio_proc_refs"},
									[]any{alSym("shl"), alSym("slot"), 3},
								},
							},
							0,
							1,
						},
						[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
						[]any{alSym("call"), "rt_acr_dio_publish_child", alSym("job"), alSym("pid")},
						[]any{
							alSym("call-void"),
							"rt_acr_dio_fd_read_line",
							alSym("dupfd"),
							alSym("hi"),
							alSym("sb_rem"),
							alSym("job"),
						},
						[]any{alSym("sys-void"), alSym("close"), alSym("dupfd")},
						[]any{alSym("call-void"), "rt_acr_dio_unpublish_child", alSym("job")},
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_dio_proc_refs"},
									[]any{alSym("shl"), alSym("slot"), 3},
								},
							},
							0,
							-1,
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
										0,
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
												alSym("rcap"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym("!="), alSym("rbuf"), 0}, []any{alSym(">"), alSym("rcap"), 0}},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("rbuf"), alSym("rcap")},
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80, 0},
								[]any{alSym("call-void"), "rt_acr_dio_cancel_proc", alSym("job"), alSym("hi")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 6},
							},
						},
					},
				},
			},
		},
	}
}

// Emit shared write helpers, termination, and the proc-wait operation.
// local
func xaAcrDioPoolProcWait() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_write_nonblock",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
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
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -11}, []any{alSym("ret"), 1, alSym("off")}},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), -1, alSym("off")}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), 0, alSym("off")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_write_all",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("job"), alSym("i64")},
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
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
						[]any{alSym("ret"), -1},
					},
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
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -11},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_wait_fd", alSym("fd"), 4, alSym("job")}, 0},
									[]any{alSym("ret"), -1},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), -1}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_cancel_proc",
			[]any{[]any{alSym("job"), alSym("i64")}, []any{alSym("hi"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24},
					},
					[]any{
						alSym("r0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
					},
					[]any{
						alSym("e0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("hi")},
				[]any{alSym("call-void"), "rt_acr_dio_exec_proc_wait", alSym("job")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("a0")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("r0")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, alSym("e0")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_exec_proc_wait",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24},
					},
					[]any{alSym("slot"), alSym("i64"), []any{alSym("and"), alSym("hi"), 63}},
					[]any{
						alSym("sp_i"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("sym-addr"), "rt_proc_tab"},
							[]any{alSym("shl"), alSym("slot"), 5},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_proc_lock"},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 0},
						alSym("hi"),
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 5},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("pid"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 8},
						},
						[]any{
							alSym("in_w"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 16},
						},
						[]any{
							alSym("out_raw"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 24},
						},
						[]any{
							alSym("out_r"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("out_raw"), 0},
								-1,
								[]any{alSym("and"), alSym("out_raw"), 2147483647},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 0, -1},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 8, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 16, -1},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 24, -1},
					[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
					[]any{alSym("call"), "rt_acr_dio_publish_child", alSym("job"), alSym("pid")},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("in_w"), 0},
						[]any{alSym("sys-void"), alSym("close"), alSym("in_w")},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("out_r"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("dbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2048}}}},
							[]any{
								alSym("while"),
								[]any{alSym("=="), 1, 1},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
									[]any{alSym("break")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rc"),
											alSym("i64"),
											[]any{alSym("sys"), alSym("read"), alSym("out_r"), alSym("dbuf"), 2048},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), -11},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_acr_dio_wait_fd", alSym("out_r"), 1, alSym("job")},
													0,
												},
												[]any{alSym("break")},
											},
											[]any{alSym("continue")},
										},
									},
									[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("break")}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("wst"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{alSym("wrc"), alSym("i64"), 0},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wst")}, 0, 0},
						[]any{
							alSym("set!"),
							alSym("wrc"),
							[]any{
								alSym("call"),
								"rt_acr_dio_reap_child",
								alSym("job"),
								alSym("pid"),
								alSym("wst"),
								alSym("slot"),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("out_r"), 0},
							[]any{alSym("sys-void"), alSym("close"), alSym("out_r")},
						},
						[]any{alSym("call-void"), "rt_w1s_proc_lock"},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_i")}, 0, 0},
						[]any{alSym("call-void"), "rt_w1s_proc_unlock"},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("wrc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
								[]any{alSym("ret")},
							},
						},
						[]any{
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
										[]any{alSym("+"), 128, alSym("sig")},
									},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("code")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
						},
					},
				},
			},
		},
	}
}

// Emit slow-lane stream writes and cooperative queue yielding.
// local
func xaAcrDioPoolWriteSlow() any {
	return []any{[]any{alSym("routine"), "rt_acr_dio_exec_write_slow", []any{[]any{alSym("job"), alSym("i64")}}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("fd"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24},
			},
			[]any{
				alSym("buf"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
			},
			[]any{
				alSym("n"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
			},
			[]any{
				alSym("mflags"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48},
			},
			[]any{
				alSym("cpath"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 96},
			},
			[]any{
				alSym("oflags"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 104},
			},
			[]any{alSym("mode"), alSym("i64"), []any{alSym("and"), alSym("mflags"), 4095}},
			[]any{alSym("scnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_slow"}},
			[]any{alSym("qcnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_queued"}},
			[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
			[]any{alSym("pfd"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("blocked"), alSym("i64"), 0},
			[]any{alSym("off"), alSym("i64"), 0},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("fd"), 0},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("blocked"), 0},
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ofd"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("openat"), -100, alSym("cpath"), alSym("oflags"), alSym("mode")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("ofd"), 0},
					[]any{alSym("progn"), []any{alSym("set!"), alSym("fd"), alSym("ofd")}, []any{alSym("break")}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("ofd"), -4}, []any{alSym("continue")}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("ofd"), -6},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("blocked"), 0},
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("blocked"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("blocked"), 1},
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, 1},
					},
				},
				[]any{alSym("call-void"), "rt_acr_dio_blocked_maybe_grow"},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 20000000},
				[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("blocked"), 0},
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym(">"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qcnt")}, 0},
						0,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ofd2"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("openat"), -100, alSym("cpath"), alSym("oflags"), alSym("mode")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("ofd2"), 0},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("fd"), alSym("ofd2")}, []any{alSym("break")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("ofd2"), -6},
								[]any{alSym("!="), alSym("ofd2"), -4},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("blocked"), 0},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("blocked"), 0},
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, -1},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 8},
						[]any{alSym("ret")},
					},
				},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("off"), alSym("n")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("blocked"), 0},
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
					[]any{alSym("ret")},
				},
			},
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
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("rc"), -11},
					[]any{
						alSym("progn"),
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
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 20000000},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("prc"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("ppoll"), alSym("pfd"), 1, alSym("ts"), 0, 8},
								},
							},
							[]any{alSym("if"), []any{alSym(">"), alSym("prc"), 0}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("prc"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("blocked"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("blocked"), 1},
											[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, 1},
										},
									},
									[]any{alSym("call-void"), "rt_acr_dio_blocked_maybe_grow"},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("blocked"), 0},
												[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
											},
											[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
											[]any{alSym("ret")},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym(">"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qcnt")}, 0},
											0,
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("blocked"), 0},
												[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("fd")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("off")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 8},
											[]any{alSym("ret")},
										},
									},
								},
							},
							[]any{alSym("continue")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("rc"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("blocked"), 0},
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
						},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("blocked"), 0},
			[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), alSym("mflags"), 65536}, 0},
			[]any{alSym("sys-void"), alSym("fchmod"), alSym("fd"), alSym("mode")},
		},
		[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
	}}}
}

// Emit dispatch for regular-file reads and their stream handoff.
// local
func xaAcrDioDispatchRead() any {
	return []any{[]any{alSym("if"), []any{alSym("=="), alSym("op"), 1}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("sb"), alSym("i64"), alSym("arg3")},
			[]any{
				alSym("oflags"),
				alSym("i64"),
				[]any{
					alSym("or"),
					526336,
					[]any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, alSym("nofollow"), 0},
				},
			},
			[]any{
				alSym("fd"),
				alSym("i64"),
				[]any{alSym("sys"), alSym("openat"), -100, alSym("arg0"), alSym("oflags"), 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("fd"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
				[]any{
					alSym("src"),
					alSym("i64"),
					[]any{alSym("call"), "rt_acr_dio_stat_fd", alSym("fd"), alSym("st_i")},
				},
				[]any{
					alSym("mode"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("src"), 0},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
					},
				},
				[]any{
					alSym("fsize"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("src"), 0},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 8},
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
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sb"), 2},
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
							[]any{alSym("ret")},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 7},
					[]any{alSym("ret")},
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
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{
							[]any{alSym("b"), alSym("i64")},
							[]any{alSym("n"), alSym("i64")},
							[]any{alSym("c"), alSym("i64")},
							[]any{alSym("e"), alSym("i64")},
						},
						[]any{alSym("call"), "rt_acr_dio_read_stream", alSym("fd"), alSym("arg1")},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("b")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("n")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, alSym("c")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, alSym("e")},
						[]any{alSym("ret")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("fsize"), 268435456},
				[]any{
					alSym("progn"),
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("<="), alSym("fsize"), 4096},
					[]any{alSym("!="), alSym("arg1"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("off"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("off"), alSym("fsize")},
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
										[]any{alSym("+"), alSym("arg1"), alSym("off")},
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
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
									[]any{alSym("ret")},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("arg1")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("off")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("fsize"), 4095}, -4096},
					},
					[]any{
						alSym("buf"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("off"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("off"), alSym("fsize")},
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
										[]any{alSym("+"), alSym("buf"), alSym("off")},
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
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
									[]any{alSym("ret")},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("buf")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("off")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, alSym("cap")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
					[]any{alSym("ret")},
				},
			},
		},
	}}}
}

// Emit dispatch for writes, appends, and bytes-write-file.
// local
func xaAcrDioDispatchWrite() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("op"), 2}, []any{alSym("=="), alSym("op"), 3}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sb"), alSym("i64"), alSym("arg3")},
					[]any{
						alSym("base_fl"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("op"), 2}, 526913, 527425},
					},
					[]any{
						alSym("oflags"),
						alSym("i64"),
						[]any{
							alSym("or"),
							alSym("base_fl"),
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("op"), 3}, []any{alSym("=="), alSym("sb"), 2}},
								alSym("nofollow"),
								0,
							},
						},
					},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("openat"), -100, alSym("arg0"), alSym("oflags"), 420},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("fd"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("fd"), -6},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
									[]any{
										alSym("src"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_dio_stat_path", alSym("arg0"), alSym("st_i")},
									},
									[]any{
										alSym("mode"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("src"), 0},
											0,
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("src"), 0},
										[]any{alSym("=="), []any{alSym("and"), alSym("mode"), 61440}, 4096},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, -1},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("job")},
											104,
											[]any{alSym("and"), alSym("oflags"), -65},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 7},
										[]any{alSym("ret")},
									},
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_dio_stat_fd", alSym("fd"), alSym("st_i")},
							},
							[]any{
								alSym("mode"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("src"), 0},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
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
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
								[]any{alSym("ret")},
							},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("wst"), alSym("i64")}, []any{alSym("woff"), alSym("i64")}},
					[]any{alSym("call"), "rt_acr_dio_write_nonblock", alSym("fd"), alSym("arg1"), alSym("arg2")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("wst"), 1},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("sb"), 2},
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
									[]any{alSym("ret")},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("fd")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("woff")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("job")},
								104,
								[]any{alSym("and"), alSym("oflags"), -65},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 7},
							[]any{alSym("ret")},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("job")},
						88,
						[]any{alSym("if"), []any{alSym("<"), alSym("wst"), 0}, 1, 0},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 4},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("m"), alSym("i64"), []any{alSym("and"), alSym("arg3"), 4095}},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("sar"), alSym("arg3"), 16}},
					[]any{
						alSym("oflags"),
						alSym("i64"),
						[]any{
							alSym("or"),
							526913,
							[]any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, alSym("nofollow"), 0},
						},
					},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("openat"), -100, alSym("arg0"), alSym("oflags"), alSym("m")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("fd"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("fd"), -6},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
									[]any{
										alSym("src"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_dio_stat_path", alSym("arg0"), alSym("st_i")},
									},
									[]any{
										alSym("st_mode"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("src"), 0},
											0,
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("src"), 0},
										[]any{alSym("=="), []any{alSym("and"), alSym("st_mode"), 61440}, 4096},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, -1},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("job")},
											104,
											[]any{alSym("and"), alSym("oflags"), -65},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 7},
										[]any{alSym("ret")},
									},
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_dio_stat_fd", alSym("fd"), alSym("st_i")},
							},
							[]any{
								alSym("st_mode"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("src"), 0},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("src"), 0},
								[]any{alSym("!="), []any{alSym("and"), alSym("st_mode"), 61440}, 32768},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
								[]any{alSym("ret")},
							},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("wst"), alSym("i64")}, []any{alSym("woff"), alSym("i64")}},
					[]any{alSym("call"), "rt_acr_dio_write_nonblock", alSym("fd"), alSym("arg1"), alSym("arg2")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("wst"), 1},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("sb"), 2},
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
									[]any{alSym("ret")},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("fd")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("woff")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("job")},
								104,
								[]any{alSym("and"), alSym("oflags"), -65},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 7},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wst"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
							[]any{alSym("ret")},
						},
					},
					[]any{alSym("sys-void"), alSym("fchmod"), alSym("fd"), alSym("m")},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
					[]any{alSym("ret")},
				},
			},
		},
	}
}

// Emit dispatch for stat, mkdir, rename, and unlink jobs.
// local
func xaAcrDioDispatchStat() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 5},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_dio_stat_path", alSym("arg0"), alSym("st_i")},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("rc"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("job")},
							64,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("job")},
							72,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 8},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("job")},
							80,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 16},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 6},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mkdirat"), -100, alSym("arg0"), 493},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 7},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("renameat"), -100, alSym("arg0"), -100, alSym("arg1")},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 8},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("sys"), alSym("unlinkat"), -100, alSym("arg0"), 0}}},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
	}
}

// Emit dispatch for the remaining path operations, stdin, and subprocess jobs.
// local
func xaAcrDioDispatchPathsAndProc() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 10},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_dio_stat_at", -100, alSym("arg0"), 2304, 256, alSym("st_i")},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("rc"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("job")},
							64,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("job")},
							72,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 8},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("job")},
							80,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 16},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 11},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("readlinkat"), -100, alSym("arg0"), alSym("arg1"), 4096},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 12},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("sys"), alSym("getcwd"), alSym("arg0"), 4096}}},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 13},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_dio_exec_readdir", alSym("arg0"), alSym("arg1"), alSym("job")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 14},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_dio_fd_read_line", 0, 0, alSym("arg0"), alSym("job")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("impl"),
			[]any{
				alSym("android"),
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("op"), 15}, []any{alSym("=="), alSym("op"), 16}},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 15},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_dio_exec_sys_exec", alSym("job")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 16},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_dio_exec_proc_spawn", alSym("job")},
						[]any{alSym("ret")},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 17},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_dio_exec_proc_write", alSym("job")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 18},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_dio_exec_proc_read_line", alSym("job")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 19},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_dio_exec_proc_wait", alSym("job")},
				[]any{alSym("ret")},
			},
		},
	}
}

// Emit dispatch for SHM waits and both slow-lane stream handoffs.
// local
func xaAcrDioDispatchRingAndStreams() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 20},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wst"), alSym("i64"), 0},
					[]any{alSym("spin"), alSym("i64"), 4000},
					[]any{alSym("scnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_fast_slow"}},
					[]any{alSym("blocked"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
							[]any{
								alSym("slice_dl"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("now"), 0},
										[]any{alSym("<"), []any{alSym("-"), alSym("arg1"), alSym("now")}, 100000000},
									},
									alSym("arg1"),
									[]any{alSym("+"), alSym("now"), 100000000},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("wst"),
							[]any{alSym("call"), "rt_w1s_shm_call_wait", alSym("arg0"), alSym("spin"), alSym("slice_dl")},
						},
						[]any{alSym("set!"), alSym("spin"), 0},
						[]any{alSym("if"), []any{alSym("!="), alSym("wst"), 0}, []any{alSym("break")}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("now2"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("now2"), 0},
									[]any{alSym(">="), alSym("now2"), alSym("arg1")},
								},
								[]any{alSym("break")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
							[]any{alSym("break")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("blocked"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("blocked"), 1},
								[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, 1},
							},
						},
						[]any{alSym("call-void"), "rt_acr_dio_fast_maybe_grow"},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("blocked"), 0},
					[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scnt")}, 0, -1},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("wst")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 21},
			[]any{
				alSym("let-mv"),
				[]any{
					[]any{alSym("b"), alSym("i64")},
					[]any{alSym("n"), alSym("i64")},
					[]any{alSym("c"), alSym("i64")},
					[]any{alSym("e"), alSym("i64")},
				},
				[]any{alSym("call"), "rt_acr_dio_read_stream_slow", alSym("arg0"), alSym("arg1"), alSym("job")},
				[]any{alSym("sys-void"), alSym("close"), alSym("arg0")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("b")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, alSym("n")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, alSym("c")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, alSym("e")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 22},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_dio_exec_write_slow", alSym("job")},
				[]any{alSym("ret")},
			},
		},
	}
}

// Emit the cancellable lock wait and filesystem sync operations for fd jobs.
// local
func xaAcrDioPoolFd() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_flock_identity",
			[]any{
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("capture"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("ret"), -9}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 144}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("sys"), alSym("fstat"), alSym("fd"), []any{alSym("ptr->i64"), alSym("st")}},
								0,
							},
							[]any{alSym("ret"), -9},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("dev"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
								[]any{alSym("ino"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("capture"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40, alSym("dev")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48, alSym("ino")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											alSym("dev"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
										},
										[]any{
											alSym("!="),
											alSym("ino"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48},
										},
									},
									[]any{alSym("ret"), -9},
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_flock_wait",
			[]any{
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), -4}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("rc"), -4},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
						[]any{alSym("ret"), -125},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("acr-lib"),
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_stopping"}},
										0,
									},
									0,
								},
								[]any{alSym("ret"), -125},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_acr_dio_flock_identity", alSym("job"), alSym("fd"), 0},
							0,
						},
						[]any{alSym("ret"), -9},
					},
					[]any{alSym("set!"), alSym("rc"), []any{alSym("sys"), alSym("flock"), alSym("fd"), alSym("op")}},
				},
				[]any{alSym("ret"), alSym("rc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_sync_dir",
			[]any{[]any{alSym("cpath"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("flags"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 589824, 540672},
					},
					[]any{alSym("fd"), alSym("i64"), -4},
					[]any{alSym("rc"), alSym("i64"), -4},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("fd"), -4},
					[]any{
						alSym("set!"),
						alSym("fd"),
						[]any{alSym("sys"), alSym("openat"), -100, alSym("cpath"), alSym("flags"), 0},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), alSym("fd")}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("rc"), -4},
					[]any{alSym("set!"), alSym("rc"), []any{alSym("sys"), alSym("fsync"), alSym("fd")}},
				},
				[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
				[]any{alSym("ret"), alSym("rc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_exec_fd",
			[]any{
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("arg0"), alSym("i64")},
				[]any{alSym("arg1"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), -4}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 23},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{alSym("call"), "rt_acr_dio_flock_wait", alSym("job"), alSym("arg0"), alSym("arg1")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("op"), 24},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("rc"), -4},
							[]any{alSym("set!"), alSym("rc"), []any{alSym("sys"), alSym("fdatasync"), alSym("arg0")}},
						},
						[]any{alSym("set!"), alSym("rc"), []any{alSym("call"), "rt_acr_dio_sync_dir", alSym("arg0")}},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
			},
		},
	}
}

// Emit worker dispatch, splicing op fragments under the same job locals.
// local
func xaAcrDioPoolDispatch() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_dio_exec_job", alList(alList(alSym("job"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("op"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 16)), alList(alSym("arg0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 24)), alList(alSym("arg1"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 32)), alList(alSym("arg2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 40)), alList(alSym("arg3"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("job")), 48)), alList(alSym("nofollow"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alList(alSym("arch-id")), 0), 131072, 32768))), alUnquoteSplice(xaAcrDioDispatchRead()), alUnquoteSplice(xaAcrDioDispatchWrite()), alUnquoteSplice(xaAcrDioDispatchStat()), alUnquoteSplice(xaAcrDioDispatchPathsAndProc()), alUnquoteSplice(xaAcrDioDispatchRingAndStreams()), alList(alSym("if"), alList(alSym("and"), alList(alSym(">="), alSym("op"), 23), alList(alSym("<="), alSym("op"), 25)), alList(alSym("call-void"), "rt_acr_dio_exec_fd", alSym("job"), alSym("op"), alSym("arg0"), alSym("arg1")))))))
}

// Emit lane selection and OS thread creation.
// local
func xaAcrDioPoolSpawn() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_op_is_fast",
			[]any{[]any{alSym("op"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("and"), []any{alSym(">="), alSym("op"), 1}, []any{alSym("<="), alSym("op"), 8}},
						[]any{alSym("and"), []any{alSym(">="), alSym("op"), 10}, []any{alSym("<="), alSym("op"), 13}},
						[]any{alSym("=="), alSym("op"), 20},
					},
					1,
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_spawn_worker",
			[]any{[]any{alSym("wid"), alSym("i64")}, []any{alSym("lane"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
							},
							[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("entry"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("lane"), 0},
									[]any{alSym("sym-addr"), "rt_acr_dio_fast_worker_entry"},
									[]any{alSym("sym-addr"), "rt_acr_dio_worker_entry"},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), -1}},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{
									alSym("call"),
									"rt_pal_thread_spawn_tc",
									alSym("entry"),
									alSym("wid"),
									alSym("tc"),
									alSym("tid_out"),
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{alSym("ret"), -1},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
							},
							[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("entry"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("lane"), 0},
									[]any{alSym("sym-addr"), "rt_acr_dio_fast_worker_entry"},
									[]any{alSym("sym-addr"), "rt_acr_dio_worker_entry"},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), -1}},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{
									alSym("call"),
									"rt_pal_thread_spawn_tc",
									alSym("entry"),
									alSym("wid"),
									alSym("tc"),
									alSym("tid_out"),
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{alSym("ret"), -1},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("stk"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 524288, 3, 34, -1, 0}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("stk"), 0}, []any{alSym("u>"), alSym("stk"), -4096}},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("stk"), 4096, 0}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288},
								[]any{alSym("ret"), -1},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tc"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w2p_alloc_thread_tc",
										0,
										3,
										0,
										[]any{alSym("+"), alSym("stk"), 65536},
										0,
										0,
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tc"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288},
									[]any{alSym("ret"), -1},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("entry"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("lane"), 0},
											[]any{alSym("sym-addr"), "rt_acr_dio_fast_worker_entry"},
											[]any{alSym("sym-addr"), "rt_acr_dio_worker_entry"},
										},
									},
									[]any{
										alSym("tid"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_clone_thread",
											alSym("entry"),
											alSym("wid"),
											[]any{alSym("+"), alSym("stk"), 524272},
											alSym("tc"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("tid"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288},
										[]any{alSym("ret"), -1},
									},
								},
								[]any{alSym("ret"), 0},
							},
						},
					},
				},
			},
		},
	}
}

// Emit elastic growth for both lanes and lane-specific job classification.
// local
func xaAcrDioPoolGrow() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_maybe_grow",
			nil,
			alSym("->"),
			nil,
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
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_nworkers"}},
							0,
						},
					},
					[]any{
						alSym("q"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_queued"}},
							0,
						},
					},
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_running"}},
							0,
						},
					},
					[]any{
						alSym("s"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_slow"}},
							0,
						},
					},
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_readers"}},
							0,
						},
					},
					[]any{
						alSym("base"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_base"}},
							0,
						},
					},
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("b"), 56},
								[]any{alSym("<"), []any{alSym("+"), alSym("base"), alSym("s")}, 64},
							},
							64,
							[]any{alSym("+"), alSym("base"), alSym("s")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("q"), 0},
						[]any{alSym("<="), []any{alSym("+"), alSym("q"), alSym("r")}, alSym("nw")},
						[]any{alSym(">="), alSym("nw"), alSym("lim")},
						[]any{alSym(">="), alSym("nw"), 64},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_init_lock"}}},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
					[]any{
						alSym("set!"),
						alSym("nw"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_nworkers"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("q"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_queued"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("r"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_running"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("s"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_slow"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("b"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_readers"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("lim"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("b"), 56},
								[]any{alSym("<"), []any{alSym("+"), alSym("base"), alSym("s")}, 64},
							},
							64,
							[]any{alSym("+"), alSym("base"), alSym("s")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("q"), 0},
							[]any{alSym(">"), []any{alSym("+"), alSym("q"), alSym("r")}, alSym("nw")},
							[]any{alSym("<"), alSym("nw"), alSym("lim")},
							[]any{alSym("<"), alSym("nw"), 64},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_spawn_worker", alSym("nw"), 0}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_nworkers"}},
								0,
								[]any{alSym("+"), alSym("nw"), 1},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_blocked_maybe_grow",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_acr_dio_maybe_grow"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("d"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_deferred"}},
					[]any{alSym("s"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_slow"}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_nworkers"}},
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("d")}, 0},
							0,
						},
						[]any{
							alSym("<"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s")}, 0},
							alSym("nw"),
						},
						[]any{alSym(">="), alSym("nw"), 64},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_init_lock"}}},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
					[]any{
						alSym("set!"),
						alSym("nw"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("d")}, 0},
								0,
							},
							[]any{
								alSym(">="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s")}, 0},
								alSym("nw"),
							},
							[]any{alSym("<"), alSym("nw"), 64},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_spawn_worker", alSym("nw"), 0}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("n")},
								0,
								[]any{alSym("+"), alSym("nw"), 1},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_fast_maybe_grow",
			nil,
			alSym("->"),
			nil,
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
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_nworkers"}},
							0,
						},
					},
					[]any{
						alSym("q"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_queued"}},
							0,
						},
					},
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_running"}},
							0,
						},
					},
					[]any{
						alSym("s"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_slow"}},
							0,
						},
					},
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_readers"}},
							0,
						},
					},
					[]any{
						alSym("base"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_base"}},
							0,
						},
					},
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("b"), 24},
								[]any{alSym("<"), []any{alSym("+"), alSym("base"), alSym("s")}, 25},
							},
							25,
							[]any{alSym("+"), alSym("base"), alSym("s")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("q"), 0},
						[]any{alSym("<="), []any{alSym("+"), alSym("q"), alSym("r")}, alSym("nw")},
						[]any{alSym(">="), alSym("nw"), alSym("lim")},
						[]any{alSym(">="), alSym("nw"), 32},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_fast_init_lock"}}},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
					[]any{
						alSym("set!"),
						alSym("nw"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_nworkers"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("q"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_queued"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("r"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_running"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("s"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_slow"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("b"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_readers"}},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("lim"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("b"), 24},
								[]any{alSym("<"), []any{alSym("+"), alSym("base"), alSym("s")}, 25},
							},
							25,
							[]any{alSym("+"), alSym("base"), alSym("s")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("q"), 0},
							[]any{alSym(">"), []any{alSym("+"), alSym("q"), alSym("r")}, alSym("nw")},
							[]any{alSym("<"), alSym("nw"), alSym("lim")},
							[]any{alSym("<"), alSym("nw"), 32},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_dio_spawn_worker", alSym("nw"), 1}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_nworkers"}},
								0,
								[]any{alSym("+"), alSym("nw"), 1},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_job_blocking",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("op"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("op"), 14},
							[]any{alSym("and"), []any{alSym(">="), alSym("op"), 18}, []any{alSym("<="), alSym("op"), 21}},
						},
						1,
						0,
					},
				},
			},
		},
	}
}

// Emit cancellation and resource cleanup for queued work.
// local
func xaAcrDioPoolCancel() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_cancel_job",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("op"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16},
					},
					[]any{
						alSym("arg0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("op"), 21}, []any{alSym("=="), alSym("op"), 22}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("arg0"), 0},
							[]any{alSym("sys-void"), alSym("close"), alSym("arg0")},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 18},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80, 0},
						[]any{alSym("call-void"), "rt_acr_dio_cancel_proc", alSym("job"), alSym("arg0")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 6},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 19},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_dio_exec_proc_wait", alSym("job")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 20},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 88, 0},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 64, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 72, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 80, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("job")},
					88,
					[]any{alSym("if"), []any{alSym("=="), alSym("op"), 14}, 0, 1},
				},
			},
		},
	}
}

// Emit constant-time FIFO link updates and the wake-free flock requeue.
// local
func xaAcrDioPoolQueues() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_append_locked",
			[]any{
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("head"), alSym("i64")},
				[]any{alSym("tail"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 0, 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("prev"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tail")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("prev"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("head")}, 0, alSym("job")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("job")},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tail")}, 0, alSym("job")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_unlink_locked",
			[]any{
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("prev"), alSym("i64")},
				[]any{alSym("head"), alSym("i64")},
				[]any{alSym("tail"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("next"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 0},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 0, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("if"), []any{alSym("=="), alSym("prev"), 0}, alSym("head"), alSym("prev")},
					},
					0,
					alSym("next"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("next"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tail")}, 0, alSym("prev")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_retry_head_locked",
			nil,
			alSym("->"),
			[]any{alSym("i64"), alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("short_head"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_d_head"}},
					[]any{alSym("long_head"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_d_backoff_head"}},
					[]any{
						alSym("short_job"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("short_head")}, 0},
					},
					[]any{
						alSym("long_job"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("long_head")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("long_job"), 0},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("short_job"), 0},
							[]any{
								alSym("<="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("short_job")}, 96},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("long_job")}, 96},
							},
						},
					},
					[]any{
						alSym("ret"),
						alSym("short_job"),
						alSym("short_head"),
						[]any{alSym("sym-addr"), "acr_dio_d_tail"},
					},
				},
				[]any{
					alSym("ret"),
					alSym("long_job"),
					alSym("long_head"),
					[]any{alSym("sym-addr"), "acr_dio_d_backoff_tail"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_defer_flock",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("qlk"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_q_lock"}},
					[]any{alSym("dcnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_deferred"}},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("qlk")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("now"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dcnt")}, 0},
								},
								[]any{
									alSym("step"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 104},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("step"), 4},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("job")},
									104,
									[]any{alSym("+"), alSym("step"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<"), alSym("step"), 4}, []any{alSym("=="), alSym("n"), 0}},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("job")},
										96,
										[]any{alSym("+"), alSym("now"), 5000000},
									},
									[]any{
										alSym("call-void"),
										"rt_acr_dio_append_locked",
										alSym("job"),
										[]any{alSym("sym-addr"), "acr_dio_d_head"},
										[]any{alSym("sym-addr"), "acr_dio_d_tail"},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("job")},
										96,
										[]any{alSym("+"), alSym("now"), 25000000},
									},
									[]any{
										alSym("call-void"),
										"rt_acr_dio_append_locked",
										alSym("job"),
										[]any{alSym("sym-addr"), "acr_dio_d_backoff_head"},
										[]any{alSym("sym-addr"), "acr_dio_d_backoff_tail"},
									},
								},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dcnt")},
								0,
								[]any{alSym("+"), alSym("n"), 1},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("qlk")},
					[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, alSym("now"), 0}},
				},
			},
		},
	}
}

// Emit the shared worker loop, including the slow lane's exclusive retry role.
// local
func xaAcrDioPoolWorker() any {
	return []any{[]any{alSym("routine"), "rt_acr_dio_worker_loop", []any{[]any{alSym("lane"), alSym("i64")}, []any{alSym("wid"), alSym("i64")}}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let"), []any{
		[]any{
			alSym("qlk"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("lane"), 0},
				[]any{alSym("sym-addr"), "acr_dio_fast_q_lock"},
				[]any{alSym("sym-addr"), "acr_dio_q_lock"},
			},
		},
		[]any{
			alSym("qhd"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("lane"), 0},
				[]any{alSym("sym-addr"), "acr_dio_fast_q_head"},
				[]any{alSym("sym-addr"), "acr_dio_q_head"},
			},
		},
		[]any{
			alSym("qtl"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("lane"), 0},
				[]any{alSym("sym-addr"), "acr_dio_fast_q_tail"},
				[]any{alSym("sym-addr"), "acr_dio_q_tail"},
			},
		},
		[]any{
			alSym("qft"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("lane"), 0},
				[]any{alSym("sym-addr"), "acr_dio_fast_q_futex"},
				[]any{alSym("sym-addr"), "acr_dio_q_futex"},
			},
		},
		[]any{
			alSym("qcnt"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("lane"), 0},
				[]any{alSym("sym-addr"), "acr_dio_fast_queued"},
				[]any{alSym("sym-addr"), "acr_dio_queued"},
			},
		},
		[]any{
			alSym("rcnt"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("lane"), 0},
				[]any{alSym("sym-addr"), "acr_dio_fast_running"},
				[]any{alSym("sym-addr"), "acr_dio_running"},
			},
		},
		[]any{
			alSym("bcnt"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("lane"), 0},
				[]any{alSym("sym-addr"), "acr_dio_fast_readers"},
				[]any{alSym("sym-addr"), "acr_dio_readers"},
			},
		},
		[]any{
			alSym("bcap"),
			alSym("i64"),
			[]any{alSym("if"), []any{alSym("!="), alSym("lane"), 0}, 24, 56},
		},
		[]any{alSym("dcnt"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_deferred"}},
		[]any{alSym("owner"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_retry_owner"}},
		[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
		[]any{alSym("token"), alSym("i64"), []any{alSym("+"), alSym("wid"), 1}},
		[]any{alSym("last_ready"), alSym("i64"), 0},
	}, []any{alSym("while"), []any{alSym("=="), 1, 1}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("job"), alSym("i64"), 0},
			[]any{alSym("first"), alSym("i64"), 0},
			[]any{alSym("dhead"), alSym("i64"), 0},
			[]any{alSym("dtail"), alSym("i64"), 0},
			[]any{alSym("flock_ns"), alSym("i64"), 0},
			[]any{alSym("prev"), alSym("i64"), 0},
			[]any{alSym("blk"), alSym("i64"), 0},
			[]any{alSym("can_cancel"), alSym("i64"), 0},
			[]any{alSym("wait_ns"), alSym("i64"), 0},
			[]any{alSym("wake_retry"), alSym("i64"), 0},
			[]any{alSym("stopping"), alSym("i64"), 0},
			[]any{alSym("seq"), alSym("i64"), 0},
			[]any{alSym("picked_cnt"), alSym("i64"), alSym("qcnt")},
		},
		[]any{alSym("call-void"), "rt_spin_lock", alSym("qlk")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("lane"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("who"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("owner")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("who"), 0},
						[]any{alSym("=="), alSym("who"), alSym("token")},
						[]any{alSym("=="), alSym("who"), []any{alSym("-"), 0, alSym("token")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dcnt")}, 0},
							0,
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("who"), 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("owner")}, 0, 0},
						},
						[]any{
							alSym("let-mv"),
							[]any{
								[]any{alSym("head_job"), alSym("i64")},
								[]any{alSym("head_cell"), alSym("i64")},
								[]any{alSym("tail_cell"), alSym("i64")},
							},
							[]any{alSym("call"), "rt_acr_dio_retry_head_locked"},
							[]any{alSym("set!"), alSym("first"), alSym("head_job")},
							[]any{alSym("set!"), alSym("dhead"), alSym("head_cell")},
							[]any{alSym("set!"), alSym("dtail"), alSym("tail_cell")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("now"), 0},
									[]any{
										alSym("set!"),
										alSym("flock_ns"),
										[]any{
											alSym("-"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("first")}, 96},
											alSym("now"),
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
				alSym("or"),
				[]any{alSym("=="), alSym("last_ready"), 0},
				[]any{alSym("=="), alSym("first"), 0},
				[]any{alSym(">"), alSym("flock_ns"), 0},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("set!"),
					alSym("job"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qhd")}, 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("job"), 0},
					[]any{
						alSym("set!"),
						alSym("blk"),
						[]any{alSym("call"), "rt_acr_dio_job_blocking", alSym("job")},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("blk"), 0}, []any{alSym("break")}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_cancelled", alSym("job")}, 0},
						[]any{alSym("progn"), []any{alSym("set!"), alSym("can_cancel"), 1}, []any{alSym("break")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("<"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bcnt")}, 0},
							alSym("bcap"),
						},
						[]any{alSym("break")},
					},
					[]any{alSym("set!"), alSym("prev"), alSym("job")},
					[]any{
						alSym("set!"),
						alSym("job"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 0},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("job"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("set!"), alSym("last_ready"), 1},
				[]any{
					alSym("call-void"),
					"rt_acr_dio_unlink_locked",
					alSym("job"),
					alSym("prev"),
					alSym("qhd"),
					alSym("qtl"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("first"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("owner")}, 0, 0},
						[]any{alSym("set!"), alSym("wake_retry"), 1},
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qft")}, 0, 1},
					},
				},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("set!"),
					alSym("seq"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qft")}, 0},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("acr-lib"),
						[]any{
							alSym("set!"),
							alSym("stopping"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_stopping"}},
								0,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("first"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("prev"), 0},
						[]any{alSym("set!"), alSym("wait_ns"), 20000000},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("stopping"), 0},
							[]any{alSym("<="), alSym("flock_ns"), 0},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("job"), alSym("first")},
							[]any{alSym("set!"), alSym("blk"), 0},
							[]any{alSym("set!"), alSym("last_ready"), 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("owner")}, 0, alSym("token")},
							[]any{alSym("set!"), alSym("picked_cnt"), alSym("dcnt")},
							[]any{
								alSym("call-void"),
								"rt_acr_dio_unlink_locked",
								alSym("job"),
								0,
								alSym("dhead"),
								alSym("dtail"),
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("owner")},
								0,
								[]any{alSym("-"), 0, alSym("token")},
							},
							[]any{
								alSym("set!"),
								alSym("wait_ns"),
								[]any{alSym("if"), []any{alSym(">"), alSym("flock_ns"), 5000000}, 5000000, alSym("flock_ns")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("job"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("picked_cnt")},
					0,
					[]any{
						alSym("-"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("picked_cnt")}, 0},
						1,
					},
				},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rcnt")}, 0, 1},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("blk"), 0},
						[]any{alSym("=="), alSym("can_cancel"), 0},
					},
					[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bcnt")}, 0, 1},
				},
			},
		},
		[]any{alSym("call-void"), "rt_spin_unlock", alSym("qlk")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("wake_retry"), 0},
			[]any{alSym("sys-void"), alSym("futex"), alSym("qft"), 129, 1, 0, 0, 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("job"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("if"), []any{alSym("!="), alSym("stopping"), 0}, []any{alSym("break")}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("wait_ns"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, alSym("wait_ns")},
						[]any{alSym("sys-void"), alSym("futex"), alSym("qft"), 128, alSym("seq"), alSym("ts"), 0, 0},
					},
					[]any{alSym("sys-void"), alSym("futex"), alSym("qft"), 128, alSym("seq"), 0, 0, 0},
				},
				[]any{alSym("continue")},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("act"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 8},
				},
			},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 120, -1},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("can_cancel"), 0},
				[]any{alSym("call-void"), "rt_acr_dio_cancel_job", alSym("job")},
				[]any{alSym("call-void"), "rt_acr_dio_exec_job", alSym("job")},
			},
			[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rcnt")}, 0, -1},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("blk"), 0},
					[]any{alSym("=="), alSym("can_cancel"), 0},
				},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bcnt")}, 0, -1},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("lane"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16},
						23,
					},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56},
						-11,
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("call"), "rt_acr_dio_defer_flock", alSym("job")}}},
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("continue")}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("rc")},
				},
			},
			[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 208, 1},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 120, 1},
			[]any{alSym("call-void"), "rt_acr_wake_from_io", alSym("act")},
			[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
		},
	}}}}}
}

// Emit the native entrypoints for the two dirty lanes.
// local
func xaAcrDioPoolWorkerEntries() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_worker_entry",
			[]any{[]any{alSym("wid"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_acr_dio_worker_loop", 0, alSym("wid")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_fast_worker_entry",
			[]any{[]any{alSym("wid"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_acr_dio_worker_loop", 1, alSym("wid")},
		},
	}
}

// Emit the per-lane lazy pool initialization routines.
// local
func xaAcrDioPoolInit() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_ensure",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_inited"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_init_lock"}}},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_inited"}},
							0,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nw"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_parse_env_u64",
								[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_dirty_workers"}},
								24,
								2,
								1,
								16,
							},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_base"}},
						0,
						alSym("nw"),
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_nworkers"}},
						0,
						alSym("nw"),
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("nw")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_spawn_worker", alSym("i"), 0}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_dio_init_err"}},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_inited"}},
						0,
						1,
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_fast_ensure",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_inited"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_dio_fast_init_lock"}}},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_inited"}},
							0,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nw"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_parse_env_u64",
								[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_dirty_workers"}},
								24,
								2,
								1,
								16,
							},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_base"}},
						0,
						alSym("nw"),
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_nworkers"}},
						0,
						alSym("nw"),
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("nw")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_dio_spawn_worker", alSym("i"), 1}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_dio_init_err"}},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_inited"}},
						0,
						1,
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				},
			},
		},
	}
}

// Emit the job enqueue, actor park, and final completion handshake.
// local
func xaAcrDioPoolSubmit() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_dio_enqueue",
			[]any{[]any{alSym("job"), alSym("i64")}, []any{alSym("fast"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("qlk"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fast"), 0},
							[]any{alSym("sym-addr"), "acr_dio_fast_q_lock"},
							[]any{alSym("sym-addr"), "acr_dio_q_lock"},
						},
					},
					[]any{
						alSym("qhd"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fast"), 0},
							[]any{alSym("sym-addr"), "acr_dio_fast_q_head"},
							[]any{alSym("sym-addr"), "acr_dio_q_head"},
						},
					},
					[]any{
						alSym("qtl"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fast"), 0},
							[]any{alSym("sym-addr"), "acr_dio_fast_q_tail"},
							[]any{alSym("sym-addr"), "acr_dio_q_tail"},
						},
					},
					[]any{
						alSym("qft"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fast"), 0},
							[]any{alSym("sym-addr"), "acr_dio_fast_q_futex"},
							[]any{alSym("sym-addr"), "acr_dio_q_futex"},
						},
					},
					[]any{
						alSym("qcnt"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fast"), 0},
							[]any{alSym("sym-addr"), "acr_dio_fast_queued"},
							[]any{alSym("sym-addr"), "acr_dio_queued"},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("qlk")},
				[]any{alSym("call-void"), "rt_acr_dio_append_locked", alSym("job"), alSym("qhd"), alSym("qtl")},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("qcnt")},
					0,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qcnt")}, 0},
						1,
					},
				},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qft")}, 0, 1},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("qlk")},
				[]any{alSym("sys-void"), alSym("futex"), alSym("qft"), 129, 1, 0, 0, 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_dio_submit_and_wait",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("job"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fast"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_dio_op_is_fast",
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("fast"), 0},
					[]any{alSym("call-void"), "rt_acr_dio_fast_ensure"},
					[]any{alSym("call-void"), "rt_acr_dio_ensure"},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 8, alSym("act")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 120, 0},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 216, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("act"), 64}},
						[]any{alSym("tc"), alSym("i64"), 0},
					},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
					[]any{
						alSym("set!"),
						alSym("tc"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 32},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("tc"), 0},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122984}},
							0,
							alSym("job"),
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
				},
				[]any{alSym("call-void"), "rt_acr_dio_enqueue", alSym("job"), alSym("fast")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("fast"), 0},
					[]any{alSym("call-void"), "rt_acr_dio_fast_maybe_grow"},
					[]any{alSym("call-void"), "rt_acr_dio_maybe_grow"},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 120},
						1,
					},
					[]any{alSym("call-void"), "rt_acr_park_wait_io", alSym("act")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("act"), 64}},
						[]any{alSym("tc"), alSym("i64"), 0},
					},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
					[]any{
						alSym("set!"),
						alSym("tc"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 32},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("tc"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122984}},
									0,
								},
								alSym("job"),
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122984}},
								0,
								0,
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
				},
			},
		},
	}
}

// Collect detached-buffer, job, and worker routines in declaration order.
func xaAcrDioPoolRoutines() any {
	return alQuasiquote(alList(alUnquoteSplice(xaAcrDioPoolBuffers()), alUnquoteSplice(xaAcrDioPoolStreams()), alUnquoteSplice(xaAcrDioPoolStat()), alUnquoteSplice(xaAcrDioPoolExecBuffers()), alUnquoteSplice(xaAcrDioPoolLineReadiness()), alUnquoteSplice(xaAcrDioPoolLines()), alUnquoteSplice(xaAcrDioPoolReaddir()), alUnquoteSplice(xaAcrDioPoolExecFailure()), alUnquoteSplice(xaAcrDioPoolExec()), alUnquoteSplice(xaAcrDioPoolChildState()), alUnquoteSplice(xaAcrDioPoolProcSpawn()), alUnquoteSplice(xaAcrDioPoolProcPipes()), alUnquoteSplice(xaAcrDioPoolProcWait()), alUnquoteSplice(xaAcrDioPoolWriteSlow()), alUnquoteSplice(xaAcrDioPoolFd()), alUnquoteSplice(xaAcrDioPoolDispatch()), alUnquoteSplice(xaAcrDioPoolSpawn()), alUnquoteSplice(xaAcrDioPoolGrow()), alUnquoteSplice(xaAcrDioPoolCancel()), alUnquoteSplice(xaAcrDioPoolQueues()), alUnquoteSplice(xaAcrDioPoolWorker()), alUnquoteSplice(xaAcrDioPoolWorkerEntries()), alUnquoteSplice(xaAcrDioPoolInit()), alUnquoteSplice(xaAcrDioPoolSubmit())))
}

