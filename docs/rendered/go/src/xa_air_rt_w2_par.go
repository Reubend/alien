// [Alien pure view (go) | 47 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Stage-0 tail-recursive list append preserving element order without stack growth.
func xaAirRtW2pAppend(xs any, ys any) any {
	return xaObjWasmBs(reverse(xs), ys)
}

// Tail-recursively folds a list of routine groups into a single reversed accumulator.
func xaAirRtW2pConcatRev(groups any, acc any) any {
	if (groups == nil) {
		return acc
	} else {
		return xaAirRtW2pConcatRev(alTail(groups), xaObjWasmBs(alHead(groups), acc))
	}
}

// Flattens Wave 2 Parallel routine-group lists in declaration order.
func xaAirRtW2pConcat(groups any) any {
	return reverse(xaAirRtW2pConcatRev(groups, nil))
}

// Builds the 256-byte ASCII lowercase map rt_intern_buf_ptr folds 1..4-byte names through (A-Z -> a-z, every
// other byte unchanged, matching rt_w2p_copy_lower) in reverse countdown order.
func xaAirRtW2pLc256Rev(i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaAirRtW2pLc256Rev(
			(i - 1),
			alCons(func() any { if ((i < 65) || (i > 90)) { return i }; return (i + 32) }(), acc),
		)
	}
}

// Appends 8 little-endian mask bytes for one entry of rt_d_w2p_mask8 (low k bytes 255, high 8-k bytes 0).
func xaAirRtW2pMask8EntryRev(k any, b any, acc any) any {
	if (b < 0) {
		return acc
	} else {
		return xaAirRtW2pMask8EntryRev(
			k,
			(b - 1),
			alCons(func() any { if (b < k) { return 255 }; return 0 }(), acc),
		)
	}
}

// Builds the 64-byte little-endian u64 mask table rt_d_w2p_mask8[0..7] = (1 << (8*k)) - 1 for branchless 1..7B loads.
func xaAirRtW2pMask8Rev(k any, acc any) any {
	if (k < 0) {
		return acc
	} else {
		return xaAirRtW2pMask8Rev((k - 1), xaAirRtW2pMask8EntryRev(k, 7, acc))
	}
}

// Public export returning Wave 2 Parallel static (data ...) forms: actor/future/network errors,
// monitor/result symbols, ALNODE02 handshake tags, /proc or /sys paths, and the symbol-interning lowercase/mask maps.
func xaAirRtW2pData() any {
	return alCons([]any{alSym("data"), "rt_d_w2p_lc256", "raw", xaAirRtW2pLc256Rev(255, nil)}, alCons([]any{alSym("data"), "rt_d_w2p_mask8", "raw", xaAirRtW2pMask8Rev(7, nil)}, []any{
		[]any{alSym("data"), "rt_d_w2p_msg_not_pid", "string", "Expected pid\n"},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_pid_rng",
			"string",
			"make-pid expects node and local ids in 0..4294967295\n",
		},
		[]any{alSym("data"), "rt_d_w2p_msg_not_fut", "string", "Expected future\n"},
		[]any{alSym("data"), "rt_d_w2p_msg_msg_err", "string", "Message encoding/decoding error"},
		[]any{alSym("data"), "rt_d_w2p_msg_unser", "string", "Unserializable message value\n"},
		[]any{alSym("data"), "rt_d_w2p_msg_clone_err", "string", "Thread spawn/pool error"},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_jit_spawn",
			"string",
			"spawn is not allowed inside xa-jit-call",
		},
		[]any{alSym("data"), "rt_d_w2p_spawn_list", "string", "spawn: expected proper list, got "},
		[]any{alSym("data"), "rt_d_w2p_msg_net_err", "string", "Actor network error"},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_sb_fut",
			"string",
			"Cannot force pending future inside sandbox",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_cookie",
			"string",
			"node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_bind",
			"string",
			"ALIEN_NODE_BIND must be a dotted-quad IPv4 address (node-listen binds 127.0.0.1 by default)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_nc_cap",
			"string",
			"node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_nc_to",
			"string",
			"node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_nc_sh",
			"string",
			"node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_nc_rst",
			"string",
			"node-connect: network error while reading the listener's handshake greeting (connection reset)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_auth",
			"string",
			"node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, not an Alien node, or handshake timeout)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_id0",
			"string",
			"node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_xfer_big",
			"string",
			"Task value too large to transfer between threads (over 512 MiB)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_xfer_cell",
			"string",
			"Task value holds a mutable cell and cannot be transferred between threads\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_xfer_bad",
			"string",
			"Task value has a corrupt object header\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_eb_escape",
			"string",
			"ext-bytes: cannot escape thread-local host-mapped view\n",
		},
		[]any{
			alSym("data"),
			"rt_d_w2p_msg_intern_heap",
			"string",
			"rt_intern_buf: on-heap buffer > 512 bytes",
		},
		[]any{alSym("data"), "rt_d_w2p_sym_ok", "string", "ok"},
		[]any{alSym("data"), "rt_d_w2p_sym_err", "string", "err"},
		[]any{alSym("data"), "rt_d_w2p_sym_down", "string", "down"},
		[]any{alSym("data"), "rt_d_w2p_sym_normal", "string", "normal"},
		[]any{alSym("data"), "rt_d_w2p_sym_error", "string", "error"},
		[]any{alSym("data"), "rt_d_w2p_sym_noproc", "string", "noproc"},
		[]any{alSym("data"), "rt_d_w2p_nsec_magic", "raw", []any{65, 76, 78, 79, 68, 69, 48, 50}},
		[]any{alSym("data"), "rt_d_w2p_nsec_lbl_c", "raw", []any{65, 76, 78, 79, 68, 69, 45, 67}},
		[]any{alSym("data"), "rt_d_w2p_nsec_lbl_s", "raw", []any{65, 76, 78, 79, 68, 69, 45, 83}},
		[]any{alSym("data"), "rt_d_w2p_env_cookie", "raw", "ALIEN_NODE_COOKIE="},
		[]any{alSym("data"), "rt_d_w2p_env_bind", "raw", "ALIEN_NODE_BIND="},
		[]any{alSym("data"), "rt_d_w2p_env_max_workers", "raw", "ALIEN_POOL_MAX_WORKERS="},
		[]any{alSym("data"), "rt_d_w2p_thread_status", "raw", "/proc/thread-self/status"},
		[]any{alSym("data"), "rt_d_w2p_cpu_online", "raw", "/sys/devices/system/cpu/online"},
		[]any{alSym("data"), "rt_d_w2p_proc_task", "raw", "/proc/self/task/"},
		[]any{alSym("data"), "rt_d_w2p_localhost", "raw", "localhost"},
	}))
}

// Alien-S let* bindings for t = w & 0x7f.. and out = the i64 variable w with every ASCII A-Z byte lane folded to
// a-z: the lane test ((t + 0x3f..) ^ (t + 0x25..)) & ~(w | 0x7f..) is branch-free and exact for all 256 byte
// values (lanes >= 0x80 never fold), matching rt_w2p_copy_lower and rt_d_w2p_lc256.
func xaAirRtW2pLcBinds(w any, tv any, out any) any {
	return []any{
		[]any{tv, alSym("i64"), []any{alSym("and"), w, 9187201950435737471}},
		[]any{
			out,
			alSym("i64"),
			[]any{
				alSym("or"),
				w,
				[]any{
					alSym("shr"),
					[]any{
						alSym("and"),
						[]any{
							alSym("xor"),
							[]any{alSym("+"), tv, 4557430888798830399},
							[]any{alSym("+"), tv, 2676586395008836901},
						},
						[]any{alSym("xor"), []any{alSym("or"), w, 9187201950435737471}, -1},
					},
					2,
				},
			},
		},
	}
}

// Alien-S let* bindings of the 2..4-byte class word lw: without fold, raw little-endian bytes (using a masked i32
// load for k=3 when str-safe guarantees an Alien string with NUL terminator); with fold, SWAR-lowercased in place.
func xaAirRtW2pClsBinds(fold any, strSafe any, k any) any {
	rawExpr := func() any {
		if (k == 2) {
			return []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("bp"), 0}}
		} else if (k == 3) {
			if alTruthy(strSafe) {
				return []any{
					alSym("and"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}},
					16777215,
				}
			} else {
				return []any{
					alSym("or"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("bp"), 0}},
					[]any{
						alSym("shl"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("bp"), 2}},
						16,
					},
				}
			}
		} else {
			return []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}}
		}
	}()
	if alTruthy(fold) {
		return alCons([]any{alSym("w"), alSym("i64"), rawExpr}, xaAirRtW2pLcBinds(alSym("w"), alSym("t1"), alSym("lw")))
	} else {
		return []any{[]any{alSym("lw"), alSym("i64"), rawExpr}}
	}
}

// Alien-S statements probing the symbol table with hash h bound by the enclosing let*: load the bucket head (plain
// indexed load on x86-64, whose loads already have acquire order; load-acq elsewhere), filter each node by its
// inline 64-bit hash [cur+16] == h before chasing nvp = [cur+8] (eliminating name-string cache misses on collisions).
// When `peel` is non-nil (hot raw paths), peel the head node so first-hit lookups fall straight through.
func xaAirRtW2pSymProbeOpt(peel any, match any, miss any) any {
	probe := []any{
		alSym("if"),
		[]any{
			alSym("=="),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
			alSym("h"),
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("nvp"),
					alSym("ptr"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
					},
				},
			},
			[]any{
				alSym("if"),
				match,
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 3}}},
			},
		},
	}
	next := []any{
		alSym("set!"),
		alSym("cur"),
		[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
	}
	return []any{
		[]any{
			alSym("impl"),
			[]any{
				alSym("x86-64"),
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{
						alSym("loadx"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
								0,
							},
						},
						[]any{alSym("and"), alSym("h"), 16383},
						8,
						0,
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
								},
								[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 16383}, 3},
							},
						},
						0,
					},
				},
			},
		},
		func() any {
			if alTruthy(peel) {
				return []any{
					alSym("if"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("progn"),
						probe,
						next,
						[]any{alSym("while"), []any{alSym("!="), alSym("cur"), 0}, probe, next},
					},
				}
			} else {
				return []any{alSym("while"), []any{alSym("!="), alSym("cur"), 0}, probe, next}
			}
		}(),
		miss,
	}
}

// Default hot symbol-table probe with peeled head node.
func xaAirRtW2pSymProbe(match any, miss any) any {
	return xaAirRtW2pSymProbeOpt(true, match, miss)
}

// Alien-S let* bindings computing `out` = non-zero iff any byte lane of qword `w` is an ASCII uppercase letter A-Z.
func xaAirRtW2pUpBinds(w any, tv any, out any) any {
	return []any{
		[]any{tv, alSym("i64"), []any{alSym("and"), w, 9187201950435737471}},
		[]any{
			out,
			alSym("i64"),
			[]any{
				alSym("and"),
				[]any{
					alSym("xor"),
					[]any{alSym("+"), tv, 4557430888798830399},
					[]any{alSym("+"), tv, 2676586395008836901},
				},
				[]any{alSym("xor"), []any{alSym("or"), w, 9187201950435737471}, -1},
			},
		},
	}
}

// Miss statement of a class lookup: case-folding lookups insert directly through rt_intern_buf_miss; raw lookups
// tailcall compact cold helpers (rt_w2p_short_miss / rt_w2p_long_miss) that check ASCII A-Z once instead of
// duplicating SWAR uppercase checks into every length arm, keeping hot lookup routines compact for I-cache and ELF diet.
func xaAirRtW2pClsMiss(fold any, nlen any, twin any, upKind any) any {
	ins := []any{
		alSym("tailcall"),
		"rt_intern_buf_miss",
		[]any{alSym("ptr->i64"), alSym("bp")},
		nlen,
		[]any{alSym("and"), alSym("h"), 16383},
		alSym("h"),
	}
	retry := []any{alSym("tailcall"), twin, []any{alSym("ptr->i64"), alSym("bp")}, alSym("n")}
	if alTruthy(fold) {
		return ins
	} else if alEqual(upKind, alSym("byte")) {
		return []any{alSym("if"), []any{alSym("u<"), []any{alSym("-"), alSym("lw"), 65}, 26}, retry, ins}
	} else if alEqual(upKind, alSym("w1")) {
		return []any{
			alSym("tailcall"),
			"rt_w2p_short_miss",
			[]any{alSym("ptr->i64"), alSym("bp")},
			nlen,
			alSym("lw"),
			alSym("h"),
		}
	} else if alEqual(upKind, alSym("w2")) {
		return []any{
			alSym("tailcall"),
			"rt_w2p_long_miss",
			[]any{alSym("ptr->i64"), alSym("bp")},
			alSym("n"),
			alSym("lw"),
			alSym("b"),
			alSym("h"),
		}
	} else {
		return retry
	}
}

// One 1-imul keyed bijective lookup for 0..4B classes (where input fits in 32 bits and multiplier y is independent
// of input bytes, so m = (x_expr ^ seed) * (y_expr | 1), h = m ^ (m >> 32) achieves full SAC avalanche across all
// bucket/HAMT bits without 128-bit mul/umulh), then probes the bucket for `match` or runs `miss`.
func xaAirRtW2pSymLookupShort(peel any, binds any, xExpr any, yExpr any, match any, miss any) any {
	return alCons(alSym("let*"), alCons(xaAirRtW2pAppend(
		binds,
		[]any{
			[]any{
				alSym("seed"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
					0,
				},
			},
			[]any{
				alSym("hm"),
				alSym("i64"),
				[]any{alSym("*"), []any{alSym("xor"), xExpr, alSym("seed")}, []any{alSym("or"), yExpr, 1}},
			},
			[]any{
				alSym("h"),
				alSym("i64"),
				[]any{alSym("xor"), alSym("hm"), []any{alSym("shr"), alSym("hm"), 32}},
			},
			[]any{alSym("cur"), alSym("i64"), 0},
		},
	), xaAirRtW2pSymProbeOpt(peel, match, miss)))
}

