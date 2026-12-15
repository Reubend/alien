// [Alien pure view (go) | 28 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Emit the nofollow lstat helper and Unix-domain listen.
// local
func xaAcrReactorUnixListenRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_ux_lstat",
			[]any{[]any{alSym("cpath"), alSym("i64")}, []any{alSym("out_i"), alSym("i64")}},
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
										-100,
										alSym("cpath"),
										[]any{alSym("ptr->i64"), alSym("buf")},
										256,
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
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_i")}, 0, alSym("mode")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("out_i")},
									24,
									[]any{alSym("load"), alSym("i64"), alSym("buf"), 8},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("out_i")},
									32,
									[]any{alSym("or"), []any{alSym("shl"), alSym("maj"), 32}, alSym("min")},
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
										-100,
										alSym("cpath"),
										2304,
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
										24,
										[]any{alSym("load"), alSym("i64"), alSym("buf"), 32},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("out_i")},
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
									alSym("progn"),
									[]any{alSym("memset"), alSym("buf"), 0, 256},
									[]any{
										alSym("set!"),
										alSym("rc"),
										[]any{
											alSym("sys"),
											alSym("newfstatat"),
											-100,
											alSym("cpath"),
											[]any{alSym("ptr->i64"), alSym("buf")},
											256,
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), 0},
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
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_i")}, 0, alSym("mode")},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("out_i")},
												24,
												[]any{alSym("load"), alSym("i64"), alSym("buf"), 8},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("out_i")},
												32,
												[]any{alSym("or"), []any{alSym("shl"), alSym("maj"), 32}, alSym("min")},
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
			"rt_acr_unix_listen",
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
						[]any{[]any{alSym("sfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 1, 526337, 0}}},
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
								[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
							},
							[]any{alSym("call-void"), "rt_w1s_fill_sockaddr", alSym("sa"), alSym("path")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("path_cstr"), alSym("i64"), []any{alSym("+"), alSym("sa"), 2}}},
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
									[]any{alSym("<"), []any{alSym("call"), "rt_acr_ux_lstat", alSym("path_cstr"), alSym("st_i")}, 0},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("mode"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
										},
										[]any{
											alSym("ino"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 24},
										},
										[]any{
											alSym("dev"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 32},
										},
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
											[]any{alSym("<"), []any{alSym("sys"), alSym("listen"), alSym("sfd"), 128}, 0},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_acr_ux_lstat", alSym("path_cstr"), alSym("st_i")},
													0,
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("cur_mode"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
														},
														[]any{
															alSym("cur_ino"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 24},
														},
														[]any{
															alSym("cur_dev"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 32},
														},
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
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_acr_ux_lstat", alSym("path_cstr"), alSym("st_i")},
													0,
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("cur_mode"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 0},
														},
														[]any{
															alSym("cur_ino"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 24},
														},
														[]any{
															alSym("cur_dev"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("st_i")}, 32},
														},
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
										},
										[]any{alSym("ret"), alSym("pub")},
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

// Emit Unix-domain connect and accept.
// local
func xaAcrReactorUnixConnectRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_unix_connect",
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
						[]any{[]any{alSym("sfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 1, 526337, 0}}},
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
								[]any{alSym("retries"), alSym("i64"), 0},
							},
							[]any{alSym("call-void"), "rt_w1s_fill_sockaddr", alSym("sa"), alSym("path")},
							[]any{
								alSym("while"),
								[]any{alSym("=="), 1, 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rc"),
											alSym("i64"),
											[]any{alSym("sys"), alSym("connect"), alSym("sfd"), alSym("sa"), 110},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
									[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), -115},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ev"),
													alSym("i64"),
													[]any{alSym("call"), "rt_acr_reactor_wait_fd", alSym("sfd"), 4, -1},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("ev"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("so_err"), alSym("ptr"), []any{alSym("alloca"), 8}},
													[]any{alSym("optlen"), alSym("ptr"), []any{alSym("alloca"), 8}},
												},
												[]any{alSym("store"), alSym("i32"), alSym("so_err"), 0, []any{alSym("trunc"), alSym("i32"), 0}},
												[]any{alSym("store"), alSym("i32"), alSym("optlen"), 0, []any{alSym("trunc"), alSym("i32"), 4}},
												[]any{
													alSym("impl"),
													[]any{
														alSym("apple"),
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{
																	alSym("<"),
																	[]any{alSym("call"), "rt_pal_getsockopt", alSym("sfd"), 1, 4, []any{alSym("ptr->i64"), alSym("so_err")}, []any{alSym("ptr->i64"), alSym("optlen")}},
																	0,
																},
																[]any{
																	alSym("!="),
																	[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("so_err"), 0}},
																	0,
																},
															},
															[]any{
																alSym("progn"),
																[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
																[]any{alSym("ret"), []any{nil}},
															},
														},
													},
													[]any{
														alSym("portable"),
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{
																	alSym("<"),
																	[]any{alSym("sys"), alSym("getsockopt"), alSym("sfd"), 1, 4, []any{alSym("ptr->i64"), alSym("so_err")}, []any{alSym("ptr->i64"), alSym("optlen")}},
																	0,
																},
																[]any{
																	alSym("!="),
																	[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("so_err"), 0}},
																	0,
																},
															},
															[]any{
																alSym("progn"),
																[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
																[]any{alSym("ret"), []any{nil}},
															},
														},
													},
												},
												[]any{alSym("break")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), -11},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("retries"), []any{alSym("+"), alSym("retries"), 1}},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("retries"), 500},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("close"), alSym("sfd")},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{alSym("call"), "rt_acr_reactor_wait_fd", alSym("sfd"), 4, 10},
											[]any{alSym("continue")},
										},
									},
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
			"rt_acr_unix_accept",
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
							alSym("lfd"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_ux_fd_get", []any{alSym("sar"), alSym("hw"), 3}, 0},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("lfd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cfd"), alSym("i64"), -1}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("set!"),
								alSym("cfd"),
								[]any{alSym("sys"), alSym("accept4"), alSym("lfd"), 0, 0, 526336},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("cfd"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cfd"), -11},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ev"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_acr_reactor_wait_fd_key",
												alSym("lfd"),
												1,
												-1,
												[]any{
													alSym("or"),
													[]any{alSym("shl"), 1, 62},
													[]any{alSym("+"), []any{alSym("sar"), alSym("hw"), 3}, 1},
												},
											},
										},
									},
									[]any{alSym("if"), []any{alSym(">"), alSym("ev"), 0}, []any{alSym("continue")}},
									[]any{alSym("set!"), alSym("cfd"), -1},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("break")},
						},
						[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("lfd"), 1},
						[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
						[]any{alSym("if"), []any{alSym("<"), alSym("cfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{alSym("tailcall"), "rt_w1s_ux_fd_publish", alSym("cfd")},
					},
				},
			},
		},
	}
}

// Emit the shared non-blocking Unix-domain line reader.
// local
func xaAcrReactorUnixReadRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_ux_read_line_impl", []any{
		[]any{alSym("h"), alSym("val")},
		[]any{alSym("max_b"), alSym("i64")},
		[]any{alSym("tmo_ms"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("call-void"), "rt_w1s_ux_sb_chk"}, []any{alSym("let"), []any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let"), []any{
		[]any{
			alSym("fd"),
			alSym("i64"),
			[]any{alSym("call"), "rt_w1s_ux_fd_get", []any{alSym("sar"), alSym("hw"), 3}, 0},
		},
	}, []any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}}, []any{alSym("let"), []any{
		[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
		[]any{alSym("deadline"), alSym("i64"), -1},
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
		0,
		[]any{alSym("+"), alSym("fd"), 1},
	}, []any{
		alSym("if"),
		[]any{alSym(">="), alSym("tmo_ms"), 0},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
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
	}, []any{alSym("let*"), []any{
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
		[]any{alSym("buf"), alSym("i64"), []any{alSym("call"), "rt_w1s_mmap_anon", alSym("cap"), 1}},
	}, []any{
		alSym("if"),
		[]any{alSym("<="), alSym("buf"), 0},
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
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
		0,
		alSym("buf"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
		0,
		alSym("cap"),
	}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("n"), alSym("i64"), 0},
			[]any{alSym("got"), alSym("i64"), 0},
			[]any{alSym("failed"), alSym("i64"), 0},
			[]any{alSym("peek_buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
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
							[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}},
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
						[]any{alSym("sys"), alSym("recvfrom"), alSym("fd"), alSym("peek_buf"), alSym("want"), 66, 0, 0},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("rc"), -11},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wms"), alSym("i64"), -1}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("deadline"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("left"),
										alSym("i64"),
										[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("left"), 0},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("failed"), 1}, []any{alSym("break")}},
								},
								[]any{
									alSym("set!"),
									alSym("wms"),
									[]any{alSym("sdiv"), []any{alSym("+"), alSym("left"), 999999}, 1000000},
								},
								[]any{alSym("if"), []any{alSym("<"), alSym("wms"), 1}, []any{alSym("set!"), alSym("wms"), 1}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ev"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_acr_reactor_wait_fd_key",
										alSym("fd"),
										1,
										alSym("wms"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), 1, 62},
											[]any{alSym("+"), []any{alSym("sar"), alSym("hw"), 3}, 1},
										},
									},
								},
							},
							[]any{alSym("if"), []any{alSym(">"), alSym("ev"), 0}, []any{alSym("continue")}},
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
							[]any{alSym("off"), alSym("i64"), 0},
							[]any{alSym("c_err"), alSym("i64"), 0},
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
											[]any{alSym("+"), []any{alSym("+"), alSym("buf"), alSym("n")}, alSym("off")},
											[]any{alSym("-"), alSym("consume"), alSym("off")},
											64,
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
											[]any{alSym("and"), []any{alSym(">="), alSym("deadline"), 0}, []any{alSym("<="), []any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}}, 0}},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("c_err"), 1}, []any{alSym("break")}},
										},
										[]any{alSym("continue")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("crc"), -11},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("wms"), alSym("i64"), -1}},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("deadline"), 0},
											[]any{alSym("let"), []any{[]any{alSym("left"), alSym("i64"), []any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}}}}, []any{alSym("if"), []any{alSym("<="), alSym("left"), 0}, []any{alSym("progn"), []any{alSym("set!"), alSym("c_err"), 1}, []any{alSym("break")}}}, []any{alSym("set!"), alSym("wms"), []any{alSym("sdiv"), []any{alSym("+"), alSym("left"), 999999}, 1000000}}, []any{alSym("if"), []any{alSym("<"), alSym("wms"), 1}, []any{alSym("set!"), alSym("wms"), 1}}},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("ev"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_wait_fd_key", alSym("fd"), 1, alSym("wms"), []any{alSym("or"), []any{alSym("shl"), 1, 62}, []any{alSym("+"), []any{alSym("sar"), alSym("hw"), 3}, 1}}}}},
											[]any{alSym("if"), []any{alSym(">"), alSym("ev"), 0}, []any{alSym("continue")}},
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
		[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("fd"), 1},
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
			[]any{alSym("set!"), alSym("n"), []any{alSym("-"), alSym("n"), 1}},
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
	}}}}}}}
}

// Emit the line-read entry points, the shared writer, write entry points and close.
// local
func xaAcrReactorUnixWriteRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_unix_read_line",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_acr_ux_read_line_impl", alSym("h"), 16777216, -1},
		},
		[]any{
			alSym("routine"),
			"rt_acr_unix_read_line_bounded",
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
					[]any{alSym("tailcall"), "rt_acr_ux_read_line_impl", alSym("h"), alSym("mb"), alSym("tm")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_ux_write_impl",
			[]any{
				[]any{alSym("h"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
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
						alSym("let"),
						[]any{[]any{alSym("deadline"), alSym("i64"), -1}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("tmo_ms"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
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
									alSym("let-mv"),
									[]any{[]any{alSym("dl"), alSym("i64")}, []any{alSym("ovf"), alSym("b1")}},
									[]any{alSym("add-ovf"), alSym("now"), []any{alSym("*"), alSym("tmo_ms"), 1000000}},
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
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("slen"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
										8,
									},
								},
								[]any{alSym("off"), alSym("i64"), 0},
								[]any{alSym("ok"), alSym("i64"), 1},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("off"), alSym("slen")},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("deadline"), 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("<="),
											[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}},
											0,
										},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("p"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
												alSym("off"),
											},
										},
										[]any{
											alSym("rc"),
											alSym("i64"),
											[]any{
												alSym("sys"),
												alSym("sendto"),
												alSym("fd"),
												alSym("p"),
												[]any{alSym("-"), alSym("slen"), alSym("off")},
												16448,
												0,
												0,
											},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), -11},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("wms"), alSym("i64"), -1}},
											[]any{
												alSym("if"),
												[]any{alSym(">="), alSym("deadline"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("left"),
															alSym("i64"),
															[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("<="), alSym("left"), 0},
														[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
													},
													[]any{
														alSym("set!"),
														alSym("wms"),
														[]any{alSym("sdiv"), []any{alSym("+"), alSym("left"), 999999}, 1000000},
													},
													[]any{alSym("if"), []any{alSym("<"), alSym("wms"), 1}, []any{alSym("set!"), alSym("wms"), 1}},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ev"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_acr_reactor_wait_fd_key",
															alSym("fd"),
															4,
															alSym("wms"),
															[]any{
																alSym("or"),
																[]any{alSym("shl"), 1, 62},
																[]any{alSym("+"), []any{alSym("sar"), alSym("hw"), 3}, 1},
															},
														},
													},
												},
												[]any{alSym("if"), []any{alSym(">"), alSym("ev"), 0}, []any{alSym("continue")}},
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
									[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
								},
							},
							[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("fd"), 1},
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
		[]any{
			alSym("routine"),
			"rt_acr_unix_write",
			[]any{[]any{alSym("h"), alSym("val")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_ux_sb_chk"},
			[]any{alSym("tailcall"), "rt_acr_ux_write_impl", alSym("h"), alSym("s"), -1},
		},
		[]any{
			alSym("routine"),
			"rt_acr_unix_write_bounded",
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
				[]any{[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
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
					[]any{alSym("tailcall"), "rt_acr_ux_write_impl", alSym("h"), alSym("s"), alSym("tm")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_unix_close",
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
					alSym("let*"),
					[]any{
						[]any{alSym("uh"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
						[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_w1s_ux_fd_get", alSym("uh"), 1}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("sys-void"), alSym("shutdown"), alSym("fd"), 2},
					[]any{
						alSym("call-void"),
						"rt_acr_reactor_cancel_key",
						[]any{alSym("or"), []any{alSym("shl"), 1, 62}, []any{alSym("+"), alSym("uh"), 1}},
					},
					[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("fd"), 1},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
			},
		},
	}
}

// Return Alien-S v2 routines for all 8 non-blocking green-actor unix-* builtins.
func xaAcrReactorUnixRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorUnixListenRoutines(),
			xaAcrReactorUnixConnectRoutines(),
			xaAcrReactorUnixReadRoutines(),
			xaAcrReactorUnixWriteRoutines(),
		},
	)
}

// Emit the owned handle table lock, publication, slot lookup and liveness checks.
// local
func xaAcrReactorTcpTableRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_lock_ptr",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("+"),
					[]any{alSym("sym-addr"), "acr_tcp_fd_locks"},
					[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 63}, 6},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_publish",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_acr_tcp_fd_publish_kind", alSym("fd"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_publish_stream",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_acr_tcp_fd_publish_kind", alSym("fd"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_publish_kind",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("kind"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("u>="), alSym("fd"), 1048576}},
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
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("init_lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_tcp_fd_lock"}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("init_lk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tbl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tbl"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("tbl"),
								[]any{alSym("sys"), alSym("mmap"), 0, 67108864, 3, 16418, -1, 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("tbl"), 0}, []any{alSym("u>"), alSym("tbl"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("init_lk")},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("linux-kernel"), []any{alSym("call"), "rt_acr_madvise", alSym("tbl"), 67108864, 15}},
								[]any{alSym("portable"), []any{alSym("progn")}},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("apple"), []any{alSym("progn")}},
								[]any{alSym("android"), []any{alSym("progn")}},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("portable"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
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
											[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
											[]any{alSym("=="), []any{alSym("call"), "rt_acr_sys_membarrier", 16, 0}, 0},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("pins"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 16384, 3, 34, -1, 0}}},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym(">"), alSym("pins"), 0},
													[]any{alSym("u<="), alSym("pins"), -4096},
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store-rel"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins_raw"}},
														0,
														alSym("pins"),
													},
													[]any{
														alSym("store-rel"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
														0,
														alSym("pins"),
													},
												},
											},
										},
									},
								},
							},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0, alSym("tbl")},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("init_lk")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("start"), alSym("i64"), []any{alSym("and"), alSym("fd"), 1048575}},
							[]any{alSym("step"), alSym("i64"), 0},
							[]any{alSym("h"), alSym("i64"), -1},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("step"), 1048576},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("i"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), alSym("start"), alSym("step")}, 1048575},
									},
									[]any{
										alSym("ep"),
										alSym("i64"),
										[]any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("i"), 6}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
										0,
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("i")}}},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
												0,
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("gen"),
														alSym("i64"),
														[]any{
															alSym("and"),
															[]any{
																alSym("+"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
																1,
															},
															1099511627775,
														},
													},
													[]any{
														alSym("hip"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_hi"}},
													},
													[]any{alSym("want_hi"), alSym("i64"), []any{alSym("+"), alSym("i"), 1}},
												},
												[]any{alSym("if"), []any{alSym("=="), alSym("gen"), 0}, []any{alSym("set!"), alSym("gen"), 1}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), []any{alSym("load-acq"), alSym("i64"), alSym("hip"), 0}, alSym("want_hi")},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("cur_hi"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("hip"), 0}}},
														[]any{alSym("if"), []any{alSym(">="), alSym("cur_hi"), alSym("want_hi")}, []any{alSym("break")}},
														[]any{
															alSym("let-mv"),
															[]any{[]any{alSym("_oh"), alSym("i64")}, []any{alSym("ok_h"), alSym("b1")}},
															[]any{alSym("cas"), alSym("i64"), alSym("hip"), 0, alSym("cur_hi"), alSym("want_hi")},
															[]any{alSym("if"), alSym("ok_h"), []any{alSym("break")}},
														},
													},
												},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0, alSym("gen")},
												[]any{alSym("call-void"), "rt_acr_upb_spill_drop", alSym("ep")},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16, 0},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24, alSym("kind")},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 48, 0},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 56, 0},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ep")},
													8,
													[]any{alSym("+"), alSym("fd"), 1},
												},
												[]any{
													alSym("set!"),
													alSym("h"),
													[]any{alSym("or"), alSym("i"), []any{alSym("shl"), alSym("gen"), 20}},
												},
											},
										},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym(">="), alSym("h"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("step"), []any{alSym("+"), alSym("step"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("h"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("h"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_slot_locked",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("h"), 1048576},
					[]any{alSym("u>="), alSym("h"), 1152921504606846976},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("ep"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("tbl"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
							},
						},
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("and"), alSym("st"), 2097151}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2097152}, 0},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
								[]any{alSym("shr"), alSym("h"), 20},
							},
						},
						[]any{alSym("ret"), 0},
					},
					[]any{alSym("ret"), alSym("ep")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_live_p",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("h"), 1048576},
					[]any{alSym("u>="), alSym("h"), 1152921504606846976},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("ep"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("tbl"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
							},
						},
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
						},
						[]any{
							alSym("gen"),
							alSym("i64"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2097151}, 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("st"), 2097152}, 0},
								[]any{alSym("=="), alSym("gen"), []any{alSym("shr"), alSym("h"), 20}},
							},
							1,
							0,
						},
					},
				},
			},
		},
	}
}

