// [Alien pure view (go) | 97 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alApply(fn any, args any) any { _ = args; return fn }

// Returns static data forms: fd/adler error messages, 4 KiB CRC32C table, 1 KiB wasm32 IEEE CRC-32 table,
// and 8 KiB native slicing-by-8 IEEE CRC-32 table.
func xaAirRtW1fData() any {
	return []any{
		[]any{alSym("data"), "rt_d_w1f_bad_u8v", "string", "fd-*: expected u8-vec"},
		[]any{
			alSym("data"),
			"rt_d_w1f_bad_adler_state",
			"string",
			"adler32-*: non-canonical state (expected a, b in 0..65520)",
		},
		[]any{
			alSym("data"),
			"rt_d_w1f_bad_adler_len",
			"string",
			"adler32-combine: len2 must be non-negative",
		},
		[]any{alSym("data"), "rt_d_w1f_no_hw_media", "string", "ALIEN_NO_HW_MEDIA"},
		[]any{alSym("data"), "rt_d_w1f_a64_crc32", "string", "ALIEN_A64_CRC32"},
		[]any{alSym("data"), "rt_d_w1f_crc32c_tab", "raw", xaAirRtW1fCrcTableBytes()},
		[]any{alSym("data"), "rt_d_w1f_crc32_ieee_t0", "raw", xaAirRtW1fCrcIeeeT0Bytes()},
		[]any{alSym("data"), "rt_d_w1f_crc32_ieee_s8", "raw", xaAirRtW1fCrcIeeeS8Bytes()},
		[]any{alSym("data"), "rt_d_w1r5_qrecip", "raw", xaAirRtW1r5QrecipBytes()},
	}
}

// Translate portable Alien open-flags bitmask to Linux kernel flags, always OR-ing O_CLOEXEC.
// Portable: 0=RDONLY 1=WRONLY 2=RDWR 4=CREAT 8=EXCL 16=TRUNC 32=APPEND 64=NOFOLLOW 128=NONBLOCK 256=REGONLY.
// When NONBLOCK or REGONLY is set, also OR O_NOCTTY (256) so opening a tty device never acquires a controlling terminal.
func xaAirRtW1fOpenFlagsRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_flags",
		[]any{[]any{alSym("af"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("mode"), alSym("i64"), []any{alSym("and"), alSym("af"), 3}},
				[]any{alSym("kf"), alSym("i64"), alSym("mode")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("af"), 4}, 0},
				[]any{alSym("set!"), alSym("kf"), []any{alSym("or"), alSym("kf"), 64}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("af"), 8}, 0},
				[]any{alSym("set!"), alSym("kf"), []any{alSym("or"), alSym("kf"), 128}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("af"), 16}, 0},
				[]any{alSym("set!"), alSym("kf"), []any{alSym("or"), alSym("kf"), 512}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("af"), 32}, 0},
				[]any{alSym("set!"), alSym("kf"), []any{alSym("or"), alSym("kf"), 1024}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("af"), 64}, 0},
				[]any{
					alSym("set!"),
					alSym("kf"),
					[]any{
						alSym("or"),
						alSym("kf"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 131072, 32768},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("af"), 128}, 0},
				[]any{alSym("set!"), alSym("kf"), []any{alSym("or"), alSym("kf"), 2048}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("af"), 384}, 0},
				[]any{alSym("set!"), alSym("kf"), []any{alSym("or"), alSym("kf"), 256}},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("or"),
					alSym("kf"),
					[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 524288, 524288},
				},
			},
		},
	}
}

// Returns the fd-open builtin routine: opens a file by path with portable flags, returns fd or -errno.
// When portable flag 256 (REGONLY) is set, verifies S_IFREG on the open fd via kernel rt_w1s_stat_fd (zero /proc dep).
func xaAirRtW1fFdOpenRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_open",
		[]any{
			[]any{alSym("path"), alSym("val")},
			[]any{alSym("flags"), alSym("val")},
			[]any{alSym("mode"), alSym("val")},
		},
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
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("flags")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("mode")}, 7}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("af"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flags")}, 3},
				},
				[]any{
					alSym("am"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mode")}, 3},
				},
				[]any{alSym("kf"), alSym("i64"), []any{alSym("call"), "rt_w1f_flags", alSym("af")}},
				[]any{
					alSym("cpath"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
				},
				[]any{alSym("rc"), alSym("i64"), -4},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), alSym("rc"), -4},
				[]any{
					alSym("set!"),
					alSym("rc"),
					[]any{alSym("sys"), alSym("openat"), -100, alSym("cpath"), alSym("kf"), alSym("am")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">="), alSym("rc"), 0},
					[]any{alSym("!="), []any{alSym("and"), alSym("af"), 256}, 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
						[]any{
							alSym("src"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_stat_fd", alSym("rc"), alSym("st")},
						},
						[]any{
							alSym("fmode"),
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
							[]any{alSym("!="), []any{alSym("and"), alSym("fmode"), 61440}, 32768},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("close"), alSym("rc")},
							[]any{alSym("set!"), alSym("rc"), -22},
						},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
		},
	}
}

// Returns fd-close routine: closes an open fd, returns 0 or -errno.
func xaAirRtW1fFdCloseRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_close",
		[]any{[]any{alSym("fd_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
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
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("sys"), alSym("close"), alSym("fd")}}},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
			},
		},
	}
}

// Returns fd-size routine: fstat on open fd to get st_size, returns size or -errno.
func xaAirRtW1fFdSizeRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_size",
		[]any{[]any{alSym("fd_v"), alSym("val")}},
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
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("rc"), 0},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("fsize"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("fsize"), -1152921504606846976},
							[]any{alSym("<="), alSym("fsize"), 1152921504606846975},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("fsize"), 3}}},
						[]any{alSym("tailcall"), "rt_i64_to_val", alSym("fsize")},
					},
				},
			},
		},
	}
}

// Returns fd-pread routine: positional read of up to len bytes, returns string.
func xaAirRtW1fFdPreadRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_pread",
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
					alSym("rlen"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
				},
				[]any{
					alSym("off"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("off"), 0},
					[]any{alSym("u>"), alSym("fd"), 2147483647},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("rlen"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("rlen"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("rlen"), 67108864},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("rlen")}},
					[]any{
						alSym("buf"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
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
									[]any{alSym("+"), alSym("off"), alSym("done")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
						[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rc")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("done"), alSym("rlen")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("done"), 0},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("shrunk"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("done")}}},
							[]any{
								alSym("memcpy"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("shrunk")}, 2}, 16},
								},
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								alSym("done"),
							},
							[]any{alSym("ret"), alSym("shrunk")},
						},
					},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Returns fd-pwrite routine: positional write of string data, returns bytes written or -errno.
func xaAirRtW1fFdPwriteRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_pwrite",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("data_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("data_v")}, 7}, 2},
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
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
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
					alSym("off"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
				},
				[]any{
					alSym("co"),
					alSym("i64"),
					[]any{alSym("-"), []any{alSym("val->i64"), alSym("data_v")}, 2},
				},
				[]any{
					alSym("slen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("co")}, 8},
				},
				[]any{alSym("buf"), alSym("i64"), []any{alSym("+"), alSym("co"), 16}},
				[]any{alSym("done"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("fd"), 2147483647},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("off"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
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
								[]any{alSym("+"), alSym("off"), alSym("done")},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
					[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rc")}},
				},
			},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("done"), 3}}},
		},
	}
}

// Returns fd-write-append routine: appends data via write(2) on O_APPEND fd, returns bytes or -errno.
func xaAirRtW1fFdWriteAppendRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_write_append",
		[]any{[]any{alSym("fd_v"), alSym("val")}, []any{alSym("data_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("data_v")}, 7}, 2},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_err_not_str"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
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
			alSym("let*"),
			[]any{
				[]any{
					alSym("fd"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
				},
				[]any{
					alSym("co"),
					alSym("i64"),
					[]any{alSym("-"), []any{alSym("val->i64"), alSym("data_v")}, 2},
				},
				[]any{
					alSym("slen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("co")}, 8},
				},
				[]any{alSym("buf"), alSym("i64"), []any{alSym("+"), alSym("co"), 16}},
				[]any{alSym("done"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("fd"), 2147483647},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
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
								alSym("write"),
								alSym("fd"),
								[]any{alSym("+"), alSym("buf"), alSym("done")},
								[]any{alSym("-"), alSym("slen"), alSym("done")},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
					[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rc")}},
				},
			},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("done"), 3}}},
		},
	}
}

// Returns fd-pread-u8 routine: positional read into a fresh u8-vec.
func xaAirRtW1fFdPreadU8Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_pread_u8",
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
					alSym("rlen"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
				},
				[]any{
					alSym("off"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("off"), 0},
					[]any{alSym("<"), alSym("rlen"), 0},
					[]any{alSym("u>"), alSym("fd"), 2147483647},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_io_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("rlen"), 0},
				[]any{
					alSym("ret"),
					[]any{
						alSym("call"),
						"rt_b_u8_vec_make",
						[]any{alSym("fix-word"), 0},
						[]any{alSym("fix-word"), 0},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("rlen"), 67108864},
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
						alSym("u8v"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_b_u8_vec_make",
							[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rlen"), 3}},
							[]any{alSym("fix-word"), 0},
						},
					},
					[]any{
						alSym("base"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v")}, 5}, 16},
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
									[]any{alSym("+"), alSym("base"), alSym("done")},
									[]any{alSym("-"), alSym("rlen"), alSym("done")},
									[]any{alSym("+"), alSym("off"), alSym("done")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_io_err"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
						[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rc")}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v")}, 5}},
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("done")}, 7}, -8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							alSym("totb"),
							[]any{
								alSym("shr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj0")}, 0},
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
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("done")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("done"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u8v")}, 5}, 16},
										},
										alSym("done"),
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj0")}, 8, alSym("done")},
					[]any{alSym("ret"), alSym("u8v")},
				},
			},
		},
	}
}

// Returns fd-pwrite-u8 routine: writes len bytes from u8-vec at buf-off to file at file-off.
func xaAirRtW1fFdPwriteU8Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_pwrite_u8",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("buf_v"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("blen_v"), alSym("val")},
			[]any{alSym("foff_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("buf_v")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("bw"), 7}, 5},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_u8v"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("boff_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("blen_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("foff_v")}, 7}, 0},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_num"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("bw"), 5}}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
						248,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_u8v"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("vlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}},
						[]any{
							alSym("fd"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
						},
						[]any{
							alSym("boff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("boff_v")}, 3},
						},
						[]any{
							alSym("blen"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("blen_v")}, 3},
						},
						[]any{
							alSym("foff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("foff_v")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("boff"), 0},
							[]any{alSym("<"), alSym("blen"), 0},
							[]any{alSym("u>"), []any{alSym("+"), alSym("boff"), alSym("blen")}, alSym("vlen")},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("fd"), 2147483647},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("foff"), 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("base"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), alSym("bw"), 5}, 16, alSym("boff")},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("done"), alSym("blen")},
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
											[]any{alSym("+"), alSym("base"), alSym("done")},
											[]any{alSym("-"), alSym("blen"), alSym("done")},
											[]any{alSym("+"), alSym("foff"), alSym("done")},
										},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("rc"), 0},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("break")}},
								[]any{alSym("set!"), alSym("done"), []any{alSym("+"), alSym("done"), alSym("rc")}},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("done"), 3}}},
					},
				},
			},
		},
	}
}

// Returns fd-fdatasync routine: fdatasync syscall with EINTR retry, returns 0 or -errno.
func xaAirRtW1fFdFdatasyncRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_fdatasync",
		[]any{[]any{alSym("fd_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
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
			alSym("let*"),
			[]any{
				[]any{
					alSym("fd"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("fd_v")}, 3},
				},
				[]any{alSym("rc"), alSym("i64"), -4},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("fd"), 2147483647},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), alSym("rc"), -4},
				[]any{alSym("set!"), alSym("rc"), []any{alSym("sys"), alSym("fdatasync"), alSym("fd")}},
			},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
		},
	}
}

// Returns fd-ftruncate routine: ftruncate syscall, returns 0 or -errno.
func xaAirRtW1fFdFtruncateRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_ftruncate",
		[]any{[]any{alSym("fd_v"), alSym("val")}, []any{alSym("sz_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("sz_v")}, 7}, 0},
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
					alSym("sz"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sz_v")}, 3},
				},
				[]any{alSym("rc"), alSym("i64"), -4},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("fd"), 2147483647},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), alSym("rc"), -4},
				[]any{
					alSym("set!"),
					alSym("rc"),
					[]any{alSym("sys"), alSym("ftruncate"), alSym("fd"), alSym("sz")},
				},
			},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
		},
	}
}

// Shared fd-fallocate body: Linux fallocate(fd, mode, off, len) with EINTR retry, returning 0 or -errno (-EBADF for
// an fd outside 0..2^31-1, -EINVAL for off < 0 or len <= 0, -ENOSYS on the Apple/Windows PAL).
func xaAirRtW1fFallocateRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_fallocate",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
			[]any{alSym("mode"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("off_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("len_v")}, 7}, 0},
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
					alSym("off"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
				},
				[]any{
					alSym("n"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
				},
				[]any{alSym("rc"), alSym("i64"), -4},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("fd"), 2147483647},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -9, 3}}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("off"), 0}, []any{alSym("<="), alSym("n"), 0}},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), alSym("rc"), -4},
				[]any{
					alSym("set!"),
					alSym("rc"),
					[]any{alSym("sys"), alSym("fallocate"), alSym("fd"), alSym("mode"), alSym("off"), alSym("n")},
				},
			},
			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
		},
	}
}

// Returns fd-fallocate routine: mode 0 reserves the range and zero-extends the file size past it.
func xaAirRtW1fFdFallocateRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_fallocate",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("tailcall"), "rt_w1f_fallocate", alSym("fd_v"), alSym("off_v"), alSym("len_v"), 0},
	}
}

// Returns fd-fallocate-keep-size routine: FALLOC_FL_KEEP_SIZE (1) reserves blocks without moving EOF.
func xaAirRtW1fFdFallocateKeepRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_fallocate_keep_size",
		[]any{
			[]any{alSym("fd_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("tailcall"), "rt_w1f_fallocate", alSym("fd_v"), alSym("off_v"), alSym("len_v"), 1},
	}
}

// Returns fd-fsync-dir routine: opens dir O_RDONLY|O_DIRECTORY|O_CLOEXEC, fsync, close.
func xaAirRtW1fFdFsyncDirRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_fsync_dir",
		[]any{[]any{alSym("path"), alSym("val")}},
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
		[]any{alSym("call-void"), "rt_w1s_str_check_no_nul", alSym("path")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("cpath"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("path")}, 2}, 16},
				},
				[]any{
					alSym("oflags"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 589824, 540672},
				},
				[]any{alSym("fd"), alSym("i64"), -4},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), alSym("fd"), -4},
				[]any{
					alSym("set!"),
					alSym("fd"),
					[]any{alSym("sys"), alSym("openat"), -100, alSym("cpath"), alSym("oflags"), 0},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("fd"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("fd"), 3}}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), -4}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("rc"), -4},
					[]any{alSym("set!"), alSym("rc"), []any{alSym("sys"), alSym("fsync"), alSym("fd")}},
				},
				[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
			},
		},
	}
}

// Returns fd-flock routine: flock syscall with portable op mapping, EINTR retry, returns 0 or -errno.
// Portable ops: 1=LOCK_SH 2=LOCK_EX 4=LOCK_NB 8=LOCK_UN.
func xaAirRtW1fFdFlockRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_fd_flock",
		[]any{[]any{alSym("fd_v"), alSym("val")}, []any{alSym("op_v"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 4},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fd_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("op_v")}, 7}, 0},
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
					alSym("op"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("op_v")}, 3},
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
					[]any{alSym("=="), alSym("op"), 0},
					[]any{alSym("!="), []any{alSym("and"), alSym("op"), -16}, 0},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -22, 3}}},
			},
			[]any{
				alSym("let*"),
				[]any{[]any{alSym("kop"), alSym("i64"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("op"), 1}, 0},
					[]any{alSym("set!"), alSym("kop"), []any{alSym("or"), alSym("kop"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("op"), 2}, 0},
					[]any{alSym("set!"), alSym("kop"), []any{alSym("or"), alSym("kop"), 2}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("op"), 4}, 0},
					[]any{alSym("set!"), alSym("kop"), []any{alSym("or"), alSym("kop"), 4}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("op"), 8}, 0},
					[]any{alSym("set!"), alSym("kop"), []any{alSym("or"), alSym("kop"), 8}},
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
							[]any{alSym("sys"), alSym("flock"), alSym("fd"), alSym("kop")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
	}
}

// Fold 8 reflected CRC32C (polynomial 0x82F63B78) shift steps into c, for the build-time slicing table.
func xaAirRtW1fCrcSteps(c any, k any) any {
	if (k >= 8) {
		return c
	} else {
		return xaAirRtW1fCrcSteps(
			func() any { if ((c & 1) == 1) { return (alShr(c, 1) ^ 2197175160) }; return alShr(c, 1) }(),
			alWrap((k + 1)),
		)
	}
}

// Build the 256-entry base CRC32C table T0 (byte -> CRC) as a list, accumulating in reverse.
func xaAirRtW1fCrcT0(i any, acc any) any {
	if (i >= 256) {
		return reverse(acc)
	} else {
		return xaAirRtW1fCrcT0(alWrap((i + 1)), alCons(xaAirRtW1fCrcSteps(i, 0), acc))
	}
}

// Derive the next slicing table Tk[i] = (Tk-1[i] >> 8) ^ T0[Tk-1[i] & 255] from the previous table list.
func xaAirRtW1fCrcNext(prev any, t0v any, acc any) any {
	if (prev == nil) {
		return reverse(acc)
	} else {
		x := alHead(prev)
		return xaAirRtW1fCrcNext(alTail(prev), t0v, alCons((alShr(x, 8) ^ alAt(t0v, (x & 255))), acc))
	}
}

// Append the little-endian bytes of each u32 in ws onto acc (reversed), for the raw slicing-table data.
func xaAirRtW1fCrcLeBytes(ws any, acc any) any {
	if (ws == nil) {
		return acc
	} else {
		w := alHead(ws)
		return xaAirRtW1fCrcLeBytes(
			alTail(ws),
			alCons((alShr(w, 24) & 255), alCons((alShr(w, 16) & 255), alCons((alShr(w, 8) & 255), alCons((w & 255), acc)))),
		)
	}
}

// Return the 4 KiB slicing-by-4 CRC32C table (T0..T3, 256 LE u32 each) as a raw byte list for the portable loop.
func xaAirRtW1fCrcTableBytes() any {
	t0 := xaAirRtW1fCrcT0(0, nil)
	t0v := alApply(vec, t0)
	t1 := xaAirRtW1fCrcNext(t0, t0v, nil)
	t2 := xaAirRtW1fCrcNext(t1, t0v, nil)
	t3 := xaAirRtW1fCrcNext(t2, t0v, nil)
	return reverse(
		xaAirRtW1fCrcLeBytes(
			t3,
			xaAirRtW1fCrcLeBytes(t2, xaAirRtW1fCrcLeBytes(t1, xaAirRtW1fCrcLeBytes(t0, nil))),
		),
	)
}

// Portable CRC32C over raw bytes, chaining a finished CRC like dbt/crc32c-update: slicing-by-4 over the
// `rt_d_w1f_crc32c_tab` table, then a byte loop. The fallback on AArch64 and on x86-64 without SSE4.2.
func xaAirRtW1fCrc32cSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_crc32c_sw",
		[]any{
			[]any{alSym("seed"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("crc"),
					alSym("i64"),
					[]any{alSym("xor"), []any{alSym("and"), alSym("seed"), 4294967295}, 4294967295},
				},
				[]any{
					alSym("tab"),
					alSym("i64"),
					[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1f_crc32c_tab"}},
				},
				[]any{alSym("pos"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 4}, alSym("len")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("x"),
							alSym("i64"),
							[]any{
								alSym("xor"),
								alSym("crc"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("pos")}},
										0,
									},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("crc"),
						[]any{
							alSym("xor"),
							[]any{
								alSym("xor"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 3072}},
										[]any{alSym("shl"), []any{alSym("and"), alSym("x"), 255}, 2},
									},
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 2048}},
										[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("x"), 8}, 255}, 2},
									},
								},
							},
							[]any{
								alSym("xor"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 1024}},
										[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("x"), 16}, 255}, 2},
									},
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("tab")},
										[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("x"), 24}, 255}, 2},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 4}},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("pos"), alSym("len")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("b"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("pos")}},
									0,
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("crc"),
						[]any{
							alSym("xor"),
							[]any{alSym("shr"), alSym("crc"), 8},
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("tab")},
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("xor"), alSym("crc"), alSym("b")}, 255}, 2},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
				},
			},
			[]any{
				alSym("ret"),
				[]any{alSym("xor"), []any{alSym("and"), alSym("crc"), 4294967295}, 4294967295},
			},
		},
	}
}

// CRC32C dispatcher over raw bytes: the SSE4.2 `rt_crc32c_hw` leaf when `rt_has_sse42` is 1, else the portable
// `rt_crc32c_sw` loop (bit-identical, neither allocates). A flag still 0 (no static-ELF startup probe) is settled
// first by the leaf's probe mode; the AArch64 stub returns its first argument, 0, so it keeps the portable loop.
func xaAirRtW1fCrc32cRawRoutine() any {
	return []any{
		alSym("routine"),
		"rt_crc32c_raw",
		[]any{
			[]any{alSym("seed"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
		},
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
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sse42"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("f"), 3}, 0},
						[]any{alSym("set!"), alSym("f"), []any{alSym("call"), "rt_crc32c_hw", 0, 0, -1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 1}, 0},
						[]any{
							alSym("tailcall"),
							"rt_crc32c_hw",
							[]any{alSym("and"), alSym("seed"), 4294967295},
							alSym("base"),
							alSym("len"),
						},
					},
					[]any{alSym("tailcall"), "rt_crc32c_sw", alSym("seed"), alSym("base"), alSym("len")},
				},
			},
			[]any{
				alSym("apple"),
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sse42"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("f"), 3}, 0},
						[]any{alSym("set!"), alSym("f"), []any{alSym("call"), "rt_crc32c_hw", 0, 0, -1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 1}, 0},
						[]any{
							alSym("tailcall"),
							"rt_crc32c_hw",
							[]any{alSym("and"), alSym("seed"), 4294967295},
							alSym("base"),
							alSym("len"),
						},
					},
					[]any{alSym("tailcall"), "rt_crc32c_sw", alSym("seed"), alSym("base"), alSym("len")},
				},
			},
			[]any{
				alSym("aarch64"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sse42"}},
						},
						[]any{alSym("f"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("f"), 3}, 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("p_ov"),
									alSym("i64"),
									[]any{
										alSym("call-ext-raw"),
										"getenv",
										0,
										[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1f_a64_crc32"}}, 14},
									},
								},
								[]any{
									alSym("dis"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("p_ov"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_ov")}, 0},
												},
												48,
											},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_ov")}, 1},
												},
												0,
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("hw"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("dis"), 0},
										[]any{alSym("call-ext-raw"), "getauxval", 0, 16},
										0,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("f"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dis"), 0},
										[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 128}, 0},
									},
									1,
									2,
								},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, alSym("f")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 1}, 0},
						[]any{
							alSym("tailcall"),
							"rt_crc32c_hw",
							[]any{alSym("and"), alSym("seed"), 4294967295},
							alSym("base"),
							alSym("len"),
						},
					},
					[]any{alSym("tailcall"), "rt_crc32c_sw", alSym("seed"), alSym("base"), alSym("len")},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sse42"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("f"), 3}, 0},
						[]any{alSym("set!"), alSym("f"), []any{alSym("call"), "rt_crc32c_hw", 0, 0, -1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 1}, 0},
						[]any{
							alSym("tailcall"),
							"rt_crc32c_hw",
							[]any{alSym("and"), alSym("seed"), 4294967295},
							alSym("base"),
							alSym("len"),
						},
					},
					[]any{alSym("tailcall"), "rt_crc32c_sw", alSym("seed"), alSym("base"), alSym("len")},
				},
			},
		},
	}
}

// Pure CRC32C builtin for u8-vec: (crc32c-u8-vec seed buf off len) -> i64.
func xaAirRtW1fCrc32cU8VecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_crc32c_u8_vec",
		[]any{
			[]any{alSym("seed_v"), alSym("val")},
			[]any{alSym("buf_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("buf_v")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("bw"), 7}, 5},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_u8v"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("seed_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("off_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("len_v")}, 7}, 0},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_num"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("bw"), 5}}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
						248,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_u8v"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("vlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}},
						[]any{
							alSym("seed"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("seed_v")}, 3},
						},
						[]any{
							alSym("off"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
						},
						[]any{
							alSym("blen"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("off"), 0},
							[]any{alSym("<"), alSym("blen"), 0},
							[]any{alSym("u>"), []any{alSym("+"), alSym("off"), alSym("blen")}, alSym("vlen")},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("base"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), alSym("bw"), 5}, 16, alSym("off")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("blen"), 0},
							[]any{
								alSym("ret"),
								[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("and"), alSym("seed"), 4294967295}, 3}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("crc"),
									alSym("i64"),
									[]any{alSym("call"), "rt_crc32c_raw", alSym("seed"), alSym("base"), alSym("blen")},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("crc"), 3}}},
						},
					},
				},
			},
		},
	}
}

// Pure CRC32C builtin for str: (crc32c-str seed s off len) -> i64.
func xaAirRtW1fCrc32cStrRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_crc32c_str",
		[]any{
			[]any{alSym("seed_v"), alSym("val")},
			[]any{alSym("s_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s_v")}}},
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
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("seed_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("off_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("len_v")}, 7}, 0},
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
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 2}}},
					[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
					[]any{
						alSym("seed"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("seed_v")}, 3},
					},
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
					},
					[]any{
						alSym("blen"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("off"), 0},
						[]any{alSym("<"), alSym("blen"), 0},
						[]any{alSym("u>"), []any{alSym("+"), alSym("off"), alSym("blen")}, alSym("slen")},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), alSym("sw"), 2}, 16, alSym("off")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("blen"), 0},
						[]any{
							alSym("ret"),
							[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("and"), alSym("seed"), 4294967295}, 3}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("crc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_crc32c_raw", alSym("seed"), alSym("base"), alSym("blen")},
							},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("crc"), 3}}},
					},
				},
			},
		},
	}
}

