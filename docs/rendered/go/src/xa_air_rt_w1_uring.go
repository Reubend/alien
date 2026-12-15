// [Alien pure view (go) | 41 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Returns static data forms for uring/mmap error strings.
// The 8208-byte (16B-aligned for .bss) spinlock-protected slot table (rt_mmap_tab) is emitted in xa_comp_mod/xa_be_a64_prog_a.
func xaAirRtW1uData() any {
	return []any{
		[]any{alSym("data"), "rt_d_w1u_bad_vec", "string", "uring: expected vec"},
		[]any{alSym("data"), "rt_d_w1u_bad_strv", "string", "uring: expected vec of strings"},
		[]any{alSym("data"), "rt_d_w1u_max_batch", "string", "uring: batch exceeds 1024 entries"},
	}
}

// Acquire the mmap slot-table spinlock (matches rt_w1s_ux_lock pattern).
func xaAirRtW1uLockRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_lock",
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
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_mmap_tab"}},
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
		},
	}
}

// Release the mmap slot-table spinlock.
func xaAirRtW1uUnlockRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_unlock",
		nil,
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("store-rel"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_mmap_tab"}},
			0,
			0,
		},
	}
}

// Slot base address: rt_mmap_tab + 8 + slot_idx * 32.
func xaAirRtW1uSlotAddrRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_slot_addr",
		[]any{[]any{alSym("idx"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("ret"),
			[]any{
				alSym("+"),
				[]any{alSym("+"), []any{alSym("sym-addr"), "rt_mmap_tab"}, 8},
				[]any{alSym("shl"), alSym("idx"), 5},
			},
		},
	}
}

// fd-mmap-ro: fstat-guarded read-only mmap into opaque handle (gen<<8|slot_idx).
func xaAirRtW1uFdMmapRoRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_ro",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("len_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("off_v")}, 7}, 0},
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
				[]any{
					alSym("fd"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
				},
				[]any{
					alSym("mlen"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
				},
				[]any{
					alSym("moff"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("fd"), 2147483647},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("mlen"), 0},
					[]any{alSym("<"), alSym("moff"), 0},
					[]any{alSym("!="), []any{alSym("and"), alSym("moff"), 4095}, 0},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("src"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("src"), 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("st_mode"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
							[]any{alSym("st_size"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("st_mode"), 61440}, 32768},
								[]any{alSym("<="), alSym("st_size"), 0},
								[]any{alSym("u>"), alSym("moff"), alSym("st_size")},
								[]any{alSym("u>"), alSym("mlen"), []any{alSym("-"), alSym("st_size"), alSym("moff")}},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
						},
						[]any{alSym("call-void"), "rt_w1u_lock"},
						[]any{
							alSym("let*"),
							[]any{[]any{alSym("slot_idx"), alSym("i64"), -1}, []any{alSym("si"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("si"), 256},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("sa"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("si")}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0},
											0,
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("slot_idx"), alSym("si")},
											[]any{alSym("break")},
										},
									},
								},
								[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("slot_idx"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1u_unlock"},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -24, 3}}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sa"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("slot_idx")}}},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0, 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("gen"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("gen"), 1},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16, 1},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("gen2"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym("<"), alSym("gen"), 1}, 1, alSym("gen")},
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24, 0},
										[]any{alSym("call-void"), "rt_w1u_unlock"},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("addr"),
													alSym("i64"),
													[]any{alSym("sys"), alSym("mmap"), 0, alSym("mlen"), 1, 2, alSym("fd"), alSym("moff")},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("addr"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("call-void"), "rt_w1u_lock"},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("sa2"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("slot_idx")}}},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa2")}, 0, 0},
													},
													[]any{alSym("call-void"), "rt_w1u_unlock"},
													[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("addr"), 3}}},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("madvise"), alSym("addr"), alSym("mlen"), 3},
													[]any{alSym("call-void"), "rt_w1u_lock"},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("sa3"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("slot_idx")}}},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa3")}, 0, alSym("addr")},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa3")}, 8, alSym("mlen")},
													},
													[]any{alSym("call-void"), "rt_w1u_unlock"},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{
																alSym("shl"),
																[]any{alSym("or"), []any{alSym("shl"), alSym("gen2"), 8}, alSym("slot_idx")},
																3,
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

// Decode and validate opaque mmap handle under lock. Returns base addr (0 if unmapped/reserved/stale).
func xaAirRtW1uHandleDecodeRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_handle_decode",
		[]any{[]any{alSym("handle"), alSym("i64")}, []any{alSym("out"), alSym("ptr")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("slot_idx"), alSym("i64"), []any{alSym("and"), alSym("handle"), 255}},
				[]any{alSym("handle_gen"), alSym("i64"), []any{alSym("shr"), alSym("handle"), 8}},
			},
			[]any{alSym("if"), []any{alSym("u>="), alSym("slot_idx"), 256}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sa"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("slot_idx")}}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0},
						},
						[]any{
							alSym("mlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 8},
						},
						[]any{
							alSym("gen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<="), alSym("base"), 1},
							[]any{alSym("!="), alSym("gen"), alSym("handle_gen")},
						},
						[]any{alSym("ret"), 0},
					},
					[]any{alSym("store"), alSym("i64"), alSym("out"), 0, alSym("mlen")},
					[]any{alSym("ret"), alSym("base")},
				},
			},
		},
	}
}

// fd-munmap: validate handle, require active_readers == 0, clear slot, bump gen, munmap.
func xaAirRtW1uFdMunmapRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_munmap",
		[]any{[]any{alSym("handle_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("handle"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{alSym("call-void"), "rt_w1u_lock"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1u_handle_decode", alSym("handle"), alSym("info")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("base"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1u_unlock"},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("slot_idx"), alSym("i64"), []any{alSym("and"), alSym("handle"), 255}},
							[]any{alSym("sa"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("slot_idx")}},
							[]any{
								alSym("readers"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("readers"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1u_unlock"},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -16, 3}}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}},
								[]any{
									alSym("old_gen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 8, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sa")},
								16,
								[]any{alSym("+"), alSym("old_gen"), 1},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24, 0},
							[]any{alSym("call-void"), "rt_w1u_unlock"},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("munmap"), alSym("base"), alSym("mlen")},
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
							},
						},
					},
				},
			},
		},
	}
}

// fd-mmap-len: returns mapped byte length of handle or -EINVAL.
func xaAirRtW1uFdMmapLenRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_len",
		[]any{[]any{alSym("handle_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("handle"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{alSym("call-void"), "rt_w1u_lock"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1u_handle_decode", alSym("handle"), alSym("info")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("base"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1u_unlock"},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}}},
						[]any{alSym("call-void"), "rt_w1u_unlock"},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("mlen"), 3}}},
					},
				},
			},
		},
	}
}

// Internal: peek handle validity and bounds without holding active_readers (prevents leak across GC alloc).
func xaAirRtW1uCheckRangeRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_check_range",
		[]any{
			[]any{alSym("handle"), alSym("i64")},
			[]any{alSym("off"), alSym("i64")},
			[]any{alSym("nbytes"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("call-void"), "rt_w1u_lock"},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("base"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1u_handle_decode", alSym("handle"), alSym("info")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("base"), 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1u_unlock"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}}},
					[]any{alSym("call-void"), "rt_w1u_unlock"},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("off"), alSym("mlen")},
								[]any{alSym("u>"), alSym("nbytes"), []any{alSym("-"), alSym("mlen"), alSym("off")}},
							},
							0,
							1,
						},
					},
				},
			},
		},
	}
}

// Internal: acquire reader refcount under lock, returning base (0 on failure). Writes mlen to out[0].
func xaAirRtW1uAcquireReaderRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_acquire_reader",
		[]any{[]any{alSym("handle"), alSym("i64")}, []any{alSym("out"), alSym("ptr")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("call-void"), "rt_w1u_lock"},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("base"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w1u_handle_decode", alSym("handle"), alSym("out")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("base"), 0},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1u_unlock"}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("slot_idx"), alSym("i64"), []any{alSym("and"), alSym("handle"), 255}},
					[]any{alSym("sa"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("slot_idx")}},
					[]any{
						alSym("readers"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					24,
					[]any{alSym("+"), alSym("readers"), 1},
				},
				[]any{alSym("call-void"), "rt_w1u_unlock"},
				[]any{alSym("ret"), alSym("base")},
			},
		},
	}
}

// Internal: release reader refcount under lock.
func xaAirRtW1uReleaseReaderRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_release_reader",
		[]any{[]any{alSym("handle"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("slot_idx"), alSym("i64"), []any{alSym("and"), alSym("handle"), 255}},
				[]any{alSym("sa"), alSym("i64"), []any{alSym("call"), "rt_w1u_slot_addr", alSym("slot_idx")}},
			},
			[]any{alSym("call-void"), "rt_w1u_lock"},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("readers"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					24,
					[]any{alSym("-"), alSym("readers"), 1},
				},
			},
			[]any{alSym("call-void"), "rt_w1u_unlock"},
		},
	}
}