// Emit asymmetric-barrier per-worker hazard unpin helper.
// local
func xaAcrReactorTcpPinRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_unpin_cur",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pins"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins_raw"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("pins"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cw"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cw"), 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("pins"),
										[]any{
											alSym("shl"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
											6,
										},
									},
								},
								0,
								0,
							},
						},
					},
				},
			},
		},
	}
}

// Emit handle reference get and take routines.
// local
func xaAcrReactorTcpRefRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_get",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("h"), 1048576},
					[]any{alSym("u>="), alSym("h"), 1152921504606846976},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ep"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("tbl"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
							},
						},
						[]any{alSym("want_gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 20}},
						[]any{alSym("fd_res"), alSym("i64"), -1},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("done"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("and"), alSym("st"), 2097151}, 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2097152}, 0},
									[]any{
										alSym(">="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("st"), 23}, 268435455},
										268435454,
									},
								},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
									alSym("want_gen"),
								},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("st"), 8388608}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("and"), alSym("st"), 4194304}, 0},
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
											1,
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
												0,
											},
											0,
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("bc"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("st"), 51}, 7}}},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("bc"), 4},
											[]any{alSym("set!"), alSym("nxt"), []any{alSym("+"), alSym("nxt"), 2251799813685248}},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("cw_p"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
															0,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("cw_p"), 0},
													[]any{
														alSym("let*"),
														[]any{
															[]any{
																alSym("ow"),
																alSym("i64"),
																[]any{
																	alSym("+"),
																	[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw_p")}, 72},
																	1,
																},
															},
															[]any{
																alSym("rfd"),
																alSym("i64"),
																[]any{alSym("-"), []any{alSym("and"), alSym("st"), 2097151}, 1},
															},
															[]any{
																alSym("fdst_p"),
																alSym("i64"),
																[]any{
																	alSym("if"),
																	[]any{alSym("u<"), alSym("rfd"), 1048576},
																	[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}}, 0},
																	0,
																},
															},
															[]any{
																alSym("cell"),
																alSym("i64"),
																[]any{
																	alSym("if"),
																	[]any{alSym("!="), alSym("fdst_p"), 0},
																	[]any{alSym("and"), []any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("fdst_p"), 16}, []any{alSym("shl"), alSym("rfd"), 6}}}, 0}, 65535},
																	0,
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("and"), []any{alSym(">"), alSym("ow"), 0}, []any{alSym("<="), alSym("ow"), 256}},
															[]any{
																alSym("if"),
																[]any{
																	alSym("or"),
																	[]any{alSym("=="), alSym("cell"), alSym("ow")},
																	[]any{alSym("and"), []any{alSym("=="), alSym("cell"), 0}, []any{alSym(">="), alSym("bc"), 5}},
																},
																[]any{
																	alSym("set!"),
																	alSym("nxt"),
																	[]any{alSym("or"), alSym("nxt"), []any{alSym("or"), 4194304, []any{alSym("shl"), alSym("ow"), 54}}},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("and"), []any{alSym("=="), alSym("cell"), 0}, []any{alSym("<"), alSym("bc"), 5}},
																	[]any{alSym("set!"), alSym("nxt"), []any{alSym("+"), alSym("nxt"), 2251799813685248}},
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
									alSym("let-mv"),
									[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ep")},
										8,
										alSym("st"),
										alSym("nxt"),
									},
									[]any{
										alSym("if"),
										alSym("ok"),
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("g2"),
													alSym("i64"),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("g2"), alSym("want_gen")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("set!"),
														alSym("fd_res"),
														[]any{alSym("-"), []any{alSym("and"), alSym("st"), 2097151}, 1},
													},
													[]any{alSym("set!"), alSym("done"), 1},
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("call-void"),
														"rt_acr_tcp_fd_put",
														[]any{
															alSym("or"),
															[]any{alSym("and"), alSym("h"), 1048575},
															[]any{alSym("shl"), alSym("g2"), 20},
														},
													},
													[]any{alSym("ret"), -1},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("fd_res")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_take",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("h")}}},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ep"), alSym("i64"), 0},
						[]any{alSym("fd_res"), alSym("i64"), -1},
						[]any{alSym("was_pinned"), alSym("i64"), 0},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("done"), 0},
						[]any{alSym("set!"), alSym("ep"), []any{alSym("call"), "rt_acr_tcp_fd_slot_locked", alSym("h")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ep"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("ret"), -1},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
								},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{
									alSym("cas"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ep")},
									8,
									alSym("st"),
									[]any{alSym("+"), []any{alSym("or"), alSym("st"), 2097152}, 8388608},
								},
								[]any{
									alSym("if"),
									alSym("ok"),
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
												2,
											},
											[]any{alSym("call-void"), "rt_acr_upb_spill_drop", alSym("ep")},
										},
										[]any{
											alSym("set!"),
											alSym("was_pinned"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("st"), 4194304}, 0},
												[]any{alSym("and"), []any{alSym("shr"), alSym("st"), 54}, 511},
												0,
											},
										},
										[]any{
											alSym("set!"),
											alSym("fd_res"),
											[]any{alSym("-"), []any{alSym("and"), alSym("st"), 2097151}, 1},
										},
										[]any{alSym("set!"), alSym("done"), 1},
									},
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("was_pinned"), 0},
							[]any{alSym("<="), alSym("was_pinned"), 256},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cw_c"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
										0,
									},
								},
								[]any{
									alSym("my_ow"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("cw_c"), 0},
										[]any{
											alSym("+"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw_c")}, 72},
											1,
										},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("was_pinned"), alSym("my_ow")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pins"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins_raw"}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("pins"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("<"), []any{alSym("call"), "rt_acr_sys_membarrier", 8, 0}, 0},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}}},
													[]any{
														alSym("store-rel"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
														0,
														0,
													},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 1000000},
													[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ps"),
														alSym("i64"),
														[]any{
															alSym("+"),
															alSym("pins"),
															[]any{alSym("shl"), []any{alSym("-"), alSym("was_pinned"), 1}, 6},
														},
													},
													[]any{alSym("sp"), alSym("i64"), 0},
												},
												[]any{
													alSym("while"),
													[]any{
														alSym("=="),
														[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0},
														alSym("h"),
													},
													[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 1}},
													[]any{
														alSym("if"),
														[]any{alSym(">="), alSym("sp"), 1024},
														[]any{
															alSym("progn"),
															[]any{alSym("sys-void"), alSym("sched_yield")},
															[]any{alSym("set!"), alSym("sp"), 0},
														},
														[]any{alSym("spin-hint")},
													},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("fd_res")},
				},
			},
		},
	}
}

// Emit handle reference release (split cold closing path from fast register-only CAS) and deadline helper.
// local
func xaAcrReactorTcpPutRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_put_close",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
							0,
						},
					},
					[]any{
						alSym("ep"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("tbl"),
							[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
						},
					},
					[]any{alSym("want_gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 20}},
					[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("h")}},
					[]any{alSym("done"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("done"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("cfd"), alSym("i64"), -1},
							[]any{
								alSym("dgram"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
										2,
									},
									1,
									0,
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("st2"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
								},
								[]any{
									alSym("refs2"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("st2"), 23}, 268435455},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("and"), alSym("st2"), 2097151}, 0},
									[]any{alSym("=="), alSym("refs2"), 0},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
										alSym("want_gen"),
									},
								},
								[]any{alSym("set!"), alSym("done"), 1},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("and"), alSym("st2"), 2097152}, 0},
										[]any{alSym("=="), alSym("refs2"), 1},
									},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8, alSym("st2"), 0},
										[]any{
											alSym("if"),
											alSym("ok"),
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_acr_upb_spill_drop", alSym("ep")},
												[]any{
													alSym("set!"),
													alSym("cfd"),
													[]any{alSym("-"), []any{alSym("and"), alSym("st2"), 2097151}, 1},
												},
												[]any{alSym("set!"), alSym("done"), 1},
											},
										},
									},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{
											alSym("cas"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("ep")},
											8,
											alSym("st2"),
											[]any{alSym("-"), alSym("st2"), 8388608},
										},
										[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("done"), 1}},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("cfd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("cfd"), alSym("dgram")},
								[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_fd_put",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("h"), 1048576},
					[]any{alSym("u>="), alSym("h"), 1152921504606846976},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ep"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("tbl"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
							},
						},
						[]any{alSym("want_gen"), alSym("i64"), []any{alSym("shr"), alSym("h"), 20}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
								},
								[]any{
									alSym("refs"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("st"), 23}, 268435455},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("and"), alSym("st"), 2097151}, 0},
									[]any{alSym("=="), alSym("refs"), 0},
									[]any{
										alSym("!="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
										alSym("want_gen"),
									},
								},
								[]any{alSym("ret")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2097152}, 0},
									[]any{alSym("=="), alSym("refs"), 1},
								},
								[]any{alSym("tailcall"), "rt_acr_tcp_fd_put_close", alSym("h")},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{
									alSym("cas"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ep")},
									8,
									alSym("st"),
									[]any{alSym("-"), alSym("st"), 8388608},
								},
								[]any{alSym("if"), alSym("ok"), []any{alSym("ret")}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_net_wait_dl",
			[]any{[]any{alSym("deadline"), alSym("i64")}, []any{alSym("tmo_ms"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), -1, -1}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dl0"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("deadline"), 0},
								[]any{
									alSym("+"),
									alSym("now"),
									[]any{
										alSym("*"),
										[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
										1000000,
									},
								},
								alSym("deadline"),
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("left"), alSym("i64"), []any{alSym("-"), alSym("dl0"), alSym("now")}}},
						[]any{alSym("if"), []any{alSym("<="), alSym("left"), 0}, []any{alSym("ret"), -1, -1}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("wms"),
									alSym("i64"),
									[]any{alSym("sdiv"), []any{alSym("+"), alSym("left"), 999999}, 1000000},
								},
							},
							[]any{
								alSym("ret"),
								alSym("dl0"),
								[]any{
									alSym("+"),
									alSym("now"),
									[]any{
										alSym("*"),
										[]any{alSym("if"), []any{alSym("<"), alSym("wms"), 1}, 1, alSym("wms")},
										1000000,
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

// Emit the owner-epoch CAS that lib/acr_tls.aln uses to reject stale or handed-off TLS connection states.
// local
func xaAcrReactorTcpOwnerRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_owner_cas",
			[]any{
				[]any{alSym("fd_val"), alSym("val")},
				[]any{alSym("lane_val"), alSym("val")},
				[]any{alSym("expect_val"), alSym("val")},
				[]any{alSym("new_val"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
					[]any{alSym("lw"), alSym("i64"), []any{alSym("val->i64"), alSym("lane_val")}},
					[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("expect_val")}},
					[]any{alSym("nw"), alSym("i64"), []any{alSym("val->i64"), alSym("new_val")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("or"), alSym("fw"), alSym("ew")}, alSym("nw")},
							7,
						},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("lw"), 8},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym(">"), alSym("ew"), -16},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("nw"), -8},
								[]any{
									alSym("or"),
									[]any{alSym(">"), alSym("nw"), -16},
									[]any{alSym("!="), alSym("nw"), []any{alSym("-"), alSym("ew"), 8}},
								},
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), []any{alSym("!="), alSym("lw"), 0}, []any{alSym("!="), alSym("lw"), 16}},
							[]any{alSym("<"), alSym("ew"), 0},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("nw"), -8},
								[]any{
									alSym("not"),
									[]any{alSym("and"), []any{alSym("=="), alSym("lw"), 0}, []any{alSym("=="), alSym("nw"), -16}},
								},
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("nw"), 0},
									[]any{alSym("!="), alSym("nw"), []any{alSym("+"), alSym("ew"), 8}},
								},
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
						[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
										0,
									},
									[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
								},
							},
							[]any{
								alSym("at"),
								alSym("i64"),
								[]any{alSym("+"), alSym("ep"), []any{alSym("if"), []any{alSym("=="), alSym("lw"), 16}, 56, 48}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("lw"), 16},
								[]any{
									alSym(">"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 48},
									-16,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("at")},
								0,
								alSym("ew"),
								alSym("nw"),
							},
							[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
							[]any{alSym("ret"), []any{alSym("if"), alSym("ok"), []any{alSym("true")}, []any{nil}}},
						},
					},
				},
			},
		},
	}
}

