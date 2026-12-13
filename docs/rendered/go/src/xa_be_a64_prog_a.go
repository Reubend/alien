// [Alien pure view (go) | 67 fns, 0 structs | 0 effectful]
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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Update cmod :data slot (index 16) cleanly without forward macro xa-cmod-upd
func xaBeA64CmodSetData(mod any, dacc any) any {
	v := alTail(alTail(alTail(mod)))
	return xaCmodWithV(mod, alPut(v, 13, dacc))
}

// Clear hot/cold code accumulators on `cmod` while keeping interned symbols, strings, quotes, and data.
func xaBeA64CmodResetCode(mod any) any {
	return alCons(nil, alCons(nil, alTail(alTail(mod))))
}

// Convert x86 assembler data ops (0, 46..51) or AArch64 forms into AArch64 data forms
func xaBeA64X86dataToA64Loop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		f := alHead(xs)
		op := func() any { if pairp(f) { return alHead(f) }; return nil }()
		nf := func() any {
			if numberp(op) {
				__xar_case_k := op
				switch __xar_case_k {
				case 0:
					return []any{alSym("lbl"), nth(1, f)}
				case 46:
					return []any{alSym("u64"), nth(1, f)}
				case 47:
					return []any{alSym("addr"), nth(1, f)}
				case 48:
					return []any{alSym("bytes"), nth(1, f)}
				case 49:
					return []any{alSym("zeros"), nth(1, f)}
				case 50:
					return []any{alSym("align8")}
				case 51:
					return []any{alSym("align16")}
				default:
					panic(alCat("Unsupported x86 data opcode for A64: ", alStr(op)))
				}
			} else {
				return f
			}
		}()
		return xaBeA64X86dataToA64Loop(alTail(xs), alCons(nf, acc))
	}
}

// Concatenate a list of IR instruction lists in reverse accumulator order.
func xaBeA64FlattenIrs(irs any, acc any) any {
	if (irs == nil) {
		return acc
	} else {
		return xaBeA64FlattenIrs(alTail(irs), xaRevPrepend(alHead(irs), acc))
	}
}

// Build static AArch64 data forms for an Alien heap-formatted string object (header + len + bytes + 8B pad).
func xaBeA64RtStrData(lbl any, s any) any {
	n := alLen(s)
	aligned := xaBeA64AlignUp((17 + n), 8)
	hdr := (16 + (aligned * 256))
	pad := (aligned - (16 + n))
	return []any{
		[]any{alSym("lbl"), lbl},
		[]any{alSym("u64"), hdr},
		[]any{alSym("u64"), n},
		[]any{alSym("bytes"), s},
		[]any{alSym("zeros"), pad},
	}
}

// Build static AArch64 data forms for an 8B-aligned NUL-terminated C string.
func xaBeA64RtCstrData(lbl any, s any) any {
	n := alLen(s)
	pad := alWrap((xaBeA64AlignUp((n + 1), 8) - n))
	return []any{[]any{alSym("lbl"), lbl}, []any{alSym("bytes"), s}, []any{alSym("zeros"), pad}}
}

// Build static AArch64 data forms for a tightly packed NUL-terminated C string (1-byte aligned).
func xaBeA64RtPackedCstrData(lbl any, s any) any {
	return []any{[]any{alSym("lbl"), lbl}, []any{alSym("bytes"), s}, []any{alSym("zeros"), 1}}
}

// Emit static 40-byte builtin closure structs (header 10272, fn addr, arity, 0 env, nil) for referenced builtins.
func xaBeA64RtBcloDataLoop(refs any, bcloTbl any, seen any, acc any) any {
	if (refs == nil) {
		return reverse(acc)
	} else {
		clbl := alHead(refs)
		if alHas(seen, clbl) {
			return xaBeA64RtBcloDataLoop(alTail(refs), bcloTbl, seen, acc)
		} else {
			info := alGet(bcloTbl, clbl)
			if (info == nil) {
				return xaBeA64RtBcloDataLoop(alTail(refs), bcloTbl, alPut(seen, clbl, true), acc)
			} else {
				flbl := nth(0, info)
				arity := nth(1, info)
				acc1 := func() any {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("align8")}, __th_1)
					__th_3 := alCons([]any{alSym("lbl"), clbl}, __th_2)
					__th_4 := alCons([]any{alSym("u64"), 10272}, __th_3)
					__th_5 := alCons([]any{alSym("addr"), flbl}, __th_4)
					__th_6 := alCons([]any{alSym("u64"), arity}, __th_5)
					__th_7 := alCons([]any{alSym("u64"), 0}, __th_6)
					return alCons([]any{alSym("u64"), 7}, __th_7)
				}()
				return xaBeA64RtBcloDataLoop(alTail(refs), bcloTbl, alPut(seen, clbl, true), acc1)
			}
		}
	}
}

// Emit static runtime error messages, CLI flag strings, and benchmark/GC-stats formatting labels.
func xaBeA64RtDataStrs() any {
	return reverse(
		xaBeA64FlattenIrs(
			[]any{
				xaBeA64RtStrData("a64_d_msg_bad_try", "xa-try expects a 0-arg function\n"),
				xaBeA64RtStrData("a64_d_msg_sb_try", "xa-try is not available inside a sandbox"),
				xaBeA64RtStrData("a64_d_msg_bad_ret", "return-val outside catch-return\n"),
				xaBeA64RtPackedCstrData("a64_fl_sbworker", "--sandbox-worker"),
				xaBeA64RtPackedCstrData("a64_fl_gcsize", "--gc-size"),
				xaBeA64RtPackedCstrData("a64_fl_gcthresh", "--gc-thresh"),
				xaBeA64RtPackedCstrData("a64_fl_call", "--call"),
				xaBeA64RtPackedCstrData("a64_fl_arg", "--arg"),
				xaBeA64RtPackedCstrData("a64_fl_intarg", "--int-arg"),
				xaBeA64RtPackedCstrData("a64_fl_args", "--args"),
				xaBeA64RtPackedCstrData("a64_fl_filearg", "--file-arg"),
				xaBeA64RtPackedCstrData("a64_fl_filearg2", "--file-arg2"),
				xaBeA64RtPackedCstrData("a64_fl_alnfilearg", "--aln-file-arg"),
				xaBeA64RtPackedCstrData("a64_fl_alnmanifest", "--aln-manifest"),
				xaBeA64RtPackedCstrData("a64_fl_out", "--out"),
				xaBeA64RtPackedCstrData("a64_fl_outelf", "--out-elf"),
				xaBeA64RtPackedCstrData("a64_fl_outelfhex", "--out-elf-hex"),
				xaBeA64RtPackedCstrData("a64_fl_jitaln", "--jit-aln"),
				xaBeA64RtPackedCstrData("a64_fl_bench", "--bench"),
				xaBeA64RtPackedCstrData("a64_fl_gcstats", "--gc-stats"),
				xaBeA64RtPackedCstrData("a64_fl_raw", "--raw"),
				xaBeA64RtPackedCstrData("a64_fl_fmtprog", "--format-program"),
				xaBeA64RtPackedCstrData("a64_fl_profile", "--profile"),
				xaBeA64RtPackedCstrData("a64_fl_profjson", "--profile-json"),
				xaBeA64RtPackedCstrData("a64_fl_compd", "--compile-daemon"),
				xaBeA64RtPackedCstrData("a64_fl_rinit", "--repl-init"),
				xaBeA64RtPackedCstrData("a64_fl_rstep", "--repl-step"),
				xaBeA64RtPackedCstrData("a64_fl_rreply", "--repl-reply"),
				xaBeA64RtPackedCstrData("a64_fl_tsep", "--turn-sep"),
				xaBeA64RtPackedCstrData("a64_fl_sfile", "--script-file"),
				xaBeA64RtPackedCstrData("a64_fl_dashdash", "--"),
				xaBeA64RtPackedCstrData("a64_cstr_xa_cli_main", "xa-cli-main"),
				xaBeA64RtPackedCstrData("a64_msg_bench_pfx", "BENCH_MS="),
				xaBeA64RtPackedCstrData("a64_msg_gccoll_pfx", "GC_COLLECTIONS="),
				xaBeA64RtPackedCstrData("a64_msg_gc_minor", " MINOR="),
				xaBeA64RtPackedCstrData("a64_msg_gc_major", " MAJOR="),
				xaBeA64RtPackedCstrData("a64_msg_gc_alloc", " ALLOC_BYTES="),
				xaBeA64RtPackedCstrData("a64_msg_gc_live", " LIVE_BYTES="),
				xaBeA64RtPackedCstrData("a64_msg_gc_wswept", " WEAK_SWEPT="),
				xaBeA64RtPackedCstrData("a64_msg_dot", "."),
				xaBeA64RtPackedCstrData("a64_msg_nl", "\n"),
				xaBeA64RtPackedCstrData("a64_msg_bad_call", "Unknown --call function\n"),
				xaBeA64RtPackedCstrData(
					"a64_msg_init_oom",
					"Out of memory: cannot map the GC heap (try a smaller --gc-size)\n",
				),
				xaBeA64RtPackedCstrData("a64_msg_bad_cli", "Invalid CLI option\n"),
			},
			nil,
		),
	)
}

// Pack a list of 32-bit unsigned words into little-endian raw bytes (tail-recursive helper).
// local
func xaBeA64U32ListBytesLoop(ws any, acc any) any {
	if (ws == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xaBeA64U32ListBytesLoop(alTail(ws), alCons(bytesU32(alHead(ws)), acc))
	}
}

// Return the 256-byte packed SHA-256 K64 round constant table in little-endian u32 order for ARMv8 SHA2.
// local
func xaBeA64Sha256K64Bytes() any {
	return xaBeA64U32ListBytesLoop(
		[]any{
			1116352408,
			1899447441,
			3049323471,
			3921009573,
			961987163,
			1508970993,
			2453635748,
			2870763221,
			3624381080,
			310598401,
			607225278,
			1426881987,
			1925078388,
			2162078206,
			2614888103,
			3248222580,
			3835390401,
			4022224774,
			264347078,
			604807628,
			770255983,
			1249150122,
			1555081692,
			1996064986,
			2554220882,
			2821834349,
			2952996808,
			3210313671,
			3336571891,
			3584528711,
			113926993,
			338241895,
			666307205,
			773529912,
			1294757372,
			1396182291,
			1695183700,
			1986661051,
			2177026350,
			2456956037,
			2730485921,
			2820302411,
			3259730800,
			3345764771,
			3516065817,
			3600352804,
			4094571909,
			275423344,
			430227734,
			506948616,
			659060556,
			883997877,
			958139571,
			1322822218,
			1537002063,
			1747873779,
			1955562222,
			2024104815,
			2227730452,
			2361852424,
			2428436474,
			2756734187,
			3204031479,
			3329325298,
		},
		nil,
	)
}

// Return true when `tgt-desc` and `minos` statically guarantee optional ARMv8.0 / mandatory ARMv8.1 CRC32
// (macOS, iOS simulator, or iOS with `--minos >= 16`; iOS `< 16` includes A7/A8/A9 which lack CRC32).
// local
func xaBeA64StaticCrc32P(tgtDesc any, minos any) any {
	if (tgtDesc == nil) {
		return nil
	} else {
		os := xaTgtOs(tgtDesc)
		if (alEqual(os, "darwin") || alEqual(os, "ios-sim")) {
			return true
		} else if alEqual(os, "ios") {
			return (xaBeA64MinosMajor(minos) >= 16)
		} else {
			return nil
		}
	}
}

// Emit AArch64 hardware feature flags, optional SHA-256 K64 table, and CPU-override env prefixes.
// local
func xaBeA64RtDataHwTailOpts(tgtDesc any, minos any, shaniP any) any {
	appleP := alAnd((!(tgtDesc == nil)), func() any { return xaTgtAppleP(tgtDesc) })
	crc32P := xaBeA64StaticCrc32P(tgtDesc, minos)
	return xaAppendFast(
		[]any{
			[]any{alSym("lbl"), "rt_has_avx2_fma"},
			[]any{alSym("u64"), 1},
			[]any{alSym("lbl"), "rt_has_sha_ni"},
			[]any{alSym("u64"), func() any { if alTruthy(appleP) { return 1 }; return 0 }()},
			[]any{alSym("lbl"), "rt_has_sse42"},
			[]any{
				alSym("u64"),
				func() any {
					if alTruthy(crc32P) {
						return 1
					} else if ((!(tgtDesc == nil)) && alTruthy(xaTgtLinuxKernelP(tgtDesc))) {
						return 0
					} else {
						return 2
					}
				}(),
			},
		},
		xaAppendFast(
			func() any {
				if alTruthy(shaniP) {
					return []any{
						[]any{alSym("align16")},
						[]any{alSym("lbl"), "a64_sha256_k64"},
						[]any{alSym("bytes"), xaBeA64Sha256K64Bytes()},
					}
				} else {
					return nil
				}
			}(),
			xaAppendFast(
				xaBeA64RtPackedCstrData("a64_env_crc32", "ALIEN_A64_CRC32="),
				xaAppendFast(
					xaBeA64RtPackedCstrData("a64_env_sha2", "ALIEN_A64_SHA2="),
					xaBeA64RtPackedCstrData("a64_env_noshani", "ALIEN_NO_SHA_NI="),
				),
			),
		),
	)
}

// Emit AArch64 hardware feature flags, SHA-256 K64 table, and Linux/Android CPU-override env prefixes for
// `tgt-desc` and `minos` (`rt_has_sha_ni=1` on Apple arm64; `rt_has_sse42=1` only when static CRC32 is guaranteed).
// local
func xaBeA64RtDataHwTail(tgtDesc any, minos any) any {
	return xaBeA64RtDataHwTailOpts(tgtDesc, minos, true)
}

// Emit core RW runtime data layout parameterized by `tgt-desc` and `minos` for static Apple HW feature baselines.
func xaBeA64RtDataGlobalsBaseTgt(tgtDesc any, minos any) any {
	return xaAppendFast(xaBeA64RtDataGlobalsBaseCore(), xaBeA64RtDataHwTail(tgtDesc, minos))
}

// Emit core RW runtime data layout with default Linux/Android conservative HW flags (probed at startup).
func xaBeA64RtDataGlobalsBase() any {
	return xaBeA64RtDataGlobalsBaseTgt(nil, nil)
}