// fd-mmap-read-u8: bounds-checked copy from mapped region into fresh u8-vec (allocates before acquiring reader).
func xaAirRtW1uFdMmapReadU8Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_read_u8",
		[]any{
			[]any{alSym("handle_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("rlen_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("off_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rlen_v")}, 7}, 0},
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
				[]any{
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
				[]any{
					alSym("off"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
				},
				[]any{
					alSym("rlen"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rlen_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("handle"), 0},
					[]any{alSym("<"), alSym("off"), 0},
					[]any{alSym("<"), alSym("rlen"), 0},
					[]any{alSym("u>"), alSym("rlen"), 67108864},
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
					alSym("=="),
					[]any{alSym("call"), "rt_w1u_check_range", alSym("handle"), alSym("off"), alSym("rlen")},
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
						alSym("u8v"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_b_u8_vec_make",
							[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rlen"), 3}},
							[]any{alSym("fix-word"), 0},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("rlen"), 0}, []any{alSym("ret"), alSym("u8v")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("base"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1u_acquire_reader", alSym("handle"), alSym("info")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("base"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>"), alSym("off"), alSym("mlen")},
									[]any{alSym("u>"), alSym("rlen"), []any{alSym("-"), alSym("mlen"), alSym("off")}},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dst"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v")}, 5}, 16},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("off")}},
									alSym("rlen"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v")}, 5}},
									8,
									alSym("rlen"),
								},
								[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
								[]any{alSym("ret"), alSym("u8v")},
							},
						},
					},
				},
			},
		},
	}
}

// fd-mmap-read-i64: bounds-checked 8-byte LE i64 load returning full 64-bit value via rt_i64_to_val.
func xaAirRtW1uFdMmapReadI64Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_read_i64",
		[]any{[]any{alSym("handle_v"), alSym("val")}, []any{alSym("boff_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("boff_v")}, 7}, 0},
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
				[]any{
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
				[]any{
					alSym("boff"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("boff_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<="), alSym("handle"), 0}, []any{alSym("<"), alSym("boff"), 0}},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1u_acquire_reader", alSym("handle"), alSym("info")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("base"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_io_err"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("boff"), alSym("mlen")},
								[]any{alSym("u>"), 8, []any{alSym("-"), alSym("mlen"), alSym("boff")}},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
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
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("boff")}},
										0,
									},
								},
							},
							[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
							[]any{alSym("ret"), []any{alSym("call"), "rt_i64_to_val", alSym("v")}},
						},
					},
				},
			},
		},
	}
}

// fd-mmap-read-i64-vec: bulk copy count i64s from mapped region into fresh i64-vec.
func xaAirRtW1uFdMmapReadI64VecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_read_i64_vec",
		[]any{
			[]any{alSym("handle_v"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("count_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("boff_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("count_v")}, 7}, 0},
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
				[]any{
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
				[]any{
					alSym("boff"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("boff_v")}, 3},
				},
				[]any{
					alSym("count"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("count_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("handle"), 0},
					[]any{alSym("<"), alSym("boff"), 0},
					[]any{alSym("<"), alSym("count"), 0},
					[]any{alSym("u>"), alSym("count"), 8388608},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("count"), 3}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_w1u_check_range", alSym("handle"), alSym("boff"), alSym("nbytes")},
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
							alSym("iv"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_b_i64_vec_make",
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("count"), 3}},
								[]any{alSym("fix-word"), 0},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("nbytes"), 0}, []any{alSym("ret"), alSym("iv")}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("base"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1u_acquire_reader", alSym("handle"), alSym("info")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("base"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_io_err"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u>"), alSym("boff"), alSym("mlen")},
										[]any{alSym("u>"), alSym("nbytes"), []any{alSym("-"), alSym("mlen"), alSym("boff")}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("iv")}, 5}, 16},
									},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("boff")}},
									alSym("nbytes"),
								},
								[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
								[]any{alSym("ret"), alSym("iv")},
							},
						},
					},
				},
			},
		},
	}
}

// fd-mmap-read-f64-vec: bulk copy count IEEE-754 f64s from mapped region into fresh f64-vec (subtag 56).
func xaAirRtW1uFdMmapReadF64VecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_read_f64_vec",
		[]any{
			[]any{alSym("handle_v"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("count_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("boff_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("count_v")}, 7}, 0},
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
				[]any{
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
				[]any{
					alSym("boff"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("boff_v")}, 3},
				},
				[]any{
					alSym("count"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("count_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("handle"), 0},
					[]any{alSym("<"), alSym("boff"), 0},
					[]any{alSym("<"), alSym("count"), 0},
					[]any{alSym("u>"), alSym("count"), 8388608},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("count"), 3}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_w1u_check_range", alSym("handle"), alSym("boff"), alSym("nbytes")},
						0,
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
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, alSym("nbytes")}},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("count")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("fv"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}}},
						[]any{alSym("if"), []any{alSym("=="), alSym("nbytes"), 0}, []any{alSym("ret"), alSym("fv")}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("base"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w1u_acquire_reader", alSym("handle"), alSym("info")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("base"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("u>"), alSym("boff"), alSym("mlen")},
											[]any{alSym("u>"), alSym("nbytes"), []any{alSym("-"), alSym("mlen"), alSym("boff")}},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
											[]any{alSym("call-void"), "rt_w1s_io_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("memcpy"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fv")}, 5}, 16},
										},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("boff")}},
										alSym("nbytes"),
									},
									[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
									[]any{alSym("ret"), alSym("fv")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Shared 4-byte-element bulk mmap reader into fresh i32-vec (subtag 184) or f32-vec (subtag 88).
func xaAirRtW1uMmapReadVec4Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_mmap_read_vec4",
		[]any{
			[]any{alSym("handle_v"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("count_v"), alSym("val")},
			[]any{alSym("subtag"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("boff_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("count_v")}, 7}, 0},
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
				[]any{
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
				[]any{
					alSym("boff"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("boff_v")}, 3},
				},
				[]any{
					alSym("count"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("count_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("handle"), 0},
					[]any{alSym("<"), alSym("boff"), 0},
					[]any{alSym("<"), alSym("count"), 0},
					[]any{alSym("u>"), alSym("count"), 16777216},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("count"), 2}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_w1u_check_range", alSym("handle"), alSym("boff"), alSym("nbytes")},
						0,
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
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("nbytes")}, 7}, -8},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("subtag")},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("count")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nbytes"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}}},
							0,
							0,
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("vv"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}}},
						[]any{alSym("if"), []any{alSym("=="), alSym("nbytes"), 0}, []any{alSym("ret"), alSym("vv")}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("base"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w1u_acquire_reader", alSym("handle"), alSym("info")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("base"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1s_io_err"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("mlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("info"), 0}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("u>"), alSym("boff"), alSym("mlen")},
											[]any{alSym("u>"), alSym("nbytes"), []any{alSym("-"), alSym("mlen"), alSym("boff")}},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
											[]any{alSym("call-void"), "rt_w1s_io_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("memcpy"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vv")}, 5}, 16},
										},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("boff")}},
										alSym("nbytes"),
									},
									[]any{alSym("call-void"), "rt_w1u_release_reader", alSym("handle")},
									[]any{alSym("ret"), alSym("vv")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// fd-mmap-read-i32-vec: bulk copy count little-endian i32s from mapped region into fresh i32-vec (subtag 184).
func xaAirRtW1uFdMmapReadI32VecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_read_i32_vec",
		[]any{
			[]any{alSym("handle_v"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("count_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("tailcall"),
			"rt_w1u_mmap_read_vec4",
			alSym("handle_v"),
			alSym("boff_v"),
			alSym("count_v"),
			184,
		},
	}
}

// fd-mmap-read-f32-vec: bulk copy count IEEE-754 f32s from mapped region into fresh f32-vec (subtag 88).
func xaAirRtW1uFdMmapReadF32VecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_mmap_read_f32_vec",
		[]any{
			[]any{alSym("handle_v"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("count_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("tailcall"),
			"rt_w1u_mmap_read_vec4",
			alSym("handle_v"),
			alSym("boff_v"),
			alSym("count_v"),
			88,
		},
	}
}

// uring-probe: test Linux io_uring availability by attempting io_uring_setup and closing.
func xaAirRtW1uUringProbeRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_uring_probe",
		nil,
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("params"), alSym("ptr"), []any{alSym("alloca"), 120}}},
			[]any{alSym("memset"), alSym("params"), []any{alSym("trunc"), alSym("i8"), 0}, 120},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("io_uring_setup"), 8, []any{alSym("ptr->i64"), alSym("params")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("fd"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), 1, 3}}},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
				},
			},
		},
	}
}