// Fold 8 reflected IEEE 802.3 CRC-32 (polynomial 0xEDB88320) shift steps into c, for build-time tables.
func xaAirRtW1fCrcIeeeSteps(c any, k any) any {
	if (k >= 8) {
		return c
	} else {
		return xaAirRtW1fCrcIeeeSteps(
			func() any { if ((c & 1) == 1) { return (alShr(c, 1) ^ 3988292384) }; return alShr(c, 1) }(),
			alWrap((k + 1)),
		)
	}
}

// Build the 256-entry base IEEE CRC-32 table T0 (byte -> CRC) as a list, accumulating in reverse.
func xaAirRtW1fCrcIeeeT0(i any, acc any) any {
	if (i >= 256) {
		return reverse(acc)
	} else {
		return xaAirRtW1fCrcIeeeT0(alWrap((i + 1)), alCons(xaAirRtW1fCrcIeeeSteps(i, 0), acc))
	}
}

// Return the compact 1 KiB IEEE CRC-32 table T0 (256 LE u32s) for wasm32 so web/WASI bundles stay lean.
func xaAirRtW1fCrcIeeeT0Bytes() any {
	return reverse(xaAirRtW1fCrcLeBytes(xaAirRtW1fCrcIeeeT0(0, nil), nil))
}

// Return the 8 KiB slicing-by-8 IEEE CRC-32 table (T0..T7, 256 LE u32 each) for the native portable fallback.
func xaAirRtW1fCrcIeeeS8Bytes() any {
	t0 := xaAirRtW1fCrcIeeeT0(0, nil)
	t0v := alApply(vec, t0)
	t1 := xaAirRtW1fCrcNext(t0, t0v, nil)
	t2 := xaAirRtW1fCrcNext(t1, t0v, nil)
	t3 := xaAirRtW1fCrcNext(t2, t0v, nil)
	t4 := xaAirRtW1fCrcNext(t3, t0v, nil)
	t5 := xaAirRtW1fCrcNext(t4, t0v, nil)
	t6 := xaAirRtW1fCrcNext(t5, t0v, nil)
	t7 := xaAirRtW1fCrcNext(t6, t0v, nil)
	__th_1 := nil
	__th_2 := xaAirRtW1fCrcLeBytes(t0, __th_1)
	__th_3 := xaAirRtW1fCrcLeBytes(t1, __th_2)
	__th_4 := xaAirRtW1fCrcLeBytes(t2, __th_3)
	__th_5 := xaAirRtW1fCrcLeBytes(t3, __th_4)
	__th_6 := xaAirRtW1fCrcLeBytes(t4, __th_5)
	__th_7 := xaAirRtW1fCrcLeBytes(t5, __th_6)
	__th_8 := xaAirRtW1fCrcLeBytes(t6, __th_7)
	__th_9 := xaAirRtW1fCrcLeBytes(t7, __th_8)
	return reverse(__th_9)
}

// Hardware leaf stubs for IEEE CRC-32 and Adler-32: replaced by hand-assembled PCLMULQDQ / AVX2 / SSSE3 leaves on
// x86-64 SysV (`x64-hw-leaf`) and PMULL / NEON leaves on AArch64 (`a64-media-hw`); portable stubs elsewhere.
func xaAirRtW1fMediaHwProbeRoutine() any {
	return []any{
		alSym("routine"),
		"rt_media_hw_probe",
		[]any{[]any{alSym("envp"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("attrs"),
			alSym("noguard"),
			alSym("noinline"),
			alSym("x64-hw-leaf"),
			alSym("a64-media-hw"),
		},
		[]any{alSym("ret"), 1},
	}
}

// Hardware IEEE CRC-32 leaf stub (len >= 16): PCLMULQDQ / VPCLMULQDQ on x86-64 SysV, PMULL on AArch64.
func xaAirRtW1fCrc32IeeeHwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_crc32_ieee_hw",
		[]any{
			[]any{alSym("seed"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
			[]any{alSym("mode"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("attrs"),
			alSym("noguard"),
			alSym("noinline"),
			alSym("x64-hw-leaf"),
			alSym("a64-media-hw"),
		},
		[]any{alSym("ret"), 0},
	}
}

// Hardware Adler-32 leaf stub (len % 32 == 0 for AVX2 mode 2; len % 16 == 0 for SSSE3/NEON mode 1).
func xaAirRtW1fAdler32HwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_adler32_hw",
		[]any{
			[]any{alSym("state"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
			[]any{alSym("mode"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("attrs"),
			alSym("noguard"),
			alSym("noinline"),
			alSym("x64-hw-leaf"),
			alSym("a64-media-hw"),
		},
		[]any{alSym("ret"), 0},
	}
}

// Lazy cached media hardware feature flags: on native targets bit 0 = probed, bit 1 = PCLMULQDQ/PMULL CRC-32,
// bit 2 = AVX2/NEON Adler-32/R4, bit 3 = SSSE3 Adler-32/R4/CRC-32 tail, bit 4 = VPCLMULQDQ+AVX2 CRC-32
// (honors ALIEN_NO_HW_MEDIA=1/2/3; uses acquire/release for thread-safe --lib init). On wasm32 returns
// rt_media_hw_probe(0): 1 when SIMD128 R4 leaves are enabled (default), 0 under --wasm-no-simd.
func xaAirRtW1fMediaHwFlagsRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_media_hw_flags",
		nil,
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("impl"),
			[]any{alSym("wasm32"), []any{alSym("ret"), []any{alSym("call"), "rt_media_hw_probe", 0}}},
			[]any{alSym("windows"), []any{alSym("ret"), 1}},
			[]any{alSym("freestanding"), []any{alSym("ret"), 1}},
			[]any{
				alSym("apple"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_media_hw_flags"}},
						},
						[]any{alSym("f"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p_no"),
								alSym("i64"),
								[]any{
									alSym("call-ext-raw"),
									"getenv",
									0,
									[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1f_no_hw_media"}}, 14},
								},
							},
							[]any{
								alSym("dis"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("p_no"), 0},
										[]any{
											alSym("=="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 0},
											},
											49,
										},
										[]any{
											alSym("=="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 1},
											},
											0,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dis"), 1},
									1,
									[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 7, 1},
								},
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, alSym("v")},
						[]any{alSym("ret"), alSym("v")},
					},
				},
			},
			[]any{
				alSym("static"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_media_hw_flags"}},
						},
						[]any{alSym("f"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_media_hw_probe",
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_envp"}},
										0,
									},
								},
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, alSym("v")},
						[]any{alSym("ret"), alSym("v")},
					},
				},
			},
			[]any{
				alSym("aarch64"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_media_hw_flags"}},
						},
						[]any{alSym("f"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
					[]any{
						alSym("let*"),
						[]any{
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
							[]any{alSym("v"), alSym("i64"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("envp"), 0},
							[]any{alSym("set!"), alSym("v"), []any{alSym("call"), "rt_media_hw_probe", alSym("envp")}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("p_no"),
										alSym("i64"),
										[]any{
											alSym("call-ext-raw"),
											"getenv",
											0,
											[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1f_no_hw_media"}}, 14},
										},
									},
									[]any{
										alSym("dis"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("p_no"), 0},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 0},
													},
													49,
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 1},
													},
													0,
												},
											},
											1,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dis"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("call-ext-raw"), "getauxval", 0, 16}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("=="), alSym("hw"), 0},
												[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 2}, 0},
											},
											[]any{
												alSym("set!"),
												alSym("v"),
												[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("hw"), 16}, 0}, 7, 5},
											},
										},
									},
								},
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, alSym("v")},
						[]any{alSym("ret"), alSym("v")},
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_media_hw_flags"}},
						},
						[]any{alSym("f"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
					[]any{
						alSym("let*"),
						[]any{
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
							[]any{alSym("v"), alSym("i64"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("envp"), 0},
							[]any{alSym("set!"), alSym("v"), []any{alSym("call"), "rt_media_hw_probe", alSym("envp")}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("p_no"),
										alSym("i64"),
										[]any{
											alSym("call-ext-raw"),
											"getenv",
											0,
											[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1f_no_hw_media"}}, 14},
										},
									},
									[]any{
										alSym("c0"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("p_no"), 0},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 0},
											},
											0,
										},
									},
									[]any{
										alSym("c1"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym(">="), alSym("c0"), 49}, []any{alSym("<="), alSym("c0"), 51}},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 1},
											},
											1,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 49}, []any{alSym("=="), alSym("c1"), 0}},
									[]any{alSym("set!"), alSym("v"), 1},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("call"), "rt_media_hw_probe", 0}}},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 50}, []any{alSym("=="), alSym("c1"), 0}},
											[]any{alSym("set!"), alSym("v"), []any{alSym("and"), alSym("hw"), -21}},
											[]any{
												alSym("if"),
												[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 51}, []any{alSym("=="), alSym("c1"), 0}},
												[]any{alSym("set!"), alSym("v"), []any{alSym("and"), alSym("hw"), -17}},
												[]any{alSym("set!"), alSym("v"), alSym("hw")},
											},
										},
									},
								},
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, alSym("v")},
						[]any{alSym("ret"), alSym("v")},
					},
				},
			},
		},
	}
}

// Portable IEEE 802.3 CRC-32 over raw bytes: compact 1 KiB T0 table on wasm32 (4-byte unrolled Sarwate loop),
// 8 KiB slicing-by-8 table on native targets, followed by a byte tail loop.
func xaAirRtW1fCrc32IeeeSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_crc32_ieee_sw",
		[]any{
			[]any{alSym("seed"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("impl"),
			[]any{
				alSym("wasm32"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("crc"),
							alSym("i64"),
							[]any{alSym("xor"), []any{alSym("and"), alSym("seed"), 4294967295}, 4294967295},
						},
						[]any{
							alSym("tab"),
							alSym("i64"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1f_crc32_ieee_t0"}},
						},
						[]any{alSym("p"), alSym("i64"), alSym("base")},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("len")}},
						[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("end"), 3}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("p"), alSym("lim4")},
						[]any{
							alSym("set!"),
							alSym("crc"),
							[]any{
								alSym("xor"),
								alSym("crc"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 0},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("crc"),
							[]any{
								alSym("xor"),
								[]any{alSym("shr"), alSym("crc"), 8},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("tab")},
										[]any{alSym("shl"), []any{alSym("and"), alSym("crc"), 255}, 2},
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("crc"),
							[]any{
								alSym("xor"),
								[]any{alSym("shr"), alSym("crc"), 8},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("tab")},
										[]any{alSym("shl"), []any{alSym("and"), alSym("crc"), 255}, 2},
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("crc"),
							[]any{
								alSym("xor"),
								[]any{alSym("shr"), alSym("crc"), 8},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("tab")},
										[]any{alSym("shl"), []any{alSym("and"), alSym("crc"), 255}, 2},
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("crc"),
							[]any{
								alSym("xor"),
								[]any{alSym("shr"), alSym("crc"), 8},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("tab")},
										[]any{alSym("shl"), []any{alSym("and"), alSym("crc"), 255}, 2},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 4}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("p"), alSym("end")},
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
							[]any{
								alSym("set!"),
								alSym("crc"),
								[]any{
									alSym("xor"),
									[]any{alSym("shr"), alSym("crc"), 8},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("tab")},
											[]any{alSym("shl"), []any{alSym("and"), []any{alSym("xor"), alSym("crc"), alSym("b")}, 255}, 2},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("xor"), []any{alSym("and"), alSym("crc"), 4294967295}, 4294967295},
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("crc"),
							alSym("i64"),
							[]any{alSym("xor"), []any{alSym("and"), alSym("seed"), 4294967295}, 4294967295},
						},
						[]any{
							alSym("tbase"),
							alSym("i64"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1f_crc32_ieee_s8"}},
						},
						[]any{alSym("p"), alSym("i64"), alSym("base")},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("len")}},
						[]any{alSym("lim8"), alSym("i64"), []any{alSym("-"), alSym("end"), 7}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("p"), alSym("lim8")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
								},
								[]any{
									alSym("lo"),
									alSym("i64"),
									[]any{alSym("xor"), alSym("crc"), []any{alSym("and"), alSym("w"), 4294967295}},
								},
								[]any{alSym("hi"), alSym("i64"), []any{alSym("shr"), alSym("w"), 32}},
								[]any{
									alSym("c7"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), alSym("tbase"), []any{alSym("shl"), []any{alSym("and"), alSym("lo"), 255}, 2}},
											},
											7168,
										},
									},
								},
								[]any{
									alSym("c6"),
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
													alSym("tbase"),
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("lo"), 8}, 255}, 2},
												},
											},
											6144,
										},
									},
								},
								[]any{
									alSym("c5"),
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
													alSym("tbase"),
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("lo"), 16}, 255}, 2},
												},
											},
											5120,
										},
									},
								},
								[]any{
									alSym("c4"),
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
													alSym("tbase"),
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("lo"), 24}, 255}, 2},
												},
											},
											4096,
										},
									},
								},
								[]any{
									alSym("c3"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), alSym("tbase"), []any{alSym("shl"), []any{alSym("and"), alSym("hi"), 255}, 2}},
											},
											3072,
										},
									},
								},
								[]any{
									alSym("c2"),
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
													alSym("tbase"),
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("hi"), 8}, 255}, 2},
												},
											},
											2048,
										},
									},
								},
								[]any{
									alSym("c1"),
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
													alSym("tbase"),
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("hi"), 16}, 255}, 2},
												},
											},
											1024,
										},
									},
								},
								[]any{
									alSym("c0"),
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
													alSym("tbase"),
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("hi"), 24}, 255}, 2},
												},
											},
											0,
										},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("crc"),
								[]any{
									alSym("xor"),
									[]any{
										alSym("xor"),
										[]any{alSym("xor"), alSym("c7"), alSym("c6")},
										[]any{alSym("xor"), alSym("c5"), alSym("c4")},
									},
									[]any{
										alSym("xor"),
										[]any{alSym("xor"), alSym("c3"), alSym("c2")},
										[]any{alSym("xor"), alSym("c1"), alSym("c0")},
									},
								},
							},
							[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 8}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("p"), alSym("end")},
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
							[]any{
								alSym("set!"),
								alSym("crc"),
								[]any{
									alSym("xor"),
									[]any{alSym("shr"), alSym("crc"), 8},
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
													alSym("tbase"),
													[]any{alSym("shl"), []any{alSym("and"), []any{alSym("xor"), alSym("crc"), alSym("b")}, 255}, 2},
												},
											},
											0,
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("xor"), []any{alSym("and"), alSym("crc"), 4294967295}, 4294967295},
					},
				},
			},
		},
	}
}

// Cold slow-path dispatcher for IEEE CRC-32: initializes shared `rt_media_hw_flags` on first call,
// handles AArch64 PMULL / PCLMULQDQ-without-SSSE3 (`n16` + SW remainder), or falls back to SW.
func xaAirRtW1fCrc32IeeeRawSlowRoutine() any {
	return []any{
		alSym("routine"),
		"rt_crc32_ieee_raw_slow",
		[]any{
			[]any{alSym("seed"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
			[]any{alSym("f"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("f"), 0},
			[]any{alSym("set!"), alSym("f"), []any{alSym("call"), "rt_w1f_media_hw_flags"}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("and"), alSym("f"), 10}, 10},
			[]any{
				alSym("tailcall"),
				"rt_crc32_ieee_hw",
				[]any{alSym("and"), alSym("seed"), 4294967295},
				alSym("base"),
				alSym("len"),
				alSym("f"),
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), alSym("f"), 2}, 0},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("n16"), alSym("i64"), []any{alSym("and"), alSym("len"), -16}},
					[]any{
						alSym("crc"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_crc32_ieee_hw",
							[]any{alSym("and"), alSym("seed"), 4294967295},
							alSym("base"),
							alSym("n16"),
							alSym("f"),
						},
					},
					[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("len"), alSym("n16")}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("rem"), 0}, []any{alSym("ret"), alSym("crc")}},
				[]any{
					alSym("tailcall"),
					"rt_crc32_ieee_sw",
					alSym("crc"),
					[]any{alSym("+"), alSym("base"), alSym("n16")},
					alSym("rem"),
				},
			},
		},
		[]any{alSym("tailcall"), "rt_crc32_ieee_sw", alSym("seed"), alSym("base"), alSym("len")},
	}
}

// IEEE CRC-32 dispatcher over raw bytes: hardware PCLMULQDQ/VPCLMULQDQ or PMULL leaf for >= 16 B spans.
// Pure tailcall-only hot path reads shared `rt_media_hw_flags` directly with zero frame or spills when
// PCLMULQDQ+SSSE3 are cached; cold init, AArch64 PMULL, and SW fallback tailcall `rt_crc32_ieee_raw_slow`.
func xaAirRtW1fCrc32IeeeRawRoutine() any {
	return []any{
		alSym("routine"),
		"rt_crc32_ieee_raw",
		[]any{
			[]any{alSym("seed"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("impl"),
			[]any{
				alSym("wasm32"),
				[]any{alSym("tailcall"), "rt_crc32_ieee_sw", alSym("seed"), alSym("base"), alSym("len")},
			},
			[]any{
				alSym("windows"),
				[]any{alSym("tailcall"), "rt_crc32_ieee_sw", alSym("seed"), alSym("base"), alSym("len")},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("len"), 16},
					[]any{alSym("tailcall"), "rt_crc32_ieee_sw", alSym("seed"), alSym("base"), alSym("len")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_media_hw_flags"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("f"), 10}, 10},
						[]any{
							alSym("tailcall"),
							"rt_crc32_ieee_hw",
							[]any{alSym("and"), alSym("seed"), 4294967295},
							alSym("base"),
							alSym("len"),
							alSym("f"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_crc32_ieee_raw_slow",
						alSym("seed"),
						alSym("base"),
						alSym("len"),
						alSym("f"),
					},
				},
			},
		},
	}
}

// Cold sandbox-budget helper for IEEE CRC-32 builtins (keeps the normal hot path frameless / zero-spill).
func xaAirRtW1fCrc32IeeeSbRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_crc32_ieee_sb",
		[]any{
			[]any{alSym("seed"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("blen"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{
			alSym("call-void"),
			"rt_w1d_sb_charge",
			[]any{alSym("+"), 1, []any{alSym("shr"), alSym("blen"), 6}},
		},
		[]any{
			alSym("ret"),
			[]any{
				alSym("fix-word"),
				[]any{
					alSym("shl"),
					[]any{alSym("call"), "rt_crc32_ieee_raw", alSym("seed"), alSym("base"), alSym("blen")},
					3,
				},
			},
		},
	}
}

// Pure IEEE 802.3 CRC-32 builtin for u8-vec: (crc32-ieee-u8-vec seed buf off len) -> i64.
func xaAirRtW1fCrc32IeeeU8VecRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_crc32_ieee_u8_vec",
		[]any{
			[]any{alSym("seed_v"), alSym("val")},
			[]any{alSym("buf_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("buf_v")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("bw"), 7}, 5},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_u8v"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("bw"), 5}}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
						248,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_u8v"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("seed_v")},
									[]any{alSym("val->i64"), alSym("off_v")},
								},
								[]any{alSym("val->i64"), alSym("len_v")},
							},
							7,
						},
						0,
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
						[]any{alSym("vlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}},
						[]any{
							alSym("seed"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("seed_v")}, 3},
						},
						[]any{
							alSym("off"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
						},
						[]any{
							alSym("blen"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), []any{alSym("or"), alSym("off"), alSym("blen")}, 0},
							[]any{alSym("u>"), []any{alSym("+"), alSym("off"), alSym("blen")}, alSym("vlen")},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("blen"), 0},
						[]any{
							alSym("ret"),
							[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("and"), alSym("seed"), 4294967295}, 3}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("base"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), alSym("bw"), 5}, 16, alSym("off")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("tailcall"), "rt_w1f_crc32_ieee_sb", alSym("seed"), alSym("base"), alSym("blen")},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{alSym("call"), "rt_crc32_ieee_raw", alSym("seed"), alSym("base"), alSym("blen")},
									3,
								},
							},
						},
					},
				},
			},
		},
	}
}

// Pure IEEE 802.3 CRC-32 builtin for str: (crc32-ieee-str seed s off len) -> i64.
func xaAirRtW1fCrc32IeeeStrRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_crc32_ieee_str",
		[]any{
			[]any{alSym("seed_v"), alSym("val")},
			[]any{alSym("s_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s_v")}}},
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
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("seed_v")},
								[]any{alSym("val->i64"), alSym("off_v")},
							},
							[]any{alSym("val->i64"), alSym("len_v")},
						},
						7,
					},
					0,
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
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 2}}},
					[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
					[]any{
						alSym("seed"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("seed_v")}, 3},
					},
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
					},
					[]any{
						alSym("blen"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), []any{alSym("or"), alSym("off"), alSym("blen")}, 0},
						[]any{alSym("u>"), []any{alSym("+"), alSym("off"), alSym("blen")}, alSym("slen")},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("blen"), 0},
					[]any{
						alSym("ret"),
						[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("and"), alSym("seed"), 4294967295}, 3}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), alSym("sw"), 2}, 16, alSym("off")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1f_crc32_ieee_sb", alSym("seed"), alSym("base"), alSym("blen")},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{
								alSym("shl"),
								[]any{alSym("call"), "rt_crc32_ieee_raw", alSym("seed"), alSym("base"), alSym("blen")},
								3,
							},
						},
					},
				},
			},
		},
	}
}

// Portable RFC 1950 Adler-32 over raw bytes with NMAX=5552 deferred modulo and 16-byte unrolled inner loop.
func xaAirRtW1fAdler32SwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_adler32_sw",
		[]any{
			[]any{alSym("state"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("a"), alSym("i64"), []any{alSym("and"), alSym("state"), 65535}},
				[]any{alSym("b"), alSym("i64"), []any{alSym("shr"), alSym("state"), 16}},
				[]any{alSym("p"), alSym("i64"), alSym("base")},
				[]any{alSym("rem"), alSym("i64"), alSym("len")},
			},
			[]any{
				alSym("while"),
				[]any{alSym(">"), alSym("rem"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("k"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("rem"), 5552}, alSym("rem"), 5552},
						},
					},
					[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), alSym("k")}},
					[]any{
						alSym("while"),
						[]any{alSym(">="), alSym("k"), 16},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("q"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 0}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 1}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 2}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 3}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 4}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 5}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 6}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 7}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 8}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 9}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 10}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 11}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 12}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 13}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 14}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
							[]any{
								alSym("set!"),
								alSym("a"),
								[]any{
									alSym("+"),
									alSym("a"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 15}},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 16}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 16}},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("k"), 0},
						[]any{
							alSym("set!"),
							alSym("a"),
							[]any{
								alSym("+"),
								alSym("a"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), alSym("a")}},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
					},
					[]any{alSym("set!"), alSym("a"), []any{alSym("urem"), alSym("a"), 65521}},
					[]any{alSym("set!"), alSym("b"), []any{alSym("urem"), alSym("b"), 65521}},
				},
			},
			[]any{alSym("ret"), []any{alSym("or"), []any{alSym("shl"), alSym("b"), 16}, alSym("a")}},
		},
	}
}

// Adler-32 dispatcher over raw bytes: AVX2 32B/iter or SSSE3 16B/iter on x86-64 SysV, NEON 16B/iter on AArch64,
// and portable 16-unrolled NMAX=5552 loop for tails and other targets.
func xaAirRtW1fAdler32RawRoutine() any {
	return []any{
		alSym("routine"),
		"rt_adler32_raw",
		[]any{
			[]any{alSym("state"), alSym("i64")},
			[]any{alSym("base"), alSym("i64")},
			[]any{alSym("len"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("impl"),
			[]any{
				alSym("wasm32"),
				[]any{alSym("tailcall"), "rt_adler32_sw", alSym("state"), alSym("base"), alSym("len")},
			},
			[]any{
				alSym("windows"),
				[]any{alSym("tailcall"), "rt_adler32_sw", alSym("state"), alSym("base"), alSym("len")},
			},
			[]any{
				alSym("aarch64"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("len"), 16},
					[]any{alSym("tailcall"), "rt_adler32_sw", alSym("state"), alSym("base"), alSym("len")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("f"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 4}, 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("n16"), alSym("i64"), []any{alSym("and"), alSym("len"), -16}},
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{alSym("call"), "rt_adler32_hw", alSym("state"), alSym("base"), alSym("n16"), 1},
								},
								[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("len"), alSym("n16")}},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rem"), 0}, []any{alSym("ret"), alSym("st")}},
							[]any{
								alSym("tailcall"),
								"rt_adler32_sw",
								alSym("st"),
								[]any{alSym("+"), alSym("base"), alSym("n16")},
								alSym("rem"),
							},
						},
					},
					[]any{alSym("tailcall"), "rt_adler32_sw", alSym("state"), alSym("base"), alSym("len")},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("len"), 16},
					[]any{alSym("tailcall"), "rt_adler32_sw", alSym("state"), alSym("base"), alSym("len")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("f"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("and"), alSym("f"), 4}, 0},
							[]any{alSym(">="), alSym("len"), 32},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("n32"), alSym("i64"), []any{alSym("and"), alSym("len"), -32}},
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{alSym("call"), "rt_adler32_hw", alSym("state"), alSym("base"), alSym("n32"), 2},
								},
								[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("len"), alSym("n32")}},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rem"), 0}, []any{alSym("ret"), alSym("st")}},
							[]any{
								alSym("tailcall"),
								"rt_adler32_sw",
								alSym("st"),
								[]any{alSym("+"), alSym("base"), alSym("n32")},
								alSym("rem"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 8}, 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("n16"), alSym("i64"), []any{alSym("and"), alSym("len"), -16}},
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{alSym("call"), "rt_adler32_hw", alSym("state"), alSym("base"), alSym("n16"), 1},
								},
								[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("len"), alSym("n16")}},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rem"), 0}, []any{alSym("ret"), alSym("st")}},
							[]any{
								alSym("tailcall"),
								"rt_adler32_sw",
								alSym("st"),
								[]any{alSym("+"), alSym("base"), alSym("n16")},
								alSym("rem"),
							},
						},
					},
					[]any{alSym("tailcall"), "rt_adler32_sw", alSym("state"), alSym("base"), alSym("len")},
				},
			},
		},
	}
}