// Emit the core RW runtime data layout: GC-scanned static root slots (`rt_static_roots_start..end`),
// symbol/actor/peer/unix-fd tables, thread-pool state, and CLI option globals.
// local
func xaBeA64RtDataGlobalsBaseCore() any {
	return []any{
		[]any{alSym("align8")},
		[]any{alSym("lbl"), "a64_static_roots_start"},
		[]any{alSym("lbl"), "rt_static_roots_start"},
		[]any{alSym("lbl"), "rt_val_t"},
		[]any{alSym("u64"), 7},
		[]any{alSym("lbl"), "rt_user_cli_list"},
		[]any{alSym("u64"), 7},
		[]any{alSym("lbl"), "rt_cli_call_args"},
		[]any{alSym("u64"), 7},
		[]any{alSym("lbl"), "rt_ffi_state_root"},
		[]any{alSym("u64"), 7},
		[]any{alSym("lbl"), "rt_static_roots_end"},
		[]any{alSym("lbl"), "rt_cli_argc"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_cli_argv"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_cli_envp"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_main_stk_limit"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_nur_rsv_base"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_nur_rsv_end"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_arena_epoch_gen"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_const_frozen"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_perm_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_perm_ptr"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_perm_end"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_sym_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_sym_buckets"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_hash_seed"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_semi_size"},
		[]any{alSym("u64"), 33554432},
		[]any{alSym("lbl"), "rt_multicore_active"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_weak_swept"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_node_id"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_next_local_id"},
		[]any{alSym("u64"), 2},
		[]any{alSym("lbl"), "rt_ffi_handle_next_gen"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_actor_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_actor_buckets"},
		[]any{alSym("zeros"), 8192},
		[]any{alSym("lbl"), "rt_mon_fl_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_mon_freelist"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_msg_slab_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_msg_slab_head"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_msg_slab_cnt"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_xf_blk_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_xf_blk_head"},
		[]any{alSym("zeros"), 40},
		[]any{alSym("lbl"), "rt_xf_blk_cnt"},
		[]any{alSym("zeros"), 40},
		[]any{alSym("lbl"), "rt_dead_thr_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_dead_thr_head"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_inited"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_nworkers"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_wake_seq"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l0_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l0_job"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l0_gen"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l0_done"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l0_scratch"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l0_inline_job"},
		[]any{alSym("zeros"), 2112},
		[]any{alSym("lbl"), "rt_pool_l1_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l1_job"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l1_done"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l1_helpers"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_l1_inline_job"},
		[]any{alSym("zeros"), 320},
		[]any{alSym("lbl"), "rt_pool_fut_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_fut_ring"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_fut_head"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_pool_fut_tail"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_peer_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_peer_buckets"},
		[]any{alSym("zeros"), 2048},
		[]any{alSym("lbl"), "rt_listen_fd"},
		[]any{alSym("u64"), -1},
		[]any{alSym("lbl"), "rt_ext_bytes_default_reg"},
		[]any{alSym("bytes"), "TYBTXE2R"},
		[]any{alSym("u64"), 549755813889},
		[]any{alSym("u64"), 0},
		[]any{alSym("u64"), 1},
		[]any{alSym("u64"), 1},
		[]any{alSym("u64"), 536870912},
		[]any{alSym("u64"), 0},
		[]any{alSym("zeros"), 24},
		[]any{alSym("u64"), 1},
		[]any{alSym("zeros"), 40},
		[]any{alSym("lbl"), "rt_ext_bytes_reg_ptr"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_ext_bytes_state"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_mut_bytes_gen"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_listen_port"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_tcp_conn_cnt"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_remote_pend"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_cpend_next"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_conn_pend"},
		[]any{alSym("zeros"), 2048},
		[]any{alSym("lbl"), "rt_hs_next"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_hs_slots"},
		[]any{alSym("zeros"), 256},
		[]any{alSym("lbl"), "rt_ux_fd_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_ux_fd_generation"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_unix_fd_tab"},
		[]any{alSym("zeros"), 32768},
		[]any{alSym("lbl"), "rt_shm_generation"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_shm_tab"},
		[]any{alSym("zeros"), 2048},
		[]any{alSym("lbl"), "rt_proc_lock"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_proc_generation"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_rl_stdin_poison"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_media_hw_flags"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_proc_tab"},
		[]any{alSym("zeros"), 2048},
		[]any{alSym("lbl"), "rt_mmap_tab"},
		[]any{alSym("zeros"), 8208},
		[]any{alSym("lbl"), "rt_uring_tab"},
		[]any{alSym("zeros"), 8208},
		[]any{alSym("lbl"), "rt_slab_pool"},
		[]any{alSym("zeros"), 536},
		[]any{alSym("lbl"), "rt_opt_sbworker"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_call_cstr"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_out_cstr"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_outelf_cstr"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_outelfhex_cstr"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_jit_cstr"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_bench"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_gcstats"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_raw"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_fmtprog"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_profile"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_profjson"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_compd"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_rinit"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_rstep"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_rreply"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_tsep"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_opt_sfile"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "a64_bench_t0"},
		[]any{alSym("zeros"), 16},
		[]any{alSym("lbl"), "a64_bench_t1"},
		[]any{alSym("zeros"), 16},
	}
}

// Emit core runtime globals followed by an empty `rt_jit_symtab` terminator.
func xaBeA64RtDataGlobals() any {
	return xaAppendFast(
		xaBeA64RtDataGlobalsBase(),
		[]any{[]any{alSym("lbl"), "rt_jit_symtab"}, []any{alSym("u64"), 0}, []any{alSym("u64"), 0}},
	)
}

// Emit NUL-terminated C string names for every exported symbol in `rt_jit_symtab`.
func xaBeA64RtJsymStrsLoop(syms any, idx any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		cstr := xaBeA64RtCstrData(alCat(".La_jsym_", alStr(idx)), alHead(syms))
		return xaBeA64RtJsymStrsLoop(alTail(syms), alWrap((idx + 1)), xaRevPrepend(cstr, acc))
	}
}

// Emit `(name-ptr, symbol-addr)` pairs terminated by `(0, 0)` for the in-process AArch64 JIT symbol table.
func xaBeA64RtJsymEntsLoop(syms any, idx any, acc any) any {
	if (syms == nil) {
		return reverse(alCons([]any{alSym("u64"), 0}, alCons([]any{alSym("u64"), 0}, acc)))
	} else {
		clbl := alCat(".La_jsym_", alStr(idx))
		return xaBeA64RtJsymEntsLoop(
			alTail(syms),
			alWrap((idx + 1)),
			alCons([]any{alSym("addr"), alHead(syms)}, alCons([]any{alSym("addr"), clbl}, acc)),
		)
	}
}

// Build the complete `rt_jit_symtab` data section prefixed with the `__xa_arch_a64` architecture sentinel.
func xaBeA64RtJitSymtabData(syms any) any {
	s0 := xaRevPrepend(xaBeA64RtCstrData(".La_jsym_arch", "__xa_arch_a64"), nil)
	s1 := reverse(xaBeA64RtJsymStrsLoop(syms, 0, s0))
	hdr := []any{
		[]any{alSym("align8")},
		[]any{alSym("lbl"), "rt_jit_symtab"},
		[]any{alSym("addr"), ".La_jsym_arch"},
		[]any{alSym("u64"), 1},
	}
	ents := xaBeA64RtJsymEntsLoop(syms, 0, nil)
	return xaAppendFast(s1, xaAppendFast(hdr, ents))
}

// Assemble all static runtime `.data` forms (core strings, empty string, globals, builtin closures, and JIT symtab)
// with `tgt-desc` and `minos` selecting static Apple HW feature baselines.
func xaBeA64RtDataForOptsTgt(bcloRefs any, jitSyms any, tgtDesc any, minos any) any {
	bcloData := func() any { if (bcloRefs == nil) { return nil }; return xaBeA64RtBcloDataLoop(bcloRefs, xaAirRtBcloTable(), map[any]any{}, nil) }()
	symtabData := func() any {
		if (jitSyms == nil) {
			return []any{
				[]any{alSym("align8")},
				[]any{alSym("lbl"), "rt_jit_symtab"},
				[]any{alSym("u64"), 0},
				[]any{alSym("u64"), 0},
			}
		} else {
			return xaBeA64RtJitSymtabData(jitSyms)
		}
	}()
	return xaAppendFast(
		[]any{
			[]any{alSym("align8")},
			[]any{alSym("lbl"), "a64_str_t_raw"},
			[]any{alSym("bytes"), "t"},
			[]any{alSym("zeros"), 7},
			[]any{alSym("lbl"), "a64_str_ok_raw"},
			[]any{alSym("bytes"), "ok"},
			[]any{alSym("zeros"), 6},
			[]any{alSym("lbl"), "a64_str_err_raw"},
			[]any{alSym("bytes"), "err"},
			[]any{alSym("zeros"), 5},
			[]any{alSym("lbl"), "rt_str_empty"},
			[]any{alSym("u64"), 6160},
			[]any{alSym("u64"), 0},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_val_empty_str"},
			[]any{alSym("u64"), 7},
		},
		xaAppendFast(
			xaBeA64RtDataStrs(),
			xaAppendFast(xaBeA64RtDataGlobalsBaseTgt(tgtDesc, minos), xaAppendFast(bcloData, symtabData)),
		),
	)
}

// Assemble all static runtime `.data` forms with default Linux/Android conservative HW flags.
func xaBeA64RtDataForOpts(bcloRefs any, jitSyms any) any {
	return xaBeA64RtDataForOptsTgt(bcloRefs, jitSyms, nil, nil)
}

// Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
// handle table, init error buffer) for relocatable AArch64 objects; the 8 KiB futex parking table only on Apple
// targets. Static zero-libc ELF binaries never reference any of them.
func xaBeA64RtDataPal(appleP any) any {
	return xaAppendFast(
		[]any{
			[]any{alSym("align8")},
			[]any{alSym("lbl"), "rt_perm_chunk_head"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_lifecycle_lock"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_init_state"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_err_active"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_init_owner"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_tc_count"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_tc_key"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_thr_live"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_stopping"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_pool_stop"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_orphan_msgs"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_has_fsgsbase"},
			[]any{alSym("u64"), 0},
			[]any{alSym("lbl"), "rt_lib_pool_thr"},
			[]any{alSym("zeros"), 128},
			[]any{alSym("lbl"), "rt_lib_init_errbuf"},
			[]any{alSym("zeros"), 256},
		},
		func() any {
			if alTruthy(appleP) {
				return []any{
					[]any{alSym("align16")},
					[]any{alSym("lbl"), "rt_pal_futex_table"},
					[]any{alSym("zeros"), 8192},
				}
			} else {
				return nil
			}
		}(),
	)
}

// Assemble static runtime `.data` forms for a given builtin closure set without JIT symbols.
func xaBeA64RtDataFor(bcloRefs any) any {
	return xaBeA64RtDataForOpts(bcloRefs, nil)
}

// Assemble minimal static runtime `.data` forms with no extra builtin closures or JIT symbols.
func xaBeA64RtData() any {
	return xaBeA64RtDataFor(nil)
}

// Emit the Linux AArch64 `_start` entrypoint and raw CLI helpers: parses `--gc-size`/`--sandbox-worker`,
// mmaps TC (`x28`/TPIDR_EL0) and 4 MiB nursery, runs `xa_init_program`, and dispatches `xa-cli-main` or `--call`/`--jit-aln`/`--bench`/`--gc-stats`.
func xaBeA64TrampStartIr() any {
	return xaBeA64TrampStartIrOpts(nil)
}

// Emit `_start` and the CLI dispatcher for AArch64 Linux ELFs (`cli-main-p` drops generic CLI, `dd-p` keeps `--` scan).
func xaBeA64TrampStartIrOptsDd(cliMainP any, ddP any) any {
	return xaAppendFast(
		xaBeA64TrampStartIrP1(),
		xaAppendFast(
			xaBeA64TrampStartIrP2(),
			xaAppendFast(
				xaBeA64TrampStartIrP3Opts(cliMainP, ddP),
				func() any {
					if alTruthy(cliMainP) {
						return xaBeA64TrampStartExitIr()
					} else {
						return xaAppendFast(
							xaBeA64TrampStartCliScanIr(),
							xaAppendFast(
								xaBeA64TrampStartIrP4(),
								xaAppendFast(
									xaBeA64TrampStartIrP5(),
									xaAppendFast(
										xaBeA64TrampStartIrP6(),
										xaAppendFast(
											xaBeA64TrampStartIrP7(),
											xaAppendFast(xaBeA64TrampStartIrP8(), xaBeA64TrampStartIrP9()),
										),
									),
								),
							),
						)
					}
				}(),
			),
		),
	)
}

// Omit generic dispatch when the export table is known to contain the custom CLI entry.
func xaBeA64TrampStartIrOpts(cliMainP any) any {
	return xaBeA64TrampStartIrOptsDd(cliMainP, true)
}

// Part 1 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: Helper: a64_cstr_eq(x0=s1, x1=s2) -> x0=1|0.
// local
func xaBeA64TrampStartIrP1() any {
	return []any{
		[]any{alSym("lbl"), "a64_cstr_eq"},
		[]any{alSym("movz"), 2, 0, 0},
		[]any{alSym("lbl"), ".La_ceq_lp"},
		[]any{alSym("ldr-rb"), 3, 0, 2, 0},
		[]any{alSym("ldr-rb"), 4, 1, 2, 0},
		[]any{alSym("cmp-r"), 3, 4},
		[]any{alSym("bcond"), "ne", ".La_ceq_no"},
		[]any{alSym("add-i"), 2, 2, 1},
		[]any{alSym("cbnz"), 3, ".La_ceq_lp"},
		[]any{alSym("movz"), 0, 1, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".La_ceq_no"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "a64_write_cstr_raw"},
		[]any{alSym("movn"), 2, 0, 0},
		[]any{alSym("lbl"), ".La_wcr_lp"},
		[]any{alSym("add-i"), 2, 2, 1},
		[]any{alSym("ldr-rb"), 3, 1, 2, 0},
		[]any{alSym("cbnz"), 3, ".La_wcr_lp"},
		[]any{alSym("movz"), 8, 64, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "a64_write_u64"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("str-x"), 0, 31, 0},
		[]any{alSym("mov-rr"), 3, 29},
		[]any{alSym("movz"), 4, 10, 0},
		[]any{alSym("movz"), 5, 0, 0},
		[]any{alSym("lbl"), ".La_wu_lp"},
		[]any{alSym("udiv"), 6, 1, 4},
		[]any{alSym("msub"), 7, 6, 4, 1},
		[]any{alSym("add-i"), 7, 7, 48},
		[]any{alSym("sub-i"), 3, 3, 1},
		[]any{alSym("str-b"), 7, 3, 0},
		[]any{alSym("add-i"), 5, 5, 1},
		[]any{alSym("mov-rr"), 1, 6},
		[]any{alSym("cbnz"), 1, ".La_wu_lp"},
		[]any{alSym("lbl"), ".La_wu_pad"},
		[]any{alSym("cmp-r"), 5, 2},
		[]any{alSym("bcond"), "ge", ".La_wu_wr"},
		[]any{alSym("movz"), 7, 48, 0},
		[]any{alSym("sub-i"), 3, 3, 1},
		[]any{alSym("str-b"), 7, 3, 0},
		[]any{alSym("add-i"), 5, 5, 1},
		[]any{alSym("b"), ".La_wu_pad"},
		[]any{alSym("lbl"), ".La_wu_wr"},
		[]any{alSym("ldr-x"), 0, 31, 0},
		[]any{alSym("mov-rr"), 1, 3},
		[]any{alSym("mov-rr"), 2, 5},
		[]any{alSym("movz"), 8, 64, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "_start"},
		[]any{alSym("ldr-x"), 19, 31, 0},
		[]any{alSym("add-i"), 20, 31, 8},
		[]any{alSym("adr-lbl"), 16, "rt_cli_argc"},
		[]any{alSym("str-x"), 19, 16, 0},
		[]any{alSym("adr-lbl"), 16, "rt_cli_argv"},
		[]any{alSym("str-x"), 20, 16, 0},
		[]any{alSym("add-i"), 0, 19, 1},
		[]any{alSym("add-r-lsl"), 0, 20, 0, 3},
		[]any{alSym("adr-lbl"), 16, "rt_cli_envp"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("bl"), "a64_detect_cpu_features"},
		[]any{alSym("movz"), 21, 64, 1},
		[]any{alSym("movz"), 23, 0, 0},
		[]any{alSym("movz"), 22, 1, 0},
		[]any{alSym("lbl"), ".La_m4a_arg_lp"},
		[]any{alSym("cmp-r"), 22, 19},
		[]any{alSym("bcond"), "ge", ".La_m4a_arg_dn"},
		[]any{alSym("add-r-lsl"), 9, 20, 22, 3},
		[]any{alSym("ldr-x"), 9, 9, 0},
		[]any{alSym("cmp-i"), 9, 0},
		[]any{alSym("bcond"), "eq", ".La_m4a_arg_dn"},
		[]any{alSym("ldr-b"), 0, 9, 0},
		[]any{alSym("cmp-i"), 0, 45},
		[]any{alSym("bcond"), "ne", ".La_m4a_arg_nx"},
		[]any{alSym("ldr-b"), 0, 9, 1},
		[]any{alSym("cmp-i"), 0, 45},
		[]any{alSym("bcond"), "eq", ".La_m4a_arg_dd"},
		[]any{alSym("cmp-i"), 0, 115},
		[]any{alSym("bcond"), "ne", ".La_m4a_arg_nx"},
		[]any{alSym("ldr-b"), 0, 9, 2},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_m4a_arg_sz"},
		[]any{alSym("b"), ".La_m4a_arg_nx"},
		[]any{alSym("lbl"), ".La_m4a_arg_dd"},
		[]any{alSym("ldr-b"), 0, 9, 2},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_m4a_arg_dn"},
		[]any{alSym("mov-rr"), 0, 9},
		[]any{alSym("adr-lbl"), 1, "a64_fl_sbworker"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_m4a_chk_gcsz"},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("adr-lbl"), 17, "rt_opt_sbworker"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("b"), ".La_m4a_arg_nx"},
		[]any{alSym("lbl"), ".La_m4a_chk_gcsz"},
		[]any{alSym("mov-rr"), 0, 9},
		[]any{alSym("adr-lbl"), 1, "a64_fl_gcsize"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "ne", ".La_m4a_arg_sz"},
		[]any{alSym("mov-rr"), 0, 9},
		[]any{alSym("adr-lbl"), 1, "a64_fl_gcthresh"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "ne", ".La_m4a_arg_sz"},
		[]any{alSym("b"), ".La_m4a_arg_nx"},
		[]any{alSym("lbl"), ".La_m4a_arg_sz"},
		[]any{alSym("add-i"), 22, 22, 1},
		[]any{alSym("cmp-r"), 22, 19},
		[]any{alSym("bcond"), "ge", ".La_m4a_arg_dn"},
		[]any{alSym("add-r-lsl"), 9, 20, 22, 3},
	}
}

// Part 2 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), continuing into: Allocate 131072B TC via mmap (syscall 222 on Linux AArch64).
// local
func xaBeA64TrampStartIrP2() any {
	return []any{
		[]any{alSym("ldr-x"), 9, 9, 0},
		[]any{alSym("cmp-i"), 9, 0},
		[]any{alSym("bcond"), "eq", ".La_m4a_arg_dn"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("movz"), 1, 0, 0},
		[]any{alSym("movz"), 3, 10, 0},
		[]any{alSym("movz"), 4, 16384, 1},
		[]any{alSym("lbl"), ".La_m4a_num_lp"},
		[]any{alSym("add-r"), 16, 9, 1},
		[]any{alSym("ldr-b"), 2, 16, 0},
		[]any{alSym("cmp-i"), 2, 48},
		[]any{alSym("bcond"), "lt", ".La_m4a_num_dn"},
		[]any{alSym("cmp-i"), 2, 57},
		[]any{alSym("bcond"), "gt", ".La_m4a_num_dn"},
		[]any{alSym("cmp-i"), 1, 18},
		[]any{alSym("bcond"), "lt", ".La_m4a_num_dig"},
		[]any{alSym("mov-rr"), 0, 4},
		[]any{alSym("b"), ".La_m4a_num_nx"},
		[]any{alSym("lbl"), ".La_m4a_num_dig"},
		[]any{alSym("sub-i"), 2, 2, 48},
		[]any{alSym("mul"), 0, 0, 3},
		[]any{alSym("add-r"), 0, 0, 2},
		[]any{alSym("cmp-r"), 0, 4},
		[]any{alSym("bcond"), "le", ".La_m4a_num_nx"},
		[]any{alSym("mov-rr"), 0, 4},
		[]any{alSym("lbl"), ".La_m4a_num_nx"},
		[]any{alSym("add-i"), 1, 1, 1},
		[]any{alSym("b"), ".La_m4a_num_lp"},
		[]any{alSym("lbl"), ".La_m4a_num_dn"},
		[]any{alSym("cmp-i"), 1, 0},
		[]any{alSym("bcond"), "eq", ".La_m4a_arg_nx"},
		[]any{alSym("movz"), 3, 1, 1},
		[]any{alSym("cmp-r"), 0, 3},
		[]any{alSym("bcond"), "cs", ".La_m4a_num_ok"},
		[]any{alSym("mov-rr"), 0, 3},
		[]any{alSym("lbl"), ".La_m4a_num_ok"},
		[]any{alSym("add-i"), 0, 0, 4095},
		[]any{alSym("and-bm"), 21, 0, 52, 51},
		[]any{alSym("movz"), 23, 1, 0},
		[]any{alSym("lbl"), ".La_m4a_arg_nx"},
		[]any{alSym("add-i"), 22, 22, 1},
		[]any{alSym("b"), ".La_m4a_arg_lp"},
		[]any{alSym("lbl"), ".La_m4a_arg_dn"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("movz"), 1, 2, 1},
		[]any{alSym("movz"), 2, 3, 0},
		[]any{alSym("movz"), 3, 34, 0},
		[]any{alSym("movn"), 4, 0, 0},
		[]any{alSym("movz"), 5, 0, 0},
		[]any{alSym("movz"), 8, 222, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "le", ".La_m4a_oom"},
		[]any{alSym("mov-rr"), 28, 0},
		[]any{alSym("str-x"), 28, 28, 0},
		[]any{alSym("msr-tpidr"), 28},
		[]any{alSym("add-i12"), 16, 28, 15},
		[]any{alSym("movz"), 17, 7, 0},
		[]any{alSym("str-x"), 17, 16, 4040},
		[]any{alSym("mov-rr"), 0, 21},
		[]any{alSym("bl"), "rt_w1s_init_heap"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "le", ".La_m4a_oom"},
		[]any{alSym("add-r"), 1, 0, 21},
		[]any{alSym("str-x"), 0, 28, 16},
		[]any{alSym("str-x"), 1, 28, 24},
		[]any{alSym("str-x"), 21, 28, 32},
		[]any{alSym("mov-rr"), 27, 0},
		[]any{alSym("mov-rr"), 26, 1},
		[]any{alSym("cmp-i"), 23, 0},
		[]any{alSym("bcond"), "eq", ".La_m4a_semi_ok"},
		[]any{alSym("adr-lbl"), 16, "rt_semi_size"},
		[]any{alSym("str-x"), 21, 16, 0},
		[]any{alSym("lbl"), ".La_m4a_semi_ok"},
		[]any{alSym("mov-rr"), 0, 31},
		[]any{alSym("sub-i12"), 0, 0, 1536},
		[]any{alSym("str-x"), 0, 28, 504},
		[]any{alSym("adr-lbl"), 0, "rt_str_empty"},
		[]any{alSym("add-i"), 0, 0, 2},
		[]any{alSym("adr-lbl"), 16, "rt_val_empty_str"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("movz"), 29, 0, 0},
		[]any{alSym("movz"), 30, 0, 0},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 4, 0},
		[]any{alSym("stur-x"), 16, 29, -8},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -16},
		[]any{alSym("stur-x"), 16, 29, -24},
		[]any{alSym("stur-x"), 16, 29, -32},
		[]any{alSym("stur-x"), 16, 29, -40},
		[]any{alSym("movz"), 19, 7, 0},
		[]any{alSym("movz"), 20, 7, 0},
		[]any{alSym("movz"), 21, 7, 0},
		[]any{alSym("movz"), 22, 7, 0},
	}
}

// Initialize telemetry, the top-level program and argv, then look up the custom CLI entry.
// local
func xaBeA64TrampStartIrP3Opts(cliMainP any, ddP any) any {
	return xaAppendFast(
		[]any{
			[]any{alSym("bl"), "rt_sigaction_ign_pipe"},
			[]any{alSym("bl"), "rt_init_main_stk"},
			[]any{alSym("bl"), "rt_cli_env_telemetry"},
			[]any{alSym("tbz"), 0, 0, ".La_env_nogc"},
			[]any{alSym("movz"), 16, 1, 0},
			[]any{alSym("adr-lbl"), 17, "a64_opt_gcstats"},
			[]any{alSym("str-x"), 16, 17, 0},
			[]any{alSym("lbl"), ".La_env_nogc"},
			[]any{alSym("tbz"), 0, 1, ".La_env_noprof"},
			[]any{alSym("movz"), 16, 1, 0},
			[]any{alSym("adr-lbl"), 17, "a64_opt_profile"},
			[]any{alSym("str-x"), 16, 17, 0},
			[]any{alSym("adr-lbl"), 17, "a64_opt_profjson"},
			[]any{alSym("str-x"), 16, 17, 0},
			[]any{alSym("lbl"), ".La_env_noprof"},
			[]any{alSym("adr-lbl"), 0, "a64_str_t_raw"},
			[]any{alSym("movz"), 1, 1, 0},
			[]any{alSym("bl"), "rt_intern_buf"},
			[]any{alSym("adr-lbl"), 16, "rt_val_t"},
			[]any{alSym("str-x"), 0, 16, 0},
		},
		xaAppendFast(
			func() any {
				if alTruthy(ddP) {
					return []any{
						[]any{alSym("movz"), 23, 1, 0},
						[]any{alSym("adr-lbl"), 16, "rt_cli_argc"},
						[]any{alSym("ldr-x"), 24, 16, 0},
						[]any{alSym("adr-lbl"), 16, "rt_cli_argv"},
						[]any{alSym("ldr-x"), 25, 16, 0},
						[]any{alSym("lbl"), ".La_cli_dd_find"},
						[]any{alSym("cmp-r"), 23, 24},
						[]any{alSym("bcond"), "ge", ".La_cli_dd_done"},
						[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
						[]any{alSym("ldr-x"), 0, 16, 0},
						[]any{alSym("cmp-i"), 0, 0},
						[]any{alSym("bcond"), "eq", ".La_cli_dd_done"},
						[]any{alSym("adr-lbl"), 1, "a64_fl_dashdash"},
						[]any{alSym("bl"), "a64_cstr_eq"},
						[]any{alSym("cmp-i"), 0, 0},
						[]any{alSym("bcond"), "ne", ".La_cli_dd_found"},
						[]any{alSym("add-i"), 23, 23, 1},
						[]any{alSym("b"), ".La_cli_dd_find"},
						[]any{alSym("lbl"), ".La_cli_dd_found"},
						[]any{alSym("add-i"), 23, 23, 1},
						[]any{alSym("sub-i"), 24, 24, 1},
						[]any{alSym("lbl"), ".La_cli_dd_build"},
						[]any{alSym("cmp-r"), 24, 23},
						[]any{alSym("bcond"), "lt", ".La_cli_dd_done"},
						[]any{alSym("add-r-lsl"), 16, 25, 24, 3},
						[]any{alSym("ldr-x"), 0, 16, 0},
						[]any{alSym("bl"), "rt_w1s_str_from_cstr"},
						[]any{alSym("adr-lbl"), 16, "rt_user_cli_list"},
						[]any{alSym("ldr-x"), 1, 16, 0},
						[]any{alSym("bl"), "rt_b_cons"},
						[]any{alSym("adr-lbl"), 16, "rt_user_cli_list"},
						[]any{alSym("str-x"), 0, 16, 0},
						[]any{alSym("sub-i"), 24, 24, 1},
						[]any{alSym("b"), ".La_cli_dd_build"},
						[]any{alSym("lbl"), ".La_cli_dd_done"},
					}
				} else {
					return nil
				}
			}(),
			[]any{
				[]any{alSym("bl"), "xa_init_program"},
				[]any{alSym("bl"), "rt_freeze_const_globals"},
				[]any{alSym("adr-lbl"), 16, "rt_opt_sbworker"},
				[]any{alSym("ldr-x"), 16, 16, 0},
				[]any{alSym("cmp-i"), 16, 0},
				[]any{alSym("bcond"), "eq", ".La_cli_sbw_done"},
				[]any{alSym("bl"), "rt_sandbox_worker_main"},
				[]any{alSym("b"), ".La_cli_exit0"},
				[]any{alSym("lbl"), ".La_cli_sbw_done"},
				[]any{alSym("adr-lbl"), 0, "xa_exports_table"},
				[]any{alSym("adr-lbl"), 1, "a64_cstr_xa_cli_main"},
				[]any{alSym("bl"), "rt_find_export"},
				[]any{alSym("cmp-i"), 0, 0},
				[]any{
					alSym("bcond"),
					"eq",
					func() any { if alTruthy(cliMainP) { return ".La_cli_exit0" }; return ".La_cli_nocli" }(),
				},
				[]any{alSym("movz"), 1, 0, 0},
				[]any{alSym("mov-rr"), 2, 31},
				[]any{alSym("bl"), "rt_call_clo"},
				[]any{alSym("mov-rr"), 25, 0},
				[]any{alSym("b"), ".La_cli_after_call"},
			},
		),
	)
}

// Without a custom CLI, validate and scan the native runtime options.
// local
func xaBeA64TrampStartCliScanIr() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_nocli"},
		[]any{alSym("bl"), "rt_cli_validate_flags"},
		[]any{alSym("movz"), 23, 1, 0},
		[]any{alSym("adr-lbl"), 16, "rt_cli_argc"},
		[]any{alSym("ldr-x"), 24, 16, 0},
		[]any{alSym("adr-lbl"), 16, "rt_cli_argv"},
		[]any{alSym("ldr-x"), 25, 16, 0},
		[]any{alSym("lbl"), ".La_cli_fl_lp"},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_fl_dn"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_fl_dn"},
		[]any{alSym("adr-lbl"), 1, "a64_fl_dashdash"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "ne", ".La_cli_fl_dn"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_gcstats"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_gcsz"},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("adr-lbl"), 17, "a64_opt_gcstats"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
	}
}

// Part 4 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --gc-size / --gc-thresh / -s (skip value).
// local
func xaBeA64TrampStartIrP4() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_chk_gcsz"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 9, 16, 0},
		[]any{alSym("ldr-b"), 0, 9, 0},
		[]any{alSym("cmp-i"), 0, 45},
		[]any{alSym("bcond"), "ne", ".La_cli_chk_raw"},
		[]any{alSym("ldr-b"), 0, 9, 1},
		[]any{alSym("cmp-i"), 0, 115},
		[]any{alSym("bcond"), "ne", ".La_cli_chk_gcsz2"},
		[]any{alSym("ldr-b"), 0, 9, 2},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_skip_val"},
		[]any{alSym("b"), ".La_cli_chk_raw"},
		[]any{alSym("lbl"), ".La_cli_chk_gcsz2"},
		[]any{alSym("mov-rr"), 0, 9},
		[]any{alSym("adr-lbl"), 1, "a64_fl_gcsize"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "ne", ".La_cli_skip_val"},
		[]any{alSym("mov-rr"), 0, 9},
		[]any{alSym("adr-lbl"), 1, "a64_fl_gcthresh"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_raw"},
		[]any{alSym("lbl"), ".La_cli_skip_val"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_raw"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_raw"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_call"},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("adr-lbl"), 17, "a64_opt_raw"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_call"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_call"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_arg"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_call_cstr"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_arg"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_arg"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_iarg"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("bl"), "rt_w1s_str_from_cstr"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_iarg"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_intarg"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_args"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("bl"), "rt_w1s_str_from_cstr"},
		[]any{alSym("bl"), "rt_b_string_to_number"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
	}
}

// Part 5 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --args.
// local
func xaBeA64TrampStartIrP5() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_chk_args"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_args"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_bench"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("bl"), "rt_w1s_str_from_cstr"},
		[]any{alSym("bl"), "rt_b_parse_lisp"},
		[]any{alSym("bl"), "rt_cli_args_list"},
		[]any{alSym("stur-x"), 0, 29, -32},
		[]any{alSym("lbl"), ".La_cli_args_lp"},
		[]any{alSym("ldur-x"), 0, 29, -32},
		[]any{alSym("and-bm"), 16, 0, 0, 2},
		[]any{alSym("cmp-i"), 16, 1},
		[]any{alSym("bcond"), "ne", ".La_cli_fl_nx"},
		[]any{alSym("bl"), "rt_b_car"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("ldur-x"), 0, 29, -32},
		[]any{alSym("bl"), "rt_b_cdr"},
		[]any{alSym("stur-x"), 0, 29, -32},
		[]any{alSym("b"), ".La_cli_args_lp"},
		[]any{alSym("lbl"), ".La_cli_chk_bench"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_bench"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_filearg"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 9, 16, 0},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("movz"), 1, 0, 0},
		[]any{alSym("movz"), 3, 10, 0},
		[]any{alSym("lbl"), ".La_cli_bn_lp"},
		[]any{alSym("add-r"), 16, 9, 1},
		[]any{alSym("ldr-b"), 2, 16, 0},
		[]any{alSym("cmp-i"), 2, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_bn_dn"},
		[]any{alSym("sub-i"), 2, 2, 48},
		[]any{alSym("cmp-i"), 2, 9},
		[]any{alSym("bcond"), "hi", ".La_cli_bad"},
		[]any{alSym("mul"), 0, 0, 3},
		[]any{alSym("add-r"), 0, 0, 2},
		[]any{alSym("add-i"), 1, 1, 1},
		[]any{alSym("cmp-i"), 1, 18},
		[]any{alSym("bcond"), "hi", ".La_cli_bad"},
		[]any{alSym("b"), ".La_cli_bn_lp"},
		[]any{alSym("lbl"), ".La_cli_bn_dn"},
		[]any{alSym("cmp-i"), 1, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_bad"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_bench"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_filearg"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_filearg"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "ne", ".La_cli_do_filearg"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_filearg2"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_alnfilearg"},
		[]any{alSym("lbl"), ".La_cli_do_filearg"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("bl"), "rt_cli_file_arg"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_alnfilearg"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_alnfilearg"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_alnmanifest"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("bl"), "rt_cli_aln_file_arg"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
	}
}

// Part 6 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --aln-manifest.
// local
func xaBeA64TrampStartIrP6() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_chk_alnmanifest"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_alnmanifest"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_out"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("bl"), "rt_cli_aln_manifest"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("bl"), "rt_b_cons"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_out"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_out"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_outelf"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_out_cstr"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_outelf"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_outelf"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_outelfhex"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_outelf_cstr"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_outelfhex"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_outelfhex"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_jitaln"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_outelfhex_cstr"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_jitaln"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_jitaln"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_prof"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_jit_cstr"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_prof"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_profile"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_profj"},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("adr-lbl"), 17, "a64_opt_profile"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_profj"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_profjson"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_fmtprog"},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("adr-lbl"), 17, "a64_opt_profile"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("adr-lbl"), 17, "a64_opt_profjson"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_fmtprog"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_fmtprog"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_compd"},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("adr-lbl"), 17, "a64_opt_fmtprog"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
	}
}

// Part 7 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: --compile-daemon.
// local
func xaBeA64TrampStartIrP7() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_chk_compd"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_compd"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_rinit"},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("adr-lbl"), 17, "a64_opt_compd"},
		[]any{alSym("str-x"), 16, 17, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_rinit"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_rinit"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_rstep"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_rinit"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_rstep"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_rstep"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_rreply"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_rstep"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_rreply"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_rreply"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_tsep"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_rreply"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_tsep"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_tsep"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_sfile"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_tsep"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("b"), ".La_cli_fl_nx"},
		[]any{alSym("lbl"), ".La_cli_chk_sfile"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 1, "a64_fl_sfile"},
		[]any{alSym("bl"), "a64_cstr_eq"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_fl_nx"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("cmp-r"), 23, 24},
		[]any{alSym("bcond"), "ge", ".La_cli_bad"},
		[]any{alSym("add-r-lsl"), 16, 25, 23, 3},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_sfile"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("lbl"), ".La_cli_fl_nx"},
		[]any{alSym("add-i"), 23, 23, 1},
		[]any{alSym("b"), ".La_cli_fl_lp"},
		[]any{alSym("lbl"), ".La_cli_fl_dn"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("bl"), "rt_b_reverse"},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("movz"), 25, 7, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_compd"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_dorepl"},
		[]any{alSym("bl"), "rt_cli_run_comp_daemon"},
		[]any{alSym("b"), ".La_cli_after_call"},
	}
}

// Part 8 of 9 of the `xa-be-a64-tramp-start-ir` instruction list (concatenated in order), starting at: Dispatch --repl-init if specified.
// local
func xaBeA64TrampStartIrP8() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_chk_dorepl"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_rinit"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_dojit"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_rstep"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_rreply"},
		[]any{alSym("ldr-x"), 2, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_tsep"},
		[]any{alSym("ldr-x"), 3, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_sfile"},
		[]any{alSym("ldr-x"), 4, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_raw"},
		[]any{alSym("ldr-x"), 5, 16, 0},
		[]any{alSym("bl"), "rt_cli_run_repl"},
		[]any{alSym("b"), ".La_cli_after_call"},
		[]any{alSym("lbl"), ".La_cli_chk_dojit"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_jit_cstr"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_docall"},
		[]any{alSym("bl"), "rt_cli_aln_file_arg"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_call_cstr"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 2, 16, 0},
		[]any{alSym("bl"), "rt_w2s_jit_cli_exec"},
		[]any{alSym("stur-x"), 0, 29, -24},
		[]any{alSym("adr-lbl"), 16, "a64_opt_call_cstr"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("cmp-i"), 1, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_after_call"},
		[]any{alSym("b"), ".La_cli_print_res"},
		[]any{alSym("lbl"), ".La_cli_chk_docall"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_call_cstr"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("cmp-i"), 1, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_after_call"},
		[]any{alSym("adr-lbl"), 0, "xa_exports_table"},
		[]any{alSym("bl"), "rt_find_export"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_bad_call"},
		[]any{alSym("stur-x"), 0, 29, -16},
		[]any{alSym("adr-lbl"), 16, "a64_opt_bench"},
		[]any{alSym("ldr-x"), 23, 16, 0},
		[]any{alSym("cmp-i"), 23, 0},
		[]any{alSym("bcond"), "gt", ".La_cli_have_it"},
		[]any{alSym("movz"), 23, 1, 0},
		[]any{alSym("lbl"), ".La_cli_have_it"},
		[]any{alSym("mov-rr"), 24, 23},
		[]any{alSym("adr-lbl"), 16, "a64_opt_bench"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "le", ".La_cli_blp"},
		[]any{alSym("movz"), 0, 1, 0},
		[]any{alSym("adr-lbl"), 1, "a64_bench_t0"},
		[]any{alSym("movz"), 8, 113, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("lbl"), ".La_cli_blp"},
		[]any{alSym("ldur-x"), 0, 29, -16},
		[]any{alSym("adr-lbl"), 16, "rt_cli_call_args"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("bl"), "rt_apply_list"},
		[]any{alSym("stur-x"), 0, 29, -24},
		[]any{alSym("sub-i"), 23, 23, 1},
		[]any{alSym("cmp-i"), 23, 0},
		[]any{alSym("bcond"), "gt", ".La_cli_blp"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_bench"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "le", ".La_cli_print_res"},
		[]any{alSym("movz"), 0, 1, 0},
		[]any{alSym("adr-lbl"), 1, "a64_bench_t1"},
		[]any{alSym("movz"), 8, 113, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("adr-lbl"), 16, "a64_bench_t0"},
		[]any{alSym("adr-lbl"), 17, "a64_bench_t1"},
		[]any{alSym("ldr-x"), 0, 17, 0},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("sub-r"), 0, 0, 1},
		[]any{alSym("movz"), 2, 51712, 0},
		[]any{alSym("movk"), 2, 15258, 1},
		[]any{alSym("mul"), 0, 0, 2},
		[]any{alSym("ldr-x"), 1, 17, 8},
		[]any{alSym("ldr-x"), 2, 16, 8},
		[]any{alSym("sub-r"), 1, 1, 2},
		[]any{alSym("add-r"), 0, 0, 1},
		[]any{alSym("movz"), 2, 1000, 0},
		[]any{alSym("mul"), 1, 24, 2},
		[]any{alSym("udiv"), 0, 0, 1},
		[]any{alSym("udiv"), 23, 0, 2},
		[]any{alSym("msub"), 24, 23, 2, 0},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_bench_pfx"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("mov-rr"), 1, 23},
		[]any{alSym("movz"), 2, 1, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_dot"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("mov-rr"), 1, 24},
		[]any{alSym("movz"), 2, 3, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_nl"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
	}
}

// Emit/print the generic call result, clean up any JIT buffer, then emit the common epilogue.
// local
func xaBeA64TrampStartIrP9() any {
	return xaAppendFast(xaBeA64TrampStartResultIr(), xaBeA64TrampStartExitIr())
}

// Emit the generic dispatcher's result and release any CLI-owned JIT buffer.
// local
func xaBeA64TrampStartResultIr() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_print_res"},
		[]any{alSym("ldur-x"), 0, 29, -24},
		[]any{alSym("adr-lbl"), 16, "a64_opt_fmtprog"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("cmp-i"), 1, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_use_raw"},
		[]any{alSym("movz"), 1, 2, 0},
		[]any{alSym("b"), ".La_cli_raw_ok"},
		[]any{alSym("lbl"), ".La_cli_use_raw"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_raw"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("lbl"), ".La_cli_raw_ok"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_out_cstr"},
		[]any{alSym("ldr-x"), 2, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_outelf_cstr"},
		[]any{alSym("ldr-x"), 3, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_outelfhex_cstr"},
		[]any{alSym("ldr-x"), 4, 16, 0},
		[]any{alSym("bl"), "rt_cli_emit_result"},
		[]any{alSym("bl"), "rt_w2s_jit_cli_cleanup"},
	}
}

// Share profile/GC reports, process exit, and startup failure handling across CLI layouts.
// local
func xaBeA64TrampStartExitIr() any {
	return []any{
		[]any{alSym("lbl"), ".La_cli_after_call"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_profile"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("adr-lbl"), 16, "a64_opt_profjson"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("orr-r"), 16, 0, 1},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_chk_gcst"},
		[]any{alSym("mov-rr"), 0, 1},
		[]any{alSym("bl"), "rt_print_profile"},
		[]any{alSym("lbl"), ".La_cli_chk_gcst"},
		[]any{alSym("adr-lbl"), 16, "a64_opt_gcstats"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_cli_exit_ret"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_gccoll_pfx"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("ldr-x"), 1, 28, 144},
		[]any{alSym("ldr-x"), 2, 28, 152},
		[]any{alSym("add-r"), 1, 1, 2},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("movz"), 2, 1, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_gc_minor"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("ldr-x"), 1, 28, 144},
		[]any{alSym("movz"), 2, 1, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_gc_major"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("ldr-x"), 1, 28, 152},
		[]any{alSym("movz"), 2, 1, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_gc_alloc"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("ldr-x"), 1, 28, 160},
		[]any{alSym("ldr-x"), 2, 28, 16},
		[]any{alSym("sub-r"), 3, 27, 2},
		[]any{alSym("add-r"), 1, 1, 3},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("movz"), 2, 1, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_gc_live"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("ldr-x"), 1, 28, 168},
		[]any{alSym("movz"), 2, 1, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_gc_wswept"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("adr-lbl"), 16, "rt_weak_swept"},
		[]any{alSym("ldr-x"), 1, 16, 0},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("movz"), 2, 1, 0},
		[]any{alSym("bl"), "a64_write_u64"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_nl"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("lbl"), ".La_cli_exit_ret"},
		[]any{alSym("and-bm"), 16, 25, 0, 2},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "ne", ".La_cli_exit0"},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("asrv"), 0, 25, 16},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("lbl"), ".La_cli_exit0"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("lbl"), ".La_cli_bad_call"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_bad_call"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 1, 0},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("lbl"), ".La_cli_bad"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_bad_cli"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("lbl"), ".La_m4a_oom"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("adr-lbl"), 1, "a64_msg_init_oom"},
		[]any{alSym("bl"), "a64_write_cstr_raw"},
		[]any{alSym("movz"), 0, 1, 0},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
	}
}

// Emit hand-written AArch64 low-level runtime trampolines: `rt_gc_entry`, `rt_call_clo`,
// `rt_call_clo_vec` (fixed tail-jump + variadic counted frame), and `rt_clone_thread` (Linux clone syscall 220).
func xaBeA64TrampCoreIr() any {
	return xaAppendFast(
		xaBeA64TrampCoreIrP1(),
		xaAppendFast(
			xaBeA64TrampCoreIrP2(),
			xaAppendFast(
				xaBeA64TrampCoreIrP3(),
				xaAppendFast(xaBeA64TrampCoreIrP4(), xaBeA64TrampCoreIrP5()),
			),
		),
	)
}

// Part 1 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: GC entrypoint (counted N=4 frame saving x19..x22).
// local
func xaBeA64TrampCoreIrP1() any {
	return []any{
		[]any{alSym("lbl"), "rt_gc_entry"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 4, 0},
		[]any{alSym("stp-off"), 19, 16, 29, -2},
		[]any{alSym("stp-off"), 21, 20, 29, -4},
		[]any{alSym("stur-x"), 22, 29, -40},
		[]any{alSym("bl"), "rt_gc_run"},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("ldp-off"), 22, 21, 29, -5},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_call_clo"},
		[]any{alSym("and-bm"), 16, 0, 0, 2},
		[]any{alSym("cmp-i"), 16, 4},
		[]any{alSym("bcond"), "ne", "rt_err_notfn"},
		[]any{alSym("ldur-x"), 10, 0, 4},
		[]any{alSym("ldur-x"), 11, 0, 12},
		[]any{alSym("cmn-i"), 11, 1},
		[]any{alSym("bcond"), "ne", ".La_cclo_fixed"},
		[]any{alSym("mov-rr"), 9, 0},
		[]any{alSym("mov-rr"), 0, 1},
		[]any{alSym("mov-rr"), 1, 2},
		[]any{alSym("br"), 10},
		[]any{alSym("lbl"), ".La_cclo_fixed"},
		[]any{alSym("cmp-r"), 1, 11},
		[]any{alSym("bcond"), "ne", "rt_err_arity_clo"},
		[]any{alSym("mov-rr"), 9, 0},
		[]any{alSym("cmp-i"), 1, 8},
		[]any{alSym("bcond"), "le", ".La_cclo_regs"},
		[]any{alSym("sub-i"), 12, 1, 8},
		[]any{alSym("cmp-i"), 12, 1024},
		[]any{alSym("bcond"), "hi", "rt_err_arity"},
		[]any{alSym("str-x"), 12, 28, 200},
		[]any{alSym("add-i"), 13, 28, 512},
		[]any{alSym("add-i"), 14, 2, 64},
		[]any{alSym("movz"), 15, 0, 0},
		[]any{alSym("lbl"), ".La_cclo_xloop"},
		[]any{alSym("cmp-r"), 15, 12},
		[]any{alSym("bcond"), "cs", ".La_cclo_regs"},
		[]any{alSym("add-r-lsl"), 16, 14, 15, 3},
		[]any{alSym("ldr-x"), 17, 16, 0},
		[]any{alSym("add-r-lsl"), 16, 13, 15, 3},
		[]any{alSym("str-x"), 17, 16, 0},
		[]any{alSym("add-i"), 15, 15, 1},
		[]any{alSym("b"), ".La_cclo_xloop"},
		[]any{alSym("lbl"), ".La_cclo_regs"},
		[]any{alSym("mov-rr"), 12, 2},
		[]any{alSym("mov-rr"), 13, 1},
		[]any{alSym("cmp-i"), 13, 1},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 0, 12, 0},
		[]any{alSym("cmp-i"), 13, 2},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 1, 12, 8},
		[]any{alSym("cmp-i"), 13, 3},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 2, 12, 16},
		[]any{alSym("cmp-i"), 13, 4},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 3, 12, 24},
		[]any{alSym("cmp-i"), 13, 5},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 4, 12, 32},
		[]any{alSym("cmp-i"), 13, 6},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 5, 12, 40},
		[]any{alSym("cmp-i"), 13, 7},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 6, 12, 48},
		[]any{alSym("cmp-i"), 13, 8},
		[]any{alSym("bcond"), "lt", ".La_cclo_go"},
		[]any{alSym("ldr-x"), 7, 12, 56},
		[]any{alSym("lbl"), ".La_cclo_go"},
		[]any{alSym("br"), 10},
		[]any{alSym("lbl"), "rt_tail_guard"},
		[]any{alSym("adr-lbl"), 12, "rt_tail_guard_ret"},
		[]any{alSym("cmp-r"), 30, 12},
		[]any{alSym("bcond"), "ne", ".La_tg_push_new"},
		[]any{alSym("cbz"), 11, ".La_tg_go"},
		[]any{alSym("cmp-i"), 11, 1},
		[]any{alSym("bcond"), "ne", ".La_tg_upd_b"},
		[]any{alSym("ldur-x"), 14, 29, -16},
		[]any{alSym("movz"), 15, 65532, 0},
		[]any{alSym("movk"), 15, 255, 1},
		[]any{alSym("and-r"), 13, 14, 15},
		[]any{alSym("ubfm"), 13, 13, 39, 38},
		[]any{alSym("ubfm"), 14, 14, 24, 63},
		[]any{alSym("ubfm"), 14, 14, 40, 39},
		[]any{alSym("orr-r"), 14, 14, 13},
		[]any{alSym("movz"), 15, 256, 1},
		[]any{alSym("orr-r"), 14, 14, 15},
		[]any{alSym("stur-x"), 14, 29, -16},
		[]any{alSym("b"), ".La_tg_go"},
		[]any{alSym("lbl"), ".La_tg_upd_b"},
	}
}