// Internal: perform pwrite64 batch with EINTR/short-write loops and optional fdatasync.
func xaAirRtW1uPwriteFallbackRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_pwrite_fallback",
		[]any{
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("bufs_arr"), alSym("i64")},
			[]any{alSym("offs_arr"), alSym("i64")},
			[]any{alSym("lens_arr"), alSym("i64")},
			[]any{alSym("do_sync"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{[]any{alSym("total"), alSym("i64"), 0}, []any{alSym("i"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("n")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("buf"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bufs_arr"), []any{alSym("*"), alSym("i"), 8}}},
								0,
							},
						},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("lens_arr"), []any{alSym("*"), alSym("i"), 8}}},
								0,
							},
						},
						[]any{
							alSym("foff"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("offs_arr"), []any{alSym("*"), alSym("i"), 8}}},
								0,
							},
						},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("done"), alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sys"),
										alSym("pwrite64"),
										alSym("fd"),
										[]any{alSym("+"), alSym("buf"), alSym("done")},
										[]any{alSym("-"), alSym("slen"), alSym("done")},
										[]any{alSym("+"), alSym("foff"), alSym("done")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("rc"), 0},
								[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, alSym("rc"), -5}},
							},
							[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rc")}},
						},
					},
					[]any{alSym("set!"), alSym("total"), []any{alSym("+"), alSym("total"), alSym("done")}},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("do_sync"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rc"), alSym("i64"), -4}},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("rc"), -4},
						[]any{alSym("set!"), alSym("rc"), []any{alSym("sys"), alSym("fdatasync"), alSym("fd")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
				},
			},
			[]any{alSym("ret"), alSym("total")},
		},
	}
}

// Internal: perform pread64 batch with EINTR/short-read loops.
func xaAirRtW1uPreadFallbackRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_pread_fallback",
		[]any{
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("bufs_arr"), alSym("i64")},
			[]any{alSym("lens_arr"), alSym("i64")},
			[]any{alSym("offs_arr"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("i"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("n")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("buf"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bufs_arr"), []any{alSym("*"), alSym("i"), 8}}},
								0,
							},
						},
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("lens_arr"), []any{alSym("*"), alSym("i"), 8}}},
								0,
							},
						},
						[]any{
							alSym("foff"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("offs_arr"), []any{alSym("*"), alSym("i"), 8}}},
								0,
							},
						},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("done"), alSym("rlen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sys"),
										alSym("pread64"),
										alSym("fd"),
										[]any{alSym("+"), alSym("buf"), alSym("done")},
										[]any{alSym("-"), alSym("rlen"), alSym("done")},
										[]any{alSym("+"), alSym("foff"), alSym("done")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
							[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
							[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rc")}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("lens_arr"), []any{alSym("*"), alSym("i"), 8}}},
						0,
						alSym("done"),
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
			[]any{alSym("ret"), 0},
		},
	}
}

// Internal: io_uring_setup(entries) plus its SQ ring, CQ ring and SQE array mappings. Returns the ring fd and fills the
// 12-word info block at info, or a negative errno with nothing left open or mapped. info: [0]sqes [8]sq_entries
// [16]sq_ring [24]sq tail|mask<<32 [32]sq array|cq head<<32 [40]cq_ring [48]cq tail|mask<<32 [56]cqes|sq head<<32
// (ring offsets) [64]sq_ring size [72]cq_ring size [80]sqes size [88]single-mmap flag.
func xaAirRtW1uRingSetupRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_ring_setup",
		[]any{[]any{alSym("entries"), alSym("i64")}, []any{alSym("info"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("params"), alSym("ptr"), []any{alSym("alloca"), 120}}},
			[]any{alSym("memset"), alSym("params"), []any{alSym("trunc"), alSym("i8"), 0}, 120},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ring_fd"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("io_uring_setup"),
							alSym("entries"),
							[]any{alSym("ptr->i64"), alSym("params")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("ring_fd"), 0},
					[]any{alSym("ret"), alSym("ring_fd")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sq_ent"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 0}},
						},
						[]any{
							alSym("cq_ent"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 4}},
						},
						[]any{
							alSym("smm"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 20}},
								1,
							},
						},
						[]any{
							alSym("sq_arr"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 64}},
						},
						[]any{
							alSym("cq_cqes"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 100}},
						},
						[]any{
							alSym("ssz0"),
							alSym("i64"),
							[]any{alSym("+"), alSym("sq_arr"), []any{alSym("shl"), alSym("sq_ent"), 2}},
						},
						[]any{
							alSym("csz"),
							alSym("i64"),
							[]any{alSym("+"), alSym("cq_cqes"), []any{alSym("shl"), alSym("cq_ent"), 4}},
						},
						[]any{
							alSym("ssz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("smm"), 0},
									[]any{alSym(">"), alSym("csz"), alSym("ssz0")},
								},
								alSym("csz"),
								alSym("ssz0"),
							},
						},
						[]any{alSym("esz"), alSym("i64"), []any{alSym("shl"), alSym("sq_ent"), 6}},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("sq_ent"), 0},
									[]any{alSym("u<"), alSym("cq_ent"), alSym("sq_ent")},
								},
								-22,
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("ssz"), 3, 32769, alSym("ring_fd"), 0},
							},
						},
						[]any{
							alSym("cp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("sp"), 0},
								alSym("sp"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("smm"), 0},
									alSym("sp"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("csz"), 3, 32769, alSym("ring_fd"), 134217728},
								},
							},
						},
						[]any{
							alSym("ep"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("cp"), 0},
								alSym("cp"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("esz"), 3, 32769, alSym("ring_fd"), 268435456},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("ep"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym(">="), alSym("cp"), 0}, []any{alSym("=="), alSym("smm"), 0}},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("cp"), alSym("csz")},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("sp"), 0},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("sp"), alSym("ssz")},
							},
							[]any{alSym("sys-void"), alSym("close"), alSym("ring_fd")},
							[]any{alSym("ret"), alSym("ep")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("info")}}},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 0, alSym("ep")},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 8, alSym("sq_ent")},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 16, alSym("sp")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("o"),
							24,
							[]any{
								alSym("or"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 44}},
								[]any{
									alSym("shl"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 48}},
									32,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("o"),
							32,
							[]any{
								alSym("or"),
								alSym("sq_arr"),
								[]any{
									alSym("shl"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 80}},
									32,
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 40, alSym("cp")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("o"),
							48,
							[]any{
								alSym("or"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 84}},
								[]any{
									alSym("shl"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 88}},
									32,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("o"),
							56,
							[]any{
								alSym("or"),
								alSym("cq_cqes"),
								[]any{
									alSym("shl"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("params"), 40}},
									32,
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 64, alSym("ssz")},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 72, alSym("csz")},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 80, alSym("esz")},
						[]any{alSym("store"), alSym("i64"), alSym("o"), 88, alSym("smm")},
						[]any{alSym("ret"), alSym("ring_fd")},
					},
				},
			},
		},
	}
}

// Internal: unmap a ring that rt_w1u_ring_setup mapped (info as it filled it) and close its fd.
func xaAirRtW1uRingUnmapRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_ring_unmap",
		[]any{[]any{alSym("ring_fd"), alSym("i64")}, []any{alSym("info"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("info")}},
				[]any{alSym("ep"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("o"), 0}},
				[]any{alSym("sp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("o"), 16}},
				[]any{alSym("cp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("o"), 40}},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("ep"), 0},
				[]any{
					alSym("sys-void"),
					alSym("munmap"),
					alSym("ep"),
					[]any{alSym("load"), alSym("i64"), alSym("o"), 80},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("o"), 88}, 0},
					[]any{alSym(">"), alSym("cp"), 0},
				},
				[]any{
					alSym("sys-void"),
					alSym("munmap"),
					alSym("cp"),
					[]any{alSym("load"), alSym("i64"), alSym("o"), 72},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("sp"), 0},
				[]any{
					alSym("sys-void"),
					alSym("munmap"),
					alSym("sp"),
					[]any{alSym("load"), alSym("i64"), alSym("o"), 64},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("ring_fd"), 0},
				[]any{alSym("sys-void"), alSym("close"), alSym("ring_fd")},
			},
		},
	}
}

// Internal: one-shot io_uring batch (IORING_OP_WRITE=23 / IORING_OP_READ=22, then fdatasync when asked) on a ring set
// up for this call alone, falling back to pwrite64/pread64 when io_uring is unavailable. rt_w1u_ring_exec_mapped
// reaps every SQE the kernel consumed before the ring is unmapped, so no I/O on the caller's buffers outlives the call.
func xaAirRtW1uUringSubmitRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_uring_submit",
		[]any{
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("bufs_arr"), alSym("i64")},
			[]any{alSym("offs_arr"), alSym("i64")},
			[]any{alSym("lens_arr"), alSym("i64")},
			[]any{alSym("do_sync"), alSym("i64")},
			[]any{alSym("is_write"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("u>"), alSym("fd"), 2147483647}, []any{alSym("ret"), -9}},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 96}},
				[]any{
					alSym("ring_fd"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_w1u_ring_setup",
						[]any{alSym("if"), []any{alSym("<"), alSym("n"), 8}, 8, alSym("n")},
						[]any{alSym("ptr->i64"), alSym("info")},
					},
				},
				[]any{
					alSym("rc"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_w1u_ring_exec_mapped",
						alSym("ring_fd"),
						alSym("fd"),
						alSym("n"),
						alSym("bufs_arr"),
						alSym("offs_arr"),
						alSym("lens_arr"),
						alSym("do_sync"),
						alSym("is_write"),
						[]any{alSym("ptr->i64"), alSym("info")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("ring_fd"), 0},
				[]any{
					alSym("call-void"),
					"rt_w1u_ring_unmap",
					alSym("ring_fd"),
					[]any{alSym("ptr->i64"), alSym("info")},
				},
			},
			[]any{alSym("ret"), alSym("rc")},
		},
	}
}

