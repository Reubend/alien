// [Alien pure view (go) | 95 fns, 0 structs | 0 effectful]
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
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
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
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
	default:
		return nil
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Accumulate upper capability bits (raws, pvec, map, pfold, pmapv, pmap, jit-sb, cli-gen) for symbol `nm`.
// local
func xaAirRtDietRefBitsHi(nm any, bits any) any {
	b8 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "raws")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "f64_struct")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "i64_struct"))) {
			return (bits | 256)
		} else {
			return bits
		}
	}()
	b9 := func() any { if alTruthy(xaAirRtDietHasSubP(nm, "pvec")) { return (b8 | 512) }; return b8 }()
	b10 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "map")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "hnode")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "parse_lisp")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "json"))) {
			return (b9 | 1024)
		} else {
			return b9
		}
	}()
	b11 := func() any {
		if (alTruthy(stringEqAt(nm, 0, "rt_b_pfold")) ||
			alTruthy(stringEqAt(nm, 0, "rt_clo_pfold")) ||
			alEqual(nm, "rt_acr_pfold")) {
			return (b10 | 2048)
		} else {
			return b10
		}
	}()
	b12 := func() any {
		if (alTruthy(stringEqAt(nm, 0, "rt_b_pmap_vec")) ||
			alTruthy(stringEqAt(nm, 0, "rt_clo_pmap_vec")) ||
			alEqual(nm, "rt_acr_pmap_vec")) {
			return (b11 | 4096)
		} else {
			return b11
		}
	}()
	b14 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "xa_jit_sandbox")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "xa_jit_compile")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "w2s_sb_common")) ||
			alEqual(nm, "rt_sandbox_worker_main") ||
			alTruthy(stringEqAt(nm, 0, "rt_b_node_")) ||
			alTruthy(stringEqAt(nm, 0, "rt_clo_node_")) ||
			alTruthy(stringEqAt(nm, 0, "rt_acr_node_")) ||
			alTruthy(stringEqAt(nm, 0, "rt_b_recv")) ||
			alTruthy(stringEqAt(nm, 0, "rt_clo_recv")) ||
			alTruthy(stringEqAt(nm, 0, "rt_acr_recv")) ||
			alEqual(nm, "rt_w2p_dec_val") ||
			alEqual(nm, "rt_wire_decode")) {
			return (b12 | 16384)
		} else {
			return b12
		}
	}()
	if alEqual(nm, "rt_cli_validate_flags") {
		return (b14 | 32768)
	} else {
		return b14
	}
}

// Scan runtime symbol list `refs` into the closed-world diet capability bitmask `bits`.
// local
func xaAirRtDietScanBits(refs any, bits any) any {
	if (refs == nil) {
		return bits
	} else {
		nm := alHead(refs)
		return xaAirRtDietScanBits(
			alTail(refs),
			func() any { if stringp(nm) { return xaAirRtDietRefBitsHi(nm, xaAirRtDietRefBitsLo(nm, bits)) }; return bits }(),
		)
	}
}

// Allowlist of user runtime calls proven not to allocate compound values or need generic formatting/symbol interning.
// local
func xaAirRtCliMinURefOkP(nm any) any {
	return ((!stringp(nm)) ||
		alEqual(nm, "rt_b_print_str") ||
		alEqual(nm, "rt_b_print_err_str") ||
		alEqual(nm, "rt_b_write_stdout") ||
		alEqual(nm, "rt_b_null") ||
		alEqual(nm, "rt_b_not") ||
		alEqual(nm, "rt_b_eq") ||
		alEqual(nm, "rt_div_zero") ||
		alEqual(nm, "rt_prim_oob") ||
		alEqual(nm, "rt_sb_stack_err") ||
		alEqual(nm, "rt_err_type") ||
		alEqual(nm, "rt_err_i64_val") ||
		alEqual(nm, "rt_err_not_num") ||
		alEqual(nm, "rt_err_pair") ||
		alEqual(nm, "rt_err_arity") ||
		alEqual(nm, "rt_err_notfn") ||
		alEqual(nm, "rt_b_fx_add") ||
		alEqual(nm, "rt_b_fx_sub") ||
		alEqual(nm, "rt_b_fx_mul") ||
		alEqual(nm, "rt_b_fx_div") ||
		alEqual(nm, "rt_b_fx_mod") ||
		alEqual(nm, "rt_b_fx_lt") ||
		alEqual(nm, "rt_b_fx_gt") ||
		alEqual(nm, "rt_b_fx_le") ||
		alEqual(nm, "rt_b_fx_ge") ||
		alEqual(nm, "rt_b_fx_eq") ||
		alEqual(nm, "rt_b_fxand") ||
		alEqual(nm, "rt_b_fxor") ||
		alEqual(nm, "rt_b_fxxor") ||
		alEqual(nm, "rt_b_fxshl") ||
		alEqual(nm, "rt_b_fxshr") ||
		alEqual(nm, "rt_b_string_length") ||
		alEqual(nm, "rt_b_char_code_at") ||
		alEqual(nm, "rt_b_string_eq_at") ||
		alEqual(nm, "rt_b_string_find") ||
		alEqual(nm, "rt_write_all") ||
		alEqual(nm, "rt_write_cstr"))
}

// True when every symbol in `u-refs` belongs to the minimal custom-CLI allowlist.
// local
func xaAirRtCliMinURefsOkP(refs any) any {
	if (refs == nil) {
		return true
	} else if alTruthy(xaAirRtCliMinURefOkP(alHead(refs))) {
		return xaAirRtCliMinURefsOkP(alTail(refs))
	} else {
		return nil
	}
}