// Part 2 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: code in 2..23: set bit `code` in mask_B.
// local
func xaBeA64TrampCoreIrP2() any {
	return []any{
		[]any{alSym("movz"), 13, 1, 0},
		[]any{alSym("lslv"), 13, 13, 11},
		[]any{alSym("ldur-x"), 14, 29, -16},
		[]any{alSym("orr-r"), 14, 14, 13},
		[]any{alSym("stur-x"), 14, 29, -16},
		[]any{alSym("lbl"), ".La_tg_go"},
		[]any{alSym("br"), 10},
		[]any{alSym("lbl"), ".La_tg_push_new"},
		[]any{alSym("cbz"), 11, ".La_tg_push"},
		[]any{alSym("cmp-i"), 11, 1},
		[]any{alSym("bcond"), "ne", ".La_tg_init_b"},
		[]any{alSym("movz"), 11, 256, 1},
		[]any{alSym("b"), ".La_tg_push"},
		[]any{alSym("lbl"), ".La_tg_init_b"},
		[]any{alSym("movz"), 13, 1, 0},
		[]any{alSym("lslv"), 11, 13, 11},
		[]any{alSym("lbl"), ".La_tg_push"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 16},
		[]any{alSym("movz"), 16, 0, 0},
		[]any{alSym("stur-x"), 16, 29, -8},
		[]any{alSym("stur-x"), 11, 29, -16},
		[]any{alSym("blr"), 10},
		[]any{alSym("lbl"), "rt_tail_guard_ret"},
		[]any{alSym("ldur-x"), 14, 29, -16},
		[]any{alSym("movz"), 15, 65532, 0},
		[]any{alSym("movk"), 15, 255, 1},
		[]any{alSym("and-r"), 12, 14, 15},
		[]any{alSym("movz"), 11, 0, 0},
		[]any{alSym("lbl"), ".La_tg_p1_lp"},
		[]any{alSym("cbz"), 12, ".La_tg_p2"},
		[]any{alSym("tbz"), 12, 0, ".La_tg_p1_sk"},
		[]any{alSym("bl"), "rt_tail_guard_chk"},
		[]any{alSym("lbl"), ".La_tg_p1_sk"},
		[]any{alSym("ubfm"), 12, 12, 1, 63},
		[]any{alSym("add-i"), 11, 11, 1},
		[]any{alSym("b"), ".La_tg_p1_lp"},
		[]any{alSym("lbl"), ".La_tg_p2"},
		[]any{alSym("tbz"), 14, 24, ".La_tg_p3"},
		[]any{alSym("movz"), 11, 1, 0},
		[]any{alSym("bl"), "rt_tail_guard_chk"},
		[]any{alSym("lbl"), ".La_tg_p3"},
		[]any{alSym("ubfm"), 12, 14, 25, 63},
		[]any{alSym("movz"), 11, 0, 0},
		[]any{alSym("lbl"), ".La_tg_p3_lp"},
		[]any{alSym("cbz"), 12, ".La_tg_done"},
		[]any{alSym("tbz"), 12, 0, ".La_tg_p3_sk"},
		[]any{alSym("bl"), "rt_tail_guard_chk"},
		[]any{alSym("lbl"), ".La_tg_p3_sk"},
		[]any{alSym("ubfm"), 12, 12, 1, 63},
		[]any{alSym("add-i"), 11, 11, 1},
		[]any{alSym("b"), ".La_tg_p3_lp"},
		[]any{alSym("lbl"), ".La_tg_done"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_tail_guard_chk"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("cbz"), 11, ".La_tg_ok"},
		[]any{alSym("cmp-i"), 11, 1},
		[]any{alSym("bcond"), "ne", ".La_tg_c6"},
		[]any{alSym("and-bm"), 17, 0, 0, 2},
		[]any{alSym("cbz"), 17, ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_i64_val"},
		[]any{alSym("lbl"), ".La_tg_c6"},
		[]any{alSym("cmp-i"), 11, 6},
		[]any{alSym("bcond"), "ne", ".La_tg_c17"},
		[]any{alSym("cmp-i"), 0, 7},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("and-bm"), 17, 0, 0, 2},
		[]any{alSym("cmp-i"), 17, 1},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_c17"},
		[]any{alSym("cmp-i"), 11, 17},
		[]any{alSym("bcond"), "ne", ".La_tg_c7"},
		[]any{alSym("and-bm"), 17, 0, 0, 2},
		[]any{alSym("cbz"), 17, ".La_tg_ok"},
		[]any{alSym("cmp-i"), 17, 6},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("cmp-i"), 17, 5},
		[]any{alSym("bcond"), "ne", "rt_err_type"},
		[]any{alSym("ldur-x"), 17, 0, -5},
		[]any{alSym("and-bm"), 17, 17, 61, 4},
		[]any{alSym("cmp-i"), 17, 216},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_c7"},
		[]any{alSym("cmp-i"), 11, 7},
		[]any{alSym("bcond"), "ne", ".La_tg_tags"},
		[]any{alSym("and-bm"), 17, 0, 0, 2},
		[]any{alSym("cmp-i"), 17, 5},
		[]any{alSym("bcond"), "ne", "rt_err_type"},
		[]any{alSym("ldur-x"), 17, 0, -5},
		[]any{alSym("and-bm"), 17, 17, 61, 4},
		[]any{alSym("cmp-i"), 17, 104},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("cmp-i"), 17, 120},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("cmp-i"), 17, 152},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_tags"},
		[]any{alSym("and-bm"), 17, 0, 0, 2},
		[]any{alSym("cmp-i"), 11, 3},
		[]any{alSym("bcond"), "ne", ".La_tg_t4"},
		[]any{alSym("cmp-i"), 17, 2},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_t4"},
		[]any{alSym("cmp-i"), 11, 4},
		[]any{alSym("bcond"), "ne", ".La_tg_t5"},
		[]any{alSym("cmp-i"), 17, 3},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_t5"},
		[]any{alSym("cmp-i"), 11, 5},
		[]any{alSym("bcond"), "ne", ".La_tg_t9"},
	}
}