// Pure RFC 1950 Adler-32 update builtin for str and u8-vec slices: (adler32-update adler s off len) -> i64.
// Validates canonical state (a, b in 0..65520, no stray high bits) and bounds even when len == 0.
func xaAirRtW1fAdler32UpdateRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_adler32_update",
		[]any{
			[]any{alSym("adler_v"), alSym("val")},
			[]any{alSym("s_v"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("len_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s_v")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("sw"), 7}},
				[]any{alSym("slen"), alSym("i64"), 0},
				[]any{alSym("poff"), alSym("i64"), 14},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 2},
				[]any{
					alSym("set!"),
					alSym("slen"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 2}},
						8,
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("tg"), 5},
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 5}},
									0,
								},
								248,
							},
							248,
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("slen"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 5}},
								8,
							},
						},
						[]any{alSym("set!"), alSym("poff"), 11},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("adler_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("off_v")}, 7}, 0},
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("len_v")}, 7}, 0},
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
						alSym("state"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("adler_v")}, 3},
					},
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
					},
					[]any{
						alSym("blen"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len_v")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("state"), 4294967295},
						[]any{alSym(">="), []any{alSym("and"), alSym("state"), 65535}, 65521},
						[]any{alSym(">="), []any{alSym("shr"), alSym("state"), 16}, 65521},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_adler_state"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("off"), 0},
						[]any{alSym("<"), alSym("blen"), 0},
						[]any{alSym("u>"), []any{alSym("+"), alSym("off"), alSym("blen")}, alSym("slen")},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("blen"), 0}, []any{alSym("ret"), alSym("adler_v")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("blen"), 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("s_v")}, alSym("poff")},
								alSym("off"),
							},
						},
						[]any{
							alSym("res"),
							alSym("i64"),
							[]any{alSym("call"), "rt_adler32_raw", alSym("state"), alSym("base"), alSym("blen")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("res"), 3}}},
				},
			},
		},
	}
}

// Pure RFC 1950 Adler-32 combine builtin: (adler32-combine adler1 adler2 len2) -> i64.
// Requires canonical adler1/adler2 (a, b in 0..65520) and non-negative fixnum len2 (no 0xffffffff sentinel).
func xaAirRtW1fAdler32CombineRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_adler32_combine",
		[]any{
			[]any{alSym("a1_v"), alSym("val")},
			[]any{alSym("a2_v"), alSym("val")},
			[]any{alSym("len2_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("a1_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("a2_v")}, 7}, 0},
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("len2_v")}, 7}, 0},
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
					alSym("s1"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("a1_v")}, 3},
				},
				[]any{
					alSym("s2"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("a2_v")}, 3},
				},
				[]any{
					alSym("len2"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("len2_v")}, 3},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u>"), alSym("s1"), 4294967295},
					[]any{alSym(">="), []any{alSym("and"), alSym("s1"), 65535}, 65521},
					[]any{alSym(">="), []any{alSym("shr"), alSym("s1"), 16}, 65521},
					[]any{alSym("u>"), alSym("s2"), 4294967295},
					[]any{alSym(">="), []any{alSym("and"), alSym("s2"), 65535}, 65521},
					[]any{alSym(">="), []any{alSym("shr"), alSym("s2"), 16}, 65521},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_adler_state"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("len2"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1f_bad_adler_len"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rem"), alSym("i64"), []any{alSym("urem"), alSym("len2"), 65521}},
					[]any{alSym("a1"), alSym("i64"), []any{alSym("and"), alSym("s1"), 65535}},
					[]any{
						alSym("sum2"),
						alSym("i64"),
						[]any{alSym("urem"), []any{alSym("*"), alSym("rem"), alSym("a1")}, 65521},
					},
					[]any{
						alSym("sum1"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), alSym("a1"), []any{alSym("and"), alSym("s2"), 65535}},
							65520,
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("sum2"),
					[]any{
						alSym("-"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("sum2"), []any{alSym("shr"), alSym("s1"), 16}},
								[]any{alSym("shr"), alSym("s2"), 16},
							},
							65521,
						},
						alSym("rem"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("sum1"), 131042},
					[]any{alSym("set!"), alSym("sum1"), []any{alSym("-"), alSym("sum1"), 131042}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("sum1"), 65521},
					[]any{alSym("set!"), alSym("sum1"), []any{alSym("-"), alSym("sum1"), 65521}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("sum2"), 131042},
					[]any{alSym("set!"), alSym("sum2"), []any{alSym("-"), alSym("sum2"), 131042}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("sum2"), 65521},
					[]any{alSym("set!"), alSym("sum2"), []any{alSym("-"), alSym("sum2"), 65521}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("fix-word"),
						[]any{
							alSym("shl"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("sum2"), 16}, alSym("sum1")},
							3,
						},
					},
				},
			},
		},
	}
}

// Pure little-endian unsigned 16-bit load from a u8-vec: (u8-vec-u16-at v off) -> i64.
func xaAirRtW1fU8VecU16AtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_u16_at",
		[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("o"), alSym("n")},
							[]any{alSym("u>"), 2, []any{alSym("-"), alSym("n"), alSym("o")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("o")}},
										11,
									},
								},
								3,
							},
						},
					},
				},
			},
		},
	}
}

// Pure little-endian unsigned 32-bit load from a u8-vec: (u8-vec-u32-at v off) -> i64.
func xaAirRtW1fU8VecU32AtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_u32_at",
		[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("o"), alSym("n")},
							[]any{alSym("u>"), 4, []any{alSym("-"), alSym("n"), alSym("o")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("o")}},
										11,
									},
								},
								3,
							},
						},
					},
				},
			},
		},
	}
}

// Pure little-endian unsigned 56-bit load from a u8-vec: exact 4+2+1 composition so byte off+7 is never read.
func xaAirRtW1fU8VecU56AtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_u56_at",
		[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("off"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("o"), alSym("n")},
							[]any{alSym("u>"), 7, []any{alSym("-"), alSym("n"), alSym("o")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("o")}},
							},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 11}},
							},
							[]any{
								alSym("mid"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("p"), 15}},
							},
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 17}},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("or"),
										[]any{alSym("or"), alSym("lo"), []any{alSym("shl"), alSym("mid"), 32}},
										[]any{alSym("shl"), alSym("hi"), 48},
									},
									3,
								},
							},
						},
					},
				},
			},
		},
	}
}

// Checked little-endian word store (width 2, 4, or 7) into a u8-vec; validates receiver, bounds, and fixnum val
// before any copy or write. Width 7 uses exact 4+2+1 stores so byte off+7 is never touched.
func xaAirRtW1fU8SetWordRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_set_word",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("val_v"), alSym("val")},
			[]any{alSym("width"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("o"), alSym("n")},
							[]any{alSym("u>"), alSym("width"), []any{alSym("-"), alSym("n"), alSym("o")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 0},
							[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("raw"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}},
								[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
								[]any{alSym("obj"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_w1d_vec_writable",
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5},
										},
										1,
									},
								},
								[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("total"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 23}, -8}}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sb"), 2},
										[]any{
											alSym("call-void"),
											"rt_w1d_sb_charge",
											[]any{alSym("+"), 1, []any{alSym("shr"), alSym("total"), 6}},
										},
									},
									[]any{alSym("set!"), alSym("obj"), []any{alSym("call"), "rt_alloc", alSym("total")}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}}},
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), 8}},
											[]any{alSym("-"), alSym("total"), 8},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("obj")},
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("total"), 8}, 248},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("obj"), 16}, alSym("o")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("width"), 2},
									[]any{
										alSym("store"),
										alSym("i16"),
										alSym("dp"),
										0,
										[]any{alSym("trunc"), alSym("i16"), alSym("raw")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("width"), 4},
										[]any{
											alSym("store"),
											alSym("i32"),
											alSym("dp"),
											0,
											[]any{alSym("trunc"), alSym("i32"), alSym("raw")},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dp"),
												0,
												[]any{alSym("trunc"), alSym("i32"), alSym("raw")},
											},
											[]any{
												alSym("store"),
												alSym("i16"),
												alSym("dp"),
												4,
												[]any{alSym("trunc"), alSym("i16"), []any{alSym("shr"), alSym("raw"), 32}},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dp"),
												6,
												[]any{alSym("trunc"), alSym("i8"), []any{alSym("shr"), alSym("raw"), 48}},
											},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
						},
					},
				},
			},
		},
	}
}

// Shared copy-first entry for (u8-vec-set-u16 v off val).
func xaAirRtW1fU8VecSetU16Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_set_u16",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("x"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_w1f_u8_set_word", alSym("v"), alSym("off"), alSym("x"), 2, 0},
	}
}

// Affine in-place FBIP entry for (u8-vec-set-u16 v off val).
func xaAirRtW1fFbipU8VecSetU16Routine() any {
	return []any{
		alSym("routine"),
		"rt_fbip_u8_vec_set_u16",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("x"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_w1f_u8_set_word", alSym("v"), alSym("off"), alSym("x"), 2, 1},
	}
}

// Shared copy-first entry for (u8-vec-set-u32 v off val).
func xaAirRtW1fU8VecSetU32Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_set_u32",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("x"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_w1f_u8_set_word", alSym("v"), alSym("off"), alSym("x"), 4, 0},
	}
}

// Affine in-place FBIP entry for (u8-vec-set-u32 v off val).
func xaAirRtW1fFbipU8VecSetU32Routine() any {
	return []any{
		alSym("routine"),
		"rt_fbip_u8_vec_set_u32",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("x"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_w1f_u8_set_word", alSym("v"), alSym("off"), alSym("x"), 4, 1},
	}
}

// Shared copy-first entry for (u8-vec-set-u56 v off val).
func xaAirRtW1fU8VecSetU56Routine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_set_u56",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("x"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_w1f_u8_set_word", alSym("v"), alSym("off"), alSym("x"), 7, 0},
	}
}

// Affine in-place FBIP entry for (u8-vec-set-u56 v off val).
func xaAirRtW1fFbipU8VecSetU56Routine() any {
	return []any{
		alSym("routine"),
		"rt_fbip_u8_vec_set_u56",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("x"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_w1f_u8_set_word", alSym("v"), alSym("off"), alSym("x"), 7, 1},
	}
}

// SIMD non-overlapping byte copy for `u8-vec-copy` (`n >= 32`): AVX2 256B/iter on x86-64 (fallback memcpy if no AVX2)
// and 64B-unrolled NEON `(vec i32 4)` on AArch64 (`Apple Silicon`, Linux/Android ARM64).
func xaAirRtW1fU8CopyAvxRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_copy_avx",
		[]any{
			[]any{alSym("d"), alSym("i64")},
			[]any{alSym("s"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{
			alSym("impl"),
			[]any{
				alSym("x86-64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
						0,
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("d")},
						[]any{alSym("i64->ptr"), alSym("s")},
						alSym("n"),
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("dp_end"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), []any{alSym("-"), alSym("n"), 32}}},
								},
								[]any{
									alSym("sp_end"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), []any{alSym("-"), alSym("n"), 32}}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("n"), 128},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
										[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
										[]any{alSym("rem"), alSym("i64"), alSym("n")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("rem"), 64},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("v0"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 0},
												},
												[]any{
													alSym("v1"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 32},
												},
											},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 0, alSym("v0")},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 32, alSym("v1")},
											[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
											[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 64}},
											[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 64}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("rem"), 32},
										[]any{
											alSym("progn"),
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i32"), 8},
												alSym("dp"),
												0,
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 0},
											},
											[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("rem"), 0},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i32"), 8},
											alSym("dp_end"),
											0,
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp_end"), 0},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("adv"), alSym("i64"), []any{alSym("-"), 32, []any{alSym("and"), alSym("d"), 31}}},
										[]any{
											alSym("dp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("adv")}},
										},
										[]any{
											alSym("sp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("adv")}},
										},
										[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("adv")}},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i32"), 8},
										[]any{alSym("i64->ptr"), alSym("d")},
										0,
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i32"), 8},
											[]any{alSym("i64->ptr"), alSym("s")},
											0,
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("u>="), alSym("rem"), 256},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("v0"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 0},
												},
												[]any{
													alSym("v1"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 32},
												},
												[]any{
													alSym("v2"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 64},
												},
												[]any{
													alSym("v3"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 96},
												},
											},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 0, alSym("v0")},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 32, alSym("v1")},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 64, alSym("v2")},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 96, alSym("v3")},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("v4"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 128},
												},
												[]any{
													alSym("v5"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 160},
												},
												[]any{
													alSym("v6"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 192},
												},
												[]any{
													alSym("v7"),
													[]any{alSym("vec"), alSym("i32"), 8},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 224},
												},
											},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 128, alSym("v4")},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 160, alSym("v5")},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 192, alSym("v6")},
											[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp"), 224, alSym("v7")},
										},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 256}},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 256}},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 256}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("u>="), alSym("rem"), 32},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i32"), 8},
											alSym("dp"),
											0,
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp"), 0},
										},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 32}},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i32"), 8},
										alSym("dp_end"),
										0,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp_end"), 0},
									},
								},
							},
							[]any{alSym("vzeroupper")},
						},
					},
				},
			},
			[]any{
				alSym("aarch64"),
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
						[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
						[]any{alSym("rem"), alSym("i64"), alSym("n")},
						[]any{
							alSym("dp_end"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), []any{alSym("-"), alSym("n"), 16}}},
						},
						[]any{
							alSym("sp_end"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), []any{alSym("-"), alSym("n"), 16}}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u>="), alSym("rem"), 64},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("v0"),
									[]any{alSym("vec"), alSym("i32"), 4},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sp"), 0},
								},
								[]any{
									alSym("v1"),
									[]any{alSym("vec"), alSym("i32"), 4},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sp"), 16},
								},
								[]any{
									alSym("v2"),
									[]any{alSym("vec"), alSym("i32"), 4},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sp"), 32},
								},
								[]any{
									alSym("v3"),
									[]any{alSym("vec"), alSym("i32"), 4},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sp"), 48},
								},
							},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dp"), 0, alSym("v0")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dp"), 16, alSym("v1")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dp"), 32, alSym("v2")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dp"), 48, alSym("v3")},
						},
						[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
						[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 64}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 64}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u>="), alSym("rem"), 16},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i32"), 4},
							alSym("dp"),
							0,
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sp"), 0},
						},
						[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 16}},
						[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 16}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("rem"), 0},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i32"), 4},
							alSym("dp_end"),
							0,
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sp_end"), 0},
						},
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("d")},
					[]any{alSym("i64->ptr"), alSym("s")},
					alSym("n"),
				},
			},
		},
	}
}

// Tail-call wrapper around `rt_w1f_u8_copy_avx` returning `dst` so `rt_fbip_u8_vec_copy` stays a frameless leaf.
// local
func xaAirRtW1fU8CopyAvxRetRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_copy_avx_ret",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("d"), alSym("i64")},
			[]any{alSym("s"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{alSym("call-void"), "rt_w1f_u8_copy_avx", alSym("d"), alSym("s"), alSym("n")},
		[]any{alSym("ret"), alSym("dst")},
	}
}

// Frameless x86-64 1..64-byte copy returning `dst` (the x86-64 in-place `u8-vec-copy-str` tail): overlapping 16, 8,
// 4, 2 and 1-byte copies, so every load stays in [s, s + n) and every store in [d, d + n); each size class loads all
// its words before its first store, and the ranges must not overlap.
// local
func xaAirRtW1fU8CopyShortRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_copy_short",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("d"), alSym("i64")},
			[]any{alSym("s"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
				[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("n"), 16},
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
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 32},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("v2"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
								},
								[]any{
									alSym("v3"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("sp"),
										[]any{alSym("-"), alSym("n"), 32},
									},
								},
							},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i8"), 16}, alSym("dp"), 16, alSym("v2")},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("dp"),
								[]any{alSym("-"), alSym("n"), 32},
								alSym("v3"),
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
					[]any{alSym("ret"), alSym("dst")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("n"), 8},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("w0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}},
						[]any{
							alSym("w1"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("n"), 8}},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w0")},
					[]any{alSym("store"), alSym("i64"), alSym("dp"), []any{alSym("-"), alSym("n"), 8}, alSym("w1")},
					[]any{alSym("ret"), alSym("dst")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("n"), 4},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("w0"), alSym("i32"), []any{alSym("load"), alSym("i32"), alSym("sp"), 0}},
						[]any{
							alSym("w1"),
							alSym("i32"),
							[]any{alSym("load"), alSym("i32"), alSym("sp"), []any{alSym("-"), alSym("n"), 4}},
						},
					},
					[]any{alSym("store"), alSym("i32"), alSym("dp"), 0, alSym("w0")},
					[]any{alSym("store"), alSym("i32"), alSym("dp"), []any{alSym("-"), alSym("n"), 4}, alSym("w1")},
					[]any{alSym("ret"), alSym("dst")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("n"), 2},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("w0"), alSym("i16"), []any{alSym("load"), alSym("i16"), alSym("sp"), 0}},
						[]any{
							alSym("w1"),
							alSym("i16"),
							[]any{alSym("load"), alSym("i16"), alSym("sp"), []any{alSym("-"), alSym("n"), 2}},
						},
					},
					[]any{alSym("store"), alSym("i16"), alSym("dp"), 0, alSym("w0")},
					[]any{alSym("store"), alSym("i16"), alSym("dp"), []any{alSym("-"), alSym("n"), 2}, alSym("w1")},
					[]any{alSym("ret"), alSym("dst")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i8"),
				alSym("dp"),
				0,
				[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
			},
			[]any{alSym("ret"), alSym("dst")},
		},
	}
}

// AVX2 32B-destination-aligned 256B/iter 2D row blit for `rt_w1d_blit2d_rows` (`dst != 0`, `min(dst, w) >= 32`,
// `rows >= 1`): amortizes `vzeroupper` and call overhead across all rows; portable arm uses rowwise `memcpy`.
// local
func xaAirRtW1fBlit2dRowsAvxRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_blit2d_rows_avx",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("dst"), alSym("i64")},
			[]any{alSym("sp"), alSym("i64")},
			[]any{alSym("sst"), alSym("i64")},
			[]any{alSym("w"), alSym("i64")},
			[]any{alSym("rows"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{
			alSym("impl"),
			[]any{
				alSym("x86-64"),
				[]any{alSym("if"), []any{alSym("<="), alSym("rows"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("k"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("dst"), alSym("w")}, alSym("dst"), alSym("w")},
						},
						[]any{
							alSym("nmain"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("k"), alSym("w")},
								alSym("rows"),
								[]any{alSym("-"), alSym("rows"), 1},
							},
						},
						[]any{alSym("r"), alSym("i64"), alSym("nmain")},
						[]any{alSym("d"), alSym("i64"), alSym("dp")},
						[]any{alSym("s"), alSym("i64"), alSym("sp")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("k"), 128},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("r"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dp0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
									[]any{alSym("sp0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("s")}},
									[]any{alSym("rem"), alSym("i64"), alSym("k")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("rem"), 64},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v0"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 0},
											},
											[]any{
												alSym("v1"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 32},
											},
										},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 0, alSym("v0")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 32, alSym("v1")},
										[]any{alSym("set!"), alSym("dp0"), []any{alSym("ptr+"), alSym("dp0"), 64}},
										[]any{alSym("set!"), alSym("sp0"), []any{alSym("ptr+"), alSym("sp0"), 64}},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 64}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("rem"), 32},
									[]any{
										alSym("progn"),
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i32"), 8},
											alSym("dp0"),
											0,
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 0},
										},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("rem"), 0},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i32"), 8},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), []any{alSym("-"), alSym("k"), 32}}},
										0,
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i32"), 8},
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), []any{alSym("-"), alSym("k"), 32}}},
											0,
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), alSym("dst")}},
							[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), alSym("sst")}},
							[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("r"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("r"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("adv"), alSym("i64"), []any{alSym("-"), 32, []any{alSym("and"), alSym("d"), 31}}},
									[]any{
										alSym("dp0"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("adv")}},
									},
									[]any{
										alSym("sp0"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("adv")}},
									},
									[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("k"), alSym("adv")}},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i32"), 8},
									[]any{alSym("i64->ptr"), alSym("d")},
									0,
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i32"), 8},
										[]any{alSym("i64->ptr"), alSym("s")},
										0,
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u>="), alSym("rem"), 256},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v0"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 0},
											},
											[]any{
												alSym("v1"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 32},
											},
											[]any{
												alSym("v2"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 64},
											},
											[]any{
												alSym("v3"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 96},
											},
										},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 0, alSym("v0")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 32, alSym("v1")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 64, alSym("v2")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 96, alSym("v3")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v4"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 128},
											},
											[]any{
												alSym("v5"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 160},
											},
											[]any{
												alSym("v6"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 192},
											},
											[]any{
												alSym("v7"),
												[]any{alSym("vec"), alSym("i32"), 8},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 224},
											},
										},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 128, alSym("v4")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 160, alSym("v5")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 192, alSym("v6")},
										[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 8}, alSym("dp0"), 224, alSym("v7")},
									},
									[]any{alSym("set!"), alSym("dp0"), []any{alSym("ptr+"), alSym("dp0"), 256}},
									[]any{alSym("set!"), alSym("sp0"), []any{alSym("ptr+"), alSym("sp0"), 256}},
									[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 256}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u>="), alSym("rem"), 32},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i32"), 8},
										alSym("dp0"),
										0,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 8}, alSym("sp0"), 0},
									},
									[]any{alSym("set!"), alSym("dp0"), []any{alSym("ptr+"), alSym("dp0"), 32}},
									[]any{alSym("set!"), alSym("sp0"), []any{alSym("ptr+"), alSym("sp0"), 32}},
									[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i32"), 8},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), []any{alSym("-"), alSym("k"), 32}}},
									0,
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i32"), 8},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), []any{alSym("-"), alSym("k"), 32}}},
										0,
									},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), alSym("dst")}},
							[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), alSym("sst")}},
							[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("r"), 1}},
						},
					},
					[]any{alSym("vzeroupper")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("k"), alSym("w")},
						[]any{alSym("tailcall"), "rt_w1f_u8_copy_avx", alSym("d"), alSym("s"), alSym("w")},
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("k"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("dst"), alSym("w")}, alSym("dst"), alSym("w")},
						},
						[]any{alSym("r"), alSym("i64"), alSym("rows")},
						[]any{alSym("d"), alSym("i64"), alSym("dp")},
						[]any{alSym("s"), alSym("i64"), alSym("sp")},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("r"), 1},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("d")},
							[]any{alSym("i64->ptr"), alSym("s")},
							alSym("k"),
						},
						[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), alSym("dst")}},
						[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), alSym("sst")}},
						[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("r"), 1}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("d")},
						[]any{alSym("i64->ptr"), alSym("s")},
						alSym("w"),
					},
				},
			},
		},
	}
}

// SIMD byte fill for `u8-vec-fill` (`n >= 128`): AVX2 256B/iter on x86-64 (fallback memset if no AVX2)
// and 64B-unrolled NEON `(vec i64 2)` on AArch64.
// local
func xaAirRtW1fU8FillAvxRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_fill_avx",
		[]any{
			[]any{alSym("d"), alSym("i64")},
			[]any{alSym("bv"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{
			alSym("impl"),
			[]any{
				alSym("x86-64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
						0,
					},
					[]any{
						alSym("memset"),
						[]any{alSym("i64->ptr"), alSym("d")},
						[]any{alSym("trunc"), alSym("i8"), alSym("bv")},
						alSym("n"),
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("w64"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("and"), alSym("bv"), 255}, 72340172838076673},
							},
							[]any{
								alSym("v"),
								[]any{alSym("vec"), alSym("i64"), 4},
								[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i64"), 4}, alSym("w64")},
							},
							[]any{
								alSym("dp_end"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), []any{alSym("-"), alSym("n"), 32}}},
							},
							[]any{alSym("adv"), alSym("i64"), []any{alSym("-"), 32, []any{alSym("and"), alSym("d"), 31}}},
							[]any{
								alSym("dp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("adv")}},
							},
							[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("adv")}},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i64"), 4},
							[]any{alSym("i64->ptr"), alSym("d")},
							0,
							alSym("v"),
						},
						[]any{
							alSym("while"),
							[]any{alSym("u>="), alSym("rem"), 256},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 0, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 32, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 64, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 96, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 128, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 160, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 192, alSym("v")},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 224, alSym("v")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 256}},
							[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 256}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u>="), alSym("rem"), 32},
							[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp"), 0, alSym("v")},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
							[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
						},
						[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 4}, alSym("dp_end"), 0, alSym("v")},
						[]any{alSym("vzeroupper")},
					},
				},
			},
			[]any{
				alSym("aarch64"),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("w64"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("and"), alSym("bv"), 255}, 72340172838076673},
						},
						[]any{
							alSym("v"),
							[]any{alSym("vec"), alSym("i64"), 2},
							[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i64"), 2}, alSym("w64")},
						},
						[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("d")}},
						[]any{alSym("rem"), alSym("i64"), alSym("n")},
						[]any{
							alSym("dp_end"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), []any{alSym("-"), alSym("n"), 16}}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u>="), alSym("rem"), 64},
						[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 0, alSym("v")},
						[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 16, alSym("v")},
						[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 32, alSym("v")},
						[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 48, alSym("v")},
						[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 64}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u>="), alSym("rem"), 16},
						[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp"), 0, alSym("v")},
						[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 16}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("rem"), 0},
						[]any{alSym("vstore"), []any{alSym("vec"), alSym("i64"), 2}, alSym("dp_end"), 0, alSym("v")},
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("memset"),
					[]any{alSym("i64->ptr"), alSym("d")},
					[]any{alSym("trunc"), alSym("i8"), alSym("bv")},
					alSym("n"),
				},
			},
		},
	}
}

// Cold overlap helper for `rt_w1f_u8_copy`: dispatches forward-safe gaps (`dp < sp && sp - dp >= 128 && cnt >= 32`)
// to 256B/iter AVX2 / 64B/iter NEON copy, falling back to `rt_w1d_u8_move` for tight or backward overlaps.
// local
func xaAirRtW1fU8CopyOverlapRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_copy_overlap",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("sp"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{
			alSym("impl"),
			[]any{
				alSym("x86-64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u<"), alSym("dp"), alSym("sp")},
						[]any{alSym("u>="), []any{alSym("-"), alSym("sp"), alSym("dp")}, 128},
						[]any{alSym("u>="), alSym("cnt"), 32},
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
						"rt_w1f_u8_copy_avx_ret",
						alSym("dst"),
						alSym("dp"),
						alSym("sp"),
						alSym("cnt"),
					},
				},
			},
			[]any{
				alSym("aarch64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u<"), alSym("dp"), alSym("sp")},
						[]any{alSym("u>="), []any{alSym("-"), alSym("sp"), alSym("dp")}, 128},
						[]any{alSym("u>="), alSym("cnt"), 32},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1f_u8_copy_avx_ret",
						alSym("dst"),
						alSym("dp"),
						alSym("sp"),
						alSym("cnt"),
					},
				},
			},
			[]any{alSym("portable"), []any{alSym("progn")}},
		},
		[]any{alSym("call-void"), "rt_w1d_u8_move", alSym("dp"), alSym("sp"), alSym("cnt")},
		[]any{alSym("ret"), alSym("dst")},
	}
}