// Emit the connect wait and IPv4 listen variants.
// local
func xaAcrReactorTcpListenRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_connect_wait",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("deadline"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("so_err"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("optlen"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("pfd"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wms"), alSym("i64"), -1}},
						[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("tmo_ms"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("left"),
										alSym("i64"),
										[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}},
									},
								},
								[]any{alSym("if"), []any{alSym("<="), alSym("left"), 0}, []any{alSym("ret"), 0}},
								[]any{
									alSym("set!"),
									alSym("wms"),
									[]any{alSym("sdiv"), []any{alSym("+"), alSym("left"), 999999}, 1000000},
								},
								[]any{alSym("if"), []any{alSym("<"), alSym("wms"), 1}, []any{alSym("set!"), alSym("wms"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("<="),
								[]any{alSym("call"), "rt_acr_reactor_wait_fd", alSym("fd"), 4, alSym("wms")},
								0,
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("so_err")},
							0,
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("optlen")},
							0,
							[]any{alSym("trunc"), alSym("i32"), 4},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("apple"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("<"),
											[]any{alSym("call"), "rt_pal_getsockopt", alSym("fd"), 1, 4, alSym("so_err"), alSym("optlen")},
											0,
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("so_err")}, 0},
											},
											0,
										},
									},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("<"),
											[]any{alSym("sys"), alSym("getsockopt"), alSym("fd"), 1, 4, alSym("so_err"), alSym("optlen")},
											0,
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("so_err")}, 0},
											},
											0,
										},
									},
									[]any{alSym("ret"), 0},
								},
							},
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
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 0},
						[]any{
							alSym("if"),
							[]any{alSym(">"), []any{alSym("sys"), alSym("ppoll"), alSym("pfd"), 1, alSym("ts"), 0, 8}, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rev"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("pfd")}, 6},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 24}, 0},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 4}, 0},
									[]any{alSym("ret"), 1},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_listen_publish",
			[]any{[]any{alSym("lfd"), alSym("i64")}, []any{alSym("salen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sa_out_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
					[]any{alSym("alen_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_out_i")}, 0, 32},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("alen_i")},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("salen")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("<"),
						[]any{alSym("call"), "rt_acr_sys_getsockname", alSym("lfd"), alSym("sa_out_i"), alSym("alen_i")},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hi"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_out_i")}, 2},
							},
						},
						[]any{
							alSym("lo"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_out_i")}, 3},
							},
						},
						[]any{
							alSym("bport"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("hi"), 8}, alSym("lo")},
						},
						[]any{alSym("pub"), alSym("val"), []any{alSym("call"), "rt_acr_tcp_fd_publish", alSym("lfd")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("pub")}, 7},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("tailcall"),
						"rt_b_cons",
						alSym("pub"),
						[]any{alSym("fix-word"), []any{alSym("shl"), alSym("bport"), 3}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_listen",
			[]any{[]any{alSym("port_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("raw_p"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
						[]any{
							alSym("bind_ip"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("raw_p"), 0}, 0, 16777343},
						},
						[]any{
							alSym("port"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("raw_p"), 0},
								[]any{alSym("-"), 0, alSym("raw_p")},
								alSym("raw_p"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("port"), 0}, []any{alSym(">"), alSym("port"), 65535}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("lfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 2, 526337, 0}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("lfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
								[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("one_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 1},
							},
							[]any{alSym("sys-void"), alSym("setsockopt"), alSym("lfd"), 1, 2, alSym("one_i"), 4},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 16},
							[]any{
								alSym("store"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								0,
								[]any{alSym("trunc"), alSym("i16"), 2},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								2,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								3,
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								4,
								[]any{alSym("trunc"), alSym("i32"), alSym("bind_ip")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("bind"), alSym("lfd"), alSym("sa_i"), 16}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("listen"), alSym("lfd"), 4096}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("tailcall"), "rt_acr_tcp_listen_publish", alSym("lfd"), 16},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_listen_reuseport",
			[]any{[]any{alSym("port_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("raw_p"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
						[]any{
							alSym("bind_ip"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("raw_p"), 0}, 0, 16777343},
						},
						[]any{
							alSym("port"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("raw_p"), 0},
								[]any{alSym("-"), 0, alSym("raw_p")},
								alSym("raw_p"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("port"), 0}, []any{alSym(">"), alSym("port"), 65535}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("lfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 2, 526337, 0}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("lfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
								[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("one_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 1},
							},
							[]any{alSym("sys-void"), alSym("setsockopt"), alSym("lfd"), 1, 2, alSym("one_i"), 4},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{alSym("sys"), alSym("setsockopt"), alSym("lfd"), 1, 15, alSym("one_i"), 4},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 16},
							[]any{
								alSym("store"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								0,
								[]any{alSym("trunc"), alSym("i16"), 2},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								2,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								3,
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								4,
								[]any{alSym("trunc"), alSym("i32"), alSym("bind_ip")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("bind"), alSym("lfd"), alSym("sa_i"), 16}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("listen"), alSym("lfd"), 4096}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("tailcall"), "rt_acr_tcp_listen_publish", alSym("lfd"), 16},
						},
					},
				},
			},
		},
	}
}

// Emit IPv6 reuseport listen, accept, connect and the read entry point.
// local
func xaAcrReactorTcpAcceptRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp6_listen_reuseport",
			[]any{[]any{alSym("port_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("raw_p"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
						[]any{
							alSym("loopback"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("raw_p"), 0}, 0, 1},
						},
						[]any{
							alSym("port"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("raw_p"), 0},
								[]any{alSym("-"), 0, alSym("raw_p")},
								alSym("raw_p"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("port"), 0}, []any{alSym(">"), alSym("port"), 65535}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("lfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 10, 526337, 0}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("lfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
								[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("one_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 1},
							},
							[]any{alSym("sys-void"), alSym("setsockopt"), alSym("lfd"), 1, 2, alSym("one_i"), 4},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{alSym("sys"), alSym("setsockopt"), alSym("lfd"), 1, 15, alSym("one_i"), 4},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 28},
							[]any{
								alSym("store"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								0,
								[]any{alSym("trunc"), alSym("i16"), 10},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								2,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								3,
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("loopback"), 0},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									23,
									[]any{alSym("trunc"), alSym("i8"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("bind"), alSym("lfd"), alSym("sa_i"), 28}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("listen"), alSym("lfd"), 4096}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("tailcall"), "rt_acr_tcp_listen_publish", alSym("lfd"), 28},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_accept",
			[]any{[]any{alSym("lfd_val"), alSym("val")}, []any{alSym("timeout_ms_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lw"), alSym("i64"), []any{alSym("val->i64"), alSym("lfd_val")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("lw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("lh"), alSym("i64"), []any{alSym("sar"), alSym("lw"), 3}},
						[]any{alSym("lfd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("lh")}},
						[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("lfd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, 0, -1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cfd"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_upb_accept",
									alSym("lh"),
									alSym("lfd"),
									alSym("tmo_ms"),
									alSym("dp"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cfd"), -1000},
							[]any{
								alSym("set!"),
								alSym("cfd"),
								[]any{
									alSym("call"),
									"rt_acr_tcp_accept_poll",
									alSym("lh"),
									alSym("lfd"),
									alSym("tmo_ms"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, 0},
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("lh")},
						[]any{alSym("if"), []any{alSym("<"), alSym("cfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{alSym("tailcall"), "rt_acr_tcp_accept_publish", alSym("cfd")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_accept_poll",
			[]any{
				[]any{alSym("lh"), alSym("i64")},
				[]any{alSym("lfd"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("dl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("deadline"), alSym("i64"), alSym("dl")},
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
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("act"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
								2,
							},
						},
						[]any{alSym("ret"), -4},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("lh")}, 0},
						[]any{alSym("ret"), -9},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("saved"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_upb_accept_saved", alSym("lh"), -1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("saved"), 0},
							[]any{
								alSym("tailcall"),
								"rt_acr_upb_accept_result",
								alSym("act"),
								alSym("lh"),
								alSym("lfd"),
								[]any{alSym("+"), alSym("saved"), 1},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("epp"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tmo_ms"), 0},
									0,
									[]any{alSym("call"), "rt_acr_reactor_fdep_ptr", alSym("lfd")},
								},
							},
							[]any{
								alSym("tok"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("u<"), alSym("lfd"), 1048576},
									[]any{
										alSym("+"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("epp"), 0},
											0,
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("epp")}, 0},
											},
										},
										1,
									},
									0,
								},
							},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("accept4"), alSym("lfd"), 0, 0, 526336},
							},
							[]any{alSym("wdl"), alSym("i64"), -1},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("=="), alSym("tmo_ms"), 0}},
							[]any{alSym("ret"), alSym("rc")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("tmo_ms"), 0},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
								[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
								[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
								[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
								[]any{
									alSym("<="),
									[]any{
										alSym("call"),
										"rt_acr_reactor_wait_fd_tok",
										alSym("lfd"),
										1,
										alSym("wdl"),
										[]any{alSym("+"), alSym("lh"), 1},
										alSym("tok"),
									},
									0,
								},
							},
							[]any{alSym("ret"), -11},
						},
					},
				},
				[]any{alSym("ret"), -11},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_accept_publish",
			[]any{[]any{alSym("cfd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}}},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("one_i")},
					0,
					[]any{alSym("trunc"), alSym("i32"), 1},
				},
				[]any{alSym("sys-void"), alSym("setsockopt"), alSym("cfd"), 6, 1, alSym("one_i"), 4},
				[]any{alSym("tailcall"), "rt_acr_tcp_fd_publish_stream", alSym("cfd")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_connect",
			[]any{
				[]any{alSym("host_str"), alSym("val")},
				[]any{alSym("port_val"), alSym("val")},
				[]any{alSym("timeout_ms_val"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("host_str")}},
					[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ho"), alSym("i64"), []any{alSym("-"), alSym("hw"), 2}},
						[]any{
							alSym("hlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ho")}, 8},
						},
						[]any{alSym("port"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
						[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("port"), 1}, []any{alSym(">"), alSym("port"), 65535}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ip"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w2p_parse_ipv4", []any{alSym("+"), alSym("ho"), 16}, alSym("hlen")},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("ip"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 2, 526337, 0}}},
							[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
									[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
									[]any{alSym("deadline"), alSym("i64"), -1},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("one_i")},
									0,
									[]any{alSym("trunc"), alSym("i32"), 1},
								},
								[]any{alSym("sys-void"), alSym("setsockopt"), alSym("fd"), 6, 1, alSym("one_i"), 4},
								[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 16},
								[]any{
									alSym("store"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									0,
									[]any{alSym("trunc"), alSym("i16"), 2},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									2,
									[]any{
										alSym("trunc"),
										alSym("i8"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									3,
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									4,
									[]any{alSym("trunc"), alSym("i32"), alSym("ip")},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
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
											[]any{
												[]any{
													alSym("tc"),
													alSym("i64"),
													[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
												},
											},
											[]any{
												alSym("set!"),
												alSym("deadline"),
												[]any{alSym("+"), alSym("now"), []any{alSym("*"), alSym("tc"), 1000000}},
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
											[]any{alSym("sys"), alSym("connect"), alSym("fd"), alSym("sa_i"), 16},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), 0},
										[]any{alSym("tailcall"), "rt_acr_tcp_fd_publish_stream", alSym("fd")},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("rc"), -115},
											[]any{alSym("=="), alSym("rc"), -114},
											[]any{alSym("=="), alSym("rc"), -4},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_acr_connect_wait", alSym("fd"), alSym("tmo_ms"), alSym("deadline")},
													0,
												},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{alSym("tailcall"), "rt_acr_tcp_fd_publish_stream", alSym("fd")},
										},
									},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Emit the TCP read entry point with direct worker-pinned fast dispatch.
// local
func xaAcrReactorTcpReadEntryRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_read",
			[]any{
				[]any{alSym("fd_val"), alSym("val")},
				[]any{alSym("max_bytes_val"), alSym("val")},
				[]any{alSym("timeout_ms_val"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cw"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cw"), 0},
					[]any{
						alSym("tailcall"),
						"rt_acr_tcp_read_stk",
						alSym("fd_val"),
						alSym("max_bytes_val"),
						alSym("timeout_ms_val"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
						[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("max_bytes_val")}},
						[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("or"), alSym("fw"), alSym("mw")}, alSym("tw")},
								7,
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("max_b"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
								[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("max_b"), 0},
									[]any{alSym("<="), alSym("max_b"), 65536},
									[]any{alSym(">="), alSym("th"), 1048576},
									[]any{alSym("u<"), alSym("th"), 1152921504606846976},
									[]any{
										alSym("=="),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
											0,
										},
										0,
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pins"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
												0,
											},
										},
										[]any{
											alSym("tbl_p"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("pins"), 0}, []any{alSym("!="), alSym("tbl_p"), 0}},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("st0"),
													alSym("i64"),
													[]any{
														alSym("load-acq"),
														alSym("i64"),
														[]any{
															alSym("i64->ptr"),
															[]any{
																alSym("+"),
																alSym("tbl_p"),
																[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
															},
														},
														8,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("!="), []any{alSym("and"), alSym("st0"), 4194304}, 0},
													[]any{
														alSym("=="),
														[]any{alSym("and"), []any{alSym("shr"), alSym("st0"), 54}, 511},
														[]any{
															alSym("+"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
															1,
														},
													},
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
															[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 8}, 0},
														},
														[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
													},
													[]any{
														alSym("tailcall"),
														"rt_acr_tcp_read_pinned",
														alSym("th"),
														alSym("max_b"),
														[]any{alSym("sar"), alSym("tw"), 3},
														alSym("pins"),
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
					alSym("tailcall"),
					"rt_acr_tcp_read_core",
					alSym("fd_val"),
					alSym("max_bytes_val"),
					alSym("timeout_ms_val"),
					0,
				},
			},
		},
	}
}

// Emit TCP write, sendfile entry and transfer liveness and deadline helpers.
// local
func xaAcrReactorTcpWriteRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_write_slow",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("data_str"), alSym("val")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("off0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data_str")}, 2}},
							8,
						},
					},
					[]any{alSym("deadline"), alSym("i64"), -1},
					[]any{alSym("off"), alSym("i64"), alSym("off0")},
					[]any{alSym("ok"), alSym("i64"), 1},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("off"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("u"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_acr_upb_write",
									alSym("th"),
									alSym("fd"),
									alSym("data_str"),
									alSym("tmo_ms"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("val->i64"), alSym("u")}, -8},
							[]any{alSym("ret"), alSym("u")},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("slen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data_str")}, 2}, 16},
									alSym("off"),
								},
							},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("sendto"),
									alSym("fd"),
									alSym("p"),
									[]any{alSym("-"), alSym("slen"), alSym("off")},
									16448,
									0,
									0,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -11},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tmo_ms"), 0},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
										[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
										[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
										[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<="),
										[]any{
											alSym("call"),
											"rt_acr_reactor_wait_fd_dl",
											alSym("fd"),
											4,
											alSym("wdl"),
											[]any{alSym("+"), alSym("th"), 1},
										},
										0,
									},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("rc"), 0},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
						},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("ok"), 0},
						[]any{alSym("fix-word"), []any{alSym("shl"), alSym("off"), 3}},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_write_pinned",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("data_str"), alSym("val")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("pins"), alSym("i64")},
				[]any{alSym("cw"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("wid"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
						},
						[]any{
							alSym("ep"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("tbl"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
							},
						},
						[]any{
							alSym("ps"),
							alSym("i64"),
							[]any{alSym("+"), alSym("pins"), []any{alSym("shl"), alSym("wid"), 6}},
						},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, alSym("th")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2097151}, 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("st"), 6291456}, 4194304},
								[]any{
									alSym("=="),
									[]any{alSym("and"), []any{alSym("shr"), alSym("st"), 54}, 511},
									[]any{alSym("+"), alSym("wid"), 1},
								},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
									[]any{alSym("shr"), alSym("th"), 20},
								},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 40},
									0,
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
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data_str")}, 2}},
											8,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("slen"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
										[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("fd"),
											alSym("i64"),
											[]any{alSym("-"), []any{alSym("and"), alSym("st"), 2097151}, 1},
										},
										[]any{alSym("rc"), alSym("i64"), -4},
									},
									[]any{
										alSym("while"),
										[]any{alSym("=="), alSym("rc"), -4},
										[]any{
											alSym("set!"),
											alSym("rc"),
											[]any{
												alSym("sys"),
												alSym("sendto"),
												alSym("fd"),
												[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data_str")}, 2}, 16},
												alSym("slen"),
												16448,
												0,
												0,
											},
										},
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), alSym("slen")},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), -11},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("tmo_ms"), 0},
											[]any{alSym("ret"), []any{nil}},
											[]any{
												alSym("tailcall"),
												"rt_acr_tcp_write_slow",
												alSym("th"),
												alSym("data_str"),
												alSym("tmo_ms"),
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("rc"), 0},
										[]any{
											alSym("tailcall"),
											"rt_acr_tcp_write_slow",
											alSym("th"),
											alSym("data_str"),
											alSym("tmo_ms"),
											alSym("rc"),
										},
									},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
								[]any{
									alSym("tailcall"),
									"rt_acr_tcp_write_slow",
									alSym("th"),
									alSym("data_str"),
									alSym("tmo_ms"),
									0,
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_write_err",
			[]any{[]any{alSym("kind"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("kind"), 0},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("call-void"), "rt_err_not_str"},
			},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_write",
			[]any{
				[]any{alSym("fd_val"), alSym("val")},
				[]any{alSym("data_str"), alSym("val")},
				[]any{alSym("timeout_ms_val"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 8}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("data_str")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_acr_tcp_write_err", 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("tailcall"),
						"rt_acr_tcp_xfer",
						alSym("fd_val"),
						alSym("data_str"),
						alSym("timeout_ms_val"),
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 2},
					[]any{alSym("tailcall"), "rt_acr_tcp_write_err", 1},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
						[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
						[]any{
							alSym("pins"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
								0,
							},
						},
						[]any{
							alSym("cw"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("pins"), 0},
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
									0,
								},
								0,
							},
						},
						[]any{
							alSym("on"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
								0,
							},
						},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("dw"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("cw"), 0},
							[]any{alSym(">="), alSym("th"), 1048576},
							[]any{alSym("u<"), alSym("th"), 1152921504606846976},
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("on"), 0},
								[]any{
									alSym("and"),
									[]any{alSym("=="), []any{alSym("and"), alSym("on"), 65536}, 0},
									[]any{alSym("<="), alSym("slen"), 65536},
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("slen"), 16384},
										[]any{
											alSym("=="),
											[]any{
												alSym("and"),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_p3_ok"}},
													0,
												},
												4,
											},
											0,
										},
									},
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_acr_tcp_write_pinned",
							alSym("th"),
							alSym("data_str"),
							alSym("tmo_ms"),
							alSym("pins"),
							alSym("cw"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_tcp_write_slow",
						alSym("th"),
						alSym("data_str"),
						alSym("tmo_ms"),
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_sendfile",
			[]any{
				[]any{alSym("fd_val"), alSym("val")},
				[]any{alSym("spec"), alSym("val")},
				[]any{alSym("timeout_ms_val"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
					[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("spec")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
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
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_acr_tcp_xfer",
					alSym("fd_val"),
					alSym("spec"),
					alSym("timeout_ms_val"),
					1,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_xfer_live",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("deadline"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
					2,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{alSym("if"), []any{alSym("<"), alSym("deadline"), 0}, []any{alSym("ret"), 1}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("now"), 0},
							[]any{alSym(">="), alSym("now"), alSym("deadline")},
						},
						0,
						1,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_xfer_deadline",
			[]any{[]any{alSym("tmo_ms"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("tmo_ms"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("+"),
						alSym("now"),
						[]any{
							alSym("*"),
							[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
							1000000,
						},
					},
				},
			},
		},
	}
}

// Emit the shared non-blocking transfer loop.
// local
func xaAcrReactorTcpXferRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_tcp_xfer", []any{
		[]any{alSym("fd_val"), alSym("val")},
		[]any{alSym("spec"), alSym("val")},
		[]any{alSym("timeout_ms_val"), alSym("val")},
		[]any{alSym("allow_file"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("let*"), []any{
		[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
		[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("spec")}},
		[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
		[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("sw"), 5}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{
				alSym("!="),
				[]any{
					alSym("and"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 0},
					248,
				},
				104,
			},
			[]any{
				alSym("!="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
				5,
			},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_str"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let"), []any{
		[]any{
			alSym("e0"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 16},
		},
		[]any{
			alSym("e1"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 24},
		},
		[]any{
			alSym("e2"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 32},
		},
		[]any{
			alSym("e3"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 40},
		},
		[]any{
			alSym("e4"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 48},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("!="), []any{alSym("and"), alSym("e0"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("e1"), 7}, 2},
			[]any{alSym("!="), []any{alSym("and"), alSym("e2"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("e3"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("e4"), 7}, 2},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("op"), alSym("i64"), []any{alSym("sar"), alSym("e0"), 3}},
			[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
			[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
			[]any{alSym("a"), alSym("i64"), []any{alSym("sar"), alSym("e2"), 3}},
			[]any{alSym("b"), alSym("i64"), []any{alSym("sar"), alSym("e3"), 3}},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("if"), []any{alSym("=="), alSym("op"), 1}, 1, 0},
				alSym("allow_file"),
			},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 3},
			[]any{
				alSym("ret"),
				[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("call"), "rt_acr_uring_probe"}, 3}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 4},
			[]any{
				alSym("ret"),
				[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("call"), "rt_acr_uring_shards"}, 3}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 5},
			[]any{
				alSym("ret"),
				[]any{
					alSym("fix-word"),
					[]any{alSym("shl"), []any{alSym("call"), "rt_acr_upb_test_stat", alSym("a")}, 3},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 6},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("sys"), alSym("shutdown"), alSym("fd"), 1}}},
					[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
					[]any{
						alSym("ret"),
						[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{nil}, []any{alSym("fix-word"), 0}},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 1},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("po"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("spec")}, 5}},
									24,
								},
								2,
							},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
						},
						[]any{alSym("pstack"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("a"), 0},
							[]any{alSym("<="), alSym("plen"), 0},
							[]any{alSym(">="), alSym("plen"), 4096},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("cpath"), alSym("i64")}, []any{alSym("_pcap"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_dio_detach_cstr",
							[]any{alSym("+"), alSym("po"), 16},
							alSym("plen"),
							alSym("pstack"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cpath"), 0},
							[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("deadline"),
									alSym("i64"),
									[]any{alSym("call"), "rt_acr_xfer_deadline", alSym("tmo_ms")},
								},
								[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
								[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("ffd"), alSym("i64")}, []any{alSym("rem"), alSym("i64")}},
								[]any{alSym("call"), "rt_acr_tcp_file_open", alSym("cpath"), alSym("a"), alSym("b")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("xlen"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("-"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("spec")}, 5}}, 48}, 2},
												},
												8,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("ffd"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
											[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), []any{alSym("+"), alSym("rem"), alSym("xlen")}, 1152921504606846976},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("close"), alSym("ffd")},
											[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
											[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_xfer_live", alSym("act"), alSym("deadline")}, 0},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("close"), alSym("ffd")},
											[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("off"), alSym("i64"), 0}, []any{alSym("ok"), alSym("i64"), 1}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("off"), alSym("xlen")},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("call"), "rt_acr_xfer_live", alSym("act"), alSym("deadline")}, 0},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("xs"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("spec")}, 5}}, 48}},
													[]any{alSym("p"), alSym("i64"), []any{alSym("+"), []any{alSym("+"), []any{alSym("-"), alSym("xs"), 2}, 16}, alSym("off")}},
													[]any{alSym("left"), alSym("i64"), []any{alSym("-"), alSym("xlen"), alSym("off")}},
													[]any{alSym("chunk"), alSym("i64"), []any{alSym("if"), []any{alSym(">"), alSym("left"), 262144}, 262144, alSym("left")}},
													[]any{alSym("rc"), alSym("i64"), []any{alSym("sys"), alSym("sendto"), alSym("fd"), alSym("p"), alSym("chunk"), []any{alSym("if"), []any{alSym("or"), []any{alSym(">"), alSym("rem"), 0}, []any{alSym("<"), alSym("chunk"), alSym("left")}}, 49216, 16448}, 0, 0}},
												},
												[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("rc"), -11},
													[]any{alSym("progn"), []any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}}}, []any{alSym("let-mv"), []any{[]any{alSym("wr"), alSym("i64")}, []any{alSym("d2"), alSym("i64")}}, []any{alSym("call"), "rt_acr_reactor_wait_op", alSym("fd"), 4, alSym("deadline"), alSym("tmo_ms"), []any{alSym("+"), alSym("th"), 1}, 0}, []any{alSym("set!"), alSym("deadline"), alSym("d2")}, []any{alSym("if"), []any{alSym("<="), alSym("wr"), 0}, []any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}}}}, []any{alSym("continue")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("<="), alSym("rc"), 0},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
												},
												[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
											},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("stp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}}},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 0, alSym("a")},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("stp")},
												8,
												alSym("deadline"),
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("sent"), alSym("i64"), []any{alSym("if"), []any{alSym("!="), alSym("ok"), 0}, []any{alSym("call"), "rt_acr_tcp_sendfile_impl", alSym("th"), alSym("fd"), alSym("ffd"), alSym("rem"), alSym("tmo_ms"), alSym("stp")}, -1}}},
												[]any{alSym("sys-void"), alSym("close"), alSym("ffd")},
												[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
												[]any{
													alSym("ret"),
													[]any{alSym("if"), []any{alSym("<"), alSym("sent"), 0}, []any{nil}, []any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("off"), alSym("sent")}, 3}}},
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
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 2},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sfd"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("a"), alSym("th")},
								-1,
								[]any{alSym("call"), "rt_acr_tcp_fd_get", alSym("a")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("sfd"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tot"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_tcp_splice_impl",
									alSym("th"),
									alSym("fd"),
									alSym("a"),
									alSym("sfd"),
									alSym("b"),
									alSym("tmo_ms"),
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("a")},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("tot"), 0},
								[]any{nil},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("tot"), 3}},
							},
						},
					},
				},
			},
		},
		[]any{alSym("ret"), []any{nil}},
	}}}}}
}