// One 128-bit wymix lookup for 5..16B names (64-bit packed inputs needing full 128-bit product mixing):
// m = wymix(lw ^ seed, y), h = m ^ (m >> 32), then probes the bucket for `match` or runs `miss`.
func xaAirRtW2pSymLookup(peel any, binds any, y any, match any, miss any) any {
	return alCons(alSym("let*"), alCons(xaAirRtW2pAppend(
		binds,
		[]any{
			[]any{
				alSym("seed"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
					0,
				},
			},
			[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("lw"), alSym("seed")}},
			[]any{alSym("y"), alSym("i64"), y},
			[]any{
				alSym("hm"),
				alSym("i64"),
				[]any{
					alSym("xor"),
					[]any{alSym("*"), alSym("x"), alSym("y")},
					[]any{alSym("umulh"), alSym("x"), alSym("y")},
				},
			},
			[]any{
				alSym("h"),
				alSym("i64"),
				[]any{alSym("xor"), alSym("hm"), []any{alSym("shr"), alSym("hm"), 32}},
			},
			[]any{alSym("cur"), alSym("i64"), 0},
		},
	), xaAirRtW2pSymProbeOpt(peel, match, miss)))
}

// Match test of the 1..4-byte classes: the stored name has length nlen and its word `sword` equals lw.
func xaAirRtW2pSymMatch(nlen any, sword any) any {
	return []any{
		alSym("and"),
		[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, nlen},
		[]any{alSym("=="), sword, alSym("lw")},
	}
}

// Alien-S dispatch over length classes 0..7 for bp and n < 8 (when long-opt is non-nil, n >= 8 branches to long-opt).
// 0..4B hashes lw with 1-imul keyed mix; 5..7B packs the overlapping u32 halves into 64-bit lw and hashes with
// 128-bit wymix(lw ^ seed, seed + K + n) for unbiased SAC across all bits; fold=t SWAR-lowercases first.
func xaAirRtW2pInternShortClasses(fold any, strSafe any, longOpt any) any {
	peel := alAnd((!alTruthy(fold)), func() any { return strSafe })
	cls47 := []any{
		alSym("if"),
		[]any{alSym("=="), alSym("n"), 4},
		xaAirRtW2pSymLookupShort(
			peel,
			xaAirRtW2pClsBinds(fold, strSafe, 4),
			alSym("lw"),
			[]any{alSym("+"), alSym("seed"), 2135587865},
			xaAirRtW2pSymMatch(
				4,
				[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("nvp"), 14}},
			),
			xaAirRtW2pClsMiss(fold, 4, "rt_w2p_intern_fold", alSym("w1")),
		),
		xaAirRtW2pSymLookup(
			peel,
			func() any {
				if alTruthy(fold) {
					return alCons([]any{
						alSym("w0"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}},
							[]any{
								alSym("shl"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -4},
								},
								32,
							},
						},
					}, xaAirRtW2pLcBinds(alSym("w0"), alSym("t1"), alSym("lw")))
				} else {
					return []any{
						[]any{
							alSym("lw"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}},
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -4},
									},
									32,
								},
							},
						},
					}
				}
			}(),
			[]any{alSym("+"), []any{alSym("+"), alSym("seed"), alSym("n")}, 2135587861},
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, alSym("n")},
				[]any{
					alSym("=="),
					[]any{
						alSym("or"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("nvp"), 14}},
						[]any{
							alSym("shl"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, 10},
							},
							32,
						},
					},
					alSym("lw"),
				},
			},
			xaAirRtW2pClsMiss(fold, alSym("n"), "rt_w2p_intern_fold", alSym("w1")),
		),
	}
	return []any{
		alSym("if"),
		[]any{alSym("u<"), alSym("n"), 4},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("n"), 3},
			xaAirRtW2pSymLookupShort(
				peel,
				xaAirRtW2pClsBinds(fold, strSafe, 3),
				alSym("lw"),
				[]any{alSym("+"), alSym("seed"), 2135587864},
				xaAirRtW2pSymMatch(
					3,
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("nvp"), 14}},
				),
				xaAirRtW2pClsMiss(fold, 3, "rt_w2p_intern_fold", alSym("w1")),
			),
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("n"), 2},
				xaAirRtW2pSymLookupShort(
					peel,
					xaAirRtW2pClsBinds(fold, strSafe, 2),
					alSym("lw"),
					[]any{alSym("+"), alSym("seed"), 2135587863},
					xaAirRtW2pSymMatch(
						2,
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("nvp"), 14}},
							65535,
						},
					),
					xaAirRtW2pClsMiss(fold, 2, "rt_w2p_intern_fold", alSym("w1")),
				),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("tailcall"), "rt_w2p_intern_empty", []any{alSym("ptr->i64"), alSym("bp")}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lw"),
								alSym("i64"),
								func() any {
									if alTruthy(fold) {
										return []any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("loadx"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2p_lc256"}}},
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("bp"), 0}},
												1,
												0,
											},
										}
									} else {
										return []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("bp"), 0}}
									}
								}(),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("lw"), 116},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tv"), alSym("i64"), []any{alSym("val->i64"), []any{alSym("true")}}}},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("tv"), 0}, []any{alSym("!="), alSym("tv"), 7}},
									[]any{alSym("ret"), []any{alSym("i64->val"), alSym("tv")}},
								},
							},
						},
						xaAirRtW2pSymLookupShort(
							peel,
							nil,
							alSym("lw"),
							[]any{alSym("+"), alSym("seed"), 2135587862},
							xaAirRtW2pSymMatch(
								1,
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("nvp"), 14}},
							),
							xaAirRtW2pClsMiss(fold, 1, "rt_w2p_intern_fold", alSym("byte")),
						),
					},
				},
			},
		},
		func() any { if (longOpt == nil) { return cls47 }; return []any{alSym("if"), []any{alSym("u>="), alSym("n"), 8}, longOpt, cls47} }(),
	}
}

// rt_w2p_intern_ptr_core (fold nil), the lock-free bucket-table lookup behind arbitrary-buffer interning, and its
// case-folding twin rt_w2p_intern_fold (fold t): n >= 8 routes to rt_intern_buf_long / rt_w2p_intern_long_fold.
func xaAirRtW2pInternPtrRoutine(fold any) any {
	return []any{
		alSym("routine"),
		func() any { if alTruthy(fold) { return "rt_w2p_intern_fold" }; return "rt_w2p_intern_ptr_core" }(),
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}}},
			xaAirRtW2pInternShortClasses(
				fold,
				nil,
				[]any{
					alSym("tailcall"),
					func() any { if alTruthy(fold) { return "rt_w2p_intern_long_fold" }; return "rt_intern_buf_long" }(),
					[]any{alSym("ptr->i64"), alSym("bp")},
					alSym("n"),
				},
			),
		},
	}
}

// rt_w2p_intern_str_short: compact frameless 2-arg n < 8 bucket-table lookup for known Alien string buffers
// (miss path of rt_str_range_to_sym); omits n >= 8 and uses a masked 32-bit load for n == 3.
func xaAirRtW2pInternStrShortRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w2p_intern_str_short",
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}}},
			xaAirRtW2pInternShortClasses(nil, true, nil),
		},
	}
}

// rt_str_range_to_sym, the fused (sym (slice s i j)) entry (overrides W1): frameless tag/bounds checks and
// zero-taken-jump fall-through direct-mapped 1..7B cache hit (TC+81920, 1024x16B); 8..512B tailcalls
// rt_intern_buf_long (probing C2 8..16B at TC+98304 and C3 17..32B at TC+106496).
func xaAirRtW2pSrsymRoutine() any {
	return []any{
		alSym("routine"),
		"rt_str_range_to_sym",
		[]any{
			[]any{alSym("s"), alSym("val")},
			[]any{alSym("i"), alSym("val")},
			[]any{alSym("j"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("p"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}},
				[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("i")}},
				[]any{alSym("wj"), alSym("i64"), []any{alSym("val->i64"), alSym("j")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("or"), alSym("p"), []any{alSym("or"), alSym("wi"), alSym("wj")}},
						7,
					},
					0,
				},
				[]any{
					alSym("tailcall"),
					"rt_w2p_srsym_slow",
					[]any{alSym("i64->val"), []any{alSym("-"), alSym("p"), 14}},
					[]any{alSym("i64->val"), alSym("wi")},
					[]any{alSym("i64->val"), alSym("wj")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, -8},
					},
					[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
					[]any{alSym("sj"), alSym("i64"), []any{alSym("sar"), alSym("wj"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("si"), alSym("sj")},
						[]any{alSym("u>"), alSym("sj"), alSym("slen")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w2p_srsym_slow",
						[]any{alSym("i64->val"), []any{alSym("-"), alSym("p"), 14}},
						[]any{alSym("i64->val"), alSym("wi")},
						[]any{alSym("i64->val"), alSym("wj")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("n"), alSym("i64"), []any{alSym("-"), alSym("sj"), alSym("si")}},
						[]any{alSym("buf"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("si")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), []any{alSym("-"), alSym("n"), 1}, 7},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("u<="), []any{alSym("-"), alSym("n"), 8}, 504},
								[]any{alSym("tailcall"), "rt_intern_buf_long", alSym("buf"), alSym("n")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("n"), 0},
								[]any{alSym("tailcall"), "rt_w2p_intern_empty", alSym("buf")},
							},
							[]any{
								alSym("tailcall"),
								"rt_w2p_srsym_slow",
								[]any{alSym("i64->val"), []any{alSym("-"), alSym("p"), 14}},
								[]any{alSym("i64->val"), alSym("wi")},
								[]any{alSym("i64->val"), alSym("wj")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), []any{alSym("+"), alSym("si"), 8}, alSym("slen")},
						[]any{alSym("tailcall"), "rt_w2p_intern_str_short", alSym("buf"), alSym("n")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("raw"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("buf")}, 0},
							},
							[]any{
								alSym("mask"),
								alSym("i64"),
								[]any{
									alSym("loadx"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2p_mask8"}}},
									alSym("n"),
									8,
									0,
								},
							},
							[]any{
								alSym("key"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("and"), alSym("raw"), alSym("mask")},
									[]any{alSym("shl"), alSym("n"), 56},
								},
							},
							[]any{
								alSym("off"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("key"), -7046029254386353131}, 50},
									16368,
								},
							},
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
										[]any{alSym("tc-load"), alSym("gc-major-cnt")},
									},
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73712}},
									0,
								},
								alSym("ep"),
							},
							[]any{
								alSym("tailcall"),
								"rt_w2p_sym_c1_miss",
								alSym("buf"),
								alSym("n"),
								alSym("key"),
								alSym("off"),
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("tc"), 81920}, alSym("off")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("ent"), 0}, alSym("key")},
								[]any{
									alSym("tailcall"),
									"rt_w2p_sym_c1_miss",
									alSym("buf"),
									alSym("n"),
									alSym("key"),
									alSym("off"),
								},
							},
							[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("ent"), 8}},
						},
					},
				},
			},
		},
	}
}

// rt_w2p_intern_long_core (fold nil) and its case-folding twin rt_w2p_intern_long_fold (fold t), frameless 2-arg
// 8..16-byte bucket-table lookups hashing lw = q[0], b = q[n-8] with [cur+16]==h filter and lowercase skip-fold.
func xaAirRtW2pInternLongRoutine(fold any) any {
	return []any{
		alSym("routine"),
		func() any { if alTruthy(fold) { return "rt_w2p_intern_long_fold" }; return "rt_w2p_intern_long_core" }(),
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}}},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("n"), 16},
				[]any{
					alSym("tailcall"),
					func() any { if alTruthy(fold) { return "rt_w2p_intern_xlong_fold" }; return "rt_w2p_intern_xlong" }(),
					[]any{alSym("ptr->i64"), alSym("bp")},
					alSym("n"),
				},
			},
			xaAirRtW2pSymLookup(
				(!alTruthy(fold)),
				func() any {
					if alTruthy(fold) {
						return alCons([]any{alSym("wa"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}}, xaAirRtW2pAppend(
							xaAirRtW2pLcBinds(alSym("wa"), alSym("ta"), alSym("lw")),
							alCons([]any{
								alSym("wb"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -8},
							}, xaAirRtW2pLcBinds(alSym("wb"), alSym("tb"), alSym("b"))),
						))
					} else {
						return []any{
							[]any{alSym("lw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}},
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -8},
							},
						}
					}
				}(),
				[]any{
					alSym("xor"),
					alSym("b"),
					[]any{alSym("+"), []any{alSym("+"), alSym("seed"), alSym("n")}, 2135587861},
				},
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, alSym("n")},
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 14}, alSym("lw")},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, 6},
						alSym("b"),
					},
				},
				xaAirRtW2pClsMiss(fold, alSym("n"), "rt_w2p_intern_long_fold", alSym("w2")),
			),
		},
	}
}

// Final let* bindings of the n >= 17-byte hash, from the last two qwords la and lb and the absorbed acc.
func xaAirRtW2pSymHashTail() any {
	return []any{
		[]any{alSym("xa"), alSym("i64"), []any{alSym("xor"), alSym("la"), alSym("seed")}},
		[]any{alSym("yb"), alSym("i64"), []any{alSym("xor"), alSym("lb"), alSym("acc")}},
		[]any{
			alSym("hm"),
			alSym("i64"),
			[]any{
				alSym("xor"),
				[]any{alSym("*"), alSym("xa"), alSym("yb")},
				[]any{alSym("umulh"), alSym("xa"), alSym("yb")},
			},
		},
		[]any{
			alSym("h"),
			alSym("i64"),
			[]any{alSym("xor"), alSym("hm"), []any{alSym("shr"), alSym("hm"), 32}},
		},
	}
}