// Cold non-nursery / CoW slow path for `rt_w1f_u8_copy`: checks `rt_w1d_vec_writable` for writable old-gen buffers
// before allocating a fresh copy (preserving GC rooting of `dst` and `src` across `rt_alloc`).
// local
func xaAirRtW1fU8CopySlowRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_copy",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("affine"), 0},
					[]any{alSym("!="), alSym("sb"), 2},
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_vec_writable",
							[]any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5},
						},
						1,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("dst")}, 11}, alSym("doff")},
						},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("=="),
								[]any{alSym("val->i64"), alSym("dst")},
								[]any{alSym("val->i64"), alSym("src")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("doff"), alSym("soff")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("soff"), alSym("doff")}, alSym("cnt")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("soff")}, alSym("cnt")},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1f_u8_copy_overlap",
							alSym("dst"),
							alSym("dp"),
							alSym("sp"),
							alSym("cnt"),
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("cnt"), 32},
						[]any{
							alSym("tailcall"),
							"rt_w1f_u8_copy_avx_ret",
							alSym("dst"),
							alSym("dp"),
							alSym("sp"),
							alSym("cnt"),
						},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("i64->ptr"), alSym("sp")},
						alSym("cnt"),
					},
					[]any{alSym("ret"), alSym("dst")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("dst")}},
							3,
						},
					},
					[]any{
						alSym("total"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("dlen"), 23}, -8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{
							alSym("+"),
							1,
							[]any{alSym("+"), []any{alSym("shr"), alSym("total"), 6}, []any{alSym("shr"), alSym("cnt"), 6}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("total")}},
						[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dsrc"), 8}},
						[]any{alSym("-"), alSym("total"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("obj")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("total"), 8}, 248},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("obj"), 16}, alSym("doff")}},
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
						},
						alSym("cnt"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
				},
			},
		},
	}
}

// Baseline 16-byte SIMD (SSE2 on x86-64, NEON on AArch64) inline copy for 16 <= cnt <= 192 bytes.
// Zero CPUID checks, zero vzeroupper, and zero nested call overhead.
// local
func xaAirRtW1fU8CopyV16Body() any {
	return []any{
		alSym("if"),
		[]any{alSym("u>="), alSym("cnt"), 128},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("de"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), []any{alSym("-"), alSym("cnt"), 64}}},
				},
				[]any{
					alSym("se"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), []any{alSym("-"), alSym("cnt"), 64}}},
				},
				[]any{
					alSym("v0"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 0},
				},
				[]any{
					alSym("v1"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 16},
				},
				[]any{
					alSym("v2"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 32},
				},
				[]any{
					alSym("v3"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 48},
				},
				[]any{
					alSym("v4"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 64},
				},
				[]any{
					alSym("v5"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 80},
				},
				[]any{
					alSym("v6"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 96},
				},
				[]any{
					alSym("v7"),
					[]any{alSym("vec"), alSym("i32"), 4},
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 112},
				},
			},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 0, alSym("v0")},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 16, alSym("v1")},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 32, alSym("v2")},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 48, alSym("v3")},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 64, alSym("v4")},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 80, alSym("v5")},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 96, alSym("v6")},
			[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 112, alSym("v7")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("t0"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 0},
					},
					[]any{
						alSym("t1"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 16},
					},
					[]any{
						alSym("t2"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 32},
					},
					[]any{
						alSym("t3"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 48},
					},
				},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 0, alSym("t0")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 16, alSym("t1")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 32, alSym("t2")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 48, alSym("t3")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("u>="), alSym("cnt"), 64},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("de"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), []any{alSym("-"), alSym("cnt"), 64}}},
					},
					[]any{
						alSym("se"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), []any{alSym("-"), alSym("cnt"), 64}}},
					},
					[]any{
						alSym("v0"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 0},
					},
					[]any{
						alSym("v1"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 16},
					},
					[]any{
						alSym("v2"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 32},
					},
					[]any{
						alSym("v3"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 48},
					},
					[]any{
						alSym("v4"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 0},
					},
					[]any{
						alSym("v5"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 16},
					},
					[]any{
						alSym("v6"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 32},
					},
					[]any{
						alSym("v7"),
						[]any{alSym("vec"), alSym("i32"), 4},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 48},
					},
				},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 0, alSym("v0")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 16, alSym("v1")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 32, alSym("v2")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 48, alSym("v3")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 0, alSym("v4")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 16, alSym("v5")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 32, alSym("v6")},
				[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 48, alSym("v7")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("cnt"), 32},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("de"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), []any{alSym("-"), alSym("cnt"), 32}}},
						},
						[]any{
							alSym("se"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), []any{alSym("-"), alSym("cnt"), 32}}},
						},
						[]any{
							alSym("v0"),
							[]any{alSym("vec"), alSym("i32"), 4},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 0},
						},
						[]any{
							alSym("v1"),
							[]any{alSym("vec"), alSym("i32"), 4},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 16},
						},
						[]any{
							alSym("v2"),
							[]any{alSym("vec"), alSym("i32"), 4},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 0},
						},
						[]any{
							alSym("v3"),
							[]any{alSym("vec"), alSym("i32"), 4},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 16},
						},
					},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 0, alSym("v0")},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 16, alSym("v1")},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 0, alSym("v2")},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 16, alSym("v3")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("de"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), []any{alSym("-"), alSym("cnt"), 16}}},
						},
						[]any{
							alSym("se"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), []any{alSym("-"), alSym("cnt"), 16}}},
						},
						[]any{
							alSym("v0"),
							[]any{alSym("vec"), alSym("i32"), 4},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("sptr"), 0},
						},
						[]any{
							alSym("v1"),
							[]any{alSym("vec"), alSym("i32"), 4},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i32"), 4}, alSym("se"), 0},
						},
					},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("dptr"), 0, alSym("v0")},
					[]any{alSym("vstore"), []any{alSym("vec"), alSym("i32"), 4}, alSym("de"), 0, alSym("v1")},
				},
			},
		},
	}
}

// Affine in-place FBIP entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
// True frameless zero-spill leaf on the nursery fast path (uses only dw/sw so zero callee-saved regs are needed).
func xaAirRtW1fFbipU8VecCopyRoutine() any {
	v16 := xaAirRtW1fU8CopyV16Body()
	return []any{
		alSym("routine"),
		"rt_fbip_u8_vec_copy",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("soff_v")},
								[]any{alSym("val->i64"), alSym("cnt_v")},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("soff"), alSym("slen")},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("slen"), alSym("soff")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("cnt"), 0},
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("dw"), alSym("sw")},
							[]any{alSym("=="), alSym("doff"), alSym("soff")},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), alSym("dw")}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("obj0"), alSym("i64"), []any{alSym("-"), alSym("dw"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("u<"), alSym("obj0"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("u<"), alSym("obj0"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("u>="), alSym("obj0"), []any{alSym("tc-load"), alSym("nursery-end")}},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1f_u8_copy",
							[]any{alSym("i64->val"), alSym("dw")},
							alSym("doff"),
							[]any{alSym("i64->val"), alSym("sw")},
							alSym("soff"),
							alSym("cnt"),
							1,
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("dw"), 11}, alSym("doff")},
						},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("sw"), 11}, alSym("soff")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("dw"), alSym("sw")},
						[]any{
							alSym("if"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("doff"), alSym("soff")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("soff"), alSym("doff")}, alSym("cnt")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("soff")}, alSym("cnt")},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1f_u8_copy_overlap",
								[]any{alSym("i64->val"), alSym("dw")},
								alSym("dp"),
								alSym("sp"),
								alSym("cnt"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("cnt"), 192},
						[]any{
							alSym("tailcall"),
							"rt_w1f_u8_copy_avx_ret",
							[]any{alSym("i64->val"), alSym("dw")},
							alSym("dp"),
							alSym("sp"),
							alSym("cnt"),
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("dptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("sptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("cnt"), 16},
							[]any{
								alSym("impl"),
								[]any{alSym("x86-64"), v16},
								[]any{alSym("aarch64"), v16},
								[]any{alSym("portable"), []any{alSym("memcpy"), alSym("dptr"), alSym("sptr"), alSym("cnt")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("cnt"), 8},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("t1"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 8}}},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dptr"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("sptr"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dptr"),
										alSym("t1"),
										[]any{alSym("load"), alSym("i64"), alSym("sptr"), alSym("t1")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("cnt"), 4},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("t1"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 4}}},
										[]any{
											alSym("store"),
											alSym("i32"),
											alSym("dptr"),
											0,
											[]any{alSym("load"), alSym("i32"), alSym("sptr"), 0},
										},
										[]any{
											alSym("store"),
											alSym("i32"),
											alSym("dptr"),
											alSym("t1"),
											[]any{alSym("load"), alSym("i32"), alSym("sptr"), alSym("t1")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("cnt"), 2},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("t1"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 2}}},
											[]any{
												alSym("store"),
												alSym("i16"),
												alSym("dptr"),
												0,
												[]any{alSym("load"), alSym("i16"), alSym("sptr"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i16"),
												alSym("dptr"),
												alSym("t1"),
												[]any{alSym("load"), alSym("i16"), alSym("sptr"), alSym("t1")},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("dptr"),
											0,
											[]any{alSym("load"), alSym("i8"), alSym("sptr"), 0},
										},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), alSym("dw")}},
				},
			},
		},
	}
}

// Shared copy-first entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
// Validates arguments, returns dst on empty/self-identity spans, otherwise tail-calls `rt_w1f_u8_copy`.
func xaAirRtW1fU8VecCopyRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_copy",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("soff_v")},
								[]any{alSym("val->i64"), alSym("cnt_v")},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("soff"), alSym("slen")},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("slen"), alSym("soff")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("dw"), alSym("sw")},
						[]any{alSym("=="), alSym("doff"), alSym("soff")},
					},
					[]any{alSym("ret"), alSym("dst")},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1f_u8_copy",
					alSym("dst"),
					alSym("doff"),
					alSym("src"),
					alSym("soff"),
					alSym("cnt"),
					0,
				},
			},
		},
	}
}

// Checked byte-span fill on a u8-vec: (u8-vec-fill dst off count byte) -> u8-vec.
// Validates receiver, bounds, and fixnum byte before empty-span return, copy, or memset.
func xaAirRtW1fU8FillRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_fill",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("off_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
			[]any{alSym("byte_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
						248,
					},
					248,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("off_v")},
							[]any{alSym("val->i64"), alSym("cnt_v")},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("off"), alSym("dlen")},
						[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dlen"), alSym("off")}},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("byte_v")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("bv"),
							alSym("i8"),
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("byte_v")}, 3},
							},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
						[]any{alSym("obj"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("affine"), 0},
							[]any{alSym("!="), alSym("sb"), 2},
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_w1d_vec_writable",
									[]any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5},
								},
								1,
							},
						},
						[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("total"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), alSym("dlen"), 23}, -8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{
										alSym("+"),
										1,
										[]any{alSym("+"), []any{alSym("shr"), alSym("total"), 6}, []any{alSym("shr"), alSym("cnt"), 6}},
									},
								},
							},
							[]any{alSym("set!"), alSym("obj"), []any{alSym("call"), "rt_alloc", alSym("total")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}}},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dsrc"), 8}},
									[]any{alSym("-"), alSym("total"), 8},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("obj")},
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("total"), 8}, 248},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("obj"), 16}, alSym("off")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("cnt"), 128},
							[]any{
								alSym("call-void"),
								"rt_w1f_u8_fill_avx",
								alSym("dp"),
								[]any{alSym("zext"), alSym("i64"), alSym("bv")},
								alSym("cnt"),
							},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("bv"), alSym("cnt")},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
				},
			},
		},
	}
}

// Shared copy-first entry for (u8-vec-fill dst off count byte).
func xaAirRtW1fU8VecFillRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_fill",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("cnt"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("tailcall"),
			"rt_w1f_u8_fill",
			alSym("dst"),
			alSym("off"),
			alSym("cnt"),
			alSym("b"),
			0,
		},
	}
}

// Affine in-place FBIP entry for (u8-vec-fill dst off count byte).
func xaAirRtW1fFbipU8VecFillRoutine() any {
	return []any{
		alSym("routine"),
		"rt_fbip_u8_vec_fill",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("off"), alSym("val")},
			[]any{alSym("cnt"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("tailcall"),
			"rt_w1f_u8_fill",
			alSym("dst"),
			alSym("off"),
			alSym("cnt"),
			alSym("b"),
			1,
		},
	}
}

// Cold Tier-1 sandbox fuel-charging path for `rt_b_u8_vec_eq_range` so the hot path stays a zero-spill leaf.
// local
func xaAirRtW1fU8EqRangeSbRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_eq_range_sb",
		[]any{
			[]any{alSym("a"), alSym("val")},
			[]any{alSym("aoff"), alSym("i64")},
			[]any{alSym("b"), alSym("val")},
			[]any{alSym("boff"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("call-void"),
			"rt_w1d_sb_charge",
			[]any{alSym("+"), 1, []any{alSym("shr"), alSym("cnt"), 6}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("cnt"), 0},
			[]any{alSym("ret"), []any{alSym("true")}},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("aw"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
				[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("aw"), alSym("bw")},
					[]any{alSym("=="), alSym("aoff"), alSym("boff")},
				},
				[]any{alSym("ret"), []any{alSym("true")}},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1d_eq_bytes_val",
				[]any{alSym("+"), []any{alSym("+"), alSym("aw"), 11}, alSym("aoff")},
				alSym("cnt"),
				[]any{alSym("+"), []any{alSym("+"), alSym("bw"), 11}, alSym("boff")},
				alSym("cnt"),
			},
		},
	}
}

// Checked byte-range equality between two u8-vecs: (u8-vec-eq-range a a-off b b-off count) -> bool.
// Validates both u8-vec receivers and unsigned bounds, delegates Tier-1 sandbox fuel to the cold tail helper, and
// tailcalls AVX2 (`rt_w1x_eq_bytes_avx_val`) directly for >= 64B on AVX2 x86-64 hosts with zero prologue/spills.
func xaAirRtW1fU8VecEqRangeRoutine() any {
	return []any{
		alSym("routine"),
		"rt_b_u8_vec_eq_range",
		[]any{
			[]any{alSym("a"), alSym("val")},
			[]any{alSym("aoff_v"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("aw"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
				[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("or"),
						[]any{alSym("and"), alSym("aw"), 7},
						[]any{alSym("shl"), []any{alSym("and"), alSym("bw"), 7}, 3},
					},
					45,
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("aw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("aw")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("aw")},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("bw")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("or"),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("aw")}, -5},
							248,
						},
						[]any{
							alSym("shl"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bw")}, -5},
								248,
							},
							8,
						},
					},
					63736,
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_err_not_u8v_val",
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("aw")}, -5},
								248,
							},
							248,
						},
						alSym("aw"),
						alSym("bw"),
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
							alSym("or"),
							[]any{alSym("val->i64"), alSym("aoff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("boff_v")},
								[]any{alSym("val->i64"), alSym("cnt_v")},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("aoff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("aoff_v")}, 3},
					},
					[]any{
						alSym("boff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("boff_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
					[]any{
						alSym("alen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("aw")}, 3},
					},
					[]any{
						alSym("blen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bw")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("aoff"), alSym("alen")},
						[]any{alSym("u>"), alSym("boff"), alSym("blen")},
						[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("alen"), alSym("aoff")}},
						[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("blen"), alSym("boff")}},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("tailcall"),
						"rt_w1f_u8_eq_range_sb",
						alSym("a"),
						alSym("aoff"),
						alSym("b"),
						alSym("boff"),
						alSym("cnt"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cnt"), 0},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("aw"), alSym("bw")},
						[]any{alSym("=="), alSym("aoff"), alSym("boff")},
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pa"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("aw"), 11}, alSym("aoff")},
						},
						[]any{
							alSym("pb"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("bw"), 11}, alSym("boff")},
						},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("x86-64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 64},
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
									"rt_w1x_eq_bytes_avx_val",
									[]any{alSym("i64->ptr"), alSym("pa")},
									[]any{alSym("i64->ptr"), alSym("pb")},
									alSym("cnt"),
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_val",
								alSym("pa"),
								alSym("cnt"),
								alSym("pb"),
								alSym("cnt"),
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_val",
								alSym("pa"),
								alSym("cnt"),
								alSym("pb"),
								alSym("cnt"),
							},
						},
					},
				},
			},
		},
	}
}

// Clone a u8-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
// local
func xaAirRtW1fCloneU8vRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_clone_u8v",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("dlen"), alSym("i64")},
			[]any{alSym("sb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("total"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("+"), alSym("dlen"), 23}, -8},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("total"), 6}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("total")}},
					[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dsrc"), 8}},
					[]any{alSym("-"), alSym("total"), 8},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("obj")},
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("total"), 8}, 248},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
			},
		},
	}
}

// Clone an i32-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
// local
func xaAirRtW1fCloneI32vRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_clone_i32v",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("dlen"), alSym("i64")},
			[]any{alSym("sb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("total"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("dlen"), 2}, 23}, -8},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("total"), 6}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("total")}},
					[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dsrc"), 8}},
					[]any{alSym("-"), alSym("total"), 8},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("obj")},
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("total"), 8}, 184},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
			},
		},
	}
}

// Hardware leaf stubs for R4 byte-lane builtins (replaced by hand-assembled AVX2/SSSE3 or NEON leaves).
// local
func xaAirRtW1fR4HwStubs() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_r4_byte_op_hw",
			[]any{
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r4_swizzle4_hw",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("perm"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r4_deinterleave_hw",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("dstr"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("ch"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r4_interleave_hw",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("sstr"), alSym("i64")},
				[]any{alSym("ch"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r4_macc_u8_hw",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("ptrs"), alSym("i64")},
				[]any{alSym("spec"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r4_resample_h_hw",
			[]any{
				[]any{alSym("dst16"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("tidx"), alSym("i64")},
				[]any{alSym("tw"), alSym("i64")},
				[]any{alSym("toff"), alSym("i64")},
				[]any{alSym("params"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r4_resample_v16_hw",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("hbuf"), alSym("i64")},
				[]any{alSym("hstr"), alSym("i64")},
				[]any{alSym("tidx"), alSym("i64")},
				[]any{alSym("tw"), alSym("i64")},
				[]any{alSym("desc"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
	}
}

// Portable scalar loop for u8-vec-byte-op (ops 0..5, forward when bwd == 0 else backward).
// local
func xaAirRtW1fU8ByteOpSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_byte_op_sw",
		[]any{
			[]any{alSym("op"), alSym("i64")},
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("ap"), alSym("i64")},
			[]any{alSym("bp"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
			[]any{alSym("bwd"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("i"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("!="), alSym("bwd"), 0}, []any{alSym("-"), alSym("cnt"), 1}, 0},
				},
				[]any{
					alSym("step"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("!="), alSym("bwd"), 0}, -1, 1},
				},
				[]any{alSym("rem"), alSym("i64"), alSym("cnt")},
			},
			[]any{
				alSym("while"),
				[]any{alSym(">"), alSym("rem"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("x"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ap")}, alSym("i")},
							},
						},
						[]any{
							alSym("y"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("bp")}, alSym("i")},
							},
						},
						[]any{
							alSym("r"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("op"), 0},
								[]any{alSym("+"), alSym("x"), alSym("y")},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("op"), 1},
									[]any{alSym("-"), alSym("x"), alSym("y")},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("op"), 2},
										[]any{alSym("shr"), []any{alSym("+"), alSym("x"), alSym("y")}, 1},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("op"), 3},
											[]any{
												alSym("if"),
												[]any{alSym(">="), alSym("x"), alSym("y")},
												[]any{alSym("-"), alSym("x"), alSym("y")},
												[]any{alSym("-"), alSym("y"), alSym("x")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("op"), 4},
												[]any{alSym("if"), []any{alSym("<"), alSym("x"), alSym("y")}, alSym("x"), alSym("y")},
												[]any{alSym("if"), []any{alSym(">"), alSym("x"), alSym("y")}, alSym("x"), alSym("y")},
											},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						alSym("i"),
						[]any{alSym("trunc"), alSym("i8"), alSym("r")},
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("step")}},
				[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
			},
		},
	}
}

// Checked byte-lane binary op: (u8-vec-byte-op op dst doff a aoff b boff count) -> u8-vec.
// Validates tags/bounds/op, handles two-source aliasing snapshots, charges sandbox fuel, and dispatches to SIMD.
// local
func xaAirRtW1fU8ByteOpRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_byte_op",
		[]any{
			[]any{alSym("op_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("a"), alSym("val")},
			[]any{alSym("aoff_v"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
			[]any{alSym("boff_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("aw"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
				[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("atg"), alSym("i64"), []any{alSym("and"), alSym("aw"), 7}},
					[]any{alSym("btg"), alSym("i64"), []any{alSym("and"), alSym("bw"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("atg"), 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("atg"), 5},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("aw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("btg"), 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("btg"), 5},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("op_v")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("aoff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("boff_v")},
										[]any{alSym("val->i64"), alSym("cnt_v")},
									},
								},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("op"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("op_v")}, 3},
						},
						[]any{
							alSym("doff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("aoff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("aoff_v")}, 3},
						},
						[]any{
							alSym("boff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("boff_v")}, 3},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("alen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("atg"), 2},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("aw")}, 6},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("aw")}, 3},
							},
						},
						[]any{
							alSym("blen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("btg"), 2},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bw")}, 6},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bw")}, 3},
							},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("op"), 5},
							[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
							[]any{alSym("u>"), alSym("aoff"), alSym("alen")},
							[]any{alSym("u>"), alSym("boff"), alSym("blen")},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("alen"), alSym("aoff")}},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("blen"), alSym("boff")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("cnt"), 6}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bwd_a"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dw"), alSym("aw")},
										[]any{alSym("u<"), alSym("aoff"), alSym("doff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("aoff")}, alSym("cnt")},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("fwd_a"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dw"), alSym("aw")},
										[]any{alSym("u<"), alSym("doff"), alSym("aoff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("aoff"), alSym("doff")}, alSym("cnt")},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("bwd_b"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dw"), alSym("bw")},
										[]any{alSym("u<"), alSym("boff"), alSym("doff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("boff")}, alSym("cnt")},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("fwd_b"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dw"), alSym("bw")},
										[]any{alSym("u<"), alSym("doff"), alSym("boff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("boff"), alSym("doff")}, alSym("cnt")},
									},
									1,
									0,
								},
							},
							[]any{alSym("any_bwd"), alSym("i64"), []any{alSym("or"), alSym("bwd_a"), alSym("bwd_b")}},
							[]any{alSym("any_fwd"), alSym("i64"), []any{alSym("or"), alSym("fwd_a"), alSym("fwd_b")}},
							[]any{alSym("conflict"), alSym("i64"), []any{alSym("and"), alSym("any_bwd"), alSym("any_fwd")}},
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("conflict"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
							},
							[]any{
								alSym("ap"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("val->i64"), alSym("a")},
										[]any{alSym("if"), []any{alSym("=="), alSym("atg"), 2}, 14, 11},
									},
									alSym("aoff"),
								},
							},
							[]any{
								alSym("bp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("val->i64"), alSym("b")},
										[]any{alSym("if"), []any{alSym("=="), alSym("btg"), 2}, 14, 11},
									},
									alSym("boff"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("in_p"), 0},
								[]any{alSym("!="), alSym("any_bwd"), 0},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1f_u8_byte_op_sw",
									alSym("op"),
									alSym("dp"),
									alSym("ap"),
									alSym("bp"),
									alSym("cnt"),
									1,
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("done"), alSym("i64"), 0}},
							[]any{
								alSym("impl"),
								[]any{
									alSym("wasm32"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("cnt"), 16},
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
											[]any{
												alSym("call"),
												"rt_r4_byte_op_hw",
												alSym("op"),
												alSym("dp"),
												alSym("ap"),
												alSym("bp"),
												alSym("done"),
												1,
											},
										},
									},
								},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("aarch64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("cnt"), 16},
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
											[]any{
												alSym("call"),
												"rt_r4_byte_op_hw",
												alSym("op"),
												alSym("dp"),
												alSym("ap"),
												alSym("bp"),
												alSym("done"),
												1,
											},
										},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("cnt"), 16},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
													[]any{alSym(">="), alSym("cnt"), 32},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -32}},
													[]any{
														alSym("call"),
														"rt_r4_byte_op_hw",
														alSym("op"),
														alSym("dp"),
														alSym("ap"),
														alSym("bp"),
														alSym("done"),
														2,
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 8}, 0},
													[]any{
														alSym("progn"),
														[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
														[]any{
															alSym("call"),
															"rt_r4_byte_op_hw",
															alSym("op"),
															alSym("dp"),
															alSym("ap"),
															alSym("bp"),
															alSym("done"),
															1,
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
								[]any{alSym("<"), alSym("done"), alSym("cnt")},
								[]any{
									alSym("call-void"),
									"rt_w1f_u8_byte_op_sw",
									alSym("op"),
									[]any{alSym("+"), alSym("dp"), alSym("done")},
									[]any{alSym("+"), alSym("ap"), alSym("done")},
									[]any{alSym("+"), alSym("bp"), alSym("done")},
									[]any{alSym("-"), alSym("cnt"), alSym("done")},
									0,
								},
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
	}
}

// Checked 256-entry byte LUT lookup: (u8-vec-lut256 dst doff src soff lut count) -> u8-vec.
// Uses an 8x-unrolled byte lookup loop after validating tags, bounds, overlap, and sandbox fuel.
// local
func xaAirRtW1fU8Lut256Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_lut256",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("lut"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
				[]any{alSym("lw"), alSym("i64"), []any{alSym("val->i64"), alSym("lut")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("lw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("lw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("soff_v")},
								[]any{alSym("val->i64"), alSym("cnt_v")},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
					},
					[]any{
						alSym("llen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("llen"), 256},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("u>"), alSym("soff"), alSym("slen")},
						[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
						[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("slen"), alSym("soff")}},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("cnt"), 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("ov_lut"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("dw"), alSym("lw")},
									[]any{alSym("u<"), alSym("doff"), 256},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("ov_src"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("dw"), alSym("sw")},
									[]any{alSym("u<"), alSym("soff"), alSym("doff")},
									[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("soff")}, alSym("cnt")},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("=="), alSym("ov_lut"), 0},
									[]any{alSym("=="), alSym("ov_src"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
						},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
						},
						[]any{alSym("lp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("lut")}, 11}},
						[]any{alSym("i"), alSym("i64"), 0},
						[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("cnt"), -8}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("lim8")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sptr"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), alSym("i")}},
								},
								[]any{
									alSym("dptr"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), alSym("i")}},
								},
								[]any{alSym("lptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("lp")}},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								0,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 0}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								1,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 1}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								2,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 2}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								3,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 3}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								4,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 4}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								5,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 5}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								6,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 6}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dptr"),
								7,
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("lptr"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sptr"), 7}},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("cnt")},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							alSym("i"),
							[]any{
								alSym("load"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("lp")},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp")}, alSym("i")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Portable scalar loop for u8-vec-swizzle4 (4-byte pixel lane permutation with 0x00 / 0xff constants).
// local
func xaAirRtW1fU8Swizzle4SwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_swizzle4_sw",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("sp"), alSym("i64")},
			[]any{alSym("perm"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("s0"), alSym("i64"), []any{alSym("and"), alSym("perm"), 7}},
				[]any{alSym("s1"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 3}, 7}},
				[]any{alSym("s2"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 6}, 7}},
				[]any{alSym("s3"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 9}, 7}},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("cnt")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("i"), 2}},
						[]any{
							alSym("sptr"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), alSym("off")}},
						},
						[]any{
							alSym("dptr"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), alSym("off")}},
						},
						[]any{
							alSym("b0"),
							alSym("i8"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("s0"), 4},
								[]any{alSym("load"), alSym("i8"), alSym("sptr"), alSym("s0")},
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("if"), []any{alSym("=="), alSym("s0"), 4}, 0, 255},
								},
							},
						},
						[]any{
							alSym("b1"),
							alSym("i8"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("s1"), 4},
								[]any{alSym("load"), alSym("i8"), alSym("sptr"), alSym("s1")},
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("if"), []any{alSym("=="), alSym("s1"), 4}, 0, 255},
								},
							},
						},
						[]any{
							alSym("b2"),
							alSym("i8"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("s2"), 4},
								[]any{alSym("load"), alSym("i8"), alSym("sptr"), alSym("s2")},
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("if"), []any{alSym("=="), alSym("s2"), 4}, 0, 255},
								},
							},
						},
						[]any{
							alSym("b3"),
							alSym("i8"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("s3"), 4},
								[]any{alSym("load"), alSym("i8"), alSym("sptr"), alSym("s3")},
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("if"), []any{alSym("=="), alSym("s3"), 4}, 0, 255},
								},
							},
						},
					},
					[]any{alSym("store"), alSym("i8"), alSym("dptr"), 0, alSym("b0")},
					[]any{alSym("store"), alSym("i8"), alSym("dptr"), 1, alSym("b1")},
					[]any{alSym("store"), alSym("i8"), alSym("dptr"), 2, alSym("b2")},
					[]any{alSym("store"), alSym("i8"), alSym("dptr"), 3, alSym("b3")},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
		},
	}
}