// Part 3 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), continuing into: Vector closure trampoline: rt_call_clo_vec(x0=clo, x1=args_vec) -> x0...
// local
func xaBeA64TrampCoreIrP3() any {
	return []any{
		[]any{alSym("cmp-i"), 17, 1},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_t9"},
		[]any{alSym("cmp-i"), 11, 9},
		[]any{alSym("bcond"), "ne", ".La_tg_t18"},
		[]any{alSym("cmp-i"), 17, 4},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_t18"},
		[]any{alSym("cmp-i"), 11, 18},
		[]any{alSym("bcond"), "ne", ".La_tg_sub"},
		[]any{alSym("cmp-i"), 17, 6},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_sub"},
		[]any{alSym("cmp-i"), 17, 5},
		[]any{alSym("bcond"), "ne", "rt_err_type"},
		[]any{alSym("ldur-x"), 17, 0, -5},
		[]any{alSym("and-bm"), 17, 17, 61, 4},
		[]any{alSym("cmp-i"), 11, 2},
		[]any{alSym("bcond"), "ne", ".La_tg_s8"},
		[]any{alSym("cmp-i"), 17, 216},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s8"},
		[]any{alSym("cmp-i"), 11, 8},
		[]any{alSym("bcond"), "ne", ".La_tg_s10"},
		[]any{alSym("cmp-i"), 17, 168},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s10"},
		[]any{alSym("cmp-i"), 11, 10},
		[]any{alSym("bcond"), "ne", ".La_tg_s11"},
		[]any{alSym("cmp-i"), 17, 200},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s11"},
		[]any{alSym("cmp-i"), 11, 11},
		[]any{alSym("bcond"), "ne", ".La_tg_s12"},
		[]any{alSym("cmp-i"), 17, 72},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s12"},
		[]any{alSym("cmp-i"), 11, 12},
		[]any{alSym("bcond"), "ne", ".La_tg_s13"},
		[]any{alSym("cmp-i"), 17, 136},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s13"},
		[]any{alSym("cmp-i"), 11, 13},
		[]any{alSym("bcond"), "ne", ".La_tg_s14"},
		[]any{alSym("cmp-i"), 17, 56},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s14"},
		[]any{alSym("cmp-i"), 11, 14},
		[]any{alSym("bcond"), "ne", ".La_tg_s15"},
		[]any{alSym("cmp-i"), 17, 88},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s15"},
		[]any{alSym("cmp-i"), 11, 15},
		[]any{alSym("bcond"), "ne", ".La_tg_s16"},
		[]any{alSym("cmp-i"), 17, 184},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s16"},
		[]any{alSym("cmp-i"), 11, 16},
		[]any{alSym("bcond"), "ne", ".La_tg_s19"},
		[]any{alSym("cmp-i"), 17, 248},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s19"},
		[]any{alSym("cmp-i"), 11, 19},
		[]any{alSym("bcond"), "ne", ".La_tg_s20"},
		[]any{alSym("cmp-i"), 17, 176},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s20"},
		[]any{alSym("cmp-i"), 11, 20},
		[]any{alSym("bcond"), "ne", ".La_tg_s21"},
		[]any{alSym("cmp-i"), 17, 120},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s21"},
		[]any{alSym("cmp-i"), 11, 21},
		[]any{alSym("bcond"), "ne", ".La_tg_s22"},
		[]any{alSym("cmp-i"), 17, 152},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s22"},
		[]any{alSym("cmp-i"), 11, 22},
		[]any{alSym("bcond"), "ne", ".La_tg_s23"},
		[]any{alSym("cmp-i"), 17, 64},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_s23"},
		[]any{alSym("cmp-i"), 11, 23},
		[]any{alSym("bcond"), "ne", "rt_err_type"},
		[]any{alSym("cmp-i"), 17, 96},
		[]any{alSym("bcond"), "eq", ".La_tg_ok"},
		[]any{alSym("b"), "rt_err_type"},
		[]any{alSym("lbl"), ".La_tg_ok"},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_call_clo_vec"},
		[]any{alSym("and-bm"), 16, 0, 0, 2},
		[]any{alSym("cmp-i"), 16, 4},
		[]any{alSym("bcond"), "ne", "rt_err_notfn"},
		[]any{alSym("and-bm"), 16, 1, 0, 2},
		[]any{alSym("cmp-i"), 16, 5},
		[]any{alSym("bcond"), "ne", "rt_err_not_vec"},
		[]any{alSym("ldur-x"), 16, 1, -5},
		[]any{alSym("and-bm"), 16, 16, 61, 4},
		[]any{alSym("cmp-i"), 16, 104},
		[]any{alSym("bcond"), "ne", "rt_err_not_vec"},
		[]any{alSym("ldur-x"), 10, 0, 4},
		[]any{alSym("ldur-x"), 11, 0, 12},
		[]any{alSym("ldur-x"), 12, 1, 3},
		[]any{alSym("add-i"), 13, 1, 11},
		[]any{alSym("cmp-i"), 12, 1032},
		[]any{alSym("bcond"), "hi", "rt_err_arity"},
		[]any{alSym("cmn-i"), 11, 1},
		[]any{alSym("bcond"), "eq", ".La_ccv_var"},
	}
}