// Alien-S let* binding h, the keyed wymix hash of the n >= 17-byte name at buf, around `body`: acc = seed + K + n
// absorbs each prefix qword before the last 16 bytes via keyed 128-bit wymix(acc, q ^ seed), then finishes with
// 128-bit keyed wymix(q[n-16] ^ seed, q[n-8] ^ acc), h = m ^ (m >> 32).
func xaAirRtW2pSymHashLet(fold any, body any) any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("seed"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
					0,
				},
			},
			[]any{
				alSym("acc"),
				alSym("i64"),
				[]any{alSym("+"), []any{alSym("+"), alSym("seed"), alSym("n")}, 2135587861},
			},
			[]any{alSym("p"), alSym("i64"), alSym("buf")},
			[]any{
				alSym("e"),
				alSym("i64"),
				[]any{alSym("+"), alSym("buf"), []any{alSym("-"), alSym("n"), 16}},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("u<"), alSym("p"), alSym("e")},
			[]any{
				alSym("let*"),
				func() any {
					if alTruthy(fold) {
						return alCons([]any{
							alSym("w"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						}, xaAirRtW2pAppend(
							xaAirRtW2pLcBinds(alSym("w"), alSym("t1"), alSym("lw")),
							[]any{[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("lw"), alSym("seed")}}},
						))
					} else {
						return []any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
									alSym("seed"),
								},
							},
						}
					}
				}(),
				[]any{
					alSym("set!"),
					alSym("acc"),
					[]any{
						alSym("xor"),
						[]any{alSym("*"), alSym("acc"), alSym("x")},
						[]any{alSym("umulh"), alSym("acc"), alSym("x")},
					},
				},
				[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 8}},
			},
		},
		alCons(alSym("let*"), alCons(func() any {
			if alTruthy(fold) {
				return alCons([]any{
					alSym("wa"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
				}, xaAirRtW2pAppend(
					xaAirRtW2pLcBinds(alSym("wa"), alSym("ta"), alSym("la")),
					alCons([]any{
						alSym("wb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 8},
					}, xaAirRtW2pAppend(
						xaAirRtW2pLcBinds(alSym("wb"), alSym("tb"), alSym("lb")),
						xaAirRtW2pSymHashTail(),
					)),
				))
			} else {
				return alCons([]any{
					alSym("la"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
				}, alCons([]any{
					alSym("lb"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 8},
				}, xaAirRtW2pSymHashTail()))
			}
		}(), body)),
	}
}

// rt_w2p_sym_hash, the case-folding n >= 17-byte name hash (rt_w2p_intern_xlong_fold and the cold string->symbol path).
func xaAirRtW2pSymHashRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w2p_sym_hash",
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		xaAirRtW2pSymHashLet(true, []any{[]any{alSym("ret"), alSym("h")}}),
	}
}

// rt_w2p_intern_xlong_core: compact frameless 2-arg bucket lookup for 17..32B names (miss path of C3 cache).
// Handles 17..24B (3 qwords, 0 loops) and 25..32B (4 qwords, 0 loops) with [cur+16]==h filtering and zero spills.
func xaAirRtW2pInternXlongCoreRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w2p_intern_xlong_core",
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("u<="), alSym("n"), 24},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
					[]any{
						alSym("seed"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
							0,
						},
					},
					[]any{
						alSym("acc0"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("seed"), alSym("n")}, 2135587861},
					},
					[]any{
						alSym("x0"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}, alSym("seed")},
					},
					[]any{
						alSym("acc1"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("*"), alSym("acc0"), alSym("x0")},
							[]any{alSym("umulh"), alSym("acc0"), alSym("x0")},
						},
					},
					[]any{
						alSym("e"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("bp"), []any{alSym("-"), alSym("n"), 16}},
					},
					[]any{
						alSym("xa"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("e"), 0}, alSym("seed")},
					},
					[]any{
						alSym("yb"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("e"), 8}, alSym("acc1")},
					},
					[]any{
						alSym("hm"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("*"), alSym("xa"), alSym("yb")},
							[]any{alSym("umulh"), alSym("xa"), alSym("yb")},
						},
					},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("xor"), alSym("hm"), []any{alSym("shr"), alSym("hm"), 32}},
					},
					[]any{alSym("cur"), alSym("i64"), 0},
				},
				alCons(alSym("progn"), xaAirRtW2pSymProbeOpt(
					nil,
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, alSym("n")},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), alSym("nvp"), 14},
							[]any{alSym("load"), alSym("i64"), alSym("bp"), 0},
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, -2},
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -16},
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, 6},
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -8},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w2p_xlong_miss",
						[]any{alSym("ptr->i64"), alSym("bp")},
						alSym("n"),
						alSym("h"),
					},
				)),
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
					[]any{
						alSym("seed"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
							0,
						},
					},
					[]any{
						alSym("acc0"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("seed"), alSym("n")}, 2135587861},
					},
					[]any{
						alSym("x0"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}, alSym("seed")},
					},
					[]any{
						alSym("acc1"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("*"), alSym("acc0"), alSym("x0")},
							[]any{alSym("umulh"), alSym("acc0"), alSym("x0")},
						},
					},
					[]any{
						alSym("x1"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("bp"), 8}, alSym("seed")},
					},
					[]any{
						alSym("acc2"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("*"), alSym("acc1"), alSym("x1")},
							[]any{alSym("umulh"), alSym("acc1"), alSym("x1")},
						},
					},
					[]any{
						alSym("e"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("bp"), []any{alSym("-"), alSym("n"), 16}},
					},
					[]any{
						alSym("xa"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("e"), 0}, alSym("seed")},
					},
					[]any{
						alSym("yb"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("e"), 8}, alSym("acc2")},
					},
					[]any{
						alSym("hm"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("*"), alSym("xa"), alSym("yb")},
							[]any{alSym("umulh"), alSym("xa"), alSym("yb")},
						},
					},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("xor"), alSym("hm"), []any{alSym("shr"), alSym("hm"), 32}},
					},
					[]any{alSym("cur"), alSym("i64"), 0},
				},
				alCons(alSym("progn"), xaAirRtW2pSymProbeOpt(
					nil,
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, alSym("n")},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), alSym("nvp"), 14},
							[]any{alSym("load"), alSym("i64"), alSym("bp"), 0},
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), alSym("nvp"), 22},
							[]any{alSym("load"), alSym("i64"), alSym("bp"), 8},
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, -2},
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -16},
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, 6},
							[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -8},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w2p_xlong_miss",
						[]any{alSym("ptr->i64"), alSym("bp")},
						alSym("n"),
						alSym("h"),
					},
				)),
			},
		},
	}
}

// Compact cold raw-miss helpers shared across 2..7B, 8..16B, and 17..32B symbol lookups: skip the redundant
// case-folding bucket walk whenever the input bytes contain zero ASCII A-Z characters.
func xaAirRtW2pRawMissRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_short_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("lw"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				xaAirRtW2pUpBinds(alSym("lw"), alSym("tu1"), alSym("up1")),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("up1"), 0},
					[]any{
						alSym("tailcall"),
						"rt_intern_buf_miss",
						alSym("buf"),
						alSym("n"),
						[]any{alSym("and"), alSym("h"), 16383},
						alSym("h"),
					},
					[]any{alSym("tailcall"), "rt_w2p_intern_fold", alSym("buf"), alSym("n")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_long_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("lw"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				xaAirRtW2pAppend(
					xaAirRtW2pUpBinds(alSym("lw"), alSym("tu1"), alSym("up1")),
					xaAirRtW2pUpBinds(alSym("b"), alSym("tu2"), alSym("up2")),
				),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("or"), alSym("up1"), alSym("up2")}, 0},
					[]any{
						alSym("tailcall"),
						"rt_intern_buf_miss",
						alSym("buf"),
						alSym("n"),
						[]any{alSym("and"), alSym("h"), 16383},
						alSym("h"),
					},
					[]any{alSym("tailcall"), "rt_w2p_intern_long_fold", alSym("buf"), alSym("n")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_xlong_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("i64"), alSym("buf")},
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{alSym("+"), alSym("buf"), []any{alSym("-"), alSym("n"), 8}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("p"), alSym("e")},
					[]any{
						alSym("let*"),
						alCons([]any{
							alSym("w"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						}, xaAirRtW2pUpBinds(alSym("w"), alSym("tu"), alSym("u"))),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("u"), 0},
							[]any{alSym("tailcall"), "rt_w2p_intern_xlong_fold", alSym("buf"), alSym("n")},
						},
					},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 8}},
				},
				[]any{
					alSym("let*"),
					alCons([]any{
						alSym("w"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
					}, xaAirRtW2pUpBinds(alSym("w"), alSym("tu"), alSym("u"))),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("u"), 0},
						[]any{
							alSym("tailcall"),
							"rt_intern_buf_miss",
							alSym("buf"),
							alSym("n"),
							[]any{alSym("and"), alSym("h"), 16383},
							alSym("h"),
						},
						[]any{alSym("tailcall"), "rt_w2p_intern_xlong_fold", alSym("buf"), alSym("n")},
					},
				},
			},
		},
	}
}

// rt_w2p_intern_xlong, the frameless n >= 17 lookup: 17..32B tailcalls loop-free hash-filtered rt_w2p_intern_xlong_core.
func xaAirRtW2pInternXlongRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w2p_intern_xlong",
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("u<="), alSym("n"), 32},
			[]any{alSym("tailcall"), "rt_w2p_intern_xlong_core", alSym("buf"), alSym("n")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("u>"), alSym("n"), 1024},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_w2p_sb_sym_cap"},
			},
		},
		xaAirRtW2pSymHashLet(
			nil,
			[]any{
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
						[]any{alSym("cur"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("x86-64"),
							[]any{
								alSym("set!"),
								alSym("cur"),
								[]any{
									alSym("loadx"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
											0,
										},
									},
									[]any{alSym("and"), alSym("h"), 16383},
									8,
									0,
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("set!"),
								alSym("cur"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
												0,
											},
											[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 16383}, 3},
										},
									},
									0,
								},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
								alSym("h"),
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nvp"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, alSym("n")},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, -2},
												alSym("la"),
											},
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, 6},
												alSym("lb"),
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("j"), alSym("i64"), 0},
												[]any{alSym("jn"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("n"), 9}, 3}},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("jn")},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("loadx"), alSym("i64"), alSym("bp"), alSym("j"), 8, 0},
														[]any{alSym("loadx"), alSym("i64"), alSym("nvp"), alSym("j"), 8, 14},
													},
													[]any{
														alSym("tailcall"),
														"rt_w2p_intern_xlong_fold",
														[]any{alSym("ptr->i64"), alSym("bp")},
														alSym("n"),
													},
												},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
											[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 3}}},
										},
										[]any{
											alSym("tailcall"),
											"rt_w2p_intern_xlong_fold",
											[]any{alSym("ptr->i64"), alSym("bp")},
											alSym("n"),
										},
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w2p_intern_xlong_fold",
						[]any{alSym("ptr->i64"), alSym("bp")},
						alSym("n"),
					},
				},
			},
		),
	}
}

// Case-folding n >= 17 lookup (rt_w2p_intern_xlong's retry): hashes via rt_w2p_sym_hash, then compares each
// qword SWAR-lowercased so mixed-case long symbols hit directly without deferring to rt_w2p_intern_ci.
func xaAirRtW2pInternXlongFoldRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w2p_intern_xlong_fold",
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("h"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w2p_sym_hash", alSym("buf"), alSym("n")},
				},
				[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
				[]any{alSym("cur"), alSym("i64"), 0},
			},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{
							alSym("loadx"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
								},
							},
							[]any{alSym("and"), alSym("h"), 16383},
							8,
							0,
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
										0,
									},
									[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 16383}, 3},
								},
							},
							0,
						},
					},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("!="), alSym("cur"), 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
						alSym("h"),
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nvp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("j"), alSym("i64"), 0},
									[]any{alSym("jn"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("n"), 1}, 3}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("jn")},
									[]any{
										alSym("let*"),
										alCons([]any{
											alSym("w"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i64"), alSym("bp"), alSym("j"), 8, 0},
										}, xaAirRtW2pLcBinds(alSym("w"), alSym("t1"), alSym("lw"))),
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												alSym("lw"),
												[]any{alSym("loadx"), alSym("i64"), alSym("nvp"), alSym("j"), 8, 14},
											},
											[]any{
												alSym("tailcall"),
												"rt_w2p_intern_ci",
												[]any{alSym("ptr->i64"), alSym("bp")},
												alSym("n"),
												alSym("h"),
											},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
								[]any{
									alSym("let*"),
									alCons([]any{
										alSym("wt"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -8},
									}, xaAirRtW2pLcBinds(alSym("wt"), alSym("tt"), alSym("lwt"))),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											alSym("lwt"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("nvp"), alSym("n")}, 6},
										},
										[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 3}}},
									},
									[]any{
										alSym("tailcall"),
										"rt_w2p_intern_ci",
										[]any{alSym("ptr->i64"), alSym("bp")},
										alSym("n"),
										alSym("h"),
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
				},
			},
			[]any{
				alSym("tailcall"),
				"rt_intern_buf_miss",
				[]any{alSym("ptr->i64"), alSym("bp")},
				alSym("n"),
				[]any{alSym("and"), alSym("h"), 16383},
				alSym("h"),
			},
		},
	}
}