// Checked 4-byte pixel swizzle: (u8-vec-swizzle4 dst doff src soff perm count-px) -> u8-vec.
// local
func xaAirRtW1fU8Swizzle4Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_swizzle4",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("perm_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("perm_v")}, 7}, 0},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("soff_v")},
								[]any{alSym("val->i64"), alSym("cnt_v")},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("perm"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("perm_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("shr"), alSym("perm"), 12}, 0},
						[]any{alSym("u>"), []any{alSym("and"), alSym("perm"), 7}, 5},
						[]any{alSym("u>"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 3}, 7}, 5},
						[]any{alSym("u>"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 6}, 7}, 5},
						[]any{alSym("u>"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 9}, 7}, 5},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("u>"), alSym("soff"), alSym("slen")},
						[]any{
							alSym("u>"),
							alSym("cnt"),
							[]any{alSym("shr"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 2},
						},
						[]any{
							alSym("u>"),
							alSym("cnt"),
							[]any{alSym("shr"), []any{alSym("-"), alSym("slen"), alSym("soff")}, 2},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("shl"), alSym("cnt"), 2}, 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("cnt"), 2}},
						[]any{
							alSym("ov"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("dw"), alSym("sw")},
									[]any{alSym("!="), alSym("doff"), alSym("soff")},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("doff"), alSym("soff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("soff"), alSym("doff")}, alSym("nb")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("soff")}, alSym("nb")},
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("=="), alSym("ov"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
						},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
						},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 4},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -4}},
									[]any{
										alSym("call"),
										"rt_r4_swizzle4_hw",
										alSym("dp"),
										alSym("sp"),
										alSym("perm"),
										alSym("done"),
										1,
									},
								},
							},
						},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 4},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -4}},
									[]any{
										alSym("call"),
										"rt_r4_swizzle4_hw",
										alSym("dp"),
										alSym("sp"),
										alSym("perm"),
										alSym("done"),
										1,
									},
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("cnt"), 4},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
											[]any{alSym(">="), alSym("cnt"), 8},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -8}},
											[]any{
												alSym("call"),
												"rt_r4_swizzle4_hw",
												alSym("dp"),
												alSym("sp"),
												alSym("perm"),
												alSym("done"),
												2,
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 8}, 0},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -4}},
												[]any{
													alSym("call"),
													"rt_r4_swizzle4_hw",
													alSym("dp"),
													alSym("sp"),
													alSym("perm"),
													alSym("done"),
													1,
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
						[]any{alSym("<"), alSym("done"), alSym("cnt")},
						[]any{
							alSym("call-void"),
							"rt_w1f_u8_swizzle4_sw",
							[]any{alSym("+"), alSym("dp"), []any{alSym("shl"), alSym("done"), 2}},
							[]any{alSym("+"), alSym("sp"), []any{alSym("shl"), alSym("done"), 2}},
							alSym("perm"),
							[]any{alSym("-"), alSym("cnt"), alSym("done")},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Portable scalar deinterleave/interleave loops for ch in {2, 3, 4}.
// local
func xaAirRtW1fU8InterleaveSwRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1f_u8_deinterleave_sw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("dstr"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("ch"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("c"), alSym("i64"), 0},
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("sp"), []any{alSym("*"), alSym("i"), alSym("ch")}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("c"), alSym("ch")},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("dp"), []any{alSym("*"), alSym("c"), alSym("dstr")}},
								},
								alSym("i"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sb")}, alSym("c")},
							},
							[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1f_u8_interleave_sw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("sstr"), alSym("i64")},
				[]any{alSym("ch"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("c"), alSym("i64"), 0},
							[]any{
								alSym("db"),
								alSym("i64"),
								[]any{alSym("+"), alSym("dp"), []any{alSym("*"), alSym("i"), alSym("ch")}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("c"), alSym("ch")},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("db")},
								alSym("c"),
								[]any{
									alSym("load"),
									alSym("i8"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("sp"), []any{alSym("*"), alSym("c"), alSym("sstr")}},
									},
									alSym("i"),
								},
							},
							[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
	}
}

// Checked deinterleave: (u8-vec-deinterleave dst doff dstride src soff ch count-px) -> u8-vec.
// local
func xaAirRtW1fU8DeinterleaveRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_deinterleave",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("dstr_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("ch_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("ch_v")}, 7}, 0},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("dstr_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("soff_v")},
									[]any{alSym("val->i64"), alSym("cnt_v")},
								},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("dstr"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dstr_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("ch"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ch_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("ch"), 2},
						[]any{alSym(">"), alSym("ch"), 4},
						[]any{alSym("<"), alSym("cnt"), 0},
						[]any{alSym("<"), alSym("dstr"), alSym("cnt")},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("u>"), alSym("soff"), alSym("slen")},
						[]any{
							alSym("u>"),
							alSym("cnt"),
							[]any{alSym("udiv"), []any{alSym("-"), alSym("slen"), alSym("soff")}, alSym("ch")},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("cnt"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
							[]any{
								alSym("u>"),
								[]any{alSym("-"), alSym("ch"), 1},
								[]any{
									alSym("udiv"),
									[]any{alSym("-"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("cnt")},
									alSym("dstr"),
								},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("ch"), alSym("cnt")}, 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("dspan"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), []any{alSym("-"), alSym("ch"), 1}, alSym("dstr")},
								alSym("cnt"),
							},
						},
						[]any{alSym("sspan"), alSym("i64"), []any{alSym("*"), alSym("ch"), alSym("cnt")}},
						[]any{
							alSym("ov"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("dw"), alSym("sw")},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("doff"), alSym("soff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("soff"), alSym("doff")}, alSym("dspan")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("soff")}, alSym("sspan")},
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("=="), alSym("ov"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
						},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
						},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 16},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
									[]any{
										alSym("call"),
										"rt_r4_deinterleave_hw",
										alSym("dp"),
										alSym("dstr"),
										alSym("sp"),
										alSym("ch"),
										alSym("done"),
										1,
									},
								},
							},
						},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 16},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
									[]any{
										alSym("call"),
										"rt_r4_deinterleave_hw",
										alSym("dp"),
										alSym("dstr"),
										alSym("sp"),
										alSym("ch"),
										alSym("done"),
										1,
									},
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 16},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 12}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
									[]any{
										alSym("call"),
										"rt_r4_deinterleave_hw",
										alSym("dp"),
										alSym("dstr"),
										alSym("sp"),
										alSym("ch"),
										alSym("done"),
										1,
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("done"), alSym("cnt")},
						[]any{
							alSym("call-void"),
							"rt_w1f_u8_deinterleave_sw",
							[]any{alSym("+"), alSym("dp"), alSym("done")},
							alSym("dstr"),
							[]any{alSym("+"), alSym("sp"), []any{alSym("*"), alSym("done"), alSym("ch")}},
							alSym("ch"),
							[]any{alSym("-"), alSym("cnt"), alSym("done")},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Checked interleave: (u8-vec-interleave dst doff src soff sstride ch count-px) -> u8-vec.
// local
func xaAirRtW1fU8InterleaveRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_interleave",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("sstr_v"), alSym("val")},
			[]any{alSym("ch_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("ch_v")}, 7}, 0},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("soff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("sstr_v")},
									[]any{alSym("val->i64"), alSym("cnt_v")},
								},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("sstr"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sstr_v")}, 3},
					},
					[]any{
						alSym("ch"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ch_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("ch"), 2},
						[]any{alSym(">"), alSym("ch"), 4},
						[]any{alSym("<"), alSym("cnt"), 0},
						[]any{alSym("<"), alSym("sstr"), alSym("cnt")},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("u>"), alSym("soff"), alSym("slen")},
						[]any{
							alSym("u>"),
							alSym("cnt"),
							[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("ch")},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("cnt"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("slen"), alSym("soff")}},
							[]any{
								alSym("u>"),
								[]any{alSym("-"), alSym("ch"), 1},
								[]any{
									alSym("udiv"),
									[]any{alSym("-"), []any{alSym("-"), alSym("slen"), alSym("soff")}, alSym("cnt")},
									alSym("sstr"),
								},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("ch"), alSym("cnt")}, 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("dspan"), alSym("i64"), []any{alSym("*"), alSym("ch"), alSym("cnt")}},
						[]any{
							alSym("sspan"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), []any{alSym("-"), alSym("ch"), 1}, alSym("sstr")},
								alSym("cnt"),
							},
						},
						[]any{
							alSym("ov"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("dw"), alSym("sw")},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("doff"), alSym("soff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("soff"), alSym("doff")}, alSym("dspan")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("soff")}, alSym("sspan")},
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("=="), alSym("ov"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
						},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
						},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 16},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
									[]any{
										alSym("call"),
										"rt_r4_interleave_hw",
										alSym("dp"),
										alSym("sp"),
										alSym("sstr"),
										alSym("ch"),
										alSym("done"),
										1,
									},
								},
							},
						},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 16},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
									[]any{
										alSym("call"),
										"rt_r4_interleave_hw",
										alSym("dp"),
										alSym("sp"),
										alSym("sstr"),
										alSym("ch"),
										alSym("done"),
										1,
									},
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("cnt"), 16},
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 12}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -16}},
									[]any{
										alSym("call"),
										"rt_r4_interleave_hw",
										alSym("dp"),
										alSym("sp"),
										alSym("sstr"),
										alSym("ch"),
										alSym("done"),
										1,
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("done"), alSym("cnt")},
						[]any{
							alSym("call-void"),
							"rt_w1f_u8_interleave_sw",
							[]any{alSym("+"), alSym("dp"), []any{alSym("*"), alSym("done"), alSym("ch")}},
							[]any{alSym("+"), alSym("sp"), alSym("done")},
							alSym("sstr"),
							alSym("ch"),
							[]any{alSym("-"), alSym("cnt"), alSym("done")},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Portable scalar loop for u8-vec-macc-u8: exact signed 32-bit multiply-accumulate over 1..4 u8 lanes.
// local
func xaAirRtW1fU8MaccSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_macc_sw",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("ptrs"), alSym("i64")},
			[]any{alSym("spec"), alSym("i64")},
			[]any{alSym("start"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("nl"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("spec")}, 0},
				},
				[]any{
					alSym("bias"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("spec")}, 80},
				},
				[]any{
					alSym("sh"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("spec")}, 88},
				},
				[]any{alSym("i"), alSym("i64"), alSym("start")},
				[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("start"), alSym("cnt")}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("end")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("acc"), alSym("i64"), alSym("bias")}, []any{alSym("k"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("nl")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sp"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ptrs")},
										[]any{alSym("shl"), alSym("k"), 3},
									},
								},
								[]any{
									alSym("ck"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("spec")},
										[]any{alSym("shl"), []any{alSym("+"), 2, alSym("k")}, 3},
									},
								},
								[]any{
									alSym("stk"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("spec")},
										[]any{alSym("shl"), []any{alSym("+"), 6, alSym("k")}, 3},
									},
								},
								[]any{
									alSym("idx"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("stk"), 0},
										0,
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("stk"), 0},
											[]any{alSym("*"), alSym("stk"), alSym("i")},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("stk"), -2},
												[]any{alSym("shr"), alSym("i"), 1},
												[]any{alSym("shl"), []any{alSym("shr"), alSym("i"), 1}, 1},
											},
										},
									},
								},
								[]any{
									alSym("bv"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp")}, alSym("idx")},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("+"), alSym("acc"), []any{alSym("*"), alSym("ck"), alSym("bv")}},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("v"), alSym("i64"), []any{alSym("sar"), alSym("acc"), alSym("sh")}},
							[]any{
								alSym("cl"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("v"), 0},
									0,
									[]any{alSym("if"), []any{alSym(">"), alSym("v"), 255}, 255, alSym("v")},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							alSym("i"),
							[]any{alSym("trunc"), alSym("i8"), alSym("cl")},
						},
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
		},
	}
}

// Validate one lane of u8-vec-macc-u8; returns required source span (>= 0) or -1 on error.
// local
func xaAirRtW1fU8MaccLaneChkRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_macc_lane_chk",
		[]any{
			[]any{alSym("ck"), alSym("i64")},
			[]any{alSym("stk"), alSym("i64")},
			[]any{alSym("ok"), alSym("i64")},
			[]any{alSym("slen"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("<"), alSym("ck"), -65535},
				[]any{alSym(">"), alSym("ck"), 65535},
				[]any{alSym("u>"), alSym("ok"), alSym("slen")},
			},
			[]any{alSym("ret"), -1},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("stk"), 0},
				[]any{alSym("!="), alSym("stk"), 1},
				[]any{alSym("!="), alSym("stk"), 2},
				[]any{alSym("!="), alSym("stk"), 3},
				[]any{alSym("!="), alSym("stk"), 4},
				[]any{alSym("!="), alSym("stk"), -2},
				[]any{alSym("!="), alSym("stk"), -4},
			},
			[]any{alSym("ret"), -1},
		},
		[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), 0}},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("slen"), alSym("ok")}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("stk"), 0},
				[]any{alSym("ret"), []any{alSym("if"), []any{alSym("u>="), alSym("rem"), 1}, 1, -1}},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("stk"), 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("rem"), 0},
						[]any{
							alSym("u>"),
							[]any{alSym("-"), alSym("cnt"), 1},
							[]any{alSym("udiv"), []any{alSym("-"), alSym("rem"), 1}, alSym("stk")},
						},
					},
					[]any{alSym("ret"), -1},
					[]any{
						alSym("ret"),
						[]any{alSym("+"), []any{alSym("*"), []any{alSym("-"), alSym("cnt"), 1}, alSym("stk")}, 1},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("req"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("stk"), -2},
							[]any{alSym("+"), []any{alSym("shr"), []any{alSym("-"), alSym("cnt"), 1}, 1}, 1},
							[]any{
								alSym("+"),
								[]any{alSym("shl"), []any{alSym("shr"), []any{alSym("-"), alSym("cnt"), 1}, 1}, 1},
								1,
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("u<="), alSym("req"), alSym("rem")}, alSym("req"), -1},
				},
			},
		},
	}
}

// Checked 1..4 lane u8 multiply-accumulate: (u8-vec-macc-u8 dst doff s0 s1 s2 s3 offs spec) -> u8-vec.
// local
func xaAirRtW1fU8MaccRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_u8_macc",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("s0"), alSym("val")},
			[]any{alSym("s1"), alSym("val")},
			[]any{alSym("s2"), alSym("val")},
			[]any{alSym("s3"), alSym("val")},
			[]any{alSym("offs"), alSym("val")},
			[]any{alSym("spec"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("w0"), alSym("i64"), []any{alSym("val->i64"), alSym("s0")}},
				[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("s1")}},
				[]any{alSym("w2"), alSym("i64"), []any{alSym("val->i64"), alSym("s2")}},
				[]any{alSym("w3"), alSym("i64"), []any{alSym("val->i64"), alSym("s3")}},
				[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("offs")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("spec")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w0"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w0")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w0")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w1")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w1")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w2"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w2")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w2")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w3"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w3")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w3")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ow")}, -5},
							248,
						},
						136,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						136,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("doff_v")}, 7}, 0},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ow")}, 3},
						4,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
						12,
					},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{alSym("sp_p"), alSym("i64"), []any{alSym("+"), alSym("pw"), 11}},
					[]any{alSym("op_p"), alSym("i64"), []any{alSym("+"), alSym("ow"), 11}},
					[]any{
						alSym("nl"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_p")}, 0},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_p")}, 8},
					},
					[]any{
						alSym("bias"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_p")}, 80},
					},
					[]any{
						alSym("sh"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp_p")}, 88},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("nl"), 1},
						[]any{alSym(">"), alSym("nl"), 4},
						[]any{alSym("<"), alSym("cnt"), 0},
						[]any{alSym("<"), alSym("bias"), -536870912},
						[]any{alSym(">"), alSym("bias"), 536870912},
						[]any{alSym("<"), alSym("sh"), 0},
						[]any{alSym(">"), alSym("sh"), 31},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ov"), alSym("i64"), 0},
						[]any{alSym("wide"), alSym("i64"), 0},
						[]any{alSym("hw_done"), alSym("i64"), []any{alSym("and"), alSym("cnt"), -16}},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("nl")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("skw"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("k"), 0},
										alSym("w0"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("k"), 1},
											alSym("w1"),
											[]any{alSym("if"), []any{alSym("=="), alSym("k"), 2}, alSym("w2"), alSym("w3")},
										},
									},
								},
								[]any{
									alSym("ck"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("sp_p")},
										[]any{alSym("shl"), []any{alSym("+"), 2, alSym("k")}, 3},
									},
								},
								[]any{
									alSym("stk"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("sp_p")},
										[]any{alSym("shl"), []any{alSym("+"), 6, alSym("k")}, 3},
									},
								},
								[]any{
									alSym("ok"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("op_p")},
										[]any{alSym("shl"), alSym("k"), 3},
									},
								},
								[]any{
									alSym("slen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("skw")}, 3},
								},
								[]any{
									alSym("req"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1f_u8_macc_lane_chk",
										alSym("ck"),
										alSym("stk"),
										alSym("ok"),
										alSym("slen"),
										alSym("cnt"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("req"), 0},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("ck"), -32767},
									[]any{alSym(">"), alSym("ck"), 32767},
								},
								[]any{alSym("set!"), alSym("wide"), 1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("hw_done"), 0},
									[]any{alSym("or"), []any{alSym("=="), alSym("stk"), -4}, []any{alSym(">="), alSym("stk"), 2}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("need"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("stk"), -4},
												alSym("hw_done"),
												[]any{alSym("*"), alSym("hw_done"), alSym("stk")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), []any{alSym("-"), alSym("slen"), alSym("ok")}, alSym("need")},
										[]any{
											alSym("set!"),
											alSym("hw_done"),
											[]any{alSym("and"), []any{alSym("-"), alSym("cnt"), 1}, -16},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("dw"), alSym("skw")},
									[]any{alSym(">"), alSym("cnt"), 0},
									[]any{
										alSym("or"),
										[]any{alSym("!="), alSym("stk"), 1},
										[]any{alSym("!="), alSym("doff"), alSym("ok")},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("doff"), alSym("ok")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("ok"), alSym("doff")}, alSym("cnt")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("ok")}, alSym("req")},
									},
									[]any{alSym("set!"), alSym("ov"), 1},
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("nl"), alSym("cnt")}, 6}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("ov"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
							},
							[]any{alSym("o2"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("offs")}, 11}},
							[]any{alSym("p2"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("spec")}, 11}},
							[]any{alSym("ptrs"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ptrs")},
							0,
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("s0")}, 11},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("o2")}, 0},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ptrs")},
							8,
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("s1")}, 11},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("o2")}, 8},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ptrs")},
							16,
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("s2")}, 11},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("o2")}, 16},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ptrs")},
							24,
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("s3")}, 11},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("o2")}, 24},
							},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("hw_done"), 16},
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("done"), alSym("hw_done")},
										[]any{
											alSym("call"),
											"rt_r4_macc_u8_hw",
											alSym("dp"),
											alSym("ptrs"),
											alSym("p2"),
											alSym("done"),
											1,
										},
									},
								},
							},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("hw_done"), 16},
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("done"), alSym("hw_done")},
										[]any{
											alSym("call"),
											"rt_r4_macc_u8_hw",
											alSym("dp"),
											alSym("ptrs"),
											alSym("p2"),
											alSym("done"),
											1,
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("hw_done"), 16},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("done"), alSym("hw_done")},
												[]any{
													alSym("call"),
													"rt_r4_macc_u8_hw",
													alSym("dp"),
													alSym("ptrs"),
													alSym("p2"),
													alSym("done"),
													2,
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 8}, 0},
													[]any{alSym("=="), alSym("wide"), 0},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("done"), alSym("hw_done")},
													[]any{
														alSym("call"),
														"rt_r4_macc_u8_hw",
														alSym("dp"),
														alSym("ptrs"),
														alSym("p2"),
														alSym("done"),
														1,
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
							[]any{alSym("<"), alSym("done"), alSym("cnt")},
							[]any{
								alSym("call-void"),
								"rt_w1f_u8_macc_sw",
								alSym("dp"),
								alSym("ptrs"),
								alSym("p2"),
								alSym("done"),
								[]any{alSym("-"), alSym("cnt"), alSym("done")},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Portable scalar horizontal resampler (64-bit exact accumulators, deterministic clamp_i32 store).
// local
func xaAirRtW1fResampleHSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_resample_h_sw",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("sp"), alSym("i64")},
			[]any{alSym("tidx"), alSym("i64")},
			[]any{alSym("tw"), alSym("i64")},
			[]any{alSym("toff"), alSym("i64")},
			[]any{alSym("pp"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("ocnt"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 0},
				},
				[]any{
					alSym("ch"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 8},
				},
				[]any{
					alSym("mode"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 16},
				},
				[]any{
					alSym("rbias"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 24},
				},
				[]any{
					alSym("sdiv"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 32},
				},
				[]any{alSym("d"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("d"), alSym("ocnt")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("t0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), alSym("d"), 3},
							},
						},
						[]any{
							alSym("t1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), []any{alSym("+"), alSym("d"), 1}, 3},
							},
						},
						[]any{alSym("c"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("c"), alSym("ch")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("sum"), alSym("i64"), 0}, []any{true, alSym("i64"), alSym("t0")}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), true, alSym("t1")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("ti"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("tidx")},
												[]any{alSym("shl"), true, 3},
											},
										},
										[]any{
											alSym("w"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("tw")},
												[]any{alSym("shl"), true, 3},
											},
										},
										[]any{
											alSym("px"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("sp")},
													[]any{alSym("+"), []any{alSym("*"), alSym("ti"), alSym("ch")}, alSym("c")},
												},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("sum"),
										[]any{alSym("+"), alSym("sum"), []any{alSym("*"), alSym("w"), alSym("px")}},
									},
								},
								[]any{alSym("set!"), true, []any{alSym("+"), true, 1}},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("res"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("mode"), 0},
											[]any{alSym("sar"), []any{alSym("+"), alSym("sum"), alSym("rbias")}, alSym("sdiv")},
											[]any{
												alSym("udiv"),
												[]any{alSym("+"), []any{alSym("shl"), alSym("sum"), 8}, alSym("rbias")},
												alSym("sdiv"),
											},
										},
									},
									[]any{
										alSym("cl"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("res"), -2147483648},
											-2147483648,
											[]any{alSym("if"), []any{alSym(">"), alSym("res"), 2147483647}, 2147483647, alSym("res")},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									[]any{
										alSym("shl"),
										[]any{alSym("+"), []any{alSym("*"), alSym("d"), alSym("ch")}, alSym("c")},
										2,
									},
									[]any{alSym("trunc"), alSym("i32"), alSym("cl")},
								},
							},
						},
						[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
					},
				},
				[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), 1}},
			},
		},
	}
}