// Emit sendfile file opening and transfer, the ring probe and TCP close.
// local
func xaAcrReactorTcpSendfileRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_file_open",
			[]any{
				[]any{alSym("cpath"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("nofollow"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 131072, 32768},
					},
					[]any{
						alSym("oflags"),
						alSym("i64"),
						[]any{
							alSym("or"),
							526336,
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								alSym("nofollow"),
								0,
							},
						},
					},
					[]any{
						alSym("ffd"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("openat"), -100, alSym("cpath"), alSym("oflags"), 0},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("ffd"), 0}, []any{alSym("ret"), -1, 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("st_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
						[]any{
							alSym("src"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_dio_stat_fd", alSym("ffd"), alSym("st_i")},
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
							[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 61440}, 32768},
							[]any{alSym("<"), alSym("fsize"), 0},
							[]any{alSym(">="), alSym("fsize"), 1152921504606846976},
							[]any{alSym(">"), alSym("off"), alSym("fsize")},
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("cnt"), 0},
								[]any{alSym(">"), alSym("cnt"), []any{alSym("-"), alSym("fsize"), alSym("off")}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("ffd")},
							[]any{alSym("ret"), -1, 0},
						},
					},
					[]any{
						alSym("ret"),
						alSym("ffd"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("cnt"), 0},
							[]any{alSym("-"), alSym("fsize"), alSym("off")},
							alSym("cnt"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_sendfile_impl",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("ffd"), alSym("i64")},
				[]any{alSym("rem0"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("stp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("offp"), alSym("i64"), alSym("stp")},
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("rem"), alSym("i64"), alSym("rem0")},
					[]any{alSym("tot"), alSym("i64"), 0},
					[]any{
						alSym("deadline"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 8},
					},
					[]any{alSym("ok"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("rem"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_xfer_live", alSym("act"), alSym("deadline")}, 0},
						[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_sys_sendfile",
									alSym("fd"),
									alSym("ffd"),
									alSym("offp"),
									[]any{alSym("if"), []any{alSym(">"), alSym("rem"), 1048576}, 1048576, alSym("rem")},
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
									[]any{alSym("=="), alSym("tmo_ms"), 0},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("wr"), alSym("i64")}, []any{alSym("d2"), alSym("i64")}},
									[]any{
										alSym("call"),
										"rt_acr_reactor_wait_op",
										alSym("fd"),
										4,
										alSym("deadline"),
										alSym("tmo_ms"),
										[]any{alSym("+"), alSym("th"), 1},
										0,
									},
									[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("wr"), 0},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
									},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
						},
						[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("rc")}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("rc")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("ok"), 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_xfer_live", alSym("act"), alSym("deadline")}, 0},
					},
					[]any{alSym("set!"), alSym("ok"), 0},
				},
				[]any{alSym("ret"), []any{alSym("if"), []any{alSym("!="), alSym("ok"), 0}, alSym("tot"), -1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_probe",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("android"), []any{alSym("ret"), -38}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("params"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 128},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("params"), alSym("i")}},
								0,
								0,
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rfd"),
									alSym("i64"),
									[]any{alSym("call"), "rt_acr_sys_io_uring_setup", 4, alSym("params")},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("rfd"), 0}, []any{alSym("ret"), alSym("rfd")}},
							[]any{alSym("sys-void"), alSym("close"), alSym("rfd")},
							[]any{
								alSym("ret"),
								[]any{
									alSym("or"),
									1,
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_inited"}},
												0,
											},
											0,
										},
										0,
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_p3_ok"}},
											0,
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
			alSym("routine"),
			"rt_acr_tcp_close",
			[]any{[]any{alSym("fd_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
						[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_take", alSym("th")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("call-void"),
						"rt_acr_reactor_cancel_key_fd",
						[]any{alSym("+"), alSym("th"), 1},
						alSym("fd"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_accept_close", alSym("th"), alSym("fd")}, 0},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
					[]any{alSym("sys-void"), alSym("shutdown"), alSym("fd"), 2},
					[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
			},
		},
	}
}

// Return Alien-S v2 routines for the owned TCP handle table and all 6 non-blocking IPv4 TCP primitives.
func xaAcrReactorTcpRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorTcpTableRoutines(),
			xaAcrReactorTcpPinRoutines(),
			xaAcrReactorTcpRefRoutines(),
			xaAcrReactorTcpPutRoutines(),
			xaAcrReactorTcpOwnerRoutines(),
			xaAcrReactorTcpListenRoutines(),
			xaAcrReactorTcpAcceptRoutines(),
			xaAcrReactorTcpReadEntryRoutines(),
			xaAcrReactorTcpWriteRoutines(),
			xaAcrReactorTcpXferRoutines(),
			xaAcrReactorTcpSendfileRoutines(),
		},
	)
}

// Emit the IPv6 literal parser.
// local
func xaAcrReactorV6ParseRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_parse_ipv6", []any{
		[]any{alSym("s_ptr"), alSym("i64")},
		[]any{alSym("slen"), alSym("i64")},
		[]any{alSym("out16"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("if"),
		[]any{alSym("=="), alSym("slen"), 9},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("lc"),
					alSym("i64"),
					[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_reactor_localhost"}},
				},
				[]any{alSym("eq_p"), alSym("i64"), 1},
				[]any{alSym("k"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("k"), 9},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s_ptr")}, alSym("k")},
						},
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("lc")}, alSym("k")},
						},
					},
					[]any{alSym("progn"), []any{alSym("set!"), alSym("eq_p"), 0}, []any{alSym("break")}},
				},
				[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("eq_p"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("out16")}, 0, 16},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("out16")},
						15,
						[]any{alSym("trunc"), alSym("i8"), 1},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("or"), []any{alSym("<"), alSym("slen"), 2}, []any{alSym(">"), alSym("slen"), 45}},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("groups"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
			[]any{alSym("ng"), alSym("i64"), 0},
			[]any{alSym("dc_idx"), alSym("i64"), -1},
			[]any{alSym("pos"), alSym("i64"), 0},
		},
		[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("groups")}, 0, 16},
		[]any{
			alSym("if"),
			[]any{
				alSym("=="),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s_ptr")}, 0},
				},
				58,
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s_ptr")}, 1},
						},
						58,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("set!"), alSym("dc_idx"), 0},
				[]any{alSym("set!"), alSym("pos"), 2},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("pos"), alSym("slen")},
			[]any{alSym("if"), []any{alSym(">="), alSym("ng"), 8}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("gstart"), alSym("i64"), alSym("pos")},
					[]any{alSym("gval"), alSym("i64"), 0},
					[]any{alSym("nd"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("pos"), alSym("slen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s_ptr")}, alSym("pos")},
								},
							},
							[]any{alSym("d"), alSym("i64"), -1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym(">="), alSym("c"), 48}, []any{alSym("<="), alSym("c"), 57}},
							[]any{alSym("set!"), alSym("d"), []any{alSym("-"), alSym("c"), 48}},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym(">="), alSym("c"), 97}, []any{alSym("<="), alSym("c"), 102}},
								[]any{alSym("set!"), alSym("d"), []any{alSym("-"), alSym("c"), 87}},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">="), alSym("c"), 65}, []any{alSym("<="), alSym("c"), 70}},
									[]any{alSym("set!"), alSym("d"), []any{alSym("-"), alSym("c"), 55}},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("d"), 0}, []any{alSym("break")}},
						[]any{
							alSym("set!"),
							alSym("gval"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("gval"), 4}, alSym("d")},
						},
						[]any{alSym("set!"), alSym("nd"), []any{alSym("+"), alSym("nd"), 1}},
						[]any{alSym("if"), []any{alSym(">"), alSym("nd"), 4}, []any{alSym("ret"), 0}},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("nd"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("pos"), alSym("slen")},
						[]any{
							alSym("=="),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s_ptr")}, alSym("pos")},
							},
							46,
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), []any{alSym("=="), alSym("ng"), 0}, []any{alSym("<"), alSym("dc_idx"), 0}},
								[]any{alSym(">"), alSym("ng"), 6},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ip4"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w2p_parse_ipv4",
										[]any{alSym("+"), alSym("s_ptr"), alSym("gstart")},
										[]any{alSym("-"), alSym("slen"), alSym("gstart")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("ip4"), 0}, []any{alSym("ret"), 0}},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("groups")},
								[]any{alSym("*"), alSym("ng"), 2},
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("ip4"), 255}},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("groups")},
								[]any{alSym("+"), []any{alSym("*"), alSym("ng"), 2}, 1},
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("ip4"), 8}, 255},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("groups")},
								[]any{alSym("+"), []any{alSym("*"), alSym("ng"), 2}, 2},
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("ip4"), 16}, 255},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("groups")},
								[]any{alSym("+"), []any{alSym("*"), alSym("ng"), 2}, 3},
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("ip4"), 24}, 255},
								},
							},
							[]any{alSym("set!"), alSym("ng"), []any{alSym("+"), alSym("ng"), 2}},
							[]any{alSym("set!"), alSym("pos"), alSym("slen")},
							[]any{alSym("break")},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					[]any{alSym("i64->ptr"), alSym("groups")},
					[]any{alSym("*"), alSym("ng"), 2},
					[]any{
						alSym("trunc"),
						alSym("i8"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("gval"), 8}, 255},
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					[]any{alSym("i64->ptr"), alSym("groups")},
					[]any{alSym("+"), []any{alSym("*"), alSym("ng"), 2}, 1},
					[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("gval"), 255}},
				},
				[]any{alSym("set!"), alSym("ng"), []any{alSym("+"), alSym("ng"), 1}},
				[]any{alSym("if"), []any{alSym("=="), alSym("pos"), alSym("slen")}, []any{alSym("break")}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s_ptr")}, alSym("pos")},
						},
						58,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
				[]any{alSym("if"), []any{alSym("=="), alSym("pos"), alSym("slen")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s_ptr")}, alSym("pos")},
						},
						58,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("if"), []any{alSym(">="), alSym("dc_idx"), 0}, []any{alSym("ret"), 0}},
						[]any{alSym("set!"), alSym("dc_idx"), alSym("ng")},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
						[]any{alSym("if"), []any{alSym("=="), alSym("pos"), alSym("slen")}, []any{alSym("break")}},
					},
				},
			},
		},
		[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("out16")}, 0, 16},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("dc_idx"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("if"), []any{alSym("!="), alSym("ng"), 8}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), 16},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("out16")},
							alSym("i"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("groups")}, alSym("i")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("if"), []any{alSym(">="), alSym("ng"), 8}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("head_b"), alSym("i64"), []any{alSym("*"), alSym("dc_idx"), 2}},
						[]any{alSym("zero_b"), alSym("i64"), []any{alSym("*"), []any{alSym("-"), 8, alSym("ng")}, 2}},
						[]any{
							alSym("tail_b"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("-"), alSym("ng"), alSym("dc_idx")}, 2},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("head_b")},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("out16")},
							alSym("i"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("groups")}, alSym("i")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("set!"), alSym("i"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("tail_b")},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("out16")},
							[]any{alSym("+"), []any{alSym("+"), alSym("head_b"), alSym("zero_b")}, alSym("i")},
							[]any{
								alSym("load"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("groups")},
								[]any{alSym("+"), alSym("head_b"), alSym("i")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
	}}}
}