// Part 1 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_w2p_sym_c1_miss .. rt_w2p_sym_c2_miss (3 routines).
// local
func xaAirRtW2pSymTailPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_sym_c1_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("key"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("res"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2p_intern_str_short", alSym("buf"), alSym("n")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("res")}, 7}, 3},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 1},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
								0,
							},
							0,
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
										[]any{alSym("tc-load"), alSym("gc-major-cnt")},
									},
									1,
								},
							},
							[]any{
								alSym("cur_ep"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73712}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cur_ep"), alSym("ep")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("cur_ep"), 0},
									[]any{
										alSym("memset"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 81920}},
										[]any{alSym("trunc"), alSym("i8"), 0},
										16384,
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73712}},
									0,
									alSym("ep"),
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("tc"), 81920}, alSym("off")}},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 0, alSym("key")},
							[]any{alSym("store"), alSym("val"), alSym("ent"), 8, alSym("res")},
						},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_c1_ptr_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("key"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("res"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2p_intern_ptr_core", alSym("buf"), alSym("n")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("res")}, 7}, 3},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 1},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
								0,
							},
							0,
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
										[]any{alSym("tc-load"), alSym("gc-major-cnt")},
									},
									1,
								},
							},
							[]any{
								alSym("cur_ep"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73712}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cur_ep"), alSym("ep")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("cur_ep"), 0},
									[]any{
										alSym("memset"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 81920}},
										[]any{alSym("trunc"), alSym("i8"), 0},
										16384,
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73712}},
									0,
									alSym("ep"),
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("tc"), 81920}, alSym("off")}},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 0, alSym("key")},
							[]any{alSym("store"), alSym("val"), alSym("ent"), 8, alSym("res")},
						},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_c2_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("q0"), alSym("i64")},
				[]any{alSym("q1"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("res"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2p_intern_long_core", alSym("buf"), alSym("n")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("res")}, 7}, 3},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 1},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
								0,
							},
							0,
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
										[]any{alSym("tc-load"), alSym("gc-major-cnt")},
									},
									1,
								},
							},
							[]any{
								alSym("cur_ep"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73720}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cur_ep"), alSym("ep")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("cur_ep"), 0},
									[]any{
										alSym("memset"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 98304}},
										[]any{alSym("trunc"), alSym("i8"), 0},
										16384,
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73720}},
									0,
									alSym("ep"),
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("tc"), 98304}, alSym("off")}},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 0, alSym("q0")},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 8, alSym("q1")},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 16, alSym("n")},
							[]any{alSym("store"), alSym("val"), alSym("ent"), 24, alSym("res")},
						},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_c3_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("q0"), alSym("i64")},
				[]any{alSym("q1"), alSym("i64")},
				[]any{alSym("q2"), alSym("i64")},
				[]any{alSym("q3"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("res"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2p_intern_xlong_core", alSym("buf"), alSym("n")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("res")}, 7}, 3},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 1},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
								0,
							},
							0,
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
										[]any{alSym("tc-load"), alSym("gc-major-cnt")},
									},
									1,
								},
							},
							[]any{
								alSym("cur_ep"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73720}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cur_ep"), alSym("ep")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("cur_ep"), 0},
									[]any{
										alSym("memset"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 98304}},
										[]any{alSym("trunc"), alSym("i8"), 0},
										16384,
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73720}},
									0,
									alSym("ep"),
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("h"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{
											alSym("xor"),
											[]any{alSym("xor"), alSym("q0"), []any{alSym("shl"), alSym("q1"), 5}},
											[]any{
												alSym("xor"),
												[]any{alSym("shl"), alSym("q2"), 11},
												[]any{alSym("xor"), []any{alSym("shl"), alSym("q3"), 17}, alSym("n")},
											},
										},
										-7046029254386353131,
									},
								},
								[]any{
									alSym("off"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("h"), 51}, 8128},
								},
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 106496}, alSym("off")},
									},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 0, alSym("q0")},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 8, alSym("q1")},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 16, alSym("q2")},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 24, alSym("q3")},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 32, alSym("n")},
							[]any{alSym("store"), alSym("val"), alSym("ent"), 40, alSym("res")},
						},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
		},
	}
}

// Part 1b of the symbol interning tail bundle: rt_intern_buf_long, rt_intern_buf_ptr, and rt_intern_buf (3 routines).
// local
func xaAirRtW2pSymTailPart01b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_intern_buf_long",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("n"), 16},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 32},
						[]any{alSym("tailcall"), "rt_w2p_intern_xlong", alSym("buf"), alSym("n")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
							[]any{alSym("q0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}},
							[]any{alSym("q1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 8}},
							[]any{
								alSym("q2"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -16},
							},
							[]any{
								alSym("q3"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -8},
							},
							[]any{
								alSym("off"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("shr"),
										[]any{
											alSym("*"),
											[]any{
												alSym("xor"),
												[]any{alSym("xor"), alSym("q0"), []any{alSym("shl"), alSym("q1"), 5}},
												[]any{
													alSym("xor"),
													[]any{alSym("shl"), alSym("q2"), 11},
													[]any{alSym("xor"), []any{alSym("shl"), alSym("q3"), 17}, alSym("n")},
												},
											},
											-7046029254386353131,
										},
										51,
									},
									8128,
								},
							},
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
										[]any{alSym("tc-load"), alSym("gc-major-cnt")},
									},
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73720}},
									0,
								},
								alSym("ep"),
							},
							[]any{
								alSym("tailcall"),
								"rt_w2p_sym_c3_miss",
								alSym("buf"),
								alSym("n"),
								alSym("q0"),
								alSym("q1"),
								alSym("q2"),
								alSym("q3"),
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 106496}, alSym("off")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 32}, alSym("n")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 0}, alSym("q0")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 8}, alSym("q1")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 16}, alSym("q2")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 24}, alSym("q3")},
								},
								[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("ent"), 40}},
							},
							[]any{
								alSym("tailcall"),
								"rt_w2p_sym_c3_miss",
								alSym("buf"),
								alSym("n"),
								alSym("q0"),
								alSym("q1"),
								alSym("q2"),
								alSym("q3"),
							},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
					[]any{alSym("q0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}},
					[]any{
						alSym("q1"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -8},
					},
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("*"),
									[]any{
										alSym("xor"),
										[]any{alSym("xor"), alSym("q0"), []any{alSym("shl"), alSym("q1"), 5}},
										alSym("n"),
									},
									-7046029254386353131,
								},
								51,
							},
							8160,
						},
					},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("ep"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
								[]any{alSym("tc-load"), alSym("gc-major-cnt")},
							},
							1,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73720}},
							0,
						},
						alSym("ep"),
					},
					[]any{
						alSym("tailcall"),
						"rt_w2p_sym_c2_miss",
						alSym("buf"),
						alSym("n"),
						alSym("q0"),
						alSym("q1"),
						alSym("off"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ent"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("tc"), 98304}, alSym("off")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 16}, alSym("n")},
							[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 0}, alSym("q0")},
							[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 8}, alSym("q1")},
						},
						[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("ent"), 24}},
					},
					[]any{
						alSym("tailcall"),
						"rt_w2p_sym_c2_miss",
						alSym("buf"),
						alSym("n"),
						alSym("q0"),
						alSym("q1"),
						alSym("off"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_intern_buf_ptr",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("n"), 8},
				[]any{alSym("tailcall"), "rt_intern_buf_long", alSym("buf"), alSym("n")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("n"), 0},
				[]any{alSym("tailcall"), "rt_w2p_intern_empty", alSym("buf")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
					[]any{alSym("raw"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("n"), 4},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 3},
						[]any{
							alSym("set!"),
							alSym("raw"),
							[]any{
								alSym("or"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("bp"), 0}},
								[]any{
									alSym("shl"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("bp"), 2}},
									16,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 2},
							[]any{
								alSym("set!"),
								alSym("raw"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("bp"), 0}},
							},
							[]any{
								alSym("set!"),
								alSym("raw"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("bp"), 0}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 4},
						[]any{
							alSym("set!"),
							alSym("raw"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}},
						},
						[]any{
							alSym("set!"),
							alSym("raw"),
							[]any{
								alSym("or"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}},
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("ptr+"), alSym("bp"), alSym("n")}, -4},
									},
									[]any{alSym("shl"), []any{alSym("-"), alSym("n"), 4}, 3},
								},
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
							[]any{alSym("or"), alSym("raw"), []any{alSym("shl"), alSym("n"), 56}},
						},
						[]any{
							alSym("off"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("key"), -7046029254386353131}, 50},
								16368,
							},
						},
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("ep"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
									[]any{alSym("tc-load"), alSym("gc-major-cnt")},
								},
								1,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73712}},
								0,
							},
							alSym("ep"),
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("tc"), 81920}, alSym("off")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ent"), 0}, alSym("key")},
								[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("ent"), 8}},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w2p_sym_c1_ptr_miss",
						alSym("buf"),
						alSym("n"),
						alSym("key"),
						alSym("off"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_intern_buf",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_intern_buf_ptr", alSym("buf"), alSym("n")},
		},
	}
}

// Part 2 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_b_string_to_symbol .. rt_w2p_srsym_slow (5 routines).
// local
func xaAirRtW2pSymTailPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_string_to_symbol",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w2p_s2sym_bad"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("slen"), 8},
						[]any{alSym("tailcall"), "rt_intern_buf_ptr", []any{alSym("+"), alSym("ws"), 14}, alSym("slen")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<="), alSym("slen"), 512},
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
									0,
								},
								0,
							},
							[]any{alSym(">"), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
						},
						[]any{
							alSym("tailcall"),
							"rt_intern_buf_long",
							[]any{alSym("+"), alSym("ws"), 14},
							alSym("slen"),
						},
					},
					[]any{alSym("tailcall"), "rt_w2p_s2sym_cold", alSym("s"), alSym("slen")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_s2sym_bad",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_err_not_str"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sb_sym_cap",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_sandbox_mem_err"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_s2sym_cold",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("slen"), 1024},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_w2p_sb_sym_cap"},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w2p_sym_hash",
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14},
							alSym("slen"),
						},
					},
					[]any{alSym("bkt"), alSym("i64"), []any{alSym("and"), alSym("h"), 16383}},
					[]any{
						alSym("found"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_w2p_sym_find_bucket",
							alSym("bkt"),
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14},
							alSym("slen"),
							alSym("h"),
							1,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("found")}, 7},
					[]any{alSym("ret"), alSym("found")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("nm"), alSym("val"), []any{alSym("call"), "rt_b_string_downcase", alSym("s")}},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 32}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						[]any{
							alSym("slot_a"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
								},
								[]any{alSym("shl"), alSym("bkt"), 3},
							},
						},
						[]any{
							alSym("head"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot_a")}, 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8216},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("nm")},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("h")},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, alSym("head")},
					[]any{
						alSym("call-void"),
						"rt_rem_slot",
						[]any{alSym("+"), alSym("p"), 8},
						[]any{alSym("val->i64"), alSym("nm")},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("slot_a")},
						0,
						alSym("p"),
					},
					[]any{alSym("call-void"), "rt_w2p_sym_young", alSym("bkt")},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_srsym_slow",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("i"), alSym("val")},
				[]any{alSym("j"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("i")}},
					[]any{alSym("wj"), alSym("i64"), []any{alSym("val->i64"), alSym("j")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wj"), 7}, 0},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{alSym("sj"), alSym("i64"), []any{alSym("sar"), alSym("wj"), 3}},
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
						[]any{alSym("ts"), alSym("i64"), []any{alSym("and"), alSym("ws"), 7}},
						[]any{alSym("slen"), alSym("i64"), 0},
						[]any{alSym("is_slice"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ts"), 2},
						[]any{
							alSym("set!"),
							alSym("slen"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("ts"), 5},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
											0,
										},
										248,
									},
									200,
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
										24,
									},
								},
								[]any{alSym("set!"), alSym("is_slice"), 1},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_str"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("si"), 0},
							[]any{alSym(">"), alSym("si"), alSym("sj")},
							[]any{alSym(">"), alSym("sj"), alSym("slen")},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rlen"), alSym("i64"), []any{alSym("-"), alSym("sj"), alSym("si")}}},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("rlen"), 512},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("src"), alSym("i64"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("is_slice"), 0},
									[]any{
										alSym("set!"),
										alSym("src"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
											alSym("si"),
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("sp"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 5}},
											},
											[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
											[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
										},
										[]any{
											alSym("set!"),
											alSym("src"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2},
													[]any{alSym("+"), 16, alSym("off")},
												},
												alSym("si"),
											},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_intern_buf_ptr", alSym("src"), alSym("rlen")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("tmp"),
										alSym("val"),
										[]any{alSym("call"), "rt_str_range_to_str", alSym("s"), alSym("i"), alSym("j")},
									},
								},
								[]any{alSym("tailcall"), "rt_b_string_to_symbol", alSym("tmp")},
							},
						},
					},
				},
			},
		},
	}
}

// Assembles the trailing symbol cache miss, intern-buf, and string->symbol routines.
func xaAirRtW2pSymTailRoutines() any {
	return xaAirRtW2pConcat([]any{xaAirRtW2pSymTailPart01(), xaAirRtW2pSymTailPart01b(), xaAirRtW2pSymTailPart02()})
}

// Returns the symbol interning fast paths: rt_intern_buf_ptr, rt_w2p_intern_str_short, rt_intern_buf_long,
// rt_w2p_intern_xlong with its 17..32B core and case-folding twins, rt_w2p_intern_empty, rt_intern_buf,
// string->symbol, and the fused (sym (slice ...)) entry rt_str_range_to_sym with its slow path.
func xaAirRtW2pSymRoutines() any {
	return alCons(xaAirRtW2pSymHashRoutine(), xaAirRtW2pAppend(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w2p_intern_ci",
				[]any{
					[]any{alSym("buf"), alSym("i64")},
					[]any{alSym("n"), alSym("i64")},
					[]any{alSym("h"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("found"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_w2p_sym_find_bucket",
								[]any{alSym("and"), alSym("h"), 16383},
								alSym("buf"),
								alSym("n"),
								alSym("h"),
								1,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("val->i64"), alSym("found")}, 7},
						[]any{alSym("ret"), alSym("found")},
					},
					[]any{
						alSym("tailcall"),
						"rt_intern_buf_miss",
						alSym("buf"),
						alSym("n"),
						[]any{alSym("and"), alSym("h"), 16383},
						alSym("h"),
					},
				},
			},
			xaAirRtW2pInternXlongFoldRoutine(),
		},
		alCons([]any{
			alSym("routine"),
			"rt_w2p_intern_empty",
			[]any{[]any{alSym("buf"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
					[]any{alSym("lw"), alSym("i64"), 0},
				},
				xaAirRtW2pSymLookupShort(
					nil,
					nil,
					alSym("lw"),
					[]any{alSym("+"), alSym("seed"), 2135587861},
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("nvp"), 6}, 0},
					xaAirRtW2pClsMiss(true, 0, nil, nil),
				),
			},
		}, xaAirRtW2pAppend(
			xaAirRtW2pRawMissRoutines(),
			alCons(xaAirRtW2pInternXlongCoreRoutine(), alCons(xaAirRtW2pInternXlongRoutine(), alCons(xaAirRtW2pInternLongRoutine(true), alCons(xaAirRtW2pInternLongRoutine(nil), alCons(xaAirRtW2pInternStrShortRoutine(), alCons(xaAirRtW2pInternPtrRoutine(true), alCons(xaAirRtW2pInternPtrRoutine(nil), alCons(xaAirRtW2pSrsymRoutine(), xaAirRtW2pSymTailRoutines())))))))),
		)),
	))
}