// Check vec tag (5) and header kind (104), returning payload pointer or 0 on mismatch.
func xaAirRtW1uCheckVecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_check_vec",
		[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("out"), alSym("ptr")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("v")}, 7}, 5},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
				[]any{
					alSym("hdr"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
				},
				[]any{alSym("kind"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
			},
			[]any{alSym("if"), []any{alSym("!="), alSym("kind"), 104}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("out"), 0, alSym("n")},
				[]any{alSym("ret"), []any{alSym("+"), alSym("p"), 16}},
			},
		},
	}
}

// Internal shared pwrite implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
// Validates all inputs and prepares stack/mmap scratch BEFORE acquiring persistent ring busy flag.
func xaAirRtW1uPwriteImplRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_pwrite_impl",
		[]any{
			[]any{alSym("rh"), alSym("i64")},
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("bufs_v"), alSym("val")},
			[]any{alSym("offs_v"), alSym("val")},
			[]any{alSym("sync_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("fd"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
				},
				[]any{
					alSym("do_sync"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sync_v")}, 3},
				},
				[]any{alSym("binfo"), alSym("ptr"), []any{alSym("alloca"), 8}},
				[]any{alSym("oinfo"), alSym("ptr"), []any{alSym("alloca"), 8}},
				[]any{
					alSym("bufs_data"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w1u_check_vec", alSym("bufs_v"), alSym("binfo")},
				},
				[]any{
					alSym("offs_data"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w1u_check_vec", alSym("offs_v"), alSym("oinfo")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("bufs_data"), 0},
					[]any{alSym("=="), alSym("offs_data"), 0},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1u_bad_vec"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("binfo"), 0}},
					[]any{alSym("on"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oinfo"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("bn"), alSym("on")},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1u_bad_vec"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("bn"), 1024},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1u_max_batch"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("bn"), 0}, []any{alSym("=="), alSym("rh"), 0}},
					[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("small_scr"), alSym("ptr"), []any{alSym("alloca"), 768}},
						[]any{
							alSym("use_mm"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym(">"), alSym("bn"), 32}, 1, 0},
						},
						[]any{
							alSym("mm_ptr"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("use_mm"), 0},
								[]any{alSym("call"), "rt_w1s_mmap_anon", 24576, 0},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("use_mm"), 0},
							[]any{alSym("<"), alSym("mm_ptr"), 0},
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
							[]any{
								alSym("base_s"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("use_mm"), 0},
									alSym("mm_ptr"),
									[]any{alSym("ptr->i64"), alSym("small_scr")},
								},
							},
							[]any{
								alSym("stride"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("!="), alSym("use_mm"), 0}, 8192, 256},
							},
							[]any{alSym("bufs_arr"), alSym("i64"), alSym("base_s")},
							[]any{alSym("offs_arr"), alSym("i64"), []any{alSym("+"), alSym("base_s"), alSym("stride")}},
							[]any{
								alSym("lens_arr"),
								alSym("i64"),
								[]any{alSym("+"), alSym("base_s"), []any{alSym("*"), alSym("stride"), 2}},
							},
							[]any{
								alSym("bp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bufs_v")}, 5}, 16},
							},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("offs_v")}, 5}, 16},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("bn")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("bv"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("bp")},
											[]any{alSym("*"), alSym("i"), 8},
										},
									},
									[]any{
										alSym("ov"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("op")},
											[]any{alSym("*"), alSym("i"), 8},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("bv")}, 7}, 2},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("use_mm"), 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("mm_ptr"), 24576},
										},
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1u_bad_strv"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("ov")}, 7}, 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("use_mm"), 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("mm_ptr"), 24576},
										},
										[]any{alSym("call-void"), "rt_err_not_num"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("off_i"),
											alSym("i64"),
											[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ov")}, 3},
										},
										[]any{alSym("s_obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bv")}, 2}},
										[]any{
											alSym("s_len"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s_obj")}, 8},
										},
										[]any{alSym("s_buf"), alSym("i64"), []any{alSym("+"), alSym("s_obj"), 16}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("off_i"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("use_mm"), 0},
												[]any{alSym("sys-void"), alSym("munmap"), alSym("mm_ptr"), 24576},
											},
											[]any{alSym("call-void"), "rt_w1s_io_err"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bufs_arr"), []any{alSym("*"), alSym("i"), 8}}},
										0,
										alSym("s_buf"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("offs_arr"), []any{alSym("*"), alSym("i"), 8}}},
										0,
										alSym("off_i"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("lens_arr"), []any{alSym("*"), alSym("i"), 8}}},
										0,
										alSym("s_len"),
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rh"), 0},
										[]any{
											alSym("call"),
											"rt_w1u_uring_submit",
											alSym("fd"),
											alSym("bn"),
											alSym("bufs_arr"),
											alSym("offs_arr"),
											alSym("lens_arr"),
											alSym("do_sync"),
											1,
										},
										[]any{
											alSym("call"),
											"rt_w1u_ring_acquire_exec",
											alSym("rh"),
											alSym("fd"),
											alSym("bn"),
											alSym("bufs_arr"),
											alSym("offs_arr"),
											alSym("lens_arr"),
											alSym("do_sync"),
											1,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("use_mm"), 0},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("mm_ptr"), 24576},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
						},
					},
				},
			},
		},
	}
}

// uring-batch-pwrite-sync: validates vec inputs, submits via real io_uring (with pwrite64 fallback).
func xaAirRtW1uUringBatchPwriteRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_uring_batch_pwrite_sync",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("bufs_v"), alSym("val")},
			[]any{alSym("offs_v"), alSym("val")},
			[]any{alSym("sync_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("sync_v")}, 7}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_w1u_pwrite_impl",
				0,
				alSym("fd_v"),
				alSym("bufs_v"),
				alSym("offs_v"),
				alSym("sync_v"),
			},
		},
	}
}