// Metered tap-table validator for u8-vec-resample-h; returns saturated total_taps (>= 0) or -1 on error.
// local
func xaAirRtW1fResampleHChkRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_resample_h_chk",
		[]any{
			[]any{alSym("ocnt"), alSym("i64")},
			[]any{alSym("mode"), alSym("i64")},
			[]any{alSym("max_px"), alSym("i64")},
			[]any{alSym("tidx"), alSym("i64")},
			[]any{alSym("tw"), alSym("i64")},
			[]any{alSym("toff"), alSym("i64")},
			[]any{alSym("min_t"), alSym("i64")},
			[]any{alSym("sb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sb"), 2},
			[]any{
				alSym("call-void"),
				"rt_w1d_sb_charge",
				[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("ocnt"), 1}, 6}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("prev"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("toff")}, 0},
				},
				[]any{alSym("tot"), alSym("i64"), 0},
				[]any{alSym("d"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("prev"), 0},
					[]any{alSym("u>"), alSym("prev"), alSym("min_t")},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("d"), alSym("ocnt")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nxt"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), []any{alSym("+"), alSym("d"), 1}, 3},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("nxt"), alSym("prev")},
							[]any{alSym("u>"), alSym("nxt"), alSym("min_t")},
							[]any{alSym("u>"), []any{alSym("-"), alSym("nxt"), alSym("prev")}, 65536},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nt"), alSym("i64"), []any{alSym("-"), alSym("nxt"), alSym("prev")}}},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("-"), 4611686018427387903, alSym("tot")}, alSym("nt")},
							[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("nt")}},
							[]any{alSym("set!"), alSym("tot"), 4611686018427387903},
						},
					},
					[]any{alSym("set!"), alSym("prev"), alSym("nxt")},
				},
				[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), 1}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), 1, []any{alSym("shr"), alSym("tot"), 6}},
				},
			},
			[]any{alSym("set!"), alSym("d"), 0},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("d"), alSym("ocnt")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							true,
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), alSym("d"), 3},
							},
						},
						[]any{
							alSym("t1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), []any{alSym("+"), alSym("d"), 1}, 3},
							},
						},
						[]any{alSym("saw"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), true, alSym("t1")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ti"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("tidx")},
										[]any{alSym("shl"), true, 3},
									},
								},
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("tw")},
										[]any{alSym("shl"), true, 3},
									},
								},
								[]any{
									alSym("aw"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("w"), 0},
										[]any{alSym("-"), 0, alSym("w")},
										alSym("w"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("ti"), 0},
									[]any{alSym("u>="), alSym("ti"), alSym("max_px")},
									[]any{alSym("u>"), alSym("aw"), 1048576},
									[]any{alSym("and"), []any{alSym("=="), alSym("mode"), 1}, []any{alSym("<"), alSym("w"), 0}},
								},
								[]any{alSym("ret"), -1},
							},
							[]any{alSym("set!"), alSym("saw"), []any{alSym("+"), alSym("saw"), alSym("aw")}},
							[]any{alSym("if"), []any{alSym("u>"), alSym("saw"), 1073741824}, []any{alSym("ret"), -1}},
						},
						[]any{alSym("set!"), true, []any{alSym("+"), true, 1}},
					},
				},
				[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), 1}},
			},
			[]any{alSym("ret"), alSym("tot")},
		},
	}
}

// Checked horizontal resampler: (u8-vec-resample-h dst16 doff16 src soff taps-idx taps-w taps-off params) -> i32-vec.
// local
func xaAirRtW1fResampleHRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_resample_h",
		[]any{
			[]any{alSym("dst16"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("tidx"), alSym("val")},
			[]any{alSym("tw"), alSym("val")},
			[]any{alSym("toff"), alSym("val")},
			[]any{alSym("params"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst16")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
				[]any{alSym("iw"), alSym("i64"), []any{alSym("val->i64"), alSym("tidx")}},
				[]any{alSym("ww"), alSym("i64"), []any{alSym("val->i64"), alSym("tw")}},
				[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("toff")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("params")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						184,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("iw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iw")}, -5},
							248,
						},
						136,
					},
					[]any{alSym("!="), []any{alSym("and"), alSym("ww"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ww")}, -5},
							248,
						},
						136,
					},
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ow")}, -5},
							248,
						},
						136,
					},
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						136,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{alSym("val->i64"), alSym("soff_v")},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					5,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
					},
					[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), alSym("pw"), 11}},
					[]any{
						alSym("ocnt"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 0},
					},
					[]any{
						alSym("ch"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 8},
					},
					[]any{
						alSym("mode"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 16},
					},
					[]any{
						alSym("rbias"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 24},
					},
					[]any{
						alSym("sdiv"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 32},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("ch"), 1},
						[]any{alSym(">"), alSym("ch"), 4},
						[]any{alSym("<"), alSym("ocnt"), 0},
						[]any{alSym("<"), alSym("mode"), 0},
						[]any{alSym(">"), alSym("mode"), 1},
						[]any{alSym("u>"), alSym("soff"), alSym("slen")},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{
							alSym("u>"),
							alSym("ocnt"),
							[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("ch")},
						},
						[]any{alSym("<"), alSym("rbias"), -536870912},
						[]any{alSym(">"), alSym("rbias"), 536870912},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 0},
							[]any{alSym("or"), []any{alSym("<"), alSym("sdiv"), 0}, []any{alSym(">"), alSym("sdiv"), 30}},
							[]any{alSym("or"), []any{alSym("<"), alSym("sdiv"), 1}, []any{alSym("<"), alSym("rbias"), 0}},
						},
						[]any{
							alSym("u>="),
							alSym("ocnt"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ow")}, 3},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("il"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iw")}, 3},
						},
						[]any{
							alSym("wl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ww")}, 3},
						},
						[]any{
							alSym("min_t"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("il"), alSym("wl")}, alSym("il"), alSym("wl")},
						},
						[]any{
							alSym("tot"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1f_resample_h_chk",
								alSym("ocnt"),
								alSym("mode"),
								[]any{alSym("udiv"), []any{alSym("-"), alSym("slen"), alSym("soff")}, alSym("ch")},
								[]any{alSym("+"), alSym("iw"), 11},
								[]any{alSym("+"), alSym("ww"), 11},
								[]any{alSym("+"), alSym("ow"), 11},
								alSym("min_t"),
								alSym("sb"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("tot"), 0},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("ocnt"), 0}, []any{alSym("ret"), alSym("dst16")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("u>"), alSym("tot"), alSym("ocnt")}, alSym("tot"), alSym("ocnt")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("m"), []any{alSym("udiv"), 72057594037927935, alSym("ch")}},
								[]any{alSym("call-void"), "rt_w1d_sb_charge", 72057594037927935},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("ch"), alSym("m")}, 6}},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{
											alSym("=="),
											[]any{
												alSym("call"),
												"rt_w1d_vec_writable",
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("dst16")}, 5},
											},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst16"),
									[]any{alSym("call"), "rt_w1f_clone_i32v", alSym("dst16"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
									[]any{alSym("shl"), alSym("doff"), 2},
								},
							},
							[]any{
								alSym("sp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
							},
							[]any{
								alSym("ip2"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("tidx")}, 11},
							},
							[]any{alSym("wp2"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("tw")}, 11}},
							[]any{
								alSym("op2"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("toff")}, 11},
							},
							[]any{
								alSym("pp2"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("params")}, 11},
							},
							[]any{alSym("ran_hw"), alSym("i64"), 0},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("ch"), 4},
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("call"),
											"rt_r4_resample_h_hw",
											alSym("dp"),
											alSym("sp"),
											alSym("ip2"),
											alSym("wp2"),
											alSym("op2"),
											alSym("pp2"),
										},
										[]any{alSym("set!"), alSym("ran_hw"), 1},
									},
								},
							},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("portable"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("ch"), 4},
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("call"),
											"rt_r4_resample_h_hw",
											alSym("dp"),
											alSym("sp"),
											alSym("ip2"),
											alSym("wp2"),
											alSym("op2"),
											alSym("pp2"),
										},
										[]any{alSym("set!"), alSym("ran_hw"), 1},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ran_hw"), 0},
							[]any{
								alSym("call-void"),
								"rt_w1f_resample_h_sw",
								alSym("dp"),
								alSym("sp"),
								alSym("ip2"),
								alSym("wp2"),
								alSym("op2"),
								alSym("pp2"),
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Portable scalar vertical resampler row loop (exact signed 64-bit accumulators for all i32 hbuf values).
// local
func xaAirRtW1fResampleV16SwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_resample_v16_sw",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("hp"), alSym("i64")},
			[]any{alSym("hstr"), alSym("i64")},
			[]any{alSym("tidx"), alSym("i64")},
			[]any{alSym("tw"), alSym("i64")},
			[]any{alSym("desc"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("k0"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 0},
				},
				[]any{
					alSym("re"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 8},
				},
				[]any{
					alSym("t0"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 16},
				},
				[]any{
					alSym("t1"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 24},
				},
				[]any{
					alSym("sy0"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 32},
				},
				[]any{
					alSym("mode"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 40},
				},
				[]any{
					alSym("rbias"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 48},
				},
				[]any{
					alSym("sdiv"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 56},
				},
				[]any{alSym("k"), alSym("i64"), alSym("k0")},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("k"), alSym("re")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sum"), alSym("i64"), 0}, []any{true, alSym("i64"), alSym("t0")}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), true, alSym("t1")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ty"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("tidx")},
											[]any{alSym("shl"), true, 3},
										},
										alSym("sy0"),
									},
								},
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("tw")},
										[]any{alSym("shl"), true, 3},
									},
								},
								[]any{
									alSym("hv"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("hp")},
											[]any{
												alSym("shl"),
												[]any{alSym("+"), []any{alSym("*"), alSym("ty"), alSym("hstr")}, alSym("k")},
												2,
											},
										},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("sum"),
								[]any{alSym("+"), alSym("sum"), []any{alSym("*"), alSym("w"), alSym("hv")}},
							},
						},
						[]any{alSym("set!"), true, []any{alSym("+"), true, 1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("num"), alSym("i64"), []any{alSym("+"), alSym("sum"), alSym("rbias")}},
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 0},
									[]any{alSym("sar"), alSym("num"), alSym("sdiv")},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("num"), 0},
										0,
										[]any{alSym("udiv"), alSym("num"), alSym("sdiv")},
									},
								},
							},
							[]any{
								alSym("cl"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("v"), 0},
									0,
									[]any{alSym("if"), []any{alSym(">"), alSym("v"), 255}, 255, alSym("v")},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							alSym("k"),
							[]any{alSym("trunc"), alSym("i8"), alSym("cl")},
						},
					},
				},
				[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
			},
		},
	}
}

// Metered tap-table validator for u8-vec-resample-v16; returns saturated total_taps (>= 0) or -1 on error.
// local
func xaAirRtW1fResampleV16ChkRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_resample_v16_chk",
		[]any{
			[]any{alSym("dh"), alSym("i64")},
			[]any{alSym("dw_pos"), alSym("i64")},
			[]any{alSym("sy0"), alSym("i64")},
			[]any{alSym("y0"), alSym("i64")},
			[]any{alSym("h_rows"), alSym("i64")},
			[]any{alSym("tidx"), alSym("i64")},
			[]any{alSym("tw"), alSym("i64")},
			[]any{alSym("toff"), alSym("i64")},
			[]any{alSym("min_t"), alSym("i64")},
			[]any{alSym("sb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sb"), 2},
			[]any{
				alSym("call-void"),
				"rt_w1d_sb_charge",
				[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("dh"), 1}, 6}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("prev"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("toff")},
						[]any{alSym("shl"), alSym("y0"), 3},
					},
				},
				[]any{alSym("tot"), alSym("i64"), 0},
				[]any{alSym("r"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("prev"), 0},
					[]any{alSym("u>"), alSym("prev"), alSym("min_t")},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("r"), alSym("dh")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nxt"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), []any{alSym("+"), []any{alSym("+"), alSym("y0"), alSym("r")}, 1}, 3},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("nxt"), alSym("prev")},
							[]any{alSym("u>"), alSym("nxt"), alSym("min_t")},
							[]any{alSym("u>"), []any{alSym("-"), alSym("nxt"), alSym("prev")}, 65536},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nt"), alSym("i64"), []any{alSym("-"), alSym("nxt"), alSym("prev")}}},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("-"), 4611686018427387903, alSym("tot")}, alSym("nt")},
							[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("nt")}},
							[]any{alSym("set!"), alSym("tot"), 4611686018427387903},
						},
					},
					[]any{alSym("set!"), alSym("prev"), alSym("nxt")},
				},
				[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), 1, []any{alSym("shr"), alSym("tot"), 6}},
				},
			},
			[]any{alSym("set!"), alSym("r"), 0},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("r"), alSym("dh")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							true,
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), []any{alSym("+"), alSym("y0"), alSym("r")}, 3},
							},
						},
						[]any{
							alSym("t1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("toff")},
								[]any{alSym("shl"), []any{alSym("+"), []any{alSym("+"), alSym("y0"), alSym("r")}, 1}, 3},
							},
						},
						[]any{alSym("saw"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), true, alSym("t1")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ti"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("tidx")},
										[]any{alSym("shl"), true, 3},
									},
								},
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("tw")},
										[]any{alSym("shl"), true, 3},
									},
								},
								[]any{
									alSym("aw"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("w"), 0},
										[]any{alSym("-"), 0, alSym("w")},
										alSym("w"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("dw_pos"), 0},
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("ti"), alSym("sy0")},
										[]any{alSym("u>="), []any{alSym("-"), alSym("ti"), alSym("sy0")}, alSym("h_rows")},
									},
								},
								[]any{alSym("ret"), -1},
							},
							[]any{alSym("if"), []any{alSym("u>"), alSym("aw"), 1048576}, []any{alSym("ret"), -1}},
							[]any{alSym("set!"), alSym("saw"), []any{alSym("+"), alSym("saw"), alSym("aw")}},
							[]any{alSym("if"), []any{alSym("u>"), alSym("saw"), 1073741824}, []any{alSym("ret"), -1}},
						},
						[]any{alSym("set!"), true, []any{alSym("+"), true, 1}},
					},
				},
				[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
			},
			[]any{alSym("ret"), alSym("tot")},
		},
	}
}

// Checked vertical resampler: (u8-vec-resample-v16 dst doff hbuf hstride taps-idx taps-w taps-off params) -> u8-vec.
// local
func xaAirRtW1fResampleV16Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_resample_v16",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("hbuf"), alSym("val")},
			[]any{alSym("hstr_v"), alSym("val")},
			[]any{alSym("tidx"), alSym("val")},
			[]any{alSym("tw"), alSym("val")},
			[]any{alSym("toff"), alSym("val")},
			[]any{alSym("params"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("hbuf")}},
				[]any{alSym("iw"), alSym("i64"), []any{alSym("val->i64"), alSym("tidx")}},
				[]any{alSym("ww"), alSym("i64"), []any{alSym("val->i64"), alSym("tw")}},
				[]any{alSym("ow"), alSym("i64"), []any{alSym("val->i64"), alSym("toff")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("params")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hw")}, -5},
							248,
						},
						184,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("iw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iw")}, -5},
							248,
						},
						136,
					},
					[]any{alSym("!="), []any{alSym("and"), alSym("ww"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ww")}, -5},
							248,
						},
						136,
					},
					[]any{alSym("!="), []any{alSym("and"), alSym("ow"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ow")}, -5},
							248,
						},
						136,
					},
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						136,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{alSym("val->i64"), alSym("hstr_v")},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					9,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("hstr"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("hstr_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("hlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hw")}, 3},
					},
					[]any{
						alSym("olen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ow")}, 3},
					},
					[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), alSym("pw"), 11}},
					[]any{
						alSym("dst_w"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 0},
					},
					[]any{
						alSym("dst_h"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 8},
					},
					[]any{
						alSym("ch"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 16},
					},
					[]any{
						alSym("sy0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 24},
					},
					[]any{
						alSym("y0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 32},
					},
					[]any{
						alSym("dstr"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 40},
					},
					[]any{
						alSym("mode"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 48},
					},
					[]any{
						alSym("rbias"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 56},
					},
					[]any{
						alSym("sdiv"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 64},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("ch"), 1},
						[]any{alSym(">"), alSym("ch"), 4},
						[]any{alSym("<"), alSym("dst_w"), 0},
						[]any{alSym("<"), alSym("dst_h"), 0},
						[]any{alSym("<"), alSym("sy0"), 0},
						[]any{alSym("<"), alSym("y0"), 0},
						[]any{alSym("<"), alSym("mode"), 0},
						[]any{alSym(">"), alSym("mode"), 1},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("<"), alSym("rbias"), -536870912},
						[]any{alSym(">"), alSym("rbias"), 536870912},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 0},
							[]any{alSym("or"), []any{alSym("<"), alSym("sdiv"), 0}, []any{alSym(">"), alSym("sdiv"), 30}},
							[]any{alSym("<"), alSym("sdiv"), 1},
						},
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("dst_w"), 0},
							[]any{alSym("u>"), alSym("dst_w"), []any{alSym("udiv"), 268435456, alSym("ch")}},
						},
						[]any{alSym("u>="), alSym("y0"), alSym("olen")},
						[]any{
							alSym("u>"),
							alSym("dst_h"),
							[]any{alSym("-"), []any{alSym("-"), alSym("olen"), 1}, alSym("y0")},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("re"), alSym("i64"), []any{alSym("*"), alSym("dst_w"), alSym("ch")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("hstr"), alSym("re")},
							[]any{alSym("<"), alSym("dstr"), alSym("re")},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym(">"), alSym("dst_h"), 0}, []any{alSym(">"), alSym("dst_w"), 0}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("re"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
								[]any{
									alSym("u>"),
									[]any{alSym("-"), alSym("dst_h"), 1},
									[]any{
										alSym("udiv"),
										[]any{alSym("-"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("re")},
										alSym("dstr"),
									},
								},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("h_rows"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("dst_w"), 0},
										[]any{alSym("u<"), alSym("hlen"), alSym("re")},
									},
									0,
									[]any{
										alSym("+"),
										1,
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("hstr"), 0},
											0,
											[]any{alSym("udiv"), []any{alSym("-"), alSym("hlen"), alSym("re")}, alSym("hstr")},
										},
									},
								},
							},
							[]any{
								alSym("il"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iw")}, 3},
							},
							[]any{
								alSym("wl"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ww")}, 3},
							},
							[]any{
								alSym("min_t"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("<"), alSym("il"), alSym("wl")}, alSym("il"), alSym("wl")},
							},
							[]any{
								alSym("tot"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1f_resample_v16_chk",
									alSym("dst_h"),
									[]any{alSym("if"), []any{alSym(">"), alSym("dst_w"), 0}, 1, 0},
									alSym("sy0"),
									alSym("y0"),
									alSym("h_rows"),
									[]any{alSym("+"), alSym("iw"), 11},
									[]any{alSym("+"), alSym("ww"), 11},
									[]any{alSym("+"), alSym("ow"), 11},
									alSym("min_t"),
									alSym("sb"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("tot"), 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("dst_h"), 0}, []any{alSym("=="), alSym("dst_w"), 0}},
							[]any{alSym("ret"), alSym("dst")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sb"), 2},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("m"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("u>"), alSym("tot"), alSym("dst_h")},
											alSym("tot"),
											alSym("dst_h"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("m"), []any{alSym("udiv"), 72057594037927935, alSym("re")}},
									[]any{alSym("call-void"), "rt_w1d_sb_charge", 72057594037927935},
									[]any{
										alSym("call-void"),
										"rt_w1d_sb_charge",
										[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("re"), alSym("m")}, 6}},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("in_p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("affine"), 0},
											[]any{alSym("!="), alSym("sb"), 2},
											[]any{
												alSym("=="),
												[]any{
													alSym("call"),
													"rt_w1d_vec_writable",
													[]any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5},
												},
												1,
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("in_p"), 0},
										alSym("dst"),
										[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
									},
								},
								[]any{
									alSym("dp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
								},
								[]any{alSym("hp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hbuf")}, 11}},
								[]any{
									alSym("ip2"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("tidx")}, 11},
								},
								[]any{alSym("wp2"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("tw")}, 11}},
								[]any{
									alSym("op2"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("toff")}, 11},
								},
								[]any{alSym("desc"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
								[]any{alSym("use_hw"), alSym("i64"), 0},
								[]any{alSym("r"), alSym("i64"), 0},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("wasm32"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("re"), 4},
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
										},
										[]any{alSym("set!"), alSym("use_hw"), 1},
									},
								},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("portable"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("re"), 4},
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
										},
										[]any{alSym("set!"), alSym("use_hw"), 1},
									},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 32, alSym("sy0")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 40, alSym("mode")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 48, alSym("rbias")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 56, alSym("sdiv")},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("r"), alSym("dst_h")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("t0"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("op2")},
												[]any{alSym("shl"), []any{alSym("+"), alSym("y0"), alSym("r")}, 3},
											},
										},
										[]any{
											alSym("t1"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("op2")},
												[]any{alSym("shl"), []any{alSym("+"), []any{alSym("+"), alSym("y0"), alSym("r")}, 1}, 3},
											},
										},
										[]any{
											alSym("rdp"),
											alSym("i64"),
											[]any{alSym("+"), alSym("dp"), []any{alSym("*"), alSym("r"), alSym("dstr")}},
										},
										[]any{alSym("done"), alSym("i64"), 0},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 16, alSym("t0")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 24, alSym("t1")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("use_hw"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("re"), -4}},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 0, 0},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 8, alSym("done")},
											[]any{
												alSym("call"),
												"rt_r4_resample_v16_hw",
												alSym("rdp"),
												alSym("hp"),
												alSym("hstr"),
												alSym("ip2"),
												alSym("wp2"),
												alSym("desc"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("done"), alSym("re")},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 0, alSym("done")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("desc")}, 8, alSym("re")},
											[]any{
												alSym("call-void"),
												"rt_w1f_resample_v16_sw",
												alSym("rdp"),
												alSym("hp"),
												alSym("hstr"),
												alSym("ip2"),
												alSym("wp2"),
												alSym("desc"),
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
	}
}