// Part 1 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_mon_alloc .. rt_w2p_actor_send_if_alive (7 routines).
// local
func xaAirRtW2pActorPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_mon_alloc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_mon_fl_lock"}},
					[]any{
						alSym("fl"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_mon_freelist"}},
					},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fl"), 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("n"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("fl"),
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 8},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
							[]any{alSym("ret"), alSym("n")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{alSym("ret"), []any{alSym("call"), "rt_perm_alloc", 16}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_mon_free",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_mon_fl_lock"}},
					[]any{
						alSym("fl"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_mon_freelist"}},
					},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("n")},
					8,
					[]any{alSym("load"), alSym("i64"), alSym("fl"), 0},
				},
				[]any{alSym("store"), alSym("i64"), alSym("fl"), 0, alSym("n")},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_actor_ensure_self",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("cur_act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 264}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("cur_act"), 0},
					[]any{alSym("ret"), alSym("cur_act")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("tk"), alSym("i64"), []any{alSym("tc-load"), alSym("thread-kind")}},
						[]any{
							alSym("nid"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
								0,
							},
						},
						[]any{alSym("lid"), alSym("i64"), 0},
					},
					[]any{alSym("set!"), alSym("lid"), []any{alSym("and"), alSym("tk"), 4294967295}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("lid"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("lid"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 0},
									[]any{alSym("call"), "rt_w2p_alloc_local_id"},
									1,
								},
							},
							[]any{
								alSym("tc-store"),
								alSym("thread-kind"),
								[]any{alSym("or"), []any{alSym("shl"), alSym("nid"), 32}, alSym("lid")},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc", 120}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("act"), 0},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("memset"),
							[]any{alSym("i64->ptr"), alSym("act")},
							[]any{alSym("trunc"), alSym("i8"), 0},
							120,
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 0, alSym("lid")},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("alk"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_lock"}},
								[]any{alSym("bkt"), alSym("i64"), []any{alSym("and"), alSym("lid"), 1023}},
								[]any{
									alSym("slot"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "rt_actor_buckets"},
											[]any{alSym("shl"), alSym("bkt"), 3},
										},
									},
								},
							},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("alk")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("act")},
								8,
								[]any{alSym("load"), alSym("i64"), alSym("slot"), 0},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("slot"), 0, alSym("act")},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("alk")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 264}},
							0,
							alSym("act"),
						},
						[]any{alSym("ret"), alSym("act")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_actor_lookup",
			[]any{[]any{alSym("local_id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lid"), alSym("i64"), []any{alSym("and"), alSym("local_id"), 4294967295}},
					[]any{alSym("cur"), alSym("i64"), 0},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("x86-64"),
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_actor_buckets"}},
								[]any{alSym("and"), alSym("lid"), 1023},
								8,
								0,
							},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("sym-addr"), "rt_actor_buckets"},
										[]any{alSym("shl"), []any{alSym("and"), alSym("lid"), 1023}, 3},
									},
								},
								0,
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							alSym("lid"),
						},
						[]any{alSym("ret"), alSym("cur")},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_actor_unlink",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("lid"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 0},
							4294967295,
						},
					},
					[]any{alSym("alk"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_lock"}},
					[]any{alSym("bkt"), alSym("i64"), []any{alSym("and"), alSym("lid"), 1023}},
					[]any{
						alSym("slot"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("sym-addr"), "rt_actor_buckets"},
								[]any{alSym("shl"), alSym("bkt"), 3},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("alk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("slot"), 0}},
						[]any{alSym("prev"), alSym("i64"), 0},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cur"), alSym("act")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), alSym("slot"), 0, alSym("nxt")},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("prev")},
											8,
											alSym("nxt"),
										},
									},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("alk")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_actor_push_msg",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("msg"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}},
					[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("msg")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hd"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("ap"), 16}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("hd"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("msg")},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, alSym("hd")},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{alSym("cas"), alSym("i64"), alSym("ap"), 16, alSym("hd"), alSym("msg")},
							[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, 2}, 1},
						0,
					},
					[]any{alSym("sys-void"), alSym("futex"), []any{alSym("+"), alSym("act"), 32}, 129, 1, 0, 0, 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_actor_send_if_alive",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("msg"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}},
					[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("msg")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hd"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("ap"), 16}}},
						[]any{alSym("if"), []any{alSym("=="), alSym("hd"), 1}, []any{alSym("ret"), 0}},
						[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, alSym("hd")},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{alSym("cas"), alSym("i64"), alSym("ap"), 16, alSym("hd"), alSym("msg")},
							[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, 2}, 1},
						0,
					},
					[]any{alSym("sys-void"), alSym("futex"), []any{alSym("+"), alSym("act"), 32}, 129, 1, 0, 0, 0},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Part 2 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_drain_lifo .. rt_w2p_cap_copy_one (2 routines).
// local
func xaAirRtW2pActorPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_actor_drain_lifo",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("xchg"), alSym("i64"), alSym("ap"), 16, 0}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cur"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rev"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("rev")},
							[]any{alSym("set!"), alSym("rev"), alSym("cur")},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("ap"), 24, alSym("rev")},
					[]any{alSym("ret"), alSym("rev")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_cap_copy_one",
			[]any{
				[]any{alSym("vw"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("hp"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("ob"), alSym("i64")},
				[]any{alSym("n_used"), alSym("i64")},
				[]any{alSym("memo_base"), alSym("i64")},
				[]any{alSym("bump_slot"), alSym("i64")},
				[]any{alSym("dst_tc"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("vw"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("vw"), 7}},
					[]any{alSym("ret"), alSym("vw")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("vw"), alSym("tg")}},
						[]any{alSym("midx"), alSym("i64"), -1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ns"), 0},
							[]any{alSym("u>="), alSym("obj"), alSym("ns")},
							[]any{alSym("u<"), alSym("obj"), alSym("hp")},
						},
						[]any{
							alSym("set!"),
							alSym("midx"),
							[]any{alSym("shr"), []any{alSym("-"), alSym("obj"), alSym("ns")}, 3},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("os"), 0},
								[]any{alSym("u>="), alSym("obj"), alSym("os")},
								[]any{alSym("u<"), alSym("obj"), alSym("ob")},
							},
							[]any{
								alSym("set!"),
								alSym("midx"),
								[]any{
									alSym("+"),
									[]any{alSym("shr"), alSym("n_used"), 3},
									[]any{alSym("shr"), []any{alSym("-"), alSym("obj"), alSym("os")}, 3},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("midx"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("tg"), 5},
									[]any{
										alSym("=="),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
											248,
										},
										40,
									},
								},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 5}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hdr"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 4}, 0},
											[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 144},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{
													alSym("call"),
													"rt_w2p_sbin_register_tc",
													alSym("dst_tc"),
													[]any{alSym("-"), alSym("obj"), 16},
												},
												0,
											},
											[]any{alSym("ret"), -3},
										},
									},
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
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
											248,
										},
										176,
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pend"),
											alSym("i64"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("pend"), 0},
											[]any{alSym("!="), alSym("pend"), 1},
											[]any{alSym("!="), alSym("pend"), 2},
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pend"), 64}},
											0,
											1,
										},
									},
								},
							},
							[]any{alSym("ret"), alSym("vw")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("mp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("memo_base"), []any{alSym("shl"), alSym("midx"), 3}},
								},
							},
							[]any{alSym("cached"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 0}},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("cached"), 0}, []any{alSym("ret"), alSym("cached")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hdr"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
								},
								[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
								[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("=="), alSym("tg"), 5}, []any{alSym("=="), alSym("sub"), 40}},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("=="), alSym("tg"), 5}, []any{alSym("=="), alSym("sub"), 176}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pend"),
											alSym("i64"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("pend"), 0},
											[]any{alSym("!="), alSym("pend"), 1},
											[]any{alSym("!="), alSym("pend"), 2},
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pend"), 64}},
											0,
											1,
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bump_slot")}},
									[]any{alSym("dst"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}},
									[]any{alSym("nv"), alSym("i64"), []any{alSym("or"), alSym("dst"), alSym("tg")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("bp"),
									0,
									[]any{alSym("+"), alSym("dst"), alSym("totb")},
								},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, alSym("nv")},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{alSym("i64->ptr"), alSym("obj")},
									alSym("totb"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("tg"), 5}, []any{alSym("=="), alSym("sub"), 176}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("pend2"),
												alSym("i64"),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dst")}, 16},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("pend2"), 0},
												[]any{alSym("!="), alSym("pend2"), 1},
												[]any{alSym("!="), alSym("pend2"), 2},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_w1s_fut_weak_reg_tc", alSym("dst_tc"), alSym("dst"), alSym("pend2"), 0},
													0,
												},
												[]any{alSym("ret"), -3},
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pend2"), 56}},
													0,
													1,
												},
											},
										},
									},
								},
								[]any{alSym("ret"), alSym("nv")},
							},
						},
					},
				},
			},
		},
	}
}

// Part 3 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_copy_capture .. rt_b_self (4 routines).
// local
func xaAirRtW2pActorPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_copy_capture",
			[]any{[]any{alSym("clo"), alSym("val")}, []any{alSym("dst_tc"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val"), alSym("i64"), alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cw"), alSym("i64"), []any{alSym("val->i64"), alSym("clo")}},
					[]any{alSym("cobj"), alSym("i64"), []any{alSym("-"), alSym("cw"), 4}},
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
					[]any{alSym("ob"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
					[]any{
						alSym("in_n"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ns"), 0},
							[]any{alSym("u>="), alSym("cobj"), alSym("ns")},
							[]any{alSym("u<"), alSym("cobj"), alSym("hp")},
						},
					},
					[]any{
						alSym("in_o"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("os"), 0},
							[]any{alSym("u>="), alSym("cobj"), alSym("os")},
							[]any{alSym("u<"), alSym("cobj"), alSym("ob")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("not"), []any{alSym("or"), alSym("in_n"), alSym("in_o")}},
					[]any{alSym("ret"), alSym("clo"), 0, 0, 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("n_used"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("ns"), 0},
									[]any{alSym("u>"), alSym("hp"), alSym("ns")},
								},
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("-"), alSym("hp"), alSym("ns")}, 7}, -8},
								0,
							},
						},
						[]any{
							alSym("o_used"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("os"), 0},
									[]any{alSym("u>"), alSym("ob"), alSym("os")},
								},
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("-"), alSym("ob"), alSym("os")}, 7}, -8},
								0,
							},
						},
						[]any{
							alSym("pgz"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
						},
						[]any{
							alSym("cap_sz0"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("arch-id")}, 1},
								[]any{
									alSym("and"),
									[]any{alSym("+"), []any{alSym("+"), alSym("n_used"), alSym("o_used")}, 16383},
									-16384,
								},
								[]any{
									alSym("and"),
									[]any{alSym("+"), []any{alSym("+"), alSym("n_used"), alSym("o_used")}, 4095},
									-4096,
								},
							},
						},
						[]any{
							alSym("cap_sz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("cap_sz0"), alSym("pgz")},
								alSym("pgz"),
								alSym("cap_sz0"),
							},
						},
						[]any{alSym("tot_map"), alSym("i64"), []any{alSym("shl"), alSym("cap_sz"), 1}},
						[]any{
							alSym("m"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("tot_map"), 3, 34, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("ret"), []any{nil}, -3, 0, 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("memo_base"), alSym("i64"), []any{alSym("+"), alSym("m"), alSym("cap_sz")}},
							[]any{alSym("bump_slot"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bump_slot")}, 0, alSym("m")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ncw"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w2p_cap_copy_one",
										alSym("cw"),
										alSym("ns"),
										alSym("hp"),
										alSym("os"),
										alSym("ob"),
										alSym("n_used"),
										alSym("memo_base"),
										alSym("bump_slot"),
										alSym("dst_tc"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("ncw"), -1}, []any{alSym("=="), alSym("ncw"), -3}},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("tot_map")},
									[]any{alSym("ret"), []any{nil}, alSym("ncw"), 0, 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("scan"), alSym("i64"), alSym("m")}},
								[]any{
									alSym("while"),
									[]any{
										alSym("u<"),
										alSym("scan"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bump_slot")}, 0},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("hdr"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 0},
											},
											[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
											[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
											[]any{alSym("sbeg"), alSym("i64"), 0},
											[]any{alSym("send"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sub"), 8},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("sbeg"), []any{alSym("+"), alSym("scan"), 8}},
												[]any{alSym("set!"), alSym("send"), []any{alSym("+"), alSym("scan"), 24}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("sub"), 24},
													[]any{alSym("=="), alSym("sub"), 64},
													[]any{alSym("=="), alSym("sub"), 120},
													[]any{alSym("=="), alSym("sub"), 152},
													[]any{alSym("=="), alSym("sub"), 176},
													[]any{alSym("=="), alSym("sub"), 200},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("sbeg"), []any{alSym("+"), alSym("scan"), 8}},
													[]any{alSym("set!"), alSym("send"), []any{alSym("+"), alSym("scan"), 16}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("sub"), 168},
													[]any{
														alSym("progn"),
														[]any{alSym("set!"), alSym("sbeg"), []any{alSym("+"), alSym("scan"), 16}},
														[]any{alSym("set!"), alSym("send"), []any{alSym("+"), alSym("scan"), 24}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("sub"), 32},
														[]any{
															alSym("progn"),
															[]any{alSym("set!"), alSym("sbeg"), []any{alSym("+"), alSym("scan"), 32}},
															[]any{alSym("set!"), alSym("send"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("=="), alSym("sub"), 232}},
															[]any{
																alSym("progn"),
																[]any{alSym("set!"), alSym("sbeg"), []any{alSym("+"), alSym("scan"), 16}},
																[]any{alSym("set!"), alSym("send"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
															},
														},
													},
												},
											},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("p"), alSym("i64"), alSym("sbeg")}},
											[]any{
												alSym("while"),
												[]any{alSym("u<"), alSym("p"), alSym("send")},
												[]any{
													alSym("let*"),
													[]any{
														[]any{
															alSym("ov"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
														},
														[]any{
															alSym("nv"),
															alSym("i64"),
															[]any{
																alSym("call"),
																"rt_w2p_cap_copy_one",
																alSym("ov"),
																alSym("ns"),
																alSym("hp"),
																alSym("os"),
																alSym("ob"),
																alSym("n_used"),
																alSym("memo_base"),
																alSym("bump_slot"),
																alSym("dst_tc"),
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("or"), []any{alSym("=="), alSym("nv"), -1}, []any{alSym("=="), alSym("nv"), -3}},
														[]any{
															alSym("progn"),
															[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("tot_map")},
															[]any{alSym("ret"), []any{nil}, alSym("nv"), 0, 0},
														},
													},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, alSym("nv")},
												},
												[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 8}},
											},
										},
										[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("final_bump"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bump_slot")}, 0},
									},
									[]any{
										alSym("keep_end"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("m"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("arch-id")}, 1},
												[]any{
													alSym("and"),
													[]any{alSym("+"), []any{alSym("-"), alSym("final_bump"), alSym("m")}, 16383},
													-16384,
												},
												[]any{
													alSym("and"),
													[]any{alSym("+"), []any{alSym("-"), alSym("final_bump"), alSym("m")}, 4095},
													-4096,
												},
											},
										},
									},
									[]any{alSym("unmap_beg"), alSym("i64"), alSym("keep_end")},
									[]any{
										alSym("unmap_sz"),
										alSym("i64"),
										[]any{alSym("-"), []any{alSym("+"), alSym("m"), alSym("tot_map")}, alSym("unmap_beg")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("unmap_sz"), 0},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("unmap_beg"), alSym("unmap_sz")},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("i64->val"), alSym("ncw")},
									alSym("m"),
									alSym("final_bump"),
									alSym("keep_end"),
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_make_pid",
			[]any{[]any{alSym("node"), alSym("val")}, []any{alSym("local"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("node")}},
					[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("local")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wl"), 7}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_pid_rng"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ni"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}},
						[]any{alSym("li"), alSym("i64"), []any{alSym("sar"), alSym("wl"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("ni"), 0},
							[]any{alSym("u>"), alSym("ni"), 4294967295},
							[]any{alSym("<"), alSym("li"), 0},
							[]any{alSym("u>"), alSym("li"), 4294967295},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_pid_rng"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("raw"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("shl"), alSym("ni"), 32},
									[]any{alSym("and"), alSym("li"), 4294967295},
								},
							},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, 4168},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("raw")},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_pidp",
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
						72,
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_self",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{alSym("call"), "rt_w2p_actor_ensure_self"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("nid"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
							0,
						},
					},
					[]any{
						alSym("lid"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("tc-load"), alSym("thread-kind")}, 4294967295},
					},
					[]any{
						alSym("raw"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shl"), alSym("nid"), 32}, alSym("lid")},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, 4168},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("raw")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
	}
}