// Emit IPv4/IPv6 address formatting and IPv6 TCP listen.
// local
func xaAcrReactorV6FmtRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_fmt_ipv4",
			[]any{[]any{alSym("ip_ptr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
					[]any{alSym("pos"), alSym("i64"), 0},
					[]any{alSym("oct"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("oct"), 4},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("oct"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("buf")},
								alSym("pos"),
								[]any{alSym("trunc"), alSym("i8"), 46},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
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
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ip_ptr")}, alSym("oct")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("v"), 100},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("d0"), alSym("i64"), []any{alSym("sdiv"), alSym("v"), 100}},
									[]any{
										alSym("r0"),
										alSym("i64"),
										[]any{alSym("-"), alSym("v"), []any{alSym("*"), alSym("d0"), 100}},
									},
									[]any{alSym("d1"), alSym("i64"), []any{alSym("sdiv"), alSym("r0"), 10}},
									[]any{
										alSym("d2"),
										alSym("i64"),
										[]any{alSym("-"), alSym("r0"), []any{alSym("*"), alSym("d1"), 10}},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("buf")},
									alSym("pos"),
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), 48, alSym("d0")}},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("buf")},
									[]any{alSym("+"), alSym("pos"), 1},
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), 48, alSym("d1")}},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("buf")},
									[]any{alSym("+"), alSym("pos"), 2},
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), 48, alSym("d2")}},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("v"), 10},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("d1"), alSym("i64"), []any{alSym("sdiv"), alSym("v"), 10}},
										[]any{
											alSym("d2"),
											alSym("i64"),
											[]any{alSym("-"), alSym("v"), []any{alSym("*"), alSym("d1"), 10}},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("buf")},
										alSym("pos"),
										[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), 48, alSym("d1")}},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("buf")},
										[]any{alSym("+"), alSym("pos"), 1},
										[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), 48, alSym("d2")}},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 2}},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("buf")},
										alSym("pos"),
										[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), 48, alSym("v")}},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("oct"), []any{alSym("+"), alSym("oct"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf"), alSym("pos")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_fmt_ipv6",
			[]any{[]any{alSym("addr16"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("best_pos"), alSym("i64"), -1},
					[]any{alSym("best_len"), alSym("i64"), 0},
					[]any{alSym("cur_pos"), alSym("i64"), -1},
					[]any{alSym("cur_len"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 8},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("addr16")},
										[]any{alSym("*"), alSym("i"), 2},
									},
								},
							},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("addr16")},
										[]any{alSym("+"), []any{alSym("*"), alSym("i"), 2}, 1},
									},
								},
							},
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("or"), []any{alSym("shl"), alSym("hi"), 8}, alSym("lo")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ws")},
							[]any{alSym("*"), alSym("i"), 8},
							alSym("w"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("w"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("cur_pos"), 0},
									[]any{alSym("set!"), alSym("cur_pos"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("cur_len"), []any{alSym("+"), alSym("cur_len"), 1}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("cur_len"), 2},
										[]any{alSym(">"), alSym("cur_len"), alSym("best_len")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("best_pos"), alSym("cur_pos")},
										[]any{alSym("set!"), alSym("best_len"), alSym("cur_len")},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("cur_pos"), -1},
								[]any{alSym("set!"), alSym("cur_len"), 0},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("pos"), alSym("i64"), 0}},
					[]any{alSym("set!"), alSym("i"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), 8},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("best_len"), 2},
								[]any{alSym("=="), alSym("i"), alSym("best_pos")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("buf")},
									alSym("pos"),
									[]any{alSym("trunc"), alSym("i8"), 58},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("buf")},
									[]any{alSym("+"), alSym("pos"), 1},
									[]any{alSym("trunc"), alSym("i8"), 58},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 2}},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("best_len")}},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("i"), 0},
								[]any{
									alSym("not"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("best_len"), 2},
										[]any{alSym("=="), alSym("i"), []any{alSym("+"), alSym("best_pos"), alSym("best_len")}},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("buf")},
									alSym("pos"),
									[]any{alSym("trunc"), alSym("i8"), 58},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ws")},
										[]any{alSym("*"), alSym("i"), 8},
									},
								},
								[]any{alSym("started"), alSym("i64"), 0},
								[]any{alSym("sh"), alSym("i64"), 12},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">="), alSym("sh"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nib"),
											alSym("i64"),
											[]any{alSym("and"), []any{alSym("shr"), alSym("w"), alSym("sh")}, 15},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("!="), alSym("nib"), 0},
											[]any{alSym("!="), alSym("started"), 0},
											[]any{alSym("=="), alSym("sh"), 0},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ch"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("<"), alSym("nib"), 10},
														[]any{alSym("+"), 48, alSym("nib")},
														[]any{alSym("+"), 87, alSym("nib")},
													},
												},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("buf")},
												alSym("pos"),
												[]any{alSym("trunc"), alSym("i8"), alSym("ch")},
											},
											[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
											[]any{alSym("set!"), alSym("started"), 1},
										},
									},
								},
								[]any{alSym("set!"), alSym("sh"), []any{alSym("-"), alSym("sh"), 4}},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf"), alSym("pos")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp6_listen",
			[]any{[]any{alSym("port_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("raw_p"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
						[]any{
							alSym("loopback"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("raw_p"), 0}, 0, 1},
						},
						[]any{
							alSym("port"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("raw_p"), 0},
								[]any{alSym("-"), 0, alSym("raw_p")},
								alSym("raw_p"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("port"), 0}, []any{alSym(">"), alSym("port"), 65535}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("lfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 10, 526337, 0}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("lfd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
								[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("one_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 1},
							},
							[]any{alSym("sys-void"), alSym("setsockopt"), alSym("lfd"), 1, 2, alSym("one_i"), 4},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 28},
							[]any{
								alSym("store"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								0,
								[]any{alSym("trunc"), alSym("i16"), 10},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								2,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								3,
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("loopback"), 0},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									23,
									[]any{alSym("trunc"), alSym("i8"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("bind"), alSym("lfd"), alSym("sa_i"), 28}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("sys"), alSym("listen"), alSym("lfd"), 4096}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("tailcall"), "rt_acr_tcp_listen_publish", alSym("lfd"), 28},
						},
					},
				},
			},
		},
	}
}

// Emit IPv6 TCP connect and UDP bind.
// local
func xaAcrReactorV6UdpBindRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp6_connect",
			[]any{
				[]any{alSym("host_str"), alSym("val")},
				[]any{alSym("port_val"), alSym("val")},
				[]any{alSym("timeout_ms_val"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("host_str")}},
					[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}},
					[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ho"), alSym("i64"), []any{alSym("-"), alSym("hw"), 2}},
						[]any{
							alSym("hlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ho")}, 8},
						},
						[]any{alSym("port"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
						[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("port"), 1}, []any{alSym(">"), alSym("port"), 65535}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}}},
						[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 28},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_acr_parse_ipv6",
									[]any{alSym("+"), alSym("ho"), 16},
									alSym("hlen"),
									[]any{alSym("+"), alSym("sa_i"), 8},
								},
								0,
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 10, 526337, 0}}},
							[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
									[]any{alSym("deadline"), alSym("i64"), -1},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("one_i")},
									0,
									[]any{alSym("trunc"), alSym("i32"), 1},
								},
								[]any{alSym("sys-void"), alSym("setsockopt"), alSym("fd"), 6, 1, alSym("one_i"), 4},
								[]any{
									alSym("store"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									0,
									[]any{alSym("trunc"), alSym("i16"), 10},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									2,
									[]any{
										alSym("trunc"),
										alSym("i8"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									3,
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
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
											[]any{
												[]any{
													alSym("tc"),
													alSym("i64"),
													[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
												},
											},
											[]any{
												alSym("set!"),
												alSym("deadline"),
												[]any{alSym("+"), alSym("now"), []any{alSym("*"), alSym("tc"), 1000000}},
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
											[]any{alSym("sys"), alSym("connect"), alSym("fd"), alSym("sa_i"), 28},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), 0},
										[]any{alSym("tailcall"), "rt_acr_tcp_fd_publish_stream", alSym("fd")},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("rc"), -115},
											[]any{alSym("=="), alSym("rc"), -114},
											[]any{alSym("=="), alSym("rc"), -4},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_acr_connect_wait", alSym("fd"), alSym("tmo_ms"), alSym("deadline")},
													0,
												},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{alSym("tailcall"), "rt_acr_tcp_fd_publish_stream", alSym("fd")},
										},
									},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_bind",
			[]any{[]any{alSym("host_str"), alSym("val")}, []any{alSym("port_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("host_str")}},
					[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ho"), alSym("i64"), []any{alSym("-"), alSym("hw"), 2}},
						[]any{
							alSym("hlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ho")}, 8},
						},
						[]any{alSym("port"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("port"), 0}, []any{alSym(">"), alSym("port"), 65535}},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
							[]any{alSym("sa_out_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
							[]any{alSym("alen_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{alSym("af"), alSym("i64"), 0},
							[]any{alSym("salen"), alSym("i64"), 0},
						},
						[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 28},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("hlen"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("af"), 2},
								[]any{alSym("set!"), alSym("salen"), 16},
								[]any{
									alSym("store"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									0,
									[]any{alSym("trunc"), alSym("i16"), 2},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									2,
									[]any{
										alSym("trunc"),
										alSym("i8"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									3,
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									4,
									[]any{alSym("trunc"), alSym("i32"), 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ip4"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w2p_parse_ipv4", []any{alSym("+"), alSym("ho"), 16}, alSym("hlen")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("ip4"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("af"), 2},
										[]any{alSym("set!"), alSym("salen"), 16},
										[]any{
											alSym("store"),
											alSym("i16"),
											[]any{alSym("i64->ptr"), alSym("sa_i")},
											0,
											[]any{alSym("trunc"), alSym("i16"), 2},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("sa_i")},
											2,
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("sa_i")},
											3,
											[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
										},
										[]any{
											alSym("store"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("sa_i")},
											4,
											[]any{alSym("trunc"), alSym("i32"), alSym("ip4")},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("call"),
												"rt_acr_parse_ipv6",
												[]any{alSym("+"), alSym("ho"), 16},
												alSym("hlen"),
												[]any{alSym("+"), alSym("sa_i"), 8},
											},
											0,
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("af"), 10},
											[]any{alSym("set!"), alSym("salen"), 28},
											[]any{
												alSym("store"),
												alSym("i16"),
												[]any{alSym("i64->ptr"), alSym("sa_i")},
												0,
												[]any{alSym("trunc"), alSym("i16"), 10},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("sa_i")},
												2,
												[]any{
													alSym("trunc"),
													alSym("i8"),
													[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
												},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("sa_i")},
												3,
												[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
											},
										},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), alSym("af"), 526338, 0}}},
							[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{alSym("sys"), alSym("bind"), alSym("fd"), alSym("sa_i"), alSym("salen")},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_out_i")}, 0, 28},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("alen_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 28},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{alSym("call"), "rt_acr_sys_getsockname", alSym("fd"), alSym("sa_out_i"), alSym("alen_i")},
									0,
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
									[]any{
										alSym("hi"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_out_i")}, 2},
										},
									},
									[]any{
										alSym("lo"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_out_i")}, 3},
										},
									},
									[]any{
										alSym("bport"),
										alSym("i64"),
										[]any{alSym("or"), []any{alSym("shl"), alSym("hi"), 8}, alSym("lo")},
									},
									[]any{
										alSym("pub"),
										alSym("val"),
										[]any{alSym("call"), "rt_acr_tcp_fd_publish_kind", alSym("fd"), 2},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("val->i64"), alSym("pub")}, 7},
									[]any{alSym("ret"), []any{nil}},
								},
								[]any{
									alSym("tailcall"),
									"rt_b_cons",
									alSym("pub"),
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("bport"), 3}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Emit the UDP FIFO copy, drain and page reclaim shared by recvfrom and recvmmsg.
func xaAcrReactorUdpFifoRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_udp_copy_msg",
			[]any{
				[]any{alSym("src"), alSym("ptr")},
				[]any{alSym("p"), alSym("ptr")},
				[]any{alSym("maxb"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("iov"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("load"), alSym("i64"), alSym("p"), 16}},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("src"), 8}},
					},
					[]any{
						alSym("k"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("<"), alSym("n"), alSym("maxb")}, alSym("n"), alSym("maxb")},
					},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("src")}, 16}},
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("src"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("k"), 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("load"), alSym("i64"), alSym("iov"), 0}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("src")}, 44}},
						alSym("k"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("p"),
					56,
					[]any{alSym("trunc"), alSym("i32"), alSym("k")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_reclaim",
			[]any{[]any{alSym("a"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), alSym("a"), 4096},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 88},
						},
					},
					[]any{alSym("pg"), alSym("i64"), []any{alSym("call"), "rt_acr_pagesz"}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("pg"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("lo"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), alSym("a"), 4096}, []any{alSym("-"), alSym("pg"), 1}},
								[]any{alSym("-"), 0, alSym("pg")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<="), alSym("hi"), alSym("lo")},
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_acr_madvise",
									alSym("lo"),
									[]any{alSym("-"), alSym("hi"), alSym("lo")},
									4,
								},
								0,
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 88, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_pop",
			[]any{
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("mvec"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("maxb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("head"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("i"), alSym("cnt")},
						[]any{alSym("!="), alSym("head"), alSym("tail")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("src"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), alSym("a"), 4096},
										[]any{alSym("*"), []any{alSym("and"), alSym("head"), 63}, 69632},
									},
								},
							},
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mvec"), []any{alSym("shl"), alSym("i"), 6}}},
							},
						},
						[]any{alSym("call-void"), "rt_acr_udp_copy_msg", alSym("src"), alSym("p"), alSym("maxb")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					[]any{alSym("set!"), alSym("head"), []any{alSym("+"), alSym("head"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("i"), 0},
						[]any{alSym("=="), alSym("head"), alSym("tail")},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_udp_reclaim", alSym("a")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48, 0},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40, alSym("head")},
				},
				[]any{alSym("ret"), alSym("i")},
			},
		},
	}
}