// Shared and affine FBIP entrypoints for all 8 R4 byte-lane builtins.
// local
func xaAirRtW1fR4Entries() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_byte_op",
			[]any{
				[]any{alSym("op"), alSym("val")},
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("aoff"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("boff"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_byte_op",
				alSym("op"),
				alSym("dst"),
				alSym("doff"),
				alSym("a"),
				alSym("aoff"),
				alSym("b"),
				alSym("boff"),
				alSym("cnt"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_byte_op",
			[]any{
				[]any{alSym("op"), alSym("val")},
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("aoff"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("boff"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_byte_op",
				alSym("op"),
				alSym("dst"),
				alSym("doff"),
				alSym("a"),
				alSym("aoff"),
				alSym("b"),
				alSym("boff"),
				alSym("cnt"),
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_lut256",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("lut"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_lut256",
				alSym("dst"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("lut"),
				alSym("cnt"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_lut256",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("lut"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_lut256",
				alSym("dst"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("lut"),
				alSym("cnt"),
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_swizzle4",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("perm"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_swizzle4",
				alSym("dst"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("perm"),
				alSym("cnt"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_swizzle4",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("perm"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_swizzle4",
				alSym("dst"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("perm"),
				alSym("cnt"),
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_deinterleave",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("dstr"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("ch"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_deinterleave",
				alSym("dst"),
				alSym("doff"),
				alSym("dstr"),
				alSym("src"),
				alSym("soff"),
				alSym("ch"),
				alSym("cnt"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_deinterleave",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("dstr"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("ch"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_deinterleave",
				alSym("dst"),
				alSym("doff"),
				alSym("dstr"),
				alSym("src"),
				alSym("soff"),
				alSym("ch"),
				alSym("cnt"),
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_interleave",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("sstr"), alSym("val")},
				[]any{alSym("ch"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_interleave",
				alSym("dst"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("sstr"),
				alSym("ch"),
				alSym("cnt"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_interleave",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("sstr"), alSym("val")},
				[]any{alSym("ch"), alSym("val")},
				[]any{alSym("cnt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_interleave",
				alSym("dst"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("sstr"),
				alSym("ch"),
				alSym("cnt"),
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_macc_u8",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("s0"), alSym("val")},
				[]any{alSym("s1"), alSym("val")},
				[]any{alSym("s2"), alSym("val")},
				[]any{alSym("s3"), alSym("val")},
				[]any{alSym("offs"), alSym("val")},
				[]any{alSym("spec"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_macc",
				alSym("dst"),
				alSym("doff"),
				alSym("s0"),
				alSym("s1"),
				alSym("s2"),
				alSym("s3"),
				alSym("offs"),
				alSym("spec"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_macc_u8",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("s0"), alSym("val")},
				[]any{alSym("s1"), alSym("val")},
				[]any{alSym("s2"), alSym("val")},
				[]any{alSym("s3"), alSym("val")},
				[]any{alSym("offs"), alSym("val")},
				[]any{alSym("spec"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_u8_macc",
				alSym("dst"),
				alSym("doff"),
				alSym("s0"),
				alSym("s1"),
				alSym("s2"),
				alSym("s3"),
				alSym("offs"),
				alSym("spec"),
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_resample_h",
			[]any{
				[]any{alSym("dst16"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("tidx"), alSym("val")},
				[]any{alSym("tw"), alSym("val")},
				[]any{alSym("toff"), alSym("val")},
				[]any{alSym("params"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_resample_h",
				alSym("dst16"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("tidx"),
				alSym("tw"),
				alSym("toff"),
				alSym("params"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_resample_h",
			[]any{
				[]any{alSym("dst16"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("tidx"), alSym("val")},
				[]any{alSym("tw"), alSym("val")},
				[]any{alSym("toff"), alSym("val")},
				[]any{alSym("params"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_resample_h",
				alSym("dst16"),
				alSym("doff"),
				alSym("src"),
				alSym("soff"),
				alSym("tidx"),
				alSym("tw"),
				alSym("toff"),
				alSym("params"),
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_resample_v16",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("hbuf"), alSym("val")},
				[]any{alSym("hstr"), alSym("val")},
				[]any{alSym("tidx"), alSym("val")},
				[]any{alSym("tw"), alSym("val")},
				[]any{alSym("toff"), alSym("val")},
				[]any{alSym("params"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_resample_v16",
				alSym("dst"),
				alSym("doff"),
				alSym("hbuf"),
				alSym("hstr"),
				alSym("tidx"),
				alSym("tw"),
				alSym("toff"),
				alSym("params"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_resample_v16",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("hbuf"), alSym("val")},
				[]any{alSym("hstr"), alSym("val")},
				[]any{alSym("tidx"), alSym("val")},
				[]any{alSym("tw"), alSym("val")},
				[]any{alSym("toff"), alSym("val")},
				[]any{alSym("params"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1f_resample_v16",
				alSym("dst"),
				alSym("doff"),
				alSym("hbuf"),
				alSym("hstr"),
				alSym("tidx"),
				alSym("tw"),
				alSym("toff"),
				alSym("params"),
				1,
			},
		},
	}
}

// Zero-copy SIMD pixel/codec output directly into borrowed `mut-bytes` (caller-owned C output slice).
// Reuses the exact R4/R5 AVX2/SSSE3/NEON/SIMD128 + SW engines on raw `(dp, rp, pp)` with wrap-free bounds & overlap checks.
// local
func xaAirRtW1fMbSwizzle4Routine() any {
	return []any{
		alSym("routine"),
		"rt_mut_bytes_swizzle4",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("perm_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("perm_v")}, 7}, 0},
			[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{alSym("val->i64"), alSym("doff_v")},
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("soff_v")},
							[]any{alSym("val->i64"), alSym("cnt_v")},
						},
					},
					7,
				},
				0,
			},
			[]any{alSym("tailcall"), "rt_prim_oob_val"},
		},
		[]any{
			alSym("let-mv"),
			[]any{[]any{alSym("dbase"), alSym("i64")}, []any{alSym("dlen"), alSym("i64")}},
			[]any{alSym("call"), "rt_mut_bytes_resolve", alSym("dst")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("sbase"), alSym("i64")}, []any{alSym("slen"), alSym("i64")}},
				[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("src")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("doff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("soff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
						},
						[]any{
							alSym("perm"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("perm_v")}, 3},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						},
						[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("cnt"), 2}},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), alSym("dbase"), alSym("doff")}},
						[]any{alSym("sp"), alSym("i64"), []any{alSym("+"), alSym("sbase"), alSym("soff")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("shr"), alSym("perm"), 12}, 0},
							[]any{alSym("u>"), []any{alSym("and"), alSym("perm"), 7}, 5},
							[]any{alSym("u>"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 3}, 7}, 5},
							[]any{alSym("u>"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 6}, 7}, 5},
							[]any{alSym("u>"), []any{alSym("and"), []any{alSym("shr"), alSym("perm"), 9}, 7}, 5},
							[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
							[]any{alSym("u>"), alSym("soff"), alSym("slen")},
							[]any{
								alSym("u>"),
								alSym("cnt"),
								[]any{alSym("shr"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 2},
							},
							[]any{
								alSym("u>"),
								alSym("cnt"),
								[]any{alSym("shr"), []any{alSym("-"), alSym("slen"), alSym("soff")}, 2},
							},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("dp"), alSym("sp")},
								[]any{
									alSym("if"),
									[]any{alSym("u<"), alSym("dp"), alSym("sp")},
									[]any{alSym("u<"), []any{alSym("-"), alSym("sp"), alSym("dp")}, alSym("nb")},
									[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("sp")}, alSym("nb")},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("done"), alSym("i64"), 0}},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("cnt"), 4},
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -4}},
										[]any{
											alSym("call"),
											"rt_r4_swizzle4_hw",
											alSym("dp"),
											alSym("sp"),
											alSym("perm"),
											alSym("done"),
											1,
										},
									},
								},
							},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("cnt"), 4},
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -4}},
										[]any{
											alSym("call"),
											"rt_r4_swizzle4_hw",
											alSym("dp"),
											alSym("sp"),
											alSym("perm"),
											alSym("done"),
											1,
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("cnt"), 8},
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -8}},
											[]any{
												alSym("call"),
												"rt_r4_swizzle4_hw",
												alSym("dp"),
												alSym("sp"),
												alSym("perm"),
												alSym("done"),
												2,
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym(">="), alSym("cnt"), 4},
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 8}, 0},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("done"), []any{alSym("and"), alSym("cnt"), -4}},
												[]any{
													alSym("call"),
													"rt_r4_swizzle4_hw",
													alSym("dp"),
													alSym("sp"),
													alSym("perm"),
													alSym("done"),
													1,
												},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("done"), alSym("cnt")},
							[]any{
								alSym("call-void"),
								"rt_w1f_u8_swizzle4_sw",
								[]any{alSym("+"), alSym("dp"), []any{alSym("shl"), alSym("done"), 2}},
								[]any{alSym("+"), alSym("sp"), []any{alSym("shl"), alSym("done"), 2}},
								alSym("perm"),
								[]any{alSym("-"), alSym("cnt"), alSym("done")},
							},
						},
						[]any{alSym("ret"), alSym("dst")},
					},
				},
			},
		},
	}
}

// Zero-copy 16-row VP8 fancy/nearest YUV420->RGBA8 strip into `mut-bytes` (`flt=10, bpp=15`, bit 18 = no_fancy).
// local
func xaAirRtW1fMbVp8FancyRoutine() any {
	return []any{
		alSym("routine"),
		"rt_mut_bytes_vp8_fancy_strip",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("dbase"), alSym("i64")},
			[]any{alSym("dlen"), alSym("i64")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("rbase"), alSym("i64")},
			[]any{alSym("rlen"), alSym("i64")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("pbase"), alSym("i64")},
			[]any{alSym("plen"), alSym("i64")},
			[]any{alSym("poff"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("slot"), alSym("i64"), []any{alSym("and"), alSym("roff"), 255}},
				[]any{
					alSym("rend"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 8}, 255},
				},
				[]any{
					alSym("hnext"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 16}, 1},
				},
				[]any{
					alSym("htop"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 17}, 1},
				},
				[]any{alSym("nf"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("roff"), 18}, 1}},
				[]any{alSym("yst"), alSym("i64"), []any{alSym("shr"), alSym("roff"), 24}},
				[]any{alSym("uvst"), alSym("i64"), alSym("poff")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("roff"), 0},
					[]any{alSym("<"), alSym("rb"), 1},
					[]any{alSym(">"), alSym("rb"), 16384},
					[]any{alSym("<"), alSym("yst"), alSym("rb")},
					[]any{alSym(">"), alSym("yst"), 32768},
					[]any{alSym("<"), alSym("uvst"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
					[]any{alSym(">"), alSym("uvst"), 16384},
					[]any{alSym("<"), alSym("slot"), 0},
					[]any{alSym(">"), alSym("slot"), 1},
					[]any{alSym("<"), alSym("rend"), 1},
					[]any{alSym(">"), alSym("rend"), 16},
					[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dreq"),
						alSym("i64"),
						[]any{alSym("*"), alSym("rend"), []any{alSym("shl"), alSym("rb"), 2}},
					},
					[]any{
						alSym("rreq"),
						alSym("i64"),
						[]any{
							alSym("*"),
							[]any{alSym("+"), []any{alSym("shl"), alSym("slot"), 4}, alSym("rend")},
							alSym("yst"),
						},
					},
					[]any{alSym("preq"), alSym("i64"), []any{alSym("*"), 20, alSym("uvst")}},
					[]any{alSym("dp_b"), alSym("i64"), []any{alSym("+"), alSym("dbase"), alSym("doff")}},
					[]any{
						alSym("yp_b"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("rbase"),
							[]any{alSym("*"), []any{alSym("shl"), alSym("slot"), 4}, alSym("yst")},
						},
					},
					[]any{alSym("uv_b"), alSym("i64"), alSym("pbase")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("dreq"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
						[]any{alSym("u>"), alSym("rreq"), alSym("rlen")},
						[]any{alSym("u>"), alSym("preq"), alSym("plen")},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("dp_b"), alSym("rbase")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("rbase"), alSym("dp_b")}, alSym("dreq")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("dp_b"), alSym("rbase")}, alSym("rreq")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("dp_b"), alSym("uv_b")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("uv_b"), alSym("dp_b")}, alSym("dreq")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("dp_b"), alSym("uv_b")}, alSym("preq")},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("v_off"), alSym("i64"), []any{alSym("*"), 10, alSym("uvst")}},
						[]any{alSym("use_avx"), alSym("i64"), 0},
						[]any{alSym("r"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("progn")}},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{alSym("set!"), alSym("use_avx"), 1},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{alSym("set!"), alSym("use_avx"), 1},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("r"), alSym("rend")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("dp_r"),
									alSym("i64"),
									[]any{
										alSym("+"),
										alSym("dp_b"),
										[]any{alSym("*"), alSym("r"), []any{alSym("shl"), alSym("rb"), 2}},
									},
								},
								[]any{
									alSym("yp_r"),
									alSym("i64"),
									[]any{alSym("+"), alSym("yp_b"), []any{alSym("*"), alSym("r"), alSym("yst")}},
								},
								[]any{
									alSym("u0p"),
									alSym("i64"),
									[]any{
										alSym("+"),
										alSym("uv_b"),
										[]any{alSym("*"), []any{alSym("+"), 1, []any{alSym("shr"), alSym("r"), 1}}, alSym("uvst")},
									},
								},
								[]any{
									alSym("dmode"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("nf"), 0},
										3,
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("r"), 1}, 0},
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym(">"), alSym("r"), 0}, []any{alSym("!="), alSym("htop"), 0}},
												2,
												0,
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), []any{alSym("+"), alSym("r"), 1}, alSym("rend")},
													[]any{alSym("!="), alSym("hnext"), 0},
												},
												1,
												0,
											},
										},
									},
								},
								[]any{
									alSym("u1p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("dmode"), 1},
										[]any{alSym("+"), alSym("u0p"), alSym("uvst")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("dmode"), 2},
											[]any{alSym("-"), alSym("u0p"), alSym("uvst")},
											alSym("u0p"),
										},
									},
								},
								[]any{alSym("v0p"), alSym("i64"), []any{alSym("+"), alSym("u0p"), alSym("v_off")}},
								[]any{alSym("v1p"), alSym("i64"), []any{alSym("+"), alSym("u1p"), alSym("v_off")}},
								[]any{alSym("done"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("use_avx"), 1},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{
										alSym("aarch64"),
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{
														alSym("or"),
														10,
														[]any{
															alSym("or"),
															[]any{alSym("shl"), 15, 4},
															[]any{
																alSym("or"),
																512,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("dmode"), 12},
																	[]any{alSym("shl"), alSym("uvst"), 16},
																},
															},
														},
													},
												},
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_color_hw",
														alSym("fbm"),
														alSym("dp_r"),
														alSym("yp_r"),
														alSym("u0p"),
														alSym("rb"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{
														alSym("or"),
														10,
														[]any{
															alSym("or"),
															[]any{alSym("shl"), 15, 4},
															[]any{
																alSym("or"),
																512,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("dmode"), 12},
																	[]any{alSym("shl"), alSym("uvst"), 16},
																},
															},
														},
													},
												},
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_png_unfilter_hw",
														alSym("fbm"),
														alSym("dp_r"),
														alSym("yp_r"),
														alSym("u0p"),
														alSym("rb"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("done"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d2"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym(">"), []any{alSym("+"), alSym("done"), 2}, alSym("rb")},
												[]any{alSym("-"), alSym("rb"), 2},
												alSym("done"),
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1r5_vp8_fancy_dir_sw",
										alSym("dp_r"),
										alSym("yp_r"),
										alSym("u0p"),
										alSym("u1p"),
										alSym("v0p"),
										alSym("v1p"),
										alSym("rb"),
										0,
										2,
										alSym("nf"),
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("rb")},
										[]any{
											alSym("call-void"),
											"rt_w1r5_vp8_fancy_dir_sw",
											alSym("dp_r"),
											alSym("yp_r"),
											alSym("u0p"),
											alSym("u1p"),
											alSym("v0p"),
											alSym("v1p"),
											alSym("rb"),
											[]any{alSym("+"), alSym("d2"), 2},
											alSym("rb"),
											alSym("nf"),
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_w1r5_vp8_fancy_dir_sw",
									alSym("dp_r"),
									alSym("yp_r"),
									alSym("u0p"),
									alSym("u1p"),
									alSym("v0p"),
									alSym("v1p"),
									alSym("rb"),
									0,
									alSym("rb"),
									alSym("nf"),
								},
							},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
					},
					[]any{alSym("ret"), alSym("dst")},
				},
			},
		},
	}
}

// Zero-copy 16-row JPEG 4:2:0 YCbCr->RGB24 strip into `mut-bytes` (`flt=10, bpp=11`).
// local
func xaAirRtW1fMbStrip420Routine() any {
	return []any{
		alSym("routine"),
		"rt_mut_bytes_color_strip420",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("dbase"), alSym("i64")},
			[]any{alSym("dlen"), alSym("i64")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("rbase"), alSym("i64")},
			[]any{alSym("rlen"), alSym("i64")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("pbase"), alSym("i64")},
			[]any{alSym("plen"), alSym("i64")},
			[]any{alSym("poff"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("r0"), alSym("i64"), []any{alSym("and"), alSym("roff"), 255}},
				[]any{
					alSym("r1"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 8}, 255},
				},
				[]any{
					alSym("hprev"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 16}, 1},
				},
				[]any{alSym("pw_s"), alSym("i64"), []any{alSym("shr"), alSym("roff"), 24}},
				[]any{alSym("cw_s"), alSym("i64"), alSym("poff")},
				[]any{alSym("nr"), alSym("i64"), []any{alSym("-"), alSym("r1"), alSym("r0")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("roff"), 0},
					[]any{alSym("<"), alSym("rb"), 1},
					[]any{alSym(">"), alSym("rb"), 65536},
					[]any{alSym("<"), alSym("pw_s"), alSym("rb")},
					[]any{alSym(">"), alSym("pw_s"), 65536},
					[]any{alSym("<"), alSym("cw_s"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
					[]any{alSym(">"), alSym("cw_s"), 32768},
					[]any{alSym("<"), alSym("r0"), 0},
					[]any{alSym(">"), alSym("r1"), 16},
					[]any{alSym("<"), alSym("nr"), 0},
					[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dreq"),
						alSym("i64"),
						[]any{alSym("*"), alSym("nr"), []any{alSym("*"), alSym("rb"), 3}},
					},
					[]any{
						alSym("rreq"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("shl"), alSym("pw_s"), 4}, []any{alSym("shl"), alSym("cw_s"), 4}},
					},
					[]any{
						alSym("preq"),
						alSym("i64"),
						[]any{alSym("+"), alSym("pw_s"), []any{alSym("shl"), alSym("cw_s"), 1}},
					},
					[]any{alSym("dp_b"), alSym("i64"), []any{alSym("+"), alSym("dbase"), alSym("doff")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("dreq"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
						[]any{alSym("u>"), alSym("rreq"), alSym("rlen")},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("hprev"), 0},
							[]any{alSym("u>"), alSym("preq"), alSym("plen")},
						},
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("nr"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("dp_b"), alSym("rbase")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("rbase"), alSym("dp_b")}, alSym("dreq")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("dp_b"), alSym("rbase")}, alSym("rreq")},
							},
						},
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("nr"), 0},
							[]any{alSym("!="), alSym("hprev"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("dp_b"), alSym("pbase")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("pbase"), alSym("dp_b")}, alSym("dreq")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("dp_b"), alSym("pbase")}, alSym("preq")},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("nr"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cb_b"),
							alSym("i64"),
							[]any{alSym("+"), alSym("rbase"), []any{alSym("shl"), alSym("pw_s"), 4}},
						},
						[]any{
							alSym("cr_b"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("rbase"), []any{alSym("shl"), alSym("pw_s"), 4}},
								[]any{alSym("shl"), alSym("cw_s"), 3},
							},
						},
						[]any{alSym("use_avx"), alSym("i64"), 0},
						[]any{alSym("r"), alSym("i64"), alSym("r0")},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("progn")}},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{alSym("set!"), alSym("use_avx"), 1},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{alSym("set!"), alSym("use_avx"), 1},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("r"), alSym("r1")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("dp_r"),
									alSym("i64"),
									[]any{
										alSym("+"),
										alSym("dp_b"),
										[]any{alSym("*"), []any{alSym("-"), alSym("r"), alSym("r0")}, []any{alSym("*"), alSym("rb"), 3}},
									},
								},
								[]any{
									alSym("yp_r"),
									alSym("i64"),
									[]any{alSym("+"), alSym("rbase"), []any{alSym("*"), alSym("r"), alSym("pw_s")}},
								},
								[]any{
									alSym("cb0p"),
									alSym("i64"),
									[]any{
										alSym("+"),
										alSym("cb_b"),
										[]any{alSym("*"), []any{alSym("shr"), alSym("r"), 1}, alSym("cw_s")},
									},
								},
								[]any{
									alSym("cr0p"),
									alSym("i64"),
									[]any{
										alSym("+"),
										alSym("cr_b"),
										[]any{alSym("*"), []any{alSym("shr"), alSym("r"), 1}, alSym("cw_s")},
									},
								},
								[]any{
									alSym("is_r0p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("!="), alSym("hprev"), 0}},
										1,
										0,
									},
								},
								[]any{
									alSym("dmode"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("is_r0p"), 0},
										3,
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("r"), 1}, 0},
											[]any{alSym("if"), []any{alSym(">"), alSym("r"), 0}, 2, 0},
											[]any{alSym("if"), []any{alSym("<"), []any{alSym("+"), alSym("r"), 1}, alSym("r1")}, 1, 0},
										},
									},
								},
								[]any{
									alSym("cb1p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("is_r0p"), 1},
										[]any{alSym("+"), alSym("pbase"), alSym("pw_s")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("dmode"), 1},
											[]any{alSym("+"), alSym("cb0p"), alSym("cw_s")},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("dmode"), 2},
												[]any{alSym("-"), alSym("cb0p"), alSym("cw_s")},
												alSym("cb0p"),
											},
										},
									},
								},
								[]any{
									alSym("cr1p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("is_r0p"), 1},
										[]any{alSym("+"), []any{alSym("+"), alSym("pbase"), alSym("pw_s")}, alSym("cw_s")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("dmode"), 1},
											[]any{alSym("+"), alSym("cr0p"), alSym("cw_s")},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("dmode"), 2},
												[]any{alSym("-"), alSym("cr0p"), alSym("cw_s")},
												alSym("cr0p"),
											},
										},
									},
								},
								[]any{alSym("done"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("use_avx"), 1},
									[]any{alSym("<"), alSym("dmode"), 3},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{
										alSym("aarch64"),
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{
														alSym("or"),
														10,
														[]any{
															alSym("or"),
															[]any{alSym("shl"), 11, 4},
															[]any{
																alSym("or"),
																512,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("dmode"), 12},
																	[]any{alSym("shl"), alSym("cw_s"), 16},
																},
															},
														},
													},
												},
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_color_hw",
														alSym("fbm"),
														alSym("dp_r"),
														alSym("yp_r"),
														alSym("cb0p"),
														alSym("rb"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{
														alSym("or"),
														10,
														[]any{
															alSym("or"),
															[]any{alSym("shl"), 11, 4},
															[]any{
																alSym("or"),
																512,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("dmode"), 12},
																	[]any{alSym("shl"), alSym("cw_s"), 16},
																},
															},
														},
													},
												},
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_png_unfilter_hw",
														alSym("fbm"),
														alSym("dp_r"),
														alSym("yp_r"),
														alSym("cb0p"),
														alSym("rb"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("done"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d2"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym(">"), []any{alSym("+"), alSym("done"), 2}, alSym("rb")},
												[]any{alSym("-"), alSym("rb"), 2},
												alSym("done"),
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1r5_color420_dir_sw",
										alSym("dp_r"),
										alSym("yp_r"),
										alSym("cb0p"),
										alSym("cb1p"),
										alSym("cr0p"),
										alSym("cr1p"),
										alSym("rb"),
										0,
										2,
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("rb")},
										[]any{
											alSym("call-void"),
											"rt_w1r5_color420_dir_sw",
											alSym("dp_r"),
											alSym("yp_r"),
											alSym("cb0p"),
											alSym("cb1p"),
											alSym("cr0p"),
											alSym("cr1p"),
											alSym("rb"),
											[]any{alSym("+"), alSym("d2"), 2},
											alSym("rb"),
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_w1r5_color420_dir_sw",
									alSym("dp_r"),
									alSym("yp_r"),
									alSym("cb0p"),
									alSym("cb1p"),
									alSym("cr0p"),
									alSym("cr1p"),
									alSym("rb"),
									0,
									alSym("rb"),
								},
							},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
					},
					[]any{alSym("ret"), alSym("dst")},
				},
			},
		},
	}
}

// Zero-copy color conversion directly into `mut-bytes` (`flt` 9/10/11 row modes + strip420 + vp8_fancy_strip).
// local
func xaAirRtW1fMbColorConvRoutine() any {
	return []any{
		alSym("routine"),
		"rt_mut_bytes_color_conv",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{alSym("val->i64"), alSym("flt_v")},
						[]any{alSym("val->i64"), alSym("bpp_v")},
					},
					7,
				},
				0,
			},
			[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{alSym("val->i64"), alSym("doff_v")},
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("roff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("poff_v")},
								[]any{alSym("val->i64"), alSym("rb_v")},
							},
						},
					},
					7,
				},
				0,
			},
			[]any{alSym("tailcall"), "rt_prim_oob_val"},
		},
		[]any{
			alSym("let-mv"),
			[]any{[]any{alSym("dbase"), alSym("i64")}, []any{alSym("dlen"), alSym("i64")}},
			[]any{alSym("call"), "rt_mut_bytes_resolve", alSym("dst")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("rbase"), alSym("i64")}, []any{alSym("rlen"), alSym("i64")}},
				[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("raw")},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbase"), alSym("i64")}, []any{alSym("plen"), alSym("i64")}},
					[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("prev")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("flt"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
							},
							[]any{
								alSym("bpp"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
							},
							[]any{
								alSym("doff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
							},
							[]any{
								alSym("roff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
							},
							[]any{
								alSym("poff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
							},
							[]any{
								alSym("rb"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("flt"), 10}, []any{alSym("=="), alSym("bpp"), 11}},
							[]any{
								alSym("tailcall"),
								"rt_mut_bytes_color_strip420",
								alSym("dst"),
								alSym("dbase"),
								alSym("dlen"),
								alSym("doff"),
								alSym("rbase"),
								alSym("rlen"),
								alSym("roff"),
								alSym("pbase"),
								alSym("plen"),
								alSym("poff"),
								alSym("rb"),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("flt"), 10}, []any{alSym("=="), alSym("bpp"), 15}},
							[]any{
								alSym("tailcall"),
								"rt_mut_bytes_vp8_fancy_strip",
								alSym("dst"),
								alSym("dbase"),
								alSym("dlen"),
								alSym("doff"),
								alSym("rbase"),
								alSym("rlen"),
								alSym("roff"),
								alSym("pbase"),
								alSym("plen"),
								alSym("poff"),
								alSym("rb"),
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("rb"), 0},
								[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
								[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
								[]any{alSym("u>"), alSym("poff"), alSym("plen")},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("dreq"), alSym("i64"), 0},
								[]any{alSym("rreq"), alSym("i64"), 0},
								[]any{alSym("preq"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 9},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("bpp"), 3},
											[]any{alSym("!="), alSym("bpp"), 4},
											[]any{alSym("!="), alSym("bpp"), 5},
										},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("db"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("bpp"), 3}, 3, 4}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{
													alSym("u>"),
													alSym("rb"),
													[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("db")},
												},
												[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
												[]any{
													alSym("u>"),
													alSym("rb"),
													[]any{alSym("shr"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 1},
												},
											},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
										[]any{alSym("set!"), alSym("dreq"), []any{alSym("*"), alSym("rb"), alSym("db")}},
										[]any{alSym("set!"), alSym("rreq"), alSym("rb")},
										[]any{alSym("set!"), alSym("preq"), []any{alSym("shl"), alSym("rb"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("flt"), 10},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("bpp"), 3},
												[]any{alSym("!="), alSym("bpp"), 4},
												[]any{alSym("!="), alSym("bpp"), 5},
											},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("cw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
												[]any{alSym("db"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("bpp"), 3}, 3, 4}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{
														alSym("u>"),
														alSym("rb"),
														[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("db")},
													},
													[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
													[]any{
														alSym("u>"),
														alSym("cw"),
														[]any{alSym("shr"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 2},
													},
												},
												[]any{alSym("tailcall"), "rt_prim_oob_val"},
											},
											[]any{alSym("set!"), alSym("dreq"), []any{alSym("*"), alSym("rb"), alSym("db")}},
											[]any{alSym("set!"), alSym("rreq"), alSym("rb")},
											[]any{alSym("set!"), alSym("preq"), []any{alSym("shl"), alSym("cw"), 2}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("flt"), 11},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("bpp"), 3},
												[]any{alSym("tailcall"), "rt_prim_oob_val"},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("w2"), alSym("i64"), []any{alSym("shr"), alSym("rb"), 1}}},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{
															alSym("u>"),
															alSym("rb"),
															[]any{alSym("udiv"), []any{alSym("-"), alSym("rlen"), alSym("roff")}, 3},
														},
														[]any{
															alSym("u>"),
															alSym("rb"),
															[]any{alSym("udiv"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 3},
														},
														[]any{
															alSym("u>"),
															[]any{alSym("+"), []any{alSym("shl"), alSym("rb"), 1}, []any{alSym("shl"), alSym("w2"), 1}},
															[]any{alSym("-"), alSym("dlen"), alSym("doff")},
														},
													},
													[]any{alSym("tailcall"), "rt_prim_oob_val"},
												},
												[]any{
													alSym("set!"),
													alSym("dreq"),
													[]any{alSym("+"), []any{alSym("shl"), alSym("rb"), 1}, []any{alSym("shl"), alSym("w2"), 1}},
												},
												[]any{alSym("set!"), alSym("rreq"), []any{alSym("*"), alSym("rb"), 3}},
												[]any{alSym("set!"), alSym("preq"), []any{alSym("*"), alSym("rb"), 3}},
											},
										},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 0}, []any{alSym("ret"), alSym("dst")}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), alSym("dbase"), alSym("doff")}},
									[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), alSym("rbase"), alSym("roff")}},
									[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), alSym("pbase"), alSym("poff")}},
									[]any{alSym("done"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("dp"), alSym("rp")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("rp"), alSym("dp")}, alSym("dreq")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("rp")}, alSym("rreq")},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("dp"), alSym("pp")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("pp"), alSym("dp")}, alSym("dreq")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("pp")}, alSym("preq")},
										},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{alSym("aarch64"), []any{alSym("progn")}},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
												[]any{
													alSym("let*"),
													[]any{
														[]any{
															alSym("fbm"),
															alSym("i64"),
															[]any{alSym("or"), alSym("flt"), []any{alSym("or"), []any{alSym("shl"), alSym("bpp"), 4}, 512}},
														},
														[]any{
															alSym("hd"),
															alSym("i64"),
															[]any{
																alSym("call"),
																"rt_r5_png_unfilter_hw",
																alSym("fbm"),
																alSym("dp"),
																alSym("rp"),
																alSym("pp"),
																alSym("rb"),
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("hd"), 0},
														[]any{alSym("set!"), alSym("done"), alSym("hd")},
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("flt"), 10}, []any{alSym(">"), alSym("done"), 0}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d2"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym(">"), []any{alSym("+"), alSym("done"), 2}, alSym("rb")},
													[]any{alSym("-"), alSym("rb"), 2},
													alSym("done"),
												},
											},
										},
										[]any{
											alSym("call-void"),
											"rt_w1r5_color_sw",
											alSym("flt"),
											alSym("bpp"),
											alSym("dp"),
											alSym("rp"),
											alSym("pp"),
											alSym("rb"),
											0,
											2,
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("rb")},
											[]any{
												alSym("call-void"),
												"rt_w1r5_color_sw",
												alSym("flt"),
												alSym("bpp"),
												alSym("dp"),
												alSym("rp"),
												alSym("pp"),
												alSym("rb"),
												[]any{alSym("+"), alSym("d2"), 2},
												alSym("rb"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("done"), alSym("rb")},
										[]any{
											alSym("call-void"),
											"rt_w1r5_color_sw",
											alSym("flt"),
											alSym("bpp"),
											alSym("dp"),
											alSym("rp"),
											alSym("pp"),
											alSym("rb"),
											alSym("done"),
											alSym("rb"),
										},
									},
								},
								[]any{alSym("ret"), alSym("dst")},
							},
						},
					},
				},
			},
		},
	}
}