// Part 4 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_exit_cleanup (1 routine).
// local
func xaAirRtW2pActorPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_actor_exit_cleanup",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("err_flag"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("call-void"), "rt_w2p_actor_unlink", alSym("act")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("act"), 48}},
					[]any{alSym("mons"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40, 0},
				[]any{
					alSym("set!"),
					alSym("mons"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 56},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 56, 0},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pend_amsg"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 88},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("pend_amsg"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 88, 0},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("pend_amsg")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fcur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 24},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 24, 0},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("fcur"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fcur")}, 0},
								},
							},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("fcur")},
							[]any{alSym("set!"), alSym("fcur"), alSym("nxt")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("lcur"),
							alSym("i64"),
							[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16, 1},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("and"), []any{alSym("!="), alSym("lcur"), 0}, []any{alSym("!="), alSym("lcur"), 1}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lcur")}, 0},
								},
							},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("lcur")},
							[]any{alSym("set!"), alSym("lcur"), alSym("nxt")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_sbin_release_all", 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
					[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
					[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
					[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("mons"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("nid"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
									0,
								},
							},
							[]any{
								alSym("lid"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 0},
									4294967295,
								},
							},
							[]any{
								alSym("raw_pid"),
								alSym("i64"),
								[]any{alSym("or"), []any{alSym("shl"), alSym("nid"), 32}, alSym("lid")},
							},
							[]any{alSym("mc"), alSym("i64"), alSym("mons")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("mc"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("wid"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mc")}, 0},
									},
									[]any{
										alSym("nxt"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mc")}, 8},
									},
								},
								[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("mc")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("wact"), alSym("i64"), []any{alSym("call"), "rt_w2p_actor_lookup", alSym("wid")}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("wact"), 0},
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wact")}, 40},
												0,
											},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("enc"), alSym("i64"), []any{alSym("call"), "rt_w2p_msg_alloc", 0}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("enc"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("enc"), 24}}},
														[]any{alSym("plen"), alSym("i64"), 33},
													},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 0, []any{alSym("trunc"), alSym("i8"), 5}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 1, []any{alSym("trunc"), alSym("i8"), 4}},
													[]any{alSym("store"), alSym("i32"), alSym("p"), 2, []any{alSym("trunc"), alSym("i32"), 4}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 6, []any{alSym("trunc"), alSym("i8"), 100}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 7, []any{alSym("trunc"), alSym("i8"), 111}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 8, []any{alSym("trunc"), alSym("i8"), 119}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 9, []any{alSym("trunc"), alSym("i8"), 110}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 10, []any{alSym("trunc"), alSym("i8"), 5}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 11, []any{alSym("trunc"), alSym("i8"), 8}},
													[]any{alSym("store"), alSym("i64"), alSym("p"), 12, alSym("raw_pid")},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 20, []any{alSym("trunc"), alSym("i8"), 5}},
													[]any{alSym("store"), alSym("i8"), alSym("p"), 21, []any{alSym("trunc"), alSym("i8"), 4}},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("err_flag"), 0},
														[]any{
															alSym("progn"),
															[]any{alSym("store"), alSym("i32"), alSym("p"), 22, []any{alSym("trunc"), alSym("i32"), 6}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 26, []any{alSym("trunc"), alSym("i8"), 110}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 27, []any{alSym("trunc"), alSym("i8"), 111}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 28, []any{alSym("trunc"), alSym("i8"), 114}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 29, []any{alSym("trunc"), alSym("i8"), 109}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 30, []any{alSym("trunc"), alSym("i8"), 97}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 31, []any{alSym("trunc"), alSym("i8"), 108}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 32, []any{alSym("trunc"), alSym("i8"), 0}},
															[]any{alSym("set!"), alSym("plen"), 33},
														},
														[]any{
															alSym("progn"),
															[]any{alSym("store"), alSym("i32"), alSym("p"), 22, []any{alSym("trunc"), alSym("i32"), 5}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 26, []any{alSym("trunc"), alSym("i8"), 101}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 27, []any{alSym("trunc"), alSym("i8"), 114}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 28, []any{alSym("trunc"), alSym("i8"), 114}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 29, []any{alSym("trunc"), alSym("i8"), 111}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 30, []any{alSym("trunc"), alSym("i8"), 114}},
															[]any{alSym("store"), alSym("i8"), alSym("p"), 31, []any{alSym("trunc"), alSym("i8"), 0}},
															[]any{alSym("set!"), alSym("plen"), 32},
														},
													},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("enc")}, 16, alSym("plen")},
													[]any{
														alSym("if"),
														[]any{
															alSym("=="),
															[]any{alSym("call"), "rt_w2p_actor_send_if_alive", alSym("wact"), alSym("enc")},
															0,
														},
														[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
													},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("mc"), alSym("nxt")},
							},
						},
					},
				},
			},
		},
	}
}

// Part 5 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_child_entry (1 routine).
// local
func xaAirRtW2pActorPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_actor_child_entry",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 264}},
					0,
					alSym("act"),
				},
				[]any{
					alSym("impl"),
					[]any{alSym("static"), []any{alSym("progn")}},
					[]any{alSym("linux"), []any{alSym("call-void"), "rt_lib_thr_key_set", alSym("tc")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("wclo"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_alloc_clo",
								[]any{alSym("sym-addr"), "rt_w2p_apply_list_entry"},
								0,
								0,
								[]any{nil},
							},
						},
						[]any{alSym("res"), alSym("val"), []any{alSym("call-rt"), "rt_b_xa_try", alSym("wclo")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 63392}},
						0,
						0,
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 96, 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("tag"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
									16,
								},
							},
							[]any{
								alSym("is_err"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("call"), "rt_w2p_is_ok_sym", alSym("tag")}, 0},
									0,
									1,
								},
							},
							[]any{alSym("tc1"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69632}},
									0,
								},
								0,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
									[]any{alSym("nsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
									[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
									[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
									[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
									[]any{alSym("rb"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
									[]any{alSym("rc"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-cap")}},
								},
								[]any{alSym("hp-set"), 0},
								[]any{alSym("hl-set"), 0},
								[]any{alSym("tc-store"), alSym("nursery-start"), 0},
								[]any{alSym("tc-store"), alSym("nursery-end"), 0},
								[]any{alSym("tc-store"), alSym("nursery-size"), 0},
								[]any{alSym("tc-store"), alSym("old-start"), 0},
								[]any{alSym("tc-store"), alSym("old-end"), 0},
								[]any{alSym("tc-store"), alSym("old-bump"), 0},
								[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
								[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
								[]any{alSym("tc-store"), alSym("remset-buf"), 0},
								[]any{alSym("tc-store"), alSym("remset-count"), 0},
								[]any{alSym("tc-store"), alSym("remset-cap"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("ns"), 0}, []any{alSym(">"), alSym("nsz"), 0}},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("ns"), alSym("nsz")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("os"), 0},
										[]any{alSym("u>"), alSym("oe"), alSym("os")},
									},
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("os"),
										[]any{alSym("-"), alSym("oe"), alSym("os")},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("alt_s"), 0},
										[]any{alSym("!="), alSym("alt_s"), alSym("os")},
										[]any{alSym("!="), alSym("alt_s"), alSym("ns")},
										[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
									},
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("alt_s"),
										[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("rb"), 0}, []any{alSym(">"), alSym("rc"), 0}},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("rb"), []any{alSym("shl"), alSym("rc"), 3}},
								},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_actor_exit_cleanup", alSym("act"), alSym("is_err")},
					},
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("progn")}},
				[]any{
					alSym("linux"),
					[]any{alSym("call-void"), "rt_ffi_cleanup_unwind", 0},
					[]any{alSym("call-void"), "rt_lib_thr_key_clear", []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{alSym("apple"), []any{alSym("call-void"), "rt_ffi_cleanup_unwind", 0}},
				[]any{alSym("android"), []any{alSym("call-void"), "rt_ffi_cleanup_unwind", 0}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 64},
					},
					[]any{
						alSym("ssz"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 72},
					},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("tid"), alSym("i64"), []any{alSym("call"), "rt_pal_thread_handle"}},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_dead_push",
					alSym("sb"),
					alSym("ssz"),
					alSym("tc"),
					alSym("tid"),
				},
			},
		},
	}
}

// Apple impl arm of rt_b_spawn: pthread_create thread launch and actor registration.
// local
func xaAirRtW2pSpawnApplePiece() any {
	return []any{
		[]any{
			alSym("apple"),
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("semi"), alSym("i64"), []any{alSym("call"), "rt_w2p_semi_sz"}},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("u>"), alSym("semi"), 2097152}, 2097152, alSym("semi")},
					},
					[]any{
						alSym("tc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w2p_alloc_thread_tc", alSym("lid"), 1, alSym("nsz"), 0, 0, 0, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tc"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{
						[]any{alSym("c_fn"), alSym("val")},
						[]any{alSym("cap_b"), alSym("i64")},
						[]any{alSym("cap_bump"), alSym("i64")},
						[]any{alSym("cap_e"), alSym("i64")},
					},
					[]any{alSym("call"), "rt_w2p_copy_capture", alSym("fn"), alSym("tc")},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("cap_b"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_sbin_release_all_tc", alSym("tc"), 1},
							[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
							[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
							[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ns0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16},
									},
									[]any{
										alSym("rb0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 120},
									},
									[]any{
										alSym("rc0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 136},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ns0"), 0},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("ns0"), alSym("nsz")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("rb0"), 0}, []any{alSym(">"), alSym("rc0"), 0}},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("rb0"), []any{alSym("shl"), alSym("rc0"), 3}},
								},
							},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cap_b"), -3},
								[]any{alSym("call-void"), "rt_gc_oom"},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_msg_err"}},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("cap_b"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}}},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 40, alSym("cap_b")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 48, alSym("cap_e")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 56, alSym("cap_bump")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 64, 0},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 72, 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}}},
						[]any{alSym("memset"), alSym("ap"), []any{alSym("trunc"), alSym("i8"), 0}, 120},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 0, alSym("lid")},
						[]any{alSym("store-rel"), alSym("i64"), alSym("ap"), 40, 1},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 64, 0},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 72, 0},
						[]any{alSym("store"), alSym("val"), alSym("ap"), 80, alSym("c_fn")},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 88, alSym("amsg")},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 96, alSym("cap_b")},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 104, alSym("cap_bump")},
						[]any{alSym("store"), alSym("i64"), alSym("ap"), 112, alSym("cap_e")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("alk"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_lock"}},
							[]any{alSym("bkt"), alSym("i64"), []any{alSym("and"), alSym("lid"), 1023}},
							[]any{
								alSym("slot"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("sym-addr"), "rt_actor_buckets"},
										[]any{alSym("shl"), alSym("bkt"), 3},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("alk")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("act")},
							8,
							[]any{alSym("load"), alSym("i64"), alSym("slot"), 0},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("slot"), 0, alSym("act")},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("alk")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tid"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_pal_thread_spawn_tc_lib",
									[]any{alSym("sym-addr"), "rt_w2p_actor_child_entry"},
									alSym("act"),
									alSym("tc"),
									[]any{alSym("ptr->i64"), []any{alSym("alloca"), 8}},
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("tid"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_actor_unlink", alSym("act")},
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("lcur"),
											alSym("i64"),
											[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16, 1},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("and"), []any{alSym("!="), alSym("lcur"), 0}, []any{alSym("!="), alSym("lcur"), 1}},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("nxt"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lcur")}, 0},
												},
											},
											[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("lcur")},
											[]any{alSym("set!"), alSym("lcur"), alSym("nxt")},
										},
									},
								},
								[]any{alSym("call-void"), "rt_w2p_sbin_release_all_tc", alSym("tc"), 1},
								[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
								[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
								[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ns0"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16},
										},
										[]any{
											alSym("rb0"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 120},
										},
										[]any{
											alSym("rc0"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 136},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ns0"), 0},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("ns0"), alSym("nsz")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("rb0"), 0}, []any{alSym(">"), alSym("rc0"), 0}},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("rb0"), []any{alSym("shl"), alSym("rc0"), 3}},
									},
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("cap_b"), 0},
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("cap_b"),
										[]any{alSym("-"), alSym("cap_e"), alSym("cap_b")},
									},
								},
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nid"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
										0,
									},
								},
								[]any{
									alSym("raw"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{alSym("shl"), alSym("nid"), 32},
										[]any{alSym("and"), alSym("lid"), 4294967295},
									},
								},
								[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, 4168},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("raw")},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
						},
					},
				},
			},
		},
	}
}