// Append closed-world subtype and pool-kind aliases whose capability bit is clear in `bits` onto `acc`.
// local
func xaAirRtAppendSubElfAlts(bits any, acc any) any {
	a0 := func() any { if ((bits & 4) == 0) { return alCons(alCons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"), alCons(alCons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"), alCons(alCons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"), acc))) }; return acc }()
	a1 := func() any { if ((bits & 8) == 0) { return alCons(alCons("rt_b_f32_vec_set", "rt_lib_release_msgs"), alCons(alCons("rt_b_f32_vec_ref", "rt_lib_release_msgs"), alCons(alCons("rt_b_f32_vec_len", "rt_lib_release_msgs"), a0))) }; return a0 }()
	a2 := func() any { if ((bits & 16) == 0) { return alCons(alCons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"), alCons(alCons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"), alCons(alCons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"), a1))) }; return a1 }()
	a3 := func() any { if ((bits & 32) == 0) { return alCons(alCons("rt_b_i32_vec_set", "rt_lib_wake_actors"), alCons(alCons("rt_b_i32_vec_ref", "rt_lib_wake_actors"), alCons(alCons("rt_b_i32_vec_len", "rt_lib_wake_actors"), a2))) }; return a2 }()
	a4 := func() any { if ((bits & 64) == 0) { return alCons(alCons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"), alCons(alCons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"), alCons(alCons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"), a3))) }; return a3 }()
	a5 := func() any { if ((bits & 128) == 0) { return alCons(alCons("rt_b_slice_ref", "rt_lib_reap_all"), alCons(alCons("rt_b_slice_to_string", "rt_lib_reap_all"), alCons(alCons("rt_b_slice_to_symbol", "rt_lib_reap_all"), a4))) }; return a4 }()
	a6 := func() any { if ((bits & 256) == 0) { return alCons(alCons("rt_w1d_raws_at", "rt_lib_stop_pool"), alCons(alCons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"), a5)) }; return a5 }()
	a7 := func() any { if ((bits & 512) == 0) { return alCons(alCons("rt_b_pvec_get", "rt_lib_thr_key_set"), alCons(alCons("rt_b_pvec_set", "rt_lib_thr_key_set"), alCons(alCons("rt_b_pvec_len", "rt_lib_thr_key_set"), a6))) }; return a6 }()
	a8 := func() any { if ((bits & 1024) == 0) { return alCons(alCons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"), alCons(alCons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"), alCons(alCons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"), a7))) }; return a7 }()
	a9 := func() any { if ((bits & 2048) == 0) { return alCons(alCons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"), a8) }; return a8 }()
	if ((bits & 4096) == 0) {
		return alCons(alCons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach"), a9)
	} else {
		return a9
	}
}

// True when any symbol in `refs` invokes `xa-try` (`rt_b_xa_try` / `rt_clo_xa_try`).
func xaAirRtRefsUseTryP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alTruthy(func() any {
		nm := alHead(refs)
		return (stringp(nm) && (alEqual(nm, "rt_b_xa_try") || alEqual(nm, "rt_clo_xa_try")))
	}()) {
		return true
	} else {
		return xaAirRtRefsUseTryP(alTail(refs))
	}
}

// True when any symbol in `refs` interns or decodes symbols beyond static `t`.
func xaAirRtRefsUseSymP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alTruthy(func() any {
		nm := alHead(refs)
		return (stringp(nm) &&
			(alEqual(nm, "rt_intern_buf") ||
				alEqual(nm, "rt_intern_buf_ptr") ||
				alEqual(nm, "rt_b_string_to_symbol") ||
				alEqual(nm, "rt_clo_string_to_symbol") ||
				alEqual(nm, "rt_b_sym") ||
				alEqual(nm, "rt_clo_sym") ||
				alEqual(nm, "rt_b_slice_to_symbol") ||
				alEqual(nm, "rt_clo_slice_to_symbol") ||
				alEqual(nm, "rt_str_range_to_sym") ||
				alEqual(nm, "rt_b_parse_lisp") ||
				alEqual(nm, "rt_clo_parse_lisp") ||
				alEqual(nm, "rt_cli_aln_file_arg") ||
				alEqual(nm, "rt_cli_aln_manifest")))
	}()) {
		return true
	} else {
		return xaAirRtRefsUseSymP(alTail(refs))
	}
}

// Append closed-world generic-CLI zero-arity and scalar-result aliases onto `acc`.
// local
func xaAirRtAppendCliZeroAlts(uAll any, cmod any, cliMainP any, allZeroP any, hasReplP any, scalarP any, cliArgsP any, ubits any, acc any) any {
	a0 := func() any { if (alTruthy(cliMainP) || alTruthy(hasReplP)) { return acc }; return alCons(alCons("rt_cli_run_repl", "rt_err_arity"), acc) }()
	a1 := func() any {
		if (alTruthy(cliMainP) || (!alTruthy(allZeroP))) {
			return a0
		} else {
			b0 := alCons(alCons("rt_cli_file_arg", "rt_err_arity"), alCons(alCons("rt_cli_aln_file_arg", "rt_err_arity"), alCons(alCons("rt_cli_aln_manifest", "rt_err_arity"), a0)))
			parseOff := (!(alTruthy(xaAirRtInListP("rt_b_parse_lisp", uAll))))
			consOff := alAnd(
				scalarP,
				func() any {
					return ((!alTruthy(cliArgsP)) && (!(alTruthy(xaAirRtInListP("rt_b_cons", uAll)))))
				},
			)
			cstrNoop := alAnd(
				consOff,
				func() any {
					return ((!(alTruthy(xaAirRtInListP("rt_b_sys_argv", uAll)))) &&
						(!(alTruthy(xaAirRtInListP("rt_w1s_str_from_cstr", uAll)))))
				},
			)
			b1 := func() any { if alTruthy(parseOff) { return alCons(alCons("rt_b_parse_lisp", func() any { if alTruthy(cstrNoop) { return "rt_cli_parse_zero_args_cstr" }; return "rt_cli_parse_zero_args" }()), alCons(alCons("rt_cli_args_list", "rt_cli_noop_id"), b0)) }; return b0 }()
			cstrOff := ((!(alTruthy(xaAirRtInListP("rt_cstr_to_num", uAll)))) &&
				((cmod == nil) || (xaCmodXcmbigord(cmod) == nil)))
			b2 := func() any { if alTruthy(cstrOff) { return alCons(alCons("rt_cstr_to_num", "rt_err_arity"), b1) }; return b1 }()
			s2nOff := alAnd(
				cstrOff,
				func() any {
					return alAnd(
						parseOff,
						func() any {
							return (((ubits & 1) == 0) &&
								(!(alTruthy(xaAirRtInListP("rt_b_string_to_number", uAll)))) &&
								(!(alTruthy(xaAirRtInListP("rt_b_int", uAll)))))
						},
					)
				},
			)
			b2b := func() any { if alTruthy(s2nOff) { return alCons(alCons("rt_b_string_to_number", "rt_err_arity"), b2) }; return b2 }()
			b3 := func() any { if alTruthy(consOff) { return alCons(alCons("rt_b_cons", "rt_err_arity"), b2b) }; return b2b }()
			b4 := func() any { if alTruthy(cstrNoop) { return alCons(alCons("rt_w1s_str_from_cstr", "rt_cli_noop_id"), b3) }; return b3 }()
			b5 := func() any { if (alTruthy(scalarP) && (!(alTruthy(xaAirRtInListP("rt_b_reverse", uAll))))) { return alCons(alCons("rt_b_reverse", "rt_cli_noop_id"), b4) }; return b4 }()
			b6 := func() any { if (alTruthy(scalarP) && (!(alTruthy(xaAirRtInListP("rt_b_car", uAll))))) { return alCons(alCons("rt_b_car", "rt_err_arity"), b5) }; return b5 }()
			if (alTruthy(scalarP) && (!(alTruthy(xaAirRtInListP("rt_b_cdr", uAll))))) {
				return alCons(alCons("rt_b_cdr", "rt_err_arity"), b6)
			} else {
				return b6
			}
		}
	}()
	if ((!alTruthy(cliMainP)) && alTruthy(allZeroP) && alTruthy(scalarP)) {
		return alCons(alCons("rt_cli_emit_result", "rt_cli_emit_result_scalar"), a1)
	} else {
		return a1
	}
}

// Build the compact standalone ELF alias list with full module/export/profile context (`u-all` = user+bclo+init refs).
func xaAirRtCompactElfAltsExt(uRefs any, uAll any, extraRoots any, daemonP any, cmod any, cliMainP any, allZeroP any, hasReplP any) any {
	uBoth := xaAppendFast(uRefs, uAll)
	parP := alOr(xaAirRtRefsUseParP(uBoth), func() any { return xaAirRtRefsUseParP(extraRoots) })
	tryP := alOr(parP, func() any { return xaAirRtRefsUseTryP(uBoth) })
	cloP := alOr(parP, func() any { return alOr(tryP, func() any { return xaAirRtRefsUseCloP(uBoth) }) })
	arenaP := alOr(parP, func() any { return xaAirRtRefsUseArenaP(uBoth) })
	cliArgsP := alOr(
		xaAirRtInListP("rt_b_cli_args", uBoth),
		func() any {
			return xaAirRtInListP("rt_clo_cli_args", uBoth)
		},
	)
	allZeroEff := alAnd(
		allZeroP,
		func() any {
			return (!(alTruthy(xaAirRtInListP("rt_w2s_jit_cli_exec", extraRoots))))
		},
	)
	a0 := xaAirRtStandaloneJitAlts()
	a1 := func() any { if alTruthy(parP) { return a0 }; return alCons(alCons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), a0) }()
	a2 := func() any {
		if (alTruthy(parP) ||
			alTruthy(xaAirRtRefsUseApplyP(uBoth)) ||
			alTruthy(xaAirRtRefsUseApplyP(extraRoots))) {
			return a1
		} else if ((!alTruthy(cliMainP)) && alTruthy(allZeroP)) {
			return alCons(alCons("rt_apply_list", "rt_apply_list_zero"), a1)
		} else {
			return alCons(alCons("rt_apply_list", "rt_apply_list_plain"), a1)
		}
	}()
	a3 := func() any { if alTruthy(daemonP) { return a2 }; return alCons(alCons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"), a2) }()
	a3b := func() any { if ((!(cmod == nil)) && (xaCmodXcmprof(cmod) == nil)) { return alCons(alCons("rt_print_profile", "rt_print_profile_empty"), a3) }; return a3 }()
	a3c := func() any { if alTruthy(cloP) { return a3b }; return alCons(alCons("rt_err_arity_clo", "rt_err_arity"), a3b) }()
	a3d := func() any { if alTruthy(tryP) { return a3c }; return alCons(alCons("rt_fatal_str", "rt_fatal_str_plain"), a3c) }()
	ubits := xaAirRtDietScanBits(uBoth, 0)
	noConsts := ((!(cmod == nil)) &&
		(xaCmodXcmsymord(cmod) == nil) &&
		(xaCmodXcmbigord(cmod) == nil) &&
		(xaCmodXcmquos(cmod) == nil))
	scalarP := alAnd(
		(!alTruthy(parP)),
		func() any {
			return alAnd(
				(!alTruthy(tryP)),
				func() any {
					return alAnd(
						(!alTruthy(cloP)),
						func() any {
							return alAnd(
								(!alTruthy(arenaP)),
								func() any {
									return alAnd(
										noConsts,
										func() any {
											return alAnd(
												((ubits & 16383) == 0),
												func() any {
													return alAnd(((ubits & 16384) == 0), func() any { return xaAirRtCliMinURefsOkP(uBoth) })
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	a3e := xaAirRtAppendCliZeroAlts(
		uBoth,
		cmod,
		cliMainP,
		allZeroEff,
		hasReplP,
		scalarP,
		cliArgsP,
		ubits,
		a3d,
	)
	noSymP := alAnd(
		(!alTruthy(parP)),
		func() any {
			return alAnd(
				(!alTruthy(tryP)),
				func() any {
					return alAnd(
						alOr(cliMainP, func() any { return allZeroEff }),
						func() any {
							return ((!(cmod == nil)) && (xaCmodXcmsymord(cmod) == nil) && (!alTruthy(xaAirRtRefsUseSymP(uBoth))))
						},
					)
				},
			)
		},
	)
	a3f := func() any { if alTruthy(noSymP) { return alCons(alCons("rt_intern_buf", "rt_intern_t_only"), alCons(alCons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a3e)) }; return a3e }()
	a3g := func() any {
		if (alTruthy(parP) || (!alTruthy(noConsts))) {
			return a3f
		} else if alTruthy(scalarP) {
			return alCons(alCons("rt_freeze_const_globals", "rt_freeze_noop"), a3f)
		} else {
			return alCons(alCons("rt_freeze_const_globals", "rt_freeze_soft_init"), a3f)
		}
	}()
	bits := func() any { if ((!alTruthy(cliMainP)) && (!alTruthy(allZeroP))) { return xaAirRtDietScanBits(extraRoots, ubits) }; return ubits }()
	if (!((bits & 16384) == 0)) {
		return a3g
	} else {
		a4 := func() any { if ((bits & 1) == 0) { return xaAppendFast(xaAirRtNoFltElfAlts(), a3g) }; return a3g }()
		a5 := func() any { if ((bits & 2) == 0) { return xaAppendFast(xaAirRtNoFutElfAlts(), a4) }; return a4 }()
		a6 := xaAirRtAppendSubElfAlts(bits, a5)
		if ((!alTruthy(arenaP)) &&
			(!alTruthy(parP)) &&
			(!alTruthy(tryP)) &&
			alTruthy(scalarP) &&
			(alTruthy(cliMainP) || alTruthy(allZeroEff))) {
			return xaAppendFast(xaAirRtCliMinElfAlts(), a6)
		} else {
			return a6
		}
	}
}

// Build the compact standalone ELF alias list (legacy 3-arg wrapper).
func xaAirRtCompactElfAlts(uRefs any, extraRoots any, daemonP any) any {
	return xaAirRtCompactElfAltsExt(uRefs, nil, extraRoots, daemonP, nil, nil, nil, true)
}

// Append closed-world subtype and pool-kind aliases onto `acc` for relocatable `.o`/`.obj` builds (routes dead
// branches directly to `rt_err_type` rather than static-only `rt_lib_*` stubs).
// local
func xaAirRtAppendSubObjAlts(bits any, acc any) any {
	a0 := func() any { if ((bits & 4) == 0) { return alCons(alCons("rt_b_f64_vec_set", "rt_err_type"), alCons(alCons("rt_b_f64_vec_ref", "rt_err_type"), alCons(alCons("rt_b_f64_vec_len", "rt_err_type"), acc))) }; return acc }()
	a1 := func() any { if ((bits & 8) == 0) { return alCons(alCons("rt_b_f32_vec_set", "rt_err_type"), alCons(alCons("rt_b_f32_vec_ref", "rt_err_type"), alCons(alCons("rt_b_f32_vec_len", "rt_err_type"), a0))) }; return a0 }()
	a2 := func() any { if ((bits & 16) == 0) { return alCons(alCons("rt_b_i64_vec_set", "rt_err_type"), alCons(alCons("rt_b_i64_vec_ref", "rt_err_type"), alCons(alCons("rt_b_i64_vec_len", "rt_err_type"), a1))) }; return a1 }()
	a3 := func() any { if ((bits & 32) == 0) { return alCons(alCons("rt_b_i32_vec_set", "rt_err_type"), alCons(alCons("rt_b_i32_vec_ref", "rt_err_type"), alCons(alCons("rt_b_i32_vec_len", "rt_err_type"), a2))) }; return a2 }()
	a4 := func() any { if ((bits & 64) == 0) { return alCons(alCons("rt_b_u8_vec_set", "rt_err_type"), alCons(alCons("rt_b_u8_vec_ref", "rt_err_type"), alCons(alCons("rt_b_u8_vec_len", "rt_err_type"), a3))) }; return a3 }()
	a5 := func() any { if ((bits & 128) == 0) { return alCons(alCons("rt_b_slice_ref", "rt_err_type"), alCons(alCons("rt_b_slice_to_string", "rt_err_type"), alCons(alCons("rt_b_slice_to_symbol", "rt_err_type"), a4))) }; return a4 }()
	a6 := func() any { if ((bits & 256) == 0) { return alCons(alCons("rt_w1d_raws_at", "rt_err_type"), alCons(alCons("rt_w1d_eq_cross_struct", "rt_err_type"), a5)) }; return a5 }()
	a7 := func() any { if ((bits & 512) == 0) { return alCons(alCons("rt_b_pvec_get", "rt_err_type"), alCons(alCons("rt_b_pvec_set", "rt_err_type"), alCons(alCons("rt_b_pvec_len", "rt_err_type"), a6))) }; return a6 }()
	a8 := func() any { if ((bits & 1024) == 0) { return alCons(alCons("rt_w1d_map_put_unchecked", "rt_err_type"), alCons(alCons("rt_w1d_hnode_eq", "rt_err_type"), alCons(alCons("rt_w1d_hash_hnode", "rt_err_type"), a7))) }; return a7 }()
	a9 := func() any { if ((bits & 2048) == 0) { return alCons(alCons("rt_w2p_pfold_chunk_entry", "rt_err_type"), a8) }; return a8 }()
	if ((bits & 4096) == 0) {
		return alCons(alCons("rt_w2p_pmap_chunk_entry", "rt_err_type"), a9)
	} else {
		return a9
	}
}

// True when any symbol in `refs` enters an arena (`rt_arena_enter`).
// local
func xaAirRtRefsUseArenaP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alEqual(alHead(refs), "rt_arena_enter") {
		return true
	} else {
		return xaAirRtRefsUseArenaP(alTail(refs))
	}
}

// Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects with module context.
func xaAirRtCompactObjAltsExt(uRefs any, extraRoots any, libP any, hasFfi any, allValP any, ffiFltP any, cmod any) any {
	parP := alOr(xaAirRtRefsUseParP(uRefs), func() any { return xaAirRtRefsUseParP(extraRoots) })
	tryP := alOr(
		parP,
		func() any {
			return alOr(xaAirRtRefsUseTryP(uRefs), func() any { return xaAirRtRefsUseTryP(extraRoots) })
		},
	)
	cloP := alOr(
		parP,
		func() any {
			return alOr(
				tryP,
				func() any {
					return alOr(xaAirRtRefsUseCloP(uRefs), func() any { return xaAirRtRefsUseCloP(extraRoots) })
				},
			)
		},
	)
	arenaP := alOr(
		parP,
		func() any {
			return alOr(xaAirRtRefsUseArenaP(uRefs), func() any { return xaAirRtRefsUseArenaP(extraRoots) })
		},
	)
	a0 := xaAppendFast(
		xaAirRtStandaloneJitAlts(),
		xaAppendFast(
			xaAirRtNonjitSbAlts(),
			[]any{alCons("rt_ffi_sb_cap_val", "rt_err_type"), alCons("rt_ffi_sb_cap_i64", "rt_err_type")},
		),
	)
	a1a := func() any {
		if alTruthy(parP) {
			return a0
		} else {
			return xaAppendFast(
				[]any{
					alCons("rt_w2p_poa_drop", "rt_lib_stop_threads_nopar"),
					alCons("rt_w2p_sbin_drop", "rt_w1s_los_drop"),
					alCons("rt_w2p_sbin_release_all_tc", "rt_w1s_los_release_all_tc"),
					alCons("rt_w2p_sym_young_clear", "rt_lib_stop_threads_nopar"),
				},
				xaAppendFast(xaAirRtCompactNoparAlts(), a0),
			)
		}
	}()
	a1 := func() any {
		if (!alTruthy(libP)) {
			return a1a
		} else {
			return xaAppendFast(
				[]any{
					alCons("rt_w1s_compile_run_p", "rt_lib_stop_threads_nopar"),
					alCons("rt_w1s_helper_spawn", "rt_lib_stop_threads_nopar"),
					alCons("rt_w1s_env_flag1", "rt_lib_stop_threads_nopar"),
					alCons("rt_w1s_env_old_va_cap", "rt_lib_stop_threads_nopar"),
				},
				a1a,
			)
		}
	}()
	i64ErrP := alOr(
		xaAirRtInListP("rt_err_i64_val", uRefs),
		func() any {
			return xaAirRtInListP("rt_err_i64_val", extraRoots)
		},
	)
	a2 := func() any { if alTruthy(cloP) { return a1 }; return alCons(alCons("rt_err_arity_clo", "rt_err_arity"), a1) }()
	a2a := func() any { if alTruthy(i64ErrP) { return a2 }; return alCons(alCons("rt_err_i64_msg", "rt_err_type"), a2) }()
	a2b := func() any {
		if alTruthy(arenaP) {
			return a2a
		} else {
			return xaAppendFast(
				[]any{
					alCons("rt_arena_unwind_to", "rt_aot_jit_unwind"),
					alCons("rt_arena_unwind_to_depth", "rt_aot_jit_unwind"),
					alCons("rt_w1s_sync_arenas", "rt_aot_jit_unwind"),
					alCons("rt_w1s_arena_grow", "rt_lib_stop_threads_nopar"),
				},
				a2a,
			)
		}
	}()
	a2c := func() any { if (alTruthy(libP) || alTruthy(hasFfi) || alTruthy(parP) || alTruthy(tryP)) { return a2b }; return alCons(alCons("rt_fatal_str", "rt_fatal_str_plain"), a2b) }()
	noConsts := ((!(cmod == nil)) &&
		(xaCmodXcmsymord(cmod) == nil) &&
		(xaCmodXcmbigord(cmod) == nil) &&
		(xaCmodXcmquos(cmod) == nil))
	noSymP := ((!alTruthy(parP)) &&
		(!alTruthy(tryP)) &&
		(!alTruthy(allValP)) &&
		(!(cmod == nil)) &&
		(xaCmodXcmsymord(cmod) == nil) &&
		(!alTruthy(xaAirRtRefsUseSymP(uRefs))) &&
		(!alTruthy(xaAirRtRefsUseSymP(extraRoots))))
	a2d := func() any { if alTruthy(noSymP) { return alCons(alCons("rt_intern_buf", "rt_intern_t_only"), alCons(alCons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a2c)) }; return a2c }()
	bits0 := xaAirRtDietScanBits(extraRoots, xaAirRtDietScanBits(uRefs, 0))
	bits := func() any { if alTruthy(ffiFltP) { return (bits0 | 1) }; return bits0 }()
	noAllocP := alAnd(
		noConsts,
		func() any {
			return alAnd(
				(!alTruthy(parP)),
				func() any {
					return alAnd(
						(!alTruthy(tryP)),
						func() any {
							return alAnd(
								(!alTruthy(cloP)),
								func() any {
									return alAnd(
										(!alTruthy(arenaP)),
										func() any {
											return alAnd(
												(!alTruthy(allValP)),
												func() any {
													return alAnd(
														(!alTruthy(ffiFltP)),
														func() any {
															return alAnd(((bits0 & 16383) == 0), func() any { return xaAirRtCliMinURefsOkP(uRefs) })
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	noFrzP := alAnd(
		(!alTruthy(parP)),
		func() any {
			return alAnd(
				noConsts,
				func() any {
					return alOr(
						(!alTruthy(libP)),
						func() any {
							return alAnd(noSymP, func() any { return (xaCmodXcmtops(cmod) == nil) })
						},
					)
				},
			)
		},
	)
	a2e := func() any {
		if (!alTruthy(noFrzP)) {
			return a2d
		} else if alTruthy(noAllocP) {
			return alCons(alCons("rt_freeze_const_globals", "rt_freeze_noop"), a2d)
		} else {
			return alCons(alCons("rt_freeze_const_globals", "rt_freeze_soft_init"), a2d)
		}
	}()
	if (!((bits & 16384) == 0)) {
		return a2e
	} else {
		a3 := func() any { if ((bits & 2) == 0) { return xaAppendFast(xaAirRtNoFutElfAlts(), a2e) }; return a2e }()
		if alTruthy(allValP) {
			return a3
		} else {
			a4 := func() any { if ((bits & 1) == 0) { return xaAppendFast(xaAirRtNoFltElfAlts(), a3) }; return a3 }()
			return xaAirRtAppendSubObjAlts(bits, a4)
		}
	}
}

// Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects (legacy 5-arg wrapper).
func xaAirRtCompactObjAlts(uRefs any, extraRoots any, libP any, allValP any, ffiFltP any) any {
	return xaAirRtCompactObjAltsExt(uRefs, extraRoots, libP, libP, allValP, ffiFltP, nil)
}

// Combined compact alternative list (JIT + no-par + non-JIT sandbox + no-closure-call arity stub) for object backends.
func xaAirRtCompactAllAlts() any {
	return alCons(alCons("rt_err_arity_clo", "rt_err_arity"), xaAppendFast(
		xaAirRtStandaloneJitAlts(),
		xaAppendFast(
			xaAirRtCompactNoparAlts(),
			xaAppendFast(xaAirRtNonjitSbAlts(), xaAirRtNoFutElfAlts()),
		),
	))
}

// True when a runtime symbol name can invoke a closure indirectly through `rt_call_clo` / `rt_call_clo_vec`.
// local
func xaAirRtRefUsesCloP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alOr(
				alEqual(nm, "rt_call_clo"),
				func() any {
					return alOr(
						alEqual(nm, "rt_call_clo_vec"),
						func() any {
							return alOr(
								alEqual(nm, "rt_b_apply"),
								func() any {
									return alOr(
										alEqual(nm, "rt_b_funcall"),
										func() any {
											return alOr(
												alEqual(nm, "rt_b_xa_try"),
												func() any {
													return alOr(
														alEqual(nm, "rt_b_map_fold"),
														func() any {
															return alOr(alEqual(nm, "rt_b_pvec_fold"), func() any { return xaAirRtRefUsesParP(nm) })
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when any symbol in `refs` can invoke a closure indirectly.
// local
func xaAirRtRefsUseCloP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alTruthy(xaAirRtRefUsesCloP(alHead(refs))) {
		return true
	} else {
		return xaAirRtRefsUseCloP(alTail(refs))
	}
}

// True when a runtime symbol name can initialize or spawn actors, nodes, futures, work-steal pool workers, or ACR threads.
// local
func xaAirRtRefUsesParP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alOr(
				stringEqAt(nm, 0, "rt_b_spawn"),
				func() any {
					return alOr(
						stringEqAt(nm, 0, "rt_b_send"),
						func() any {
							return alOr(
								stringEqAt(nm, 0, "rt_b_recv"),
								func() any {
									return alOr(
										stringEqAt(nm, 0, "rt_b_self"),
										func() any {
											return alOr(
												stringEqAt(nm, 0, "rt_b_monitor"),
												func() any {
													return alOr(
														stringEqAt(nm, 0, "rt_b_node_"),
														func() any {
															return alOr(
																stringEqAt(nm, 0, "rt_b_par_"),
																func() any {
																	return alOr(
																		stringEqAt(nm, 0, "rt_b_pmap"),
																		func() any {
																			return alOr(
																				stringEqAt(nm, 0, "rt_b_pfold"),
																				func() any {
																					return alOr(
																						stringEqAt(nm, 0, "rt_b_future"),
																						func() any {
																							return alOr(
																								stringEqAt(nm, 0, "rt_b_force"),
																								func() any {
																									return alOr(
																										stringEqAt(nm, 0, "rt_b_make_pid"),
																										func() any {
																											return alOr(
																												stringEqAt(nm, 0, "rt_acr_"),
																												func() any {
																													return alOr(
																														stringEqAt(nm, 0, "rt_pal_thread_"),
																														func() any {
																															return (alEqual(nm, "rt_w2p_enter_multicore") || alEqual(nm, "rt_w2p_pool_init"))
																														},
																													)
																												},
																											)
																										},
																									)
																								},
																							)
																						},
																					)
																				},
																			)
																		},
																	)
																},
															)
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when any symbol in `refs` can spawn runtime concurrency threads (actors, nodes, futures, or pool).
func xaAirRtRefsUseParP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alTruthy(xaAirRtRefUsesParP(alHead(refs))) {
		return true
	} else {
		return xaAirRtRefsUseParP(alTail(refs))
	}
}

// True when any `(orig . alt)` edge in `alts` targets routine `tgt`.
// local
func xaAirRtAltsHasTargetP(alts any, tgt any) any {
	if (alts == nil) {
		return nil
	} else if alEqual(alTail(alHead(alts)), tgt) {
		return true
	} else {
		return xaAirRtAltsHasTargetP(alTail(alts), tgt)
	}
}

// Apply raw alias edges onto `(recs . aliases)` without adding implicit non-JIT defaults.
// local
func xaAirRtApplyAliasEdges(alts any, recs any, aliases any) any {
	if (alts == nil) {
		return alCons(recs, aliases)
	} else {
		edge := alHead(alts)
		return xaAirRtApplyAliasEdges(
			alTail(alts),
			func() any { if (recs == nil) { return nil }; return alDel(recs, alHead(edge)) }(),
			xaSbPut(alHead(edge), alTail(edge), aliases),
		)
	}
}

// Override old entry names for the runtime dependency walk. When `alts` is non-nil (any non-JIT standalone or
// compact object build), also installs the unconditional non-JIT sandbox-mode-2 aliases and (when no-par is active)
// `rt_w1s_fut_weak_sweep -> rt_lib_actor_detach_nopar` so wave preparation and selection stay identical.
func xaAirRtStandaloneJitAliases(alts any, recs any, aliases any) any {
	if (alts == nil) {
		return alCons(recs, aliases)
	} else {
		base := xaAirRtNonjitSbAlts()
		base1 := func() any { if alTruthy(xaAirRtAltsHasTargetP(alts, "rt_sb_unlock_locks_nopar")) { return alCons(alCons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"), base) }; return base }()
		p0 := xaAirRtApplyAliasEdges(base1, recs, aliases)
		return xaAirRtApplyAliasEdges(alts, alHead(p0), alTail(p0))
	}
}

// Select reachable raw routines. A non-nil link mode also trims portable data; `compact` selects no-JIT
// alternatives, and `compact-lib` (or `(compact-lib . alts)`) additionally drops unused error/arena/concurrency roots
// for `--lib` objects. Always preserve complete signatures and the original ABI labels.
func xaAirRtShakenRawFromRefsOpts(target any, uRefs any, extraRoots any, linkMode any, index any) any {
	forms := xaAirRtFullMergedFormsFor(target)
	maps := xaAirRtRawBuildMapsAndLbls(
		forms,
		map[any]any{},
		map[any]any{},
		xaAirRtDefaultSigs(),
		nil,
		map[any]any{},
	)
	bodyM := nth(0, maps)
	aliasM0 := nth(1, maps)
	sigs := nth(2, maps)
	errRoots := nth(3, maps)
	lblMap := xaAirRtAddTrampLbls(nth(4, maps))
	clP := (alEq(linkMode, alSym("compact-lib")) ||
		(pairp(linkMode) && alEq(alHead(linkMode), alSym("compact-lib"))))
	cmpP := alOr(
		clP,
		func() any {
			return (alEq(linkMode, alSym("compact")) ||
				(pairp(linkMode) && alEq(alHead(linkMode), alSym("compact"))))
		},
	)
	clCloP := alAnd(
		clP,
		func() any {
			return alOr(xaAirRtRefsUseCloP(uRefs), func() any { return xaAirRtRefsUseCloP(extraRoots) })
		},
	)
	coreRoots := func() any {
		if alTruthy(clP) {
			if alTruthy(clCloP) {
				return alCons("rt_err_arity_clo", xaAirRtCompactLibCoreRoots())
			} else {
				return xaAirRtCompactLibCoreRoots()
			}
		} else if alTruthy(cmpP) {
			return xaAirRtCompactCoreRoots()
		} else {
			return xaAirRtShakeCoreRoots()
		}
	}()
	wl0 := func() any { if alTruthy(cmpP) { return xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs)) }; return xaRevPrepend(errRoots, xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs))) }()
	alts := func() any {
		if (pairp(linkMode) &&
			(alEq(alHead(linkMode), alSym("compact")) || alEq(alHead(linkMode), alSym("compact-lib")))) {
			return alTail(linkMode)
		} else if alTruthy(clP) {
			a0 := func() any { if (alTruthy(xaAirRtRefsUseParP(uRefs)) || alTruthy(xaAirRtRefsUseParP(extraRoots))) { return xaAirRtStandaloneJitAlts() }; return xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtCompactNoparAlts()) }()
			if alTruthy(clCloP) {
				return a0
			} else {
				return alCons(alCons("rt_err_arity_clo", "rt_err_arity"), a0)
			}
		} else if alEq(linkMode, alSym("compact")) {
			if (alTruthy(xaAirRtRefsUseParP(uRefs)) || alTruthy(xaAirRtRefsUseParP(extraRoots))) {
				return xaAirRtStandaloneJitAlts()
			} else {
				return xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtCompactNoparAlts())
			}
		} else {
			return nil
		}
	}()
	aliasM := func() any { if (alts == nil) { return aliasM0 }; return alTail(xaAirRtStandaloneJitAliases(alts, nil, aliasM0)) }()
	bcloTbl := xaAirRtBcloTable()
	visited := func() any { if alTruthy(linkMode) { return xaAirRtRawWorklistIndexed(wl0, map[any]any{}, aliasM, bodyM, target, bcloTbl, index) }; return xaAirRtRawWorklist(wl0, map[any]any{}, aliasM, bodyM, target, bcloTbl) }()
	keptForms0 := xaAirRtRawFilterForms(forms, visited, nil)
	keptForms := func() any {
		if alTruthy(xaAirRtStaticTargetP(target)) {
			return xaAirRtDropPalData(
				keptForms0,
				xaAirRtPalDataLabelSet(xaAirRtPalData(), map[any]any{}),
				(!(xaSbGet("rt_ffi_trap_msg", visited) == nil)),
				nil,
			)
		} else {
			return keptForms0
		}
	}()
	dr := xaAirRtSplitModItems(keptForms, nil, nil)
	return []any{
		func() any { if alTruthy(linkMode) { return xaAirRtRawLiveData(alHead(dr), visited, nil) }; return alHead(dr) }(),
		alTail(dr),
		sigs,
		lblMap,
		visited,
	}
}

// Pre-shakes raw merged runtime routines before lowering with an explicit `link-mode`, returning (rt-mod . full-lbl-map).
func xaAirRtShakenModFromRefsMode(target any, uRefs any, extraRoots any, fixEffP any, linkMode any) any {
	raw := xaAirRtShakenRawFromRefsOpts(target, uRefs, extraRoots, linkMode, nil)
	fns0 := xaAirRtLowerRoutines(nth(1, raw), target, nth(2, raw))
	fns := func() any { if alTruthy(fixEffP) { return xaAirLFixEffectsOpts(fns0, true) }; return fns0 }()
	return alCons(xaAirMkMod("xa_rt_full", nth(0, raw), fns, []any{"privileged"}), nth(3, raw))
}

// Pre-shakes raw merged runtime routines before lowering to skip dead routines, returning (rt-mod . full-lbl-map).
func xaAirRtShakenModFromRefsOpts(target any, uRefs any, extraRoots any, fixEffP any) any {
	return xaAirRtShakenModFromRefsMode(target, uRefs, extraRoots, fixEffP, nil)
}

// Split the target's complete runtime without lowering it, including its platform-specific stubs.
func xaAirRtFullRawAndLblMapFor(target any) any {
	forms := xaAirRtFullMergedFormsFor(target)
	sigs := xaAirRtScanModSigs(forms, xaAirRtDefaultSigs())
	dr := xaAirRtSplitModItems(forms, nil, nil)
	return []any{
		alHead(dr),
		alTail(dr),
		sigs,
		xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(forms, map[any]any{})),
	}
}

// Select the x86-64 SysV raw runtime for the template generator and stock x86-64 linker.
func xaAirRtFullRawAndLblMap() any {
	return xaAirRtFullRawAndLblMapFor("x86-64")
}

// Analyze feature preconditions over the entire x86-64 runtime, never an individually compiled routine.
func xaAirRtFpreTable() any {
	return xaBeX64FpxPreconds(alHead(xaAirRtFullModAndLblMap("x86-64")))
}

// Give raw backend regression fixtures the same exact numeric leaves as the production runtime.
func xaAirRtLinkFixture(user any) any {
	rt := xaAirRtFullModAndLblMap("x86-64")
	fns := xaAirModFuncs(alHead(rt))
	maps := xaAirRtShakeBuildRtMaps(fns, map[any]any{}, map[any]any{}, nil)
	roots := xaAirRtShakeScanModFns(xaAirModFuncs(user), nil)
	live := xaAirRtShakeWorklist(roots, map[any]any{}, nth(1, maps), alHead(maps))
	kept := xaAirLFixEffectsOpts(xaAirRtShakeFilterFns(fns, live, nil), true)
	return alCons(xaAirMkMod(
		xaAirModName(user),
		xaAirModData(user),
		xaAppendFast(xaAirModFuncs(user), kept),
		xaAirModAttrs(user),
	), alTail(rt))
}

// Builds a name -> t membership map over raw (routine ...) forms (stands in for lowered-function lookups).
func xaAirRtRformNamesMap(rforms any, m any) any {
	if (rforms == nil) {
		return m
	} else {
		nm := xaAirRtRoutineName(alHead(rforms))
		return xaAirRtRformNamesMap(
			alTail(rforms),
			func() any { if stringp(nm) { return xaSbPut(nm, true, m) }; return m }(),
		)
	}
}

// Returns one lowered function's distinct builtin-closure labels in first-occurrence order (per-function slice
// of `xa-air-rt-collect-fns-bclos`, so parallel workers can scan their own functions).
func xaAirRtFnBcloList(fn any, tbl any) any {
	blks := xaAirFnBlocks(fn)
	return reverse(alTail(xaAirRtCollectBlksBclos(blks, 0, xaAirVNblks(blks), tbl, map[any]any{}, nil)))
}

// Per-function builtin-closure label lists for a lowered function list (module order).
func xaAirRtFnsBcloLists(fns any, tbl any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirRtFnsBcloLists(alTail(fns), tbl, alCons(xaAirRtFnBcloList(alHead(fns), tbl), acc))
	}
}

// Appends the not-yet-seen labels of one ordered label list onto a (seen . acc-rev) accumulator pair.
func xaAirRtMergeBcloList(xs any, seen any, acc any) any {
	if (xs == nil) {
		return alCons(seen, acc)
	} else if alTruthy(xaSbHasP(alHead(xs), seen)) {
		return xaAirRtMergeBcloList(alTail(xs), seen, acc)
	} else {
		return xaAirRtMergeBcloList(alTail(xs), xaSbPut(alHead(xs), true, seen), alCons(alHead(xs), acc))
	}
}

// Folds per-function builtin-closure lists (in module function order) into a global (seen . acc-rev) pair,
// matching a sequential `xa-air-rt-collect-fns-bclos` scan of the same functions.
func xaAirRtMergeFnBcloLists(lists any, seen any, acc any) any {
	if (lists == nil) {
		return alCons(seen, acc)
	} else {
		m := xaAirRtMergeBcloList(alHead(lists), seen, acc)
		return xaAirRtMergeFnBcloLists(alTail(lists), alHead(m), alTail(m))
	}
}

// Same result as `xa-air-rt-collect-bclo-refs` for a runtime module whose functions were scanned per function
// (`fn-lists`, module order) instead of materialized: then data, `cmod` data and `cmod` quotes are scanned.
func xaAirRtBcloRefsFromFnLists(fnLists any, data any, cmod any, tbl any) any {
	r0 := xaAirRtMergeFnBcloLists(fnLists, map[any]any{}, nil)
	r1 := xaAirRtScanSexpBclos(data, tbl, alHead(r0), alTail(r0))
	r2 := func() any { if (cmod == nil) { return r1 }; return xaAirRtScanSexpBclos(xaCmodXcmdata(cmod), tbl, alHead(r1), alTail(r1)) }()
	r3 := func() any { if (cmod == nil) { return r2 }; return xaAirRtScanSexpBclos(xaCmodXcmquos(cmod), tbl, alHead(r2), alTail(r2)) }()
	return reverse(alTail(r3))
}

// Pre-shakes and lowers the portable runtime from a user AIR module's references with explicit link mode.
func xaAirRtShakenModAndLblMapMode(target any, userLmod any, extraRoots any, fixEffP any, linkMode any) any {
	uRefs := func() any { if (userLmod == nil) { return nil }; return xaAirRtShakeScanModFns(xaAirModFuncs(userLmod), nil) }()
	return xaAirRtShakenModFromRefsMode(target, uRefs, extraRoots, fixEffP, linkMode)
}

// Pre-shakes and lowers the portable runtime from a user AIR module's references with optional effect fixup.
func xaAirRtShakenModAndLblMapOpts(target any, userLmod any, extraRoots any, fixEffP any) any {
	return xaAirRtShakenModAndLblMapMode(target, userLmod, extraRoots, fixEffP, nil)
}

// Pre-shakes and lowers the portable runtime (without effect fixup) together with its full label map.
func xaAirRtShakenModAndLblMap(target any, userLmod any, extraRoots any) any {
	return xaAirRtShakenModAndLblMapOpts(target, userLmod, extraRoots, nil)
}

// Returns only the pre-shaken lowered AIR runtime module for a user program and extra roots.
func xaAirRtShakenMod(target any, userLmod any, extraRoots any) any {
	return alHead(xaAirRtShakenModAndLblMapOpts(target, userLmod, extraRoots, nil))
}

// Deduplicates runtime symbol names while preserving stable export order for the JIT symbol table.
func xaAirRtJitSymsDedup(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		s := alHead(xs)
		if (stringp(s) && (xaSbGet(s, seen) == nil)) {
			return xaAirRtJitSymsDedup(alTail(xs), xaSbPut(s, true, seen), alCons(s, acc))
		} else {
			return xaAirRtJitSymsDedup(alTail(xs), seen, acc)
		}
	}
}

// Emits rt_tail_guard_chk, the standalone return-value check of the x86-64 tail guard: rax = return value
// (preserved), r11 = guard code (0..21); clears gs:224 (MV marker) and clobbers only r10/r11.
// local
func xaAirRtEmitTailGuardChkX64Onto(acc any) any {
	return xaAsm(
		acc,
		label("rt_tail_guard_chk"),
		movGsi64(224, 0),
		cmpRi(11, 0),
		jcc("e", ".Lrt_tg_ok"),
		cmpRi(11, 1),
		jcc("ne", ".Lrt_tg_c6"),
		testRi(0, 7),
		jcc("e", ".Lrt_tg_ok"),
		movRr(7, 0),
		movRr(6, 0),
		jmp("rt_err_i64_val"),
		label(".Lrt_tg_c6"),
		cmpRi(11, 6),
		jcc("ne", ".Lrt_tg_c17"),
		cmpRi(0, 7),
		jcc("e", ".Lrt_tg_ok"),
		movRr(10, 0),
		andRi(10, 7),
		cmpRi(10, 1),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_c17"),
		cmpRi(11, 17),
		jcc("ne", ".Lrt_tg_c7"),
		movRr(10, 0),
		andRi(10, 7),
		cmpRi(10, 0),
		jcc("e", ".Lrt_tg_ok"),
		cmpRi(10, 6),
		jcc("e", ".Lrt_tg_ok"),
		cmpRi(10, 5),
		jcc("ne", "rt_err_type"),
		movRm(10, 0, -5),
		andRi(10, 248),
		cmpRi(10, 216),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_c7"),
		cmpRi(11, 7),
		jcc("ne", ".Lrt_tg_tags"),
		movRr(10, 0),
		andRi(10, 7),
		cmpRi(10, 5),
		jcc("ne", "rt_err_type"),
		movRm(10, 0, -5),
		andRi(10, 248),
		cmpRi(10, 104),
		jcc("e", ".Lrt_tg_ok"),
		cmpRi(10, 120),
		jcc("e", ".Lrt_tg_ok"),
		cmpRi(10, 152),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_tags"),
		movRr(10, 0),
		andRi(10, 7),
		cmpRi(11, 3),
		jcc("ne", ".Lrt_tg_t4"),
		cmpRi(10, 2),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_t4"),
		cmpRi(11, 4),
		jcc("ne", ".Lrt_tg_t5"),
		cmpRi(10, 3),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_t5"),
		cmpRi(11, 5),
		jcc("ne", ".Lrt_tg_t9"),
		cmpRi(10, 1),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_t9"),
		cmpRi(11, 9),
		jcc("ne", ".Lrt_tg_t18"),
		cmpRi(10, 4),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_t18"),
		cmpRi(11, 18),
		jcc("ne", ".Lrt_tg_sub"),
		cmpRi(10, 6),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_sub"),
		cmpRi(10, 5),
		jcc("ne", "rt_err_type"),
		movRm(10, 0, -5),
		andRi(10, 248),
		cmpRi(11, 2),
		jcc("ne", ".Lrt_tg_s8"),
		cmpRi(10, 216),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s8"),
		cmpRi(11, 8),
		jcc("ne", ".Lrt_tg_s10"),
		cmpRi(10, 168),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s10"),
		cmpRi(11, 10),
		jcc("ne", ".Lrt_tg_s11"),
		cmpRi(10, 200),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s11"),
		cmpRi(11, 11),
		jcc("ne", ".Lrt_tg_s12"),
		cmpRi(10, 72),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s12"),
		cmpRi(11, 12),
		jcc("ne", ".Lrt_tg_s13"),
		cmpRi(10, 136),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s13"),
		cmpRi(11, 13),
		jcc("ne", ".Lrt_tg_s14"),
		cmpRi(10, 56),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s14"),
		cmpRi(11, 14),
		jcc("ne", ".Lrt_tg_s15"),
		cmpRi(10, 88),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s15"),
		cmpRi(11, 15),
		jcc("ne", ".Lrt_tg_s16"),
		cmpRi(10, 184),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s16"),
		cmpRi(11, 16),
		jcc("ne", ".Lrt_tg_s19"),
		cmpRi(10, 248),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s19"),
		cmpRi(11, 19),
		jcc("ne", ".Lrt_tg_s20"),
		cmpRi(10, 176),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s20"),
		cmpRi(11, 20),
		jcc("ne", ".Lrt_tg_s21"),
		cmpRi(10, 120),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s21"),
		cmpRi(11, 21),
		jcc("ne", ".Lrt_tg_s22"),
		cmpRi(10, 152),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s22"),
		cmpRi(11, 22),
		jcc("ne", ".Lrt_tg_s23"),
		cmpRi(10, 64),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_s23"),
		cmpRi(11, 23),
		jcc("ne", "rt_err_type"),
		cmpRi(10, 96),
		jcc("e", ".Lrt_tg_ok"),
		jmp("rt_err_type"),
		label(".Lrt_tg_ok"),
		ret(),
	)
}

// Emits the x86-64 O(1)-stack return-guard and MV-truncation trampoline (`rt_tail_guard`, `rt_tail_guard_ret`,
// `rt_tail_guard_chk`) onto an xa-asm accumulator.
// Entry (via jmp after caller epilogue): rdi..r9 = args 0..5, r10 = clo, r11 = target code addr,
// rax = guard code (0 = MV truncation only, 1..23 = primitive type guard + MV truncation).
// Pushes at most one 0-GC-slot frame ([rbp-8] = 0, [rbp-16] = 49-bit exact-order guard state):
//   bits  2..23: mask_B  (non-fix guards inner to the most recent fix guard)
//   bit   24   : has_fix (whether code 1 / i64 guard is active)
//   bits 25..48: mask_A  (non-fix guards outer to the most recent fix guard, shifted by 25)
func xaAirRtEmitTailGuardX64Onto(acc any) any {
	return xaAsm(
		acc,
		label("rt_tail_guard"),
		push(0),
		push(1),
		push(7),
		leaRip(7, "rt_tail_guard_ret"),
		movRm(1, 4, 24),
		cmpRr(1, 7),
		jcc("ne", ".Lrt_tg_push_new"),
		cmpRi(0, 0),
		jcc("e", ".Lrt_tg_go"),
		cmpRi(0, 1),
		jcc("ne", ".Lrt_tg_upd_b"),
		movRm(1, 4, 32),
		movRr(7, 1),
		andRi(7, 16777212),
		shlRi(7, 25),
		andRi(1, -16777216),
		orRr(1, 7),
		orRi(1, 16777216),
		movMr(4, 32, 1),
		jmp(".Lrt_tg_go"),
		label(".Lrt_tg_upd_b"),
		movRr(1, 0),
		movRi(7, 1),
		shlRcl(7),
		movRm(1, 4, 32),
		orRr(1, 7),
		movMr(4, 32, 1),
		label(".Lrt_tg_go"),
		pop(7),
		pop(1),
		pop(0),
		jmpR(11),
		label(".Lrt_tg_push_new"),
		cmpRi(0, 0),
		jcc("e", ".Lrt_tg_push"),
		cmpRi(0, 1),
		jcc("ne", ".Lrt_tg_init_b"),
		movRi(0, 16777216),
		jmp(".Lrt_tg_push"),
		label(".Lrt_tg_init_b"),
		movRr(1, 0),
		movRi(0, 1),
		shlRcl(0),
		label(".Lrt_tg_push"),
		pop(7),
		pop(1),
		addRi(4, 8),
		push(5),
		movRr(5, 4),
		pushI(0),
		push(0),
		callR(11),
		label("rt_tail_guard_ret"),
		movRm(11, 5, -16),
		andRi(11, 16777212),
		call(".Lrt_tg_chk_mask"),
		movRm(11, 5, -16),
		testRi(11, 16777216),
		jcc("e", ".Lrt_tg_p3"),
		movRi(11, 1),
		call("rt_tail_guard_chk"),
		label(".Lrt_tg_p3"),
		movRm(11, 5, -16),
		shrRi(11, 25),
		call(".Lrt_tg_chk_mask"),
		movGsi64(224, 0),
		movRr(4, 5),
		pop(5),
		ret(),
		label(".Lrt_tg_chk_mask"),
		cmpRi(11, 0),
		jcc("e", ".Lrt_tg_cm_done"),
		push(11),
		bsfRr(11, 11),
		call("rt_tail_guard_chk"),
		pop(11),
		leaRm(10, 11, -1),
		andRr(11, 10),
		jmp(".Lrt_tg_chk_mask"),
		label(".Lrt_tg_cm_done"),
		ret(),
		xaAirRtEmitTailGuardChkX64Onto,
	)
}

// Raw-pointer FD builtins (`sys-fd-read-ptr`, `sys-fd-read-exact-ptr`, `sys-fd-write-ptr`, which need `io` + `ffi`):
// their entry routines and builtin closures.
func xaAirRtRawFdPtrSymP(s any) any {
	return (alEqual(s, "rt_b_sys_fd_read_ptr") ||
		alEqual(s, "rt_b_sys_fd_read_exact_ptr") ||
		alEqual(s, "rt_b_sys_fd_write_ptr") ||
		alEqual(s, "rt_clo_sys_fd_read_ptr") ||
		alEqual(s, "rt_clo_sys_fd_read_exact_ptr") ||
		alEqual(s, "rt_clo_sys_fd_write_ptr"))
}

// Predicate excluding --lib/PAL/FFI routines from the static zero-libc ELF64 JIT symbol table. JIT units, Tier-1
// sandboxes included, are never granted `ffi`, so nothing that touches raw memory is linkable from one: `rt_ffi_*`,
// the in-place `rt_fbip_ffi_*`, the `rt_clo_ffi_*` builtin closures and the raw-pointer `sys-fd-*-ptr` symbols.
func xaAirRtJitSkipKeyP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alOr(
				((alLen(s) >= 7) && alEqual(alSub(s, 0, 7), "rt_lib_")),
				func() any {
					return alOr(
						((alLen(s) >= 7) && alEqual(alSub(s, 0, 7), "rt_pal_")),
						func() any {
							return alOr(
								((alLen(s) >= 7) && alEqual(alSub(s, 0, 7), "rt_ffi_")),
								func() any {
									return alOr(
										((alLen(s) >= 12) && alEqual(alSub(s, 0, 12), "rt_fbip_ffi_")),
										func() any {
											return alOr(
												((alLen(s) >= 11) && alEqual(alSub(s, 0, 11), "rt_clo_ffi_")),
												func() any {
													return alOr(xaAirRtRawFdPtrSymP(s), func() any { return alEqual(s, "rt_init_main_tc") })
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Tail-recursively filters out --lib/PAL/FFI symbols from the static JIT symbol list.
func xaAirRtJitFilterKeys(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		return xaAirRtJitFilterKeys(
			alTail(xs),
			func() any { if alTruthy(xaAirRtJitSkipKeyP(x)) { return acc }; return alCons(x, acc) }(),
		)
	}
}

// Builds the complete exported JIT symbol list (runtime functions, trampolines, BSS globals, and rt_clo_* closures);
// every source passes the skip filter, so no hand-assembled leaf or RW global in a raw-memory namespace is exported.
func xaAirRtJitSymsFrom(lmap any) any {
	bclo := xaAirRtBcloTable()
	tramps := []any{
		"_start",
		"rt_gc_entry",
		"rt_x64_wr_slow",
		"rt_call_clo",
		"rt_call_clo_vec",
		"rt_tail_guard",
		"rt_tail_guard_chk",
		"rt_b_xa_try",
		"rt_unwind_return",
		"rt_bad_ret",
		"rt_try_catch",
		"rt_clone_thread",
		"rt_jit_invoke_tramp",
		"rt_sb_longjmp",
		"rt_sha256_blocks_shani",
		"rt_crc32c_hw",
		"rt_x64_detect_avx2_fma",
		"rt_x64_detect_avx512vl_dq",
		"rt_x64_detect_sse41",
		"rt_x64_detect_sha_ni",
		"rt_aead_hw_probe",
		"rt_aead_aes128_ecb_hw",
		"rt_aead_aes_ecb_hw",
		"rt_aead_aes128_cbcmac_hw",
		"rt_aead_aes128_ctr_hw",
		"rt_aead_aes128_gcm_hw",
		"rt_aead_aes256_gcm_hw",
		"rt_aead_chacha20_avx2",
		"rt_aead_chacha20_avx512",
		"rt_aead_aes256_gcm_siv_hw",
		"rt_argon2_fill_block_avx512",
		"rt_argon2_fill_block_avx2",
		"rt_sha512_hw_probe",
		"rt_sha512_blocks_hw",
		"rt_sha512_blocks_avx512",
		"rt_pqc_hw_probe",
		"rt_keccak4x_hw",
		"rt_keccak1x_hw",
		"rt_keccak1x_avx512",
		"rt_keccak1x_absorb_avx512",
		"rt_ntt_avx2",
		"rt_pqmul_avx2",
		"rt_ecc_hw_probe",
		"rt_fe25519_mul_hw",
		"rt_fe25519_sq_hw",
		"rt_p256_mont_mul_hw",
		"rt_p256_mont_sq_hw",
		"rt_fe25519_add_hw",
		"rt_fe25519_sub_hw",
		"rt_p256_add_hw",
		"rt_p256_sub_hw",
		"rt_p256_dbl_hw",
		"rt_p256_madd_hw",
		"rt_fe25519_ed_dbl_hw",
		"rt_fe25519_ed_add_hw",
		"rt_ecc_lookup_hw",
		"rt_p384_mont_mul_hw",
		"rt_p384_mont_sq_hw",
		"rt_p384_add_hw",
		"rt_p384_sub_hw",
		"rt_p384_lookup_hw",
		"rt_modexp_hw_probe",
		"rt_mont_mul_hw",
		"rt_mont_sqr_hw",
		"rt_mont_gather_hw",
		"rt_mont_rmodn_hw",
		"rt_cons_slow",
		"rt_f64_xmm0_to_int",
		"rt_bytes_notstr",
		"rt_err_i64_r0",
		"rt_err_i64_r1",
		"rt_err_i64_r2",
		"rt_err_i64_r3",
		"rt_err_i64_r4",
		"rt_err_i64_r5",
		"rt_err_i64_r6",
		"rt_err_i64_r7",
		"rt_err_i64_r8",
		"rt_err_i64_r9",
		"rt_err_i64_r10",
		"rt_err_i64_r11",
		"rt_err_i64_r12",
		"rt_err_i64_r13",
		"rt_err_i64_r14",
		"rt_err_i64_r15",
	}
	globals := []any{
		"xa_bss_base",
		"rt_static_roots_start",
		"rt_val_t",
		"rt_val_empty_str",
		"rt_user_cli_list",
		"rt_cli_call_args",
		"rt_static_roots_end",
		"rt_str_empty",
		"rt_jit_symtab",
		"rt_opt_sbworker",
		"rt_dyn_roots_head",
		"rt_mut_roots_head",
		"rt_const_roots_head",
		"rt_arena_stack",
		"rt_rem_head",
		"rt_arena_epoch_gen",
		"rt_cli_argc",
		"rt_cli_argv",
		"rt_cli_envp",
		"rt_main_stk_limit",
		"rt_const_frozen",
		"rt_perm_lock",
		"rt_perm_ptr",
		"rt_perm_end",
		"rt_sym_lock",
		"rt_sym_buckets",
		"rt_hash_seed",
		"rt_semi_size",
		"rt_multicore_active",
		"rt_weak_swept",
		"rt_node_id",
		"rt_next_local_id",
		"rt_ffi_handle_next_gen",
		"rt_actor_lock",
		"rt_actor_buckets",
		"rt_mon_fl_lock",
		"rt_mon_freelist",
		"rt_msg_slab_lock",
		"rt_msg_slab_head",
		"rt_msg_slab_cnt",
		"rt_xf_blk_lock",
		"rt_xf_blk_head",
		"rt_xf_blk_cnt",
		"rt_dead_thr_lock",
		"rt_dead_thr_head",
		"rt_pool_lock",
		"rt_pool_inited",
		"rt_pool_nworkers",
		"rt_pool_wake_seq",
		"rt_pool_l0_lock",
		"rt_pool_l0_job",
		"rt_pool_l0_gen",
		"rt_pool_l0_done",
		"rt_pool_l0_scratch",
		"rt_pool_l0_inline_job",
		"rt_pool_l1_lock",
		"rt_pool_l1_job",
		"rt_pool_l1_done",
		"rt_pool_l1_helpers",
		"rt_pool_l1_inline_job",
		"rt_pool_fut_lock",
		"rt_pool_fut_ring",
		"rt_pool_fut_head",
		"rt_pool_fut_tail",
		"rt_peer_lock",
		"rt_peer_buckets",
		"rt_listen_fd",
		"rt_listen_port",
		"rt_tcp_conn_cnt",
		"rt_remote_pend",
		"rt_cpend_next",
		"rt_conn_pend",
		"rt_hs_next",
		"rt_hs_slots",
		"rt_ux_fd_lock",
		"rt_ux_fd_generation",
		"rt_unix_fd_tab",
		"rt_shm_generation",
		"rt_shm_tab",
		"rt_proc_lock",
		"rt_proc_generation",
		"rt_rl_stdin_poison",
		"rt_media_hw_flags",
		"rt_proc_tab",
		"rt_has_avx2_fma",
		"rt_has_f16c",
		"rt_has_sse41",
		"rt_has_avx512vl_dq",
		"rt_has_sha_ni",
		"rt_has_sse42",
		"rt_mmap_tab",
		"rt_uring_tab",
		"rt_slab_pool",
	}
	all := xaAppendFast(mapKeys(lmap), xaAppendFast(tramps, xaAppendFast(globals, mapKeys(bclo))))
	return xaAirRtJitSymsDedup(xaAirRtJitFilterKeys(all, nil), map[any]any{}, nil)
}

// Returns the full deduplicated JIT runtime symbol table derived from the full merged label map.
func xaAirRtJitSyms() any {
	return xaAirRtJitSymsFrom(xaAirRtFullFnLblMap())
}

// Exclude closed-entry x64 routines from the JIT address table; only guarded runtime callers may reach them.
func xaAirRtJitSymsX64(lmap any, p any) any {
	return xaAirRtJitDropFpre(xaAirRtJitSymsFrom(lmap), p, nil)
}

// Preserve export ordering while omitting entries that depend on an incoming feature proof.
// local
func xaAirRtJitDropFpre(names any, p any, rev any) any {
	if (names == nil) {
		return reverse(rev)
	} else {
		nm := alHead(names)
		return xaAirRtJitDropFpre(
			alTail(names),
			p,
			func() any { if alTruthy(xaSbGetVal(nm, p)) { return rev }; return alCons(nm, rev) }(),
		)
	}
}

// Tests whether a symbol references any JIT or sandbox runtime entry point or closure.
func xaAirRtJitRefP(sym any) any {
	return (alEqual(sym, "rt_b_xa_jit_call") ||
		alEqual(sym, "rt_b_xa_jit_sandbox") ||
		alEqual(sym, "rt_b_xa_jit_sandbox_stats") ||
		alEqual(sym, "rt_b_xa_jit_sandbox_isolated") ||
		alEqual(sym, "rt_build_jit_symalist") ||
		alEqual(sym, "rt_clo_xa_jit_call") ||
		alEqual(sym, "rt_clo_xa_jit_sandbox") ||
		alEqual(sym, "rt_clo_xa_jit_sandbox_stats") ||
		alEqual(sym, "rt_clo_xa_jit_sandbox_isolated"))
}

// Reports whether any symbol in a reference list invokes JIT or sandbox runtime support.
func xaAirRtAnyJitRefP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alTruthy(xaAirRtJitRefP(alHead(refs))) {
		return true
	} else {
		return xaAirRtAnyJitRefP(alTail(refs))
	}
}

// Tests whether a compiled module defines a JIT compiler entry function (xa-jit-compile*).
func xaAirRtJitFnNameP(nm any) any {
	return (alEqual(nm, "xa-jit-compile") ||
		alEqual(nm, "xa-jit-compile-sandbox") ||
		alEqual(nm, "xa_jit_compile") ||
		alEqual(nm, "xa_jit_compile_sandbox"))
}

// Reports whether any function in a module is a JIT compiler entry point.
func xaAirRtAnyJitFnP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(xaAirRtJitFnNameP(xaAirFnName(alHead(fns)))) {
		return true
	} else {
		return xaAirRtAnyJitFnP(alTail(fns))
	}
}

// Determines whether a lowered module requires the full JIT symbol table and unshaken runtime exports.
func xaAirRtModUsesJitP(lmod any) any {
	if (lmod == nil) {
		return nil
	} else {
		return alOr(
			xaAirRtAnyJitFnP(xaAirModFuncs(lmod)),
			func() any {
				return alOr(
					xaAirRtAnyJitRefP(xaAirRtShakeScanModFns(xaAirModFuncs(lmod), nil)),
					func() any {
						return xaAirRtAnyJitRefP(xaAirRtCollectBcloRefs(lmod, nil))
					},
				)
			},
		)
	}
}

// Filters candidate JIT symbol names to those actually defined in the linked symbol map.
func xaAirRtFilterDefinedSyms(syms any, defMap any, acc any) any {
	if (syms == nil) {
		return reverse(acc)
	} else {
		s := alHead(syms)
		return xaAirRtFilterDefinedSyms(
			alTail(syms),
			defMap,
			func() any { if (xaSbGet(s, defMap) == nil) { return acc }; return alCons(s, acc) }(),
		)
	}
}

// Builds a name-presence map from a list of AIR functions for subset parity assertions.
func xaAirRtFnNamesMap(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		return xaAirRtFnNamesMap(alTail(fns), xaSbPut(xaAirFnName(alHead(fns)), true, m))
	}
}

// Checks that every function in a list is present in a target name map.
func xaAirRtFnSubsetP(fns any, targetM any) any {
	if (fns == nil) {
		return true
	} else if (xaSbGet(xaAirFnName(alHead(fns)), targetM) == nil) {
		return nil
	} else {
		return xaAirRtFnSubsetP(alTail(fns), targetM)
	}
}

// True when IR instructions a, b are `(15 r lbl)` (lea-rip) then `(71 360 r)`: lbl becomes the gs:[360] landing pad
// that rt_sb_longjmp jumps to.
func xaAirRtM4bPadPairP(a any, b any) any {
	return (pairp(a) &&
		pairp(b) &&
		alEqual(alHead(a), 15) &&
		alEqual(alHead(b), 71) &&
		alEqual(nth(1, b), 360) &&
		alEqual(nth(2, b), nth(1, a)))
}

// Collects, in order, every rt_sb_longjmp landing-pad label the M4b x86-64 trampoline IR xs publishes in gs:[360].
func xaAirRtM4bUnwindPads(xs any, acc any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return reverse(acc)
	} else if alTruthy(xaAirRtM4bPadPairP(alHead(xs), alHead(alTail(xs)))) {
		return xaAirRtM4bUnwindPads(alTail(alTail(xs)), alCons(nth(2, alHead(xs)), acc))
	} else {
		return xaAirRtM4bUnwindPads(alTail(xs), acc)
	}
}

// Returns the IR instructions after the label `(0 lbl)` in xs, or nil when xs never defines lbl.
func xaAirRtM4bAfterLabel(xs any, lbl any) any {
	if (xs == nil) {
		return nil
	} else if (pairp(alHead(xs)) && alEqual(alHead(alHead(xs)), 0) && alEqual(nth(1, alHead(xs)), lbl)) {
		return alTail(xs)
	} else {
		return xaAirRtM4bAfterLabel(alTail(xs), lbl)
	}
}

// True when the straight-line prefix xs of a landing pad (up to its first label, branch, call, ret or jmp-r) reloads
// each GC-root callee-saved register rbx/r14/r15 from an rbp frame slot (`(2 reg 5 off)`) and keeps it; flags r3/r14/r15
// record the reloads seen so far, and a later mov-rr / mov-ri / gs load into that register clears its flag.
func xaAirRtM4bPadReloadsP(xs any, r3 any, r14 any, r15 any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		stop := (alEqual(op, 0) ||
			alEqual(op, 5) ||
			alEqual(op, 7) ||
			alEqual(op, 9) ||
			alEqual(op, 21) ||
			alEqual(op, 60))
		ld := (alEqual(op, 2) && alEqual(nth(2, ins), 5))
		wr := (alEqual(op, 1) || alEqual(op, 4) || alEqual(op, 70))
		dst := func() any { if (alTruthy(ld) || alTruthy(wr)) { return nth(1, ins) }; return -1 }()
		if alTruthy(stop) {
			return alAnd(r3, func() any { return alAnd(r14, func() any { return r15 }) })
		} else {
			return xaAirRtM4bPadReloadsP(
				alTail(xs),
				func() any { if alEqual(dst, 3) { return ld }; return r3 }(),
				func() any { if alEqual(dst, 14) { return ld }; return r14 }(),
				func() any { if alEqual(dst, 15) { return ld }; return r15 }(),
			)
		}
	}
}

// Returns the landing pads in lbls whose straight-line prefix in the trampoline IR ir reaches a call (or any branch)
// before reloading rbx/r14/r15 from the counted frame. rt_sb_longjmp restores the entry-time TC+376..392 copies,
// which no GC updates, and rt_gc_entry pushes those registers as roots.
func xaAirRtM4bStalePads(ir any, lbls any, acc any) any {
	if (lbls == nil) {
		return reverse(acc)
	} else {
		return xaAirRtM4bStalePads(
			ir,
			alTail(lbls),
			func() any { if alTruthy(xaAirRtM4bPadReloadsP(xaAirRtM4bAfterLabel(ir, alHead(lbls)), nil, nil, nil)) { return acc }; return alCons(alHead(lbls), acc) }(),
		)
	}
}

// True when the string s is an element of the list xs.
func xaAirRtM4bStrInP(s any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xaAirRtM4bStrInP(s, alTail(xs))
	}
}

// Verifies the full M4b merged runtime on x86-64 and aarch64, label-map parity, pre-shaken vs post-shaken soundness,
// that every x86-64 rt_sb_longjmp landing pad reloads its GC-updated rbx/r14/r15 before any call, that the JIT
// symbol list exports no raw-memory, --lib or PAL symbol, and that the BMI2 probe matches its ALIEN_NO_BMI2 key.
func xaAirRtM4bSelftest() any {
	mX64 := xaAirRtFullMod("x86-64")
	mA64 := xaAirRtFullMod("aarch64")
	vx64 := xaAirVerifyModOpts(mX64, true)
	va64 := xaAirVerifyModOpts(mA64, true)
	e0 := func() any { if alTruthy(alHead(vx64)) { return nil }; return alCons(alCat("x64 full verify failed: ", alStr(nth(1, vx64))), nil) }()
	e1 := func() any { if alTruthy(alHead(va64)) { return e0 }; return alCons(alCat("a64 full verify failed: ", alStr(nth(1, va64))), e0) }()
	lmap := xaAirRtFullFnLblMap()
	loweredLmap := xaAirRtAddTrampLbls(xaAirRtBuildFnLblLoop(xaAirModFuncs(mX64), map[any]any{}))
	e2 := func() any {
		if (alEqual(lmap, loweredLmap) &&
			alEqual(alTail(xaSbGet("rt_b_sha256", lmap)), []any{"rt_b_sha256", nil, 1}) &&
			alEqual(alTail(xaSbGet("rt_b_hmac_sha256", lmap)), []any{"rt_b_hmac_sha256", nil, 2}) &&
			alEqual(alTail(xaSbGet("rt_b_funcall", lmap)), []any{"rt_b_funcall", nil, -1}) &&
			alEqual(alTail(xaSbGet("rt_b_apply", lmap)), []any{"rt_b_apply", nil, -1}) &&
			alEqual(alTail(xaSbGet("rt_b_xa_jit_sandbox", lmap)), []any{"rt_b_xa_jit_sandbox", nil, -1}) &&
			alEqual(alTail(xaSbGet("rt_clone_thread", lmap)), []any{"rt_clone_thread", nil, 4}) &&
			alEqual(alTail(xaSbGet("rt_jit_invoke_tramp", lmap)), []any{"rt_jit_invoke_tramp", nil, 7}) &&
			alEqual(alTail(xaSbGet("rt_call_clo_vec", lmap)), []any{"rt_call_clo_vec", nil, 2}) &&
			alEqual(alTail(xaSbGet("rt_lib_run_init_on_tc", lmap)), []any{"rt_lib_run_init_on_tc", nil, 1}) &&
			alEqual(alTail(xaSbGet("xa_init_program", lmap)), []any{"xa_init_program", nil, 0}) &&
			alEqual(alTail(xaSbGet("rt_aead_hw_probe", lmap)), []any{"rt_aead_hw_probe", nil, 1}) &&
			alEqual(alTail(xaSbGet("rt_aead_aes128_ecb_hw", lmap)), []any{"rt_aead_aes128_ecb_hw", nil, 1}) &&
			alEqual(alTail(xaSbGet("rt_aead_aes128_gcm_hw", lmap)), []any{"rt_aead_aes128_gcm_hw", nil, 1}) &&
			alEqual(alTail(xaSbGet("rt_aead_aes256_gcm_hw", lmap)), []any{"rt_aead_aes256_gcm_hw", nil, 1}) &&
			alEqual(alTail(xaSbGet("rt_aead_chacha20_avx2", lmap)), []any{"rt_aead_chacha20_avx2", nil, 1})) {
			return e1
		} else {
			return alCons("full fn-lbl-map check failed", e1)
		}
	}()
	shkX64 := xaAirRtShakeMod(nil, mX64, nil)
	shkPrX64 := xaAirRtShakenModAndLblMapOpts("x86-64", nil, nil, true)
	shknX64 := alHead(shkPrX64)
	shkA64 := xaAirRtShakeMod(nil, mA64, nil)
	shknA64 := alHead(xaAirRtShakenModAndLblMapOpts("aarch64", nil, nil, true))
	vshkX64 := xaAirVerifyModOpts(shknX64, true)
	vshkA64 := xaAirVerifyModOpts(shknA64, true)
	e3 := func() any {
		if (alTruthy(alHead(vshkX64)) &&
			alTruthy(alHead(vshkA64)) &&
			alEqual(alTail(shkPrX64), lmap) &&
			alTruthy(xaAirRtFnSubsetP(
				xaAirModFuncs(shkX64),
				xaAirRtFnNamesMap(xaAirModFuncs(shknX64), map[any]any{}),
			)) &&
			alTruthy(xaAirRtFnSubsetP(
				xaAirModFuncs(shkA64),
				xaAirRtFnNamesMap(xaAirModFuncs(shknA64), map[any]any{}),
			))) {
			return e2
		} else {
			return alCons("shaken-mod parity/verify failed", e2)
		}
	}()
	trampIr := xaAirM4bTrampolineIr()
	pads := xaAirRtM4bUnwindPads(trampIr, nil)
	stale := xaAirRtM4bStalePads(trampIr, pads, nil)
	e4 := func() any {
		if (!(alTruthy(xaAirRtM4bStrInP("rt_sb_catch", pads)) &&
			alTruthy(xaAirRtM4bStrInP("rt_try_catch", pads)))) {
			return alCons(alCat("m4b unwind landing pads not found: ", alStr(pads)), e3)
		} else if (stale == nil) {
			return e3
		} else {
			return alCons(alCat("m4b unwind landing pads use stale TC+376..392 rbx/r14/r15: ", alStr(stale)), e3)
		}
	}()
	leaks := xaAirRtJitRawLeaks(xaAirRtJitSymsFrom(lmap), nil)
	e5a := func() any { if (leaks == nil) { return e4 }; return alCons(alCat("rt_jit_symtab exports raw-memory/--lib/PAL symbols: ", alStr(leaks)), e4) }()
	probe := []any{
		"rt_b_sys_fd_pread_ptr",
		"rt_clo_sys_fd_writev_ptr",
		"rt_clo_pal_mmap",
		"rt_fbip_lib_init",
		"rt_w1x_ffi_peek",
		"rt_b_sys_fd_read",
		"rt_w1s_mmap_anon",
		"rt_calibrate_ptr",
	}
	plk := xaAirRtJitRawLeaks(probe, nil)
	e5 := func() any {
		if alEqual(plk, []any{
			"rt_b_sys_fd_pread_ptr",
			"rt_clo_sys_fd_writev_ptr",
			"rt_clo_pal_mmap",
			"rt_fbip_lib_init",
			"rt_w1x_ffi_peek",
		}) {
			return e5a
		} else {
			return alCons(alCat("xa-air-rt-jit-raw-leaks misses Phase 23 raw-symbol shapes: ", alStr(plk)), e5a)
		}
	}()
	bkey := xaRtBmi2ProbeKey(xaRtFfiBmi2X64Ir(), 0, nil, 0)
	e6 := func() any { if alEqual(bkey, "ALIEN_NO_BMI2=") { return e5 }; return alCons(alCat("rt_ffi_bmi2_probe env key is not ALIEN_NO_BMI2=: ", alStr(bkey)), e5) }()
	if (e6 == nil) {
		return []any{true, "xa-air-rt-m4b-selftest", xaListLen(xaAirModFuncs(mX64))}
	} else {
		return []any{nil, "xa-air-rt-m4b-selftest", reverse(e6)}
	}
}

// JIT-exported names (in order) that `xa-air-rt-jit-raw-leak-p` flags; nil when `rt_jit_symtab` is clean.
func xaAirRtJitRawLeaks(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		s := alHead(xs)
		return xaAirRtJitRawLeaks(
			alTail(xs),
			func() any { if alTruthy(xaAirRtJitRawLeakP(s)) { return alCons(s, acc) }; return acc }(),
		)
	}
}

// Whether JIT-exported name `s` reaches raw-memory, --lib or PAL code: a skip-listed name, any name containing the
// `_ffi_`, `_pal_` or `_lib_` marker (escaped namespaces such as `rt_fbip_ffi_*` or `rt_clo_pal_*` carry them too), or
// any raw-pointer FD routine or closure `rt_{b,clo}_sys_fd_*_ptr` (the Phase 23 opus_r16 jit_symtab scan's pattern).
func xaAirRtJitRawLeakP(s any) any {
	return alOr(
		xaAirRtJitSkipKeyP(s),
		func() any {
			return (stringp(s) &&
				((stringFind(s, "_ffi_", 0) >= 0) ||
					(stringFind(s, "_pal_", 0) >= 0) ||
					(stringFind(s, "_lib_", 0) >= 0) ||
					(((stringFind(s, "rt_b_sys_fd_", 0) == 0) || (stringFind(s, "rt_clo_sys_fd_", 0) == 0)) &&
						(alLen(s) >= 4) &&
						alEqual(alSub(s, alWrap((alLen(s) - 4)), alLen(s)), "_ptr"))))
		},
	)
}

// Asserts that every GC/allocator routine carries noguard and never declares a GC-traced val SSA slot.
func xaAirRtCheckGcNogcSlots(fns any, names any, errs any) any {
	if (names == nil) {
		return errs
	} else {
		nm := alHead(names)
		fn := xaAirRtFindFn(fns, nm)
		if (fn == nil) {
			return xaAirRtCheckGcNogcSlots(fns, alTail(names), alCons(alCat("missing GC fn: ", nm), errs))
		} else {
			hasVal := xaAirRtValtblHasValP(xaAirFnValord(fn), xaAirFnValtbl(fn))
			hasNg := xaAirVHasAttrP(xaAirFnAttrs(fn), "noguard")
			e1 := func() any { if alTruthy(hasVal) { return alCons(alCat("GC fn uses val type (N>0): ", nm), errs) }; return errs }()
			e2 := func() any { if alTruthy(hasNg) { return e1 }; return alCons(alCat("GC fn missing noguard: ", nm), e1) }()
			return xaAirRtCheckGcNogcSlots(fns, alTail(names), e2)
		}
	}
}

// Finds a lowered AIR function by exact string name in a module's function list.
func xaAirRtFindFn(fns any, nm any) any {
	if (fns == nil) {
		return nil
	} else if alEqual(xaAirFnName(alHead(fns)), nm) {
		return alHead(fns)
	} else {
		return xaAirRtFindFn(alTail(fns), nm)
	}
}

// Checks whether a lowered function's SSA value table contains any GC-traced "val"-typed slot.
func xaAirRtValtblHasValP(vord any, valtbl any) any {
	if (vord == nil) {
		return nil
	} else {
		e := xaSbGet(alHead(vord), valtbl)
		ty := func() any { if (e == nil) { return nil }; return nth(1, alTail(e)) }()
		if (stringp(ty) && alEqual(ty, "val")) {
			return true
		} else {
			return xaAirRtValtblHasValP(alTail(vord), valtbl)
		}
	}
}

// Checks whether any instruction in a block issues a direct call to a named target routine.
func xaAirRtInstsCallP(insts any, i any, n any, target any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirInstOp(ins)
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call") && pairp(args) && alEqual(alHead(args), []any{alSym("imm-sym"), target})) {
			return true
		} else {
			return xaAirRtInstsCallP(insts, alWrap((i + 1)), n, target)
		}
	}
}

// Checks whether any block in a function calls or tailcalls a named target routine.
func xaAirRtBlksCallP(blocks any, b any, nb any, target any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (alTruthy(xaAirRtInstsCallP(insts, 0, xaAirVNinsts(insts), target)) ||
			((!(tm == nil)) &&
				alEqual(xaAirTermOp(tm), "tailcall") &&
				pairp(targs) &&
				alEqual(alHead(targs), []any{alSym("imm-sym"), target}))) {
			return true
		} else {
			return xaAirRtBlksCallP(blocks, alWrap((b + 1)), nb, target)
		}
	}
}

// Reports whether a lowered AIR function directly calls or tailcalls a given target symbol.
func xaAirRtFnCallsP(fn any, target any) any {
	blocks := xaAirFnBlocks(fn)
	return xaAirRtBlksCallP(blocks, 0, xaAirVNblks(blocks), target)
}

// Returns the first non-void return operand found across a function's basic blocks.
func xaAirRtBlksRetOp(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := xaAirVBlkAt(blocks, b)
		tm := xaAirBlkTerm(blk)
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((!(tm == nil)) && alEqual(xaAirTermOp(tm), "ret") && pairp(targs)) {
			return alHead(targs)
		} else {
			return xaAirRtBlksRetOp(blocks, alWrap((b + 1)), nb)
		}
	}
}

// Extracts the return operand of a single-return test function for selftest assertions.
func xaAirRtFnRetOp(fn any) any {
	blocks := xaAirFnBlocks(fn)
	return xaAirRtBlksRetOp(blocks, 0, xaAirVNblks(blocks))
}

// Selftest probe: lowers a one-routine module returning (arch-id) for the named target descriptor and reports
// whether it folded to the constant want (1 for AArch64 targets, 0 for x86-64).
func xaAirRtSelftestArchTdP(tname any, want any) any {
	m := xaAirRtLowerModGroups(
		"m4b_arch_td",
		xaTgtLookup(tname),
		nil,
		[]any{
			[]any{
				[]any{
					alSym("routine"),
					"f_arch_td",
					nil,
					alSym("->"),
					[]any{alSym("i64")},
					[]any{alSym("ret"), []any{alSym("arch-id")}},
				},
			},
		},
	)
	f := xaAirRtFindFn(xaAirModFuncs(m), "f_arch_td")
	return ((!(f == nil)) && alEqual(xaAirRtFnRetOp(f), []any{alSym("imm-i"), want}))
}

// Selftest group: verifies both core modules, their x86-64 print/parse roundtrip, the noguard GC slot
// invariant and the function-label map entries; returns the reversed error list.
// local
func xaAirRtSelftestCoreChecks(mX64 any, mA64 any) any {
	vx64 := xaAirVerifyModOpts(mX64, true)
	va64 := xaAirVerifyModOpts(mA64, true)
	e0 := func() any { if alTruthy(alHead(vx64)) { return nil }; return alCons(alCat("x64 verify failed: ", alStr(nth(1, vx64))), nil) }()
	e1 := func() any { if alTruthy(alHead(va64)) { return e0 }; return alCons(alCat("a64 verify failed: ", alStr(nth(1, va64))), e0) }()
	px64 := xaAirParseStr(xaAirPrintMod(mX64))
	e2 := func() any { if alTruthy(alHead(px64)) { return e1 }; return alCons(alCat("x64 print/parse failed: ", alStr(alTail(px64))), e1) }()
	e3 := xaAirRtCheckGcNogcSlots(
		xaAirModFuncs(mX64),
		[]any{
			"rt_alloc",
			"rt_alloc_slow",
			"rt_gc_copy",
			"rt_gc_scan_range",
			"rt_gc_scan_obj",
			"rt_gc_sweep_syms",
			"rt_gc_run",
			"rt_gc_grow_for",
		},
		e2,
	)
	lmap := xaAirRtCoreFnLblMap()
	e4 := func() any {
		if (alEqual(alTail(xaSbGet("rt_b_cons", lmap)), []any{"rt_b_cons", nil, 2}) &&
			alEqual(alTail(xaSbGet("rt_b_vec", lmap)), []any{"rt_b_vec", nil, -1}) &&
			alEqual(alTail(xaSbGet("rt_b_not", lmap)), []any{"rt_b_not", nil, 1}) &&
			alEqual(alTail(xaSbGet("rt_intern_buf", lmap)), []any{"rt_intern_buf", nil, 2}) &&
			alEqual(alTail(xaSbGet("rt_err_type", lmap)), []any{"rt_err_type", nil, 0})) {
			return e3
		} else {
			return alCons("fn-lbl-map check failed", e3)
		}
	}()
	return e4
}

// Selftest group: lowers target-specific impl with break, continue and shadowing for AArch64 and verifies it.
// local
func xaAirRtSelftestImplCheck(e4 any) any {
	tmod := xaAirRtLowerMod(
		"t_impl",
		[]any{
			[]any{
				alSym("routine"),
				"f_impl",
				[]any{[]any{alSym("n"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sum"), alSym("i64"), 0}, []any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("i"), alSym("i64"), 99}},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("i"), 2}, []any{alSym("continue")}},
						[]any{alSym("if"), []any{alSym(">"), alSym("i"), 5}, []any{alSym("break")}},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{alSym("set!"), alSym("sum"), []any{alSym("+"), alSym("sum"), alSym("i")}},
							},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("set!"),
									alSym("sum"),
									[]any{alSym("+"), alSym("sum"), []any{alSym("*"), alSym("i"), 2}},
								},
							},
							[]any{
								alSym("portable"),
								[]any{alSym("set!"), alSym("sum"), []any{alSym("+"), alSym("sum"), alSym("i")}},
							},
						},
					},
					[]any{alSym("ret"), alSym("sum")},
				},
			},
		},
		"aarch64",
	)
	vt := xaAirVerifyModOpts(tmod, true)
	e5 := func() any { if alTruthy(alHead(vt)) { return e4 }; return alCons(alCat("t_impl verify failed: ", alStr(nth(1, vt))), e4) }()
	return e5
}

// Selftest group: the rt_gc_grow_for gc_entry and equal-branch set! regressions.
// local
func xaAirRtSelftestGrowEqset(mX64 any, mA64 any, e5 any) any {
	growX64 := xaAirRtFindFn(xaAirModFuncs(mX64), "rt_gc_grow_for")
	growA64 := xaAirRtFindFn(xaAirModFuncs(mA64), "rt_gc_grow_for")
	e6 := func() any {
		if ((!(growX64 == nil)) &&
			(!(growA64 == nil)) &&
			alTruthy(xaAirRtFnCallsP(growX64, "rt_gc_entry")) &&
			(!(alTruthy(xaAirRtFnCallsP(growX64, "rt_gc_run")))) &&
			alTruthy(xaAirRtFnCallsP(growA64, "rt_gc_entry")) &&
			(!(alTruthy(xaAirRtFnCallsP(growA64, "rt_gc_run"))))) {
			return e5
		} else {
			return alCons("rt_gc_grow_for gc_entry check failed", e5)
		}
	}()
	eqsetMod := xaAirRtLowerMod(
		"t_eq_set",
		[]any{
			[]any{
				alSym("routine"),
				"f_eq_set",
				[]any{[]any{alSym("c"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("x"), alSym("i64"), 10}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("c"), 0},
						[]any{alSym("set!"), alSym("x"), alSym("y")},
						[]any{alSym("set!"), alSym("x"), alSym("y")},
					},
					[]any{alSym("ret"), alSym("x")},
				},
			},
		},
		"x86-64",
	)
	veq := xaAirVerifyModOpts(eqsetMod, true)
	eqsetFn := xaAirRtFindFn(xaAirModFuncs(eqsetMod), "f_eq_set")
	e7 := func() any {
		if (alTruthy(alHead(veq)) &&
			(!(eqsetFn == nil)) &&
			alEqual(xaAirRtFnRetOp(eqsetFn), []any{alSym("var"), "y"})) {
			return e6
		} else {
			return alCons("t_eq_set check failed", e6)
		}
	}()
	return e7
}

// Selftest fixture: the M4b Alien-S v2 frontend data form and routines (memory, float, bit, atomic and
// closure ops) lowered for both targets by xa-air-rt-selftest-m4b-checks.
// local
func xaAirRtSelftestM4bForms() any {
	return []any{
		[]any{alSym("data"), "d_m4b", "string", "m4b"},
		[]any{
			alSym("routine"),
			"f_arch",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("ret"), 999},
		},
		[]any{
			alSym("routine"),
			"f_mem_jit",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("alloca"), 64}}},
				[]any{alSym("icache-flush"), []any{alSym("ptr->i64"), alSym("p")}, 64},
				[]any{alSym("ret"), []any{alSym("ptr->i64"), alSym("p")}},
			},
		},
		[]any{
			alSym("routine"),
			"f_float",
			[]any{
				[]any{alSym("x"), alSym("i64")},
				[]any{alSym("a"), alSym("f64")},
				[]any{alSym("b"), alSym("f64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("c"),
						alSym("f64"),
						[]any{
							alSym("fadd"),
							[]any{
								alSym("fsub"),
								[]any{alSym("fmul"), alSym("a"), alSym("b")},
								[]any{alSym("fdiv"), alSym("a"), []any{alSym("f"), 2.0}},
							},
							[]any{alSym("fsqrt"), []any{alSym("f"), 9.0}},
						},
					},
					[]any{alSym("cf"), alSym("f64"), []any{alSym("fma"), alSym("a"), alSym("b"), alSym("c")}},
					[]any{
						alSym("d"),
						alSym("f64"),
						[]any{alSym("fadd"), alSym("cf"), []any{alSym("i64->f64"), alSym("x")}},
					},
					[]any{alSym("f32a"), alSym("f32"), []any{alSym("f64->f32"), alSym("a")}},
					[]any{alSym("f32b"), alSym("f32"), []any{alSym("f64->f32"), alSym("b")}},
					[]any{
						alSym("f32c"),
						alSym("f32"),
						[]any{
							alSym("f32-fma"),
							alSym("f32a"),
							alSym("f32b"),
							[]any{
								alSym("f32-add"),
								[]any{alSym("f32-sub"), alSym("f32a"), alSym("f32b")},
								[]any{
									alSym("f32-mul"),
									alSym("f32a"),
									[]any{alSym("f32-div"), alSym("f32b"), []any{alSym("f64->f32"), []any{alSym("f"), 2.0}}},
								},
							},
						},
					},
					[]any{
						alSym("d2"),
						alSym("f64"),
						[]any{alSym("fadd"), alSym("d"), []any{alSym("f32->f64"), alSym("f32c")}},
					},
					[]any{
						alSym("ok"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("f=="), alSym("d2"), alSym("d2")},
							[]any{alSym("f!="), alSym("d2"), []any{alSym("f"), 0.0}},
							[]any{alSym("f<"), []any{alSym("f"), 1.0}, []any{alSym("f"), 2.0}},
							[]any{alSym("f<="), []any{alSym("f"), 1.0}, []any{alSym("f"), 1.0}},
							[]any{alSym("f>"), []any{alSym("f"), 2.0}, []any{alSym("f"), 1.0}},
							[]any{alSym("f>="), []any{alSym("f"), 2.0}, []any{alSym("f"), 2.0}},
							[]any{alSym("f-ord"), alSym("d2"), alSym("d2")},
						},
					},
					[]any{
						alSym("b64"),
						alSym("i64"),
						[]any{alSym("f64->bits"), []any{alSym("bits->f64"), []any{alSym("f64->bits"), alSym("d2")}}},
					},
					[]any{
						alSym("b32"),
						alSym("i32"),
						[]any{alSym("f32->bits"), []any{alSym("bits->f32"), []any{alSym("f32->bits"), alSym("f32c")}}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("+"),
						[]any{alSym("f64->i64"), alSym("d2")},
						alSym("b64"),
						[]any{alSym("zext"), alSym("i64"), alSym("b32")},
						[]any{alSym("if"), alSym("ok"), 1, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"f_bits",
			[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("popcnt"), alSym("x")}},
					[]any{alSym("l"), alSym("i64"), []any{alSym("clz"), alSym("x")}},
					[]any{alSym("tz"), alSym("i64"), []any{alSym("ctz"), alSym("x")}},
					[]any{
						alSym("sw"),
						alSym("i32"),
						[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("x")}},
					},
					[]any{alSym("r1"), alSym("i64"), []any{alSym("rotr32"), alSym("x"), 7}},
					[]any{alSym("r2"), alSym("i32"), []any{alSym("rotr32"), alSym("sw"), 5}},
					[]any{alSym("mh"), alSym("i64"), []any{alSym("mulh"), alSym("x"), alSym("y")}},
					[]any{alSym("umh"), alSym("i64"), []any{alSym("umulh"), alSym("x"), alSym("y")}},
					[]any{alSym("cy"), alSym("i64"), []any{alSym("cycles")}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("+"),
						alSym("p"),
						alSym("l"),
						alSym("tz"),
						[]any{alSym("zext"), alSym("i64"), alSym("sw")},
						alSym("r1"),
						[]any{alSym("zext"), alSym("i64"), alSym("r2")},
						alSym("mh"),
						alSym("umh"),
						alSym("cy"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"f_atomics",
			[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("alloca"), 64}},
					[]any{alSym("acc"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, 10},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("la"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
						[]any{alSym("lv"), alSym("i64"), []any{alSym("load-vol"), alSym("i64"), alSym("p"), 0}},
						[]any{alSym("xa"), alSym("i64"), []any{alSym("xadd"), alSym("i64"), alSym("p"), 0, 5}},
						[]any{alSym("xx"), alSym("i64"), []any{alSym("xchg"), alSym("i64"), alSym("p"), 0, 20}},
					},
					[]any{alSym("fence")},
					[]any{alSym("spin-hint")},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), 2},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("s"), alSym("i64")}, []any{alSym("ov1"), alSym("b1")}},
							[]any{alSym("add-ovf"), alSym("x"), alSym("y")},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("d"), alSym("i64")}, []any{alSym("ov2"), alSym("b1")}},
								[]any{alSym("sub-ovf"), alSym("s"), alSym("y")},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("m"), alSym("i64")}, []any{alSym("ov3"), alSym("b1")}},
									[]any{alSym("mul-ovf"), alSym("d"), alSym("y")},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{alSym("cas"), alSym("i64"), alSym("p"), 0, 20, 30},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{
												alSym("+"),
												alSym("acc"),
												alSym("m"),
												alSym("old"),
												[]any{
													alSym("if"),
													[]any{alSym("and"), alSym("ov1"), alSym("ov2"), alSym("ov3"), alSym("ok")},
													1,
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
						alSym("ret"),
						[]any{alSym("+"), alSym("acc"), alSym("la"), alSym("lv"), alSym("xa"), alSym("xx")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"f_clo",
			[]any{[]any{alSym("c"), alSym("val")}, []any{alSym("a"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{alSym("r"), alSym("val"), []any{alSym("call-clo"), alSym("c"), alSym("self"), alSym("a")}},
				},
				[]any{alSym("tailcall-clo"), alSym("c"), alSym("r")},
			},
		},
	}
}

// Selftest group: lowers the M4b fixture merged with an override group on both targets and checks
// verification, routine merging and (arch-id) folding.
// local
func xaAirRtSelftestM4bChecks(e7 any) any {
	m4bFormsA := xaAirRtSelftestM4bForms()
	m4bData := []any{alHead(m4bFormsA)}
	m4bR1 := alTail(m4bFormsA)
	m4bR2 := []any{
		[]any{
			alSym("routine"),
			"f_arch",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("ret"), []any{alSym("arch-id")}},
		},
		[]any{
			alSym("routine"),
			"f_merged_new",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("ret"), 77},
		},
	}
	m4bX64 := xaAirRtLowerModGroups("m4b_test", "x86-64", m4bData, []any{m4bR1, m4bR2})
	m4bA64 := xaAirRtLowerModGroups("m4b_test", "aarch64", m4bData, []any{m4bR1, m4bR2})
	vm4bX64 := xaAirVerifyModOpts(m4bX64, true)
	vm4bA64 := xaAirVerifyModOpts(m4bA64, true)
	e8 := func() any { if alTruthy(alHead(vm4bX64)) { return e7 }; return alCons(alCat("m4b x64 verify failed: ", alStr(nth(1, vm4bX64))), e7) }()
	e9 := func() any { if alTruthy(alHead(vm4bA64)) { return e8 }; return alCons(alCat("m4b a64 verify failed: ", alStr(nth(1, vm4bA64))), e8) }()
	archX64 := xaAirRtFindFn(xaAirModFuncs(m4bX64), "f_arch")
	archA64 := xaAirRtFindFn(xaAirModFuncs(m4bA64), "f_arch")
	newX64 := xaAirRtFindFn(xaAirModFuncs(m4bX64), "f_merged_new")
	e10 := func() any {
		if (alEqual(xaListLen(xaAirModFuncs(m4bX64)), 7) &&
			(!(archX64 == nil)) &&
			(!(archA64 == nil)) &&
			(!(newX64 == nil)) &&
			alEqual(xaAirRtFnRetOp(archX64), []any{alSym("imm-i"), 0}) &&
			alEqual(xaAirRtFnRetOp(archA64), []any{alSym("imm-i"), 1}) &&
			alEqual(xaAirRtFnRetOp(newX64), []any{alSym("imm-i"), 77})) {
			return e9
		} else {
			return alCons("m4b merge/arch-id check failed", e9)
		}
	}()
	return e10
}

// Selftest group: the non-b1 select regression, indexed routine-merge order and target-descriptor (arch-id).
// local
func xaAirRtSelftestMiscChecks(e10 any) any {
	badSelMod := xaAirRtLowerMod(
		"t_bad_sel",
		[]any{
			[]any{
				alSym("routine"),
				"f_bad_sel",
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("ret"), []any{alSym("select"), alSym("x"), 1, 0}},
			},
		},
		"x86-64",
	)
	vbadSel := xaAirVerifyModOpts(badSelMod, true)
	e11 := func() any { if (alHead(vbadSel) == nil) { return e10 }; return alCons("non-b1 (select x 1 0) unexpectedly passed verification", e10) }()
	merged := xaAirRtMergeRoutineGroups(
		[]any{
			nil,
			[]any{
				[]any{alSym("routine"), "b", 1},
				[]any{alSym("routine"), alSym("a"), 2},
				"b",
				nil,
				[]any{alSym("routine"), "b", 3},
			},
			[]any{
				[]any{alSym("routine"), "c", 4},
				[]any{alSym("routine"), alSym("b"), 5},
				[]any{alSym("extra"), alSym("form")},
				[]any{alSym("routine"), "c", 6},
			},
		},
		nil,
	)
	e12 := func() any {
		if alEqual(merged, []any{
			[]any{alSym("routine"), alSym("b"), 5},
			[]any{alSym("routine"), alSym("a"), 2},
			"b",
			nil,
			[]any{alSym("routine"), "c", 6},
			[]any{alSym("extra"), alSym("form")},
		}) {
			return e11
		} else {
			return alCons("indexed runtime merge changed declaration order or override semantics", e11)
		}
	}()
	e13 := func() any {
		if (alTruthy(xaAirRtSelftestArchTdP("aarch64-apple-darwin", 1)) &&
			alTruthy(xaAirRtSelftestArchTdP("aarch64-apple-ios", 1)) &&
			alTruthy(xaAirRtSelftestArchTdP("aarch64-linux-android", 1)) &&
			alTruthy(xaAirRtSelftestArchTdP("aarch64-linux", 1)) &&
			alTruthy(xaAirRtSelftestArchTdP("x86-64-linux-android", 0)) &&
			alTruthy(xaAirRtSelftestArchTdP("x86-64-linux", 0))) {
			return e12
		} else {
			return alCons("(arch-id) ignored the ISA of a target descriptor", e12)
		}
	}()
	return e13
}

// Self-test suite verifying M4a core and M4b Alien-S v2 lowering, print/parse roundtrip, noguard GC invariants, and regressions.
func xaAirRtSelftest() any {
	mX64 := xaAirRtCoreMod("x86-64")
	mA64 := xaAirRtCoreMod("aarch64")
	e13 := func() any {
		__th_1 := xaAirRtSelftestCoreChecks(mX64, mA64)
		__th_2 := xaAirRtSelftestImplCheck(__th_1)
		__th_3 := xaAirRtSelftestGrowEqset(mX64, mA64, __th_2)
		__th_4 := xaAirRtSelftestM4bChecks(__th_3)
		return xaAirRtSelftestMiscChecks(__th_4)
	}()
	if (e13 == nil) {
		return []any{true, "xa-air-rt-selftest", xaListLen(xaAirModFuncs(mX64))}
	} else {
		return []any{nil, "xa-air-rt-selftest", reverse(e13)}
	}
}

// Index each named routine once: keep its first position and last definition, and retain unnamed forms in place.
func xaAirRtIndexRoutineGroups(groups any, forms any, byName any, order any) any {
	if (!(forms == nil)) {
		f := alHead(forms)
		nm := xaAirRtRoutineName(f)
		if stringp(nm) {
			order1 := func() any { if alHas(byName, nm) { return order }; return alCons(nm, order) }()
			return xaAirRtIndexRoutineGroups(groups, alTail(forms), alPut(byName, nm, f), order1)
		} else {
			return xaAirRtIndexRoutineGroups(groups, alTail(forms), byName, alCons(alCons(nil, f), order))
		}
	} else if (groups == nil) {
		return alCons(byName, order)
	} else {
		return xaAirRtIndexRoutineGroups(alTail(groups), alHead(groups), byName, order)
	}
}

// Resolve names in declaration order without rescanning earlier waves; boxed unnamed forms bypass lookup.
func xaAirRtEmitRoutineGroups(order any, byName any, acc any) any {
	if (order == nil) {
		return acc
	} else {
		item := alHead(order)
		form := func() any { if stringp(item) { return alGet(byName, item) }; return alTail(item) }()
		return xaAirRtEmitRoutineGroups(alTail(order), byName, alCons(form, acc))
	}
}

// Merge raw runtime waves from an empty base in one index pass and one emission pass.
func xaAirRtMergeRoutineGroupsIndexed(groups any) any {
	indexed := xaAirRtIndexRoutineGroups(groups, nil, map[any]any{}, nil)
	return xaAirRtEmitRoutineGroups(alTail(indexed), alHead(indexed), nil)
}

// Pre-shake raw merged runtime routines for backends that need all portable data records.
func xaAirRtShakenRawFromRefs(target any, uRefs any, extraRoots any) any {
	return xaAirRtShakenRawFromRefsOpts(target, uRefs, extraRoots, nil, nil)
}

// Compute raw runtime reachability, also recording references to non-routine labels for static-data liveness.
func xaAirRtRawWorklistIndexed(wl any, visited any, aliasM any, bodyM any, target any, bcloTbl any, index any) any {
	if (wl == nil) {
		return visited
	} else {
		sym := alHead(wl)
		rest := alTail(wl)
		canon := func() any { if stringp(sym) { return xaSbGetVal(sym, aliasM) }; return nil }()
		key := func() any { if (canon == nil) { return sym }; return canon }()
		if ((!stringp(key)) || alTruthy(xaSbHasP(key, visited))) {
			return xaAirRtRawWorklistIndexed(rest, visited, aliasM, bodyM, target, bcloTbl, index)
		} else {
			visited1 := xaSbPut(key, true, visited)
			deps := func() any { if (canon == nil) { return nil }; return xaAirM4bTmplDeps(index, canon, rest) }()
			next := func() any {
				if (canon == nil) {
					clo := func() any { if ((alLen(key) >= 7) && alEqual(alSub(key, 0, 7), "rt_clo_")) { return xaSbGetVal(key, bcloTbl) }; return nil }()
					if (clo == nil) {
						return xaAirRtTrampDeps(key, rest)
					} else {
						return alCons(alHead(clo), rest)
					}
				} else if alTruthy(deps) {
					return alTail(deps)
				} else {
					return xaAirRtRawScanBody(xaSbGetVal(canon, bodyM), target, bcloTbl, rest)
				}
			}()
			return xaAirRtRawWorklistIndexed(next, visited1, aliasM, bodyM, target, bcloTbl, index)
		}
	}
}

// Filter portable data by label; only data referenced by a kept routine needs eager interning in a static ELF.
func xaAirRtRawLiveData(data any, visited any, acc any) any {
	if (data == nil) {
		return reverse(acc)
	} else {
		item := alHead(data)
		return xaAirRtRawLiveData(
			alTail(data),
			visited,
			func() any { if alTruthy(xaSbHasP(alHead(item), visited)) { return alCons(item, acc) }; return acc }(),
		)
	}
}

// Parse only the portable data a static ELF interns eagerly, straight from the flattened data forms: PAL-only labels
// (pal-m) and labels the reachability walk never recorded are dropped before parsing, keeping the merged order.
// Keep live data forms in `visited` while skipping unconditionally dropped PAL labels (`pal-m`) and
// gating `rt_d_ffi_*` diagnostic strings on `rt_ffi_trap_msg` reachability (matching `xa-air-rt-drop-pal-data`).
func xaAirRtLiveDataForms(forms any, palM any, visited any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		lbl := func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		if (stringp(lbl) &&
			(alTruthy(xaSbHasP(lbl, palM)) ||
				(!(alTruthy(xaSbHasP(lbl, visited)))) ||
				(alTruthy(xaAirRtPalFfiStrP(lbl)) && (!(alTruthy(xaSbHasP("rt_ffi_trap_msg", visited))))))) {
			return xaAirRtLiveDataForms(alTail(forms), palM, visited, acc)
		} else {
			dr := xaAirParseData(f)
			if alTruthy(xaAirErrP(dr)) {
				panic(alTail(dr))
			} else if (alTruthy(xaSbHasP(alHead(alTail(dr)), visited)) &&
				((!alTruthy(xaAirRtPalFfiStrP(alHead(alTail(dr))))) ||
					alTruthy(xaSbHasP("rt_ffi_trap_msg", visited)))) {
				return xaAirRtLiveDataForms(alTail(forms), palM, visited, alCons(alTail(dr), acc))
			} else {
				return xaAirRtLiveDataForms(alTail(forms), palM, visited, acc)
			}
		}
	}
}

// The program-independent half of `xa-air-rt-live-data-forms` (a fused wave computes it on a worker): every portable
// data form but the PAL-only ones (pal-m), parsed, each paired with the builtin-closure labels a scan of the record
// finds, in scan order. Returns ((label kind payload) . closures) pairs in merged order.
func xaAirRtStaticDataItems(forms any, palM any, tbl any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		lbl := func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		if (stringp(lbl) && alTruthy(xaSbHasP(lbl, palM))) {
			return xaAirRtStaticDataItems(alTail(forms), palM, tbl, acc)
		} else {
			dr := xaAirParseData(f)
			if alTruthy(xaAirErrP(dr)) {
				panic(alTail(dr))
			} else {
				return xaAirRtStaticDataItems(
					alTail(forms),
					palM,
					tbl,
					alCons(alCons(alTail(dr), reverse(alTail(xaAirRtScanSexpBclos([]any{alTail(dr)}, tbl, map[any]any{}, nil)))), acc),
				)
			}
		}
	}
}

// Keep the `xa-air-rt-static-data-items` records whose label the reachability walk recorded (gating `rt_d_ffi_*`
// strings on `rt_ffi_trap_msg` reachability), in order. Returns (records . per-record-closure-lists).
func xaAirRtLiveDataItems(items any, visited any, acc any, bacc any) any {
	if (items == nil) {
		return alCons(reverse(acc), reverse(bacc))
	} else {
		it := alHead(items)
		lbl := alHead(alHead(it))
		if (alTruthy(xaSbHasP(lbl, visited)) &&
			((!alTruthy(xaAirRtPalFfiStrP(lbl))) || alTruthy(xaSbHasP("rt_ffi_trap_msg", visited)))) {
			return xaAirRtLiveDataItems(alTail(items), visited, alCons(alHead(it), acc), alCons(alTail(it), bacc))
		} else {
			return xaAirRtLiveDataItems(alTail(items), visited, acc, bacc)
		}
	}
}

// `xa-air-rt-bclo-refs-from-fn-lists` without a module, for data records whose closures were scanned per record
// (`data-lists`, in record order): the same first-occurrence merge without walking the payloads again.
func xaAirRtBcloRefsFromLists(fnLists any, dataLists any) any {
	r0 := xaAirRtMergeFnBcloLists(fnLists, map[any]any{}, nil)
	r1 := xaAirRtMergeFnBcloLists(dataLists, alHead(r0), alTail(r0))
	return reverse(alTail(r1))
}

// Map routine names (a template-selected runtime carries names) back to their merged raw forms; forms pass through.
func xaAirRtNamedForms(rforms any) any {
	if ((rforms == nil) || (!stringp(alHead(rforms)))) {
		return rforms
	} else {
		return xaAirRtNamesToForms(
			rforms,
			xaAirRtIndexFormsByName(xaAirRtFullMergedForms(), map[any]any{}),
			nil,
		)
	}
}

// Index the merged raw routine forms by routine name.
func xaAirRtIndexFormsByName(forms any, m any) any {
	if (forms == nil) {
		return m
	} else {
		nm := xaAirRtRoutineName(alHead(forms))
		return xaAirRtIndexFormsByName(
			alTail(forms),
			func() any { if stringp(nm) { return xaSbPut(nm, alHead(forms), m) }; return m }(),
		)
	}
}

// Look every name up in the form index, raising on a name that is not a runtime routine.
func xaAirRtNamesToForms(names any, m any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		f := xaSbGetVal(alHead(names), m)
		if (f == nil) {
			panic(alCat("xa-air-rt: unknown runtime routine ", alHead(names)))
		} else {
			return xaAirRtNamesToForms(alTail(names), m, alCons(f, acc))
		}
	}
}