// Internal shared pread implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
// Pre-allocates all GC output u8-vec buffers BEFORE acquiring persistent ring busy flag (zero GC while busy=1).
func xaAirRtW1uPreadImplRoutine() any {
	return []any{alSym("routine"), "rt_w1u_pread_impl", []any{
		[]any{alSym("rh"), alSym("i64")},
		[]any{alSym("fd_v"), alSym("val")},
		[]any{alSym("lens_v"), alSym("val")},
		[]any{alSym("offs_v"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("let*"), []any{
		[]any{alSym("linfo"), alSym("ptr"), []any{alSym("alloca"), 8}},
		[]any{alSym("oinfo"), alSym("ptr"), []any{alSym("alloca"), 8}},
		[]any{
			alSym("lens_data"),
			alSym("i64"),
			[]any{alSym("call"), "rt_w1u_check_vec", alSym("lens_v"), alSym("linfo")},
		},
		[]any{
			alSym("offs_data"),
			alSym("i64"),
			[]any{alSym("call"), "rt_w1u_check_vec", alSym("offs_v"), alSym("oinfo")},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("=="), alSym("lens_data"), 0},
			[]any{alSym("=="), alSym("offs_data"), 0},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1u_bad_vec"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let*"), []any{
		[]any{
			alSym("fd"),
			alSym("i64"),
			[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
		},
		[]any{alSym("ln"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("linfo"), 0}},
		[]any{alSym("on"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oinfo"), 0}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("ln"), alSym("on")},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1u_bad_vec"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("u>"), alSym("ln"), 1024},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1u_max_batch"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("and"), []any{alSym("=="), alSym("ln"), 0}, []any{alSym("=="), alSym("rh"), 0}},
		[]any{alSym("ret"), []any{alSym("call"), "rt_b_vec", 0, []any{alSym("i64->ptr"), 0}}},
	}, []any{alSym("let*"), []any{[]any{alSym("total"), alSym("i64"), 0}, []any{alSym("vi"), alSym("i64"), 0}}, []any{
		alSym("while"),
		[]any{alSym("<"), alSym("vi"), alSym("ln")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("lp"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("lens_v")}, 5}, 16},
				},
				[]any{
					alSym("op"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("offs_v")}, 5}, 16},
				},
				[]any{
					alSym("lv"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("lp")},
						[]any{alSym("*"), alSym("vi"), 8},
					},
				},
				[]any{
					alSym("ov"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("op")},
						[]any{alSym("*"), alSym("vi"), 8},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("lv")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("ov")}, 7}, 0},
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
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("lv")}, 3},
					},
					[]any{
						alSym("roff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ov")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("rlen"), 0}, []any{alSym("<"), alSym("roff"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("set!"), alSym("total"), []any{alSym("+"), alSym("total"), alSym("rlen")}},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("total"), 67108864},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
		[]any{alSym("set!"), alSym("vi"), []any{alSym("+"), alSym("vi"), 1}},
	}, []any{alSym("let*"), []any{
		[]any{alSym("vtot"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("ln"), 3}}},
		[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("vtot")}},
		[]any{alSym("vpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
	}, []any{
		alSym("store"),
		alSym("i64"),
		alSym("vpp"),
		0,
		[]any{alSym("or"), []any{alSym("shl"), alSym("vtot"), 8}, 104},
	}, []any{alSym("store"), alSym("i64"), alSym("vpp"), 8, alSym("ln")}, []any{
		alSym("let"),
		[]any{[]any{alSym("ni"), alSym("i64"), 0}},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("ni"), alSym("ln")},
			[]any{
				alSym("store"),
				alSym("val"),
				alSym("vpp"),
				[]any{alSym("+"), 16, []any{alSym("*"), alSym("ni"), 8}},
				[]any{nil},
			},
			[]any{alSym("set!"), alSym("ni"), []any{alSym("+"), alSym("ni"), 1}},
		},
	}, []any{alSym("let"), []any{
		[]any{
			alSym("out_v"),
			alSym("val"),
			[]any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}},
		},
	}, []any{
		alSym("let"),
		[]any{[]any{alSym("ai"), alSym("i64"), 0}},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("ai"), alSym("ln")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("lp2"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("lens_v")}, 5}, 16},
					},
					[]any{
						alSym("lv2"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), alSym("lp2")},
							[]any{alSym("*"), alSym("ai"), 8},
						},
					},
					[]any{
						alSym("rlen2"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("lv2")}, 3},
					},
					[]any{
						alSym("u8v"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_b_u8_vec_make",
							[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rlen2"), 3}},
							[]any{alSym("fix-word"), 0},
						},
					},
					[]any{
						alSym("out_p"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out_v")}, 5}, 16},
					},
					[]any{
						alSym("slot_addr"),
						alSym("i64"),
						[]any{alSym("+"), alSym("out_p"), []any{alSym("*"), alSym("ai"), 8}},
					},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("slot_addr")},
					0,
					alSym("u8v"),
				},
				[]any{
					alSym("call-void"),
					"rt_rem_slot",
					alSym("slot_addr"),
					[]any{alSym("val->i64"), alSym("u8v")},
				},
			},
			[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
		},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("small_scr"), alSym("ptr"), []any{alSym("alloca"), 768}},
			[]any{
				alSym("use_mm"),
				alSym("i64"),
				[]any{alSym("if"), []any{alSym(">"), alSym("ln"), 32}, 1, 0},
			},
			[]any{
				alSym("mm_ptr"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("use_mm"), 0},
					[]any{alSym("call"), "rt_w1s_mmap_anon", 24576, 0},
					0,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("use_mm"), 0},
				[]any{alSym("<"), alSym("mm_ptr"), 0},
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
				[]any{
					alSym("base_s"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("use_mm"), 0},
						alSym("mm_ptr"),
						[]any{alSym("ptr->i64"), alSym("small_scr")},
					},
				},
				[]any{
					alSym("stride"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("!="), alSym("use_mm"), 0}, 8192, 256},
				},
				[]any{alSym("bufs_arr"), alSym("i64"), alSym("base_s")},
				[]any{alSym("lens_arr"), alSym("i64"), []any{alSym("+"), alSym("base_s"), alSym("stride")}},
				[]any{
					alSym("offs_arr"),
					alSym("i64"),
					[]any{alSym("+"), alSym("base_s"), []any{alSym("*"), alSym("stride"), 2}},
				},
				[]any{alSym("bi"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("bi"), alSym("ln")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("out_p"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out_v")}, 5}, 16},
						},
						[]any{
							alSym("u8v"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("out_p")},
								[]any{alSym("*"), alSym("bi"), 8},
							},
						},
						[]any{
							alSym("dst"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v")}, 5}, 16},
						},
						[]any{
							alSym("lp3"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("lens_v")}, 5}, 16},
						},
						[]any{
							alSym("op3"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("offs_v")}, 5}, 16},
						},
						[]any{
							alSym("lv3"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("lp3")},
								[]any{alSym("*"), alSym("bi"), 8},
							},
						},
						[]any{
							alSym("ov3"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("op3")},
								[]any{alSym("*"), alSym("bi"), 8},
							},
						},
						[]any{
							alSym("rlen3"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("lv3")}, 3},
						},
						[]any{
							alSym("roff3"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ov3")}, 3},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("bufs_arr"), []any{alSym("*"), alSym("bi"), 8}},
						},
						0,
						alSym("dst"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("lens_arr"), []any{alSym("*"), alSym("bi"), 8}},
						},
						0,
						alSym("rlen3"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("offs_arr"), []any{alSym("*"), alSym("bi"), 8}},
						},
						0,
						alSym("roff3"),
					},
				},
				[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 1}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rh"), 0},
							[]any{
								alSym("call"),
								"rt_w1u_uring_submit",
								alSym("fd"),
								alSym("ln"),
								alSym("bufs_arr"),
								alSym("offs_arr"),
								alSym("lens_arr"),
								0,
								0,
							},
							[]any{
								alSym("call"),
								"rt_w1u_ring_acquire_exec",
								alSym("rh"),
								alSym("fd"),
								alSym("ln"),
								alSym("bufs_arr"),
								alSym("offs_arr"),
								alSym("lens_arr"),
								0,
								0,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("rc"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("use_mm"), 0},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("mm_ptr"), 24576},
						},
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ui"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("ui"), alSym("ln")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("out_p2"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out_v")}, 5}, 16},
								},
								[]any{
									alSym("u8v2"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("out_p2")},
										[]any{alSym("*"), alSym("ui"), 8},
									},
								},
								[]any{
									alSym("actual"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("lens_arr"), []any{alSym("*"), alSym("ui"), 8}},
										},
										0,
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v2")}, 5}},
								8,
								alSym("actual"),
							},
						},
						[]any{alSym("set!"), alSym("ui"), []any{alSym("+"), alSym("ui"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("use_mm"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("mm_ptr"), 24576},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("si"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("si"), alSym("ln")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("out_p3"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out_v")}, 5}, 16},
								},
								[]any{
									alSym("u8v3"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("out_p3")},
										[]any{alSym("*"), alSym("si"), 8},
									},
								},
								[]any{
									alSym("obj3"),
									alSym("i64"),
									[]any{alSym("-"), []any{alSym("val->i64"), alSym("u8v3")}, 5},
								},
								[]any{
									alSym("act"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj3")}, 8},
								},
								[]any{
									alSym("totb"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("act")}, 7}, -8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									alSym("totb"),
									[]any{
										alSym("shr"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj3")}, 0},
										8,
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("act")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("act"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
											[]any{alSym("memcpy"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}, []any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v3")}, 5}, 16}}, alSym("act")},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("nv"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
											[]any{alSym("slot_addr"), alSym("i64"), []any{alSym("+"), []any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out_v")}, 5}, 16}, []any{alSym("*"), alSym("si"), 8}}},
										},
										[]any{
											alSym("call-void"),
											"rt_rem_slot",
											alSym("slot_addr"),
											[]any{alSym("val->i64"), alSym("nv")},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("out_v")},
			},
		},
	}}}}}}}
}

// uring-batch-pread-u8: GC-safe batch pread via real io_uring (with pread64 fallback).
func xaAirRtW1uUringBatchPreadU8Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_uring_batch_pread_u8",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("lens_v"), alSym("val")},
			[]any{alSym("offs_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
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
			alSym("ret"),
			[]any{alSym("call"), "rt_w1u_pread_impl", 0, alSym("fd_v"), alSym("lens_v"), alSym("offs_v")},
		},
	}
}

// Acquire the uring slot-table spinlock.
func xaAirRtW1uUringLockRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_uring_lock",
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
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_uring_tab"}},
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
		},
	}
}

// Release the uring slot-table spinlock.
func xaAirRtW1uUringUnlockRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_uring_unlock",
		nil,
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("store-rel"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_uring_tab"}},
			0,
			0,
		},
	}
}

// Uring slot base address: rt_uring_tab + 8 + slot * 128.
func xaAirRtW1uUringSlotAddrRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_uring_slot_addr",
		[]any{[]any{alSym("idx"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("ret"),
			[]any{
				alSym("+"),
				[]any{alSym("+"), []any{alSym("sym-addr"), "rt_uring_tab"}, 8},
				[]any{alSym("shl"), alSym("idx"), 7},
			},
		},
	}
}