// Portable impl arm of rt_b_spawn: Linux clone thread launch and actor registration.
// local
func xaAirRtW2pSpawnPortablePiece() any {
	return []any{
		[]any{
			alSym("portable"),
			[]any{
				alSym("let"),
				[]any{[]any{alSym("stk"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 2097152, 3, 34, -1, 0}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("stk"), 0}, []any{alSym("u>"), alSym("stk"), -4096}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("stk"), 4096, 0}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("semi"), alSym("i64"), []any{alSym("call"), "rt_w2p_semi_sz"}},
						[]any{
							alSym("nsz"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u>"), alSym("semi"), 2097152}, 2097152, alSym("semi")},
						},
						[]any{
							alSym("tc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w2p_alloc_thread_tc",
								alSym("lid"),
								1,
								alSym("nsz"),
								[]any{alSym("+"), alSym("stk"), 131072},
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
							[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{
							[]any{alSym("c_fn"), alSym("val")},
							[]any{alSym("cap_b"), alSym("i64")},
							[]any{alSym("cap_bump"), alSym("i64")},
							[]any{alSym("cap_e"), alSym("i64")},
						},
						[]any{alSym("call"), "rt_w2p_copy_capture", alSym("fn"), alSym("tc")},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("cap_b"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_sbin_release_all_tc", alSym("tc"), 1},
								[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
								[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
								[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ns0"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16},
										},
										[]any{
											alSym("rb0"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 120},
										},
										[]any{
											alSym("rc0"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 136},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ns0"), 0},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("ns0"), alSym("nsz")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("rb0"), 0}, []any{alSym(">"), alSym("rc0"), 0}},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("rb0"), []any{alSym("shl"), alSym("rc0"), 3}},
									},
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152},
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("cap_b"), -3},
									[]any{alSym("call-void"), "rt_gc_oom"},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_msg_err"}},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("cap_b"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}}},
								[]any{alSym("store"), alSym("i64"), alSym("tp"), 40, alSym("cap_b")},
								[]any{alSym("store"), alSym("i64"), alSym("tp"), 48, alSym("cap_e")},
								[]any{alSym("store"), alSym("i64"), alSym("tp"), 56, alSym("cap_bump")},
								[]any{alSym("store"), alSym("i64"), alSym("tp"), 64, 0},
								[]any{alSym("store"), alSym("i64"), alSym("tp"), 72, 0},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}}},
							[]any{alSym("memset"), alSym("ap"), []any{alSym("trunc"), alSym("i8"), 0}, 120},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 0, alSym("lid")},
							[]any{alSym("store-rel"), alSym("i64"), alSym("ap"), 40, 1},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 64, alSym("stk")},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 72, 2097152},
							[]any{alSym("store"), alSym("val"), alSym("ap"), 80, alSym("c_fn")},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 88, alSym("amsg")},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 96, alSym("cap_b")},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 104, alSym("cap_bump")},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 112, alSym("cap_e")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("alk"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_lock"}},
								[]any{alSym("bkt"), alSym("i64"), []any{alSym("and"), alSym("lid"), 1023}},
								[]any{
									alSym("slot"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "rt_actor_buckets"},
											[]any{alSym("shl"), alSym("bkt"), 3},
										},
									},
								},
							},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("alk")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("act")},
								8,
								[]any{alSym("load"), alSym("i64"), alSym("slot"), 0},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("slot"), 0, alSym("act")},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("alk")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tid"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_pal_spawn_thread",
										[]any{alSym("sym-addr"), "rt_w2p_actor_child_entry"},
										alSym("act"),
										alSym("stk"),
										2097152,
										alSym("tc"),
										1,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("tid"), -4096},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w2p_actor_unlink", alSym("act")},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("lcur"),
												alSym("i64"),
												[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16, 1},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("and"), []any{alSym("!="), alSym("lcur"), 0}, []any{alSym("!="), alSym("lcur"), 1}},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("nxt"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lcur")}, 0},
													},
												},
												[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("lcur")},
												[]any{alSym("set!"), alSym("lcur"), alSym("nxt")},
											},
										},
									},
									[]any{alSym("call-void"), "rt_w2p_sbin_release_all_tc", alSym("tc"), 1},
									[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
									[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
									[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ns0"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 16},
											},
											[]any{
												alSym("rb0"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 120},
											},
											[]any{
												alSym("rc0"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 136},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("ns0"), 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("ns0"), alSym("nsz")},
										},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym("!="), alSym("rb0"), 0}, []any{alSym(">"), alSym("rc0"), 0}},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("rb0"), []any{alSym("shl"), alSym("rc0"), 3}},
										},
									},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("cap_b"), 0},
										[]any{
											alSym("sys-void"),
											alSym("munmap"),
											alSym("cap_b"),
											[]any{alSym("-"), alSym("cap_e"), alSym("cap_b")},
										},
									},
									[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("nid"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
											0,
										},
									},
									[]any{
										alSym("raw"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), alSym("nid"), 32},
											[]any{alSym("and"), alSym("lid"), 4294967295},
										},
									},
									[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, 4168},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("raw")},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
							},
						},
					},
				},
			},
		},
	}
}

// Rebuilds rt_b_spawn from platform impl pieces so every helper stays under the size cap.
// local
func xaAirRtW2pSpawnForm() any {
	return xaAirRtW2pConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_spawn",
				[]any{[]any{alSym("fn"), alSym("val")}, []any{alSym("args"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_w2p_in_jit_call_p"}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_jit_spawn"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fn")}, 7}, 4},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_notfn"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("args")}}},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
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
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cur"), 7},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_err_expects",
								[]any{alSym("data"), "rt_d_w2p_spawn_list"},
								alSym("cur"),
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
				[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("fn")}},
				[]any{
					alSym("call-void"),
					"rt_ext_bytes_prescan_no_host",
					[]any{alSym("val->i64"), alSym("args")},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("static"), []any{alSym("progn")}},
					[]any{alSym("linux"), []any{alSym("call-void"), "rt_lib_stop_check"}},
					[]any{alSym("apple"), []any{alSym("call-void"), "rt_lib_stop_check"}},
					[]any{alSym("android"), []any{alSym("call-void"), "rt_lib_stop_check"}},
				},
				[]any{alSym("call-void"), "rt_w2p_reap_dead_threads"},
				[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
				[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_ok"}},
				[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_err"}},
				[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_down"}},
				[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_normal"}},
				[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_error"}},
				[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_noproc"}},
				[]any{alSym("call"), "rt_w2p_actor_ensure_self"},
			},
			[]any{
				xaAirRtW2pConcat(
					[]any{
						[]any{
							alSym("let"),
							[]any{[]any{alSym("amsg"), alSym("i64"), []any{alSym("call"), "rt_wire_encode", alSym("args"), 256}}},
						},
						[]any{
							xaAirRtW2pConcat(
								[]any{
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("lid"), alSym("i64"), []any{alSym("call"), "rt_w2p_alloc_local_id"}},
											[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc_try", 120}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("act"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
												[]any{alSym("call-void"), "rt_gc_oom"},
												[]any{alSym("ret"), []any{nil}},
											},
										},
									},
									[]any{xaAirRtW2pConcat([]any{[]any{alSym("impl")}, xaAirRtW2pSpawnApplePiece(), xaAirRtW2pSpawnPortablePiece()})},
								},
							),
						},
					},
				),
			},
		},
	)
}

// Part 6 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_sb_cap_err_val .. rt_b_send (4 routines).
// local
func xaAirRtW2pActorPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_sb_cap_err_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_sb_cap_err"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_err_type_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_err_type"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_send_remote",
			[]any{
				[]any{alSym("raw_pid"), alSym("i64")},
				[]any{alSym("dst_node"), alSym("i64")},
				[]any{alSym("msg"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("peer"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w2p_peer_lookup", alSym("dst_node")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("peer"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_net_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("enc"), alSym("i64"), []any{alSym("call"), "rt_wire_encode", alSym("msg"), 1}},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("enc")}, 16},
								4294967295,
							},
						},
						[]any{alSym("hdr"), alSym("ptr"), []any{alSym("alloca"), 16}},
						[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("now"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_net_err"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("dl"), alSym("i64"), []any{alSym("+"), alSym("now"), 999999999}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("call"), "rt_w2p_tcp_lock_until", []any{alSym("+"), alSym("peer"), 16}, alSym("dl")},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_net_err"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fd"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("fd"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
									[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_net_err"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("hdr"),
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("plen")},
							},
							[]any{alSym("store"), alSym("i64"), alSym("hdr"), 4, alSym("raw_pid")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("ok1"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w2p_tcp_write_until",
											alSym("fd"),
											[]any{alSym("ptr->i64"), alSym("hdr")},
											12,
											alSym("dl"),
										},
									},
									[]any{
										alSym("ok2"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("ok1"), 0},
											[]any{
												alSym("call"),
												"rt_w2p_tcp_write_until",
												alSym("fd"),
												[]any{alSym("+"), alSym("enc"), 24},
												alSym("plen"),
												alSym("dl"),
											},
											-1,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("ok2"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8, -1},
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
										[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
										[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_net_err"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
								[]any{alSym("ret"), alSym("msg")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_send",
			[]any{[]any{alSym("pid"), alSym("val")}, []any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pid")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_not_pid"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
								8,
							},
						},
					},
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
						[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 264}},
								0,
							},
							0,
						},
						[]any{alSym("call"), "rt_w2p_actor_ensure_self"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
							[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
							[]any{
								alSym("my_node"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("dst_node"), alSym("my_node")},
								[]any{alSym("!="), alSym("dst_node"), 0},
							},
							[]any{
								alSym("tailcall"),
								"rt_w2p_send_remote",
								alSym("raw_pid"),
								alSym("dst_node"),
								alSym("msg"),
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
								[]any{alSym("is_fx"), alSym("b1"), []any{alSym("=="), []any{alSym("and"), alSym("mw"), 7}, 0}},
								[]any{alSym("is_nil"), alSym("b1"), []any{alSym("=="), alSym("mw"), 7}},
								[]any{
									alSym("is_t"),
									alSym("b1"),
									[]any{alSym("=="), alSym("mw"), []any{alSym("val->i64"), []any{alSym("true")}}},
								},
								[]any{alSym("enc"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), alSym("is_fx"), alSym("is_nil"), alSym("is_t")},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("enc"), []any{alSym("call"), "rt_w2p_msg_alloc", 0}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("enc"), 0},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("enc")},
										16,
										[]any{
											alSym("if"),
											alSym("is_t"),
											[]any{alSym("or"), []any{alSym("shl"), 1, 59}, 1},
											[]any{alSym("shl"), 1, 59},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("enc")},
										24,
										[]any{alSym("if"), alSym("is_t"), 0, alSym("mw")},
									},
								},
								[]any{alSym("set!"), alSym("enc"), []any{alSym("call"), "rt_wire_encode", alSym("msg"), 256}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("act"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w2p_actor_lookup", alSym("dst_local")},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("act"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w2p_actor_send_if_alive", alSym("act"), alSym("enc")},
											0,
										},
									},
									[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
								},
							},
							[]any{alSym("ret"), alSym("msg")},
						},
					},
				},
			},
		},
	}
}