// Zero-copy PNG row unfilter (`flt` 0..6) directly into `mut-bytes` (`prev` may alias non-overlapping row of `dst`).
// local
func xaAirRtW1fMbPngUnfilterRoutine() any {
	return []any{
		alSym("routine"),
		"rt_mut_bytes_png_unfilter",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{alSym("val->i64"), alSym("flt_v")},
						[]any{alSym("val->i64"), alSym("bpp_v")},
					},
					7,
				},
				0,
			},
			[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{alSym("val->i64"), alSym("doff_v")},
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("roff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("poff_v")},
								[]any{alSym("val->i64"), alSym("rb_v")},
							},
						},
					},
					7,
				},
				0,
			},
			[]any{alSym("tailcall"), "rt_prim_oob_val"},
		},
		[]any{
			alSym("let-mv"),
			[]any{[]any{alSym("dbase"), alSym("i64")}, []any{alSym("dlen"), alSym("i64")}},
			[]any{alSym("call"), "rt_mut_bytes_resolve", alSym("dst")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("rbase"), alSym("i64")}, []any{alSym("rlen"), alSym("i64")}},
				[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("raw")},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pbase"), alSym("i64")}, []any{alSym("plen"), alSym("i64")}},
					[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("prev")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("flt"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
							},
							[]any{
								alSym("bpp"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
							},
							[]any{
								alSym("doff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
							},
							[]any{
								alSym("roff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
							},
							[]any{
								alSym("poff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
							},
							[]any{
								alSym("rb"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
							},
							[]any{
								alSym("bpp_ok"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("bpp"), 1},
										[]any{alSym("=="), alSym("bpp"), 2},
										[]any{alSym("=="), alSym("bpp"), 3},
										[]any{alSym("=="), alSym("bpp"), 4},
										[]any{alSym("=="), alSym("bpp"), 6},
										[]any{alSym("=="), alSym("bpp"), 8},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("uprev"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">="), alSym("flt"), 2}, []any{alSym("<="), alSym("flt"), 4}},
									1,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("flt"), 6},
								[]any{alSym("=="), alSym("bpp_ok"), 0},
								[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
								[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
								[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
								[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
								[]any{alSym("u>"), alSym("poff"), alSym("plen")},
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("uprev"), 0},
									[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("plen"), alSym("poff")}},
								},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 0}, []any{alSym("ret"), alSym("dst")}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), alSym("dbase"), alSym("doff")}},
								[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), alSym("rbase"), alSym("roff")}},
								[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), alSym("pbase"), alSym("poff")}},
								[]any{alSym("done"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("uprev"), 0},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("dp"), alSym("pp")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("pp"), alSym("dp")}, alSym("rb")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("pp")}, alSym("rb")},
										},
									},
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("dp"), alSym("rp")},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("dp"), alSym("rp")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("rp"), alSym("dp")}, alSym("rb")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("rp")}, alSym("rb")},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dp"), alSym("rp")},
									[]any{alSym("set!"), alSym("done"), alSym("rb")},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("u<="), []any{alSym("+"), alSym("dp"), alSym("rb")}, alSym("rp")},
											[]any{alSym("u<="), []any{alSym("+"), alSym("rp"), alSym("rb")}, alSym("dp")},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("dp")},
												[]any{alSym("i64->ptr"), alSym("rp")},
												alSym("rb"),
											},
											[]any{alSym("set!"), alSym("done"), alSym("rb")},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("disj"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("u<="), []any{alSym("+"), alSym("dp"), alSym("rb")}, alSym("rp")},
													[]any{alSym("u<="), []any{alSym("+"), alSym("rp"), alSym("rb")}, alSym("dp")},
												},
												4096,
												0,
											},
										},
										[]any{
											alSym("fb"),
											alSym("i64"),
											[]any{
												alSym("or"),
												alSym("flt"),
												[]any{alSym("or"), []any{alSym("shl"), alSym("bpp"), 4}, alSym("disj")},
											},
										},
									},
									[]any{
										alSym("impl"),
										[]any{
											alSym("wasm32"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("hd"),
															alSym("i64"),
															[]any{
																alSym("call"),
																"rt_r5_png_unfilter_hw",
																[]any{alSym("or"), alSym("fb"), 256},
																alSym("dp"),
																alSym("rp"),
																alSym("pp"),
																alSym("rb"),
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("hd"), 0},
														[]any{alSym("set!"), alSym("done"), alSym("hd")},
													},
												},
											},
										},
										[]any{alSym("windows"), []any{alSym("progn")}},
										[]any{
											alSym("aarch64"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("hd"),
															alSym("i64"),
															[]any{
																alSym("call"),
																"rt_r5_png_unfilter_hw",
																[]any{alSym("or"), alSym("fb"), 256},
																alSym("dp"),
																alSym("rp"),
																alSym("pp"),
																alSym("rb"),
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("hd"), 0},
														[]any{alSym("set!"), alSym("done"), alSym("hd")},
													},
												},
											},
										},
										[]any{
											alSym("portable"),
											[]any{
												alSym("let"),
												[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
													[]any{
														alSym("let*"),
														[]any{
															[]any{
																alSym("hm"),
																alSym("i64"),
																[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0}, 2, 1},
															},
															[]any{
																alSym("hd"),
																alSym("i64"),
																[]any{
																	alSym("call"),
																	"rt_r5_png_unfilter_hw",
																	[]any{alSym("or"), alSym("fb"), []any{alSym("shl"), alSym("hm"), 8}},
																	alSym("dp"),
																	alSym("rp"),
																	alSym("pp"),
																	alSym("rb"),
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym(">"), alSym("hd"), 0},
															[]any{alSym("set!"), alSym("done"), alSym("hd")},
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
								[]any{alSym("<"), alSym("done"), alSym("rb")},
								[]any{
									alSym("call-void"),
									"rt_w1r5_png_unfilter_sw",
									alSym("flt"),
									alSym("bpp"),
									alSym("dp"),
									alSym("rp"),
									alSym("pp"),
									alSym("rb"),
									alSym("done"),
								},
							},
							[]any{alSym("ret"), alSym("dst")},
						},
					},
				},
			},
		},
	}
}

// Whole-frame zero-copy strided planar I420 -> RGBA32 (mode 0, VP8 fancy) or RGB24 (mode 1, JPEG fancy) into `mut-bytes`.
// yost = y_off | (y_stride << 30), uost = u_off | (uv_stride << 30), vods = v_off | (dst_stride << 30),
// whm = w | (h << 16) | (mode << 32). Zero sub/pack copies, zero GC alloc, full NEON st4/st3 + AVX2 + SW parity!
// local
func xaAirRtW1fMbYuv420Routine() any {
	return []any{
		alSym("routine"),
		"rt_mut_bytes_yuv420_to_rgba",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("y_v"), alSym("val")},
			[]any{alSym("u_v"), alSym("val")},
			[]any{alSym("v_v"), alSym("val")},
			[]any{alSym("yost_v"), alSym("val")},
			[]any{alSym("uost_v"), alSym("val")},
			[]any{alSym("vods_v"), alSym("val")},
			[]any{alSym("whm_v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{alSym("val->i64"), alSym("doff_v")},
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("yost_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("uost_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("vods_v")},
									[]any{alSym("val->i64"), alSym("whm_v")},
								},
							},
						},
					},
					7,
				},
				0,
			},
			[]any{alSym("tailcall"), "rt_prim_oob_val"},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("doff"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
				},
				[]any{
					alSym("yost"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("yost_v")}, 3},
				},
				[]any{
					alSym("uost"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("uost_v")}, 3},
				},
				[]any{
					alSym("vods"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("vods_v")}, 3},
				},
				[]any{
					alSym("whm"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("whm_v")}, 3},
				},
				[]any{alSym("w"), alSym("i64"), []any{alSym("and"), alSym("whm"), 65535}},
				[]any{
					alSym("h"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("whm"), 16}, 65535},
				},
				[]any{alSym("mode"), alSym("i64"), []any{alSym("shr"), alSym("whm"), 32}},
				[]any{alSym("yoff"), alSym("i64"), []any{alSym("and"), alSym("yost"), 1073741823}},
				[]any{alSym("yst0"), alSym("i64"), []any{alSym("shr"), alSym("yost"), 30}},
				[]any{alSym("uoff"), alSym("i64"), []any{alSym("and"), alSym("uost"), 1073741823}},
				[]any{alSym("uvst0"), alSym("i64"), []any{alSym("shr"), alSym("uost"), 30}},
				[]any{alSym("voff"), alSym("i64"), []any{alSym("and"), alSym("vods"), 1073741823}},
				[]any{alSym("dst_st0"), alSym("i64"), []any{alSym("shr"), alSym("vods"), 30}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("doff"), 0},
					[]any{alSym("<"), alSym("yost"), 0},
					[]any{alSym("<"), alSym("uost"), 0},
					[]any{alSym("<"), alSym("vods"), 0},
					[]any{alSym("<"), alSym("whm"), 0},
					[]any{alSym("u>"), alSym("mode"), 1},
					[]any{alSym("<"), alSym("w"), 1},
					[]any{alSym(">"), alSym("w"), 16384},
					[]any{alSym("<"), alSym("h"), 1},
					[]any{alSym(">"), alSym("h"), 16384},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dbpp"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("mode"), 0}, 4, 3},
					},
					[]any{alSym("cw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("w"), 1}, 1}},
					[]any{alSym("ch"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("h"), 1}, 1}},
					[]any{
						alSym("yst"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("yst0"), 0}, alSym("w"), alSym("yst0")},
					},
					[]any{
						alSym("uvst"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("uvst0"), 0}, alSym("cw"), alSym("uvst0")},
					},
					[]any{
						alSym("dst_st"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dst_st0"), 0},
							[]any{alSym("*"), alSym("w"), alSym("dbpp")},
							alSym("dst_st0"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("yst"), alSym("w")},
						[]any{alSym(">"), alSym("yst"), 65536},
						[]any{alSym("<"), alSym("uvst"), alSym("cw")},
						[]any{alSym(">"), alSym("uvst"), 32768},
						[]any{alSym("<"), alSym("dst_st"), []any{alSym("*"), alSym("w"), alSym("dbpp")}},
						[]any{alSym(">"), alSym("dst_st"), 262144},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("dbase"), alSym("i64")}, []any{alSym("dlen"), alSym("i64")}},
					[]any{alSym("call"), "rt_mut_bytes_resolve", alSym("dst")},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("ybase"), alSym("i64")}, []any{alSym("ylen"), alSym("i64")}},
						[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("y_v")},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("ubase"), alSym("i64")}, []any{alSym("ulen"), alSym("i64")}},
							[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("u_v")},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("vbase"), alSym("i64")}, []any{alSym("vlen"), alSym("i64")}},
								[]any{alSym("call"), "rt_mut_bytes_src_resolve", alSym("v_v")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("dreq"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{alSym("*"), []any{alSym("-"), alSym("h"), 1}, alSym("dst_st")},
												[]any{alSym("*"), alSym("w"), alSym("dbpp")},
											},
										},
										[]any{
											alSym("yreq"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("*"), []any{alSym("-"), alSym("h"), 1}, alSym("yst")}, alSym("w")},
										},
										[]any{
											alSym("uvreq"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{alSym("*"), []any{alSym("-"), alSym("ch"), 1}, alSym("uvst")},
												alSym("cw"),
											},
										},
										[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), alSym("dbase"), alSym("doff")}},
										[]any{alSym("yp"), alSym("i64"), []any{alSym("+"), alSym("ybase"), alSym("yoff")}},
										[]any{alSym("up"), alSym("i64"), []any{alSym("+"), alSym("ubase"), alSym("uoff")}},
										[]any{alSym("vp"), alSym("i64"), []any{alSym("+"), alSym("vbase"), alSym("voff")}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
											[]any{alSym("u>"), alSym("dreq"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
											[]any{alSym("u>"), alSym("yoff"), alSym("ylen")},
											[]any{alSym("u>"), alSym("yreq"), []any{alSym("-"), alSym("ylen"), alSym("yoff")}},
											[]any{alSym("u>"), alSym("uoff"), alSym("ulen")},
											[]any{alSym("u>"), alSym("uvreq"), []any{alSym("-"), alSym("ulen"), alSym("uoff")}},
											[]any{alSym("u>"), alSym("voff"), alSym("vlen")},
											[]any{alSym("u>"), alSym("uvreq"), []any{alSym("-"), alSym("vlen"), alSym("voff")}},
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("dp"), alSym("yp")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("yp"), alSym("dp")}, alSym("dreq")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("yp")}, alSym("yreq")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("dp"), alSym("up")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("up"), alSym("dp")}, alSym("dreq")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("up")}, alSym("uvreq")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("dp"), alSym("vp")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("vp"), alSym("dp")}, alSym("dreq")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("dp"), alSym("vp")}, alSym("uvreq")},
											},
										},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("ptrs"), alSym("ptr"), []any{alSym("alloca"), 32}},
											[]any{alSym("use_hw"), alSym("i64"), 0},
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("mode"), 0},
													[]any{alSym("or"), 10, []any{alSym("or"), []any{alSym("shl"), 14, 4}, 512}},
													[]any{alSym("or"), 10, []any{alSym("or"), []any{alSym("shl"), 12, 4}, 512}},
												},
											},
											[]any{alSym("r"), alSym("i64"), 0},
										},
										[]any{
											alSym("impl"),
											[]any{alSym("wasm32"), []any{alSym("progn")}},
											[]any{alSym("windows"), []any{alSym("progn")}},
											[]any{
												alSym("aarch64"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
													[]any{alSym("set!"), alSym("use_hw"), 1},
												},
											},
											[]any{
												alSym("portable"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
													[]any{alSym("set!"), alSym("use_hw"), 1},
												},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("r"), alSym("h")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("cy"), alSym("i64"), []any{alSym("shr"), alSym("r"), 1}},
													[]any{
														alSym("cy1"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("and"), alSym("r"), 1}, 0},
															[]any{alSym("if"), []any{alSym(">"), alSym("cy"), 0}, []any{alSym("-"), alSym("cy"), 1}, 0},
															[]any{
																alSym("if"),
																[]any{alSym("<"), []any{alSym("+"), alSym("cy"), 1}, alSym("ch")},
																[]any{alSym("+"), alSym("cy"), 1},
																alSym("cy"),
															},
														},
													},
													[]any{
														alSym("dp_r"),
														alSym("i64"),
														[]any{alSym("+"), alSym("dp"), []any{alSym("*"), alSym("r"), alSym("dst_st")}},
													},
													[]any{
														alSym("yp_r"),
														alSym("i64"),
														[]any{alSym("+"), alSym("yp"), []any{alSym("*"), alSym("r"), alSym("yst")}},
													},
													[]any{
														alSym("u0p"),
														alSym("i64"),
														[]any{alSym("+"), alSym("up"), []any{alSym("*"), alSym("cy"), alSym("uvst")}},
													},
													[]any{
														alSym("u1p"),
														alSym("i64"),
														[]any{alSym("+"), alSym("up"), []any{alSym("*"), alSym("cy1"), alSym("uvst")}},
													},
													[]any{
														alSym("v0p"),
														alSym("i64"),
														[]any{alSym("+"), alSym("vp"), []any{alSym("*"), alSym("cy"), alSym("uvst")}},
													},
													[]any{
														alSym("v1p"),
														alSym("i64"),
														[]any{alSym("+"), alSym("vp"), []any{alSym("*"), alSym("cy1"), alSym("uvst")}},
													},
													[]any{alSym("done"), alSym("i64"), 0},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("use_hw"), 1},
													[]any{
														alSym("progn"),
														[]any{alSym("store"), alSym("i64"), alSym("ptrs"), 0, alSym("u0p")},
														[]any{alSym("store"), alSym("i64"), alSym("ptrs"), 8, alSym("u1p")},
														[]any{alSym("store"), alSym("i64"), alSym("ptrs"), 16, alSym("v0p")},
														[]any{alSym("store"), alSym("i64"), alSym("ptrs"), 24, alSym("v1p")},
														[]any{
															alSym("impl"),
															[]any{alSym("wasm32"), []any{alSym("progn")}},
															[]any{alSym("windows"), []any{alSym("progn")}},
															[]any{
																alSym("aarch64"),
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{
																			alSym("hd"),
																			alSym("i64"),
																			[]any{
																				alSym("call"),
																				"rt_r5_color_hw",
																				alSym("fbm"),
																				alSym("dp_r"),
																				alSym("yp_r"),
																				[]any{alSym("ptr->i64"), alSym("ptrs")},
																				alSym("w"),
																			},
																		},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym(">"), alSym("hd"), 0},
																		[]any{alSym("set!"), alSym("done"), alSym("hd")},
																	},
																},
															},
															[]any{
																alSym("portable"),
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{
																			alSym("hd"),
																			alSym("i64"),
																			[]any{
																				alSym("call"),
																				"rt_r5_png_unfilter_hw",
																				alSym("fbm"),
																				alSym("dp_r"),
																				alSym("yp_r"),
																				[]any{alSym("ptr->i64"), alSym("ptrs")},
																				alSym("w"),
																			},
																		},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym(">"), alSym("hd"), 0},
																		[]any{alSym("set!"), alSym("done"), alSym("hd")},
																	},
																},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">"), alSym("done"), 0},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("d2"),
																alSym("i64"),
																[]any{
																	alSym("if"),
																	[]any{alSym(">"), []any{alSym("+"), alSym("done"), 2}, alSym("w")},
																	[]any{alSym("-"), alSym("w"), 2},
																	alSym("done"),
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("mode"), 0},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("call-void"),
																	"rt_w1r5_vp8_fancy_dir_sw",
																	alSym("dp_r"),
																	alSym("yp_r"),
																	alSym("u0p"),
																	alSym("u1p"),
																	alSym("v0p"),
																	alSym("v1p"),
																	alSym("w"),
																	0,
																	2,
																	0,
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("w")},
																	[]any{
																		alSym("call-void"),
																		"rt_w1r5_vp8_fancy_dir_sw",
																		alSym("dp_r"),
																		alSym("yp_r"),
																		alSym("u0p"),
																		alSym("u1p"),
																		alSym("v0p"),
																		alSym("v1p"),
																		alSym("w"),
																		[]any{alSym("+"), alSym("d2"), 2},
																		alSym("w"),
																		0,
																	},
																},
															},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("call-void"),
																	"rt_w1r5_color420_dir_sw",
																	alSym("dp_r"),
																	alSym("yp_r"),
																	alSym("u0p"),
																	alSym("u1p"),
																	alSym("v0p"),
																	alSym("v1p"),
																	alSym("w"),
																	0,
																	2,
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("w")},
																	[]any{
																		alSym("call-void"),
																		"rt_w1r5_color420_dir_sw",
																		alSym("dp_r"),
																		alSym("yp_r"),
																		alSym("u0p"),
																		alSym("u1p"),
																		alSym("v0p"),
																		alSym("v1p"),
																		alSym("w"),
																		[]any{alSym("+"), alSym("d2"), 2},
																		alSym("w"),
																	},
																},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("mode"), 0},
														[]any{
															alSym("call-void"),
															"rt_w1r5_vp8_fancy_dir_sw",
															alSym("dp_r"),
															alSym("yp_r"),
															alSym("u0p"),
															alSym("u1p"),
															alSym("v0p"),
															alSym("v1p"),
															alSym("w"),
															0,
															alSym("w"),
															0,
														},
														[]any{
															alSym("call-void"),
															"rt_w1r5_color420_dir_sw",
															alSym("dp_r"),
															alSym("yp_r"),
															alSym("u0p"),
															alSym("u1p"),
															alSym("v0p"),
															alSym("v1p"),
															alSym("w"),
															0,
															alSym("w"),
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
										},
										[]any{alSym("ret"), alSym("dst")},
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

// Assembles all fd I/O, CRC32C, IEEE CRC-32, Adler-32, u8-vec word/copy/fill, and R4 byte-lane routines into one flat list.
func xaAirRtW1fRoutines() any {
	return append(
		[]any{
			xaAirRtW1fOpenFlagsRoutine(),
			xaAirRtW1fFdOpenRoutine(),
			xaAirRtW1fFdCloseRoutine(),
			xaAirRtW1fFdSizeRoutine(),
			xaAirRtW1fFdPreadRoutine(),
			xaAirRtW1fFdPwriteRoutine(),
			xaAirRtW1fFdWriteAppendRoutine(),
			xaAirRtW1fFdPreadU8Routine(),
			xaAirRtW1fFdPwriteU8Routine(),
			xaAirRtW1fFdFdatasyncRoutine(),
			xaAirRtW1fFdFtruncateRoutine(),
			xaAirRtW1fFdFsyncDirRoutine(),
			xaAirRtW1fFdFlockRoutine(),
			xaAirRtW1fFallocateRoutine(),
			xaAirRtW1fFdFallocateRoutine(),
			xaAirRtW1fFdFallocateKeepRoutine(),
			xaAirRtW1fCrc32cSwRoutine(),
			xaAirRtW1fCrc32cRawRoutine(),
			xaAirRtW1fCrc32cU8VecRoutine(),
			xaAirRtW1fCrc32cStrRoutine(),
			xaAirRtW1fMediaHwProbeRoutine(),
			xaAirRtW1fCrc32IeeeHwRoutine(),
			xaAirRtW1fAdler32HwRoutine(),
			xaAirRtW1fMediaHwFlagsRoutine(),
			xaAirRtW1fCrc32IeeeSwRoutine(),
			xaAirRtW1fCrc32IeeeRawSlowRoutine(),
			xaAirRtW1fCrc32IeeeRawRoutine(),
			xaAirRtW1fCrc32IeeeSbRoutine(),
			xaAirRtW1fCrc32IeeeU8VecRoutine(),
			xaAirRtW1fCrc32IeeeStrRoutine(),
			xaAirRtW1fAdler32SwRoutine(),
			xaAirRtW1fAdler32RawRoutine(),
			xaAirRtW1fAdler32UpdateRoutine(),
			xaAirRtW1fAdler32CombineRoutine(),
			xaAirRtW1fU8VecU16AtRoutine(),
			xaAirRtW1fU8VecU32AtRoutine(),
			xaAirRtW1fU8VecU56AtRoutine(),
			xaAirRtW1fU8SetWordRoutine(),
			xaAirRtW1fU8VecSetU16Routine(),
			xaAirRtW1fFbipU8VecSetU16Routine(),
			xaAirRtW1fU8VecSetU32Routine(),
			xaAirRtW1fFbipU8VecSetU32Routine(),
			xaAirRtW1fU8VecSetU56Routine(),
			xaAirRtW1fFbipU8VecSetU56Routine(),
			xaAirRtW1fU8CopyAvxRoutine(),
			xaAirRtW1fU8CopyAvxRetRoutine(),
			xaAirRtW1fU8CopyShortRoutine(),
			xaAirRtW1fBlit2dRowsAvxRoutine(),
			xaAirRtW1fU8FillAvxRoutine(),
			xaAirRtW1fU8CopyOverlapRoutine(),
			xaAirRtW1fU8CopySlowRoutine(),
			xaAirRtW1fU8VecCopyRoutine(),
			xaAirRtW1fFbipU8VecCopyRoutine(),
			xaAirRtW1fU8FillRoutine(),
			xaAirRtW1fU8VecFillRoutine(),
			xaAirRtW1fFbipU8VecFillRoutine(),
			xaAirRtW1fU8EqRangeSbRoutine(),
			xaAirRtW1fU8VecEqRangeRoutine(),
			xaAirRtW1fCloneU8vRoutine(),
			xaAirRtW1fCloneI32vRoutine(),
			xaAirRtW1fU8ByteOpSwRoutine(),
			xaAirRtW1fU8ByteOpRoutine(),
			xaAirRtW1fU8Lut256Routine(),
			xaAirRtW1fU8Swizzle4SwRoutine(),
			xaAirRtW1fU8Swizzle4Routine(),
			xaAirRtW1fMbSwizzle4Routine(),
			xaAirRtW1fMbVp8FancyRoutine(),
			xaAirRtW1fMbStrip420Routine(),
			xaAirRtW1fMbColorConvRoutine(),
			xaAirRtW1fMbPngUnfilterRoutine(),
			xaAirRtW1fMbYuv420Routine(),
			xaAirRtW1fU8DeinterleaveRoutine(),
			xaAirRtW1fU8InterleaveRoutine(),
			xaAirRtW1fU8MaccSwRoutine(),
			xaAirRtW1fU8MaccLaneChkRoutine(),
			xaAirRtW1fU8MaccRoutine(),
			xaAirRtW1fResampleHSwRoutine(),
			xaAirRtW1fResampleHChkRoutine(),
			xaAirRtW1fResampleHRoutine(),
			xaAirRtW1fResampleV16SwRoutine(),
			xaAirRtW1fResampleV16ChkRoutine(),
			xaAirRtW1fResampleV16Routine(),
		},
		append(
			xaAirRtW1fR4HwStubs(),
			append(xaAirRtW1fU8InterleaveSwRoutines(), append(xaAirRtW1fR4Entries(), xaAirRtW1r5Routines())),
		),
	)
}