// uring-open: set up and mmap a persistent io_uring ring once (with transparent fallback on ENOSYS/EPERM).
// Slot layout (128B): [0]state [8]gen [16]busy [24]ring_fd (-1: pwrite64/pread64 fallback) [32..120] the
// rt_w1u_ring_setup info block (all zero for a fallback slot).
func xaAirRtW1uUringOpenRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_uring_open",
		[]any{[]any{alSym("entries_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("entries_v")}, 7}, 0},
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
					alSym("entries"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("entries_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("entries"), 1},
					[]any{alSym(">"), alSym("entries"), 1024},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{alSym("call-void"), "rt_w1u_uring_lock"},
			[]any{
				alSym("let*"),
				[]any{[]any{alSym("slot_idx"), alSym("i64"), -1}, []any{alSym("si"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("si"), 64},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sa"), alSym("i64"), []any{alSym("call"), "rt_w1u_uring_slot_addr", alSym("si")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("slot_idx"), alSym("si")},
								[]any{alSym("break")},
							},
						},
					},
					[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("slot_idx"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -24, 3}}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sa"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1u_uring_slot_addr", alSym("slot_idx")},
						},
						[]any{
							alSym("new_gen"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 8},
								1,
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0, 1},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 8, alSym("new_gen")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16, 0},
					[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 96}}},
						[]any{alSym("memset"), alSym("info"), []any{alSym("trunc"), alSym("i8"), 0}, 96},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ring_fd"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1u_ring_setup",
										alSym("entries"),
										[]any{alSym("ptr->i64"), alSym("info")},
									},
								},
							},
							[]any{alSym("call-void"), "rt_w1u_uring_lock"},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sa2"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w1u_uring_slot_addr", alSym("slot_idx")},
									},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("sa2")},
									24,
									[]any{alSym("if"), []any{alSym("<"), alSym("ring_fd"), 0}, -1, alSym("ring_fd")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), 96},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sa2"), 32}},
										alSym("k"),
										[]any{alSym("load"), alSym("i64"), alSym("info"), alSym("k")},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa2")}, 0, 2},
								[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
								[]any{
									alSym("ret"),
									[]any{
										alSym("fix-word"),
										[]any{
											alSym("shl"),
											[]any{alSym("or"), []any{alSym("shl"), alSym("new_gen"), 8}, alSym("slot_idx")},
											3,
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

// uring-close: transition state=3 (closing), wait for busy==0, preserve gen, unmap/close outside lock.
func xaAirRtW1uUringCloseRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_uring_close",
		[]any{[]any{alSym("handle_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("handle_v")}, 7}, 0},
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
					alSym("handle"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("handle_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("handle"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("slot_idx"), alSym("i64"), []any{alSym("and"), alSym("handle"), 255}},
					[]any{alSym("handle_gen"), alSym("i64"), []any{alSym("shr"), alSym("handle"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("slot_idx"), 64},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
				},
				[]any{alSym("call-void"), "rt_w1u_uring_lock"},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sa"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1u_uring_slot_addr", alSym("slot_idx")},
						},
						[]any{
							alSym("state"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0},
						},
						[]any{
							alSym("gen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("state"), 2},
							[]any{alSym("!="), alSym("gen"), alSym("handle_gen")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0, 3},
					[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{alSym("call-void"), "rt_w1u_uring_lock"},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16},
								0,
							},
							[]any{alSym("break")},
						},
						[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
						[]any{alSym("spin-hint")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ring_fd"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24},
							},
							[]any{alSym("info"), alSym("ptr"), []any{alSym("alloca"), 96}},
							[]any{alSym("k"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), 96},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("info"),
								alSym("k"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sa"), 32}},
									alSym("k"),
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sa"), 32}},
								alSym("k"),
								0,
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24, 0},
						[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
						[]any{
							alSym("call-void"),
							"rt_w1u_ring_unmap",
							alSym("ring_fd"),
							[]any{alSym("ptr->i64"), alSym("info")},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
					},
				},
			},
		},
	}
}

// Internal: drain every posted CQE into the chunk described by cx (layout at rt_w1u_ring_chunk). A CQE whose user_data
// is not an unreaped ring position of this chunk is consumed but never credited and fails the batch with -EIO. A
// credited write finishes a short completion with pwrite64; a read finishes a short read before EOF with pread64 and
// stores its final length. Ring counters are u32, so the head wraps modulo 2^32.
func xaAirRtW1uRingReapRoutine() any {
	return []any{alSym("routine"), "rt_w1u_ring_reap", []any{[]any{alSym("rp"), alSym("i64")}, []any{alSym("cxp"), alSym("i64")}}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("r"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
			[]any{alSym("cx"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cxp")}},
			[]any{alSym("cq_ptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("r"), 40}},
			[]any{alSym("pcq1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("r"), 48}},
			[]any{
				alSym("head_p"),
				alSym("ptr"),
				[]any{
					alSym("i64->ptr"),
					[]any{
						alSym("+"),
						alSym("cq_ptr"),
						[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("r"), 32}, 32},
					},
				},
			},
			[]any{
				alSym("cqes"),
				alSym("i64"),
				[]any{
					alSym("+"),
					alSym("cq_ptr"),
					[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("r"), 56}, 4294967295},
				},
			},
			[]any{
				alSym("cq_msk"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("cq_ptr"), []any{alSym("shr"), alSym("pcq1"), 32}},
						},
						0,
					},
				},
			},
			[]any{
				alSym("cq_tl"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("cq_ptr"), []any{alSym("and"), alSym("pcq1"), 4294967295}},
						},
						0,
					},
				},
			},
			[]any{
				alSym("cq_hd"),
				alSym("i64"),
				[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("head_p"), 0}},
			},
			[]any{alSym("fd"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 0}},
			[]any{alSym("is_write"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 8}},
			[]any{alSym("pos0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 40}},
			[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 48}},
		},
		[]any{
			alSym("while"),
			[]any{alSym("!="), alSym("cq_hd"), alSym("cq_tl")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cqe"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								alSym("cqes"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("cq_hd"), alSym("cq_msk")}, 4},
							},
						},
					},
					[]any{alSym("ud"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cqe"), 0}},
					[]any{
						alSym("res"),
						alSym("i64"),
						[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("cqe"), 8}},
					},
					[]any{
						alSym("rel"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("-"), alSym("ud"), alSym("pos0")}, 4294967295},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("ud"), 4294967295},
						[]any{alSym("u>="), alSym("rel"), alSym("cnt")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cx"), 72}, 0},
						[]any{alSym("store"), alSym("i64"), alSym("cx"), 72, -5},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bit_p"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), alSym("cxp"), 80},
										[]any{alSym("shl"), []any{alSym("shr"), alSym("rel"), 6}, 3},
									},
								},
							},
							[]any{alSym("bit"), alSym("i64"), []any{alSym("shl"), 1, []any{alSym("and"), alSym("rel"), 63}}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("bit_p"), 0}, alSym("bit")},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cx"), 72}, 0},
								[]any{alSym("store"), alSym("i64"), alSym("cx"), 72, -5},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("slot"), alSym("i64"), []any{alSym("shl"), alSym("rel"), 3}},
									[]any{
										alSym("want"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cx"), 32}, alSym("slot")},
											},
											0,
										},
									},
									[]any{
										alSym("buf"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cx"), 16}, alSym("slot")},
											},
											0,
										},
									},
									[]any{
										alSym("foff"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cx"), 24}, alSym("slot")},
											},
											0,
										},
									},
									[]any{alSym("done"), alSym("i64"), alSym("res")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("bit_p"),
									0,
									[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("bit_p"), 0}, alSym("bit")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("cx"),
									56,
									[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cx"), 56}, 1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("res"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cx"), 72}, 0},
										[]any{alSym("store"), alSym("i64"), alSym("cx"), 72, alSym("res")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("is_write"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("done"), alSym("want")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("wrc"),
															alSym("i64"),
															[]any{
																alSym("sys"),
																alSym("pwrite64"),
																alSym("fd"),
																[]any{alSym("+"), alSym("buf"), alSym("done")},
																[]any{alSym("-"), alSym("want"), alSym("done")},
																[]any{alSym("+"), alSym("foff"), alSym("done")},
															},
														},
													},
													[]any{alSym("if"), []any{alSym("=="), alSym("wrc"), -4}, []any{alSym("continue")}},
													[]any{
														alSym("if"),
														[]any{alSym("<="), alSym("wrc"), 0},
														[]any{
															alSym("progn"),
															[]any{
																alSym("if"),
																[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cx"), 72}, 0},
																[]any{alSym("store"), alSym("i64"), alSym("cx"), 72, []any{alSym("if"), []any{alSym("<"), alSym("wrc"), 0}, alSym("wrc"), -5}},
															},
															[]any{alSym("break")},
														},
													},
													[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("wrc")}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("cx"),
												64,
												[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cx"), 64}, alSym("done")},
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("res"), 0},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("done"), alSym("want")},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("rrc"),
																alSym("i64"),
																[]any{alSym("sys"), alSym("pread64"), alSym("fd"), []any{alSym("+"), alSym("buf"), alSym("done")}, []any{alSym("-"), alSym("want"), alSym("done")}, []any{alSym("+"), alSym("foff"), alSym("done")}},
															},
														},
														[]any{alSym("if"), []any{alSym("=="), alSym("rrc"), -4}, []any{alSym("continue")}},
														[]any{
															alSym("if"),
															[]any{alSym("<"), alSym("rrc"), 0},
															[]any{
																alSym("progn"),
																[]any{alSym("if"), []any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cx"), 72}, 0}, []any{alSym("store"), alSym("i64"), alSym("cx"), 72, alSym("rrc")}},
																[]any{alSym("break")},
															},
														},
														[]any{alSym("if"), []any{alSym("=="), alSym("rrc"), 0}, []any{alSym("break")}},
														[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rrc")}},
													},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cx"), 32}, alSym("slot")},
												},
												0,
												alSym("done"),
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
				alSym("set!"),
				alSym("cq_hd"),
				[]any{alSym("and"), []any{alSym("+"), alSym("cq_hd"), 1}, 4294967295},
			},
		},
		[]any{
			alSym("store-rel"),
			alSym("i32"),
			alSym("head_p"),
			0,
			[]any{alSym("trunc"), alSym("i32"), alSym("cq_hd")},
		},
	}}
}