// Emit UDP multishot receive routing, parking and retirement handoff.
func xaAcrReactorUdpMshotRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_udp_mshot_recv", []any{
		[]any{alSym("th"), alSym("i64")},
		[]any{alSym("fd"), alSym("i64")},
		[]any{alSym("mvec"), alSym("i64")},
		[]any{alSym("cnt"), alSym("i64")},
		[]any{alSym("maxb"), alSym("i64")},
		[]any{alSym("tmo"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64"), alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let"), []any{
		[]any{
			alSym("ep"),
			alSym("i64"),
			[]any{
				alSym("+"),
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
					0,
				},
				[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
			},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("!="),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
			2,
		},
		[]any{alSym("ret"), -1000, -1},
	}, []any{
		alSym("if"),
		[]any{
			alSym("!="),
			[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16},
			0,
		},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_acr_udp_spill_take",
				alSym("th"),
				alSym("ep"),
				alSym("mvec"),
				alSym("cnt"),
				alSym("maxb"),
			},
			-1,
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("=="),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_inited"}},
				0,
			},
			0,
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("=="),
				[]any{
					alSym("call"),
					"rt_acr_parse_env_u64",
					[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring"}},
					19,
					0,
					0,
					1,
				},
				0,
			},
			[]any{alSym("ret"), -1000, -1},
			[]any{alSym("call-void"), "rt_acr_reactor_ensure"},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("=="),
			[]any{
				alSym("and"),
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_p3_ok"}},
					0,
				},
				2,
			},
			0,
		},
		[]any{alSym("ret"), -1000, -1},
	}, []any{alSym("let"), []any{
		[]any{alSym("deadline"), alSym("i64"), -1},
		[]any{alSym("w"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 208}}},
		[]any{alSym("polled"), alSym("i64"), 0},
	}, []any{
		alSym("while"),
		[]any{alSym("=="), 1, 1},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("sb"),
					alSym("i64"),
					[]any{alSym("call"), "rt_acr_reactor_lock_route", alSym("fd"), 1},
				},
				[]any{
					alSym("r"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
							0,
						},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
					},
				},
				[]any{
					alSym("a"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("r"), 0},
						0,
						[]any{alSym("call"), "rt_acr_udp_state", alSym("r"), alSym("fd")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("th")}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{alSym("ret"), -9, alSym("deadline")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16},
						0,
					},
					[]any{alSym("=="), alSym("r"), 0},
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 240},
							8192,
						},
						0,
					},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16, 1},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{
						alSym("ret"),
						[]any{
							alSym("call"),
							"rt_acr_udp_spill_take",
							alSym("th"),
							alSym("ep"),
							alSym("mvec"),
							alSym("cnt"),
							alSym("maxb"),
						},
						alSym("deadline"),
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("!="), alSym("tmo"), 0}},
				[]any{
					alSym("progn"),
					[]any{
						alSym("set!"),
						alSym("a"),
						[]any{alSym("call"), "rt_acr_udp_new", alSym("r"), alSym("fd"), alSym("th")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16, 1},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("ret"), -1000, alSym("deadline")},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_udp_pop", alSym("a"), alSym("mvec"), alSym("cnt"), alSym("maxb")},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{alSym("ret"), alSym("n"), alSym("deadline")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("a"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
						0,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("a"), 0},
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 8}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16, 1},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("ret"), -1000, alSym("deadline")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("tmo"), 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("f"), 16}, 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("call"), "rt_acr_sys_recvmmsg", alSym("fd"), alSym("mvec"), alSym("cnt"), 64, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("n"), -4},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
									[]any{alSym("continue")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("tmo"), 0}, []any{alSym("!="), alSym("n"), -11}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
									[]any{
										alSym("ret"),
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym(">"), alSym("n"), 0}, []any{alSym("=="), alSym("n"), -11}},
											alSym("n"),
											-1000,
										},
										alSym("deadline"),
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tmo"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("polled"), 0},
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
						},
						[]any{alSym("ret"), -11, alSym("deadline")},
					},
					[]any{alSym("set!"), alSym("polled"), 1},
					[]any{
						alSym("call-void"),
						"rt_acr_reactor_poll_shard",
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
							0,
						},
						0,
						0,
						0,
						0,
					},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_acr_udp_arm", alSym("sb"), alSym("r"), alSym("a"), alSym("fd")},
					0,
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{alSym("ret"), -1000, alSym("deadline")},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("dl"), alSym("i64"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("tmo"), 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
						[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo")},
						[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
						[]any{alSym("set!"), alSym("dl"), alSym("w2")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("dl"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_udp_wait_cancelled", alSym("sb"), alSym("fd")},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{alSym("ret"), -11, alSym("deadline")},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_upb_fill",
					alSym("w"),
					alSym("fd"),
					alSym("th"),
					27,
					0,
					alSym("dl"),
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112, 8},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 168, alSym("maxb")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184, alSym("mvec")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 192, alSym("cnt")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_upb_park", alSym("sb"), alSym("w"), 0},
						},
						[]any{
							alSym("filled"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 176},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("filled"), 0},
						[]any{alSym("ret"), alSym("filled"), alSym("deadline")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("!="), alSym("rc"), -1000}},
						[]any{alSym("ret"), alSym("rc"), alSym("deadline")},
					},
				},
			},
		},
	}, []any{alSym("ret"), -11, alSym("deadline")}}}}, []any{
		alSym("routine"),
		"rt_acr_udp_spill_take",
		[]any{
			[]any{alSym("th"), alSym("i64")},
			[]any{alSym("ep"), alSym("i64")},
			[]any{alSym("mvec"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
			[]any{alSym("maxb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("=="),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
				0,
			},
			[]any{alSym("ret"), -1000},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("th")}},
				[]any{alSym("n"), alSym("i64"), 0},
			},
			[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("set!"),
						alSym("n"),
						[]any{alSym("call"), "rt_acr_udp_pop", alSym("a"), alSym("mvec"), alSym("cnt"), alSym("maxb")},
					},
				},
			},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
			[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, -1000, alSym("n")}},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_udp_arm",
		[]any{
			[]any{alSym("sb"), alSym("i64")},
			[]any{alSym("r"), alSym("i64")},
			[]any{alSym("a"), alSym("i64")},
			[]any{alSym("fd"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
				0,
			},
			[]any{alSym("ret"), 1},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("id"),
					alSym("i64"),
					[]any{alSym("call"), "rt_acr_upb_token_locked", alSym("r"), alSym("fd"), 1},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("id"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_acr_uring_enqueue_locked", alSym("r"), alSym("id"), 0},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24, alSym("id")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
				[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
			},
			[]any{alSym("ret"), 1},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_udp_mshot_one",
		[]any{
			[]any{alSym("th"), alSym("i64")},
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("buf"), alSym("i64")},
			[]any{alSym("sa"), alSym("i64")},
			[]any{alSym("maxb"), alSym("i64")},
			[]any{alSym("tmo"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64"), alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("m"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
				[]any{alSym("iov"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
			},
			[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("m")}, 0, 64},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0, alSym("sa")},
			[]any{
				alSym("store"),
				alSym("i32"),
				[]any{alSym("i64->ptr"), alSym("m")},
				8,
				[]any{alSym("trunc"), alSym("i32"), 32},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 16, alSym("iov")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 24, 1},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iov")}, 0, alSym("buf")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iov")}, 8, alSym("maxb")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("rc"), alSym("i64")}, []any{alSym("dl"), alSym("i64")}},
				[]any{
					alSym("call"),
					"rt_acr_udp_mshot_recv",
					alSym("th"),
					alSym("fd"),
					alSym("m"),
					1,
					alSym("maxb"),
					alSym("tmo"),
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("rc"), 0},
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("m")}, 56},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, -11, alSym("rc")},
					},
					alSym("dl"),
				},
			},
		},
	}}
}

// Emit UDP send, receive and close.
// local
func xaAcrReactorV6UdpIoRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_udp_send_to",
		[]any{
			[]any{alSym("fd_val"), alSym("val")},
			[]any{alSym("host_str"), alSym("val")},
			[]any{alSym("port_val"), alSym("val")},
			[]any{alSym("data_str"), alSym("val")},
			[]any{alSym("timeout_ms_val"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
				[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("host_str")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}},
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("data_str")}},
				[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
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
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 2},
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 2},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ho"), alSym("i64"), []any{alSym("-"), alSym("hw"), 2}},
					[]any{
						alSym("hlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ho")}, 8},
					},
					[]any{alSym("port"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
					[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("port"), 1}, []any{alSym(">"), alSym("port"), 65535}},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
						[]any{alSym("salen"), alSym("i64"), 0},
					},
					[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 28},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ip4"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w2p_parse_ipv4", []any{alSym("+"), alSym("ho"), 16}, alSym("hlen")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("ip4"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("salen"), 16},
								[]any{
									alSym("store"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									0,
									[]any{alSym("trunc"), alSym("i16"), 2},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									2,
									[]any{
										alSym("trunc"),
										alSym("i8"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									3,
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									4,
									[]any{alSym("trunc"), alSym("i32"), alSym("ip4")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_acr_parse_ipv6",
										[]any{alSym("+"), alSym("ho"), 16},
										alSym("hlen"),
										[]any{alSym("+"), alSym("sa_i"), 8},
									},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("salen"), 28},
									[]any{
										alSym("store"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), alSym("sa_i")},
										0,
										[]any{alSym("trunc"), alSym("i16"), 10},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("sa_i")},
										2,
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("sa_i")},
										3,
										[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
									},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
							[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
							[]any{alSym("deadline"), alSym("i64"), -1},
							[]any{alSym("rc"), alSym("i64"), -1},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("doff"),
										alSym("i64"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("data_str")}, 2},
									},
									[]any{
										alSym("slen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("doff")}, 8},
									},
								},
								[]any{
									alSym("set!"),
									alSym("rc"),
									[]any{
										alSym("sys"),
										alSym("sendto"),
										alSym("fd"),
										[]any{alSym("+"), alSym("doff"), 16},
										alSym("slen"),
										16448,
										alSym("sa_i"),
										alSym("salen"),
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
							[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("break")}},
							[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("break")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
										[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
										[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
										[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
									[]any{alSym("break")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<="),
										[]any{
											alSym("call"),
											"rt_acr_reactor_wait_fd_dl",
											alSym("fd"),
											4,
											alSym("wdl"),
											[]any{alSym("+"), alSym("th"), 1},
										},
										0,
									},
									[]any{alSym("break")},
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{nil},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}},
							},
						},
					},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_udp_recv_from",
		[]any{
			[]any{alSym("fd_val"), alSym("val")},
			[]any{alSym("max_bytes_val"), alSym("val")},
			[]any{alSym("timeout_ms_val"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
				[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("max_bytes_val")}},
				[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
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
					[]any{alSym("max_b"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
					[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("max_b"), 0},
						[]any{alSym(">"), alSym("max_b"), 16777216},
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
						[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
							[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
							[]any{alSym("alen_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{alSym("buf"), alSym("i64"), 0},
							[]any{alSym("mcap"), alSym("i64"), 0},
							[]any{alSym("deadline"), alSym("i64"), -1},
							[]any{alSym("rc"), alSym("i64"), -1},
						},
						[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 128},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("max_b"), 4096},
							[]any{alSym("set!"), alSym("buf"), alSym("sbuf")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("cap"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), alSym("max_b"), 4095}, -4096},
									},
									[]any{
										alSym("m"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("set!"), alSym("buf"), alSym("m")},
								[]any{alSym("set!"), alSym("mcap"), alSym("cap")},
							},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("nr"), alSym("i64")}, []any{alSym("dl"), alSym("i64")}},
							[]any{
								alSym("call"),
								"rt_acr_udp_mshot_one",
								alSym("th"),
								alSym("fd"),
								alSym("buf"),
								alSym("sa_i"),
								alSym("max_b"),
								alSym("tmo_ms"),
							},
							[]any{alSym("set!"), alSym("rc"), alSym("nr")},
							[]any{alSym("set!"), alSym("deadline"), alSym("dl")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("rc"), -1000},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 128},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("alen_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 128},
							},
							[]any{
								alSym("set!"),
								alSym("rc"),
								[]any{
									alSym("sys"),
									alSym("recvfrom"),
									alSym("fd"),
									alSym("buf"),
									alSym("max_b"),
									64,
									alSym("sa_i"),
									alSym("alen_i"),
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), -4},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("rc"), -1000}, []any{alSym("continue")}},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("break")}},
							[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("break")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
										[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
										[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
										[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
									[]any{alSym("break")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<="),
										[]any{
											alSym("call"),
											"rt_acr_reactor_wait_fd_dl",
											alSym("fd"),
											1,
											alSym("wdl"),
											[]any{alSym("+"), alSym("th"), 1},
										},
										0,
									},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("set!"), alSym("rc"), -1000},
						},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("mcap"), 0},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("mcap")},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("payload"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), 0},
										[]any{alSym("data"), "acr_d_reactor_empty"},
										[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf"), alSym("rc")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("mcap")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("fam"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0},
											},
											65535,
										},
									},
									[]any{
										alSym("phi"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_i")}, 2},
										},
									},
									[]any{
										alSym("plo"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_i")}, 3},
										},
									},
									[]any{
										alSym("pport"),
										alSym("i64"),
										[]any{alSym("or"), []any{alSym("shl"), alSym("phi"), 8}, alSym("plo")},
									},
									[]any{
										alSym("peer_ip"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("fam"), 2},
											[]any{alSym("call"), "rt_acr_fmt_ipv4", []any{alSym("+"), alSym("sa_i"), 4}},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("fam"), 10},
												[]any{alSym("call"), "rt_acr_fmt_ipv6", []any{alSym("+"), alSym("sa_i"), 8}},
												[]any{alSym("data"), "acr_d_reactor_empty"},
											},
										},
									},
									[]any{
										alSym("l2"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_b_cons",
											[]any{alSym("fix-word"), []any{alSym("shl"), alSym("pport"), 3}},
											[]any{nil},
										},
									},
									[]any{
										alSym("l1"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_cons", alSym("peer_ip"), alSym("l2")},
									},
								},
								[]any{alSym("tailcall"), "rt_b_cons", alSym("payload"), alSym("l1")},
							},
						},
					},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_udp_close",
		[]any{[]any{alSym("fd_val"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("tailcall"), "rt_acr_tcp_close", alSym("fd_val")},
	}}
}