// Part 4 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: Fixed-arity tail-jump path.
// local
func xaBeA64TrampCoreIrP4() any {
	return []any{
		[]any{alSym("cmp-r"), 12, 11},
		[]any{alSym("bcond"), "ne", ".La_ccv_arerr"},
		[]any{alSym("mov-rr"), 9, 0},
		[]any{alSym("cmp-i"), 12, 8},
		[]any{alSym("bcond"), "le", ".La_ccv_regs"},
		[]any{alSym("sub-i"), 14, 12, 8},
		[]any{alSym("str-x"), 14, 28, 200},
		[]any{alSym("add-i"), 15, 28, 512},
		[]any{alSym("add-i"), 16, 13, 64},
		[]any{alSym("movz"), 17, 0, 0},
		[]any{alSym("lbl"), ".La_ccv_xlp"},
		[]any{alSym("cmp-r"), 17, 14},
		[]any{alSym("bcond"), "cs", ".La_ccv_regs"},
		[]any{alSym("add-r-lsl"), 0, 16, 17, 3},
		[]any{alSym("ldr-x"), 1, 0, 0},
		[]any{alSym("add-r-lsl"), 0, 15, 17, 3},
		[]any{alSym("str-x"), 1, 0, 0},
		[]any{alSym("add-i"), 17, 17, 1},
		[]any{alSym("b"), ".La_ccv_xlp"},
		[]any{alSym("lbl"), ".La_ccv_regs"},
		[]any{alSym("cmp-i"), 12, 1},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 0, 13, 0},
		[]any{alSym("cmp-i"), 12, 2},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 1, 13, 8},
		[]any{alSym("cmp-i"), 12, 3},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 2, 13, 16},
		[]any{alSym("cmp-i"), 12, 4},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 3, 13, 24},
		[]any{alSym("cmp-i"), 12, 5},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 4, 13, 32},
		[]any{alSym("cmp-i"), 12, 6},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 5, 13, 40},
		[]any{alSym("cmp-i"), 12, 7},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 6, 13, 48},
		[]any{alSym("cmp-i"), 12, 8},
		[]any{alSym("bcond"), "lt", ".La_ccv_go"},
		[]any{alSym("ldr-x"), 7, 13, 56},
		[]any{alSym("lbl"), ".La_ccv_go"},
		[]any{alSym("br"), 10},
		[]any{alSym("lbl"), ".La_ccv_arerr"},
		[]any{alSym("mov-rr"), 1, 12},
		[]any{alSym("b"), "rt_err_arity_clo"},
		[]any{alSym("lbl"), ".La_ccv_var"},
		[]any{alSym("orr-bm"), 14, 12, 0, 0},
		[]any{alSym("add-i"), 15, 14, 1},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("lslv"), 15, 15, 16},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_ccv_stk_ok"},
		[]any{alSym("add-i"), 16, 16, 16},
		[]any{alSym("add-r"), 16, 16, 15},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("lbl"), ".La_ccv_stk_ok"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-ext"), 31, 31, 15},
		[]any{alSym("stur-x"), 14, 29, -8},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -16},
		[]any{alSym("movz"), 15, 0, 0},
		[]any{alSym("lbl"), ".La_ccv_vlp"},
		[]any{alSym("cmp-r"), 15, 12},
		[]any{alSym("bcond"), "cs", ".La_ccv_vcall"},
		[]any{alSym("add-r-lsl"), 16, 13, 15, 3},
		[]any{alSym("ldr-x"), 17, 16, 0},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("lslv"), 16, 15, 16},
		[]any{alSym("add-ext"), 16, 31, 16},
		[]any{alSym("str-x"), 17, 16, 0},
		[]any{alSym("add-i"), 15, 15, 1},
		[]any{alSym("b"), ".La_ccv_vlp"},
		[]any{alSym("lbl"), ".La_ccv_vcall"},
		[]any{alSym("mov-rr"), 9, 0},
		[]any{alSym("mov-rr"), 0, 12},
		[]any{alSym("mov-rr"), 1, 31},
		[]any{alSym("blr"), 10},
		[]any{alSym("ldr-x"), 16, 28, 224},
		[]any{alSym("cmp-r"), 16, 29},
		[]any{alSym("bcond"), "ne", ".La_ccv_nomv"},
		[]any{alSym("ldr-x"), 16, 29, 0},
		[]any{alSym("str-x"), 16, 28, 224},
		[]any{alSym("lbl"), ".La_ccv_nomv"},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_clone_thread"},
		[]any{alSym("and-bm"), 2, 2, 60, 59},
		[]any{alSym("sub-i"), 9, 2, 32},
		[]any{alSym("str-x"), 0, 9, 0},
		[]any{alSym("str-x"), 1, 9, 8},
		[]any{alSym("str-x"), 3, 9, 16},
		[]any{alSym("str-x"), 31, 9, 24},
	}
}

// Part 5 of 5 of the `xa-be-a64-tramp-core-ir` instruction list (concatenated in order), starting at: clone(CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_...
// local
func xaBeA64TrampCoreIrP5() any {
	return []any{
		[]any{alSym("movz"), 0, 3840, 0},
		[]any{alSym("movk"), 0, 5, 1},
		[]any{alSym("mov-rr"), 1, 9},
		[]any{alSym("movz"), 2, 0, 0},
		[]any{alSym("movz"), 3, 0, 0},
		[]any{alSym("movz"), 4, 0, 0},
		[]any{alSym("movz"), 8, 220, 0},
		[]any{alSym("svc"), 0},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "eq", ".La_clone_child"},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".La_clone_child"},
		[]any{alSym("ldr-x"), 9, 31, 0},
		[]any{alSym("ldr-x"), 0, 31, 8},
		[]any{alSym("ldr-x"), 28, 31, 16},
		[]any{alSym("add-i"), 31, 31, 32},
		[]any{alSym("msr-tpidr"), 28},
		[]any{alSym("str-x"), 28, 28, 0},
		[]any{alSym("movz"), 29, 0, 0},
		[]any{alSym("movz"), 19, 7, 0},
		[]any{alSym("movz"), 20, 7, 0},
		[]any{alSym("movz"), 21, 7, 0},
		[]any{alSym("movz"), 22, 7, 0},
		[]any{alSym("ldr-x"), 27, 28, 16},
		[]any{alSym("ldr-x"), 26, 28, 24},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "ne", ".La_clone_sg_ok"},
		[]any{alSym("sub-i12"), 16, 31, 64},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("lbl"), ".La_clone_sg_ok"},
		[]any{alSym("blr"), 9},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("movz"), 8, 93, 0},
		[]any{alSym("svc"), 0},
	}
}

// Emit AArch64 error-boundary and non-local return trampolines: `rt_b_xa_try`, `rt_try_catch`,
// `rt_bad_ret`, and `rt_unwind_return` (saving/restoring callee regs, catch barrier, and arena depth).
func xaBeA64TrampTryIr() any {
	return xaBeA64TrampTryIrOpts(nil)
}

// Emit the AArch64 try trampolines. ffi-p (relocatable objects with C FFI or --lib) also saves TC[70064]
// (ffi-cleanup-top) at try entry in the free frame slot [x29-248] and, when the try catches a trap, unwinds the
// c-str buffers marshaled inside the thunk back to that saved top (static builds keep the plain trampoline).
func xaBeA64TrampTryIrOpts(ffiP any) any {
	return xaAppendFast(
		xaBeA64TrampTryIrA(),
		xaAppendFast(
			func() any {
				if alTruthy(ffiP) {
					return []any{
						[]any{alSym("add-i12"), 16, 28, 17},
						[]any{alSym("ldr-x"), 16, 16, 432},
						[]any{alSym("stur-x"), 16, 29, -248},
					}
				} else {
					return nil
				}
			}(),
			xaAppendFast(
				xaBeA64TrampTryIrB(),
				xaAppendFast(
					func() any { if alTruthy(ffiP) { return xaBeA64TrampTryFfiUnwind() }; return nil }(),
					xaBeA64TrampTryIrC(),
				),
			),
		),
	)
}

// On a caught trap, unwind the c-str cleanup list (TC[70064]) back to the top saved at try entry.
func xaBeA64TrampTryFfiUnwind() any {
	return []any{
		[]any{alSym("add-i12"), 16, 28, 17},
		[]any{alSym("ldr-x"), 16, 16, 432},
		[]any{alSym("ldur-x"), 0, 29, -248},
		[]any{alSym("cmp-r"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_try_noffi"},
		[]any{alSym("bl"), "rt_ffi_cleanup_unwind"},
		[]any{alSym("lbl"), ".La_try_noffi"},
	}
}

// Try trampoline segment A: rt_b_xa_try entry, frame setup, and the callee-saved register and TC state saves.
func xaBeA64TrampTryIrA() any {
	return []any{
		[]any{alSym("lbl"), "rt_b_xa_try"},
		[]any{alSym("ldr-x"), 16, 28, 320},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_try_mok"},
		[]any{alSym("cmp-i"), 16, 3},
		[]any{alSym("bcond"), "ne", ".La_try_nested_err"},
		[]any{alSym("lbl"), ".La_try_mok"},
		[]any{alSym("and-bm"), 16, 0, 0, 2},
		[]any{alSym("cmp-i"), 16, 4},
		[]any{alSym("bcond"), "ne", ".La_try_notfn"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 320},
		[]any{alSym("movz"), 16, 6, 0},
		[]any{alSym("stur-x"), 16, 29, -8},
		[]any{alSym("stur-x"), 19, 29, -16},
		[]any{alSym("stur-x"), 20, 29, -24},
		[]any{alSym("stur-x"), 21, 29, -32},
		[]any{alSym("stur-x"), 22, 29, -40},
		[]any{alSym("stur-x"), 0, 29, -48},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -56},
		[]any{alSym("stur-x"), 23, 29, -64},
		[]any{alSym("stur-x"), 24, 29, -72},
		[]any{alSym("stur-x"), 25, 29, -80},
		[]any{alSym("stur-d"), 8, 29, -88},
		[]any{alSym("stur-d"), 9, 29, -96},
		[]any{alSym("stur-d"), 10, 29, -104},
		[]any{alSym("stur-d"), 11, 29, -112},
		[]any{alSym("stur-d"), 12, 29, -120},
		[]any{alSym("stur-d"), 13, 29, -128},
		[]any{alSym("stur-d"), 14, 29, -136},
		[]any{alSym("stur-d"), 15, 29, -144},
		[]any{alSym("ldr-x"), 16, 28, 320},
		[]any{alSym("stur-x"), 16, 29, -152},
		[]any{alSym("ldr-x"), 16, 28, 344},
		[]any{alSym("stur-x"), 16, 29, -160},
		[]any{alSym("ldr-x"), 16, 28, 352},
		[]any{alSym("stur-x"), 16, 29, -168},
		[]any{alSym("ldr-x"), 16, 28, 360},
		[]any{alSym("stur-x"), 16, 29, -176},
		[]any{alSym("ldr-x"), 16, 28, 376},
		[]any{alSym("stur-x"), 16, 29, -184},
		[]any{alSym("ldr-x"), 16, 28, 384},
		[]any{alSym("stur-x"), 16, 29, -192},
		[]any{alSym("ldr-x"), 16, 28, 392},
		[]any{alSym("stur-x"), 16, 29, -200},
		[]any{alSym("ldr-x"), 16, 28, 208},
		[]any{alSym("stur-x"), 16, 29, -208},
		[]any{alSym("ldr-x"), 16, 28, 224},
		[]any{alSym("stur-x"), 16, 29, -216},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("stur-x"), 16, 29, -224},
		[]any{alSym("ldr-x"), 16, 28, 496},
		[]any{alSym("stur-x"), 16, 29, -240},
		[]any{alSym("add-i12"), 17, 28, 15},
		[]any{alSym("ldr-x"), 16, 17, 4056},
		[]any{alSym("stur-x"), 16, 29, -232},
	}
}

// Try trampoline segment B: catch barrier and handler install, thunk call, normal-return restore, and the
// rt_try_catch TC restore.
func xaBeA64TrampTryIrB() any {
	return xaAppendFast(xaBeA64TrampTryIrBP1(), xaBeA64TrampTryIrBP2())
}