// Internal: publish one chunk at the kernel's SQ head and settle it, so it never leaves a published SQE or I/O in
// flight. user_data is the SQE's ring position, so only this chunk's CQEs are credited. Consumption is read from the
// kernel SQ head, not trusted from the io_uring_enter count: a short submission is resubmitted, EINTR/EAGAIN/ENOMEM/
// EBUSY or no progress is retried up to 16 times, and any other submit error (or an exhausted budget) stops submission
// and withdraws the unconsumed SQEs (tail = head). A failed wait backs off 1 ms and waits again, since the buffers stay
// the kernel's until every consumed SQE is reaped. Returns bytes written (writes), 0 (reads) or the first error.
// cx: [0]fd [8]is_write [16]bufs [24]offs [32]lens (this chunk's slices) [40]first ring position [48]count [56]reaped
// [64]bytes written [72]first error [80..208) reaped bitmap (count <= 1024).
func xaAirRtW1uRingChunkRoutine() any {
	return []any{alSym("routine"), "rt_w1u_ring_chunk", []any{
		[]any{alSym("ring_fd"), alSym("i64")},
		[]any{alSym("rp"), alSym("i64")},
		[]any{alSym("cxp"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("r"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
			[]any{alSym("cx"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cxp")}},
			[]any{alSym("sqes_ptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("r"), 0}},
			[]any{alSym("sq_ptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("r"), 16}},
			[]any{
				alSym("tail_p"),
				alSym("ptr"),
				[]any{
					alSym("i64->ptr"),
					[]any{
						alSym("+"),
						alSym("sq_ptr"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("r"), 24}, 4294967295},
					},
				},
			},
			[]any{
				alSym("head_p"),
				alSym("ptr"),
				[]any{
					alSym("i64->ptr"),
					[]any{
						alSym("+"),
						alSym("sq_ptr"),
						[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("r"), 56}, 32},
					},
				},
			},
			[]any{
				alSym("sq_mask"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								alSym("sq_ptr"),
								[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("r"), 24}, 32},
							},
						},
						0,
					},
				},
			},
			[]any{
				alSym("sq_arr"),
				alSym("i64"),
				[]any{
					alSym("+"),
					alSym("sq_ptr"),
					[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("r"), 32}, 4294967295},
				},
			},
			[]any{alSym("fd"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 0}},
			[]any{
				alSym("op_code"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("cx"), 8}, 0},
					23,
					22,
				},
			},
			[]any{alSym("bufs"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 16}},
			[]any{alSym("offs"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 24}},
			[]any{alSym("lens"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 32}},
			[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 48}},
			[]any{
				alSym("pos0"),
				alSym("i64"),
				[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("head_p"), 0}},
			},
			[]any{alSym("ci"), alSym("i64"), 0},
			[]any{alSym("tries"), alSym("i64"), 0},
			[]any{alSym("stop"), alSym("i64"), 0},
			[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
		},
		[]any{alSym("store"), alSym("i64"), alSym("cx"), 40, alSym("pos0")},
		[]any{alSym("store"), alSym("i64"), alSym("cx"), 56, 0},
		[]any{alSym("store"), alSym("i64"), alSym("cx"), 64, 0},
		[]any{alSym("store"), alSym("i64"), alSym("cx"), 72, 0},
		[]any{
			alSym("memset"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cxp"), 80}},
			[]any{alSym("trunc"), alSym("i8"), 0},
			128,
		},
		[]any{alSym("store"), alSym("i64"), alSym("ts"), 0, 0},
		[]any{alSym("store"), alSym("i64"), alSym("ts"), 8, 1000000},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("ci"), alSym("cnt")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("pos"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("pos0"), alSym("ci")}, 4294967295},
					},
					[]any{alSym("idx"), alSym("i64"), []any{alSym("and"), alSym("pos"), alSym("sq_mask")}},
					[]any{
						alSym("sqe"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("sqes_ptr"), []any{alSym("shl"), alSym("idx"), 6}},
						},
					},
				},
				[]any{alSym("memset"), alSym("sqe"), []any{alSym("trunc"), alSym("i8"), 0}, 64},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("sqe"),
					0,
					[]any{alSym("trunc"), alSym("i8"), alSym("op_code")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("sqe"),
					4,
					[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sqe"),
					8,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("offs"), []any{alSym("shl"), alSym("ci"), 3}}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sqe"),
					16,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bufs"), []any{alSym("shl"), alSym("ci"), 3}}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("sqe"),
					24,
					[]any{
						alSym("trunc"),
						alSym("i32"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("lens"), []any{alSym("shl"), alSym("ci"), 3}}},
							0,
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("sqe"), 32, alSym("pos")},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), alSym("sq_arr"), []any{alSym("shl"), alSym("idx"), 2}},
					},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("idx")},
				},
			},
			[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
		},
		[]any{
			alSym("store-rel"),
			alSym("i32"),
			alSym("tail_p"),
			0,
			[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("pos0"), alSym("cnt")}},
		},
		[]any{
			alSym("while"),
			[]any{alSym("=="), 1, 1},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("done0"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("-"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("head_p"), 0}},
								alSym("pos0"),
							},
							4294967295,
						},
					},
					[]any{alSym("reaped0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 56}},
					[]any{alSym("inflight"), alSym("i64"), []any{alSym("-"), alSym("done0"), alSym("reaped0")}},
					[]any{
						alSym("to_sub"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("stop"), 0},
							[]any{alSym("-"), alSym("cnt"), alSym("done0")},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<="), alSym("inflight"), 0},
						[]any{alSym("=="), alSym("to_sub"), 0},
					},
					[]any{alSym("break")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("erc"),
							alSym("i64"),
							[]any{
								alSym("sys"),
								alSym("io_uring_enter"),
								alSym("ring_fd"),
								alSym("to_sub"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("to_sub"), 0},
									[]any{alSym("-"), alSym("cnt"), alSym("reaped0")},
									alSym("inflight"),
								},
								1,
								0,
								0,
							},
						},
					},
					[]any{alSym("call-void"), "rt_w1u_ring_reap", alSym("rp"), alSym("cxp")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("to_sub"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{
											alSym("-"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("head_p"), 0}},
											alSym("pos0"),
										},
										4294967295,
									},
									alSym("done0"),
								},
								[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("cx"), 56}, alSym("reaped0")},
							},
							[]any{alSym("set!"), alSym("tries"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("tries"), 16},
									[]any{
										alSym("or"),
										[]any{alSym(">="), alSym("erc"), 0},
										[]any{alSym("=="), alSym("erc"), -4},
										[]any{alSym("=="), alSym("erc"), -11},
										[]any{alSym("=="), alSym("erc"), -12},
										[]any{alSym("=="), alSym("erc"), -16},
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("tries"), []any{alSym("+"), alSym("tries"), 1}},
									[]any{alSym("sys-void"), alSym("sched_yield")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("stop"), 1},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cx"), 72}, 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("cx"),
											72,
											[]any{alSym("if"), []any{alSym("<"), alSym("erc"), 0}, alSym("erc"), -11},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("<"), alSym("erc"), 0}, []any{alSym("!="), alSym("erc"), -4}},
							[]any{alSym("sys-void"), alSym("nanosleep"), []any{alSym("ptr->i64"), alSym("ts")}, 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("khead"),
					alSym("i64"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("head_p"), 0}},
				},
				[]any{alSym("err"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cx"), 72}},
			},
			[]any{
				alSym("store-rel"),
				alSym("i32"),
				alSym("tail_p"),
				0,
				[]any{alSym("trunc"), alSym("i32"), alSym("khead")},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("err"), 0},
					alSym("err"),
					[]any{alSym("load"), alSym("i64"), alSym("cx"), 64},
				},
			},
		},
	}}
}