// Emit batched UDP receive routine using Linux recvmmsg(2) with non-blocking recvfrom fallback.
// local
func xaAcrReactorV6UdpRecvBatchRoutine() any {
	return []any{[]any{alSym("routine"), "rt_acr_udp_recv_batch", []any{
		[]any{alSym("fd_val"), alSym("val")},
		[]any{alSym("max_bytes_val"), alSym("val")},
		[]any{alSym("max_count_val"), alSym("val")},
		[]any{alSym("timeout_ms_val"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("call-void"), "rt_w1s_chk_cap", 8}, []any{alSym("let"), []any{
		[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
		[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("max_bytes_val")}},
		[]any{alSym("cw"), alSym("i64"), []any{alSym("val->i64"), alSym("max_count_val")}},
		[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("cw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let"), []any{
		[]any{alSym("max_b"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
		[]any{alSym("cnt"), alSym("i64"), []any{alSym("sar"), alSym("cw"), 3}},
		[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("<"), alSym("max_b"), 0},
			[]any{alSym(">"), alSym("max_b"), 65536},
			[]any{alSym("<="), alSym("cnt"), 0},
		},
		[]any{alSym("ret"), []any{nil}},
	}, []any{alSym("if"), []any{alSym(">"), alSym("cnt"), 64}, []any{alSym("set!"), alSym("cnt"), 64}}, []any{alSym("let*"), []any{
		[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
		[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
	}, []any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}}, []any{alSym("let*"), []any{
		[]any{
			alSym("stride"),
			alSym("i64"),
			[]any{alSym("and"), []any{alSym("+"), alSym("max_b"), 7}, -8},
		},
		[]any{alSym("mvec_sz"), alSym("i64"), []any{alSym("shl"), alSym("cnt"), 6}},
		[]any{alSym("iov_sz"), alSym("i64"), []any{alSym("shl"), alSym("cnt"), 4}},
		[]any{alSym("sa_sz"), alSym("i64"), []any{alSym("shl"), alSym("cnt"), 5}},
		[]any{
			alSym("tot"),
			alSym("i64"),
			[]any{
				alSym("+"),
				[]any{alSym("+"), []any{alSym("+"), alSym("mvec_sz"), alSym("iov_sz")}, alSym("sa_sz")},
				[]any{
					alSym("*"),
					alSym("cnt"),
					[]any{alSym("if"), []any{alSym(">"), alSym("stride"), 0}, alSym("stride"), 8},
				},
			},
		},
		[]any{
			alSym("cap"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("tot"), 69632},
				69632,
				[]any{alSym("and"), []any{alSym("+"), alSym("tot"), 4095}, -4096},
			},
		},
		[]any{alSym("slab"), alSym("i64"), 0},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), alSym("cap"), 69632},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("cbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_udp_batch_cache"}},
				[]any{alSym("s"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("and"), []any{alSym("<"), alSym("s"), 4}, []any{alSym("=="), alSym("slab"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("p"),
							alSym("i64"),
							[]any{
								alSym("xchg"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cbase"), []any{alSym("shl"), alSym("s"), 3}}},
								0,
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("p"), 0},
						[]any{alSym("set!"), alSym("slab"), alSym("p")},
					},
				},
				[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 1}},
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), alSym("slab"), 0},
		[]any{
			alSym("set!"),
			alSym("slab"),
			[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("<="), alSym("slab"), 0},
			[]any{alSym("u>"), alSym("slab"), -4096},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("mvec"), alSym("i64"), alSym("slab")},
			[]any{alSym("iovs"), alSym("i64"), []any{alSym("+"), alSym("slab"), alSym("mvec_sz")}},
			[]any{
				alSym("sas"),
				alSym("i64"),
				[]any{alSym("+"), []any{alSym("+"), alSym("slab"), alSym("mvec_sz")}, alSym("iov_sz")},
			},
			[]any{
				alSym("bufs"),
				alSym("i64"),
				[]any{
					alSym("+"),
					[]any{alSym("+"), []any{alSym("+"), alSym("slab"), alSym("mvec_sz")}, alSym("iov_sz")},
					alSym("sa_sz"),
				},
			},
			[]any{
				alSym("bstride"),
				alSym("i64"),
				[]any{alSym("if"), []any{alSym(">"), alSym("stride"), 0}, alSym("stride"), 8},
			},
			[]any{alSym("alen_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("deadline"), alSym("i64"), -1},
			[]any{alSym("rc"), alSym("i64"), -1},
			[]any{alSym("i"), alSym("i64"), 0},
			[]any{alSym("try_mshot"), alSym("i64"), 1},
		},
		[]any{
			alSym("while"),
			[]any{alSym("=="), 1, 1},
			[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("mvec")}, 0, alSym("mvec_sz")},
			[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sas")}, 0, alSym("sa_sz")},
			[]any{alSym("set!"), alSym("i"), 0},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("cnt")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("mp"),
							alSym("i64"),
							[]any{alSym("+"), alSym("mvec"), []any{alSym("shl"), alSym("i"), 6}},
						},
						[]any{
							alSym("ip"),
							alSym("i64"),
							[]any{alSym("+"), alSym("iovs"), []any{alSym("shl"), alSym("i"), 4}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("ip")},
						0,
						[]any{alSym("+"), alSym("bufs"), []any{alSym("*"), alSym("i"), alSym("bstride")}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ip")}, 8, alSym("max_b")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("mp")},
						0,
						[]any{alSym("+"), alSym("sas"), []any{alSym("shl"), alSym("i"), 5}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("mp")},
						8,
						[]any{alSym("trunc"), alSym("i32"), 32},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 16, alSym("ip")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 24, 1},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("try_mshot"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("try_mshot"), 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("nr"), alSym("i64")}, []any{alSym("dl"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_udp_mshot_recv",
							alSym("th"),
							alSym("fd"),
							alSym("mvec"),
							alSym("cnt"),
							alSym("max_b"),
							alSym("tmo_ms"),
						},
						[]any{alSym("set!"), alSym("rc"), alSym("nr")},
						[]any{alSym("set!"), alSym("deadline"), alSym("dl")},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -1000}, []any{alSym("break")}},
				},
			},
			[]any{
				alSym("set!"),
				alSym("rc"),
				[]any{alSym("call"), "rt_acr_sys_recvmmsg", alSym("fd"), alSym("mvec"), alSym("cnt"), 64, 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("rc"), -38},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("k"), alSym("i64"), 0}},
					[]any{alSym("set!"), alSym("rc"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("cnt")},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("alen_i")},
							0,
							[]any{alSym("trunc"), alSym("i32"), 32},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("r"),
									alSym("i64"),
									[]any{
										alSym("sys"),
										alSym("recvfrom"),
										alSym("fd"),
										[]any{alSym("+"), alSym("bufs"), []any{alSym("*"), alSym("k"), alSym("bstride")}},
										alSym("max_b"),
										64,
										[]any{alSym("+"), alSym("sas"), []any{alSym("shl"), alSym("k"), 5}},
										alSym("alen_i"),
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("r"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("r"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("k"), 0},
										[]any{alSym("set!"), alSym("rc"), alSym("r")},
									},
									[]any{alSym("break")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mvec"), []any{alSym("shl"), alSym("k"), 6}}},
								56,
								[]any{alSym("trunc"), alSym("i32"), alSym("r")},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
							[]any{alSym("set!"), alSym("rc"), alSym("k")},
						},
					},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
			[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("break")}},
			[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("break")}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("tmo_ms"), 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
						[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
						[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
						[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
					[]any{alSym("break")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("<="),
						[]any{
							alSym("call"),
							"rt_acr_reactor_wait_fd_dl",
							alSym("fd"),
							1,
							alSym("wdl"),
							[]any{alSym("+"), alSym("th"), 1},
						},
						0,
					},
					[]any{alSym("break")},
				},
			},
		},
		[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
		[]any{
			alSym("if"),
			[]any{alSym("<="), alSym("rc"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("let"),
					[]any{[]any{alSym("kept"), alSym("i64"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("cap"), 69632},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_udp_batch_cache"}},
								[]any{alSym("s"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("and"), []any{alSym("<"), alSym("s"), 4}, []any{alSym("=="), alSym("kept"), 0}},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("_o"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cbase"), []any{alSym("shl"), alSym("s"), 3}}},
										0,
										0,
										alSym("slab"),
									},
									[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("kept"), 1}},
								},
								[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 1}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kept"), 0},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("slab"), alSym("cap")},
					},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("acc"), alSym("val"), []any{nil}},
				[]any{alSym("j"), alSym("i64"), []any{alSym("-"), alSym("rc"), 1}},
			},
			[]any{
				alSym("while"),
				[]any{alSym(">="), alSym("j"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mvec"), []any{alSym("shl"), alSym("j"), 6}}},
									56,
								},
							},
						},
						[]any{
							alSym("payload"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("n"), 0},
								[]any{alSym("data"), "acr_d_reactor_empty"},
								[]any{
									alSym("call"),
									"rt_w1s_str_from_buf",
									[]any{alSym("+"), alSym("bufs"), []any{alSym("*"), alSym("j"), alSym("bstride")}},
									alSym("n"),
								},
							},
						},
						[]any{
							alSym("sa"),
							alSym("i64"),
							[]any{alSym("+"), alSym("sas"), []any{alSym("shl"), alSym("j"), 5}},
						},
						[]any{
							alSym("fam"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("sa")}, 0},
								},
								65535,
							},
						},
						[]any{
							alSym("pport"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa")}, 2},
									},
									8,
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa")}, 3},
								},
							},
						},
						[]any{
							alSym("peer_ip"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("fam"), 2},
								[]any{alSym("call"), "rt_acr_fmt_ipv4", []any{alSym("+"), alSym("sa"), 4}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("fam"), 10},
									[]any{alSym("call"), "rt_acr_fmt_ipv6", []any{alSym("+"), alSym("sa"), 8}},
									[]any{alSym("data"), "acr_d_reactor_empty"},
								},
							},
						},
						[]any{
							alSym("l2"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_b_cons",
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("pport"), 3}},
								[]any{nil},
							},
						},
						[]any{
							alSym("l1"),
							alSym("val"),
							[]any{alSym("call"), "rt_b_cons", alSym("peer_ip"), alSym("l2")},
						},
						[]any{
							alSym("item"),
							alSym("val"),
							[]any{alSym("call"), "rt_b_cons", alSym("payload"), alSym("l1")},
						},
					},
					[]any{
						alSym("set!"),
						alSym("acc"),
						[]any{alSym("call"), "rt_b_cons", alSym("item"), alSym("acc")},
					},
				},
				[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kept"), alSym("i64"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cap"), 69632},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("cbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_udp_batch_cache"}},
							[]any{alSym("s"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("and"), []any{alSym("<"), alSym("s"), 4}, []any{alSym("=="), alSym("kept"), 0}},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("_o"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{
									alSym("cas"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cbase"), []any{alSym("shl"), alSym("s"), 3}}},
									0,
									0,
									alSym("slab"),
								},
								[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("kept"), 1}},
							},
							[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 1}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kept"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("slab"), alSym("cap")},
				},
			},
			[]any{alSym("ret"), alSym("acc")},
		},
	}}}}}}}
}

// Emit batched UDP send routine using Linux sendmmsg(2) with non-blocking sendto fallback.
// local
func xaAcrReactorV6UdpSendBatchRoutine() any {
	return []any{[]any{alSym("routine"), "rt_acr_udp_send_batch", []any{
		[]any{alSym("fd_val"), alSym("val")},
		[]any{alSym("host_str"), alSym("val")},
		[]any{alSym("port_val"), alSym("val")},
		[]any{alSym("pkts_val"), alSym("val")},
		[]any{alSym("timeout_ms_val"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("call-void"), "rt_w1s_chk_cap", 8}, []any{alSym("let"), []any{
		[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
		[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("host_str")}},
		[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}},
		[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 2},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_str"},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
		},
	}, []any{alSym("let*"), []any{
		[]any{alSym("ho"), alSym("i64"), []any{alSym("-"), alSym("hw"), 2}},
		[]any{
			alSym("hlen"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ho")}, 8},
		},
		[]any{alSym("port"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
		[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
	}, []any{
		alSym("if"),
		[]any{alSym("or"), []any{alSym("<"), alSym("port"), 1}, []any{alSym(">"), alSym("port"), 65535}},
		[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
	}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
			[]any{alSym("salen"), alSym("i64"), 0},
		},
		[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 28},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("ip4"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w2p_parse_ipv4", []any{alSym("+"), alSym("ho"), 16}, alSym("hlen")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("ip4"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("salen"), 16},
					[]any{
						alSym("store"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("sa_i")},
						0,
						[]any{alSym("trunc"), alSym("i16"), 2},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("sa_i")},
						2,
						[]any{
							alSym("trunc"),
							alSym("i8"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
						},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("sa_i")},
						3,
						[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("sa_i")},
						4,
						[]any{alSym("trunc"), alSym("i32"), alSym("ip4")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("call"),
							"rt_acr_parse_ipv6",
							[]any{alSym("+"), alSym("ho"), 16},
							alSym("hlen"),
							[]any{alSym("+"), alSym("sa_i"), 8},
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("salen"), 28},
						[]any{
							alSym("store"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), alSym("sa_i")},
							0,
							[]any{alSym("trunc"), alSym("i16"), 10},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("sa_i")},
							2,
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("sa_i")},
							3,
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
				[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("fd"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mvec"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2048}}},
					[]any{alSym("iovs"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}},
					[]any{alSym("cur"), alSym("val"), alSym("pkts_val")},
					[]any{alSym("total"), alSym("i64"), 0},
					[]any{alSym("deadline"), alSym("i64"), -1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("scan"), alSym("val"), alSym("cur")}, []any{alSym("cnt"), alSym("i64"), 0}},
						[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("mvec")}, 0, 2048},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("cnt"), 32},
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("scan")}, 7}, 1},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("cell"),
										alSym("i64"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("scan")}, 1},
									},
									[]any{
										alSym("hd"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cell")}, 8},
									},
									[]any{alSym("hw2"), alSym("i64"), []any{alSym("val->i64"), alSym("hd")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("hw2"), 7}, 2},
									[]any{alSym("break")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("doff"), alSym("i64"), []any{alSym("-"), alSym("hw2"), 2}},
										[]any{
											alSym("mp"),
											alSym("i64"),
											[]any{alSym("+"), alSym("mvec"), []any{alSym("shl"), alSym("cnt"), 6}},
										},
										[]any{
											alSym("ip"),
											alSym("i64"),
											[]any{alSym("+"), alSym("iovs"), []any{alSym("shl"), alSym("cnt"), 4}},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ip")},
										0,
										[]any{alSym("+"), alSym("doff"), 16},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ip")},
										8,
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("doff")}, 8},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 0, alSym("sa_i")},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("mp")},
										8,
										[]any{alSym("trunc"), alSym("i32"), alSym("salen")},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 16, alSym("ip")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 24, 1},
								},
								[]any{
									alSym("set!"),
									alSym("scan"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cell")}, 16},
								},
								[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("break")}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{alSym("call"), "rt_acr_sys_sendmmsg", alSym("fd"), alSym("mvec"), alSym("cnt"), 16448},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), -38},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("k"), alSym("i64"), 0}},
									[]any{alSym("set!"), alSym("rc"), 0},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), alSym("cnt")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("ip"),
													alSym("i64"),
													[]any{alSym("+"), alSym("iovs"), []any{alSym("shl"), alSym("k"), 4}},
												},
												[]any{
													alSym("r"),
													alSym("i64"),
													[]any{alSym("sys"), alSym("sendto"), alSym("fd"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ip")}, 0}, []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ip")}, 8}, 16448, alSym("sa_i"), alSym("salen")},
												},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("r"), -4}, []any{alSym("continue")}},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("r"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("if"), []any{alSym("=="), alSym("k"), 0}, []any{alSym("set!"), alSym("rc"), alSym("r")}},
													[]any{alSym("break")},
												},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
											[]any{alSym("set!"), alSym("rc"), alSym("k")},
										},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rc"), -11},
								[]any{
									alSym("progn"),
									[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("break")}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("tmo_ms"), 0},
											[]any{
												alSym("let-mv"),
												[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
												[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
												[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
												[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
											[]any{alSym("break")},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("<="),
												[]any{
													alSym("call"),
													"rt_acr_reactor_wait_fd_dl",
													alSym("fd"),
													4,
													alSym("wdl"),
													[]any{alSym("+"), alSym("th"), 1},
												},
												0,
											},
											[]any{alSym("break")},
										},
									},
									[]any{alSym("continue")},
								},
							},
							[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("total"), []any{alSym("+"), alSym("total"), alSym("rc")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("adv"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("adv"), alSym("rc")},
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
									[]any{alSym("set!"), alSym("adv"), []any{alSym("+"), alSym("adv"), 1}},
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("total"), 3}}},
			},
		},
	}}}}}
}