// Part 1 of 2 of the `xa-be-a64-tramp-try-ir-b` instruction list (concatenated in order), continuing into: Install catch barrier record on [x28+208] BEFORE publishing new unwin...
// local
func xaBeA64TrampTryIrBP1() any {
	return []any{
		[]any{alSym("ldr-x"), 16, 17, 1960},
		[]any{alSym("str-x"), 16, 31, 0},
		[]any{alSym("ldr-x"), 16, 17, 4088},
		[]any{alSym("str-x"), 16, 31, 8},
		[]any{alSym("ldr-x"), 16, 17, 1968},
		[]any{alSym("str-x"), 16, 31, 24},
		[]any{alSym("add-i12"), 17, 28, 17},
		[]any{alSym("ldr-x"), 16, 17, 64},
		[]any{alSym("str-x"), 16, 31, 16},
		[]any{alSym("ldr-x"), 16, 17, 24},
		[]any{alSym("str-x"), 16, 31, 32},
		[]any{alSym("ldr-x"), 16, 17, 32},
		[]any{alSym("str-x"), 16, 31, 40},
		[]any{alSym("ldr-x"), 16, 17, 40},
		[]any{alSym("str-x"), 16, 31, 48},
		[]any{alSym("ldr-x"), 16, 17, 48},
		[]any{alSym("str-x"), 16, 31, 56},
		[]any{alSym("ldr-x"), 16, 17, 56},
		[]any{alSym("str-x"), 16, 31, 64},
		[]any{alSym("ldr-x"), 9, 28, 208},
		[]any{alSym("cmp-i"), 9, 0},
		[]any{alSym("bcond"), "eq", ".La_try_cb_zero"},
		[]any{alSym("add-i"), 10, 9, 32},
		[]any{alSym("add-i12"), 11, 28, 15},
		[]any{alSym("add-i"), 11, 11, 1952},
		[]any{alSym("cmp-r"), 10, 11},
		[]any{alSym("bcond"), "ne", ".La_try_cb_nj"},
		[]any{alSym("add-i12"), 10, 28, 16},
		[]any{alSym("add-i"), 10, 10, 1088},
		[]any{alSym("b"), ".La_try_cb_push"},
		[]any{alSym("lbl"), ".La_try_cb_nj"},
		[]any{alSym("add-i12"), 11, 28, 17},
		[]any{alSym("cmp-r"), 10, 11},
		[]any{alSym("bcond"), "cs", "rt_err_catch_depth"},
		[]any{alSym("b"), ".La_try_cb_push"},
		[]any{alSym("lbl"), ".La_try_cb_zero"},
		[]any{alSym("add-i12"), 10, 28, 2},
		[]any{alSym("add-i"), 10, 10, 512},
		[]any{alSym("lbl"), ".La_try_cb_push"},
		[]any{alSym("str-x"), 9, 10, 0},
		[]any{alSym("str-x"), 29, 10, 8},
		[]any{alSym("mov-rr"), 16, 31},
		[]any{alSym("str-x"), 16, 10, 16},
		[]any{alSym("adr-lbl"), 16, "rt_bad_ret"},
		[]any{alSym("str-x"), 16, 10, 24},
		[]any{alSym("str-x"), 10, 28, 208},
		[]any{alSym("str-x"), 29, 28, 344},
		[]any{alSym("mov-rr"), 16, 31},
		[]any{alSym("str-x"), 16, 28, 352},
		[]any{alSym("adr-lbl"), 16, "rt_try_catch"},
		[]any{alSym("str-x"), 16, 28, 360},
		[]any{alSym("str-x"), 23, 28, 376},
		[]any{alSym("str-x"), 24, 28, 384},
		[]any{alSym("str-x"), 25, 28, 392},
		[]any{alSym("add-i12"), 17, 28, 17},
		[]any{alSym("str-x"), 31, 17, 24},
		[]any{alSym("str-x"), 31, 17, 32},
		[]any{alSym("str-x"), 31, 17, 40},
		[]any{alSym("str-x"), 31, 17, 48},
		[]any{alSym("str-x"), 31, 17, 56},
		[]any{alSym("str-x"), 31, 17, 64},
		[]any{alSym("ldr-x"), 16, 28, 400},
		[]any{alSym("add-i12"), 17, 28, 15},
		[]any{alSym("str-x"), 16, 17, 1968},
		[]any{alSym("sub-i12"), 16, 31, 256},
		[]any{alSym("mov-rr"), 17, 31},
		[]any{alSym("cmp-r"), 16, 17},
		[]any{alSym("bcond"), "cc", ".La_try_nw"},
		[]any{alSym("movz"), 16, 0, 0},
		[]any{alSym("lbl"), ".La_try_nw"},
		[]any{alSym("ldr-x"), 17, 28, 504},
		[]any{alSym("cmp-i"), 17, 0},
		[]any{alSym("bcond"), "eq", ".La_try_fok"},
		[]any{alSym("cmp-r"), 16, 17},
		[]any{alSym("bcond"), "cs", ".La_try_fok"},
		[]any{alSym("mov-rr"), 16, 17},
		[]any{alSym("lbl"), ".La_try_fok"},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("str-x"), 16, 28, 320},
		[]any{alSym("ldur-x"), 0, 29, -48},
		[]any{alSym("movz"), 1, 0, 0},
		[]any{alSym("mov-rr"), 2, 31},
		[]any{alSym("bl"), "rt_call_clo"},
	}
}

// Part 2 of 2 of the `xa-be-a64-tramp-try-ir-b` instruction list (concatenated in order), starting at: Normal return.
// local
func xaBeA64TrampTryIrBP2() any {
	return []any{
		[]any{alSym("stur-x"), 0, 29, -48},
		[]any{alSym("ldur-x"), 16, 29, -152},
		[]any{alSym("str-x"), 16, 28, 320},
		[]any{alSym("ldur-x"), 16, 29, -160},
		[]any{alSym("str-x"), 16, 28, 344},
		[]any{alSym("ldur-x"), 16, 29, -168},
		[]any{alSym("str-x"), 16, 28, 352},
		[]any{alSym("ldur-x"), 16, 29, -176},
		[]any{alSym("str-x"), 16, 28, 360},
		[]any{alSym("ldur-x"), 16, 29, -184},
		[]any{alSym("str-x"), 16, 28, 376},
		[]any{alSym("ldur-x"), 16, 29, -192},
		[]any{alSym("str-x"), 16, 28, 384},
		[]any{alSym("ldur-x"), 16, 29, -200},
		[]any{alSym("str-x"), 16, 28, 392},
		[]any{alSym("ldur-x"), 16, 29, -208},
		[]any{alSym("str-x"), 16, 28, 208},
		[]any{alSym("ldur-x"), 16, 29, -216},
		[]any{alSym("str-x"), 16, 28, 224},
		[]any{alSym("ldur-x"), 16, 29, -224},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("ldur-x"), 16, 29, -240},
		[]any{alSym("str-x"), 16, 28, 496},
		[]any{alSym("add-i12"), 17, 28, 15},
		[]any{alSym("ldr-x"), 16, 31, 0},
		[]any{alSym("str-x"), 16, 17, 1960},
		[]any{alSym("ldr-x"), 16, 31, 8},
		[]any{alSym("str-x"), 16, 17, 4088},
		[]any{alSym("ldr-x"), 16, 31, 24},
		[]any{alSym("str-x"), 16, 17, 1968},
		[]any{alSym("add-i12"), 17, 28, 17},
		[]any{alSym("ldr-x"), 16, 31, 16},
		[]any{alSym("str-x"), 16, 17, 64},
		[]any{alSym("ldr-x"), 16, 31, 32},
		[]any{alSym("str-x"), 16, 17, 24},
		[]any{alSym("ldr-x"), 16, 31, 40},
		[]any{alSym("str-x"), 16, 17, 32},
		[]any{alSym("ldr-x"), 16, 31, 48},
		[]any{alSym("str-x"), 16, 17, 40},
		[]any{alSym("ldr-x"), 16, 31, 56},
		[]any{alSym("str-x"), 16, 17, 48},
		[]any{alSym("ldr-x"), 16, 31, 64},
		[]any{alSym("str-x"), 16, 17, 56},
		[]any{alSym("str-x"), 31, 28, 200},
		[]any{alSym("adr-lbl"), 0, "a64_str_ok_raw"},
		[]any{alSym("movz"), 1, 2, 0},
		[]any{alSym("bl"), "rt_intern_buf"},
		[]any{alSym("stur-x"), 0, 29, -56},
		[]any{alSym("b"), ".La_try_mkvec"},
		[]any{alSym("lbl"), "rt_try_catch"},
		[]any{alSym("ldr-x"), 29, 28, 344},
		[]any{alSym("ldr-x"), 16, 28, 352},
		[]any{alSym("mov-rr"), 31, 16},
		[]any{alSym("ldur-x"), 19, 29, -16},
		[]any{alSym("ldur-x"), 20, 29, -24},
		[]any{alSym("ldur-x"), 21, 29, -32},
		[]any{alSym("ldur-x"), 22, 29, -40},
		[]any{alSym("stur-x"), 0, 29, -48},
		[]any{alSym("ldur-x"), 16, 29, -152},
		[]any{alSym("str-x"), 16, 28, 320},
		[]any{alSym("ldur-x"), 16, 29, -160},
		[]any{alSym("str-x"), 16, 28, 344},
		[]any{alSym("ldur-x"), 16, 29, -168},
		[]any{alSym("str-x"), 16, 28, 352},
		[]any{alSym("ldur-x"), 16, 29, -176},
		[]any{alSym("str-x"), 16, 28, 360},
		[]any{alSym("ldur-x"), 16, 29, -184},
		[]any{alSym("str-x"), 16, 28, 376},
		[]any{alSym("ldur-x"), 16, 29, -192},
		[]any{alSym("str-x"), 16, 28, 384},
		[]any{alSym("ldur-x"), 16, 29, -200},
		[]any{alSym("str-x"), 16, 28, 392},
		[]any{alSym("ldur-x"), 16, 29, -208},
		[]any{alSym("str-x"), 16, 28, 208},
		[]any{alSym("ldur-x"), 16, 29, -216},
		[]any{alSym("str-x"), 16, 28, 224},
		[]any{alSym("ldur-x"), 16, 29, -224},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("ldur-x"), 16, 29, -240},
		[]any{alSym("str-x"), 16, 28, 496},
		[]any{alSym("add-i12"), 17, 28, 15},
		[]any{alSym("ldr-x"), 16, 31, 0},
		[]any{alSym("str-x"), 16, 17, 1960},
		[]any{alSym("ldr-x"), 16, 31, 8},
		[]any{alSym("str-x"), 16, 17, 4088},
		[]any{alSym("ldr-x"), 16, 31, 24},
		[]any{alSym("str-x"), 16, 17, 1968},
		[]any{alSym("add-i12"), 17, 28, 17},
		[]any{alSym("ldr-x"), 16, 31, 16},
		[]any{alSym("str-x"), 16, 17, 64},
		[]any{alSym("ldr-x"), 16, 31, 32},
		[]any{alSym("str-x"), 16, 17, 24},
		[]any{alSym("ldr-x"), 16, 31, 40},
		[]any{alSym("str-x"), 16, 17, 32},
		[]any{alSym("ldr-x"), 16, 31, 48},
		[]any{alSym("str-x"), 16, 17, 40},
		[]any{alSym("ldr-x"), 16, 31, 56},
		[]any{alSym("str-x"), 16, 17, 48},
		[]any{alSym("ldr-x"), 16, 31, 64},
		[]any{alSym("str-x"), 16, 17, 56},
		[]any{alSym("str-x"), 31, 28, 200},
	}
}

// Try trampoline segment C: arena unwind, result vector build, epilogue, rt_bad_ret, and rt_unwind_return.
func xaBeA64TrampTryIrC() any {
	return []any{
		[]any{alSym("add-i12"), 16, 28, 15},
		[]any{alSym("ldr-x"), 16, 16, 4056},
		[]any{alSym("ldur-x"), 17, 29, -232},
		[]any{alSym("cmp-r"), 16, 17},
		[]any{alSym("bcond"), "ls", ".La_try_noar"},
		[]any{alSym("mov-rr"), 0, 29},
		[]any{alSym("movz"), 1, 0, 0},
		[]any{alSym("bl"), "rt_arena_unwind_to"},
		[]any{alSym("lbl"), ".La_try_noar"},
		[]any{alSym("adr-lbl"), 0, "a64_str_err_raw"},
		[]any{alSym("movz"), 1, 3, 0},
		[]any{alSym("bl"), "rt_intern_buf"},
		[]any{alSym("stur-x"), 0, 29, -56},
		[]any{alSym("lbl"), ".La_try_mkvec"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("sub-i"), 1, 29, 56},
		[]any{alSym("bl"), "rt_b_vec"},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("ldp-off"), 22, 21, 29, -5},
		[]any{alSym("ldur-x"), 23, 29, -64},
		[]any{alSym("ldp-off"), 25, 24, 29, -10},
		[]any{alSym("ldp-d-off"), 9, 8, 29, -12},
		[]any{alSym("ldp-d-off"), 11, 10, 29, -14},
		[]any{alSym("ldp-d-off"), 13, 12, 29, -16},
		[]any{alSym("ldp-d-off"), 15, 14, 29, -18},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".La_try_notfn"},
		[]any{alSym("adr-lbl"), 0, "a64_d_msg_bad_try"},
		[]any{alSym("add-i"), 0, 0, 2},
		[]any{alSym("b"), "rt_fatal_str"},
		[]any{alSym("lbl"), ".La_try_nested_err"},
		[]any{alSym("adr-lbl"), 0, "a64_d_msg_sb_try"},
		[]any{alSym("add-i"), 0, 0, 2},
		[]any{alSym("b"), "rt_fatal_str"},
		[]any{alSym("lbl"), "rt_bad_ret"},
		[]any{alSym("adr-lbl"), 0, "a64_d_msg_bad_ret"},
		[]any{alSym("add-i"), 0, 0, 2},
		[]any{alSym("b"), "rt_fatal_str"},
		[]any{alSym("lbl"), "rt_unwind_return"},
		[]any{alSym("ldr-x"), 9, 28, 208},
		[]any{alSym("cmp-i"), 9, 0},
		[]any{alSym("bcond"), "eq", "rt_bad_ret"},
		[]any{alSym("add-i12"), 16, 28, 15},
		[]any{alSym("ldr-x"), 16, 16, 4056},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_ur_noarena"},
		[]any{alSym("stp-pre"), 0, 9, 31, -2},
		[]any{alSym("ldr-x"), 0, 9, 8},
		[]any{alSym("mov-rr"), 1, 9},
		[]any{alSym("bl"), "rt_arena_unwind_to"},
		[]any{alSym("ldp-post"), 0, 9, 31, 2},
		[]any{alSym("lbl"), ".La_ur_noarena"},
		[]any{alSym("ldr-x"), 10, 9, 0},
		[]any{alSym("str-x"), 10, 28, 208},
		[]any{alSym("ldr-x"), 29, 9, 8},
		[]any{alSym("ldr-x"), 16, 9, 16},
		[]any{alSym("mov-rr"), 31, 16},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldr-x"), 16, 9, 24},
		[]any{alSym("br"), 16},
	}
}

// Compact non-JIT AArch64 `rt_sb_longjmp` + raw-mode `rt_jit_invoke_tramp` (omits 1.6 KB sandbox JIT handler).
func xaBeA64TrampSbRawIr(sbljP any, shaniP any, crc32cP any, cpuDetP any) any {
	return xaAppendFast(
		func() any {
			if alTruthy(sbljP) {
				return []any{
					[]any{alSym("lbl"), "rt_jit_invoke_tramp"},
					[]any{alSym("cbnz"), 3, ".La_jit_raw_deny"},
					[]any{alSym("mov-rr"), 10, 0},
					[]any{alSym("movz"), 16, 0, 0},
					[]any{alSym("str-x"), 16, 28, 200},
					[]any{alSym("cmp-i"), 1, 8},
					[]any{alSym("bcond"), "gt", "rt_err_arity"},
					[]any{alSym("b"), ".La_cclo_regs"},
					[]any{alSym("lbl"), ".La_jit_raw_deny"},
					[]any{alSym("movz"), 0, 7, 0},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), "rt_sb_longjmp"},
					[]any{alSym("ldr-x"), 29, 28, 344},
					[]any{alSym("ldr-x"), 16, 28, 352},
					[]any{alSym("mov-rr"), 31, 16},
					[]any{alSym("ldr-x"), 23, 28, 376},
					[]any{alSym("ldr-x"), 24, 28, 384},
					[]any{alSym("ldr-x"), 25, 28, 392},
					[]any{alSym("ldr-x"), 16, 28, 360},
					[]any{alSym("br"), 16},
				}
			} else {
				return nil
			}
		}(),
		xaAppendFast(
			func() any { if alTruthy(shaniP) { return xaBeA64TrampSha256HwIr() }; return nil }(),
			xaAppendFast(
				func() any { if alTruthy(crc32cP) { return xaBeA64TrampCrc32cHwIr() }; return nil }(),
				func() any { if alTruthy(cpuDetP) { return xaBeA64TrampCpuDetectIr() }; return nil }(),
			),
		),
	)
}

// Emit AArch64 JIT/sandbox invocation and unwind trampolines plus optional hardware SHA-256, CRC32C, and CPU detect.
func xaBeA64TrampSbIrOptsCpu(shaniP any, crc32cP any, cpuDetP any) any {
	return xaAppendFast(
		xaBeA64TrampSbIrP1(),
		xaAppendFast(
			xaBeA64TrampSbIrP2(),
			xaAppendFast(
				xaBeA64TrampSbIrP3(),
				xaAppendFast(
					xaBeA64TrampSbIrP4(),
					xaAppendFast(
						func() any { if alTruthy(shaniP) { return xaBeA64TrampSha256HwIr() }; return nil }(),
						xaAppendFast(
							func() any { if alTruthy(crc32cP) { return xaBeA64TrampCrc32cHwIr() }; return nil }(),
							func() any { if alTruthy(cpuDetP) { return xaBeA64TrampCpuDetectIr() }; return nil }(),
						),
					),
				),
			),
		),
	)
}