// Part 7 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_recv_mbox_impl .. rt_b_recv (2 routines).
// local
func xaAirRtW2pActorPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_recv_mbox_impl",
			[]any{[]any{alSym("dl_ns"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val"), alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc0"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69720}},
							0,
						},
						0,
					},
					[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc0")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("act"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 264}},
								0,
							},
						},
						[]any{alSym("ts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("act"), 0},
						[]any{alSym("set!"), alSym("act"), []any{alSym("call"), "rt_w2p_actor_ensure_self"}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}},
								[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ap"), 24}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("m"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("ap"), 16}, 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("raw"), alSym("i64"), []any{alSym("xchg"), alSym("i64"), alSym("ap"), 16, 0}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("raw"), 0},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("raw")}, 0},
														0,
													},
													[]any{alSym("set!"), alSym("m"), alSym("raw")},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("rev"), alSym("i64"), 0}, []any{alSym("c"), alSym("i64"), alSym("raw")}},
														[]any{
															alSym("while"),
															[]any{alSym("!="), alSym("c"), 0},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("nx"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 0},
																	},
																},
																[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 0, alSym("rev")},
																[]any{alSym("set!"), alSym("rev"), alSym("c")},
																[]any{alSym("set!"), alSym("c"), alSym("nx")},
															},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("ap"),
															24,
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rev")}, 0},
														},
														[]any{alSym("set!"), alSym("m"), alSym("rev")},
													},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("m"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("if"), []any{alSym("=="), alSym("dl_ns"), 0}, []any{alSym("ret"), []any{nil}, 0}},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("s1"),
														alSym("i64"),
														[]any{alSym("+"), []any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, 1}, 1},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("ap"), 16}, 0},
													[]any{
														alSym("progn"),
														[]any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, -1},
														[]any{alSym("continue")},
													},
												},
												[]any{
													alSym("impl"),
													[]any{alSym("static"), []any{alSym("progn")}},
													[]any{
														alSym("linux"),
														[]any{
															alSym("if"),
															[]any{
																alSym("!="),
																[]any{
																	alSym("load-acq"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
																	0,
																},
																0,
															},
															[]any{
																alSym("progn"),
																[]any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, -1},
																[]any{alSym("call-void"), "rt_lib_stop_check"},
																[]any{alSym("ret"), []any{nil}, 0},
															},
														},
													},
													[]any{
														alSym("apple"),
														[]any{
															alSym("if"),
															[]any{
																alSym("!="),
																[]any{
																	alSym("load-acq"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
																	0,
																},
																0,
															},
															[]any{
																alSym("progn"),
																[]any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, -1},
																[]any{alSym("call-void"), "rt_lib_stop_check"},
																[]any{alSym("ret"), []any{nil}, 0},
															},
														},
													},
													[]any{
														alSym("android"),
														[]any{
															alSym("if"),
															[]any{
																alSym("!="),
																[]any{
																	alSym("load-acq"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
																	0,
																},
																0,
															},
															[]any{
																alSym("progn"),
																[]any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, -1},
																[]any{alSym("call-void"), "rt_lib_stop_check"},
																[]any{alSym("ret"), []any{nil}, 0},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">"), alSym("dl_ns"), 0},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}}},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("<"), alSym("now"), 0},
																[]any{alSym(">="), alSym("now"), alSym("dl_ns")},
															},
															[]any{
																alSym("progn"),
																[]any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, -1},
																[]any{alSym("ret"), []any{nil}, 0},
															},
														},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("dl_ns"), alSym("now")}},
																[]any{alSym("sec"), alSym("i64"), []any{alSym("udiv"), alSym("rem"), 1000000000}},
																[]any{
																	alSym("nsec"),
																	alSym("i64"),
																	[]any{alSym("-"), alSym("rem"), []any{alSym("*"), alSym("sec"), 1000000000}},
																},
																[]any{alSym("tsp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ts_i")}},
															},
															[]any{alSym("store"), alSym("i64"), alSym("tsp"), 0, alSym("sec")},
															[]any{alSym("store"), alSym("i64"), alSym("tsp"), 8, alSym("nsec")},
															[]any{
																alSym("sys-void"),
																alSym("futex"),
																[]any{alSym("+"), alSym("act"), 32},
																128,
																[]any{alSym("and"), alSym("s1"), 4294967295},
																alSym("ts_i"),
																0,
																0,
															},
														},
													},
													[]any{
														alSym("sys-void"),
														alSym("futex"),
														[]any{alSym("+"), alSym("act"), 32},
														128,
														[]any{alSym("and"), alSym("s1"), 4294967295},
														0,
														0,
														0,
													},
												},
												[]any{alSym("xadd"), alSym("i64"), alSym("ap"), 32, -1},
											},
											[]any{alSym("continue")},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ap"),
									24,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("fl"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 16},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), []any{alSym("shl"), 1, 59}}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("imm"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 24},
											},
										},
										[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("m")},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 1}, 0},
											[]any{alSym("ret"), []any{alSym("true")}, 1},
											[]any{alSym("ret"), []any{alSym("i64->val"), alSym("imm")}, 1},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tcr"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ts_i")},
									0,
									[]any{alSym("or"), alSym("m"), 1},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69656}},
									0,
									0,
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69664}},
									0,
									0,
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69672}},
									0,
									alSym("ts_i"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69680}},
									0,
									1,
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69688}},
									0,
									0,
								},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("mv"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
								[]any{alSym("call"), "rt_wire_decode", alSym("m")},
								[]any{alSym("call"), "rt_w2p_pool_rec_clear"},
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("m")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("tc1"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69720}},
												0,
											},
											0,
										},
										[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc1")},
									},
								},
								[]any{alSym("if"), []any{alSym("!="), alSym("ok"), 0}, []any{alSym("ret"), alSym("mv"), 1}},
							},
						},
					},
					[]any{alSym("ret"), []any{nil}, 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_recv",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("st"), alSym("val"), []any{alSym("tc-load"), alSym("root-stash")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("st")}, 7}, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hd"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 1}},
									8,
								},
							},
							[]any{
								alSym("tl"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 1}},
									16,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("hd")}, 7}, 1},
							[]any{alSym("tailcall"), "rt_w2p_err_type_val"},
						},
						[]any{alSym("tc-store"), alSym("root-stash"), alSym("tl")},
						[]any{
							alSym("ret"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hd")}, 1}},
								8,
							},
						},
					},
				},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("mv"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
				[]any{alSym("call"), "rt_w2p_recv_mbox_impl", -1},
				[]any{alSym("ret"), alSym("mv")},
			},
		},
	}
}

// Part 8 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_b_recv_timeout .. rt_b_monitor (6 routines).
// local
func xaAirRtW2pActorPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_recv_timeout",
			[]any{[]any{alSym("ms"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("ms")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("st"), alSym("val"), []any{alSym("tc-load"), alSym("root-stash")}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("st")}, 7}, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("env"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 1}},
										8,
									},
								},
								[]any{
									alSym("tl"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 1}},
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("env")}, 7}, 1},
								[]any{alSym("tailcall"), "rt_w2p_err_type_val"},
							},
							[]any{alSym("tc-store"), alSym("root-stash"), alSym("tl")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("hd"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("env")}, 1}},
											8,
										},
									},
									[]any{
										alSym("ok_s"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_ok"}},
									},
								},
								[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("ok_s"), alSym("hd")}},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("m"), alSym("i64"), []any{alSym("sar"), alSym("wm"), 3}},
						[]any{alSym("dl"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("m"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("mc"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym(">"), alSym("m"), 4611686018427}, 4611686018427, alSym("m")},
								},
								[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("now"), 0},
								[]any{
									alSym("set!"),
									alSym("dl"),
									[]any{alSym("+"), alSym("now"), []any{alSym("*"), alSym("mc"), 1000000}},
								},
							},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("mv"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2p_recv_mbox_impl", alSym("dl")},
						[]any{alSym("if"), []any{alSym("=="), alSym("ok"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("mv_keep"), alSym("val"), alSym("mv")},
								[]any{
									alSym("ok_s"),
									alSym("val"),
									[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_ok"}},
								},
							},
							[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("ok_s"), alSym("mv_keep")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_recv_stash_take",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("st"), alSym("val"), []any{alSym("tc-load"), alSym("root-stash")}}},
				[]any{alSym("tc-store"), alSym("root-stash"), []any{nil}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("st")}, 0},
						[]any{nil},
						alSym("st"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_recv_stash_put",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("val->i64"), alSym("lst")}, 7},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("lst")}, 7}, 1},
						[]any{alSym("tailcall"), "rt_w2p_err_type_val"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ad"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("ad"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
									[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("lst")}, 1}},
									[]any{
										alSym("a0"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 63424}},
											0,
										},
									},
									[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("obj"), alSym("a0")},
										[]any{alSym("u<"), alSym("obj"), alSym("cur_hp")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("top"),
												alSym("ptr"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{alSym("+"), alSym("tc"), 63424},
														[]any{alSym("shl"), []any{alSym("-"), alSym("ad"), 1}, 5},
													},
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("top"),
											16,
											[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("top"), 16}, 1},
										},
									},
								},
							},
						},
					},
				},
			},
			[]any{alSym("tc-store"), alSym("root-stash"), alSym("lst")},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_b_recv_deadline",
			[]any{[]any{alSym("ms"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("ms")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wm"), 7},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sar"), alSym("wm"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("m"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("mc"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("m"), 1000000000}, 1000000000, alSym("m")},
							},
							[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w1s_now_ns"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("now"), 0},
							[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("dl"),
									alSym("i64"),
									[]any{alSym("+"), alSym("now"), []any{alSym("*"), alSym("mc"), 1000000}},
								},
								[]any{alSym("mx"), alSym("i64"), 1152921504606846975},
								[]any{
									alSym("clamped"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("u>"), alSym("dl"), alSym("mx")}, alSym("mx"), alSym("dl")},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("clamped"), 3}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_recv_mbox_raw",
			[]any{[]any{alSym("dl"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, 32}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_sb_cap_err_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dl")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("mv"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
					[]any{alSym("call"), "rt_w2p_recv_mbox_impl", []any{alSym("sar"), alSym("wd"), 3}},
					[]any{alSym("if"), []any{alSym("=="), alSym("ok"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("mv_keep"), alSym("val"), alSym("mv")},
							[]any{
								alSym("ok_s"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_ok"}},
							},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("ok_s"), alSym("mv_keep")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_monitor",
			[]any{[]any{alSym("pid"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pid")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_not_pid"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("self_act"), alSym("i64"), []any{alSym("call"), "rt_w2p_actor_ensure_self"}},
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pid")}, 5}},
								8,
							},
						},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
						[]any{
							alSym("my_node"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("dst_node"), alSym("my_node")},
							[]any{alSym("=="), alSym("dst_node"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("target"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w2p_actor_lookup", alSym("dst_local")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("target"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("mn"), alSym("i64"), []any{alSym("call"), "rt_w2p_mon_alloc"}},
										[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("target"), 48}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mn"), 0},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
									},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 40},
											0,
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("mn")},
												0,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("mn")},
												8,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 56},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 56, alSym("mn")},
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
											[]any{alSym("ret"), []any{alSym("true")}},
										},
									},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
									[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("mn")},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("np"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_noproc"}},
							},
							[]any{
								alSym("dn"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w2p_sym_down"}},
							},
							[]any{
								alSym("msg_val"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_b_cons",
									alSym("dn"),
									[]any{
										alSym("call"),
										"rt_b_cons",
										alSym("pid"),
										[]any{alSym("call"), "rt_b_cons", alSym("np"), []any{nil}},
									},
								},
							},
							[]any{alSym("enc"), alSym("i64"), []any{alSym("call"), "rt_wire_encode", alSym("msg_val"), 0}},
						},
						[]any{alSym("call-void"), "rt_w2p_actor_push_msg", alSym("self_act"), alSym("enc")},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
				},
			},
		},
	}
}

// Returns Wave 2 Parallel actor mailbox, spawn, send, recv, and monitor routines.
func xaAirRtW2pActorRoutines() any {
	return xaAirRtW2pConcat(
		[]any{
			xaAirRtW2pActorPart01(),
			xaAirRtW2pActorPart02(),
			xaAirRtW2pActorPart03(),
			xaAirRtW2pActorPart04(),
			xaAirRtW2pActorPart05(),
			[]any{xaAirRtW2pSpawnForm()},
			xaAirRtW2pActorPart06(),
			xaAirRtW2pActorPart07(),
			xaAirRtW2pActorPart08(),
		},
	)
}

// Returns the young-symbol sweep routines: interning a nursery symbol marks its bucket in a bitmap that follows the
// symbol table, so a single-core minor collection sweeps only the marked buckets instead of all 16384 chains.
func xaAirRtW2pSymSweepRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_sym_young",
			[]any{[]any{alSym("bkt"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("wa"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
								},
								131072,
							},
							[]any{alSym("shl"), []any{alSym("shr"), alSym("bkt"), 6}, 3},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("wa")},
					0,
					[]any{
						alSym("or"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 0},
						[]any{alSym("shl"), 1, []any{alSym("and"), alSym("bkt"), 63}},
					},
				},
				[]any{
					alSym("tc-store"),
					alSym("weak-sym-dirty"),
					[]any{alSym("or"), []any{alSym("tc-load"), alSym("weak-sym-dirty")}, 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_young_clear",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tc-store"), alSym("weak-sym-dirty"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("bkts"),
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
					[]any{alSym("!="), alSym("bkts"), 0},
					[]any{
						alSym("memset"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bkts"), 131072}},
						[]any{alSym("trunc"), alSym("i8"), 0},
						2048,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_sweep_chain",
			[]any{
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("osz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("scur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
					},
					[]any{alSym("pa"), alSym("i64"), alSym("bp")},
					[]any{alSym("any_surv"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("scur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("snxt"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("scur"), 24}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("scur"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("scur"), alSym("os")}, alSym("osz")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hdr"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scur")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("moved"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}}},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("moved")},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("moved"), 24}},
											0,
											alSym("snxt"),
										},
										[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("moved"), 24}},
										[]any{alSym("set!"), alSym("any_surv"), 1},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("wsp"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_weak_swept"}},
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("snxt")},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("wsp"),
											0,
											[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("wsp"), 0}, 1},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("scur"), 24}},
						},
						[]any{alSym("set!"), alSym("scur"), alSym("snxt")},
					},
				},
				[]any{alSym("ret"), alSym("any_surv")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_sweep_table",
			[]any{
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("osz"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("bkts"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
							0,
						},
					},
					[]any{alSym("bm"), alSym("i64"), []any{alSym("+"), alSym("bkts"), 131072}},
					[]any{
						alSym("keep"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("tc-load"), alSym("old-start")}, 0}, 1, 0},
					},
					[]any{alSym("any_surv"), alSym("i64"), 0},
					[]any{alSym("w"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_maj"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("memset"),
							[]any{alSym("i64->ptr"), alSym("bm")},
							[]any{alSym("trunc"), alSym("i8"), 0},
							2048,
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("w"), 256},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("wa"),
								alSym("i64"),
								[]any{alSym("+"), alSym("bm"), []any{alSym("shl"), alSym("w"), 3}},
							},
							[]any{
								alSym("bits"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 0},
							},
							[]any{alSym("left"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("bits"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("bits"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("b"), alSym("i64"), []any{alSym("ctz"), alSym("bits")}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("call"),
													"rt_w2p_sym_sweep_chain",
													[]any{
														alSym("+"),
														alSym("bkts"),
														[]any{alSym("shl"), []any{alSym("+"), []any{alSym("shl"), alSym("w"), 6}, alSym("b")}, 3},
													},
													alSym("ns"),
													alSym("nsz"),
													alSym("os"),
													alSym("osz"),
												},
												0,
											},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("any_surv"), 1},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("keep"), 0},
													[]any{
														alSym("set!"),
														alSym("left"),
														[]any{alSym("or"), alSym("left"), []any{alSym("shl"), 1, alSym("b")}},
													},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("bits"),
											[]any{alSym("and"), alSym("bits"), []any{alSym("-"), alSym("bits"), 1}},
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 0, alSym("left")},
							},
						},
					},
					[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), 1}},
				},
				[]any{alSym("ret"), alSym("any_surv")},
			},
		},
	}
}

// Public export concatenating all Wave 2 Parallel Alien-S v2 routines across the 4 shards
// in exact template order.
func xaAirRtW2pRoutines() any {
	return xaAirRtW2pConcat(
		[]any{
			xaAirRtW2pLockCodecRoutines(),
			xaAirRtW2pXferRoutines(),
			xaAirRtW2pSymRoutines(),
			xaAirRtW2pPoolRoutines(),
			xaAirRtW2pActorRoutines(),
			xaAirRtW2pTcpRoutines(),
			xaAirRtW2pPoolGrowRoutines(),
			xaAirRtW2pSymSweepRoutines(),
		},
	)
}