// Internal: run a batch on a mapped ring (rp: rt_w1u_ring_setup info block) in chunks of at most min(sq_entries, 1024)
// SQEs, each settled by rt_w1u_ring_chunk, so a failed io_uring_enter leaves neither a stale SQE for the next batch
// nor I/O in flight on the caller's buffers. ring_fd<0 falls back to pwrite64/pread64. Returns bytes written (writes),
// 0 (reads) or a negative errno.
func xaAirRtW1uRingExecMappedRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_ring_exec_mapped",
		[]any{
			[]any{alSym("ring_fd"), alSym("i64")},
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("bufs_arr"), alSym("i64")},
			[]any{alSym("offs_arr"), alSym("i64")},
			[]any{alSym("lens_arr"), alSym("i64")},
			[]any{alSym("do_sync"), alSym("i64")},
			[]any{alSym("is_write"), alSym("i64")},
			[]any{alSym("rp"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("u>"), alSym("fd"), 2147483647}, []any{alSym("ret"), -9}},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("ring_fd"), 0},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_write"), 0},
					[]any{
						alSym("call"),
						"rt_w1u_pwrite_fallback",
						alSym("fd"),
						alSym("n"),
						alSym("bufs_arr"),
						alSym("offs_arr"),
						alSym("lens_arr"),
						alSym("do_sync"),
					},
					[]any{
						alSym("call"),
						"rt_w1u_pread_fallback",
						alSym("fd"),
						alSym("n"),
						alSym("bufs_arr"),
						alSym("lens_arr"),
						alSym("offs_arr"),
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("sq_entries"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rp")}, 8},
				},
				[]any{
					alSym("max_chunk"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("u>"), alSym("sq_entries"), 1024}, 1024, alSym("sq_entries")},
				},
				[]any{alSym("cx"), alSym("ptr"), []any{alSym("alloca"), 208}},
				[]any{alSym("total"), alSym("i64"), 0},
				[]any{alSym("err_rc"), alSym("i64"), 0},
				[]any{alSym("base_i"), alSym("i64"), 0},
			},
			[]any{alSym("if"), []any{alSym("<="), alSym("max_chunk"), 0}, []any{alSym("ret"), -22}},
			[]any{alSym("store"), alSym("i64"), alSym("cx"), 0, alSym("fd")},
			[]any{alSym("store"), alSym("i64"), alSym("cx"), 8, alSym("is_write")},
			[]any{
				alSym("while"),
				[]any{
					alSym("and"),
					[]any{alSym("<"), alSym("base_i"), alSym("n")},
					[]any{alSym("=="), alSym("err_rc"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("chunk"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("base_i")}},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("chunk"), alSym("max_chunk")},
								alSym("max_chunk"),
								alSym("chunk"),
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cx"),
						16,
						[]any{alSym("+"), alSym("bufs_arr"), []any{alSym("shl"), alSym("base_i"), 3}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cx"),
						24,
						[]any{alSym("+"), alSym("offs_arr"), []any{alSym("shl"), alSym("base_i"), 3}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cx"),
						32,
						[]any{alSym("+"), alSym("lens_arr"), []any{alSym("shl"), alSym("base_i"), 3}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cx"), 48, alSym("cnt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1u_ring_chunk",
									alSym("ring_fd"),
									alSym("rp"),
									[]any{alSym("ptr->i64"), alSym("cx")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("set!"), alSym("err_rc"), alSym("rc")},
							[]any{alSym("set!"), alSym("total"), []any{alSym("+"), alSym("total"), alSym("rc")}},
						},
					},
					[]any{alSym("set!"), alSym("base_i"), []any{alSym("+"), alSym("base_i"), alSym("cnt")}},
				},
			},
			[]any{alSym("if"), []any{alSym("<"), alSym("err_rc"), 0}, []any{alSym("ret"), alSym("err_rc")}},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("is_write"), 0},
					[]any{alSym("!="), alSym("do_sync"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("frc"), alSym("i64"), -4}},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("frc"), -4},
						[]any{alSym("set!"), alSym("frc"), []any{alSym("sys"), alSym("fdatasync"), alSym("fd")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("frc"), 0}, []any{alSym("ret"), alSym("frc")}},
				},
			},
			[]any{
				alSym("ret"),
				[]any{alSym("if"), []any{alSym("!="), alSym("is_write"), 0}, alSym("total"), 0},
			},
		},
	}
}

// Internal: validate handle & gen, acquire busy=1 (rejecting -EBUSY if busy), execute mapped ring, release busy=0.
// noguard: zero GC allocations and zero traps can ever occur while busy==1!
func xaAirRtW1uRingAcquireExecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1u_ring_acquire_exec",
		[]any{
			[]any{alSym("rh"), alSym("i64")},
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("bufs_arr"), alSym("i64")},
			[]any{alSym("offs_arr"), alSym("i64")},
			[]any{alSym("lens_arr"), alSym("i64")},
			[]any{alSym("do_sync"), alSym("i64")},
			[]any{alSym("is_write"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("slot_idx"), alSym("i64"), []any{alSym("and"), alSym("rh"), 255}},
				[]any{alSym("handle_gen"), alSym("i64"), []any{alSym("shr"), alSym("rh"), 8}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("rh"), 0},
					[]any{alSym("u>="), alSym("slot_idx"), 64},
				},
				[]any{alSym("ret"), -22},
			},
			[]any{alSym("call-void"), "rt_w1u_uring_lock"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sa"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1u_uring_slot_addr", alSym("slot_idx")},
					},
					[]any{
						alSym("state"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 0},
					},
					[]any{
						alSym("gen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("state"), 2},
						[]any{alSym("!="), alSym("gen"), alSym("handle_gen")},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
						[]any{alSym("ret"), -22},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
						[]any{alSym("ret"), -16},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_w1u_uring_unlock"}, []any{alSym("ret"), 0}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ring_fd"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 24},
						},
					},
					[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1u_ring_exec_mapped",
									alSym("ring_fd"),
									alSym("fd"),
									alSym("n"),
									alSym("bufs_arr"),
									alSym("offs_arr"),
									alSym("lens_arr"),
									alSym("do_sync"),
									alSym("is_write"),
									[]any{alSym("+"), alSym("sa"), 32},
								},
							},
						},
						[]any{alSym("call-void"), "rt_w1u_uring_lock"},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 16, 0},
						[]any{alSym("call-void"), "rt_w1u_uring_unlock"},
						[]any{alSym("ret"), alSym("rc")},
					},
				},
			},
		},
	}
}

// uring-ring-pwrite-sync: submit batch writes directly on a persistent mapped io_uring ring handle.
func xaAirRtW1uUringRingPwriteSyncRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_uring_ring_pwrite_sync",
		[]any{
			[]any{alSym("rh_v"), alSym("val")},
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("bufs_v"), alSym("val")},
			[]any{alSym("offs_v"), alSym("val")},
			[]any{alSym("sync_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rh_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("sync_v")}, 7}, 0},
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
				[]any{
					alSym("rh"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rh_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("rh"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("call"),
					"rt_w1u_pwrite_impl",
					alSym("rh"),
					alSym("fd_v"),
					alSym("bufs_v"),
					alSym("offs_v"),
					alSym("sync_v"),
				},
			},
		},
	}
}

// uring-ring-pread-u8: submit batch reads directly on a persistent mapped io_uring ring handle.
func xaAirRtW1uUringRingPreadU8Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_uring_ring_pread_u8",
		[]any{
			[]any{alSym("rh_v"), alSym("val")},
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("lens_v"), alSym("val")},
			[]any{alSym("offs_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 2},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rh_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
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
				[]any{
					alSym("rh"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rh_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("rh"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("call"),
					"rt_w1u_pread_impl",
					alSym("rh"),
					alSym("fd_v"),
					alSym("lens_v"),
					alSym("offs_v"),
				},
			},
		},
	}
}

// Assembles all uring/mmap routines for the runtime linker.
func xaAirRtW1uRoutines() any {
	return []any{
		xaAirRtW1uLockRoutine(),
		xaAirRtW1uUnlockRoutine(),
		xaAirRtW1uSlotAddrRoutine(),
		xaAirRtW1uFdMmapRoRoutine(),
		xaAirRtW1uHandleDecodeRoutine(),
		xaAirRtW1uFdMunmapRoutine(),
		xaAirRtW1uFdMmapLenRoutine(),
		xaAirRtW1uCheckRangeRoutine(),
		xaAirRtW1uAcquireReaderRoutine(),
		xaAirRtW1uReleaseReaderRoutine(),
		xaAirRtW1uFdMmapReadU8Routine(),
		xaAirRtW1uFdMmapReadI64Routine(),
		xaAirRtW1uFdMmapReadI64VecRoutine(),
		xaAirRtW1uFdMmapReadF64VecRoutine(),
		xaAirRtW1uMmapReadVec4Routine(),
		xaAirRtW1uFdMmapReadI32VecRoutine(),
		xaAirRtW1uFdMmapReadF32VecRoutine(),
		xaAirRtW1uUringProbeRoutine(),
		xaAirRtW1uPwriteFallbackRoutine(),
		xaAirRtW1uPreadFallbackRoutine(),
		xaAirRtW1uRingSetupRoutine(),
		xaAirRtW1uRingUnmapRoutine(),
		xaAirRtW1uUringSubmitRoutine(),
		xaAirRtW1uCheckVecRoutine(),
		xaAirRtW1uPwriteImplRoutine(),
		xaAirRtW1uUringBatchPwriteRoutine(),
		xaAirRtW1uPreadImplRoutine(),
		xaAirRtW1uUringBatchPreadU8Routine(),
		xaAirRtW1uUringLockRoutine(),
		xaAirRtW1uUringUnlockRoutine(),
		xaAirRtW1uUringSlotAddrRoutine(),
		xaAirRtW1uUringOpenRoutine(),
		xaAirRtW1uUringCloseRoutine(),
		xaAirRtW1uRingReapRoutine(),
		xaAirRtW1uRingChunkRoutine(),
		xaAirRtW1uRingExecMappedRoutine(),
		xaAirRtW1uRingAcquireExecRoutine(),
		xaAirRtW1uUringRingPwriteSyncRoutine(),
		xaAirRtW1uUringRingPreadU8Routine(),
	}
}