// Emit AArch64 JIT/sandbox invocation and unwind trampolines plus optional hardware SHA-256 and CRC32C leaves.
func xaBeA64TrampSbIrOpts(shaniP any, crc32cP any) any {
	return xaBeA64TrampSbIrOptsCpu(shaniP, crc32cP, true)
}

// Emit AArch64 JIT/sandbox invocation and unwind trampolines (`rt_jit_invoke_tramp`, `rt_sb_catch_a64`,
// `rt_sb_longjmp`) plus hardware SHA-256, CRC32C, and CPU feature detection.
func xaBeA64TrampSbIr() any {
	return xaBeA64TrampSbIrOpts(true, true)
}

// Part 1 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: rt_jit_invoke_tramp(x0=entry, x1=argc, x2=argv_i, x3=sb_mode, x4=fuel...
// local
func xaBeA64TrampSbIrP1() any {
	return []any{
		[]any{alSym("lbl"), "rt_jit_invoke_tramp"},
		[]any{alSym("cmp-i"), 3, 0},
		[]any{alSym("bcond"), "ne", ".La_jit_sb"},
		[]any{alSym("mov-rr"), 9, 0},
		[]any{alSym("mov-rr"), 13, 1},
		[]any{alSym("mov-rr"), 12, 2},
		[]any{alSym("cmp-i"), 13, 8},
		[]any{alSym("bcond"), "le", ".La_jit0_regs"},
		[]any{alSym("sub-i"), 14, 13, 8},
		[]any{alSym("cmp-i"), 14, 1024},
		[]any{alSym("bcond"), "hi", "rt_err_arity"},
		[]any{alSym("str-x"), 14, 28, 200},
		[]any{alSym("add-i"), 15, 28, 512},
		[]any{alSym("add-i"), 16, 12, 64},
		[]any{alSym("movz"), 17, 0, 0},
		[]any{alSym("lbl"), ".La_jit0_xlp"},
		[]any{alSym("cmp-r"), 17, 14},
		[]any{alSym("bcond"), "cs", ".La_jit0_regs"},
		[]any{alSym("add-r-lsl"), 0, 16, 17, 3},
		[]any{alSym("ldr-x"), 1, 0, 0},
		[]any{alSym("add-r-lsl"), 0, 15, 17, 3},
		[]any{alSym("str-x"), 1, 0, 0},
		[]any{alSym("add-i"), 17, 17, 1},
		[]any{alSym("b"), ".La_jit0_xlp"},
		[]any{alSym("lbl"), ".La_jit0_regs"},
		[]any{alSym("cmp-i"), 13, 1},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 0, 12, 0},
		[]any{alSym("cmp-i"), 13, 2},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 1, 12, 8},
		[]any{alSym("cmp-i"), 13, 3},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 2, 12, 16},
		[]any{alSym("cmp-i"), 13, 4},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 3, 12, 24},
		[]any{alSym("cmp-i"), 13, 5},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 4, 12, 32},
		[]any{alSym("cmp-i"), 13, 6},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 5, 12, 40},
		[]any{alSym("cmp-i"), 13, 7},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 6, 12, 48},
		[]any{alSym("cmp-i"), 13, 8},
		[]any{alSym("bcond"), "lt", ".La_jit0_go"},
		[]any{alSym("ldr-x"), 7, 12, 56},
		[]any{alSym("lbl"), ".La_jit0_go"},
		[]any{alSym("br"), 9},
		[]any{alSym("lbl"), ".La_jit_sb"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 336},
		[]any{alSym("movz"), 16, 6, 0},
		[]any{alSym("stp-off"), 19, 16, 29, -2},
		[]any{alSym("stp-off"), 21, 20, 29, -4},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stp-off"), 16, 22, 29, -6},
		[]any{alSym("stp-off"), 23, 16, 29, -8},
		[]any{alSym("stp-off"), 25, 24, 29, -10},
		[]any{alSym("stp-d-off"), 9, 8, 29, -12},
		[]any{alSym("stp-d-off"), 11, 10, 29, -14},
		[]any{alSym("stp-d-off"), 13, 12, 29, -16},
		[]any{alSym("stp-d-off"), 15, 14, 29, -18},
		[]any{alSym("ldr-x"), 16, 28, 320},
		[]any{alSym("stur-x"), 16, 29, -152},
		[]any{alSym("ldr-x"), 16, 28, 344},
		[]any{alSym("stur-x"), 16, 29, -160},
		[]any{alSym("ldr-x"), 16, 28, 352},
		[]any{alSym("stur-x"), 16, 29, -168},
		[]any{alSym("ldr-x"), 16, 28, 360},
		[]any{alSym("stur-x"), 16, 29, -176},
		[]any{alSym("ldr-x"), 16, 28, 376},
		[]any{alSym("stur-x"), 16, 29, -184},
		[]any{alSym("ldr-x"), 16, 28, 384},
		[]any{alSym("stur-x"), 16, 29, -192},
		[]any{alSym("ldr-x"), 16, 28, 392},
		[]any{alSym("stur-x"), 16, 29, -200},
		[]any{alSym("ldr-x"), 16, 28, 208},
		[]any{alSym("stur-x"), 16, 29, -208},
		[]any{alSym("ldr-x"), 16, 28, 224},
		[]any{alSym("stur-x"), 16, 29, -216},
		[]any{alSym("ldr-x"), 16, 28, 496},
		[]any{alSym("stur-x"), 16, 29, -224},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("stur-x"), 16, 29, -232},
		[]any{alSym("add-i12"), 16, 28, 15},
		[]any{alSym("ldr-x"), 16, 16, 4056},
		[]any{alSym("stur-x"), 16, 29, -240},
		[]any{alSym("ldr-x"), 16, 28, 368},
		[]any{alSym("stur-x"), 16, 29, -248},
		[]any{alSym("str-x"), 0, 31, 0},
		[]any{alSym("str-x"), 1, 31, 8},
		[]any{alSym("str-x"), 2, 31, 16},
		[]any{alSym("str-x"), 3, 31, 24},
		[]any{alSym("ldr-x"), 16, 28, 408},
		[]any{alSym("str-x"), 16, 31, 32},
		[]any{alSym("ldr-x"), 16, 28, 416},
		[]any{alSym("str-x"), 16, 31, 40},
		[]any{alSym("ldr-x"), 16, 28, 424},
		[]any{alSym("str-x"), 16, 31, 48},
		[]any{alSym("str-x"), 4, 31, 56},
		[]any{alSym("str-x"), 5, 31, 64},
		[]any{alSym("str-x"), 6, 31, 72},
	}
}

// Part 2 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Push catch barrier on [x28+208] (continues into overflow segment TC+6...
// local
func xaBeA64TrampSbIrP2() any {
	return []any{
		[]any{alSym("ldr-x"), 9, 28, 208},
		[]any{alSym("cmp-i"), 9, 0},
		[]any{alSym("bcond"), "eq", ".La_jit_cb_zero"},
		[]any{alSym("add-i"), 10, 9, 32},
		[]any{alSym("add-i12"), 11, 28, 15},
		[]any{alSym("add-i"), 11, 11, 1952},
		[]any{alSym("cmp-r"), 10, 11},
		[]any{alSym("bcond"), "ne", ".La_jit_cb_nj"},
		[]any{alSym("add-i12"), 10, 28, 16},
		[]any{alSym("add-i"), 10, 10, 1088},
		[]any{alSym("b"), ".La_jit_cb_push"},
		[]any{alSym("lbl"), ".La_jit_cb_nj"},
		[]any{alSym("add-i12"), 11, 28, 17},
		[]any{alSym("cmp-r"), 10, 11},
		[]any{alSym("bcond"), "cs", "rt_err_catch_depth"},
		[]any{alSym("b"), ".La_jit_cb_push"},
		[]any{alSym("lbl"), ".La_jit_cb_zero"},
		[]any{alSym("add-i12"), 10, 28, 2},
		[]any{alSym("add-i"), 10, 10, 512},
		[]any{alSym("lbl"), ".La_jit_cb_push"},
		[]any{alSym("str-x"), 9, 10, 0},
		[]any{alSym("str-x"), 29, 10, 8},
		[]any{alSym("mov-rr"), 16, 31},
		[]any{alSym("str-x"), 16, 10, 16},
		[]any{alSym("adr-lbl"), 16, "rt_bad_ret"},
		[]any{alSym("str-x"), 16, 10, 24},
		[]any{alSym("str-x"), 10, 28, 208},
		[]any{alSym("str-x"), 29, 28, 344},
		[]any{alSym("mov-rr"), 16, 31},
		[]any{alSym("str-x"), 16, 28, 352},
		[]any{alSym("adr-lbl"), 16, "rt_sb_catch_a64"},
		[]any{alSym("str-x"), 16, 28, 360},
		[]any{alSym("str-x"), 23, 28, 376},
		[]any{alSym("str-x"), 24, 28, 384},
		[]any{alSym("str-x"), 25, 28, 392},
		[]any{alSym("ldr-x"), 16, 31, 56},
		[]any{alSym("str-x"), 16, 28, 328},
		[]any{alSym("ldr-x"), 16, 31, 64},
		[]any{alSym("str-x"), 16, 28, 336},
		[]any{alSym("ldr-x"), 16, 31, 72},
		[]any{alSym("str-x"), 16, 28, 496},
		[]any{alSym("ldr-x"), 16, 31, 24},
		[]any{alSym("str-x"), 16, 28, 320},
		[]any{alSym("cmp-i"), 16, 2},
		[]any{alSym("bcond"), "ne", ".La_jit_no_m2"},
		[]any{alSym("str-x"), 27, 28, 408},
		[]any{alSym("str-x"), 26, 28, 368},
		[]any{alSym("str-x"), 31, 28, 416},
		[]any{alSym("str-x"), 31, 28, 424},
		[]any{alSym("ldr-x"), 16, 31, 64},
		[]any{alSym("add-r"), 17, 27, 16},
		[]any{alSym("cmp-r"), 17, 27},
		[]any{alSym("bcond"), "cc", ".La_jit_no_m2"},
		[]any{alSym("cmp-r"), 17, 26},
		[]any{alSym("bcond"), "cs", ".La_jit_no_m2"},
		[]any{alSym("mov-rr"), 26, 17},
		[]any{alSym("lbl"), ".La_jit_no_m2"},
		[]any{alSym("ldr-x"), 9, 31, 0},
		[]any{alSym("ldr-x"), 13, 31, 8},
		[]any{alSym("ldr-x"), 12, 31, 16},
		[]any{alSym("add-i12"), 16, 28, 15},
		[]any{alSym("ldr-x"), 16, 16, 4032},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_jit_nosbstk"},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("movz"), 17, 65520, 0},
		[]any{alSym("movk"), 17, 253, 1},
		[]any{alSym("add-r"), 16, 16, 17},
		[]any{alSym("mov-rr"), 31, 16},
		[]any{alSym("b"), ".La_jit_stk_ok"},
		[]any{alSym("lbl"), ".La_jit_nosbstk"},
		[]any{alSym("mov-rr"), 16, 31},
		[]any{alSym("sub-i12"), 16, 16, 256},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "hi", ".La_jit_nw"},
		[]any{alSym("movz"), 16, 0, 0},
		[]any{alSym("lbl"), ".La_jit_nw"},
		[]any{alSym("ldr-x"), 17, 28, 504},
		[]any{alSym("cmp-i"), 17, 0},
		[]any{alSym("bcond"), "eq", ".La_jit_set_sg"},
		[]any{alSym("cmp-r"), 16, 17},
		[]any{alSym("bcond"), "ls", ".La_jit_stk_ok"},
		[]any{alSym("lbl"), ".La_jit_set_sg"},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("lbl"), ".La_jit_stk_ok"},
	}
}

// Part 3 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Unpack args from x12/x13 and invoke x9.
// local
func xaBeA64TrampSbIrP3() any {
	return []any{
		[]any{alSym("cmp-i"), 13, 8},
		[]any{alSym("bcond"), "le", ".La_jit_regs"},
		[]any{alSym("sub-i"), 14, 13, 8},
		[]any{alSym("cmp-i"), 14, 1024},
		[]any{alSym("bcond"), "hi", "rt_err_arity"},
		[]any{alSym("str-x"), 14, 28, 200},
		[]any{alSym("add-i"), 15, 28, 512},
		[]any{alSym("add-i"), 16, 12, 64},
		[]any{alSym("movz"), 17, 0, 0},
		[]any{alSym("lbl"), ".La_jit_xlp"},
		[]any{alSym("cmp-r"), 17, 14},
		[]any{alSym("bcond"), "cs", ".La_jit_regs"},
		[]any{alSym("add-r-lsl"), 0, 16, 17, 3},
		[]any{alSym("ldr-x"), 1, 0, 0},
		[]any{alSym("add-r-lsl"), 0, 15, 17, 3},
		[]any{alSym("str-x"), 1, 0, 0},
		[]any{alSym("add-i"), 17, 17, 1},
		[]any{alSym("b"), ".La_jit_xlp"},
		[]any{alSym("lbl"), ".La_jit_regs"},
		[]any{alSym("cmp-i"), 13, 1},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 0, 12, 0},
		[]any{alSym("cmp-i"), 13, 2},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 1, 12, 8},
		[]any{alSym("cmp-i"), 13, 3},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 2, 12, 16},
		[]any{alSym("cmp-i"), 13, 4},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 3, 12, 24},
		[]any{alSym("cmp-i"), 13, 5},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 4, 12, 32},
		[]any{alSym("cmp-i"), 13, 6},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 5, 12, 40},
		[]any{alSym("cmp-i"), 13, 7},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 6, 12, 48},
		[]any{alSym("cmp-i"), 13, 8},
		[]any{alSym("bcond"), "lt", ".La_jit_go"},
		[]any{alSym("ldr-x"), 7, 12, 56},
		[]any{alSym("lbl"), ".La_jit_go"},
		[]any{alSym("blr"), 9},
		[]any{alSym("ldr-x"), 16, 28, 352},
		[]any{alSym("mov-rr"), 31, 16},
		[]any{alSym("stur-x"), 0, 29, -48},
		[]any{alSym("ldr-x"), 16, 31, 24},
		[]any{alSym("cmp-i"), 16, 2},
		[]any{alSym("bcond"), "ne", ".La_jit_n2"},
		[]any{alSym("ldr-x"), 16, 28, 368},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_jit_n2"},
		[]any{alSym("mov-rr"), 26, 16},
		[]any{alSym("lbl"), ".La_jit_n2"},
		[]any{alSym("ldur-x"), 16, 29, -152},
		[]any{alSym("str-x"), 16, 28, 320},
		[]any{alSym("ldur-x"), 16, 29, -160},
		[]any{alSym("str-x"), 16, 28, 344},
		[]any{alSym("ldur-x"), 16, 29, -168},
		[]any{alSym("str-x"), 16, 28, 352},
		[]any{alSym("ldur-x"), 16, 29, -176},
		[]any{alSym("str-x"), 16, 28, 360},
		[]any{alSym("ldur-x"), 16, 29, -184},
		[]any{alSym("str-x"), 16, 28, 376},
		[]any{alSym("ldur-x"), 16, 29, -192},
		[]any{alSym("str-x"), 16, 28, 384},
		[]any{alSym("ldur-x"), 16, 29, -200},
		[]any{alSym("str-x"), 16, 28, 392},
		[]any{alSym("ldur-x"), 16, 29, -208},
		[]any{alSym("str-x"), 16, 28, 208},
		[]any{alSym("ldur-x"), 16, 29, -216},
		[]any{alSym("str-x"), 16, 28, 224},
		[]any{alSym("ldur-x"), 16, 29, -224},
		[]any{alSym("str-x"), 16, 28, 496},
		[]any{alSym("ldur-x"), 16, 29, -232},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("ldur-x"), 16, 29, -248},
		[]any{alSym("str-x"), 16, 28, 368},
		[]any{alSym("str-x"), 31, 28, 200},
		[]any{alSym("add-i12"), 16, 28, 15},
		[]any{alSym("ldr-x"), 16, 16, 4056},
		[]any{alSym("ldur-x"), 17, 29, -240},
		[]any{alSym("cmp-r"), 16, 17},
		[]any{alSym("bcond"), "ls", ".La_jit_noar1"},
		[]any{alSym("ldur-x"), 0, 29, -240},
		[]any{alSym("movz"), 1, 0, 0},
		[]any{alSym("bl"), "rt_arena_unwind_to_depth"},
		[]any{alSym("lbl"), ".La_jit_noar1"},
		[]any{alSym("adr-lbl"), 0, "a64_str_ok_raw"},
		[]any{alSym("movz"), 1, 2, 0},
		[]any{alSym("bl"), "rt_intern_buf"},
		[]any{alSym("stur-x"), 0, 29, -56},
		[]any{alSym("b"), ".La_jit_mkvec"},
		[]any{alSym("lbl"), "rt_sb_catch_a64"},
	}
}