// Emit Linux UDP_GRO setsockopt and UDP_SEGMENT (GSO) sendmsg routines with negative-errno fallback.
// local
func xaAcrReactorV6UdpGsoRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_udp_set_gro",
		[]any{[]any{alSym("fd_val"), alSym("val")}, []any{alSym("enable_val"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_num"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
					[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("opt_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}}},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("opt_i")},
						0,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{alSym("if"), []any{alSym("=="), []any{alSym("val->i64"), alSym("enable_val")}, 7}, 0, 1},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("setsockopt"), alSym("fd"), 17, 104, alSym("opt_i"), 4},
							},
						},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
						[]any{
							alSym("ret"),
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("true")}, []any{nil}},
						},
					},
				},
			},
		},
	}, []any{alSym("routine"), "rt_acr_udp_send_gso", []any{
		[]any{alSym("fd_val"), alSym("val")},
		[]any{alSym("host_str"), alSym("val")},
		[]any{alSym("port_val"), alSym("val")},
		[]any{alSym("data_str"), alSym("val")},
		[]any{alSym("seg_val"), alSym("val")},
		[]any{alSym("timeout_ms_val"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("call-void"), "rt_w1s_chk_cap", 8}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
			[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("host_str")}},
			[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("port_val")}},
			[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("data_str")}},
			[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("seg_val")}},
			[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 2},
				[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 2},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_err_not_str"},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("ho"), alSym("i64"), []any{alSym("-"), alSym("hw"), 2}},
				[]any{
					alSym("hlen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ho")}, 8},
				},
				[]any{alSym("port"), alSym("i64"), []any{alSym("sar"), alSym("pw"), 3}},
				[]any{alSym("seg_sz"), alSym("i64"), []any{alSym("sar"), alSym("sw"), 3}},
				[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("port"), 1},
					[]any{alSym(">"), alSym("port"), 65535},
					[]any{alSym("<"), alSym("seg_sz"), 1},
					[]any{alSym(">"), alSym("seg_sz"), 65507},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
					[]any{alSym("salen"), alSym("i64"), 0},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 28},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ip4"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w2p_parse_ipv4", []any{alSym("+"), alSym("ho"), 16}, alSym("hlen")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("ip4"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("salen"), 16},
							[]any{
								alSym("store"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								0,
								[]any{alSym("trunc"), alSym("i16"), 2},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								2,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								3,
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("sa_i")},
								4,
								[]any{alSym("trunc"), alSym("i32"), alSym("ip4")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_acr_parse_ipv6",
									[]any{alSym("+"), alSym("ho"), 16},
									alSym("hlen"),
									[]any{alSym("+"), alSym("sa_i"), 8},
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("salen"), 28},
								[]any{
									alSym("store"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									0,
									[]any{alSym("trunc"), alSym("i16"), 10},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									2,
									[]any{
										alSym("trunc"),
										alSym("i8"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("port"), 8}, 255},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("sa_i")},
									3,
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("and"), alSym("port"), 255}},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
						[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("fd"), 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("mh"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
							[]any{alSym("iov"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
							[]any{alSym("cmsg"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
							[]any{alSym("deadline"), alSym("i64"), -1},
							[]any{alSym("rc"), alSym("i64"), -1},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("doff"),
										alSym("i64"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("data_str")}, 2},
									},
									[]any{
										alSym("dlen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("doff")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("dlen"), 0},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("rc"), 0}, []any{alSym("break")}},
								},
								[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("mh")}, 0, 56},
								[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("cmsg")}, 0, 24},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("iov")},
									0,
									[]any{alSym("+"), alSym("doff"), 16},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iov")}, 8, alSym("dlen")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cmsg")}, 0, 18},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("cmsg")},
									8,
									[]any{alSym("trunc"), alSym("i32"), 17},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("cmsg")},
									12,
									[]any{alSym("trunc"), alSym("i32"), 103},
								},
								[]any{
									alSym("store"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), alSym("cmsg")},
									16,
									[]any{alSym("trunc"), alSym("i16"), alSym("seg_sz")},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 0, alSym("sa_i")},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("mh")},
									8,
									[]any{alSym("trunc"), alSym("i32"), alSym("salen")},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 16, alSym("iov")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 24, 1},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 32, alSym("cmsg")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 40, 24},
								[]any{
									alSym("set!"),
									alSym("rc"),
									[]any{alSym("call"), "rt_acr_sys_sendmsg", alSym("fd"), alSym("mh"), 16448},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
							[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("break")}},
							[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("break")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
										[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
										[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
										[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
									[]any{alSym("break")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<="),
										[]any{
											alSym("call"),
											"rt_acr_reactor_wait_fd_dl",
											alSym("fd"),
											4,
											alSym("wdl"),
											[]any{alSym("+"), alSym("th"), 1},
										},
										0,
									},
									[]any{alSym("break")},
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
					},
				},
			},
		},
	}}}
}

// Emit Linux UDP_GRO recvmsg routine and segment-splitting helper sharing the 64 KiB slab cache.
// local
func xaAcrReactorV6UdpGroRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_udp_gro_split",
		[]any{
			[]any{alSym("buf"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("gso"), alSym("i64")},
			[]any{alSym("sa"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("fam"),
					alSym("i64"),
					[]any{
						alSym("and"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("sa")}, 0},
						},
						65535,
					},
				},
				[]any{
					alSym("pport"),
					alSym("i64"),
					[]any{
						alSym("or"),
						[]any{
							alSym("shl"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa")}, 2},
							},
							8,
						},
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa")}, 3},
						},
					},
				},
				[]any{
					alSym("peer_ip"),
					alSym("val"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("fam"), 2},
						[]any{alSym("call"), "rt_acr_fmt_ipv4", []any{alSym("+"), alSym("sa"), 4}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("fam"), 10},
							[]any{alSym("call"), "rt_acr_fmt_ipv6", []any{alSym("+"), alSym("sa"), 8}},
							[]any{alSym("data"), "acr_d_reactor_empty"},
						},
					},
				},
				[]any{
					alSym("tail"),
					alSym("val"),
					[]any{
						alSym("call"),
						"rt_b_cons",
						alSym("peer_ip"),
						[]any{
							alSym("call"),
							"rt_b_cons",
							[]any{alSym("fix-word"), []any{alSym("shl"), alSym("pport"), 3}},
							[]any{nil},
						},
					},
				},
				[]any{
					alSym("seg"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("gso"), 0},
							[]any{alSym("<"), alSym("gso"), alSym("n")},
						},
						alSym("gso"),
						alSym("n"),
					},
				},
				[]any{
					alSym("nsegs"),
					alSym("i64"),
					[]any{
						alSym("sdiv"),
						[]any{alSym("+"), alSym("n"), []any{alSym("-"), alSym("seg"), 1}},
						alSym("seg"),
					},
				},
				[]any{alSym("idx"), alSym("i64"), []any{alSym("-"), alSym("nsegs"), 1}},
				[]any{alSym("acc"), alSym("val"), []any{nil}},
			},
			[]any{
				alSym("while"),
				[]any{alSym(">="), alSym("idx"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("off"), alSym("i64"), []any{alSym("*"), alSym("idx"), alSym("seg")}},
						[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("off")}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("rem"), alSym("seg")}, alSym("rem"), alSym("seg")},
						},
						[]any{
							alSym("payload"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("slen"), 0},
								[]any{alSym("data"), "acr_d_reactor_empty"},
								[]any{
									alSym("call"),
									"rt_w1s_str_from_buf",
									[]any{alSym("+"), alSym("buf"), alSym("off")},
									alSym("slen"),
								},
							},
						},
						[]any{
							alSym("item"),
							alSym("val"),
							[]any{alSym("call"), "rt_b_cons", alSym("payload"), alSym("tail")},
						},
					},
					[]any{
						alSym("set!"),
						alSym("acc"),
						[]any{alSym("call"), "rt_b_cons", alSym("item"), alSym("acc")},
					},
				},
				[]any{alSym("set!"), alSym("idx"), []any{alSym("-"), alSym("idx"), 1}},
			},
			[]any{alSym("ret"), alSym("acc")},
		},
	}, []any{alSym("routine"), "rt_acr_udp_recv_gro", []any{
		[]any{alSym("fd_val"), alSym("val")},
		[]any{alSym("max_bytes_val"), alSym("val")},
		[]any{alSym("timeout_ms_val"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("call-void"), "rt_w1s_chk_cap", 8}, []any{alSym("let"), []any{
		[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
		[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("max_bytes_val")}},
		[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let"), []any{
		[]any{alSym("max_b"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
		[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("<="), alSym("max_b"), 0},
			[]any{alSym(">"), alSym("max_b"), 65535},
		},
		[]any{
			alSym("set!"),
			alSym("max_b"),
			[]any{alSym("if"), []any{alSym("<="), alSym("max_b"), 0}, 0, 65535},
		},
	}, []any{alSym("if"), []any{alSym("=="), alSym("max_b"), 0}, []any{alSym("ret"), []any{nil}}}, []any{alSym("let*"), []any{
		[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
		[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
	}, []any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("slab"), alSym("i64"), 0},
			[]any{alSym("cbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_udp_batch_cache"}},
			[]any{alSym("s"), alSym("i64"), 0},
		},
		[]any{
			alSym("while"),
			[]any{alSym("and"), []any{alSym("<"), alSym("s"), 4}, []any{alSym("=="), alSym("slab"), 0}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{
							alSym("xchg"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cbase"), []any{alSym("shl"), alSym("s"), 3}}},
							0,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("p"), 0},
					[]any{alSym("set!"), alSym("slab"), alSym("p")},
				},
			},
			[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 1}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("slab"), 0},
			[]any{alSym("set!"), alSym("slab"), []any{alSym("sys"), alSym("mmap"), 0, 69632, 3, 34, -1, 0}},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("<="), alSym("slab"), 0},
				[]any{alSym("u>"), alSym("slab"), -4096},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("mh"), alSym("i64"), alSym("slab")},
				[]any{alSym("iov"), alSym("i64"), []any{alSym("+"), alSym("slab"), 64}},
				[]any{alSym("sa"), alSym("i64"), []any{alSym("+"), alSym("slab"), 80}},
				[]any{alSym("cmsg"), alSym("i64"), []any{alSym("+"), alSym("slab"), 112}},
				[]any{alSym("buf"), alSym("i64"), []any{alSym("+"), alSym("slab"), 256}},
				[]any{alSym("alen_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
				[]any{alSym("deadline"), alSym("i64"), -1},
				[]any{alSym("rc"), alSym("i64"), -1},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("mh")}, 0, 56},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa")}, 0, 32},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("cmsg")}, 0, 128},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iov")}, 0, alSym("buf")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iov")}, 8, alSym("max_b")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 0, alSym("sa")},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("mh")},
					8,
					[]any{alSym("trunc"), alSym("i32"), 32},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 16, alSym("iov")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 24, 1},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 32, alSym("cmsg")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 40, 128},
				[]any{
					alSym("set!"),
					alSym("rc"),
					[]any{alSym("call"), "rt_acr_sys_recvmsg", alSym("fd"), alSym("mh"), 64},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("rc"), -38},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("alen_i")},
							0,
							[]any{alSym("trunc"), alSym("i32"), 32},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 40, 0},
						[]any{
							alSym("set!"),
							alSym("rc"),
							[]any{
								alSym("sys"),
								alSym("recvfrom"),
								alSym("fd"),
								alSym("buf"),
								alSym("max_b"),
								64,
								alSym("sa"),
								alSym("alen_i"),
							},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
				[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("break")}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("break")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tmo_ms"), 0},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
							[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
							[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
							[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
						[]any{alSym("break")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("<="),
							[]any{
								alSym("call"),
								"rt_acr_reactor_wait_fd_dl",
								alSym("fd"),
								1,
								alSym("wdl"),
								[]any{alSym("+"), alSym("th"), 1},
							},
							0,
						},
						[]any{alSym("break")},
					},
				},
			},
			[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("res"), alSym("val"), []any{nil}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("rc"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("clen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 40},
							},
							[]any{
								alSym("mflags"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("mh")}, 48},
								},
							},
							[]any{alSym("pos"), alSym("i64"), 0},
							[]any{alSym("gso"), alSym("i64"), 0},
							[]any{alSym("eff_rc"), alSym("i64"), alSym("rc")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("clen"), 128},
							[]any{alSym("set!"), alSym("clen"), 128},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("clen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cl"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cmsg"), alSym("pos")}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("cl"), 16},
										[]any{alSym(">"), []any{alSym("+"), alSym("pos"), alSym("cl")}, alSym("clen")},
									},
									[]any{alSym("break")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("lvl"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cmsg"), alSym("pos")}}, 8},
											},
										},
										[]any{
											alSym("typ"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cmsg"), alSym("pos")}}, 12},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("lvl"), 17},
											[]any{alSym("=="), alSym("typ"), 104},
											[]any{alSym(">="), alSym("cl"), 18},
										},
										[]any{
											alSym("set!"),
											alSym("gso"),
											[]any{
												alSym("and"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cmsg"), alSym("pos")}}, 16}},
												65535,
											},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("pos"),
									[]any{alSym("+"), alSym("pos"), []any{alSym("and"), []any{alSym("+"), alSym("cl"), 7}, -8}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("mflags"), 32}, 0},
							[]any{
								alSym("set!"),
								alSym("eff_rc"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("gso"), 0},
									[]any{alSym("*"), []any{alSym("sdiv"), alSym("rc"), alSym("gso")}, alSym("gso")},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("eff_rc"), 0},
							[]any{
								alSym("set!"),
								alSym("res"),
								[]any{
									alSym("call"),
									"rt_acr_udp_gro_split",
									alSym("buf"),
									alSym("eff_rc"),
									alSym("gso"),
									alSym("sa"),
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("kept"), alSym("i64"), 0}, []any{alSym("k"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("and"), []any{alSym("<"), alSym("k"), 4}, []any{alSym("=="), alSym("kept"), 0}},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("_o"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cbase"), []any{alSym("shl"), alSym("k"), 3}}},
								0,
								0,
								alSym("slab"),
							},
							[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("kept"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kept"), 0},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("slab"), 69632},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
		},
	}}}}}}
}

// Return Alien-S v2 routines for IPv6 parsing/formatting, IPv6 TCP, and non-blocking UDP.
func xaAcrReactorV6UdpRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorV6ParseRoutines(),
			xaAcrReactorV6FmtRoutines(),
			xaAcrReactorV6UdpBindRoutines(),
			xaAcrReactorV6UdpIoRoutines(),
			xaAcrReactorV6UdpRecvBatchRoutine(),
			xaAcrReactorV6UdpSendBatchRoutine(),
			xaAcrReactorV6UdpGsoRoutines(),
			xaAcrReactorV6UdpGroRoutines(),
		},
	)
}