// Part 4 of 4 of the `xa-be-a64-tramp-sb-ir` instruction list (concatenated in order), starting at: Reload GC-updated callee-saved roots from our counted frame BEFORE an...
// local
func xaBeA64TrampSbIrP4() any {
	return []any{
		[]any{alSym("ldur-x"), 19, 29, -16},
		[]any{alSym("ldur-x"), 20, 29, -24},
		[]any{alSym("ldur-x"), 21, 29, -32},
		[]any{alSym("ldur-x"), 22, 29, -40},
		[]any{alSym("stur-x"), 0, 29, -48},
		[]any{alSym("ldr-x"), 16, 31, 24},
		[]any{alSym("cmp-i"), 16, 2},
		[]any{alSym("bcond"), "ne", ".La_jit_c2"},
		[]any{alSym("ldr-x"), 16, 28, 368},
		[]any{alSym("cmp-i"), 16, 0},
		[]any{alSym("bcond"), "eq", ".La_jit_c2"},
		[]any{alSym("mov-rr"), 26, 16},
		[]any{alSym("lbl"), ".La_jit_c2"},
		[]any{alSym("ldur-x"), 16, 29, -152},
		[]any{alSym("str-x"), 16, 28, 320},
		[]any{alSym("ldur-x"), 16, 29, -160},
		[]any{alSym("str-x"), 16, 28, 344},
		[]any{alSym("ldur-x"), 16, 29, -168},
		[]any{alSym("str-x"), 16, 28, 352},
		[]any{alSym("ldur-x"), 16, 29, -176},
		[]any{alSym("str-x"), 16, 28, 360},
		[]any{alSym("ldur-x"), 16, 29, -184},
		[]any{alSym("str-x"), 16, 28, 376},
		[]any{alSym("ldur-x"), 16, 29, -192},
		[]any{alSym("str-x"), 16, 28, 384},
		[]any{alSym("ldur-x"), 16, 29, -200},
		[]any{alSym("str-x"), 16, 28, 392},
		[]any{alSym("ldur-x"), 16, 29, -208},
		[]any{alSym("str-x"), 16, 28, 208},
		[]any{alSym("ldur-x"), 16, 29, -216},
		[]any{alSym("str-x"), 16, 28, 224},
		[]any{alSym("ldur-x"), 16, 29, -224},
		[]any{alSym("str-x"), 16, 28, 496},
		[]any{alSym("ldur-x"), 16, 29, -232},
		[]any{alSym("str-x"), 16, 28, 504},
		[]any{alSym("ldur-x"), 16, 29, -248},
		[]any{alSym("str-x"), 16, 28, 368},
		[]any{alSym("str-x"), 31, 28, 200},
		[]any{alSym("add-i12"), 16, 28, 15},
		[]any{alSym("ldr-x"), 16, 16, 4056},
		[]any{alSym("ldur-x"), 17, 29, -240},
		[]any{alSym("cmp-r"), 16, 17},
		[]any{alSym("bcond"), "ls", ".La_jit_noar2"},
		[]any{alSym("ldur-x"), 0, 29, -240},
		[]any{alSym("movz"), 1, 0, 0},
		[]any{alSym("bl"), "rt_arena_unwind_to_depth"},
		[]any{alSym("lbl"), ".La_jit_noar2"},
		[]any{alSym("adr-lbl"), 0, "a64_str_err_raw"},
		[]any{alSym("movz"), 1, 3, 0},
		[]any{alSym("bl"), "rt_intern_buf"},
		[]any{alSym("stur-x"), 0, 29, -56},
		[]any{alSym("lbl"), ".La_jit_mkvec"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("sub-i"), 1, 29, 56},
		[]any{alSym("bl"), "rt_b_vec"},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("ldp-off"), 22, 21, 29, -5},
		[]any{alSym("ldur-x"), 23, 29, -64},
		[]any{alSym("ldp-off"), 25, 24, 29, -10},
		[]any{alSym("ldp-d-off"), 9, 8, 29, -12},
		[]any{alSym("ldp-d-off"), 11, 10, 29, -14},
		[]any{alSym("ldp-d-off"), 13, 12, 29, -16},
		[]any{alSym("ldp-d-off"), 15, 14, 29, -18},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "rt_sb_longjmp"},
		[]any{alSym("ldr-x"), 29, 28, 344},
		[]any{alSym("ldr-x"), 16, 28, 352},
		[]any{alSym("mov-rr"), 31, 16},
		[]any{alSym("ldr-x"), 23, 28, 376},
		[]any{alSym("ldr-x"), 24, 28, 384},
		[]any{alSym("ldr-x"), 25, 28, 392},
		[]any{alSym("ldr-x"), 16, 28, 360},
		[]any{alSym("br"), 16},
	}
}

// Emit the 16 unrolled 4-round groups (64 rounds) of ARMv8 hardware SHA-256 compression.
// local
func xaBeA64Sha256RoundsIr(g any, acc any) any {
	if (g >= 16) {
		return reverse(acc)
	} else {
		vm := alWrap((4 + (g & 3)))
		a1 := func() any {
			__th_1 := acc
			__th_2 := alCons([]any{alSym("ldr-q"), 18, 3, alWrap((g * 16))}, __th_1)
			__th_3 := alCons([]any{alSym("v-add"), alSym("s4"), 16, vm, 18}, __th_2)
			__th_4 := alCons([]any{alSym("v-mov"), 17, 0}, __th_3)
			__th_5 := alCons([]any{alSym("v-sha256h"), 0, 1, 16}, __th_4)
			return alCons([]any{alSym("v-sha256h2"), 1, 17, 16}, __th_5)
		}()
		a2 := func() any {
			if (g < 12) {
				vm1 := alWrap((4 + (alWrap((g + 1)) & 3)))
				vm2 := alWrap((4 + (alWrap((g + 2)) & 3)))
				vm3 := alWrap((4 + (alWrap((g + 3)) & 3)))
				return alCons([]any{alSym("v-sha256su1"), vm, vm2, vm3}, alCons([]any{alSym("v-sha256su0"), vm, vm1}, a1))
			} else {
				return a1
			}
		}()
		return xaBeA64Sha256RoundsIr(alWrap((g + 1)), a2)
	}
}

// Emit the frameless ARMv8 hardware SHA-256 multi-block compressor `rt_sha256_blocks_shani(x0=st, x1=blk, x2=nblocks)`;
// the state, message and scratch vector registers are zeroed before return.
// local
func xaBeA64TrampSha256HwIr() any {
	return xaAppendFast(
		[]any{
			[]any{alSym("lbl"), "rt_sha256_blocks_shani"},
			[]any{alSym("cmp-i"), 2, 0},
			[]any{alSym("bcond"), "le", ".La_sha256_done"},
			[]any{alSym("adr-lbl"), 3, "a64_sha256_k64"},
			[]any{alSym("ldr-q"), 0, 0, 0},
			[]any{alSym("ldr-q"), 1, 0, 16},
			[]any{alSym("lbl"), ".La_sha256_blk"},
			[]any{alSym("v-mov"), 2, 0},
			[]any{alSym("v-mov"), 3, 1},
			[]any{alSym("ldr-q"), 4, 1, 0},
			[]any{alSym("v-rev32"), 4, 4},
			[]any{alSym("ldr-q"), 5, 1, 16},
			[]any{alSym("v-rev32"), 5, 5},
			[]any{alSym("ldr-q"), 6, 1, 32},
			[]any{alSym("v-rev32"), 6, 6},
			[]any{alSym("ldr-q"), 7, 1, 48},
			[]any{alSym("v-rev32"), 7, 7},
			[]any{alSym("add-i"), 1, 1, 64},
		},
		xaAppendFast(
			xaBeA64Sha256RoundsIr(0, nil),
			[]any{
				[]any{alSym("v-add"), alSym("s4"), 0, 0, 2},
				[]any{alSym("v-add"), alSym("s4"), 1, 1, 3},
				[]any{alSym("subs-i"), 2, 2, 1},
				[]any{alSym("bcond"), "ne", ".La_sha256_blk"},
				[]any{alSym("str-q"), 0, 0, 0},
				[]any{alSym("str-q"), 1, 0, 16},
				[]any{alSym("v-movi0"), 0},
				[]any{alSym("v-movi0"), 1},
				[]any{alSym("v-movi0"), 2},
				[]any{alSym("v-movi0"), 3},
				[]any{alSym("v-movi0"), 4},
				[]any{alSym("v-movi0"), 5},
				[]any{alSym("v-movi0"), 6},
				[]any{alSym("v-movi0"), 7},
				[]any{alSym("v-movi0"), 16},
				[]any{alSym("v-movi0"), 17},
				[]any{alSym("v-movi0"), 18},
				[]any{alSym("lbl"), ".La_sha256_done"},
				[]any{alSym("ret")},
			},
		),
	)
}

// Emit the frameless ARMv8.0 optional / ARMv8.1 mandatory CRC32C leaf `rt_crc32c_hw(x0=seed_u32, x1=ptr, x2=len) -> x0=crc_u32`.
// local
func xaBeA64TrampCrc32cHwIr() any {
	return []any{
		[]any{alSym("lbl"), "rt_crc32c_hw"},
		[]any{alSym("tbnz"), 2, 63, ".La_crc32c_probe"},
		[]any{alSym("mvn-r"), 0, 0},
		[]any{alSym("cmp-i"), 2, 8},
		[]any{alSym("bcond"), "lo", ".La_crc32c_t4"},
		[]any{alSym("lbl"), ".La_crc32c_q"},
		[]any{alSym("ldr-x"), 3, 1, 0},
		[]any{alSym("crc32cx"), 0, 0, 3},
		[]any{alSym("add-i"), 1, 1, 8},
		[]any{alSym("sub-i"), 2, 2, 8},
		[]any{alSym("cmp-i"), 2, 8},
		[]any{alSym("bcond"), "hs", ".La_crc32c_q"},
		[]any{alSym("lbl"), ".La_crc32c_t4"},
		[]any{alSym("tbz"), 2, 2, ".La_crc32c_t2"},
		[]any{alSym("ldr-w"), 3, 1, 0},
		[]any{alSym("crc32cw"), 0, 0, 3},
		[]any{alSym("add-i"), 1, 1, 4},
		[]any{alSym("lbl"), ".La_crc32c_t2"},
		[]any{alSym("tbz"), 2, 1, ".La_crc32c_t1"},
		[]any{alSym("ldr-h"), 3, 1, 0},
		[]any{alSym("crc32ch"), 0, 0, 3},
		[]any{alSym("add-i"), 1, 1, 2},
		[]any{alSym("lbl"), ".La_crc32c_t1"},
		[]any{alSym("tbz"), 2, 0, ".La_crc32c_done"},
		[]any{alSym("ldr-b"), 3, 1, 0},
		[]any{alSym("crc32cb"), 0, 0, 3},
		[]any{alSym("lbl"), ".La_crc32c_done"},
		[]any{alSym("mvn-r"), 0, 0},
		[]any{alSym("ubfm"), 0, 0, 0, 31},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".La_crc32c_probe"},
		[]any{alSym("adr-lbl"), 16, "rt_has_sse42"},
		[]any{alSym("ldr-x"), 0, 16, 0},
		[]any{alSym("cbnz"), 0, ".La_crc32c_pret"},
		[]any{alSym("movz"), 0, 2, 0},
		[]any{alSym("str-x"), 0, 16, 0},
		[]any{alSym("lbl"), ".La_crc32c_pret"},
		[]any{alSym("ret")},
	}
}

// Emit `a64_env_prefix_val(x0=entry, x1=prefix) -> x0` (0 for '0', 1 for '1', -1 otherwise) and
// `a64_detect_cpu_features(x0=envp)` for Linux/Android executables: probes `AT_HWCAP` CRC32/SHA2 bits and
// honors `ALIEN_A64_CRC32=0/1`, `ALIEN_A64_SHA2=0/1` (gated by `AT_HWCAP`), and `ALIEN_NO_SHA_NI=1` (always wins).
// local
func xaBeA64TrampCpuDetectIr() any {
	return []any{
		[]any{alSym("lbl"), "a64_env_prefix_val"},
		[]any{alSym("lbl"), ".La_epv_lp"},
		[]any{alSym("ldr-b"), 2, 1, 0},
		[]any{alSym("cbz"), 2, ".La_epv_val"},
		[]any{alSym("ldr-b"), 3, 0, 0},
		[]any{alSym("cmp-r"), 3, 2},
		[]any{alSym("bcond"), "ne", ".La_epv_no"},
		[]any{alSym("add-i"), 0, 0, 1},
		[]any{alSym("add-i"), 1, 1, 1},
		[]any{alSym("b"), ".La_epv_lp"},
		[]any{alSym("lbl"), ".La_epv_val"},
		[]any{alSym("ldr-b"), 2, 0, 0},
		[]any{alSym("cbz"), 2, ".La_epv_no"},
		[]any{alSym("ldr-b"), 3, 0, 1},
		[]any{alSym("cbnz"), 3, ".La_epv_no"},
		[]any{alSym("cmp-i"), 2, 48},
		[]any{alSym("bcond"), "eq", ".La_epv_z"},
		[]any{alSym("cmp-i"), 2, 49},
		[]any{alSym("bcond"), "eq", ".La_epv_o"},
		[]any{alSym("lbl"), ".La_epv_no"},
		[]any{alSym("movn"), 0, 0, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".La_epv_z"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".La_epv_o"},
		[]any{alSym("movz"), 0, 1, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "a64_detect_cpu_features"},
		[]any{alSym("cbz"), 0, ".La_cpu_ret_imm"},
		[]any{alSym("mov-rr"), 4, 0},
		[]any{alSym("movn"), 5, 0, 0},
		[]any{alSym("movn"), 6, 0, 0},
		[]any{alSym("movz"), 9, 0, 0},
		[]any{alSym("mov-rr"), 7, 30},
		[]any{alSym("lbl"), ".La_cpu_env_lp"},
		[]any{alSym("ldr-x"), 8, 4, 0},
		[]any{alSym("add-i"), 4, 4, 8},
		[]any{alSym("cbz"), 8, ".La_cpu_auxv"},
		[]any{alSym("mov-rr"), 0, 8},
		[]any{alSym("adr-lbl"), 1, "a64_env_crc32"},
		[]any{alSym("bl"), "a64_env_prefix_val"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "lt", ".La_cpu_chk_sha"},
		[]any{alSym("movz"), 5, 1, 0},
		[]any{alSym("cbnz"), 0, ".La_cpu_env_lp"},
		[]any{alSym("movz"), 5, 2, 0},
		[]any{alSym("b"), ".La_cpu_env_lp"},
		[]any{alSym("lbl"), ".La_cpu_chk_sha"},
		[]any{alSym("mov-rr"), 0, 8},
		[]any{alSym("adr-lbl"), 1, "a64_env_sha2"},
		[]any{alSym("bl"), "a64_env_prefix_val"},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("bcond"), "lt", ".La_cpu_chk_noshani"},
		[]any{alSym("mov-rr"), 6, 0},
		[]any{alSym("b"), ".La_cpu_env_lp"},
		[]any{alSym("lbl"), ".La_cpu_chk_noshani"},
		[]any{alSym("mov-rr"), 0, 8},
		[]any{alSym("adr-lbl"), 1, "a64_env_noshani"},
		[]any{alSym("bl"), "a64_env_prefix_val"},
		[]any{alSym("cmp-i"), 0, 1},
		[]any{alSym("bcond"), "ne", ".La_cpu_env_lp"},
		[]any{alSym("movz"), 9, 1, 0},
		[]any{alSym("b"), ".La_cpu_env_lp"},
		[]any{alSym("lbl"), ".La_cpu_auxv"},
		[]any{alSym("movz"), 8, 0, 0},
		[]any{alSym("lbl"), ".La_cpu_aux_lp"},
		[]any{alSym("ldr-x"), 0, 4, 0},
		[]any{alSym("ldr-x"), 1, 4, 8},
		[]any{alSym("add-i"), 4, 4, 16},
		[]any{alSym("cbz"), 0, ".La_cpu_apply"},
		[]any{alSym("cmp-i"), 0, 16},
		[]any{alSym("bcond"), "ne", ".La_cpu_aux_lp"},
		[]any{alSym("mov-rr"), 8, 1},
		[]any{alSym("b"), ".La_cpu_aux_lp"},
		[]any{alSym("lbl"), ".La_cpu_apply"},
		[]any{alSym("cmp-i"), 5, 2},
		[]any{alSym("bcond"), "eq", ".La_cpu_crc_st"},
		[]any{alSym("movz"), 5, 2, 0},
		[]any{alSym("tbz"), 8, 7, ".La_cpu_crc_st"},
		[]any{alSym("movz"), 5, 1, 0},
		[]any{alSym("lbl"), ".La_cpu_crc_st"},
		[]any{alSym("adr-lbl"), 16, "rt_has_sse42"},
		[]any{alSym("str-x"), 5, 16, 0},
		[]any{alSym("cbnz"), 9, ".La_cpu_sha_off"},
		[]any{alSym("cbz"), 6, ".La_cpu_sha_st"},
		[]any{alSym("tbz"), 8, 6, ".La_cpu_sha_off"},
		[]any{alSym("movz"), 6, 2, 0},
		[]any{alSym("tbz"), 8, 5, ".La_cpu_sha_st"},
		[]any{alSym("movz"), 6, 1, 0},
		[]any{alSym("b"), ".La_cpu_sha_st"},
		[]any{alSym("lbl"), ".La_cpu_sha_off"},
		[]any{alSym("movz"), 6, 0, 0},
		[]any{alSym("lbl"), ".La_cpu_sha_st"},
		[]any{alSym("adr-lbl"), 16, "rt_has_sha_ni"},
		[]any{alSym("str-x"), 6, 16, 0},
		[]any{alSym("mov-rr"), 30, 7},
		[]any{alSym("lbl"), ".La_cpu_ret_imm"},
		[]any{alSym("ret")},
	}
}

