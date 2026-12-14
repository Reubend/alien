// [Alien pure view (go) | 122 fns, 0 structs | 0 effectful]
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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

// Compact Wasm32 no-op Linux/multicore GC hook overrides, tight MCU old-gen sizing, and 2-gen weak-symbol sweeper.
// Preserves the portable 2-generation GC so peak linear memory, large-live-heap churn, and `alien_wasm_gc_stress` match.
// local
func xaBeWasmDietGcHooks(usesSyms any, rtSet any, compactP any) any {
	h0 := []any{
		func() any {
			if alTruthy(usesSyms) {
				return []any{
					alSym("routine"),
					"rt_w1s_gc_sweep_syms_2gen",
					[]any{
						[]any{alSym("tc"), alSym("i64")},
						[]any{alSym("ns"), alSym("i64")},
						[]any{alSym("ne"), alSym("i64")},
						[]any{alSym("os"), alSym("i64")},
						[]any{alSym("oe"), alSym("i64")},
						[]any{alSym("is_maj"), alSym("i64")},
					},
					alSym("->"),
					nil,
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("dirty"), alSym("i64"), []any{alSym("tc-load"), alSym("weak-sym-dirty")}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("is_maj"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("dirty"), 1}, 0},
								[]any{alSym("ret")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("dirty"), 3}, 0},
								[]any{alSym("ret")},
							},
						},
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
							[]any{alSym("if"), []any{alSym("=="), alSym("bkts"), 0}, []any{alSym("ret")}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("nsz"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("ns"), 0},
												[]any{alSym("u>"), alSym("ne"), alSym("ns")},
											},
											[]any{alSym("-"), alSym("ne"), alSym("ns")},
											0,
										},
									},
									[]any{
										alSym("osz"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("is_maj"), 0},
												[]any{alSym("!="), alSym("os"), 0},
												[]any{alSym("u>"), alSym("oe"), alSym("os")},
											},
											[]any{alSym("-"), alSym("oe"), alSym("os")},
											0,
										},
									},
									[]any{alSym("bp"), alSym("i64"), alSym("bkts")},
									[]any{alSym("bend"), alSym("i64"), []any{alSym("+"), alSym("bkts"), 131072}},
									[]any{alSym("any_surv"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), alSym("bp"), alSym("bend")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("cur"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("cur"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("pa"), alSym("i64"), alSym("bp")}},
												[]any{
													alSym("while"),
													[]any{alSym("!="), alSym("cur"), 0},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("nxt"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("u<"), []any{alSym("-"), alSym("cur"), alSym("ns")}, alSym("nsz")},
																[]any{alSym("u<"), []any{alSym("-"), alSym("cur"), alSym("os")}, alSym("osz")},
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
																		[]any{[]any{alSym("mv"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}}},
																		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("mv")},
																		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mv")}, 24, alSym("nxt")},
																		[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("mv"), 24}},
																		[]any{alSym("set!"), alSym("any_surv"), 1},
																	},
																	[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("nxt")},
																},
															},
															[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("cur"), 24}},
														},
														[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("bp"), []any{alSym("+"), alSym("bp"), 8}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{
										alSym("tc-store"),
										alSym("weak-sym-dirty"),
										[]any{alSym("if"), []any{alSym("!="), alSym("any_surv"), 0}, 2, 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("tc-load"), alSym("old-start")}, 0},
										[]any{
											alSym("tc-store"),
											alSym("weak-sym-dirty"),
											[]any{alSym("if"), []any{alSym("!="), alSym("any_surv"), 0}, 1, 0},
										},
										[]any{
											alSym("tc-store"),
											alSym("weak-sym-dirty"),
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("!="), alSym("any_surv"), 0},
													[]any{alSym("!="), []any{alSym("and"), alSym("dirty"), 2}, 0},
												},
												2,
												0,
											},
										},
									},
								},
							},
						},
					},
				}
			} else {
				return []any{
					alSym("routine"),
					"rt_w1s_gc_sweep_syms_2gen",
					[]any{
						[]any{alSym("tc"), alSym("i64")},
						[]any{alSym("ns"), alSym("i64")},
						[]any{alSym("ne"), alSym("i64")},
						[]any{alSym("os"), alSym("i64")},
						[]any{alSym("oe"), alSym("i64")},
						[]any{alSym("is_maj"), alSym("i64")},
					},
					alSym("->"),
					nil,
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{alSym("ret")},
				}
			}
		}(),
		[]any{
			alSym("routine"),
			"rt_w1s_fut_weak_sweep",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_sweep",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_slab_pool_op",
			[]any{
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_slab_drop_tc",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_worker_slab_alloc",
			[]any{
				[]any{alSym("totb"), alSym("i64")},
				[]any{alSym("sub"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_mark",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_mark_in",
			[]any{[]any{alSym("tab"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ring_ok",
			[]any{[]any{alSym("ns"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_pfree_large_alloc",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_alloc", alSym("sz")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ring_leave",
			[]any{[]any{alSym("os"), alSym("i64")}, []any{alSym("oe"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ring_cap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_thp_hint",
			[]any{
				[]any{alSym("base"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
				[]any{alSym("skip"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_thp_hint_heap",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_env_old_va_cap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), -1},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_max_heap_cap_tc",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_max_heap_cap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_soft0",
			[]any{[]any{alSym("nsz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), alSym("nsz")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_soft_end",
			[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("ne"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), alSym("ne")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_next_end",
			[]any{
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("surv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), alSym("ne")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_lift",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_unsoft",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), []any{alSym("hl-get")}},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_grow_pf",
			[]any{[]any{alSym("lo"), alSym("i64")}, []any{alSym("hi"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_unmap",
			[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("ne"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("ns"), 0},
					[]any{alSym("u>"), alSym("ne"), alSym("ns")},
				},
				[]any{
					alSym("sys-void"),
					alSym("munmap"),
					alSym("ns"),
					[]any{alSym("-"), alSym("ne"), alSym("ns")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_old_soft_oe",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("ob"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), alSym("oe")},
		},
		func() any {
			if alTruthy(compactP) {
				return []any{
					alSym("routine"),
					"rt_w1s_old_init_sz",
					[]any{[]any{alSym("sz"), alSym("i64")}, []any{alSym("nsz"), alSym("i64")}},
					alSym("->"),
					[]any{alSym("i64")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("need_sz"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), alSym("sz"), 4095}, -4096},
							},
							[]any{alSym("b0"), alSym("i64"), []any{alSym("shl"), alSym("nsz"), 1}},
							[]any{
								alSym("base_sz"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u>"), alSym("b0"), 131072}, alSym("b0"), 131072},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("base_sz"), alSym("need_sz")},
								alSym("need_sz"),
								alSym("base_sz"),
							},
						},
					},
				}
			} else {
				return []any{
					alSym("routine"),
					"rt_w1s_old_init_sz",
					[]any{[]any{alSym("sz"), alSym("i64")}, []any{alSym("nsz"), alSym("i64")}},
					alSym("->"),
					[]any{alSym("i64")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("need_sz"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), alSym("sz"), 4095}, -4096},
							},
							[]any{
								alSym("base_sz"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u>"), alSym("nsz"), 1048576}, alSym("nsz"), 1048576},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("base_sz"), alSym("need_sz")},
								alSym("need_sz"),
								alSym("base_sz"),
							},
						},
					},
				}
			}
		}(),
		func() any {
			if alTruthy(compactP) {
				return []any{
					alSym("routine"),
					"rt_w1s_req_room",
					[]any{[]any{alSym("req"), alSym("i64")}},
					alSym("->"),
					[]any{alSym("i64")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{alSym("ret"), alSym("req")},
				}
			} else {
				return []any{
					alSym("routine"),
					"rt_w1s_req_room",
					[]any{[]any{alSym("req"), alSym("i64")}},
					alSym("->"),
					[]any{alSym("i64")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{alSym("ret"), []any{alSym("shl"), alSym("req"), 2}},
				}
			}
		}(),
		[]any{
			alSym("routine"),
			"rt_w1s_old_keep",
			[]any{
				[]any{alSym("new_sz"), alSym("i64")},
				[]any{alSym("live_o"), alSym("i64")},
				[]any{alSym("req"), alSym("i64")},
				[]any{alSym("young"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("nsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
					[]any{
						alSym("yz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("young"), alSym("nsz")},
							alSym("young"),
							alSym("nsz"),
						},
					},
					[]any{
						alSym("k0"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("shl"), alSym("live_o"), 1},
								[]any{alSym("call"), "rt_w1s_req_room", alSym("req")},
							},
							4096,
						},
					},
					[]any{alSym("semi"), alSym("i64"), []any{alSym("tc-load"), alSym("semi-size")}},
					[]any{
						alSym("k1"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("if"), []any{alSym("u>"), alSym("semi"), alSym("k0")}, alSym("semi"), alSym("k0")},
							alSym("yz"),
						},
					},
					[]any{
						alSym("keep0"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("k1"), 4095}, -4096},
					},
					[]any{
						alSym("min_k"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("+"), []any{alSym("+"), alSym("live_o"), alSym("req")}, 4095},
							-4096,
						},
					},
					[]any{
						alSym("keep"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("keep0"), alSym("min_k")},
							alSym("min_k"),
							alSym("keep0"),
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("keep"), alSym("new_sz")},
						alSym("keep"),
						alSym("new_sz"),
					},
				},
			},
		},
	}
	if (!(alGet(rtSet, "rt_w1s_gc_scan_major_loop") == nil)) {
		return alCons([]any{
			alSym("routine"),
			"rt_w1s_gc_scan_major_loop_sbin",
			[]any{
				[]any{alSym("scan_s"), alSym("i64")},
				[]any{alSym("to_p_in"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("osz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1s_gc_scan_major_loop",
				alSym("scan_s"),
				alSym("to_p_in"),
				alSym("ns"),
				alSym("nsz"),
				alSym("os"),
				alSym("osz"),
			},
		}, h0)
	} else {
		return h0
	}
}

// Compact single-threaded Wasm32 symbol interner core routines (hash, hit probe, arena-safe old-gen alloc, `rt_intern_buf*`).
// local
func xaBeWasmDietSymCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wasm_sym_hash",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
							0,
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
								},
							},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">="), alSym("c0"), 65}, []any{alSym("<="), alSym("c0"), 90}},
									[]any{alSym("+"), alSym("c0"), 32},
									alSym("c0"),
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("c")}, 1099511628211},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), []any{alSym("xor"), alSym("h"), []any{alSym("shr"), alSym("h"), 33}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_intern_hit",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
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
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("bkts"), []any{alSym("shl"), []any{alSym("and"), alSym("h"), 16383}, 3}},
							},
							0,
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
							alSym("let*"),
							[]any{
								[]any{
									alSym("nm"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										2,
									},
								},
								[]any{
									alSym("nlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nm")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("nlen"), alSym("n")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("k"), alSym("i64"), 0}, []any{alSym("eqp"), alSym("i64"), 1}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), alSym("n")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("c0"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("k")},
													},
												},
												[]any{
													alSym("c"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("and"), []any{alSym(">="), alSym("c0"), 65}, []any{alSym("<="), alSym("c0"), 90}},
														[]any{alSym("+"), alSym("c0"), 32},
														alSym("c0"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													alSym("c"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("nm"), 16}},
															alSym("k"),
														},
													},
												},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("eqp"), 0}, []any{alSym("break")}},
											},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("eqp"), 0},
										[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 3}}},
									},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
					},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_intern_str_wasm",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
				[]any{alSym("tailcall"), "rt_str_alloc", alSym("n")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), alSym("n"), 16}, 7}, -8},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_old_alloc", alSym("sz")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("sz"), 8}, 16},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_intern_link_wasm",
			[]any{[]any{alSym("nm"), alSym("val")}, []any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("in_ar"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0}, 1, 0},
					},
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("in_ar"), 0},
							[]any{alSym("call"), "rt_old_alloc", 32},
							[]any{alSym("call"), "rt_alloc", 32},
						},
					},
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
							[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 16383}, 3},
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
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot_a")}, 0, alSym("p")},
				[]any{
					alSym("tc-store"),
					alSym("weak-sym-dirty"),
					[]any{
						alSym("or"),
						[]any{alSym("tc-load"), alSym("weak-sym-dirty")},
						[]any{alSym("if"), []any{alSym("!="), alSym("in_ar"), 0}, 2, 1},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_intern_buf_ptr",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("call"), "rt_wasm_sym_hash", alSym("buf"), alSym("n")},
					},
					[]any{
						alSym("hit"),
						alSym("val"),
						[]any{alSym("call"), "rt_wasm_intern_hit", alSym("buf"), alSym("n"), alSym("h")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("hit")}, 7},
					[]any{alSym("ret"), alSym("hit")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{
						alSym("tailcall"),
						"rt_intern_link_wasm",
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_empty_str"}},
							0,
						},
						alSym("h"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("n"), 512},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 512}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("c0"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
										},
									},
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym(">="), alSym("c0"), 65}, []any{alSym("<="), alSym("c0"), 90}},
											[]any{alSym("+"), alSym("c0"), 32},
											alSym("c0"),
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("tmp"),
									alSym("i"),
									[]any{alSym("trunc"), alSym("i8"), alSym("c")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("nm"), alSym("val"), []any{alSym("call"), "rt_intern_str_wasm", alSym("n")}}},
							[]any{
								alSym("memcpy"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nm")}, 2}, 16},
								},
								alSym("tmp"),
								alSym("n"),
							},
							[]any{alSym("tailcall"), "rt_intern_link_wasm", alSym("nm"), alSym("h")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("nm"), alSym("val"), []any{alSym("call"), "rt_intern_str_wasm", alSym("n")}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("c0"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
									},
								},
								[]any{
									alSym("c"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym(">="), alSym("c0"), 65}, []any{alSym("<="), alSym("c0"), 90}},
										[]any{alSym("+"), alSym("c0"), 32},
										alSym("c0"),
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nm")}, 2}, 16},
								},
								alSym("i"),
								[]any{alSym("trunc"), alSym("i8"), alSym("c")},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("tailcall"), "rt_intern_link_wasm", alSym("nm"), alSym("h")},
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

// Compact single-threaded Wasm32 symbol string/range entrypoints and startup blob initializers.
// local
func xaBeWasmDietSymRoutines(hasCstrNum any) any {
	tail := []any{
		[]any{
			alSym("routine"),
			"rt_b_string_to_symbol",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("slen"), 512},
						[]any{
							alSym("tailcall"),
							"rt_intern_buf_ptr",
							[]any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16},
							alSym("slen"),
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
									"rt_wasm_sym_hash",
									[]any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16},
									alSym("slen"),
								},
							},
							[]any{
								alSym("hit"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_wasm_intern_hit",
									[]any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16},
									alSym("slen"),
									alSym("h"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("val->i64"), alSym("hit")}, 7},
							[]any{alSym("ret"), alSym("hit")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("nm"), alSym("val"), []any{alSym("call"), "rt_intern_str_wasm", alSym("slen")}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("src"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
									},
									[]any{
										alSym("dst"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nm")}, 2}, 16},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("slen")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("c0"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("src")}, alSym("i")},
												},
											},
											[]any{
												alSym("c"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym(">="), alSym("c0"), 65}, []any{alSym("<="), alSym("c0"), 90}},
													[]any{alSym("+"), alSym("c0"), 32},
													alSym("c0"),
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("dst")},
											alSym("i"),
											[]any{alSym("trunc"), alSym("i8"), alSym("c")},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_intern_link_wasm", alSym("nm"), alSym("h")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_str_range_to_sym",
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
						[]any{alSym("bstr"), alSym("val"), alSym("s")},
						[]any{alSym("off"), alSym("i64"), 0},
						[]any{alSym("slen"), alSym("i64"), 0},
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
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}}}},
								[]any{alSym("set!"), alSym("bstr"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
								[]any{alSym("set!"), alSym("off"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
								[]any{alSym("set!"), alSym("slen"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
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
								alSym("tailcall"),
								"rt_intern_buf_ptr",
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2},
										[]any{alSym("+"), 16, alSym("off")},
									},
									alSym("si"),
								},
								alSym("rlen"),
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tmp"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("rlen")}}},
							[]any{
								alSym("memcpy"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("tmp")}, 2}, 16},
								},
								[]any{
									alSym("i64->ptr"),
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
								alSym("rlen"),
							},
							[]any{alSym("tailcall"), "rt_b_string_to_symbol", alSym("tmp")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_init_syms_wasm",
			[]any{
				[]any{alSym("slots"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("blob"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}, []any{alSym("p"), alSym("i64"), alSym("blob")}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 0},
								},
							},
							[]any{
								alSym("sv"),
								alSym("val"),
								[]any{alSym("call"), "rt_intern_buf_ptr", []any{alSym("+"), alSym("p"), 4}, alSym("n")},
							},
						},
						[]any{
							alSym("store"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("slots"), []any{alSym("shl"), alSym("i"), 3}}},
							0,
							alSym("sv"),
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{alSym("+"), []any{alSym("+"), alSym("p"), 4}, alSym("n")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
		},
	}
	return xaAppendFast(
		xaBeWasmDietSymCore(),
		func() any {
			if alTruthy(hasCstrNum) {
				return alCons([]any{
					alSym("routine"),
					"rt_init_bigs_wasm",
					[]any{
						[]any{alSym("slots"), alSym("i64")},
						[]any{alSym("cnt"), alSym("i64")},
						[]any{alSym("blob"), alSym("i64")},
					},
					alSym("->"),
					nil,
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}, []any{alSym("p"), alSym("i64"), alSym("blob")}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("cnt")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 0},
										},
									},
									[]any{
										alSym("bv"),
										alSym("val"),
										[]any{alSym("call"), "rt_cstr_to_num", []any{alSym("+"), alSym("p"), 4}, alSym("n")},
									},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("slots"), []any{alSym("shl"), alSym("i"), 3}}},
									0,
									alSym("bv"),
								},
								[]any{
									alSym("set!"),
									alSym("p"),
									[]any{alSym("+"), []any{alSym("+"), alSym("p"), 4}, alSym("n")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
					},
				}, tail)
			} else {
				return tail
			}
		}(),
	)
}

// Compact Wasm32 `rt_init_main_tc` routine: skips `rt_sym_buckets`/`rt_intern_buf` when `uses-syms` is nil,
// skips unused nursery mmap when `uses-heap` is nil, and skips high-TC (>4 KiB) FFI slots in 1-page MCU mode.
// local
func xaBeWasmDietInitTcRoutine(usesSyms any, usesHeap any, mcuP any) any {
	return xaAppendFast(
		[]any{
			alSym("routine"),
			"rt_init_main_tc",
			[]any{
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
				[]any{alSym("nursery_bytes"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			func() any {
				if alTruthy(usesHeap) {
					return []any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nur"),
								alSym("i64"),
								[]any{alSym("call"), "rt_pal_mmap_anon_raw", alSym("nursery_bytes")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("nur"), 0}, []any{alSym("u>"), alSym("nur"), -4096}},
							[]any{alSym("call-void"), "rt_pal_exit", 1},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_semi_size"}},
							0,
							alSym("nursery_bytes"),
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("nur"), alSym("nursery_bytes")}}},
							[]any{alSym("tc-store"), alSym("nursery-start"), alSym("nur")},
							[]any{alSym("tc-store"), alSym("nursery-end"), alSym("end")},
							[]any{alSym("tc-store"), alSym("nursery-size"), alSym("nursery_bytes")},
							[]any{alSym("tc-store"), alSym("semi-size"), alSym("nursery_bytes")},
							[]any{alSym("tc-store"), alSym("ffi-saved-hp"), alSym("nur")},
							[]any{alSym("tc-store"), alSym("ffi-saved-hl"), alSym("end")},
							[]any{alSym("hp-set"), alSym("nur")},
							[]any{alSym("hl-set"), alSym("end")},
						},
					}
				} else {
					return []any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_semi_size"}},
						0,
						alSym("nursery_bytes"),
					}
				}
			}(),
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
				0,
				-7046029254386353131,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_empty_str"}},
				0,
				[]any{alSym("+"), []any{alSym("sym-addr"), "rt_str_empty"}, 2},
			},
			func() any {
				if alTruthy(usesSyms) {
					return []any{
						alSym("progn"),
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tab"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 135168}}},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("tab"), 0}, []any{alSym("u>"), alSym("tab"), -4096}},
								[]any{alSym("call-void"), "rt_pal_exit", 1},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
								0,
								alSym("tab"),
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tv"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_intern_buf_ptr",
										[]any{alSym("+"), []any{alSym("sym-addr"), "rt_wasm_static_str_t"}, 16},
										1,
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
								0,
								alSym("tv"),
							},
						},
					}
				} else {
					return []any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_wasm_static_sym_t"}},
							8,
							[]any{alSym("+"), []any{alSym("sym-addr"), "rt_wasm_static_str_t"}, 2},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
							0,
							[]any{alSym("+"), []any{alSym("sym-addr"), "rt_wasm_static_sym_t"}, 3},
						},
					}
				}
			}(),
		},
		func() any {
			if alTruthy(mcuP) {
				return nil
			} else {
				return []any{
					[]any{alSym("tc-store"), alSym("ffi-saved-hp"), []any{alSym("hp-get")}},
					[]any{alSym("tc-store"), alSym("ffi-saved-hl"), []any{alSym("hl-get")}},
					[]any{alSym("tc-store"), alSym("ffi-tramp-prev"), 1},
				}
			}
		}(),
	)
}

// Compact `rt_b_number_to_string` (dropping the 2.4 KiB `rt_d_w1n_i100_strs` table and pruning `rt_w1n_fmt_big` when
// `has-big` is false), plus a compact loop `rt_w1n_fmt_u64` under `--wasm-compact` (dropping ~4.4 KiB of unrolled helpers).
// local
func xaBeWasmDietFmtNumRoutines(hasBig any, compactP any) any {
	n2s := []any{
		alSym("routine"),
		"rt_b_number_to_string",
		[]any{[]any{alSym("n"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("n")}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("mask"), alSym("i64"), []any{alSym("sar"), alSym("w"), 63}},
						[]any{alSym("x"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1n_fmt_u64",
						[]any{alSym("-"), []any{alSym("xor"), alSym("x"), alSym("mask")}, alSym("mask")},
						[]any{alSym("and"), alSym("mask"), 1},
					},
				},
			},
			func() any {
				if alTruthy(hasBig) {
					return []any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 6},
						[]any{alSym("tailcall"), "rt_w1n_fmt_big", alSym("n")},
					}
				} else {
					return []any{alSym("set!"), alSym("w"), alSym("w")}
				}
			}(),
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
	}
	if (!alTruthy(compactP)) {
		return []any{n2s}
	} else {
		return []any{
			n2s,
			[]any{
				alSym("routine"),
				"rt_w1n_fmt_u64",
				[]any{[]any{alSym("u"), alSym("i64")}, []any{alSym("neg"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("tmp"), alSym("i64"), alSym("u")},
						[]any{alSym("nd"), alSym("i64"), []any{alSym("if"), []any{alSym("!="), alSym("neg"), 0}, 2, 1}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u>="), alSym("tmp"), 10},
						[]any{alSym("set!"), alSym("nd"), []any{alSym("+"), alSym("nd"), 1}},
						[]any{alSym("set!"), alSym("tmp"), []any{alSym("udiv"), alSym("tmp"), 10}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("nd")}},
							[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
							[]any{alSym("rem"), alSym("i64"), alSym("u")},
							[]any{alSym("idx"), alSym("i64"), []any{alSym("-"), alSym("nd"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u>="), alSym("rem"), 10},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
								alSym("idx"),
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("+"), []any{alSym("urem"), alSym("rem"), 10}, 48},
								},
							},
							[]any{alSym("set!"), alSym("rem"), []any{alSym("udiv"), alSym("rem"), 10}},
							[]any{alSym("set!"), alSym("idx"), []any{alSym("-"), alSym("idx"), 1}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
							alSym("idx"),
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("rem"), 48}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("neg"), 0},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
								0,
								[]any{alSym("trunc"), alSym("i8"), 45},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		}
	}
}

// Compact Wasm32 `rt_crc32c_sw` building its 4x256 slice-by-4 Castagnoli table lazily in BSS (0 B in `.data`, full speed).
// local
func xaBeWasmDietCrc32cRoutines() any {
	return []any{
		[]any{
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
				alSym("let"),
				[]any{[]any{alSym("tab"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_crc32c_tab"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_wasm_crc32c_init"}},
							0,
						},
						0,
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 256},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("c"), alSym("i64"), alSym("i")}, []any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), 8},
									[]any{
										alSym("set!"),
										alSym("c"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("c"), 1}, 0},
											[]any{alSym("xor"), []any{alSym("shr"), alSym("c"), 1}, 2197175160},
											[]any{alSym("shr"), alSym("c"), 1},
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("tab")},
									[]any{alSym("shl"), alSym("i"), 2},
									[]any{alSym("trunc"), alSym("i32"), alSym("c")},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("set!"), alSym("i"), 0},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 256},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("c0"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i32"),
												[]any{alSym("i64->ptr"), alSym("tab")},
												[]any{alSym("shl"), alSym("i"), 2},
											},
										},
									},
									[]any{
										alSym("c1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("shr"), alSym("c0"), 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("tab")},
													[]any{alSym("shl"), []any{alSym("and"), alSym("c0"), 255}, 2},
												},
											},
										},
									},
									[]any{
										alSym("c2"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("shr"), alSym("c1"), 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("tab")},
													[]any{alSym("shl"), []any{alSym("and"), alSym("c1"), 255}, 2},
												},
											},
										},
									},
									[]any{
										alSym("c3"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("shr"), alSym("c2"), 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("tab")},
													[]any{alSym("shl"), []any{alSym("and"), alSym("c2"), 255}, 2},
												},
											},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 1024}},
									[]any{alSym("shl"), alSym("i"), 2},
									[]any{alSym("trunc"), alSym("i32"), alSym("c1")},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 2048}},
									[]any{alSym("shl"), alSym("i"), 2},
									[]any{alSym("trunc"), alSym("i32"), alSym("c2")},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 3072}},
									[]any{alSym("shl"), alSym("i"), 2},
									[]any{alSym("trunc"), alSym("i32"), alSym("c3")},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_wasm_crc32c_init"}},
							0,
							1,
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("crc"),
							alSym("i64"),
							[]any{alSym("xor"), []any{alSym("and"), alSym("seed"), 4294967295}, 4294967295},
						},
						[]any{alSym("pos"), alSym("i64"), 0},
						[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("len"), 3}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("pos"), alSym("lim4")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										alSym("crc"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("base")}, alSym("pos")},
										},
									},
								},
								[]any{
									alSym("t3"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 3072}},
											[]any{alSym("shl"), []any{alSym("and"), alSym("w"), 255}, 2},
										},
									},
								},
								[]any{
									alSym("t2"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 2048}},
											[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, 255}, 2},
										},
									},
								},
								[]any{
									alSym("t1"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 1024}},
											[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 16}, 255}, 2},
										},
									},
								},
								[]any{
									alSym("t0"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("tab")},
											[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 24}, 255}, 2},
										},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("crc"),
								[]any{
									alSym("xor"),
									[]any{alSym("xor"), alSym("t3"), alSym("t2")},
									[]any{alSym("xor"), alSym("t1"), alSym("t0")},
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
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base")}, alSym("pos")},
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
			},
		},
	}
}

// Compact Wasm32 `rt_b_error` formatting multi-argument user errors without native actor/JIT sandbox hooks,
// plus `rt_wasm_error_str` and compact outlined guard helpers.
// local
func xaBeWasmDietErrorRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wasm_error_str",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_restore_heap_regs"},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
			[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("msg")},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_nl"}},
			[]any{alSym("sys-void"), alSym("exit_group"), 1},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_tag2",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("v")}, 7}, 2},
				[]any{alSym("call-void"), "rt_err_type"},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_pair",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("v")}, 7}, 1},
				[]any{alSym("call-void"), "rt_err_pair"},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_sub",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("sub"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("!="),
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
							alSym("sub"),
						},
					},
					[]any{alSym("call-void"), "rt_err_type"},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_vref0",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}, 248},
						104,
					},
					[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("p"), 16}},
					[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("p"), 8}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_vref1",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_b_vec_ref", alSym("v"), []any{alSym("i64->val"), 8}},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_match_adt2",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("vlen"), alSym("val")},
				[]any{alSym("t0"), alSym("i64")},
				[]any{alSym("t1"), alSym("i64")},
				[]any{alSym("ma"), alSym("val")},
				[]any{alSym("mf"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lf"), alSym("i64"), []any{alSym("val->i64"), alSym("vlen")}}},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("lf"), 8},
					[]any{alSym("call-void"), "rt_wasm_error_str", alSym("mf")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tg"),
							alSym("i64"),
							[]any{alSym("val->i64"), []any{alSym("call"), "rt_wasm_vref0", alSym("v")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), alSym("t0")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("lf"), 16},
								[]any{alSym("call-void"), "rt_wasm_error_str", alSym("ma")},
							},
							[]any{alSym("ret"), 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), alSym("t1")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("lf"), 16},
								[]any{alSym("call-void"), "rt_wasm_error_str", alSym("ma")},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("call-void"), "rt_wasm_error_str", alSym("mf")},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_i64",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("v")}, 7}, 0},
				[]any{alSym("call-void"), "rt_err_i64_val", alSym("v")},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_int",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("v")}, 7}, 0},
				[]any{alSym("call-void"), "rt_err_not_num"},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_tag_msg",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("tg"), alSym("i64")},
				[]any{alSym("msg"), alSym("val")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("v")}, 7}, alSym("tg")},
				[]any{alSym("call-void"), "rt_wasm_error_str", alSym("msg")},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_struct",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("len_fx"), alSym("i64")},
				[]any{alSym("sym"), alSym("val")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 5},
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
							104,
						},
						[]any{
							alSym("=="),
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
							alSym("len_fx"),
						},
						[]any{
							alSym("=="),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									16,
								},
							},
							[]any{alSym("val->i64"), alSym("sym")},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("call-void"), "rt_wasm_error_str", []any{alSym("data"), "rt_d_msg_type"}},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_chk_adt",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo_w"), alSym("i64")},
				[]any{alSym("hi_w"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 5},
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
							104,
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lfx"),
								alSym("i64"),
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
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lfx"), 8},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("t0"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
												16,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("and"), alSym("t0"), 7}, 0},
										[]any{alSym(">="), alSym("t0"), alSym("lo_w")},
										[]any{alSym("<"), alSym("t0"), alSym("hi_w")},
									},
									[]any{alSym("ret"), alSym("lfx")},
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_wasm_error_str", []any{alSym("data"), "rt_d_msg_type"}},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_f64_from_num",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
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
					[]any{
						alSym("tailcall"),
						"rt_f64_box",
						[]any{alSym("i64->f64"), []any{alSym("sar"), alSym("w"), 3}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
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
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_num"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), alSym("x")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("f"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("x")}}},
						[]any{alSym("tailcall"), "rt_f64_box", alSym("f")},
					},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_error",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_restore_heap_regs"},
				[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("argc"), 0},
					[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_msg_error"}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("argc")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("i"), 0},
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_sp"}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("a"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("i"), 8, 0},
							},
							[]any{
								alSym("s"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("a")}, 7}, 2},
									alSym("a"),
									[]any{alSym("call"), "rt_b_format_sexp", alSym("a")},
								},
							},
						},
						[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("s")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_nl"}},
				[]any{alSym("sys-void"), alSym("exit_group"), 1},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_err_vsz",
			[]any{[]any{alSym("mx"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_restore_heap_regs"},
			[]any{
				alSym("if"),
				[]any{
					alSym("not"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("mx"), 33554432},
						[]any{alSym("=="), alSym("mx"), 134217724},
						[]any{alSym("=="), alSym("mx"), 268435456},
					},
				},
				[]any{alSym("tailcall"), "rt_prim_oob"},
			},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_ef_vsz1"}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("idx"), alSym("i64"), 16},
					[]any{alSym("u"), alSym("i64"), alSym("mx")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("u"), 0},
					[]any{alSym("set!"), alSym("idx"), []any{alSym("-"), alSym("idx"), 1}},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("buf"),
						alSym("idx"),
						[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), []any{alSym("urem"), alSym("u"), 10}, 48}},
					},
					[]any{alSym("set!"), alSym("u"), []any{alSym("udiv"), alSym("u"), 10}},
				},
				[]any{
					alSym("call-void"),
					"rt_write_all",
					2,
					[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("buf")}, alSym("idx")},
					[]any{alSym("-"), 16, alSym("idx")},
				},
			},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_ef_vsz2"}},
			[]any{alSym("sys-void"), alSym("exit_group"), 1},
			[]any{alSym("ret")},
		},
	}
}

// Build one subtype branch for `rt_err_i64_msg` when `caps` has `k`, else a no-op.
// local
func xaBeWasmI64SubArms(spec any, caps any, acc any) any {
	if (spec == nil) {
		return reverse(alCons([]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_obj"}}, acc))
	} else {
		e := alHead(spec)
		return xaBeWasmI64SubArms(
			alTail(spec),
			caps,
			func() any {
				if alTruthy(alGet(caps, nth(0, e))) {
					return alCons([]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), nth(1, e)},
						[]any{alSym("ret"), []any{alSym("data"), nth(2, e)}},
					}, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Subtype-pruned `rt_err_i64_msg` omitting unconstructible subtype error strings from closed-world `.data`.
// local
func xaBeWasmDietErrI64Routine(caps any) any {
	stArm := func() any {
		if (alTruthy(alGet(caps, "has-f64s")) || alTruthy(alGet(caps, "has-i64s"))) {
			return []any{
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_struct"}},
				},
			}
		} else {
			return nil
		}
	}()
	subs := xaBeWasmI64SubArms(
		[]any{
			[]any{"has-vec", 104, "rt_d_msg_i64ty_vec"},
			[]any{"has-f32v", 88, "rt_d_msg_i64ty_f32v"},
			[]any{"has-i64v", 136, "rt_d_msg_i64ty_i64v"},
			[]any{"has-map", 168, "rt_d_msg_i64ty_map"},
			[]any{"has-i32v", 184, "rt_d_msg_i64ty_i32v"},
			[]any{"has-slice", 200, "rt_d_msg_i64ty_slice"},
			[]any{"has-f64", 216, "rt_d_msg_i64ty_f64"},
			[]any{"has-u8v", 248, "rt_d_msg_i64ty_u8v"},
			[]any{"has-f64v", 56, "rt_d_msg_i64ty_f64v"},
			[]any{"has-pid", 72, "rt_d_msg_i64ty_pid"},
		},
		caps,
		stArm,
	)
	return []any{
		alSym("routine"),
		"rt_err_i64_msg",
		[]any{[]any{alSym("w"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
			func() any {
				if alTruthy(alGet(caps, "has-big")) {
					return []any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), 6},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ovf"}},
					}
				} else {
					return []any{alSym("set!"), alSym("tg"), alSym("tg")}
				}
			}(),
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
			func() any {
				if alTruthy(alGet(caps, "uses-syms")) {
					return []any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), 3},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_sym"}},
					}
				} else {
					return []any{alSym("set!"), alSym("tg"), alSym("tg")}
				}
			}(),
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
					alCons(alSym("let"), alCons([]any{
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
					}, subs)),
				},
			},
			[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_i64ty_nil"}},
		},
	}
}

// Compact Wasm32 `rt_w1d_has_nan` (returns 0 when no float subtypes exist; DAG/cycle-safe compact scan otherwise).
// local
func xaBeWasmDietHasNanRoutines(hasFlt any) any {
	if (!alTruthy(hasFlt)) {
		return []any{
			[]any{
				alSym("routine"),
				"rt_w1d_has_nan",
				[]any{[]any{alSym("root_w"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_eq_self_fast",
				[]any{[]any{alSym("w"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 1},
			},
		}
	} else {
		return []any{
			[]any{
				alSym("routine"),
				"rt_wasm_nan_vis",
				[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("st"), alSym("ptr")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("vp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
						[]any{alSym("vc"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
						[]any{alSym("vl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), []any{alSym("+"), alSym("vl"), alSym("vl")}, alSym("vc")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nc"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("vc"), 64},
										512,
										[]any{alSym("shl"), alSym("vc"), 1},
									},
								},
								[]any{
									alSym("nv"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("mmap"), 0, []any{alSym("shl"), alSym("nc"), 3}, 3, 34, -1, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("nv"), 0}, []any{alSym("u>"), alSym("nv"), -4096}},
								[]any{alSym("ret"), -1},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("j"), alSym("i64"), 0},
									[]any{alSym("nm"), alSym("i64"), []any{alSym("-"), alSym("nc"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("vc")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("k"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vp")}, alSym("j"), 8, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("k"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("sl"),
														alSym("i64"),
														[]any{
															alSym("and"),
															[]any{alSym("*"), []any{alSym("shr"), alSym("k"), 3}, -7046029254386353131},
															alSym("nm"),
														},
													},
												},
												[]any{
													alSym("while"),
													[]any{
														alSym("!="),
														[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nv")}, alSym("sl"), 8, 0},
														0,
													},
													[]any{
														alSym("set!"),
														alSym("sl"),
														[]any{alSym("and"), []any{alSym("+"), alSym("sl"), 1}, alSym("nm")},
													},
												},
												[]any{
													alSym("storex"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("nv")},
													alSym("sl"),
													8,
													0,
													alSym("k"),
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("vc"), 64},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("vp"), []any{alSym("shl"), alSym("vc"), 3}},
							},
							[]any{alSym("set!"), alSym("vp"), alSym("nv")},
							[]any{alSym("set!"), alSym("vc"), alSym("nc")},
							[]any{alSym("store"), alSym("i64"), alSym("st"), 0, alSym("vp")},
							[]any{alSym("store"), alSym("i64"), alSym("st"), 8, alSym("vc")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("msk"), alSym("i64"), []any{alSym("-"), alSym("vc"), 1}},
							[]any{
								alSym("sl"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("*"), []any{alSym("shr"), alSym("w"), 3}, -7046029254386353131},
									alSym("msk"),
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("e"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vp")}, alSym("sl"), 8, 0},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("e"), alSym("w")}, []any{alSym("ret"), 1}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("e"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("storex"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("vp")},
											alSym("sl"),
											8,
											0,
											alSym("w"),
										},
										[]any{alSym("store"), alSym("i64"), alSym("st"), 16, []any{alSym("+"), alSym("vl"), 1}},
										[]any{alSym("ret"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("sl"),
									[]any{alSym("and"), []any{alSym("+"), alSym("sl"), 1}, alSym("msk")},
								},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_wasm_nan_push",
				[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("st"), alSym("ptr")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("tg"), 1}, []any{alSym("!="), alSym("tg"), 5}},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
							[]any{alSym("sc"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
							[]any{alSym("sl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 40}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("sl"), alSym("sc")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("nc"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sc"), 64},
											512,
											[]any{alSym("shl"), alSym("sc"), 1},
										},
									},
									[]any{
										alSym("ns"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, []any{alSym("shl"), alSym("nc"), 3}, 3, 34, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("u>"), alSym("ns"), -4096}},
									[]any{alSym("ret"), 1},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("ns")},
									[]any{alSym("i64->ptr"), alSym("sp")},
									[]any{alSym("shl"), alSym("sl"), 3},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("sc"), 64},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("sp"), []any{alSym("shl"), alSym("sc"), 3}},
								},
								[]any{alSym("set!"), alSym("sp"), alSym("ns")},
								[]any{alSym("set!"), alSym("sc"), alSym("nc")},
								[]any{alSym("store"), alSym("i64"), alSym("st"), 24, alSym("sp")},
								[]any{alSym("store"), alSym("i64"), alSym("st"), 32, alSym("sc")},
							},
						},
						[]any{
							alSym("storex"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("sp")},
							alSym("sl"),
							8,
							0,
							alSym("w"),
						},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 40, []any{alSym("+"), alSym("sl"), 1}},
						[]any{alSym("ret"), 0},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_has_nan",
				[]any{[]any{alSym("root_w"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tg0"), alSym("i64"), []any{alSym("and"), alSym("root_w"), 7}}},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("tg0"), 1}, []any{alSym("!="), alSym("tg0"), 5}},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("vbuf"), alSym("ptr"), []any{alSym("alloca"), 512}},
							[]any{alSym("sbuf"), alSym("ptr"), []any{alSym("alloca"), 512}},
							[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{alSym("res"), alSym("i64"), 0},
						},
						[]any{alSym("memset"), alSym("vbuf"), []any{alSym("trunc"), alSym("i8"), 0}, 512},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 0, []any{alSym("ptr->i64"), alSym("vbuf")}},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 8, 64},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 16, 0},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 24, []any{alSym("ptr->i64"), alSym("sbuf")}},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 32, 64},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 40, 1},
						[]any{alSym("store"), alSym("i64"), alSym("sbuf"), 0, alSym("root_w")},
						[]any{
							alSym("while"),
							[]any{alSym(">"), []any{alSym("load"), alSym("i64"), alSym("st"), 40}, 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sl"),
										alSym("i64"),
										[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("st"), 40}, 1},
									},
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
											alSym("sl"),
											8,
											0,
										},
									},
									[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("cur"), 7}},
								},
								[]any{alSym("store"), alSym("i64"), alSym("st"), 40, alSym("sl")},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tg"), 1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("vr"),
												alSym("i64"),
												[]any{alSym("call"), "rt_wasm_nan_vis", alSym("cur"), alSym("st")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("vr"), 0},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("vr"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}}}},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{
															alSym("!="),
															[]any{
																alSym("call"),
																"rt_wasm_nan_push",
																[]any{alSym("load"), alSym("i64"), alSym("pp"), 16},
																alSym("st"),
															},
															0,
														},
														[]any{
															alSym("!="),
															[]any{
																alSym("call"),
																"rt_wasm_nan_push",
																[]any{alSym("load"), alSym("i64"), alSym("pp"), 8},
																alSym("st"),
															},
															0,
														},
													},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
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
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("=="), alSym("sub"), 56},
														[]any{alSym("=="), alSym("sub"), 88},
														[]any{alSym("=="), alSym("sub"), 120},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("vr"),
																alSym("i64"),
																[]any{alSym("call"), "rt_wasm_nan_vis", alSym("cur"), alSym("st")},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("<"), alSym("vr"), 0},
															[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("vr"), 0},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("n"),
																		alSym("i64"),
																		[]any{
																			alSym("if"),
																			[]any{alSym("=="), alSym("sub"), 120},
																			[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
																			[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
																		},
																	},
																	[]any{alSym("k"), alSym("i64"), 0},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("and"),
																		[]any{alSym("=="), alSym("sub"), 120},
																		[]any{
																			alSym("!="),
																			[]any{
																				alSym("call"),
																				"rt_wasm_nan_push",
																				[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
																				alSym("st"),
																			},
																			0,
																		},
																	},
																	[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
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
																				[]any{
																					alSym("if"),
																					[]any{alSym("=="), alSym("sub"), 88},
																					[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("op"), alSym("k"), 4, 16}},
																					[]any{alSym("loadx"), alSym("f64"), alSym("op"), alSym("k"), 8, 16},
																				},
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
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("sub"), 168},
														[]any{
															alSym("let"),
															[]any{[]any{alSym("rh"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}}},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym(">"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}, 0},
																	[]any{alSym("!="), alSym("rh"), 7},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("!="), []any{alSym("call"), "rt_wasm_nan_push", alSym("rh"), alSym("st")}, 0},
																	[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("=="), alSym("sub"), 232}},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("vr"),
																		alSym("i64"),
																		[]any{alSym("call"), "rt_wasm_nan_vis", alSym("cur"), alSym("st")},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("<"), alSym("vr"), 0},
																	[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("=="), alSym("vr"), 0},
																	[]any{
																		alSym("let"),
																		[]any{
																			[]any{
																				alSym("n"),
																				alSym("i64"),
																				[]any{
																					alSym("if"),
																					[]any{alSym("=="), alSym("sub"), 104},
																					[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
																					[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
																				},
																			},
																			[]any{alSym("k"), alSym("i64"), 0},
																		},
																		[]any{
																			alSym("while"),
																			[]any{alSym("<"), alSym("k"), alSym("n")},
																			[]any{
																				alSym("if"),
																				[]any{
																					alSym("!="),
																					[]any{
																						alSym("call"),
																						"rt_wasm_nan_push",
																						[]any{alSym("loadx"), alSym("i64"), alSym("op"), alSym("k"), 8, 16},
																						alSym("st"),
																					},
																					0,
																				},
																				[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 4}, []any{alSym("break")}},
																			},
																			[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
																		},
																		[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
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
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("st"), 8}, 64},
							[]any{
								alSym("sys-void"),
								alSym("munmap"),
								[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
								[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("st"), 32}, 64},
							[]any{
								alSym("sys-void"),
								alSym("munmap"),
								[]any{alSym("load"), alSym("i64"), alSym("st"), 24},
								[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("res"), 4},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_eq_self_fast",
				[]any{[]any{alSym("w"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("tg"), 1}, []any{alSym("!="), alSym("tg"), 5}},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_w1d_has_nan", alSym("w")}, 0},
							1,
							0,
						},
					},
				},
			},
		}
	}
}

// Prepend `form` to `acc` when `cond-p` holds and runtime routine `rnm` exists in `rt-set`.
// local
func xaBeWasmDietArm(condP any, rtSet any, rnm any, form any, acc any) any {
	if (alTruthy(condP) && (!(alGet(rtSet, rnm) == nil))) {
		return alCons(form, acc)
	} else {
		return acc
	}
}

// Build a subtype-guarded `rt_w1d_fmt_tag_len` arm when `cap-k` is set in `caps`, else a no-op.
// local
func xaBeWasmDietFmtTagArm(caps any, capK any, subId any, pfxLbl any, off any) any {
	if alTruthy(alGet(caps, capK)) {
		return []any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), subId},
			[]any{
				alSym("tailcall"),
				"rt_w1d_fmt_tag_len",
				[]any{alSym("data"), pfxLbl},
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, off},
			},
		}
	} else {
		return []any{alSym("set!"), alSym("sub"), alSym("sub")}
	}
}

// Subtype-pruned `rt_b_put` omitting unreachable typed-vector / map arms proven unconstructible in `caps`.
// local
func xaBeWasmDietPutRoutine(caps any, rtSet any) any {
	a0 := xaBeWasmDietArm(
		alGet(caps, "has-u8v"),
		rtSet,
		"rt_b_u8_vec_set",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 248},
			[]any{alSym("tailcall"), "rt_b_u8_vec_set", alSym("col"), alSym("k"), alSym("v")},
		},
		nil,
	)
	a1 := xaBeWasmDietArm(
		alGet(caps, "has-i32v"),
		rtSet,
		"rt_b_i32_vec_set",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 184},
			[]any{alSym("tailcall"), "rt_b_i32_vec_set", alSym("col"), alSym("k"), alSym("v")},
		},
		a0,
	)
	a2 := xaBeWasmDietArm(
		alGet(caps, "has-f32v"),
		rtSet,
		"rt_b_f32_vec_set",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 88},
			[]any{alSym("tailcall"), "rt_b_f32_vec_set", alSym("col"), alSym("k"), alSym("v")},
		},
		a1,
	)
	a3 := xaBeWasmDietArm(
		alGet(caps, "has-f64v"),
		rtSet,
		"rt_b_f64_vec_set",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 56},
			[]any{alSym("tailcall"), "rt_b_f64_vec_set", alSym("col"), alSym("k"), alSym("v")},
		},
		a2,
	)
	a4 := xaBeWasmDietArm(
		alGet(caps, "has-i64v"),
		rtSet,
		"rt_b_i64_vec_set",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 136},
			[]any{alSym("tailcall"), "rt_b_i64_vec_set", alSym("col"), alSym("k"), alSym("v")},
		},
		a3,
	)
	a5 := xaBeWasmDietArm(
		alOr(
			alGet(caps, "has-vec"),
			func() any {
				return alOr(alGet(caps, "has-f64s"), func() any { return alGet(caps, "has-i64s") })
			},
		),
		rtSet,
		"rt_b_vec_set",
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), alSym("sub"), 104},
				[]any{alSym("=="), alSym("sub"), 120},
				[]any{alSym("=="), alSym("sub"), 152},
			},
			[]any{alSym("tailcall"), "rt_b_vec_set", alSym("col"), alSym("k"), alSym("v")},
		},
		a4,
	)
	a6 := xaBeWasmDietArm(
		alGet(caps, "has-map"),
		rtSet,
		"rt_w1d_map_put_unchecked",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 168},
			[]any{alSym("tailcall"), "rt_w1d_map_put_unchecked", alSym("col"), alSym("k"), alSym("v")},
		},
		a5,
	)
	return []any{
		alSym("routine"),
		"rt_b_put",
		[]any{
			[]any{alSym("col"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("col")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
			},
			func() any {
				if (a6 == nil) {
					return []any{alSym("set!"), alSym("tg"), alSym("tg")}
				} else {
					return []any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), 5},
						alCons(alSym("let"), alCons([]any{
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
						}, a6)),
					}
				}
			}(),
			[]any{
				alSym("tailcall"),
				"rt_w1d_err_expects_val",
				[]any{alSym("data"), "rt_d_ef_put"},
				alSym("w"),
			},
		},
	}
}

// Subtype-pruned `rt_b_at` omitting unreachable typed-vector / slice / raw-struct arms proven unconstructible in `caps`.
// local
func xaBeWasmDietAtRoutine(caps any, rtSet any) any {
	a0 := xaBeWasmDietArm(
		alGet(caps, "has-u8v"),
		rtSet,
		"rt_b_u8_vec_ref",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 248},
			[]any{alSym("tailcall"), "rt_b_u8_vec_ref", alSym("col"), alSym("idx")},
		},
		nil,
	)
	a1 := xaBeWasmDietArm(
		alGet(caps, "has-i32v"),
		rtSet,
		"rt_b_i32_vec_ref",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 184},
			[]any{alSym("tailcall"), "rt_b_i32_vec_ref", alSym("col"), alSym("idx")},
		},
		a0,
	)
	a2 := xaBeWasmDietArm(
		alGet(caps, "has-f32v"),
		rtSet,
		"rt_b_f32_vec_ref",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 88},
			[]any{alSym("tailcall"), "rt_b_f32_vec_ref", alSym("col"), alSym("idx")},
		},
		a1,
	)
	a3 := xaBeWasmDietArm(
		alGet(caps, "has-f64v"),
		rtSet,
		"rt_b_f64_vec_ref",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 56},
			[]any{alSym("tailcall"), "rt_b_f64_vec_ref", alSym("col"), alSym("idx")},
		},
		a2,
	)
	a4 := xaBeWasmDietArm(
		alGet(caps, "has-i64v"),
		rtSet,
		"rt_b_i64_vec_ref",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 136},
			[]any{alSym("tailcall"), "rt_b_i64_vec_ref", alSym("col"), alSym("idx")},
		},
		a3,
	)
	a5 := xaBeWasmDietArm(
		alGet(caps, "has-slice"),
		rtSet,
		"rt_b_slice_ref",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 200},
			[]any{alSym("tailcall"), "rt_b_slice_ref", alSym("col"), alSym("idx")},
		},
		a4,
	)
	a6 := xaBeWasmDietArm(
		alGet(caps, "has-i64s"),
		rtSet,
		"rt_w1d_raws_at",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 152},
			[]any{alSym("tailcall"), "rt_w1d_raws_at", alSym("col"), alSym("idx"), 1},
		},
		a5,
	)
	a7 := xaBeWasmDietArm(
		alGet(caps, "has-f64s"),
		rtSet,
		"rt_w1d_raws_at",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 120},
			[]any{alSym("tailcall"), "rt_w1d_raws_at", alSym("col"), alSym("idx"), 0},
		},
		a6,
	)
	a8 := xaBeWasmDietArm(
		alGet(caps, "has-vec"),
		rtSet,
		"rt_b_vec_ref",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 104},
			[]any{alSym("tailcall"), "rt_b_vec_ref", alSym("col"), alSym("idx")},
		},
		a7,
	)
	return []any{
		alSym("routine"),
		"rt_b_at",
		[]any{[]any{alSym("col"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("col")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 2},
				[]any{alSym("tailcall"), "rt_b_char_code_at", alSym("col"), alSym("idx")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("=="), alSym("w"), 7}},
				[]any{alSym("tailcall"), "rt_b_nth", alSym("idx"), alSym("col")},
			},
			func() any {
				if (a8 == nil) {
					return []any{alSym("set!"), alSym("tg"), alSym("tg")}
				} else {
					return []any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), 5},
						alCons(alSym("let"), alCons([]any{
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
						}, a8)),
					}
				}
			}(),
			[]any{
				alSym("tailcall"),
				"rt_w1d_err_expects_val",
				[]any{alSym("data"), "rt_d_ef_at"},
				alSym("w"),
			},
		},
	}
}

// Subtype-pruned `rt_b_str` omitting `rt_b_f64_to_str` and `rt_b_slice_to_string` when unconstructible.
// local
func xaBeWasmDietStrRoutine(caps any, rtSet any) any {
	a0 := xaBeWasmDietArm(
		alGet(caps, "has-f64"),
		rtSet,
		"rt_b_f64_to_str",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 216},
			[]any{alSym("tailcall"), "rt_b_f64_to_str", alSym("x")},
		},
		nil,
	)
	a1 := xaBeWasmDietArm(
		alGet(caps, "has-slice"),
		rtSet,
		"rt_b_slice_to_string",
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 200},
			[]any{alSym("tailcall"), "rt_b_slice_to_string", alSym("x")},
		},
		a0,
	)
	return []any{
		alSym("routine"),
		"rt_b_str",
		[]any{[]any{alSym("x"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("ret"), alSym("x")}},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 6}},
				[]any{alSym("tailcall"), "rt_b_number_to_string", alSym("x")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 3}, []any{alSym("=="), alSym("w"), 7}},
				[]any{alSym("tailcall"), "rt_b_symbol_to_string", alSym("x")},
			},
			func() any {
				if (a1 == nil) {
					return []any{alSym("set!"), alSym("tg"), alSym("tg")}
				} else {
					return []any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), 5},
						alCons(alSym("let"), alCons([]any{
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
						}, a1)),
					}
				}
			}(),
			[]any{alSym("tailcall"), "rt_b_format_sexp", alSym("x")},
		},
	}
}

// Subtype-pruned `rt_w1d_fmt_inner` omitting unreachable float, symbol, slice, typed-vec, map, pid, and vec arms.
// local
func xaBeWasmDietFmtInnerRoutine(caps any, rtSet any) any {
	noop := []any{alSym("set!"), alSym("sub"), alSym("sub")}
	f64Arm := func() any {
		if (alTruthy(alGet(caps, "has-f64")) && (!(alGet(rtSet, "rt_b_f64_to_str") == nil))) {
			return []any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 216},
				[]any{alSym("ret"), []any{alSym("call-rt"), "rt_b_f64_to_str", alSym("x")}},
			}
		} else {
			return noop
		}
	}()
	symArm := func() any {
		if alTruthy(alGet(caps, "uses-syms")) {
			return []any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 3},
				[]any{alSym("tailcall"), "rt_w1d_fmt_sym", alSym("x")},
			}
		} else {
			return []any{alSym("set!"), alSym("tg"), alSym("tg")}
		}
	}()
	slcArm := func() any {
		if alTruthy(alGet(caps, "has-slice")) {
			return []any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 200},
				[]any{alSym("tailcall"), "rt_w1d_quote_bytes", alSym("x"), 1},
			}
		} else {
			return noop
		}
	}()
	mapArm := xaBeWasmDietFmtTagArm(caps, "has-map", 168, "rt_d_fmt_map_pfx", 8)
	i64vArm := xaBeWasmDietFmtTagArm(caps, "has-i64v", 136, "rt_d_fmt_i64v_pfx", 8)
	f64vArm := xaBeWasmDietFmtTagArm(caps, "has-f64v", 56, "rt_d_fmt_f64v_pfx", 8)
	f32vArm := xaBeWasmDietFmtTagArm(caps, "has-f32v", 88, "rt_d_fmt_f32v_pfx", 8)
	i32vArm := xaBeWasmDietFmtTagArm(caps, "has-i32v", 184, "rt_d_fmt_i32v_pfx", 8)
	u8vArm := xaBeWasmDietFmtTagArm(caps, "has-u8v", 248, "rt_d_fmt_u8v_pfx", 8)
	pidArm := func() any {
		if alTruthy(alGet(caps, "has-pid")) {
			return []any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 72},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("pv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
						},
						[]any{
							alSym("ns"),
							alSym("val"),
							[]any{alSym("call"), "rt_w1d_u64_to_str", []any{alSym("shr"), alSym("pv"), 32}},
						},
						[]any{
							alSym("ls"),
							alSym("val"),
							[]any{alSym("call"), "rt_w1d_u64_to_str", []any{alSym("and"), alSym("pv"), 4294967295}},
						},
						[]any{
							alSym("s1"),
							alSym("val"),
							[]any{alSym("call"), "rt_str_append2", []any{alSym("data"), "rt_d_fmt_pid_pfx"}, alSym("ns")},
						},
						[]any{
							alSym("s2"),
							alSym("val"),
							[]any{alSym("call"), "rt_str_append2", alSym("s1"), []any{alSym("data"), "rt_d_fmt_dotch"}},
						},
						[]any{
							alSym("s3"),
							alSym("val"),
							[]any{alSym("call"), "rt_str_append2", alSym("s2"), alSym("ls")},
						},
					},
					[]any{alSym("tailcall"), "rt_str_append2", alSym("s3"), []any{alSym("data"), "rt_d_fmt_gt"}},
				},
			}
		} else {
			return noop
		}
	}()
	ebArm := xaBeWasmDietFmtTagArm(caps, "has-ext-bytes", 64, "rt_d_fmt_eb_pfx", 24)
	mbArm := func() any {
		if alTruthy(alGet(caps, "has-mut-bytes")) {
			return []any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 96},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_fmt_mb"}},
			}
		} else {
			return noop
		}
	}()
	vecArm := func() any {
		if alTruthy(alGet(caps, "has-vec")) {
			return []any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 104},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
						},
						[]any{
							alSym("rchunks"),
							alSym("val"),
							[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_vec_open"}, []any{nil}},
						},
						[]any{alSym("tot"), alSym("i64"), 2},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("i"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("rchunks"),
									[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_sp"}, alSym("rchunks")},
								},
								[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), 1}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("el"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 5}},
										alSym("i"),
										8,
										16,
									},
								},
								[]any{alSym("es"), alSym("val"), []any{alSym("call"), "rt_b_format_sexp", alSym("el")}},
							},
							[]any{
								alSym("set!"),
								alSym("rchunks"),
								[]any{alSym("call"), "rt_b_cons", alSym("es"), alSym("rchunks")},
							},
							[]any{
								alSym("set!"),
								alSym("tot"),
								[]any{
									alSym("+"),
									alSym("tot"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("es")}, 2}},
										8,
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("rchunks"),
						[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_rparen"}, alSym("rchunks")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_join_rev_chunks",
						alSym("rchunks"),
						[]any{alSym("+"), alSym("tot"), 1},
					},
				},
			}
		} else {
			return noop
		}
	}()
	rawsArm := func() any {
		if ((alTruthy(alGet(caps, "has-f64s")) || alTruthy(alGet(caps, "has-i64s"))) &&
			(!(alGet(rtSet, "rt_w1d_i64_to_val") == nil))) {
			return []any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}, 3},
						},
						[]any{
							alSym("rchunks"),
							alSym("val"),
							[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_vec_open"}, []any{nil}},
						},
						[]any{alSym("tot"), alSym("i64"), 2},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("i"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("rchunks"),
									[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_sp"}, alSym("rchunks")},
								},
								[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), 1}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("oc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 5}},
								[]any{
									alSym("el"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("i"), 0},
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("oc")}, 8},
										func() any {
											if (alTruthy(alGet(caps, "has-f64s")) && (!(alGet(rtSet, "rt_f64_box") == nil))) {
												return []any{
													alSym("if"),
													[]any{alSym("=="), alSym("sub"), 120},
													[]any{
														alSym("call"),
														"rt_f64_box",
														[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("oc")}, alSym("i"), 8, 8},
													},
													[]any{
														alSym("call"),
														"rt_w1d_i64_to_val",
														[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oc")}, alSym("i"), 8, 8},
													},
												}
											} else {
												return []any{
													alSym("call"),
													"rt_w1d_i64_to_val",
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oc")}, alSym("i"), 8, 8},
												}
											}
										}(),
									},
								},
								[]any{alSym("es"), alSym("val"), []any{alSym("call"), "rt_b_format_sexp", alSym("el")}},
							},
							[]any{
								alSym("set!"),
								alSym("rchunks"),
								[]any{alSym("call"), "rt_b_cons", alSym("es"), alSym("rchunks")},
							},
							[]any{
								alSym("set!"),
								alSym("tot"),
								[]any{
									alSym("+"),
									alSym("tot"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("es")}, 2}},
										8,
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("rchunks"),
						[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_rparen"}, alSym("rchunks")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_join_rev_chunks",
						alSym("rchunks"),
						[]any{alSym("+"), alSym("tot"), 1},
					},
				},
			}
		} else {
			return noop
		}
	}()
	return []any{
		alSym("routine"),
		"rt_w1d_fmt_inner",
		[]any{[]any{alSym("x"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("w"), 7},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_nil"}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("w"), []any{alSym("val->i64"), []any{alSym("true")}}},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_t"}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 6}},
				[]any{alSym("tailcall"), "rt_b_number_to_string", alSym("x")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 2},
				[]any{alSym("tailcall"), "rt_w1d_quote_bytes", alSym("x"), 0},
			},
			symArm,
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 4},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_clo_str"}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 1},
				[]any{alSym("tailcall"), "rt_w1d_fmt_list", alSym("x")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 5},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op_i"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 0},
						},
						[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
					},
					f64Arm,
					slcArm,
					mapArm,
					i64vArm,
					f64vArm,
					f32vArm,
					i32vArm,
					u8vArm,
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 176},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_fmt_fut"}},
					},
					ebArm,
					mbArm,
					pidArm,
					vecArm,
					rawsArm,
				},
			},
			[]any{alSym("ret"), []any{alSym("data"), "rt_d_obj_str"}},
		},
	}
}

// Build one zero-float stub routine `(a val) (b val) -> val` raising `rt_err_not_num`.
// local
func xaBeWasmDietNoF64One(nm any) any {
	return []any{
		alSym("routine"),
		nm,
		[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("call-void"), "rt_err_not_num"},
		[]any{alSym("ret"), []any{nil}},
	}
}

// Zero-float stubs for `rt_b_f64_{add,sub,mul,div}` when `has-f64` is provably false.
// local
func xaBeWasmDietNoF64Arith(rtSet any) any {
	r0 := func() any { if (!(alGet(rtSet, "rt_b_f64_div") == nil)) { return []any{xaBeWasmDietNoF64One("rt_b_f64_div")} }; return nil }()
	r1 := func() any { if (!(alGet(rtSet, "rt_b_f64_mul") == nil)) { return alCons(xaBeWasmDietNoF64One("rt_b_f64_mul"), r0) }; return r0 }()
	r2 := func() any { if (!(alGet(rtSet, "rt_b_f64_sub") == nil)) { return alCons(xaBeWasmDietNoF64One("rt_b_f64_sub"), r1) }; return r1 }()
	if (!(alGet(rtSet, "rt_b_f64_add") == nil)) {
		return alCons(xaBeWasmDietNoF64One("rt_b_f64_add"), r2)
	} else {
		return r2
	}
}

// Compact HAMT map entrypoints delegating to the generic `rt_w1d_map_put_slow` / `rt_w1d_map_find_slow` routines,
// dropping ~16 KiB of duplicated 2-level unrolled native-x64 HAMT specializations while keeping exact semantics.
// local
func xaBeWasmDietHamtRoutines(rtSet any) any {
	hasErr := (!(alGet(rtSet, "rt_w1d_err_not_map_val") == nil))
	p0 := func() any {
		if (alTruthy(hasErr) && (!(alGet(rtSet, "rt_w1d_map_put_slow") == nil))) {
			return []any{
				[]any{
					alSym("routine"),
					"rt_w1d_map_put_unchecked",
					[]any{
						[]any{alSym("m"), alSym("val")},
						[]any{alSym("k"), alSym("val")},
						[]any{alSym("v"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
				},
				[]any{
					alSym("routine"),
					"rt_b_map_put",
					[]any{
						[]any{alSym("m"), alSym("val")},
						[]any{alSym("k"), alSym("val")},
						[]any{alSym("v"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
								[]any{
									alSym("!="),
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
									168,
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
						},
						[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
					},
				},
				[]any{
					alSym("routine"),
					"rt_fbip_map_put",
					[]any{
						[]any{alSym("m"), alSym("val")},
						[]any{alSym("k"), alSym("val")},
						[]any{alSym("v"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{alSym("tailcall"), "rt_b_map_put", alSym("m"), alSym("k"), alSym("v")},
				},
			}
		} else {
			return nil
		}
	}()
	g0 := func() any {
		if (alTruthy(hasErr) && (!(alGet(rtSet, "rt_w1d_map_find_slow") == nil))) {
			return []any{
				[]any{
					alSym("routine"),
					"rt_b_map_get_raw",
					[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
									11,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("r")}, 7},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{alSym("tailcall"), "rt_w1d_map_find_slow", alSym("r"), alSym("k"), 1},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_map_has_raw",
					[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
									11,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("r")}, 7},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{alSym("tailcall"), "rt_w1d_map_find_slow", alSym("r"), alSym("k"), 2},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_map_get",
					[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
										248,
									},
									168,
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
						},
						[]any{alSym("tailcall"), "rt_b_map_get_raw", alSym("m"), alSym("k")},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_map_has",
					[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
										248,
									},
									168,
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
						},
						[]any{alSym("tailcall"), "rt_b_map_has_raw", alSym("m"), alSym("k")},
					},
				},
			}
		} else {
			return nil
		}
	}()
	return xaAppendFast(p0, g0)
}

// Build one typed-vector comparison arm for `rt_w1d_key_cmp_atom` (gated on `cap-k` in `caps`).
// local
func xaBeWasmDietCmpVecArm(caps any, capK any, rank any, step any) any {
	if (!(alTruthy(alGet(caps, capK)))) {
		return []any{alSym("set!"), alSym("ra"), alSym("ra")}
	} else {
		return []any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), rank},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
					},
					[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 8}},
					[]any{alSym("lb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ob"), 8}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("la")},
						step,
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		}
	}
}

// Subtype-pruned `rt_w1d_key_cmp_atom` omitting unconstructible vector/slice/float/symbol arms and avoiding `rt_b_str`
// on rank-10 atoms when `has-pid` is false (`#<fn>` < `#<future>` < `#<obj>` matches `rt_b_str` order exactly).
// local
func xaBeWasmDietKeyCmpAtomRoutine(caps any) any {
	noop := []any{alSym("set!"), alSym("ra"), alSym("ra")}
	return []any{
		alSym("routine"),
		"rt_w1d_key_cmp_atom",
		[]any{
			[]any{alSym("a"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
			[]any{alSym("ra"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 0},
			[]any{alSym("tailcall"), "rt_w1d_cmp_num", alSym("a"), alSym("b")},
		},
		func() any {
			if alTruthy(alGet(caps, "has-f64")) {
				return []any{
					alSym("if"),
					[]any{alSym("=="), alSym("ra"), 1},
					[]any{
						alSym("tailcall"),
						"rt_w1d_cmp_f64",
						[]any{
							alSym("load"),
							alSym("f64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
							8,
						},
						[]any{
							alSym("load"),
							alSym("f64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
							8,
						},
					},
				}
			} else {
				return noop
			}
		}(),
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 2},
			[]any{alSym("tailcall"), "rt_w1d_cmp_str", alSym("a"), alSym("b")},
		},
		func() any {
			if alTruthy(alGet(caps, "uses-syms")) {
				return []any{
					alSym("if"),
					[]any{alSym("=="), alSym("ra"), 3},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sa"), alSym("val"), []any{alSym("call"), "rt_b_symbol_to_string", alSym("a")}},
							[]any{alSym("sb"), alSym("val"), []any{alSym("call"), "rt_b_symbol_to_string", alSym("b")}},
						},
						[]any{alSym("tailcall"), "rt_w1d_cmp_str", alSym("sa"), alSym("sb")},
					},
				}
			} else {
				return noop
			}
		}(),
		[]any{alSym("if"), []any{alSym("=="), alSym("ra"), 4}, []any{alSym("ret"), 0}},
		func() any {
			if alTruthy(alGet(caps, "has-slice")) {
				return []any{
					alSym("if"),
					[]any{alSym("=="), alSym("ra"), 8},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("oa"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
							},
							[]any{
								alSym("ob"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
							},
							[]any{alSym("sa"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("oa"), 8}},
							[]any{alSym("sb"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ob"), 8}},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_cmp_bytes",
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), alSym("sa")}, 2},
								[]any{alSym("+"), 16, []any{alSym("load"), alSym("i64"), alSym("oa"), 16}},
							},
							[]any{alSym("load"), alSym("i64"), alSym("oa"), 24},
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), alSym("sb")}, 2},
								[]any{alSym("+"), 16, []any{alSym("load"), alSym("i64"), alSym("ob"), 16}},
							},
							[]any{alSym("load"), alSym("i64"), alSym("ob"), 24},
						},
					},
				}
			} else {
				return noop
			}
		}(),
		xaBeWasmDietCmpVecArm(
			caps,
			"has-i64v",
			9,
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("va"),
						alSym("i64"),
						[]any{alSym("loadx"), alSym("i64"), alSym("oa"), alSym("i"), 8, 16},
					},
					[]any{
						alSym("vb"),
						alSym("i64"),
						[]any{alSym("loadx"), alSym("i64"), alSym("ob"), alSym("i"), 8, 16},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("va"), alSym("vb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("va"), alSym("vb")}, []any{alSym("ret"), 1}},
			},
		),
		xaBeWasmDietCmpVecArm(
			caps,
			"has-f64v",
			11,
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cf"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_cmp_f64",
							[]any{alSym("loadx"), alSym("f64"), alSym("oa"), alSym("i"), 8, 16},
							[]any{alSym("loadx"), alSym("f64"), alSym("ob"), alSym("i"), 8, 16},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("cf"), 0}, []any{alSym("ret"), alSym("cf")}},
			},
		),
		xaBeWasmDietCmpVecArm(
			caps,
			"has-f32v",
			12,
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cf"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_cmp_f64",
							[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("oa"), alSym("i"), 4, 16}},
							[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("ob"), alSym("i"), 4, 16}},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("cf"), 0}, []any{alSym("ret"), alSym("cf")}},
			},
		),
		xaBeWasmDietCmpVecArm(
			caps,
			"has-i32v",
			13,
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("va"),
						alSym("i64"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i32"), alSym("oa"), alSym("i"), 4, 16},
						},
					},
					[]any{
						alSym("vb"),
						alSym("i64"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i32"), alSym("ob"), alSym("i"), 4, 16},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("va"), alSym("vb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("va"), alSym("vb")}, []any{alSym("ret"), 1}},
			},
		),
		xaBeWasmDietCmpVecArm(
			caps,
			"has-u8v",
			14,
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("va"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i8"), alSym("oa"), alSym("i"), 1, 16},
						},
					},
					[]any{
						alSym("vb"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i8"), alSym("ob"), alSym("i"), 1, 16},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("va"), alSym("vb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("va"), alSym("vb")}, []any{alSym("ret"), 1}},
			},
		),
		func() any {
			if alTruthy(alGet(caps, "has-pid")) {
				return []any{
					alSym("let*"),
					[]any{
						[]any{alSym("sa"), alSym("val"), []any{alSym("call"), "rt_b_str", alSym("a")}},
						[]any{alSym("sb"), alSym("val"), []any{alSym("call"), "rt_b_str", alSym("b")}},
					},
					[]any{alSym("tailcall"), "rt_w1d_cmp_str", alSym("sa"), alSym("sb")},
				}
			} else {
				return []any{
					alSym("let*"),
					[]any{
						[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
						[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
						[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}},
						[]any{alSym("tb"), alSym("i64"), []any{alSym("and"), alSym("wb"), 7}},
						[]any{
							alSym("ka"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ta"), 4},
								0,
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("ta"), 5},
										[]any{
											alSym("=="),
											[]any{
												alSym("and"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
													0,
												},
												248,
											},
											176,
										},
									},
									1,
									2,
								},
							},
						},
						[]any{
							alSym("kb"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tb"), 4},
								0,
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("tb"), 5},
										[]any{
											alSym("=="),
											[]any{
												alSym("and"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
													0,
												},
												248,
											},
											176,
										},
									},
									1,
									2,
								},
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("ka"), alSym("kb")},
							-1,
							[]any{alSym("if"), []any{alSym(">"), alSym("ka"), alSym("kb")}, 1, 0},
						},
					},
				}
			}
		}(),
	}
}

// Compact Wasm32 f32 dot/sum kernels without software FMA, preserving exact 16-acc tiled reduction parity for m >= 8.
// Exact IEEE-754 parity: f32->f64(a)*f32->f64(b) has at most 48 significand bits (exact in f64), so fadd(fmul) == fma.
// local
func xaBeWasmDietF32DotRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_red_chunk",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
				[]any{alSym("has_avx"), alSym("i64")},
				[]any{alSym("dot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pa"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}, 16},
								[]any{alSym("shl"), alSym("start"), 2},
							},
						},
					},
					[]any{
						alSym("pb"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}, 16},
								[]any{alSym("shl"), alSym("start"), 2},
							},
						},
					},
					[]any{alSym("k"), alSym("i64"), 0},
					[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("m"), 8},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ys"), alSym("ptr"), []any{alSym("alloca"), 128}},
							[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("m"), -16}},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 16},
							[]any{alSym("storex"), alSym("i64"), alSym("ys"), alSym("j"), 8, 0, 0},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("lim16")},
							[]any{alSym("set!"), alSym("j"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("dot"), 0},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), 16},
									[]any{
										alSym("storex"),
										alSym("f64"),
										alSym("ys"),
										alSym("j"),
										8,
										0,
										[]any{
											alSym("fadd"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pa"), alSym("j"), 4, 0}},
												[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pb"), alSym("j"), 4, 0}},
											},
											[]any{alSym("loadx"), alSym("f64"), alSym("ys"), alSym("j"), 8, 0},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), 16},
									[]any{
										alSym("storex"),
										alSym("f64"),
										alSym("ys"),
										alSym("j"),
										8,
										0,
										[]any{
											alSym("fadd"),
											[]any{alSym("loadx"), alSym("f64"), alSym("ys"), alSym("j"), 8, 0},
											[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pa"), alSym("j"), 4, 0}},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("y0"),
									alSym("f64"),
									[]any{
										alSym("fadd"),
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 0},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 32},
										},
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 64},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 96},
										},
									},
								},
								[]any{
									alSym("y1"),
									alSym("f64"),
									[]any{
										alSym("fadd"),
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 8},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 40},
										},
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 72},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 104},
										},
									},
								},
								[]any{
									alSym("y2"),
									alSym("f64"),
									[]any{
										alSym("fadd"),
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 16},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 48},
										},
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 80},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 112},
										},
									},
								},
								[]any{
									alSym("y3"),
									alSym("f64"),
									[]any{
										alSym("fadd"),
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 24},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 56},
										},
										[]any{
											alSym("fadd"),
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 88},
											[]any{alSym("load"), alSym("f64"), alSym("ys"), 120},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("dot"), 0},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
									[]any{
										alSym("set!"),
										alSym("y0"),
										[]any{
											alSym("fadd"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
											},
											alSym("y0"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y1"),
										[]any{
											alSym("fadd"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 4}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 4}},
											},
											alSym("y1"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y2"),
										[]any{
											alSym("fadd"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 8}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 8}},
											},
											alSym("y2"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y3"),
										[]any{
											alSym("fadd"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 12}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 12}},
											},
											alSym("y3"),
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 16}},
									[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 16}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
									[]any{
										alSym("set!"),
										alSym("y0"),
										[]any{
											alSym("fadd"),
											alSym("y0"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
										},
									},
									[]any{
										alSym("set!"),
										alSym("y1"),
										[]any{
											alSym("fadd"),
											alSym("y1"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 4}},
										},
									},
									[]any{
										alSym("set!"),
										alSym("y2"),
										[]any{
											alSym("fadd"),
											alSym("y2"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 8}},
										},
									},
									[]any{
										alSym("set!"),
										alSym("y3"),
										[]any{
											alSym("fadd"),
											alSym("y3"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 12}},
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 16}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("fadd"),
									[]any{
										alSym("fadd"),
										[]any{alSym("fadd"), []any{alSym("fadd"), alSym("acc"), alSym("y0")}, alSym("y1")},
										alSym("y2"),
									},
									alSym("y3"),
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("dot"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("m")},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{
								alSym("fadd"),
								alSym("acc"),
								[]any{
									alSym("fmul"),
									[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
									[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
								},
							},
						},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
						[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("m")},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{
								alSym("fadd"),
								alSym("acc"),
								[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
							},
						},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dot32_sc",
			[]any{
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("acc"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("pq"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("qp")}},
					[]any{alSym("pr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
					[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
					[]any{alSym("j"), alSym("i64"), 0},
					[]any{alSym("k"), alSym("i64"), 0},
					[]any{alSym("d"), alSym("f64"), []any{alSym("f"), 0.0}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 16},
					[]any{alSym("storex"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0, []any{alSym("f"), 0.0}},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("lim16")},
					[]any{alSym("set!"), alSym("j"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), 16},
						[]any{
							alSym("storex"),
							alSym("f64"),
							alSym("acc"),
							alSym("j"),
							8,
							0,
							[]any{
								alSym("f32->f64"),
								[]any{
									alSym("f64->f32"),
									[]any{
										alSym("fadd"),
										[]any{
											alSym("fmul"),
											[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pq"), alSym("j"), 4, 0}},
											[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pr"), alSym("j"), 4, 0}},
										},
										[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
					[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 64}},
					[]any{alSym("set!"), alSym("pr"), []any{alSym("ptr+"), alSym("pr"), 64}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("j"), 0},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 8},
							[]any{
								alSym("storex"),
								alSym("f64"),
								alSym("acc"),
								alSym("j"),
								8,
								0,
								[]any{
									alSym("f32->f64"),
									[]any{
										alSym("f64->f32"),
										[]any{
											alSym("fadd"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pq"), alSym("j"), 4, 0}},
												[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pr"), alSym("j"), 4, 0}},
											},
											[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 32}},
						[]any{alSym("set!"), alSym("pr"), []any{alSym("ptr+"), alSym("pr"), 32}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
					},
				},
				[]any{alSym("set!"), alSym("j"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 8},
					[]any{
						alSym("storex"),
						alSym("f64"),
						alSym("acc"),
						alSym("j"),
						8,
						0,
						[]any{
							alSym("f32->f64"),
							[]any{
								alSym("f64->f32"),
								[]any{
									alSym("fadd"),
									[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0},
									[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 64},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("set!"),
					alSym("d"),
					[]any{
						alSym("fadd"),
						[]any{
							alSym("fadd"),
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 0},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 32},
							},
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 16},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 48},
							},
						},
						[]any{
							alSym("fadd"),
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 8},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 40},
							},
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 24},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 56},
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("dim")},
					[]any{
						alSym("set!"),
						alSym("d"),
						[]any{
							alSym("fadd"),
							alSym("d"),
							[]any{
								alSym("fmul"),
								[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pq"), 0}},
								[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pr"), 0}},
							},
						},
					},
					[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 4}},
					[]any{alSym("set!"), alSym("pr"), []any{alSym("ptr+"), alSym("pr"), 4}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{alSym("ret"), alSym("d")},
			},
		},
	}
}

// Compact multi-block Wasm32 SHA-256 compressor (4x-unrolled rotr32 fused schedule, single exit wbuf wipe).
// local
func xaBeWasmDietCompactSha256Routine() any {
	stvars := []any{
		alSym("a"),
		alSym("b"),
		alSym("c"),
		alSym("d"),
		alSym("e"),
		alSym("f"),
		alSym("g"),
		alSym("h"),
	}
	r0_3 := xaAirRtW1dShaRoundsLoop(0, 4, nil, stvars, nil)
	r_sched4 := xaAirRtW1dShaRoundsLoop(0, 4, true, stvars, nil)
	swap4 := []any{
		alSym("let"),
		[]any{
			[]any{alSym("ta"), alSym("i64"), alSym("a")},
			[]any{alSym("tb"), alSym("i64"), alSym("b")},
			[]any{alSym("tc"), alSym("i64"), alSym("c")},
			[]any{alSym("td"), alSym("i64"), alSym("d")},
		},
		[]any{alSym("set!"), alSym("a"), alSym("e")},
		[]any{alSym("set!"), alSym("b"), alSym("f")},
		[]any{alSym("set!"), alSym("c"), alSym("g")},
		[]any{alSym("set!"), alSym("d"), alSym("h")},
		[]any{alSym("set!"), alSym("e"), alSym("ta")},
		[]any{alSym("set!"), alSym("f"), alSym("tb")},
		[]any{alSym("set!"), alSym("g"), alSym("tc")},
		[]any{alSym("set!"), alSym("h"), alSym("td")},
	}
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_blocks_scalar",
			[]any{
				[]any{alSym("st"), alSym("ptr")},
				[]any{alSym("blk"), alSym("i64")},
				[]any{alSym("nblks"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("<="), alSym("nblks"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wbuf"), alSym("ptr"), []any{alSym("alloca"), 256}},
					[]any{
						alSym("kbase"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_k64"}}},
					},
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("blk")}},
					[]any{alSym("nrem"), alSym("i64"), alSym("nblks")},
					[]any{
						alSym("h0"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
					},
					[]any{
						alSym("h1"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
					},
					[]any{
						alSym("h2"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
					},
					[]any{
						alSym("h3"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
					},
					[]any{
						alSym("h4"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
					},
					[]any{
						alSym("h5"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 20}},
					},
					[]any{
						alSym("h6"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 24}},
					},
					[]any{
						alSym("h7"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 28}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("nrem"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("kptr"), alSym("ptr"), alSym("kbase")},
							[]any{alSym("wp"), alSym("ptr"), alSym("wbuf")},
							[]any{alSym("a"), alSym("i64"), alSym("h0")},
							[]any{alSym("b"), alSym("i64"), alSym("h1")},
							[]any{alSym("c"), alSym("i64"), alSym("h2")},
							[]any{alSym("d"), alSym("i64"), alSym("h3")},
							[]any{alSym("e"), alSym("i64"), alSym("h4")},
							[]any{alSym("f"), alSym("i64"), alSym("h5")},
							[]any{alSym("g"), alSym("i64"), alSym("h6")},
							[]any{alSym("h"), alSym("i64"), alSym("h7")},
							[]any{alSym("rem"), alSym("i64"), 4},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("rem"), 0},
								[]any{
									alSym("progn"),
									alCons(alSym("let"), alCons([]any{
										[]any{
											alSym("q01"),
											alSym("i64"),
											[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}},
										},
										[]any{
											alSym("q23"),
											alSym("i64"),
											[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 8}},
										},
									}, r0_3)),
									swap4,
									[]any{alSym("set!"), alSym("bp"), []any{alSym("ptr+"), alSym("bp"), 16}},
									[]any{alSym("set!"), alSym("wp"), []any{alSym("ptr+"), alSym("wp"), 16}},
									[]any{alSym("set!"), alSym("kptr"), []any{alSym("ptr+"), alSym("kptr"), 32}},
									[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
								},
							},
							[]any{alSym("set!"), alSym("rem"), 12},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("rem"), 0},
								alCons(alSym("progn"), append(
									r_sched4,
									[]any{
										swap4,
										[]any{alSym("set!"), alSym("wp"), []any{alSym("ptr+"), alSym("wp"), 16}},
										[]any{alSym("set!"), alSym("kptr"), []any{alSym("ptr+"), alSym("kptr"), 32}},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
									},
								)),
							},
							[]any{alSym("set!"), alSym("h0"), []any{alSym("+"), alSym("h0"), alSym("a")}},
							[]any{alSym("set!"), alSym("h1"), []any{alSym("+"), alSym("h1"), alSym("b")}},
							[]any{alSym("set!"), alSym("h2"), []any{alSym("+"), alSym("h2"), alSym("c")}},
							[]any{alSym("set!"), alSym("h3"), []any{alSym("+"), alSym("h3"), alSym("d")}},
							[]any{alSym("set!"), alSym("h4"), []any{alSym("+"), alSym("h4"), alSym("e")}},
							[]any{alSym("set!"), alSym("h5"), []any{alSym("+"), alSym("h5"), alSym("f")}},
							[]any{alSym("set!"), alSym("h6"), []any{alSym("+"), alSym("h6"), alSym("g")}},
							[]any{alSym("set!"), alSym("h7"), []any{alSym("+"), alSym("h7"), alSym("h")}},
							[]any{alSym("set!"), alSym("nrem"), []any{alSym("-"), alSym("nrem"), 1}},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("h0")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					4,
					[]any{alSym("trunc"), alSym("i32"), alSym("h1")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					8,
					[]any{alSym("trunc"), alSym("i32"), alSym("h2")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					12,
					[]any{alSym("trunc"), alSym("i32"), alSym("h3")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					16,
					[]any{alSym("trunc"), alSym("i32"), alSym("h4")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					20,
					[]any{alSym("trunc"), alSym("i32"), alSym("h5")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					24,
					[]any{alSym("trunc"), alSym("i32"), alSym("h6")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					28,
					[]any{alSym("trunc"), alSym("i32"), alSym("h7")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wbase"), alSym("i64"), []any{alSym("ptr->i64"), alSym("wbuf")}},
						[]any{alSym("wi"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("wi"), 256},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wbase"), alSym("wi")}},
							0,
							0,
						},
						[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 8}},
					},
				},
				[]any{alSym("fence")},
				[]any{alSym("ret")},
			},
		},
	}
}

// Compact Wasm32 `rt_w1d_heap_down_max` and `rt_b_bytes_concat` under `--wasm-compact`.
// local
func xaBeWasmDietCompactHeapRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wasm_pair_lt",
			[]any{
				[]any{alSym("k1"), alSym("f64")},
				[]any{alSym("p1"), alSym("f64")},
				[]any{alSym("k2"), alSym("f64")},
				[]any{alSym("p2"), alSym("f64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("f<"), alSym("k1"), alSym("k2")}, []any{alSym("ret"), 1}},
			[]any{alSym("if"), []any{alSym("f<"), alSym("k2"), alSym("k1")}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("f-ord"), alSym("k1"), alSym("k1")},
							[]any{alSym("f64->bits"), alSym("k1")},
							9223372036854775807,
						},
					},
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("f-ord"), alSym("k2"), alSym("k2")},
							[]any{alSym("f64->bits"), alSym("k2")},
							9223372036854775807,
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("a"),
					[]any{alSym("xor"), alSym("a"), []any{alSym("shr"), []any{alSym("sar"), alSym("a"), 63}, 1}},
				},
				[]any{
					alSym("set!"),
					alSym("b"),
					[]any{alSym("xor"), alSym("b"), []any{alSym("shr"), []any{alSym("sar"), alSym("b"), 63}, 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("a"), alSym("b")},
					[]any{alSym("ret"), []any{alSym("select"), []any{alSym("<"), alSym("a"), alSym("b")}, 1, 0}},
				},
				[]any{
					alSym("set!"),
					alSym("a"),
					[]any{
						alSym("select"),
						[]any{alSym("f-ord"), alSym("p1"), alSym("p1")},
						[]any{alSym("f64->bits"), alSym("p1")},
						9223372036854775807,
					},
				},
				[]any{
					alSym("set!"),
					alSym("b"),
					[]any{
						alSym("select"),
						[]any{alSym("f-ord"), alSym("p2"), alSym("p2")},
						[]any{alSym("f64->bits"), alSym("p2")},
						9223372036854775807,
					},
				},
				[]any{
					alSym("set!"),
					alSym("a"),
					[]any{alSym("xor"), alSym("a"), []any{alSym("shr"), []any{alSym("sar"), alSym("a"), 63}, 1}},
				},
				[]any{
					alSym("set!"),
					alSym("b"),
					[]any{alSym("xor"), alSym("b"), []any{alSym("shr"), []any{alSym("sar"), alSym("b"), 63}, 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("a"), alSym("b")},
					[]any{alSym("ret"), []any{alSym("select"), []any{alSym("<"), alSym("a"), alSym("b")}, 1, 0}},
				},
				[]any{alSym("set!"), alSym("a"), []any{alSym("f64->bits"), alSym("k1")}},
				[]any{alSym("set!"), alSym("b"), []any{alSym("f64->bits"), alSym("k2")}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("a"), alSym("b")},
					[]any{alSym("ret"), []any{alSym("select"), []any{alSym("<"), alSym("a"), alSym("b")}, 1, 0}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("select"),
						[]any{
							alSym("<"),
							[]any{alSym("f64->bits"), alSym("p1")},
							[]any{alSym("f64->bits"), alSym("p2")},
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_heap_down_max",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("key"), alSym("f64")},
				[]any{alSym("pay"), alSym("f64")},
				[]any{alSym("e"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("pe"),
						alSym("i64"),
						[]any{alSym("+"), alSym("h"), []any{alSym("shl"), alSym("n"), 4}},
					},
					[]any{alSym("dh"), alSym("i64"), []any{alSym("-"), 16, alSym("h")}},
					[]any{
						alSym("pj"),
						alSym("i64"),
						[]any{alSym("+"), alSym("h"), []any{alSym("shl"), alSym("i"), 4}},
					},
					[]any{
						alSym("pl"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("pj"), alSym("pj")}, alSym("dh")},
					},
					[]any{alSym("x"), alSym("f64"), alSym("key")},
					[]any{alSym("y"), alSym("f64"), alSym("pay")},
					[]any{alSym("left"), alSym("i64"), alSym("e")},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("left"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("pl"), alSym("pe")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pc"), alSym("i64"), alSym("pl")}},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("+"), alSym("pl"), 16}, alSym("pe")},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("call"),
											"rt_wasm_pair_lt",
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pl")}, 0},
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pl")}, 8},
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pl")}, 16},
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pl")}, 24},
										},
										0,
									},
									[]any{alSym("set!"), alSym("pc"), []any{alSym("+"), alSym("pl"), 16}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ck"),
										alSym("f64"),
										[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pc")}, 0},
									},
									[]any{
										alSym("cp"),
										alSym("f64"),
										[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pc")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("call"), "rt_wasm_pair_lt", alSym("x"), alSym("y"), alSym("ck"), alSym("cp")},
										0,
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 0, alSym("ck")},
										[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 8, alSym("cp")},
										[]any{alSym("set!"), alSym("pj"), alSym("pc")},
										[]any{
											alSym("set!"),
											alSym("pl"),
											[]any{alSym("+"), []any{alSym("+"), alSym("pc"), alSym("pc")}, alSym("dh")},
										},
									},
									[]any{alSym("set!"), alSym("pl"), alSym("pe")},
								},
							},
						},
					},
					[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 0, alSym("x")},
					[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 8, alSym("y")},
					[]any{alSym("set!"), alSym("left"), []any{alSym("-"), alSym("left"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("left"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("pe"), []any{alSym("-"), alSym("pe"), 16}},
							[]any{alSym("set!"), alSym("pj"), []any{alSym("-"), 16, alSym("dh")}},
							[]any{
								alSym("set!"),
								alSym("x"),
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pe")}, 0},
							},
							[]any{
								alSym("set!"),
								alSym("y"),
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pe")}, 8},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), alSym("pe")},
								0,
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 0},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), alSym("pe")},
								8,
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 8},
							},
							[]any{alSym("set!"), alSym("pl"), []any{alSym("+"), alSym("pj"), 16}},
						},
					},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_concat",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
					[]any{alSym("tot"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cur"), 7},
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_empty_str"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("cur"), 7}, 1},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
							16,
						},
						7,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hd"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hd"), 7}, 2},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_str"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), alSym("hd")}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 7},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("cur"), 7}, 1},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hd"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hd"), 7}, 2},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_str"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("tot"),
							[]any{
								alSym("+"),
								alSym("tot"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("hd"), 2}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("tot"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_str_big_val"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
							16,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tot"), 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_empty_str"}},
							0,
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("tot")}},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
						},
						[]any{alSym("c2"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("c2"), 7},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hd"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("c2"), 1}},
										8,
									},
								},
								[]any{
									alSym("sl"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("hd"), 2}},
										8,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("sl"), 0},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("-"), alSym("hd"), 2}, 16}},
									alSym("sl"),
								},
							},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("+"), alSym("dp"), alSym("sl")}},
							[]any{
								alSym("set!"),
								alSym("c2"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("c2"), 1}},
									16,
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Build one `rt_alloc_vecK_wasm` routine form for `k` slots (`params` = `(a b ...)`).
// local
func xaBeWasmDietMkAllocVecRt(k any, params any) any {
	sz := alWrap((16 + alWrap((8 * k))))
	hdr := (alWrap(alShl(sz, 8)) | 104)
	pds := xaBeWasmDietValParams(params, nil)
	sts := xaBeWasmDietVecStores(params, 16, nil)
	return []any{
		alSym("routine"),
		alCat("rt_alloc_vec", alCat(alStr(k), "_wasm")),
		pds,
		alSym("->"),
		[]any{alSym("val")},
		alCons(alSym("let*"), alCons([]any{
			[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", sz}},
			[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
		}, alCons([]any{alSym("store"), alSym("i64"), alSym("pp"), 0, hdr}, alCons([]any{alSym("store"), alSym("i64"), alSym("pp"), 8, k}, xaAppendFast(
			sts,
			[]any{[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}}},
		))))),
	}
}

// Wrap parameter symbol list `ps` into `((p val) ...)` declarations.
// local
func xaBeWasmDietValParams(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmDietValParams(alTail(ps), alCons([]any{alHead(ps), alSym("val")}, acc))
	}
}

// Emit `(store val pp off p)` forms for each symbol in `ps`.
// local
func xaBeWasmDietVecStores(ps any, off any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmDietVecStores(
			alTail(ps),
			alWrap((off + 8)),
			alCons([]any{alSym("store"), alSym("val"), alSym("pp"), off, alHead(ps)}, acc),
		)
	}
}

// Build deduplicated `rt_tvec_set_<tag>_wasm` + `rt_b_<tag>_vec_set` + `rt_fbip_<tag>_vec_set` routines.
// local
func xaBeWasmDietMkTvecSet(tag any, sub any, errFn any, convTy any, convFn any, stTy any, stride any, stExpr any) any {
	wnm := alCat("rt_tvec_set_", alCat(tag, "_wasm"))
	return []any{
		[]any{
			alSym("routine"),
			wnm,
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
				[]any{alSym("uniq"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("!="),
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
							sub,
						},
					},
					[]any{alSym("tailcall"), errFn, alSym("w")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("i"), 0},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("i"), alSym("n")},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cv"), convTy, []any{alSym("call"), convFn, alSym("val_v")}},
							[]any{
								alSym("c"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("uniq"), 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{
											alSym("!="),
											[]any{
												alSym("call"),
												"rt_w1d_vec_writable",
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5},
											},
											0,
										},
									},
									alSym("v"),
									[]any{alSym("call"), "rt_tvec_copy_wasm", alSym("v")},
								},
							},
						},
						[]any{
							alSym("storex"),
							stTy,
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c")}, 5}},
							alSym("i"),
							stride,
							16,
							stExpr,
						},
						[]any{alSym("ret"), alSym("c")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			alCat("rt_b_", alCat(tag, "_vec_set")),
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), wnm, alSym("v"), alSym("idx"), alSym("val_v"), 0},
		},
		[]any{
			alSym("routine"),
			alCat("rt_fbip_", alCat(tag, "_vec_set")),
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), wnm, alSym("v"), alSym("idx"), alSym("val_v"), 1},
		},
	}
}

// Compact Wasm32 fixed-size vec allocators and deduplicated `rt_b_*` / `rt_fbip_*` typed-vector setters under `--wasm-compact`.
// local
func xaBeWasmDietCompactVecRoutines() any {
	return xaAppendFast(
		[]any{
			xaBeWasmDietMkAllocVecRt(1, []any{alSym("a")}),
			xaBeWasmDietMkAllocVecRt(2, []any{alSym("a"), alSym("b")}),
			xaBeWasmDietMkAllocVecRt(3, []any{alSym("a"), alSym("b"), alSym("c")}),
			xaBeWasmDietMkAllocVecRt(4, []any{alSym("a"), alSym("b"), alSym("c"), alSym("d")}),
			xaBeWasmDietMkAllocVecRt(5, []any{alSym("a"), alSym("b"), alSym("c"), alSym("d"), alSym("e")}),
			xaBeWasmDietMkAllocVecRt(
				6,
				[]any{alSym("a"), alSym("b"), alSym("c"), alSym("d"), alSym("e"), alSym("f")},
			),
			xaBeWasmDietMkAllocVecRt(
				7,
				[]any{alSym("a"), alSym("b"), alSym("c"), alSym("d"), alSym("e"), alSym("f"), alSym("g")},
			),
			xaBeWasmDietMkAllocVecRt(
				8,
				[]any{
					alSym("a"),
					alSym("b"),
					alSym("c"),
					alSym("d"),
					alSym("e"),
					alSym("f"),
					alSym("g"),
					alSym("h"),
				},
			),
			[]any{
				alSym("routine"),
				"rt_tvec_copy_wasm",
				[]any{[]any{alSym("v"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
									0,
								},
								8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("p")},
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
						alSym("totb"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						0,
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							-5,
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		xaAppendFast(
			xaBeWasmDietMkTvecSet(
				"f32",
				88,
				"rt_w1d_err_not_f32v_val",
				alSym("i32"),
				"rt_w1d_val_to_f32_bits",
				alSym("i32"),
				4,
				alSym("cv"),
			),
			xaAppendFast(
				xaBeWasmDietMkTvecSet(
					"i32",
					184,
					"rt_w1d_err_not_i32v_val",
					alSym("i64"),
					"rt_w1d_val_to_i32",
					alSym("i32"),
					4,
					[]any{alSym("trunc"), alSym("i32"), alSym("cv")},
				),
				xaBeWasmDietMkTvecSet(
					"u8",
					248,
					"rt_w1d_err_not_u8v_val",
					alSym("i64"),
					"rt_w1d_val_to_u8",
					alSym("i8"),
					1,
					[]any{alSym("trunc"), alSym("i8"), alSym("cv")},
				),
			),
		),
	)
}

// Compact deduplicated FBIP beam and vector-batch entrypoints (in-place when unique, copy otherwise without pulling `rt_b_*`).
// local
func xaBeWasmDietCompactFbipBeamRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_fbip_f64_beam_reset",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("k_v"), alSym("val")},
				[]any{alSym("a_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_beam_reset_chk",
						alSym("s"),
						alSym("beam_v"),
						alSym("k_v"),
						alSym("a_v"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("c"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
							alSym("s"),
							[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_reset_run",
					[]any{alSym("val->i64"), alSym("c")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("k_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("a_v")}, 3},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f64_beam_merge",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("ko_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("io_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_beam_merge_chk",
						alSym("s"),
						alSym("ko_v"),
						alSym("ids"),
						alSym("io_v"),
						alSym("cnt_v"),
						alSym("beam_v"),
						alSym("skip"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("c"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
							alSym("s"),
							[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_merge_run",
					[]any{alSym("val->i64"), alSym("c")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ko_v")}, 3},
					[]any{alSym("val->i64"), alSym("ids")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("io_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
					[]any{alSym("val->i64"), alSym("skip")},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f64_beam_sort",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("m_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_beam_chk", alSym("s"), alSym("beam_v")}, 0},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("m_v")}, 7}, 0},
					[]any{alSym("<"), []any{alSym("val->i64"), alSym("m_v")}, 0},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("c"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
							alSym("s"),
							[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_sort_run",
					[]any{alSym("val->i64"), alSym("c")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("m_v")}, 3},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f32_beam_step",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
				[]any{alSym("sl_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_beam_step_chk",
							alSym("s"),
							alSym("b_v"),
							alSym("q"),
							alSym("fl"),
							alSym("rs_v"),
							alSym("v"),
							alSym("off_v"),
							alSym("cnt_v"),
							alSym("skip"),
							alSym("sl_v"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("lim"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
								alSym("s"),
								[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")},
							},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_beam_step_run",
						[]any{alSym("val->i64"), alSym("c")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
						[]any{alSym("val->i64"), alSym("q")},
						[]any{alSym("val->i64"), alSym("fl")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
						[]any{alSym("val->i64"), alSym("v")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						[]any{alSym("val->i64"), alSym("skip")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sl_v")}, 3},
					},
					[]any{alSym("ret"), alSym("c")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f32_beam_search",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("g"), alSym("val")},
				[]any{alSym("gb_v"), alSym("val")},
				[]any{alSym("gs_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
				[]any{alSym("sl_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_beam_search_chk",
							alSym("s"),
							alSym("b_v"),
							alSym("q"),
							alSym("fl"),
							alSym("rs_v"),
							alSym("g"),
							alSym("gb_v"),
							alSym("gs_v"),
							alSym("skip"),
							alSym("sl_v"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("lim"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
								alSym("s"),
								[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_w1d_beam_search_run",
								[]any{alSym("val->i64"), alSym("c")},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
								[]any{alSym("val->i64"), alSym("q")},
								[]any{alSym("val->i64"), alSym("fl")},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
								[]any{alSym("val->i64"), alSym("g")},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("gb_v")}, 3},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("gs_v")}, 3},
								[]any{alSym("val->i64"), alSym("skip")},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sl_v")}, 3},
								alSym("lim"),
							},
							0,
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{alSym("ret"), alSym("c")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f32_vec_dot_batch",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_f32_dots_chk",
						alSym("q"),
						alSym("fl"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("cnt_v"),
						alSym("out"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_f32_dot_ids_chk",
						alSym("fl"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("ids"),
						alSym("off_v"),
						alSym("cnt_v"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("c"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("out")}, 0},
							alSym("out"),
							[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("out")},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_f32_dots",
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("q")}, 11},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("fl")}, 11},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
					[]any{
						alSym("+"),
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("ids")}, 11},
						[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3}, 2},
					},
					0,
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("c")}, 11},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_ext_bytes_f32_dot_batch",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("bo_v"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_eb_f32_dots_chk",
						alSym("q"),
						alSym("eb"),
						alSym("bo_v"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("ids"),
						alSym("off_v"),
						alSym("cnt_v"),
						alSym("out"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("c"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("out")}, 0},
							alSym("out"),
							[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("out")},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("_blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
					[]any{
						alSym("call-void"),
						"rt_w1d_f32_dots",
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("q")}, 11},
						[]any{
							alSym("+"),
							alSym("base"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bo_v")}, 3},
						},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
						[]any{
							alSym("+"),
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("ids")}, 11},
							[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3}, 2},
						},
						0,
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("c")}, 11},
					},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_ext_bytes_f32_beam_search",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("meta"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_eb_beam_chk", alSym("q"), alSym("eb"), alSym("meta"), alSym("s")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("c"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
							alSym("s"),
							[]any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("_blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_w1d_eb_beam_run",
								[]any{alSym("val->i64"), alSym("q")},
								alSym("base"),
								[]any{alSym("val->i64"), alSym("meta")},
								[]any{alSym("val->i64"), alSym("c")},
							},
							0,
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f32_vec_rng_select",
			[]any{
				[]any{alSym("g"), alSym("val")},
				[]any{alSym("ob_v"), alSym("val")},
				[]any{alSym("mt_v"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("qadd"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("mc_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_rng_chk",
						alSym("g"),
						alSym("ob_v"),
						alSym("mt_v"),
						alSym("s"),
						alSym("b_v"),
						alSym("qadd"),
						alSym("fl"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("mc_v"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("c"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w1d_vec_writable",
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("g")}, 5},
									},
									0,
								},
							},
							alSym("g"),
							[]any{alSym("call"), "rt_tvec_copy_wasm", alSym("g")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_rng_run",
							[]any{alSym("val->i64"), alSym("c")},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ob_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mt_v")}, 3},
							[]any{alSym("val->i64"), alSym("s")},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
							[]any{
								alSym("load"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("qadd")}},
								3,
							},
							[]any{alSym("val->i64"), alSym("fl")},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mc_v")}, 3},
						},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
	}
}

// Compact deduplicated 2-gen Wasm32 GC scanners under `--wasm-compact`: replaces 6 unrolled SIMD copy ladders,
// duplicate minor/major root/frame/remset walkers, and dead Linux JIT root chains while keeping exact 2-gen GC semantics.
// local
func xaBeWasmDietCompactGcLoops() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_copy_2gen",
			[]any{
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{alSym("ret"), alSym("v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("v"), alSym("tg")}},
						[]any{
							alSym("nsz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("ns"), 0},
									[]any{alSym("u>"), alSym("ne"), alSym("ns")},
								},
								[]any{alSym("-"), alSym("ne"), alSym("ns")},
								0,
							},
						},
						[]any{
							alSym("osz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{alSym("!="), alSym("os"), 0},
									[]any{alSym("u>"), alSym("oe"), alSym("os")},
								},
								[]any{alSym("-"), alSym("oe"), alSym("os")},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("os")}, alSym("osz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
							},
						},
						[]any{alSym("ret"), alSym("v")},
					},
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
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
							[]any{alSym("ret"), []any{alSym("or"), []any{alSym("-"), alSym("hdr"), 1}, alSym("tg")}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
								[]any{
									alSym("dst"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("to_slot")},
								0,
								[]any{alSym("+"), alSym("dst"), alSym("totb")},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("dst")},
								[]any{alSym("i64->ptr"), alSym("obj")},
								alSym("totb"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("obj")},
								0,
								[]any{alSym("or"), alSym("dst"), 1},
							},
							[]any{alSym("ret"), []any{alSym("or"), alSym("dst"), alSym("tg")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_range_2gen",
			[]any{
				[]any{alSym("s_i"), alSym("i64")},
				[]any{alSym("e_i"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), alSym("s_i")}},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("cur"), alSym("e_i")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ov"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nv"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w1s_gc_copy_2gen",
											alSym("ov"),
											alSym("ns"),
											alSym("ne"),
											alSym("os"),
											alSym("oe"),
											alSym("to_slot"),
											alSym("is_maj"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("nv"), alSym("ov")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("nv")},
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
			"rt_wasm_gc_scan_fp",
			[]any{
				[]any{alSym("fp_in"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fp"), alSym("i64"), alSym("fp_in")}},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("fp"), 0},
						[]any{alSym("=="), []any{alSym("and"), alSym("fp"), 7}, 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nsl"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("fp"), 8}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym(">"), alSym("nsl"), 0}, []any{alSym("<"), alSym("nsl"), 65536}},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_scan_range_2gen",
								[]any{alSym("-"), alSym("fp"), []any{alSym("shl"), []any{alSym("+"), alSym("nsl"), 1}, 3}},
								[]any{alSym("-"), alSym("fp"), 8},
								alSym("ns"),
								alSym("ne"),
								alSym("os"),
								alSym("oe"),
								alSym("to_slot"),
								alSym("is_maj"),
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("fp"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_all_roots",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
				[]any{alSym("scan_rem"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("call-void"),
				"rt_wasm_gc_scan_fp",
				[]any{alSym("fp-get")},
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("to_slot"),
				alSym("is_maj"),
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
						alSym("call-void"),
						"rt_wasm_gc_scan_fp",
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 8},
						alSym("ns"),
						alSym("ne"),
						alSym("os"),
						alSym("oe"),
						alSym("to_slot"),
						alSym("is_maj"),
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
				"rt_w1s_gc_scan_range_2gen",
				[]any{alSym("+"), alSym("tc"), 232},
				[]any{alSym("+"), alSym("tc"), 264},
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("to_slot"),
				alSym("is_maj"),
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_2gen",
				[]any{alSym("+"), alSym("tc"), 65480},
				[]any{alSym("+"), alSym("tc"), 65488},
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("to_slot"),
				alSym("is_maj"),
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_2gen",
				[]any{alSym("+"), alSym("tc"), 69744},
				[]any{alSym("+"), alSym("tc"), 69800},
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("to_slot"),
				alSym("is_maj"),
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("eargc"), alSym("i64"), []any{alSym("tc-load"), alSym("extra-argc")}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("eargc"), 0},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_2gen",
						[]any{alSym("+"), alSym("tc"), 512},
						[]any{alSym("+"), alSym("tc"), []any{alSym("+"), 512, []any{alSym("shl"), alSym("eargc"), 3}}},
						alSym("ns"),
						alSym("ne"),
						alSym("os"),
						alSym("oe"),
						alSym("to_slot"),
						alSym("is_maj"),
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sr_s"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_start"}},
					[]any{alSym("sr_e"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_end"}},
					[]any{alSym("mg_s"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_start"}},
					[]any{alSym("mg_e"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_end"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("sr_s"), alSym("sr_e")},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_2gen",
						alSym("sr_s"),
						alSym("sr_e"),
						alSym("ns"),
						alSym("ne"),
						alSym("os"),
						alSym("oe"),
						alSym("to_slot"),
						alSym("is_maj"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("mg_s"), alSym("mg_e")},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_2gen",
						alSym("mg_s"),
						alSym("mg_e"),
						alSym("ns"),
						alSym("ne"),
						alSym("os"),
						alSym("oe"),
						alSym("to_slot"),
						alSym("is_maj"),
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
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
						0,
					},
					0,
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("cg_s"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_start"}},
						[]any{alSym("cg_e"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_end"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("cg_s"), alSym("cg_e")},
						[]any{
							alSym("call-void"),
							"rt_w1s_gc_scan_range_2gen",
							alSym("cg_s"),
							alSym("cg_e"),
							alSym("ns"),
							alSym("ne"),
							alSym("os"),
							alSym("oe"),
							alSym("to_slot"),
							alSym("is_maj"),
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("scan_rem"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rcnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
						[]any{alSym("rbuf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
						[]any{alSym("ri"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("rbuf"), 0}, []any{alSym(">"), alSym("rcnt"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("ri"), alSym("rcnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sa"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rbuf")}, alSym("ri"), 8, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("sa"), 1}, 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("wob"), alSym("i64"), []any{alSym("-"), alSym("sa"), 1}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("is_maj"), 0},
												[]any{
													alSym("=="),
													[]any{
														alSym("and"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wob")}, 0},
														1,
													},
													0,
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("_nx"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_w1s_gc_scan_obj_2gen",
															alSym("wob"),
															alSym("ns"),
															alSym("ne"),
															alSym("os"),
															alSym("oe"),
															alSym("to_slot"),
															alSym("is_maj"),
														},
													},
												},
												[]any{alSym("set!"), alSym("_nx"), 0},
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1s_gc_scan_range_2gen",
										alSym("sa"),
										[]any{alSym("+"), alSym("sa"), 8},
										alSym("ns"),
										alSym("ne"),
										alSym("os"),
										alSym("oe"),
										alSym("to_slot"),
										alSym("is_maj"),
									},
								},
							},
							[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("hmask"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("hmask"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hi"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("hi"), 62},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("hmask"), alSym("hi")}, 1}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hs"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("hi"), 4}},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1s_gc_scan_range_2gen",
										alSym("hs"),
										[]any{alSym("+"), alSym("hs"), 8},
										alSym("ns"),
										alSym("ne"),
										alSym("os"),
										alSym("oe"),
										alSym("to_slot"),
										alSym("is_maj"),
									},
								},
							},
							[]any{alSym("set!"), alSym("hi"), []any{alSym("+"), alSym("hi"), 1}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_all_roots_minor",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1s_gc_scan_all_roots",
				alSym("tc"),
				alSym("ns"),
				[]any{alSym("+"), alSym("ns"), alSym("nsz")},
				0,
				0,
				alSym("to_slot"),
				0,
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_minor_loop",
			[]any{
				[]any{alSym("scan_s"), alSym("i64")},
				[]any{alSym("to_p_in"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1s_gc_scan_major_loop",
				alSym("scan_s"),
				alSym("to_p_in"),
				alSym("ns"),
				alSym("nsz"),
				0,
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_major_loop",
			[]any{
				[]any{alSym("scan_s"), alSym("i64")},
				[]any{alSym("to_p_in"), alSym("i64")},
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
					[]any{alSym("scan"), alSym("i64"), alSym("scan_s")},
					[]any{alSym("to_p"), alSym("i64"), alSym("to_p_in")},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("scan"), alSym("to_p")},
					[]any{alSym("store"), alSym("i64"), alSym("tmp"), 0, alSym("to_p")},
					[]any{
						alSym("set!"),
						alSym("scan"),
						[]any{
							alSym("call"),
							"rt_w1s_gc_scan_obj_2gen",
							alSym("scan"),
							alSym("ns"),
							[]any{alSym("+"), alSym("ns"), alSym("nsz")},
							alSym("os"),
							[]any{alSym("+"), alSym("os"), alSym("osz")},
							[]any{alSym("ptr->i64"), alSym("tmp")},
							1,
						},
					},
					[]any{alSym("set!"), alSym("to_p"), []any{alSym("load"), alSym("i64"), alSym("tmp"), 0}},
				},
				[]any{alSym("ret"), alSym("to_p")},
			},
		},
	}
}

// Build self-equality action for `wa == wb` (`rt_w1d_eq_self_fast` only when `has-flt`, else instant 1).
// local
func xaBeWasmDietEqSelf(hasFlt any, w any, t any) any {
	if alTruthy(hasFlt) {
		return []any{
			alSym("progn"),
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("!="), t, 1}, []any{alSym("!="), t, 5}},
				[]any{alSym("ret"), 1},
			},
			[]any{alSym("tailcall"), "rt_w1d_eq_self_fast", w},
		}
	} else {
		return []any{alSym("ret"), 1}
	}
}

// Build one nested element equality step for pair/vec elements in `rt_w1d_eq_rec`.
// local
func xaBeWasmDietEqElem(hasFlt any, ea any, eb any, eaw any, ebw any, et any) any {
	return []any{
		alSym("if"),
		[]any{alSym("=="), eaw, ebw},
		func() any {
			if alTruthy(hasFlt) {
				return []any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), et, 1}, []any{alSym("=="), et, 5}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_w1d_eq_self_fast", eaw}}},
						[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
					},
				}
			} else {
				return []any{alSym("set!"), alSym("wa"), alSym("wa")}
			}
		}(),
		[]any{
			alSym("progn"),
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), et, []any{alSym("and"), ebw, 7}},
					[]any{alSym("=="), et, 0},
					[]any{alSym("=="), et, 3},
					[]any{alSym("=="), et, 4},
					[]any{alSym("=="), et, 7},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_eq_rec", ea, eb, alSym("nrem"), alSym("slim")},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
			},
		},
	}
}

// Build a raw-byte typed-vector equality arm `(sub, shift)` for `rt_w1d_eq_rec` when `cap-k` is set in `caps`.
// local
func xaBeWasmDietEqBvecArm(caps any, capK any, sub any, sh any) any {
	if (!(alTruthy(alGet(caps, capK)))) {
		return []any{alSym("set!"), alSym("suba"), alSym("suba")}
	} else {
		return []any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), sub},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						alSym("la"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_eq_bytes",
					[]any{alSym("+"), alSym("pa_i"), 16},
					[]any{alSym("+"), alSym("pb_i"), 16},
					func() any { if (sh == 0) { return alSym("la") }; return []any{alSym("shl"), alSym("la"), sh} }(),
				},
			},
		}
	}
}

// Closed-world subtype-pruned Wasm32 `rt_w1d_eq_rec`, `rt_w1d_eq_rec_top`, `rt_w1d_equal_slow`, `rt_equal_bool`, and `rt_w1d_eq_bytes*`.
// local
func xaBeWasmDietEqRoutines(caps any, hasFlt any, compactP any) any {
	noop := []any{alSym("set!"), alSym("suba"), alSym("suba")}
	dchk := []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("<"), alSym("rem"), 2},
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("slim"), 0},
				[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
			[]any{alSym("ret"), 2},
			[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_depth"}, []any{alSym("ret"), 0}},
		},
	}
	hasRaws := ((!(alGet(caps, "has-f64s") == nil)) || (!(alGet(caps, "has-i64s") == nil)))
	neqSub := func() any {
		if alTruthy(hasRaws) {
			return []any{
				alSym("if"),
				[]any{alSym("!="), alSym("suba"), alSym("subb")},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("suba"), 152},
							[]any{alSym("=="), alSym("subb"), 104},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_eq_cross_struct",
							alSym("ca"),
							alSym("cb"),
							1,
							alSym("nrem"),
							alSym("slim"),
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("suba"), 104},
							[]any{alSym("=="), alSym("subb"), 152},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_eq_cross_struct",
							alSym("cb"),
							alSym("ca"),
							1,
							alSym("nrem"),
							alSym("slim"),
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("suba"), 120},
							[]any{alSym("=="), alSym("subb"), 104},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_eq_cross_struct",
							alSym("ca"),
							alSym("cb"),
							0,
							alSym("nrem"),
							alSym("slim"),
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("suba"), 104},
							[]any{alSym("=="), alSym("subb"), 120},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_eq_cross_struct",
							alSym("cb"),
							alSym("ca"),
							0,
							alSym("nrem"),
							alSym("slim"),
						},
					},
					[]any{alSym("ret"), 0},
				},
			}
		} else {
			return []any{alSym("if"), []any{alSym("!="), alSym("suba"), alSym("subb")}, []any{alSym("ret"), 0}}
		}
	}()
	eqRec := []any{
		alSym("routine"),
		"rt_w1d_eq_rec",
		[]any{
			[]any{alSym("a"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
			[]any{alSym("rem"), alSym("i64")},
			[]any{alSym("slim"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
				[]any{alSym("wb0"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				[]any{alSym("ta0"), alSym("i64"), []any{alSym("and"), alSym("wa0"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("wa0"), alSym("wb0")},
				xaBeWasmDietEqSelf(hasFlt, alSym("wa0"), alSym("ta0")),
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), alSym("ta0"), []any{alSym("and"), alSym("wb0"), 7}},
					[]any{alSym("=="), alSym("ta0"), 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ca"), alSym("val"), alSym("a")},
					[]any{alSym("cb"), alSym("val"), alSym("b")},
					[]any{alSym("wa"), alSym("i64"), alSym("wa0")},
					[]any{alSym("wb"), alSym("i64"), alSym("wb0")},
					[]any{alSym("ta"), alSym("i64"), alSym("ta0")},
					[]any{alSym("nrem"), alSym("i64"), []any{alSym("-"), alSym("rem"), 2}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ta"), 1},
						[]any{
							alSym("progn"),
							dchk,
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
									[]any{alSym("haw"), alSym("i64"), []any{alSym("val->i64"), alSym("ha")}},
									[]any{alSym("hbw"), alSym("i64"), []any{alSym("val->i64"), alSym("hb")}},
									[]any{alSym("ht"), alSym("i64"), []any{alSym("and"), alSym("haw"), 7}},
								},
								xaBeWasmDietEqElem(hasFlt, alSym("ha"), alSym("hb"), alSym("haw"), alSym("hbw"), alSym("ht")),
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
							[]any{alSym("set!"), alSym("wa"), []any{alSym("val->i64"), alSym("ca")}},
							[]any{alSym("set!"), alSym("wb"), []any{alSym("val->i64"), alSym("cb")}},
							[]any{alSym("set!"), alSym("ta"), []any{alSym("and"), alSym("wa"), 7}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("wa"), alSym("wb")},
								xaBeWasmDietEqSelf(hasFlt, alSym("wa"), alSym("ta")),
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ta"), []any{alSym("and"), alSym("wb"), 7}},
									[]any{alSym("=="), alSym("ta"), 0},
								},
								[]any{alSym("ret"), 0},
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
									alSym("hdra"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 0},
								},
								[]any{
									alSym("hdrb"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 0},
								},
								[]any{alSym("suba"), alSym("i64"), []any{alSym("and"), alSym("hdra"), 248}},
								[]any{alSym("subb"), alSym("i64"), []any{alSym("and"), alSym("hdrb"), 248}},
							},
							neqSub,
							func() any {
								if alTruthy(alGet(caps, "has-pid")) {
									return []any{
										alSym("if"),
										[]any{alSym("=="), alSym("suba"), 72},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
												1,
												0,
											},
										},
									}
								} else {
									return noop
								}
							}(),
							func() any {
								if alTruthy(alGet(caps, "has-f64")) {
									return []any{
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
									}
								} else {
									return noop
								}
							}(),
							func() any {
								if alTruthy(alGet(caps, "has-slice")) {
									return []any{
										alSym("if"),
										[]any{alSym("=="), alSym("suba"), 200},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("la"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 24},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													alSym("la"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 24},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{
												alSym("tailcall"),
												"rt_w1d_eq_bytes",
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("-"),
															[]any{
																alSym("val->i64"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
															},
															2,
														},
														16,
													},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 16},
												},
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("-"),
															[]any{
																alSym("val->i64"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
															},
															2,
														},
														16,
													},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 16},
												},
												alSym("la"),
											},
										},
									}
								} else {
									return noop
								}
							}(),
							func() any {
								if alTruthy(alGet(caps, "has-map")) {
									return []any{
										alSym("if"),
										[]any{alSym("=="), alSym("suba"), 168},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("cnt"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													alSym("cnt"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("cnt"), 0}, []any{alSym("ret"), 1}},
											dchk,
											[]any{
												alSym("tailcall"),
												"rt_w1d_hnode_eq",
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pa_i")}, 16},
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pb_i")}, 16},
												alSym("nrem"),
												alSym("slim"),
											},
										},
									}
								} else {
									return noop
								}
							}(),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("suba"), 104},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("la"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											alSym("la"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
										},
										[]any{alSym("ret"), 0},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("la"), 0}, []any{alSym("ret"), 1}},
									dchk,
									[]any{
										alSym("let"),
										[]any{[]any{alSym("k"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("la")},
											[]any{
												alSym("let*"),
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
													[]any{alSym("eaw"), alSym("i64"), []any{alSym("val->i64"), alSym("ea")}},
													[]any{alSym("ebw"), alSym("i64"), []any{alSym("val->i64"), alSym("eb")}},
													[]any{alSym("et"), alSym("i64"), []any{alSym("and"), alSym("eaw"), 7}},
												},
												xaBeWasmDietEqElem(hasFlt, alSym("ea"), alSym("eb"), alSym("eaw"), alSym("ebw"), alSym("et")),
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{alSym("ret"), 1},
									},
								},
							},
							xaBeWasmDietEqBvecArm(caps, "has-i64v", 136, 3),
							func() any {
								if alTruthy(alGet(caps, "has-f64v")) {
									return []any{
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
												[]any{alSym("k"), alSym("i64"), 0},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													alSym("la"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
												[]any{alSym("ret"), 0},
											},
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
									}
								} else {
									return noop
								}
							}(),
							func() any {
								if alTruthy(alGet(caps, "has-f32v")) {
									return []any{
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
												[]any{alSym("k"), alSym("i64"), 0},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													alSym("la"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
												[]any{alSym("ret"), 0},
											},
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
									}
								} else {
									return noop
								}
							}(),
							xaBeWasmDietEqBvecArm(caps, "has-i32v", 184, 2),
							xaBeWasmDietEqBvecArm(caps, "has-u8v", 248, 0),
							func() any {
								if alTruthy(hasRaws) {
									return []any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("suba"), 120},
											[]any{alSym("=="), alSym("suba"), 152},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("if"), []any{alSym("!="), alSym("hdra"), alSym("hdrb")}, []any{alSym("ret"), 0}},
											dchk,
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("n"),
														alSym("i64"),
														[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdra"), 8}, 16}, 3},
													},
													[]any{
														alSym("s0a"),
														alSym("val"),
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 5}},
															8,
														},
													},
													[]any{
														alSym("s0b"),
														alSym("val"),
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 5}},
															8,
														},
													},
													[]any{alSym("k"), alSym("i64"), 0},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("val->i64"), alSym("s0a")},
														[]any{alSym("val->i64"), alSym("s0b")},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("r"),
																alSym("i64"),
																[]any{alSym("call"), "rt_w1d_eq_rec", alSym("s0a"), alSym("s0b"), alSym("nrem"), alSym("slim")},
															},
														},
														[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
													},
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
															[]any{alSym("=="), alSym("suba"), 120},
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
															[]any{
																alSym("if"),
																[]any{
																	alSym("!="),
																	[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_c")}, alSym("k"), 8, 16},
																	[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_c")}, alSym("k"), 8, 16},
																},
																[]any{alSym("ret"), 0},
															},
														},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
												[]any{alSym("ret"), 1},
											},
										},
									}
								} else {
									return noop
								}
							}(),
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ta"), 2},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("la"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
										8,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									alSym("la"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 2}},
										8,
									},
								},
								[]any{alSym("ret"), 0},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes",
								[]any{alSym("+"), []any{alSym("-"), alSym("wa"), 2}, 16},
								[]any{alSym("+"), []any{alSym("-"), alSym("wb"), 2}, 16},
								alSym("la"),
							},
						},
					},
					func() any {
						if alTruthy(alGet(caps, "has-big")) {
							return []any{
								alSym("if"),
								[]any{alSym("=="), alSym("ta"), 6},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("pa_i"), alSym("i64"), []any{alSym("-"), alSym("wa"), 6}},
										[]any{alSym("pb_i"), alSym("i64"), []any{alSym("-"), alSym("wb"), 6}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("na"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 16},
											},
											[]any{alSym("k"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{
													alSym("!="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
												},
												[]any{
													alSym("!="),
													alSym("na"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 16},
												},
											},
											[]any{alSym("ret"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("na")},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pa_i")}, alSym("k"), 4, 24},
													},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pb_i")}, alSym("k"), 4, 24},
													},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{alSym("ret"), 1},
									},
								},
							}
						} else {
							return []any{alSym("set!"), alSym("ta"), alSym("ta")}
						}
					}(),
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
	eqBool := []any{
		alSym("routine"),
		"rt_equal_bool",
		[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
				[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("wa"), alSym("wb")},
				xaBeWasmDietEqSelf(hasFlt, alSym("wa"), alSym("ta")),
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), alSym("ta"), []any{alSym("and"), alSym("wb"), 7}},
					[]any{alSym("=="), alSym("ta"), 0},
					[]any{alSym("=="), alSym("ta"), 3},
					[]any{alSym("=="), alSym("ta"), 4},
					[]any{alSym("=="), alSym("ta"), 7},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("ta"), 2},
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
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_bytes",
						[]any{alSym("+"), alSym("wa"), 14},
						[]any{alSym("+"), alSym("wb"), 14},
						alSym("la"),
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1d_equal_slow", alSym("a"), alSym("b")},
		},
	}
	eqBytes := []any{
		alSym("routine"),
		"rt_w1d_eq_bytes",
		[]any{
			[]any{alSym("b1"), alSym("i64")},
			[]any{alSym("b2"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("=="), alSym("b1"), alSym("b2")}, []any{alSym("ret"), 1}},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("p1"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("b1")}},
				[]any{alSym("p2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("b2")}},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("n")},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), alSym("p1"), alSym("i")},
						[]any{alSym("load"), alSym("i64"), alSym("p2"), alSym("i")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("n")},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p1"), alSym("i")}},
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p2"), alSym("i")}},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
			[]any{alSym("ret"), 1},
		},
	}
	base := []any{
		eqRec,
		eqBytes,
		[]any{
			alSym("routine"),
			"rt_w1d_eq_rec_top",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("rem"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_eq_rec",
				alSym("a"),
				alSym("b"),
				alSym("rem"),
				[]any{alSym("tc-load"), alSym("stack-limit")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_equal_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_eq_rec",
				alSym("a"),
				alSym("b"),
				1024,
				[]any{alSym("tc-load"), alSym("stack-limit")},
			},
		},
	}
	if alTruthy(compactP) {
		return alCons(eqBool, alCons([]any{
			alSym("routine"),
			"rt_w1d_key_eq",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_equal_bool", alSym("a"), alSym("b")},
		}, alCons([]any{
			alSym("routine"),
			"rt_w1d_eq_bytes_raw",
			[]any{
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("la"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("lb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
			[]any{alSym("tailcall"), "rt_w1d_eq_bytes", alSym("a"), alSym("b"), alSym("la")},
		}, base)))
	} else {
		return base
	}
}

// Compact Wasm32 2-gen `rt_gc_run` under `--wasm-compact`: drops dead Linux sandbox/ring/THP/sbin/AArch64 branches while
// preserving exact 2-gen minor promotion, major compaction, staged nursery swap, weak-sym sweep, and tight MCU sizing.
// local
func xaBeWasmDietCompactGcRun() any {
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
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("sz0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sz0"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("ne"), alSym("ns")},
								[]any{alSym("-"), alSym("ne"), alSym("ns")},
								65536,
							},
							alSym("sz0"),
						},
					},
					[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{
						alSym("used_n"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("ns"), 0},
								[]any{alSym("u>="), alSym("cur_hp"), alSym("ns")},
							},
							[]any{alSym("-"), alSym("cur_hp"), alSym("ns")},
							0,
						},
					},
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
					[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
					[]any{alSym("ob"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
					[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
					[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
					[]any{alSym("maj_req"), alSym("i64"), []any{alSym("tc-load"), alSym("is-major")}},
				},
				[]any{alSym("tc-store"), alSym("is-major"), 0},
				[]any{
					alSym("tc-store"),
					alSym("gc-bytes-alloc"),
					[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-bytes-alloc")}, alSym("used_n")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("os"), 0},
						[]any{alSym("!="), alSym("ns"), 0},
						[]any{alSym("=="), alSym("maj_req"), 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("isz"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u<"), alSym("nsz"), 65536}, 65536, alSym("nsz")},
							},
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("isz"), 3, 34, -1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
						},
						[]any{alSym("tc-store"), alSym("old-start"), alSym("m")},
						[]any{alSym("tc-store"), alSym("old-bump"), alSym("m")},
						[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("+"), alSym("m"), alSym("isz")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("semi-size")}, 0},
							[]any{alSym("tc-store"), alSym("semi-size"), alSym("isz")},
						},
						[]any{alSym("set!"), alSym("os"), alSym("m")},
						[]any{alSym("set!"), alSym("ob"), alSym("m")},
						[]any{alSym("set!"), alSym("oe"), []any{alSym("+"), alSym("m"), alSym("isz")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("os"), 0}, []any{alSym("=="), alSym("ns"), 0}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("to_s"), alSym("i64"), alSym("alt_s")},
							[]any{alSym("to_e"), alSym("i64"), alSym("alt_e")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("to_s"), 0},
								[]any{alSym("u<"), []any{alSym("-"), alSym("to_e"), alSym("to_s")}, alSym("nsz")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
								[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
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
											[]any{alSym("sys"), alSym("mmap"), 0, alSym("nsz"), 3, 34, -1, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
									},
									[]any{alSym("set!"), alSym("to_s"), alSym("m")},
									[]any{alSym("set!"), alSym("to_e"), []any{alSym("+"), alSym("m"), alSym("nsz")}},
								},
							},
						},
						[]any{alSym("tc-store"), alSym("nursery-start"), alSym("to_s")},
						[]any{alSym("tc-store"), alSym("nursery-end"), alSym("to_e")},
						[]any{alSym("tc-store"), alSym("nursery-size"), []any{alSym("-"), alSym("to_e"), alSym("to_s")}},
						[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
						[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
						[]any{alSym("tc-store"), alSym("old-bump"), 0},
						[]any{alSym("tc-store"), alSym("remset-count"), 0},
						[]any{
							alSym("tc-store"),
							alSym("gc-minor-cnt"),
							[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-minor-cnt")}, 1},
						},
						[]any{alSym("tc-store"), alSym("gc-bytes-live"), 0},
						[]any{alSym("hp-set"), alSym("to_s")},
						[]any{alSym("hl-set"), alSym("to_e")},
						[]any{alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("to_s")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("maj_req"), 0},
						[]any{alSym("!="), alSym("ns"), 0},
						[]any{alSym("!="), alSym("os"), 0},
						[]any{alSym("u<="), []any{alSym("+"), alSym("ob"), alSym("used_n")}, alSym("oe")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("to_slot"), alSym("i64"), []any{alSym("+"), alSym("tc"), 56}},
							[]any{alSym("scan_s"), alSym("i64"), alSym("ob")},
							[]any{
								alSym("nsz_cur"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("ne"), alSym("ns")},
									[]any{alSym("-"), alSym("ne"), alSym("ns")},
									0,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1s_gc_scan_all_roots",
							alSym("tc"),
							alSym("ns"),
							alSym("ne"),
							0,
							0,
							alSym("to_slot"),
							0,
							1,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("new_ob"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_gc_scan_major_loop",
										alSym("scan_s"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
										alSym("ns"),
										alSym("nsz_cur"),
										0,
										0,
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("to_slot")},
								0,
								alSym("new_ob"),
							},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_sweep_syms_2gen",
								alSym("tc"),
								alSym("ns"),
								alSym("ne"),
								0,
								0,
								0,
							},
							[]any{alSym("tc-store"), alSym("remset-count"), 0},
							[]any{
								alSym("tc-store"),
								alSym("gc-minor-cnt"),
								[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-minor-cnt")}, 1},
							},
							[]any{
								alSym("tc-store"),
								alSym("gc-bytes-live"),
								[]any{alSym("-"), alSym("new_ob"), alSym("os")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("alt_s"), 0},
									[]any{alSym("!="), alSym("alt_s"), alSym("os")},
									[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), []any{alSym("-"), alSym("alt_e"), alSym("alt_s")}, alSym("nsz")},
										[]any{
											alSym("progn"),
											[]any{
												alSym("sys-void"),
												alSym("munmap"),
												alSym("ns"),
												[]any{alSym("-"), alSym("ne"), alSym("ns")},
											},
											[]any{alSym("set!"), alSym("ns"), alSym("alt_s")},
											[]any{alSym("set!"), alSym("ne"), alSym("alt_e")},
											[]any{alSym("tc-store"), alSym("nursery-start"), alSym("alt_s")},
											[]any{alSym("tc-store"), alSym("nursery-end"), alSym("alt_e")},
											[]any{
												alSym("tc-store"),
												alSym("nursery-size"),
												[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
											},
										},
										[]any{
											alSym("sys-void"),
											alSym("munmap"),
											alSym("alt_s"),
											[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
										},
									},
									[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
									[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
								},
							},
							[]any{alSym("hp-set"), alSym("ns")},
							[]any{alSym("hl-set"), alSym("ne")},
							[]any{alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("ns")},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("old_used"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("ob"), alSym("os")},
								[]any{alSym("-"), alSym("ob"), alSym("os")},
								0,
							},
						},
						[]any{
							alSym("extra_need"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym(">"), alSym("maj_req"), 1}, alSym("maj_req"), 0},
						},
						[]any{
							alSym("need"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("+"), alSym("old_used"), alSym("used_n")}, alSym("extra_need")},
								4096,
							},
						},
						[]any{
							alSym("min_sz"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), alSym("need"), 4095}, -4096},
						},
						[]any{
							alSym("s0"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("tc-load"), alSym("semi-size")}, alSym("nsz")},
						},
						[]any{
							alSym("new_sz"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("s0"), 65536}, 65536, alSym("s0")},
						},
						[]any{alSym("new_old"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("u<"), alSym("new_sz"), alSym("min_sz")},
							[]any{alSym("u<"), alSym("new_sz"), 1073741824},
						},
						[]any{alSym("set!"), alSym("new_sz"), []any{alSym("shl"), alSym("new_sz"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("new_sz"), alSym("min_sz")},
						[]any{alSym("set!"), alSym("new_sz"), alSym("min_sz")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("extra_need"), 0},
							[]any{alSym("u>"), alSym("new_sz"), []any{alSym("+"), alSym("min_sz"), alSym("nsz")}},
						},
						[]any{
							alSym("set!"),
							alSym("new_sz"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), alSym("min_sz"), alSym("nsz")}, 4095},
								-4096,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("new_old"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_sz"), 3, 34, -1, 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("new_old"), 0},
								[]any{alSym("u>"), alSym("new_old"), -4096},
							},
							[]any{alSym("u<"), alSym("min_sz"), alSym("new_sz")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("new_sz"), alSym("min_sz")},
							[]any{
								alSym("set!"),
								alSym("new_old"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_sz"), 3, 34, -1, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<="), alSym("new_old"), 0},
							[]any{alSym("u>"), alSym("new_old"), -4096},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 8}},
							[]any{alSym("to_slot"), alSym("i64"), []any{alSym("ptr->i64"), alSym("tmp")}},
							[]any{
								alSym("nsz_cur"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ns"), 0},
										[]any{alSym("u>"), alSym("ne"), alSym("ns")},
									},
									[]any{alSym("-"), alSym("ne"), alSym("ns")},
									0,
								},
							},
							[]any{
								alSym("osz_cur"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("os"), 0},
										[]any{alSym("u>"), alSym("oe"), alSym("os")},
									},
									[]any{alSym("-"), alSym("oe"), alSym("os")},
									0,
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("tmp"), 0, alSym("new_old")},
						[]any{
							alSym("call-void"),
							"rt_w1s_gc_scan_all_roots",
							alSym("tc"),
							alSym("ns"),
							alSym("ne"),
							alSym("os"),
							alSym("oe"),
							alSym("to_slot"),
							1,
							0,
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("final_to"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_gc_scan_major_loop",
										alSym("new_old"),
										[]any{alSym("load"), alSym("i64"), alSym("tmp"), 0},
										alSym("ns"),
										alSym("nsz_cur"),
										alSym("os"),
										alSym("osz_cur"),
									},
								},
								[]any{alSym("live_o"), alSym("i64"), []any{alSym("-"), alSym("final_to"), alSym("new_old")}},
								[]any{alSym("s_need"), alSym("i64"), []any{alSym("shl"), alSym("live_o"), 1}},
								[]any{
									alSym("s_cur"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("u<"), alSym("nsz"), 65536}, 65536, alSym("nsz")},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_sweep_syms_2gen",
								alSym("tc"),
								alSym("ns"),
								alSym("ne"),
								alSym("os"),
								alSym("oe"),
								1,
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
							[]any{alSym("tc-store"), alSym("old-start"), alSym("new_old")},
							[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("+"), alSym("new_old"), alSym("new_sz")}},
							[]any{alSym("tc-store"), alSym("old-bump"), alSym("final_to")},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("u<="), alSym("s_cur"), alSym("s_need")},
									[]any{alSym("u<"), alSym("s_cur"), 1073741824},
								},
								[]any{alSym("set!"), alSym("s_cur"), []any{alSym("shl"), alSym("s_cur"), 1}},
							},
							[]any{alSym("tc-store"), alSym("semi-size"), alSym("s_cur")},
							[]any{alSym("tc-store"), alSym("gc-bytes-live"), alSym("live_o")},
							[]any{alSym("tc-store"), alSym("remset-count"), 0},
							[]any{
								alSym("tc-store"),
								alSym("gc-major-cnt"),
								[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-major-cnt")}, 1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("alt_s"), 0},
									[]any{alSym("!="), alSym("alt_s"), alSym("os")},
									[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ns"), 0},
										[]any{alSym("u>"), []any{alSym("-"), alSym("alt_e"), alSym("alt_s")}, alSym("nsz")},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("sys-void"),
											alSym("munmap"),
											alSym("ns"),
											[]any{alSym("-"), alSym("ne"), alSym("ns")},
										},
										[]any{alSym("set!"), alSym("ns"), alSym("alt_s")},
										[]any{alSym("set!"), alSym("ne"), alSym("alt_e")},
										[]any{alSym("tc-store"), alSym("nursery-start"), alSym("alt_s")},
										[]any{alSym("tc-store"), alSym("nursery-end"), alSym("alt_e")},
										[]any{
											alSym("tc-store"),
											alSym("nursery-size"),
											[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
										},
									},
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("alt_s"),
										[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
									},
								},
							},
							[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
							[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ns"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("hp-set"), alSym("ns")},
									[]any{alSym("hl-set"), alSym("ne")},
									[]any{alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("ns")},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w1s_old_trim",
								alSym("new_old"),
								alSym("new_sz"),
								alSym("live_o"),
								alSym("extra_need"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ns"), 0},
									[]any{alSym("-"), alSym("ne"), alSym("ns")},
									0,
								},
							},
						},
					},
				},
			},
		},
	}
}

// Compact no-BigInt `rt_w1n_f64_unbox_slow` and `rt_w1d_val_to_f32_bits` when BigInts are provably unconstructible.
// local
func xaBeWasmDietNobigFltRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_f64_unbox_slow",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{alSym("bits->f64"), 0}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_val_to_f32_bits",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i32")},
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
					[]any{
						alSym("let"),
						[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("v"), 0},
							[]any{alSym("ret"), []any{alSym("trunc"), alSym("i32"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("neg"), alSym("i64"), []any{alSym("if"), []any{alSym("<"), alSym("v"), 0}, 1, 0}},
								[]any{
									alSym("mag"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("neg"), 0},
										[]any{alSym("-"), 0, alSym("v")},
										alSym("v"),
									},
								},
								[]any{alSym("lz"), alSym("i64"), []any{alSym("clz"), alSym("mag")}},
								[]any{alSym("norm64"), alSym("i64"), []any{alSym("shl"), alSym("mag"), alSym("lz")}},
								[]any{alSym("exp"), alSym("i64"), []any{alSym("-"), 63, alSym("lz")}},
								[]any{alSym("mant"), alSym("i64"), []any{alSym("shr"), alSym("norm64"), 40}},
								[]any{alSym("rem40"), alSym("i64"), []any{alSym("and"), alSym("norm64"), 1099511627775}},
								[]any{alSym("rnd"), alSym("i64"), []any{alSym("shr"), alSym("rem40"), 39}},
								[]any{alSym("stk"), alSym("i64"), []any{alSym("and"), alSym("rem40"), 549755813887}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("rnd"), 0},
									[]any{
										alSym("or"),
										[]any{alSym("!="), alSym("stk"), 0},
										[]any{alSym("!="), []any{alSym("and"), alSym("mant"), 1}, 0},
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("mant"), []any{alSym("+"), alSym("mant"), 1}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("shr"), alSym("mant"), 24}, 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("mant"), []any{alSym("shr"), alSym("mant"), 1}},
											[]any{alSym("set!"), alSym("exp"), []any{alSym("+"), alSym("exp"), 1}},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("fbits"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("exp"), 127}, 23},
											[]any{alSym("and"), alSym("mant"), 8388607},
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("neg"), 0},
											[]any{alSym("or"), alSym("fbits"), 2147483648},
											alSym("fbits"),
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
						[]any{alSym("=="), alSym("tg"), 5},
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
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("f32->bits"),
							[]any{
								alSym("f64->f32"),
								[]any{
									alSym("load"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									8,
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{alSym("trunc"), alSym("i32"), 0}},
			},
		},
	}
}

// Zero-heap fixnum-only FFI scalar marshalers when `has-big` is nil and every `i64`/`u64`/`int` export param is guarded.
// local
func xaBeWasmDietFfiFixRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_i64_to_val",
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
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_i64ovf"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), alSym("s")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_u64_to_val",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("x"), 1152921504606846975},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_i64ovf"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("x"), 3}}},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_i64",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{alSym("ret"), []any{alSym("sar"), alSym("w"), 3}},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_val_to_u64",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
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
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Assemble all compact Wasm32 runtime overrides for raw-level overlay (pruned by closed-world `caps`).
// local
func xaBeWasmRtDietOverridesFor(caps any, rtSet any, compactP any, ffiFixP any, mcuP any) any {
	usesSyms := (!(alGet(caps, "uses-syms") == nil))
	usesHeap := (!(alGet(caps, "uses-heap") == nil))
	hasBig := (!(alGet(caps, "has-big") == nil))
	hasFlt := ((!(alGet(caps, "has-f64") == nil)) ||
		(!(alGet(caps, "has-f64v") == nil)) ||
		(!(alGet(caps, "has-f32v") == nil)) ||
		(!(alGet(caps, "has-f64s") == nil)))
	r0 := alCons([]any{
		alSym("routine"),
		"rt_restore_heap_regs",
		nil,
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("ret")},
	}, alCons(xaBeWasmDietInitTcRoutine(usesSyms, usesHeap, mcuP), xaAppendFast(
		xaBeWasmDietGcHooks(usesSyms, rtSet, compactP),
		xaAppendFast(
			xaBeWasmDietEqRoutines(caps, hasFlt, compactP),
			xaAppendFast(
				xaBeWasmDietHamtRoutines(rtSet),
				xaAppendFast(xaBeWasmDietF32DotRoutines(), xaBeWasmDietSymRoutines(true)),
			),
		),
	)))
	r0a := func() any {
		if (!(alGet(caps, "uses-arena") == nil)) {
			return r0
		} else {
			return xaAppendFast(
				[]any{
					[]any{
						alSym("routine"),
						"rt_w1s_arena_grow",
						[]any{[]any{alSym("need"), alSym("i64")}},
						alSym("->"),
						[]any{alSym("i64")},
						[]any{alSym("attrs"), alSym("noguard")},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("routine"),
						"rt_w1s_sync_arenas",
						[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("base_hp"), alSym("i64")}},
						alSym("->"),
						nil,
						[]any{alSym("attrs"), alSym("noguard")},
						[]any{alSym("ret")},
					},
				},
				r0,
			)
		}
	}()
	r0b := func() any {
		if alTruthy(compactP) {
			return xaAppendFast(
				xaBeWasmDietCompactGcLoops(),
				xaAppendFast(
					xaBeWasmDietCompactGcRun(),
					xaAppendFast(
						xaBeWasmDietCompactSha256Routine(),
						xaAppendFast(
							xaBeWasmDietCompactHeapRoutines(),
							xaAppendFast(
								xaBeWasmDietCompactVecRoutines(),
								xaAppendFast(xaBeWasmDietCompactFbipBeamRoutines(), r0a),
							),
						),
					),
				),
			)
		} else {
			return r0a
		}
	}()
	r0c := func() any {
		if (!(alGet(caps, "has-map") == nil)) {
			return r0b
		} else {
			return xaAppendFast(
				[]any{
					[]any{
						alSym("routine"),
						"rt_w1d_hnode_eq",
						[]any{
							[]any{alSym("hn1"), alSym("val")},
							[]any{alSym("hn2"), alSym("val")},
							[]any{alSym("rem"), alSym("i64")},
							[]any{alSym("slim"), alSym("i64")},
						},
						alSym("->"),
						[]any{alSym("i64")},
						[]any{alSym("attrs"), alSym("noguard")},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("routine"),
						"rt_w1d_hnode_eq_sb",
						[]any{
							[]any{alSym("hn1"), alSym("val")},
							[]any{alSym("hn2"), alSym("val")},
							[]any{alSym("rem"), alSym("i64")},
							[]any{alSym("slim"), alSym("i64")},
						},
						alSym("->"),
						[]any{alSym("i64")},
						[]any{alSym("attrs"), alSym("noguard")},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("routine"),
						"rt_w1d_hnode_no_nan",
						[]any{[]any{alSym("hn"), alSym("val")}},
						alSym("->"),
						[]any{alSym("i64")},
						[]any{alSym("attrs"), alSym("noguard")},
						[]any{alSym("ret"), 1},
					},
				},
				r0b,
			)
		}
	}()
	r0d := func() any {
		if ((!(alGet(caps, "has-f64s") == nil)) || (!(alGet(caps, "has-i64s") == nil))) {
			return r0c
		} else {
			return xaAppendFast(
				[]any{
					[]any{
						alSym("routine"),
						"rt_vec_ref_raw",
						[]any{
							[]any{alSym("col"), alSym("val")},
							[]any{alSym("idx"), alSym("val")},
							[]any{alSym("is_i64"), alSym("i64")},
						},
						alSym("->"),
						[]any{alSym("val")},
						[]any{alSym("attrs"), alSym("noguard")},
						[]any{alSym("call-void"), "rt_err_type"},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("routine"),
						"rt_w1d_eq_cross_struct",
						[]any{
							[]any{alSym("rs"), alSym("val")},
							[]any{alSym("bv"), alSym("val")},
							[]any{alSym("is_i64"), alSym("i64")},
							[]any{alSym("nrem"), alSym("i64")},
							[]any{alSym("slim"), alSym("i64")},
						},
						alSym("->"),
						[]any{alSym("i64")},
						[]any{alSym("attrs"), alSym("noguard")},
						[]any{alSym("ret"), 0},
					},
				},
				r0c,
			)
		}
	}()
	r1a := func() any {
		if alTruthy(hasBig) {
			return r0d
		} else {
			return xaAppendFast(
				xaBeWasmDietNobigFltRoutines(),
				func() any { if alTruthy(ffiFixP) { return xaAppendFast(xaBeWasmDietFfiFixRoutines(), r0d) }; return r0d }(),
			)
		}
	}()
	r1 := func() any { if alTruthy(hasFlt) { return r1a }; return xaAppendFast(xaBeWasmDietNoF64Arith(rtSet), r1a) }()
	r2 := alCons([]any{
		alSym("routine"),
		"rt_f64_parse_fast_raw",
		[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("slen"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_w1n_f64_parse_general", alSym("s"), alSym("slen")},
	}, r1)
	r3 := xaAppendFast(
		xaBeWasmDietFmtNumRoutines(hasBig, compactP),
		xaAppendFast(
			xaBeWasmDietStrbufI64Routines(),
			xaAppendFast(
				xaBeWasmDietCrc32cRoutines(),
				xaAppendFast(
					xaBeWasmDietErrorRoutines(),
					xaAppendFast(xaBeWasmDietSgetRoutines(), xaAppendFast(xaBeWasmDietHasNanRoutines(hasFlt), r2)),
				),
			),
		),
	)
	return alCons(xaBeWasmDietPutRoutine(caps, rtSet), alCons(xaBeWasmDietAtRoutine(caps, rtSet), alCons(xaBeWasmDietStrRoutine(caps, rtSet), alCons(xaBeWasmDietFmtInnerRoutine(caps, rtSet), alCons(xaBeWasmDietErrI64Routine(caps), alCons(xaBeWasmDietKeyCmpAtomRoutine(caps), r3))))))
}

// True when `nm` is a generic arithmetic/formatting dispatcher whose `rt_f64_box` edge only runs if an f64 already exists.
// local
func xaBeWasmGenericF64HubP(nm any) any {
	return xaBeWasmStrCase(
		nm,
		"rt_add2"(
			"rt_sub2",
			"rt_mul2",
			"rt_div2",
			"rt_mod2",
			"rt_w1n_add_slow",
			"rt_w1n_sub_slow",
			"rt_w1n_mul_slow",
			"rt_b_f64_add",
			"rt_b_f64_sub",
			"rt_b_f64_mul",
			"rt_b_f64_div",
			"rt_w1n_f64_add_slow",
			"rt_w1n_f64_sub_slow",
			"rt_w1n_f64_mul_slow",
			"rt_w1n_f64_div_slow",
			"rt_w1d_raws_at",
			"rt_w1d_fmt_inner",
			"rt_f64_box",
			"rt_w1d_f64_box",
			"rt_ffi_box_f64",
			"rt_b_f64_vec_ref",
			"rt_b_f32_vec_ref",
			"rt_vec_ref_raw",
		)(true),
		else_(nil),
	)
}

// True when any non-hub surviving raw routine in `ks` calls `rt_f64_box` or `rt_w1d_f64_box`.
// local
func xaBeWasmRawHasF64ProdP(ks any, bodyM any, td any, bcloTbl any) any {
	if (ks == nil) {
		return nil
	} else {
		nm := alHead(ks)
		bh := func() any { if alTruthy(xaBeWasmGenericF64HubP(nm)) { return nil }; return xaSbGet(nm, bodyM) }()
		refs := func() any { if (bh == nil) { return nil }; return xaAirRtRawScanBody(alTail(bh), td, bcloTbl, nil) }()
		if (alTruthy(xaAirVInListP("rt_f64_box", refs)) || alTruthy(xaAirVInListP("rt_w1d_f64_box", refs))) {
			return true
		} else {
			return xaBeWasmRawHasF64ProdP(alTail(ks), bodyM, td, bcloTbl)
		}
	}
}

// Set capability key `k` in `m` when already set or any runtime producer in `prods` survived in `rt-set`.
// local
func xaBeWasmCapOrRt(m any, k any, prods any, rtSet any) any {
	if ((!(alGet(m, k) == nil)) || alTruthy(xaBeWasmBlkLiveP(prods, rtSet))) {
		return alPut(m, k, true)
	} else {
		return m
	}
}

// Refine closed-world capability flags from raw shaken `visited` + `body-m` before lowering, ensuring
// runtime-constructed BigInts, typed vectors, slices, pids, symbols, arenas, heap, and floats are never missed.
// local
func xaBeWasmRefineCapsRaw(caps0 any, visited any, bodyM any, td any, bcloTbl any) any {
	c1 := xaBeWasmCapOrRt(
		caps0,
		"has-big",
		[]any{
			"rt_alloc_big",
			"rt_w1n_alloc_big_raw",
			"rt_i64_to_val",
			"rt_u64_to_val",
			"rt_w1d_i64_to_val",
			"rt_w1d_u64_to_val",
			"rt_w1d_alloc_big2",
			"rt_w1d_i128_to_val",
			"rt_big_norm",
			"rt_cstr_to_num",
		},
		visited,
	)
	c2 := xaBeWasmCapOrRt(
		c1,
		"has-u8v",
		[]any{
			"rt_b_u8_vec_make",
			"rt_b_u8_vec_from_list",
			"rt_w1d_u8_vec_make_slow",
			"rt_b_f64_vec_mask_filter",
			"rt_b_i32_vec_mask_range",
			"rt_b_sys_fd_read_bytes",
			"rt_b_fd_pread_u8",
			"rt_ffi_read_bytes",
		},
		visited,
	)
	c3 := xaBeWasmCapOrRt(
		c2,
		"has-i32v",
		[]any{
			"rt_b_i32_vec_make",
			"rt_b_i32_vec_from_list",
			"rt_w1d_i32_vec_make_slow",
			"rt_b_f64_vec_filter_sel",
			"rt_b_i32_vec_filter_range",
			"rt_b_i32_vec_filter_sel",
			"rt_b_i32_vec_pack_cond",
			"rt_b_i32_vec_add",
		},
		visited,
	)
	c4 := xaBeWasmCapOrRt(
		c3,
		"has-i64v",
		[]any{
			"rt_b_i64_vec_make",
			"rt_b_i64_vec_from_list",
			"rt_w1d_i64_vec_make_slow",
			"rt_b_i32_vec_hist",
			"rt_b_i64_vec_radix_part8",
			"rt_ffi_read_i64_vec",
		},
		visited,
	)
	c5 := xaBeWasmCapOrRt(
		c4,
		"has-f32v",
		[]any{
			"rt_b_f32_vec_make",
			"rt_b_f32_vec_from_list",
			"rt_w1d_f32_vec_make_slow",
			"rt_b_f32_vec_add",
			"rt_b_f32_vec_scale",
		},
		visited,
	)
	c6 := xaBeWasmCapOrRt(
		c5,
		"has-f64v",
		[]any{
			"rt_b_f64_vec_make",
			"rt_b_f64_vec_from_list",
			"rt_w1d_f64_vec_make_slow",
			"rt_b_f32_vec_dot_batch",
			"rt_b_f32_vec_dot_rows",
			"rt_b_i64_vec_hash_sum",
			"rt_b_i64_vec_radix_part8",
			"rt_ffi_read_f64_vec",
			"rt_b_fd_mmap_read_f64_vec",
		},
		visited,
	)
	c7 := xaBeWasmCapOrRt(c6, "has-slice", []any{"rt_b_slice", "rt_w1d_slice_alloc_slow"}, visited)
	c7b := xaBeWasmCapOrRt(c7, "has-pid", []any{"rt_b_spawn", "rt_b_self", "rt_b_make_pid"}, visited)
	c7c := xaBeWasmCapOrRt(
		c7b,
		"has-ext-bytes",
		[]any{"rt_ext_bytes_from_str", "rt_ext_bytes_slice", "rt_ffi_ext_bytes_wrap"},
		visited,
	)
	c7d := xaBeWasmCapOrRt(
		c7c,
		"has-mut-bytes",
		[]any{
			"rt_mut_bytes_wrap",
			"rt_mut_bytes_len",
			"rt_mut_bytes_u8_at",
			"rt_mut_bytes_u16_at",
			"rt_mut_bytes_u32_at",
			"rt_mut_bytes_u8_set",
			"rt_mut_bytes_u16_set",
			"rt_mut_bytes_u32_set",
			"rt_mut_bytes_copy_from",
			"rt_mut_bytes_resolve",
		},
		visited,
	)
	c8 := xaBeWasmCapOrRt(
		c7d,
		"uses-syms",
		[]any{
			"rt_intern_buf",
			"rt_intern_buf_ptr",
			"rt_b_string_to_symbol",
			"rt_str_range_to_sym",
			"rt_init_syms_wasm",
		},
		visited,
	)
	c9 := xaBeWasmCapOrRt(
		c8,
		"uses-arena",
		[]any{"rt_arena_enter", "rt_arena_exit", "rt_arena_exit_mv", "rt_w2p_wasm_arena_unwind"},
		visited,
	)
	c10 := xaBeWasmCapOrRt(
		c9,
		"uses-heap",
		[]any{
			"rt_alloc",
			"rt_alloc_slow",
			"rt_str_alloc",
			"rt_old_alloc",
			"rt_gc_run",
			"rt_b_cons",
			"rt_b_vec",
			"rt_b_map_from_pairs",
			"rt_intern_buf_ptr",
		},
		visited,
	)
	c11 := func() any { if alTruthy(alGet(c10, "uses-syms")) { return alPut(c10, "uses-heap", true) }; return c10 }()
	hasF64 := alOr(
		(!(alGet(c11, "has-f64") == nil)),
		func() any {
			return alOr(
				(!(alGet(c11, "has-f64v") == nil)),
				func() any {
					return alOr(
						(!(alGet(c11, "has-f32v") == nil)),
						func() any {
							return alAnd(
								((!(alGet(visited, "rt_f64_box") == nil)) || (!(alGet(visited, "rt_w1d_f64_box") == nil))),
								func() any {
									return xaBeWasmRawHasF64ProdP(mapKeys(visited), bodyM, td, bcloTbl)
								},
							)
						},
					)
				},
			)
		},
	)
	if alTruthy(hasF64) {
		return alPut(c11, "has-f64", true)
	} else {
		return c11
	}
}

// Overlay Alien-S routine forms `forms` onto `(list body-m alias-m sigs lbl-m form-m ovr-set)`.
// local
func xaBeWasmOverlayForms(forms any, st any, markOvr any) any {
	if (forms == nil) {
		return st
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			hdr := xaAirRtParseRoutineHdr(f)
			nm := nth(0, hdr)
			ps := nth(1, hdr)
			rs := nth(2, hdr)
			ats := nth(3, hdr)
			bd := nth(4, hdr)
			ar := func() any { if alTruthy(xaAirRtVariadicRtP(nm)) { return -1 }; return xaListLen(ps) }()
			return xaBeWasmOverlayForms(
				alTail(forms),
				[]any{
					xaSbPut(nm, bd, nth(0, st)),
					xaAirRtShakeRegAttrAliases(ats, nm, xaSbPut(nm, nm, nth(1, st))),
					xaSbPut(nm, rs, nth(2, st)),
					xaAirRtRegEntryAliases(ats, ar, xaSbPut(nm, []any{nm, nil, ar}, nth(3, st))),
					alPut(nth(4, st), nm, f),
					func() any { if alTruthy(markOvr) { return alPut(nth(5, st), nm, true) }; return nth(5, st) }(),
				},
				markOvr,
			)
		} else {
			return xaBeWasmOverlayForms(alTail(forms), st, markOvr)
		}
	}
}

// Collect exact Wasm32 runtime roots from user AIR operands `ops` (`const-p` true only for `h.const`).
// local
func xaBeWasmRootOps(ops any, dm any, constP any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		a1 := xaAirVOpArg1(op)
		acc1 := func() any {
			if (alTruthy(constP) && alEq(tg, alSym("imm-sym")) && (!(alEqual(stringDowncase(alStr(a1)), "t")))) {
				return alCons("rt_init_syms_wasm", alCons("rt_intern_buf_ptr", acc))
			} else if (alTruthy(constP) &&
				alEq(tg, alSym("imm-i")) &&
				numberp(a1) &&
				(!f64p(a1)) &&
				(!alTruthy(xaBeA64FixnumFits(a1)))) {
				return alCons("rt_init_bigs_wasm", alCons("rt_cstr_to_num", acc))
			} else if alEq(tg, alSym("imm-data")) {
				e := func() any { if (dm == nil) { return nil }; return alGet(dm, a1) }()
				kd := func() any { if (e == nil) { return "" }; return nth(0, e) }()
				if alEqual(kd, "symbol") {
					return alCons("rt_init_syms_wasm", alCons("rt_intern_buf_ptr", acc))
				} else if alEqual(kd, "bigint") {
					return alCons("rt_init_bigs_wasm", alCons("rt_cstr_to_num", acc))
				} else if (alEqual(kd, "pair") || alEqual(kd, "vec") || alEqual(kd, "map")) {
					return alCons("rt_b_cons", alCons("rt_b_vec", alCons("rt_w2p_alloc_vec_nil", alCons("rt_rem_slot", alCons("rt_b_map_from_pairs", alCons("rt_init_syms_wasm", alCons("rt_intern_buf_ptr", acc)))))))
				} else {
					return acc
				}
			} else {
				return acc
			}
		}()
		return xaBeWasmRootOps(alTail(ops), dm, constP, acc1)
	}
}

// Collect exact Wasm32 runtime roots from user AIR instructions `i..n-1` onto `acc`.
// local
func xaBeWasmRootInsts(insts any, i any, n any, dm any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		a0 := xaBeWasmRootOps(args, dm, alEqual(op, "h.const"), acc)
		a1 := func() any {
			if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
				cn := xaAirVCalleeName(args)
				if (stringp(cn) && alTruthy(stringEqAt(cn, 0, "rt_"))) {
					return alCons(cn, a0)
				} else {
					return a0
				}
			} else if alEqual(op, "l.sym.addr") {
				sn := alStr(xaAirVOpArg1(alHead(args)))
				if alTruthy(stringEqAt(sn, 0, "rt_")) {
					return alCons(sn, a0)
				} else {
					return a0
				}
			} else if alEqual(op, "l.alloc") {
				return alCons("rt_cons_slow", alCons("rt_alloc_slow", alCons("rt_alloc", alCons("rt_gc_run", a0))))
			} else if alEqual(op, "l.alloc.fill") {
				return alCons("rt_alloc_slow", alCons("rt_alloc", alCons("rt_gc_run", alCons("rt_wasm_alloc_fill", alCons("rt_rem_slot", a0)))))
			} else if alEqual(op, "l.store.wb") {
				return alCons("rt_rem_slot", a0)
			} else if alEqual(op, "h.clo.new") {
				if (xaListLen(args) > 1) {
					return alCons("rt_alloc_clo", alCons("rt_rem_slot", alCons("rt_alloc_slow", alCons("rt_gc_run", alCons("rt_err_arity_clo", a0)))))
				} else {
					return alCons("rt_err_arity_clo", a0)
				}
			} else if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
				return alCons("rt_err_notfn", alCons("rt_err_arity_clo", a0))
			} else if (alEqual(op, "l.sdiv") ||
				alEqual(op, "l.udiv") ||
				alEqual(op, "l.srem") ||
				alEqual(op, "l.urem")) {
				return alCons("rt_div_zero", a0)
			} else if (alEqual(op, "h.arena.enter") || alEqual(op, "h.arena.exit")) {
				return alCons("rt_arena_enter", alCons("rt_arena_exit", alCons("rt_arena_exit_mv", alCons("rt_arena_unwind_to_depth", alCons("rt_w2p_wasm_arena_unwind", a0)))))
			} else if alEqual(op, "l.bswap") {
				return alCons("rt_wasm_bswap64", a0)
			} else if alEqual(op, "l.mulh") {
				return alCons("rt_wasm_mulh", a0)
			} else if alEqual(op, "l.umulh") {
				return alCons("rt_wasm_umulh", a0)
			} else if alEqual(op, "l.sys") {
				return alCons(alCat("rt_wasm_sys_", alStr(xaAirVOpArg1(alHead(args)))), a0)
			} else if (alEqual(op, "l.fma") || alEqual(op, "v.fma")) {
				return alCons("rt_fma_soft_f64", alCons("rt_fma_soft_f32", a0))
			} else if (alEqual(op, "l.fmsub") || alEqual(op, "v.fmsub")) {
				return alCons("rt_fmsub_soft_f64", alCons("rt_fmsub_soft_f32", a0))
			} else if (alEqual(op, "l.f16.widen") || alEqual(op, "v.f16.widen")) {
				return alCons("rt_f16_to_f32", a0)
			} else if (alEqual(op, "l.f16.narrow") || alEqual(op, "v.f16.narrow")) {
				return alCons("rt_f32_to_f16", a0)
			} else {
				return a0
			}
		}()
		return xaBeWasmRootInsts(insts, alWrap((i + 1)), n, dm, a1)
	}
}

// Collect exact Wasm32 runtime roots across blocks `bi..nb-1` of a user function (including `unreachable` -> `rt_err_type`).
// local
func xaBeWasmRootBlks(blks any, bi any, nb any, dm any, acc any) any {
	if (bi >= nb) {
		return acc
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		a0 := xaBeWasmRootInsts(insts, 0, xaAirVNinsts(insts), dm, acc)
		tm := xaAirBlkTerm(b)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		a1 := xaBeWasmRootOps(targs, dm, nil, a0)
		rg := func() any { if ((!(tm == nil)) && (!(xaBeWasmRetguard(xaAirTermAttrs(tm)) == nil))) { return alCons("rt_wasm_retguard", alCons("rt_wasm_retguard_state", alCons("rt_err_i64_val", alCons("rt_err_type", a1)))) }; return a1 }()
		a2 := func() any {
			if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u") || alEqual(top, "tailcall.rt")) {
				cn := xaAirVCalleeName(targs)
				if (stringp(cn) && alTruthy(stringEqAt(cn, 0, "rt_"))) {
					return alCons(cn, rg)
				} else {
					return rg
				}
			} else if alEqual(top, "tailcall.clo") {
				return alCons("rt_err_notfn", alCons("rt_err_arity_clo", rg))
			} else if alEqual(top, "trap") {
				k := alStr(xaAirVOpArg1(alHead(targs)))
				return alCons(func() any {
					if alEqual(k, "user") {
						return "rt_b_error"
					} else if alEqual(k, "user_str") {
						return "rt_wasm_error_str"
					} else {
						return xaAirRtTrapLabel(k)
					}
				}(), rg)
			} else if alEqual(top, "unreachable") {
				return alCons("rt_err_type", rg)
			} else {
				return rg
			}
		}()
		return xaBeWasmRootBlks(blks, alWrap((bi + 1)), nb, dm, a2)
	}
}

// Collect exact Wasm32 runtime roots across all user functions `fns`.
// local
func xaBeWasmRootFns(fns any, dm any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaBeWasmRootFns(alTail(fns), dm, xaBeWasmRootBlks(blks, 0, xaAirVNblks(blks), dm, acc))
	}
}

// True when `s` is a built-in Wasm32 backend intrinsic or unconditionally emitted Wasm static data cell (safe on the
// zero-portable fast path without overlaying `xa-be-wasm-rt-diet-overrides-for`).
// local
func xaBeWasmFastBuiltinP(s any) any {
	return (alEqual(s, "rt_wasm_memory_size") ||
		alEqual(s, "rt_wasm_memory_grow") ||
		alEqual(s, "rt_wasm_host_write") ||
		alEqual(s, "rt_wasm_host_read") ||
		alEqual(s, "rt_wasm_host_exit") ||
		alEqual(s, "rt_wasm_clock_ns") ||
		alEqual(s, "rt_wasm_wall_ns") ||
		alEqual(s, "rt_wasm_stack_trap") ||
		alEqual(s, "rt_wasm_oob_trap") ||
		alEqual(s, "rt_wasm_sync_memlim") ||
		alEqual(s, "rt_wasm_host_return") ||
		alEqual(s, "rt_wasm_reset_state") ||
		alEqual(s, "rt_wasm_leaf_cold") ||
		alEqual(s, "rt_wasm_msg_i64ovf") ||
		alEqual(s, "rt_wasm_restore_state") ||
		alEqual(s, "rt_wasm_image_end") ||
		alEqual(s, "rt_wasm_mmap_base") ||
		alEqual(s, "rt_wasm_mm_brk") ||
		alEqual(s, "rt_wasm_mm_free") ||
		alEqual(s, "rt_wasm_ffi_base") ||
		alEqual(s, "rt_wasm_ffi_extent") ||
		alEqual(s, "rt_wasm_ffi_free_head") ||
		alEqual(s, "rt_wasm_ffi_limit") ||
		alEqual(s, "rt_wasm_msg_oob") ||
		alEqual(s, "rt_wasm_msg_stk") ||
		alEqual(s, "rt_wasm_sp_nl") ||
		alEqual(s, "rt_wasm_tail_argv") ||
		alEqual(s, "rt_wasm_scratch_cells") ||
		alEqual(s, "rt_wasm_static_str_t") ||
		alEqual(s, "rt_wasm_static_sym_t") ||
		alEqual(s, "rt_semi_size") ||
		alEqual(s, "rt_hash_seed") ||
		alEqual(s, "rt_val_empty_str") ||
		alEqual(s, "rt_str_empty") ||
		alEqual(s, "rt_val_t") ||
		alEqual(s, "rt_main_stk_limit"))
}

// True when every symbol in `ks` is either in `own-alias` or a built-in Wasm32 intrinsic/static data cell.
// local
func xaBeWasmAllFastOkP(ks any, ownAlias any) any {
	if (ks == nil) {
		return true
	} else {
		s := alHead(ks)
		if (alTruthy(xaSbHasP(s, ownAlias)) || alTruthy(xaBeWasmFastBuiltinP(s))) {
			return xaBeWasmAllFastOkP(alTail(ks), ownAlias)
		} else {
			return nil
		}
	}
}

// Filter routine forms in `forms` to those visited in `vis` and matching `want-ovr` membership in `ovr-set`.
// local
func xaBeWasmPickForms(forms any, vis any, ovrSet any, wantOvr any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			nm := xaAirRtRoutineName(f)
			keep := ((!(alGet(vis, nm) == nil)) && alEq((!(alGet(ovrSet, nm) == nil)), wantOvr))
			return xaBeWasmPickForms(
				alTail(forms),
				vis,
				ovrSet,
				wantOvr,
				func() any { if alTruthy(keep) { return alCons(f, acc) }; return acc }(),
			)
		} else {
			return xaBeWasmPickForms(alTail(forms), vis, ovrSet, wantOvr, acc)
		}
	}
}

// Collect visited own/override forms from `form-m` in deterministic order `names` (deduplicated via `seen`).
// local
func xaBeWasmPickOwn(names any, vis any, formM any, seen any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		if ((alGet(vis, nm) == nil) || (!(alGet(seen, nm) == nil))) {
			return xaBeWasmPickOwn(alTail(names), vis, formM, seen, acc)
		} else {
			f := alGet(formM, nm)
			return xaBeWasmPickOwn(
				alTail(names),
				vis,
				formM,
				alPut(seen, nm, true),
				func() any { if (f == nil) { return acc }; return alCons(f, acc) }(),
			)
		}
	}
}

// True when maps `m1` and `m2` contain the exact same key set (used for monotonic fixpoint convergence).
// local
func xaBeWasmMapEqP(m1 any, m2 any) any {
	return alAnd((alLen(m1) == alLen(m2)), func() any { return xaBeWasmNfAllInP(mapKeys(m1), m2) })
}

// Compute exact raw-shaking roots for one fixpoint iteration given base `roots`, current `caps`, and previous `vis`.
// local
func xaBeWasmRtIterRoots(roots any, caps any, vis any) any {
	w0 := func() any { if alTruthy(alGet(caps, "uses-heap")) { return xaAppendFast([]any{"rt_gc_run", "rt_alloc_slow", "rt_rem_slot", "rt_wasm_alloc_fill"}, roots) }; return roots }()
	w1 := func() any { if alTruthy(alGet(caps, "uses-arena")) { return xaAppendFast([]any{"rt_arena_unwind_to_depth", "rt_w2p_wasm_arena_unwind"}, w0) }; return w0 }()
	w2 := func() any { if alTruthy(alGet(caps, "uses-syms")) { return alCons("rt_init_syms_wasm", alCons("rt_intern_buf_ptr", w1)) }; return w1 }()
	w3 := func() any { if alTruthy(alGet(caps, "has-big")) { return alCons("rt_init_bigs_wasm", alCons("rt_cstr_to_num", w2)) }; return w2 }()
	w4 := func() any { if ((!(vis == nil)) && alTruthy(alGet(vis, "rt_call_clo"))) { return alCons("rt_err_notfn", w3) }; return w3 }()
	if ((!(vis == nil)) && alTruthy(alGet(vis, "rt_call_clo_vec"))) {
		return alCons("rt_err_notfn", alCons("rt_err_not_vec", alCons("rt_prim_oob", w4)))
	} else {
		return w4
	}
}

// True when S-expr `x` is a strippable ext-bytes (`sub`/`kind` 64, `code` 22) or mut-bytes (`sub`/`kind` 96, `code` 23)
// atomic equality test under `(strip-eb strip-mb)`.
// local
func xaBeWasmEbAtomTestP(x any, stripEb any, stripMb any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				alEq(alHead(x), alSym("==")),
				func() any {
					return alAnd(
						pairp(alTail(x)),
						func() any {
							return alAnd(
								pairp(alTail(alTail(x))),
								func() any {
									return alAnd(
										(alTail(alTail(alTail(x))) == nil),
										func() any {
											return alOr(
												alAnd(
													stripEb,
													func() any {
														return (((alEq(nth(1, x), alSym("sub")) || alEq(nth(1, x), alSym("kind"))) && alEqual(nth(2, x), 64)) ||
															(alEq(nth(1, x), alSym("code")) && alEqual(nth(2, x), 22)))
													},
												),
												func() any {
													return alAnd(
														stripMb,
														func() any {
															return (((alEq(nth(1, x), alSym("sub")) || alEq(nth(1, x), alSym("kind"))) && alEqual(nth(2, x), 96)) ||
																(alEq(nth(1, x), alSym("code")) && alEqual(nth(2, x), 23)))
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

// True when every element of `xs` satisfies `xa-be-wasm-eb-atom-test-p`.
// local
func xaBeWasmEbAllAtomsP(xs any, stripEb any, stripMb any) any {
	if (xs == nil) {
		return true
	} else if (!(alTruthy(xaBeWasmEbAtomTestP(alHead(xs), stripEb, stripMb)))) {
		return nil
	} else {
		return xaBeWasmEbAllAtomsP(alTail(xs), stripEb, stripMb)
	}
}

// True when S-expr `x` is a strippable test (single equality or `(or ...)` whose arms are all strippable).
// local
func xaBeWasmEbTestP(x any, stripEb any, stripMb any) any {
	return alOr(
		xaBeWasmEbAtomTestP(x, stripEb, stripMb),
		func() any {
			return alAnd(
				pairp(x),
				func() any {
					return alAnd(
						alEq(alHead(x), alSym("or")),
						func() any {
							return alAnd(pairp(alTail(x)), func() any { return xaBeWasmEbAllAtomsP(alTail(x), stripEb, stripMb) })
						},
					)
				},
			)
		},
	)
}

// Strip unreachable ext-bytes/mut-bytes arms and revert ext-bytes GC bitmasks in one Alien-S expression.
// Uses explicit continuation stack so Stage-0 compliance holds (zero non-tail direct self-recursion).
// local
func xaBeWasmStripEbExpr(expr any, stripEb any, stripMb any) any {
	return xaBeWasmStripEbStep(expr, stripEb, stripMb, nil)
}

// Continuation trampoline for `xa-be-wasm-strip-eb-expr`.
// local
func xaBeWasmStripEbStep(x any, stripEb any, stripMb any, k any) any {
	if (alTruthy(stripEb) && alEqual(x, 38306088)) {
		return xaBeWasmStripEbCont(38305832, stripEb, stripMb, k)
	} else if (alTruthy(stripEb) && alEqual(x, 577282360)) {
		return xaBeWasmStripEbCont(577282104, stripEb, stripMb, k)
	} else if (alTruthy(stripEb) && alEqual(x, 577282362)) {
		return xaBeWasmStripEbCont(577282106, stripEb, stripMb, k)
	} else if (!pairp(x)) {
		return xaBeWasmStripEbCont(x, stripEb, stripMb, k)
	} else if (alEq(alHead(x), alSym("if")) &&
		pairp(alTail(x)) &&
		alTruthy(xaBeWasmEbTestP(nth(1, x), stripEb, stripMb)) &&
		(alTail(alTail(alTail(x))) == nil)) {
		return xaBeWasmStripEbCont([]any{alSym("progn")}, stripEb, stripMb, k)
	} else {
		return xaBeWasmStripEbList(x, nil, alEq(alHead(x), alSym("or")), stripEb, stripMb, k)
	}
}

// Strip elements of list `xs`, dropping strippable tests from `(or ...)` forms and unwrapping 1-arm `(or a)`.
// local
func xaBeWasmStripEbList(xs any, acc any, orP any, stripEb any, stripMb any, k any) any {
	if (xs == nil) {
		res := reverse(acc)
		v := func() any { if (alTruthy(orP) && pairp(res) && pairp(alTail(res)) && (alTail(alTail(res)) == nil)) { return alHead(alTail(res)) }; return res }()
		return xaBeWasmStripEbCont(v, stripEb, stripMb, k)
	} else if (alTruthy(orP) && alTruthy(xaBeWasmEbTestP(alHead(xs), stripEb, stripMb))) {
		return xaBeWasmStripEbList(alTail(xs), acc, orP, stripEb, stripMb, k)
	} else {
		return xaBeWasmStripEbStep(alHead(xs), stripEb, stripMb, alCons([]any{acc, alTail(xs), orP}, k))
	}
}

// Apply one continuation frame of `xa-be-wasm-strip-eb-step`.
// local
func xaBeWasmStripEbCont(v any, stripEb any, stripMb any, k any) any {
	if (k == nil) {
		return v
	} else {
		fr := alHead(k)
		return xaBeWasmStripEbList(nth(1, fr), alCons(v, nth(0, fr)), nth(2, fr), stripEb, stripMb, alTail(k))
	}
}

// Shared routine names stripped of ext-bytes/mut-bytes arms when those types are absent.
// local
func xaBeWasmEbNames() any {
	return []any{
		"rt_type_name",
		"rt_w1d_hash_d",
		"rt_wasm_retguard",
		"rt_gc_scan_obj",
		"rt_w1s_gc_scan_major_loop",
		"rt_w1s_gc_scan_minor_loop",
		"rt_w1s_arena_evac_val",
		"rt_w1s_evac_slots",
		"rt_w1s_remset_ptr_obj_p",
		"rt_w1s_gc_scan_obj_2gen",
		"rt_w1s_gc_scan_obj_minor",
	}
}

// Collect routine forms matching `xa-be-wasm-eb-names` into a name -> form map for zero-bloat Wasm32 pruning.
// local
func xaBeWasmEbCollectForms(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		return xaBeWasmEbCollectForms(
			alTail(forms),
			func() any {
				if (pairp(f) &&
					alEqual(xaAirRtKwStr(alHead(f)), "routine") &&
					pairp(alTail(f)) &&
					stringp(nth(1, f)) &&
					alTruthy(xaTgtImplHasP(xaBeWasmEbNames(), nth(1, f)))) {
					return alPut(acc, nth(1, f), f)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Produce stripped Wasm32 overrides for shared routines containing kind-64/96 / code-22/23 arms when absent.
// local
func xaBeWasmEbZeroBloatOverrides(caps any, ebFmap any, stBase any) any {
	stripEb := (!(alTruthy(alGet(caps, "has-ext-bytes"))))
	stripMb := (!(alTruthy(alGet(caps, "has-mut-bytes"))))
	if ((!alTruthy(stripEb)) && (!alTruthy(stripMb))) {
		return nil
	} else {
		return xaBeWasmEbZbLoop(xaBeWasmEbNames(), ebFmap, nth(4, stBase), stripEb, stripMb, nil)
	}
}

// Lookup and strip each named routine in `nms` from `ovrmap` (preferred) or `base-fmap`, prepending to `acc`.
// local
func xaBeWasmEbZbLoop(nms any, baseFmap any, ovrmap any, stripEb any, stripMb any, acc any) any {
	if (nms == nil) {
		return acc
	} else {
		nm := alHead(nms)
		f0 := alGet(ovrmap, nm)
		f := func() any { if (f0 == nil) { return alGet(baseFmap, nm) }; return f0 }()
		return xaBeWasmEbZbLoop(
			alTail(nms),
			baseFmap,
			ovrmap,
			stripEb,
			stripMb,
			func() any { if (f == nil) { return acc }; return alCons(xaBeWasmStripEbExpr(f, stripEb, stripMb), acc) }(),
		)
	}
}

// Run monotonic capability-refinement and raw runtime shaking to a genuine fixpoint (fails closed if `rem` exhausts).
// local
func xaBeWasmRtFixpoint(rem any, caps any, vis any, st0 any, rtFullSet any, ownBase any, baseRoots any, td any, bcloTbl any, compactP any, ebFmap any, ffiFixP any, mcuP any) any {
	ovrs0 := xaAppendFast(
		ownBase,
		xaAppendFast(
			xaBeWasmRtOverrideRoutines(),
			xaAppendFast(
				xaBeWasmBulkRtOverrides(),
				xaAppendFast(
					xaBeWasmR5PngOverrides(),
					xaBeWasmRtDietOverridesFor(caps, rtFullSet, compactP, ffiFixP, mcuP),
				),
			),
		),
	)
	stPre := xaBeWasmOverlayForms(ovrs0, st0, true)
	zb := xaBeWasmEbZeroBloatOverrides(caps, ebFmap, stPre)
	st := func() any { if (zb == nil) { return stPre }; return xaBeWasmOverlayForms(zb, stPre, true) }()
	w := xaBeWasmRtIterRoots(baseRoots, caps, vis)
	visNext := xaAirRtRawWorklistIndexed(w, map[any]any{}, nth(1, st), nth(0, st), td, bcloTbl, nil)
	capsNext := xaBeWasmRefineCapsRaw(caps, visNext, nth(0, st), td, bcloTbl)
	if ((!(vis == nil)) &&
		alTruthy(xaBeWasmMapEqP(caps, capsNext)) &&
		alTruthy(xaBeWasmMapEqP(vis, visNext))) {
		return []any{capsNext, visNext, st}
	} else if (rem <= 1) {
		panic("xa-be-wasm: runtime capability/shaking fixpoint did not converge")
	} else {
		return xaBeWasmRtFixpoint(
			alWrap((rem - 1)),
			capsNext,
			visNext,
			st0,
			rtFullSet,
			ownBase,
			baseRoots,
			td,
			bcloTbl,
			compactP,
			ebFmap,
			ffiFixP,
			mcuP,
		)
	}
}

// Collect exact `rt_ffi_*` param marshalers for export-c parameter list `ps`.
// local
func xaBeWasmExpProots(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaBeWasmExpProots(
			alTail(ps),
			xaBeWasmStrCase(
				alStr(alTail(alHead(ps))),
				("i64"("int", "i32"))(alCons("rt_ffi_i64_to_val", acc)),
				("u64"("u32", "c-ptr"))(alCons("rt_ffi_u64_to_val", acc)),
				"bool"(alCons("rt_ffi_bool_to_val", acc)),
				"f64"("f32")(alCons("rt_ffi_box_f64", acc)),
				"c-str"(alCons("rt_ffi_cstr_to_val", acc)),
				"c-bytes"(alCons("rt_ffi_cbytes_to_val", acc)),
				"c-mut-bytes"(alCons("rt_ffi_cmutbytes_to_val", acc)),
				else_(acc),
			),
		)
	}
}

// Collect exact `rt_ffi_*` param and return marshalers required across all export-c descriptors `exps`.
// local
func xaBeWasmExpRoots(exps any, acc any) any {
	if (exps == nil) {
		return acc
	} else {
		d := alHead(exps)
		a0 := xaBeWasmExpProots(xaFfiExpParams(d), acc)
		return xaBeWasmExpRoots(
			alTail(exps),
			xaBeWasmStrCase(
				alStr(xaFfiExpRet(d)),
				"i64"("int")(alCons("rt_ffi_val_to_i64", a0)),
				"u64"(alCons("rt_ffi_val_to_u64", a0)),
				"i32"(alCons("rt_ffi_val_to_i32", a0)),
				"u32"("c-ptr")(alCons("rt_ffi_val_to_u32", a0)),
				"bool"(alCons("rt_ffi_val_to_bool", a0)),
				"f64"(alCons("rt_ffi_val_to_f64", a0)),
				"f32"(alCons("rt_ffi_val_to_f32", a0)),
				else_(a0),
			),
		)
	}
}

// Scan instructions `i..n-1` of an entry guard block, recording `rt_wasm_chk_i64` vars until the first non-guard op.
// local
func xaBeWasmFnFixInsts(insts any, i any, n any, ok any) any {
	if (i >= n) {
		return alCons(true, ok)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call.rt") &&
			alEqual(xaAirVCalleeName(args), "rt_wasm_chk_i64") &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
			return xaBeWasmFnFixInsts(insts, alWrap((i + 1)), n, alPut(ok, xaAirVOpArg1(nth(1, args)), true))
		} else if (alEqual(op, "l.val.bits") ||
			alEqual(op, "l.and") ||
			alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "h.const") ||
			alEqual(op, "h.refine")) {
			return xaBeWasmFnFixInsts(insts, alWrap((i + 1)), n, ok)
		} else {
			return alCons(nil, ok)
		}
	}
}

// Walk entry fixnum-guard blocks of `fn` (supporting both outlined `rt_wasm_chk_i64` and raw `br` -> `trap i64` diamonds).
// local
func xaBeWasmFnFixWalk(blks any, bidx any, bi any, rem any, ok any) any {
	if ((bi == nil) || (rem <= 0)) {
		return ok
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		ni := xaAirVNinsts(insts)
		sr := xaBeWasmFnFixInsts(insts, 0, ni, ok)
		ok1 := alTail(sr)
		tm := xaAirBlkTerm(b)
		if ((alHead(sr) == nil) || (tm == nil)) {
			return ok1
		} else {
			top := alStr(xaAirTermOp(tm))
			ta := xaAirTermArgs(tm)
			if (alEqual(top, "jump") &&
				pairp(ta) &&
				alEq(alHead(alHead(ta)), alSym("blk-ref")) &&
				(nth(2, alHead(ta)) == nil)) {
				return xaBeWasmFnFixWalk(blks, bidx, alGet(bidx, nth(1, alHead(ta))), alWrap((rem - 1)), ok1)
			} else if (alEqual(top, "br") &&
				(xaListLen(ta) >= 3) &&
				alEq(xaAirVOpTag(alHead(ta)), alSym("var")) &&
				alEq(alHead(nth(1, ta)), alSym("blk-ref")) &&
				(nth(2, nth(1, ta)) == nil) &&
				alEq(alHead(nth(2, ta)), alSym("blk-ref")) &&
				(nth(2, nth(2, ta)) == nil)) {
				gv := xaBeWasmBlkTag0Var(
					insts,
					0,
					ni,
					xaAirVOpArg1(alHead(ta)),
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				if (gv == nil) {
					return ok1
				} else {
					okBn := nth(1, func() any { if alTruthy(alTail(gv)) { return nth(1, ta) }; return nth(2, ta) }())
					trBi := alGet(bidx, nth(1, func() any { if alTruthy(alTail(gv)) { return nth(2, ta) }; return nth(1, ta) }()))
					tb := func() any { if (trBi == nil) { return nil }; return xaAirVBlkAt(blks, trBi) }()
					ttm := func() any { if (tb == nil) { return nil }; return xaAirBlkTerm(tb) }()
					tta := func() any { if (ttm == nil) { return nil }; return xaAirTermArgs(ttm) }()
					if ((!(tb == nil)) &&
						(xaAirVNinsts(xaAirBlkInsts(tb)) == 0) &&
						(!(ttm == nil)) &&
						alEqual(alStr(xaAirTermOp(ttm)), "trap") &&
						(xaListLen(tta) == 2) &&
						alEqual(alStr(xaAirVOpArg1(alHead(tta))), "i64") &&
						alEq(xaAirVOpTag(nth(1, tta)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(1, tta)), alHead(gv))) {
						return xaBeWasmFnFixWalk(
							blks,
							bidx,
							alGet(bidx, okBn),
							alWrap((rem - 1)),
							alPut(ok1, alHead(gv), true),
						)
					} else {
						return ok1
					}
				}
			} else {
				return ok1
			}
		}
	}
}

// Verify every export-c parameter in `eps` fits in fixnum/imm or is entry-guarded as `i64` in `ok`.
// local
func xaBeWasmExpPfixP(eps any, fps any, ok any) any {
	if (eps == nil) {
		return true
	} else if (fps == nil) {
		return nil
	} else {
		ty := alStr(alTail(alHead(eps)))
		pn := xaAirVParamName(alHead(fps))
		if (alEqual(ty, "i32") || alEqual(ty, "u32") || alEqual(ty, "c-ptr") || alEqual(ty, "bool")) {
			return xaBeWasmExpPfixP(alTail(eps), alTail(fps), ok)
		} else if ((alEqual(ty, "i64") || alEqual(ty, "int") || alEqual(ty, "u64")) && (!(alGet(ok, pn) == nil))) {
			return xaBeWasmExpPfixP(alTail(eps), alTail(fps), ok)
		} else {
			return nil
		}
	}
}

// True when every export in `exps` has zero heap-allocating params and entry-guards all 64-bit integer params as `i64`.
// local
func xaBeWasmExpsFixP(exps any, fns any) any {
	if (exps == nil) {
		return true
	} else {
		d := alHead(exps)
		fn := xaBeWasmFindFn(alStr(xaFfiExpAlienFn(d)), fns)
		if ((fn == nil) || (xaAirVNblks(xaAirFnBlocks(fn)) <= 0)) {
			return nil
		} else {
			blks := xaAirFnBlocks(fn)
			ep := xaAirBlkParams(xaAirVBlkAt(blks, 0))
			fps := func() any { if (ep == nil) { return xaAirFnParams(fn) }; return ep }()
			ok := xaBeWasmFnFixWalk(blks, xaAirFnBlkidx(fn), 0, 32, map[any]any{})
			if alTruthy(xaBeWasmExpPfixP(xaFfiExpParams(d), fps, ok)) {
				return xaBeWasmExpsFixP(alTail(exps), fns)
			} else {
				return nil
			}
		}
	}
}

// Find AIR-L function named `nm` in list `fns`, or nil.
func xaBeWasmFindFn(nm any, fns any) any {
	if (fns == nil) {
		return nil
	} else if alEqual(alStr(xaAirFnName(alHead(fns))), nm) {
		return alHead(fns)
	} else {
		return xaBeWasmFindFn(nm, alTail(fns))
	}
}

// Build and tree-shake the Wasm runtime with optional MCU zero-pointer-FFI shaking (`allow-mcu`).
func xaBeWasmBuildRtMode(td any, lmod any, cmod any, dm any, bcloFlbls any, bcloRefs0 any, exps any, exts any, caps0 any, libP any, allowMcu any) any {
	bcloTbl := xaAirRtBcloTable()
	ufns := xaAirModFuncs(lmod)
	ffiFixP := alAnd(pairp(exps), func() any { return xaBeWasmExpsFixP(exps, ufns) })
	capsIn := func() any { if alTruthy(ffiFixP) { return xaBeWasmAnalyzeCaps(lmod, dm, nil, exts, bcloFlbls) }; return caps0 }()
	mcuP := alAnd(
		allowMcu,
		func() any {
			return xaBeWasmMcuCandP(td, libP, capsIn, exps, exts, bcloFlbls, ufns)
		},
	)
	seedRt := func() any { if alTruthy(mcuP) { return []any{"rt_init_main_tc"} }; return []any{"rt_init_main_tc", "rt_wasm_ffi_alloc", "rt_wasm_ffi_free"} }()
	r0 := xaBeWasmRootFns(ufns, dm, xaAppendFast(bcloFlbls, seedRt))
	r1 := func() any { if pairp(bcloFlbls) { return alCons("rt_err_arity_clo", r0) }; return r0 }()
	r2 := func() any { if pairp(exps) { return xaBeWasmExpRoots(exps, r1) }; return r1 }()
	r3a := func() any { if (pairp(exts) || alTruthy(alGet(capsIn, "uses-ffi-cleanup"))) { return alCons("rt_ffi_cleanup_unwind", r2) }; return r2 }()
	r3 := func() any {
		if (alTruthy(xaTgtImplHasP(r0, "rt_ffi_handle_take")) ||
			alTruthy(xaTgtImplHasP(r0, "rt_ffi_handle_new"))) {
			return alCons("rt_ffi_handle_poison_busy", r3a)
		} else {
			return r3a
		}
	}()
	r4 := func() any {
		if alTruthy(alGet(capsIn, "uses-arena")) {
			return xaAppendFast(
				[]any{
					"rt_arena_unwind_to_depth",
					"rt_w2p_wasm_arena_unwind",
					"rt_arena_enter",
					"rt_arena_exit",
					"rt_arena_exit_mv",
				},
				r3,
			)
		} else {
			return r3
		}
	}()
	r5 := func() any { if alTruthy(alGet(capsIn, "uses-syms")) { return alCons("rt_init_syms_wasm", alCons("rt_intern_buf_ptr", r4)) }; return r4 }()
	r6 := func() any { if alTruthy(alGet(capsIn, "has-big")) { return alCons("rt_init_bigs_wasm", alCons("rt_cstr_to_num", r5)) }; return r5 }()
	ownBase := xaAppendFast(
		xaBeWasmRtSysRoutines(),
		xaAppendFast(xaBeWasmRtHelperRoutines(), xaBeWasmRtFfiRoutines()),
	)
	fastTry := ((alGet(capsIn, "uses-heap") == nil) &&
		(alGet(capsIn, "uses-syms") == nil) &&
		(alGet(capsIn, "uses-arena") == nil) &&
		(alGet(capsIn, "uses-ffi-cleanup") == nil) &&
		(exps == nil) &&
		(exts == nil) &&
		(bcloFlbls == nil))
	fastForms := func() any {
		if alTruthy(fastTry) {
			return alCons(xaBeWasmDietInitTcRoutine(nil, nil, nil), alCons([]any{
				alSym("routine"),
				"rt_restore_heap_regs",
				nil,
				alSym("->"),
				nil,
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret")},
			}, alCons([]any{
				alSym("routine"),
				"rt_sb_stack_err",
				nil,
				alSym("->"),
				nil,
				[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
				[]any{alSym("call-void"), "rt_wasm_stack_trap"},
				[]any{alSym("ret")},
			}, ownBase)))
		} else {
			return nil
		}
	}()
	fst := func() any {
		if alTruthy(fastTry) {
			return xaBeWasmOverlayForms(
				fastForms,
				[]any{
					map[any]any{},
					map[any]any{},
					xaBeWasmIntrinsicSigs(xaAirRtDefaultSigs()),
					map[any]any{},
					map[any]any{},
					map[any]any{},
				},
				true,
			)
		} else {
			return nil
		}
	}()
	fvis := func() any { if alTruthy(fastTry) { return xaAirRtRawWorklistIndexed(r6, map[any]any{}, nth(1, fst), nth(0, fst), td, bcloTbl, nil) }; return nil }()
	if (alTruthy(fastTry) && alTruthy(xaBeWasmAllFastOkP(mapKeys(fvis), nth(1, fst)))) {
		ofrms := xaBeWasmPickOwn(mapKeys(nth(5, fst)), fvis, nth(4, fst), map[any]any{}, nil)
		ofns := xaAirRtLowerRoutines(ofrms, td, nth(2, fst))
		return []any{nil, ofns, map[any]any{}, map[any]any{}, nil, capsIn, bcloRefs0, nil}
	} else {
		return xaBeWasmBuildRtGeneral(td, cmod, r6, ownBase, bcloRefs0, bcloTbl, capsIn, ffiFixP, mcuP)
	}
}

// General single-pass Wasm32 runtime builder when at least one portable runtime routine is reachable.
// local
func xaBeWasmBuildRtGeneral(td any, cmod any, roots any, ownBase any, bcloRefs0 any, bcloTbl any, caps0 any, ffiFixP any, mcuP any) any {
	wo := nth(8, td)
	compactP := ((!(wo == nil)) && (!(alGet(wo, "compact") == nil)))
	forms := xaAirRtFullMergedFormsFor(td)
	maps := xaAirRtRawBuildMapsAndLbls(
		forms,
		map[any]any{},
		map[any]any{},
		xaBeWasmIntrinsicSigs(xaAirRtDefaultSigs()),
		nil,
		map[any]any{},
	)
	st0 := []any{nth(0, maps), nth(1, maps), nth(2, maps), nth(4, maps), map[any]any{}, map[any]any{}}
	rtFullSet := nth(0, maps)
	sysRoots := []any{
		"rt_sb_stack_err",
		"rt_wasm_sys_mmap",
		"rt_wasm_sys_munmap",
		"rt_wasm_sys_write",
		"rt_wasm_sys_read",
		"rt_wasm_sys_exit_group",
		"rt_wasm_sys_exit",
		"rt_wasm_sys_clock_gettime",
		"rt_wasm_bswap64",
		"rt_wasm_umulh",
		"rt_wasm_mulh",
	}
	baseRoots := xaAppendFast(sysRoots, roots)
	ebFmap := xaBeWasmEbCollectForms(forms, map[any]any{})
	fp := xaBeWasmRtFixpoint(
		16,
		caps0,
		nil,
		st0,
		rtFullSet,
		ownBase,
		baseRoots,
		td,
		bcloTbl,
		compactP,
		ebFmap,
		ffiFixP,
		mcuP,
	)
	caps := nth(0, fp)
	vis := nth(1, fp)
	st := nth(2, fp)
	dr := xaAirRtSplitModItems(forms, nil, nil)
	rtModData := xaAirRtRawLiveData(alHead(dr), vis, nil)
	rfnsRaw := xaBeWasmPickForms(alTail(dr), vis, nth(5, st), nil, nil)
	ownRaw := xaBeWasmPickOwn(mapKeys(nth(5, st)), vis, nth(4, st), map[any]any{}, nil)
	rfns := xaAirRtLowerRoutines(rfnsRaw, td, nth(2, st))
	ownFns := xaAirRtLowerRoutines(ownRaw, td, nth(2, st))
	rtMod := xaAirMkMod("xa_rt_full", rtModData, xaAppendFast(rfns, ownFns), []any{"privileged"})
	bcloRefs1 := xaAirM4bMergeBclos(bcloRefs0, xaAirRtCollectBcloRefs(rtMod, cmod))
	rtDm := xaAirBuildDataMapLoop(rtModData, map[any]any{})
	rtLblMap := xaAirRtAddTrampLbls(nth(3, st))
	return []any{rfns, ownFns, rtDm, rtLblMap, rtModData, caps, bcloRefs1, mcuP}
}

// Return the first missing runtime dependency name for stub `nm` in `mc`, or nil when all required helpers exist.
func xaBeWasmStubMissingDep(nm any, mc any) any {
	return xaBeWasmStrCase(
		nm,
		"rt_gc_entry"(func() any { if (xaBeWasmFnInfo("rt_gc_run", mc) == nil) { return "rt_gc_run" }; return nil }()),
		"rt_call_clo"(func() any { if (xaBeWasmFnInfo("rt_err_notfn", mc) == nil) { return "rt_err_notfn" }; return nil }()),
		"rt_call_clo_vec"(
			func() any {
				if (xaBeWasmFnInfo("rt_err_notfn", mc) == nil) {
					return "rt_err_notfn"
				} else if (xaBeWasmFnInfo("rt_err_not_vec", mc) == nil) {
					return "rt_err_not_vec"
				} else if (xaBeWasmFnInfo("rt_prim_oob", mc) == nil) {
					return "rt_prim_oob"
				} else {
					return nil
				}
			}(),
		),
		"__wasm_alloc_hdr"(func() any { if (xaBeWasmFnInfo("rt_alloc_slow", mc) == nil) { return "rt_alloc_slow" }; return nil }()),
		("__wasm_sdiv"("__wasm_udiv", "__wasm_srem", "__wasm_urem"))(func() any { if (xaBeWasmFnInfo("rt_div_zero", mc) == nil) { return "rt_div_zero" }; return nil }()),
		else_(nil),
	)
}

// Fail closed at build time if any reachable stub in `live-seen` is missing a required runtime dependency.
func xaBeWasmVerifyLiveStubs(specs any, liveSeen any, mc any) any {
	if (specs == nil) {
		return true
	} else {
		nm := nth(0, alHead(specs))
		idx := xaBeWasmFidx(nm, mc)
		dep := func() any { if (alGet(liveSeen, idx) == nil) { return nil }; return xaBeWasmStubMissingDep(nm, mc) }()
		if (!(dep == nil)) {
			panic(alCat("xa-be-wasm: reachable stub ", nm, " missing required runtime helper ", dep))
		} else {
			return xaBeWasmVerifyLiveStubs(alTail(specs), liveSeen, mc)
		}
	}
}

// True when runtime builtin `nm` always returns a tagged string (tag 2).
// local
func xaBeWasmStrRtP(nm any) any {
	return xaBeWasmStrCase(
		nm,
		"rt_b_str"(
			"rt_str_append2",
			"rt_b_string_append",
			"rt_b_string_join",
			"rt_b_substring",
			"rt_b_string_downcase",
			"rt_b_symbol_to_string",
			"rt_b_number_to_string",
			"rt_b_format_sexp",
			"rt_b_f64_to_str",
			"rt_b_slice_to_string",
			"rt_b_strbuf_to_str",
			"rt_b_bytes_concat",
			"rt_b_read_file",
			"rt_b_mmap_file",
			"rt_wasm_print_str_fd",
		)(true),
		else_(nil),
	)
}

// True when `fn` mentions any `rt_b_print`, `rt_b_print_err`, `rt_b_str`, or single-arg `trap user`.
// local
func xaBeWasmFnHasPsP(blks any, bi any, nb any) any {
	if (bi >= nb) {
		return nil
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tn := func() any { if alEqual(top, "tailcall.rt") { return xaAirVCalleeName(targs) }; return nil }()
		isUerr := (alEqual(top, "trap") &&
			(xaListLen(targs) == 2) &&
			alEqual(alStr(xaAirVOpArg1(alHead(targs))), "user"))
		if (alEqual(tn, "rt_b_print") ||
			alEqual(tn, "rt_b_print_err") ||
			alEqual(tn, "rt_b_str") ||
			alTruthy(isUerr) ||
			alTruthy(xaBeWasmInstsHasPsP(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b))))) {
			return true
		} else {
			return xaBeWasmFnHasPsP(blks, alWrap((bi + 1)), nb)
		}
	}
}

// Helper for `xa-be-wasm-fn-has-ps-p` over block instructions `i..n-1`.
// local
func xaBeWasmInstsHasPsP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		cn := func() any { if alEqual(alStr(xaAirInstOp(ins)), "call.rt") { return xaAirVCalleeName(xaAirInstArgs(ins)) }; return nil }()
		if (alEqual(cn, "rt_b_print") || alEqual(cn, "rt_b_print_err") || alEqual(cn, "rt_b_str")) {
			return true
		} else {
			return xaBeWasmInstsHasPsP(insts, alWrap((i + 1)), n)
		}
	}
}

// Collect direct string-typed and fixnum-typed SSA defs across instructions `i..n-1` into `(cons sm fm)`.
// local
func xaBeWasmSfInsts(insts any, i any, n any, dm any, sm any, fm any) any {
	if (i >= n) {
		return alCons(sm, fm)
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		if ((ds == nil) || pairp(alTail(ds))) {
			return xaBeWasmSfInsts(insts, alWrap((i + 1)), n, dm, sm, fm)
		} else {
			dn := xaAirVDstName(alHead(ds))
			op := alStr(xaAirInstOp(ins))
			args := xaAirInstArgs(ins)
			fk := xaAirH2lExtractFactKind(xaAirInstFacts(ins))
			isS := alOr(
				alEqual(fk, "string"),
				func() any {
					return alOr(
						alAnd(
							alEqual(op, "h.const"),
							func() any {
								return alAnd(
									pairp(args),
									func() any {
										return alOr(
											alEq(xaAirVOpTag(alHead(args)), alSym("imm-str")),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")),
													func() any {
														return func() any {
															e := func() any { if (dm == nil) { return nil }; return alGet(dm, xaAirVOpArg1(alHead(args))) }()
															return (pairp(e) && alEqual(nth(0, e), "string"))
														}()
													},
												)
											},
										)
									},
								)
							},
						),
						func() any {
							return alOr(
								(alEqual(op, "l.tag") &&
									pairp(alTail(args)) &&
									alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
									alEqual(xaAirVOpArg1(nth(1, args)), 2)),
								func() any {
									return alAnd(alEqual(op, "call.rt"), func() any { return xaBeWasmStrRtP(xaAirVCalleeName(args)) })
								},
							)
						},
					)
				},
			)
			isF := alOr(
				alEqual(fk, "fix"),
				func() any {
					return alOr(
						alEqual(op, "l.fix.word"),
						func() any {
							return alAnd(
								alEqual(op, "h.const"),
								func() any {
									return alAnd(
										pairp(args),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")),
												func() any {
													return alAnd(
														numberp(xaAirVOpArg1(alHead(args))),
														func() any {
															return alAnd(
																(!f64p(xaAirVOpArg1(alHead(args)))),
																func() any {
																	return xaBeA64FixnumFits(xaAirVOpArg1(alHead(args)))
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
			return xaBeWasmSfInsts(
				insts,
				alWrap((i + 1)),
				n,
				dm,
				func() any { if alTruthy(isS) { return alPut(sm, dn, true) }; return sm }(),
				func() any { if alTruthy(isF) { return alPut(fm, dn, true) }; return fm }(),
			)
		}
	}
}

// Collect `(blk-ref name args)` nodes from an operand worklist `stk` onto `acc` (100% tail-recursive).
// local
func xaBeWasmCollectBrefs(stk any, acc any) any {
	if (!pairp(stk)) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaBeWasmCollectBrefs(rem, acc)
		} else if alEq(alHead(x), alSym("blk-ref")) {
			return xaBeWasmCollectBrefs(rem, alCons(x, acc))
		} else if alEq(alHead(x), alSym("var")) {
			return xaBeWasmCollectBrefs(rem, acc)
		} else if symbolp(alHead(x)) {
			return xaBeWasmCollectBrefs(alCons(alTail(x), rem), acc)
		} else {
			return xaBeWasmCollectBrefs(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		}
	}
}

// Collect `(blk-ref ...)` nodes from block instructions `i..n-1` (covers `h.catch.enter` handler edges).
// local
func xaBeWasmInstBrefs(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := xaAirVInstAt(insts, i)
		return xaBeWasmInstBrefs(insts, alWrap((i + 1)), n, xaBeWasmCollectBrefs(xaAirInstArgs(ins), acc))
	}
}

// Collect direct `(sm fm)` facts and per-block outgoing `(blk-ref ...)` edges (instructions + terminators).
// local
func xaBeWasmSfBlks(blks any, bi any, nb any, dm any, sm any, fm any, bmap any, rawEdges any) any {
	if (bi >= nb) {
		return []any{sm, fm, bmap, rawEdges}
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		insts := xaAirBlkInsts(b)
		ni := xaAirVNinsts(insts)
		sf := xaBeWasmSfInsts(insts, 0, ni, dm, sm, fm)
		tm := xaAirBlkTerm(b)
		eb0 := xaBeWasmInstBrefs(insts, 0, ni, nil)
		ebs := func() any { if (tm == nil) { return eb0 }; return xaBeWasmCollectBrefs(xaAirTermArgs(tm), eb0) }()
		return xaBeWasmSfBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			dm,
			alHead(sf),
			alTail(sf),
			alPut(bmap, bn, b),
			alPut(rawEdges, bn, ebs),
		)
	}
}

// Compute the exact set of block names reachable from entry worklist `wl` over `raw-edges`.
// local
func xaBeWasmCfgReach(wl any, reach any, rawEdges any) any {
	if (wl == nil) {
		return reach
	} else if (!(alGet(reach, alHead(wl)) == nil)) {
		return xaBeWasmCfgReach(alTail(wl), reach, rawEdges)
	} else {
		bn := alHead(wl)
		return xaBeWasmCfgReach(
			xaAirIpaFwdNames(alGet(rawEdges, bn), alTail(wl)),
			alPut(reach, bn, true),
			rawEdges,
		)
	}
}

// Record reachable outgoing edges `brs` from `src-bn` into `(list in-cnt rpreds rincs)` (counting multiplicity).
// local
func xaBeWasmAddReachEdges(brs any, srcBn any, inCnt any, rpreds any, rincs any) any {
	if (brs == nil) {
		return []any{inCnt, rpreds, rincs}
	} else {
		br := alHead(brs)
		tn := nth(1, br)
		as := nth(2, br)
		c := alGet(inCnt, tn)
		return xaBeWasmAddReachEdges(
			alTail(brs),
			srcBn,
			alPut(inCnt, tn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			alPut(rpreds, tn, alCons(srcBn, alGet(rpreds, tn))),
			func() any { if (as == nil) { return rincs }; return alPut(rincs, tn, alCons(alCons(srcBn, as), alGet(rincs, tn))) }(),
		)
	}
}

// Build `(list in-cnt rpreds rincs)` restricted to edges leaving reachable blocks in `reach`.
// local
func xaBeWasmBuildReachCfg(blks any, bi any, nb any, reach any, rawEdges any, inCnt any, rpreds any, rincs any) any {
	if (bi >= nb) {
		return []any{inCnt, rpreds, rincs}
	} else {
		bn := xaAirBlkName(xaAirVBlkAt(blks, bi))
		if (alGet(reach, bn) == nil) {
			return xaBeWasmBuildReachCfg(blks, alWrap((bi + 1)), nb, reach, rawEdges, inCnt, rpreds, rincs)
		} else {
			st := xaBeWasmAddReachEdges(alGet(rawEdges, bn), bn, inCnt, rpreds, rincs)
			return xaBeWasmBuildReachCfg(
				blks,
				alWrap((bi + 1)),
				nb,
				reach,
				rawEdges,
				nth(0, st),
				nth(1, st),
				nth(2, st),
			)
		}
	}
}

// Scan block instructions for `(l.eq (l.and (l.val.bits v) 7) 2)` tag-2 guard on `cond-nm`; return `v` or nil.
// local
func xaBeWasmBlkTag2Var(insts any, i any, n any, condNm any, bm any, am any, em any) any {
	if (i >= n) {
		return alGet(em, condNm)
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		bm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.val.bits") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return alPut(bm, dn, xaAirVOpArg1(alHead(args)))
			} else {
				return bm
			}
		}()
		am1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.and") &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, args)), 7) &&
				alTruthy(alGet(bm1, xaAirVOpArg1(alHead(args))))) {
				return alPut(am, dn, alGet(bm1, xaAirVOpArg1(alHead(args))))
			} else {
				return am
			}
		}()
		em1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.eq") &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, args)), 2) &&
				alTruthy(alGet(am1, xaAirVOpArg1(alHead(args))))) {
				return alPut(em, dn, alGet(am1, xaAirVOpArg1(alHead(args))))
			} else {
				return em
			}
		}()
		return xaBeWasmBlkTag2Var(insts, alWrap((i + 1)), n, condNm, bm1, am1, em1)
	}
}

// Attach tag-2 guard var `gv` strictly to single-predecessor true-branch targets (`in-cnt[tn] == 1`, `tn != entry`,
// `tn != g`, `tn != fn-blk`), never to the guard block `g` itself or any block before it.
// local
func xaBeWasmSeedGuards(blks any, bi any, nb any, entry any, reach any, inCnt any, sg any) any {
	if (bi >= nb) {
		return sg
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		if (alGet(reach, bn) == nil) {
			return xaBeWasmSeedGuards(blks, alWrap((bi + 1)), nb, entry, reach, inCnt, sg)
		} else {
			tm := xaAirBlkTerm(b)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			sg1 := func() any {
				if (alEqual(top, "br") &&
					(xaListLen(targs) >= 3) &&
					alEq(xaAirVOpTag(alHead(targs)), alSym("var")) &&
					alEq(alHead(nth(1, targs)), alSym("blk-ref")) &&
					alEq(alHead(nth(2, targs)), alSym("blk-ref"))) {
					tn := nth(1, nth(1, targs))
					fn := nth(1, nth(2, targs))
					ic := func() any {
						v := alGet(inCnt, tn)
						if (v == nil) {
							return 0
						} else {
							return v
						}
					}()
					if ((!(alEqual(tn, entry))) && (!(alEqual(tn, bn))) && (!(alEqual(tn, fn))) && (ic == 1)) {
						gv := xaBeWasmBlkTag2Var(
							xaAirBlkInsts(b),
							0,
							xaAirVNinsts(xaAirBlkInsts(b)),
							xaAirVOpArg1(alHead(targs)),
							map[any]any{},
							map[any]any{},
							map[any]any{},
						)
						if (gv == nil) {
							return sg
						} else {
							return alPut(sg, tn, gv)
						}
					} else {
						return sg
					}
				} else {
					return sg
				}
			}()
			return xaBeWasmSeedGuards(blks, alWrap((bi + 1)), nb, entry, reach, inCnt, sg1)
		}
	}
}

// Intersect key sets of map `m1` (keys `ks`) and map `m2` into `acc`.
func xaBeWasmMapInter(ks any, m2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaBeWasmMapInter(
			alTail(ks),
			m2,
			func() any { if (alGet(m2, k) == nil) { return acc }; return alPut(acc, k, true) }(),
		)
	}
}

// Intersect predecessor guard maps across `preds` in `eff` (missing entry = `'top`).
// local
func xaBeWasmPredInter(preds any, eff any, acc any) any {
	if (preds == nil) {
		return acc
	} else {
		pv := alGet(eff, alHead(preds))
		if (pv == nil) {
			return xaBeWasmPredInter(alTail(preds), eff, acc)
		} else if alEq(acc, alSym("top")) {
			return xaBeWasmPredInter(alTail(preds), eff, pv)
		} else {
			return xaBeWasmPredInter(alTail(preds), eff, xaBeWasmMapInter(mapKeys(acc), pv, map[any]any{}))
		}
	}
}

// One forward must-analysis pass computing per-block guard-proven string vars `eff` (intersection of preds union seed).
// local
func xaBeWasmEffPass(blks any, bi any, nb any, entry any, reach any, rpreds any, sg any, eff any, changed any) any {
	if (bi >= nb) {
		return alCons(eff, changed)
	} else {
		bn := xaAirBlkName(xaAirVBlkAt(blks, bi))
		if (alEqual(bn, entry) || (alGet(reach, bn) == nil)) {
			return xaBeWasmEffPass(blks, alWrap((bi + 1)), nb, entry, reach, rpreds, sg, eff, changed)
		} else {
			inter := xaBeWasmPredInter(alGet(rpreds, bn), eff, alSym("top"))
			if alEq(inter, alSym("top")) {
				return xaBeWasmEffPass(blks, alWrap((bi + 1)), nb, entry, reach, rpreds, sg, eff, changed)
			} else {
				gv := alGet(sg, bn)
				nxt := func() any { if (gv == nil) { return inter }; return alPut(inter, gv, true) }()
				old := alGet(eff, bn)
				diff := ((old == nil) || (!(alTruthy(xaBeWasmMapEqP(old, nxt)))))
				return xaBeWasmEffPass(
					blks,
					alWrap((bi + 1)),
					nb,
					entry,
					reach,
					rpreds,
					sg,
					func() any { if alTruthy(diff) { return alPut(eff, bn, nxt) }; return eff }(),
					alOr(changed, func() any { return diff }),
				)
			}
		}
	}
}

// Iterate forward must-analysis to fixed point, returning `eff` mapping each reachable block to its guarded string vars.
// local
func xaBeWasmEffLoop(blks any, nb any, entry any, reach any, rpreds any, sg any, eff any) any {
	pr := xaBeWasmEffPass(blks, 0, nb, entry, reach, rpreds, sg, eff, nil)
	if alTruthy(alTail(pr)) {
		return xaBeWasmEffLoop(blks, nb, entry, reach, rpreds, sg, alHead(pr))
	} else {
		return alHead(pr)
	}
}

// Compute flow-sensitive per-block guarded string-var maps `eff` (empty map when no tag-2 guards exist).
// local
func xaBeWasmComputeEff(blks any, nb any, entry any, reach any, rpreds any, sg any) any {
	if (alLen(sg) == 0) {
		return map[any]any{}
	} else {
		return xaBeWasmEffLoop(blks, nb, entry, reach, rpreds, sg, alPut(map[any]any{}, entry, map[any]any{}))
	}
}

// Look up guard-proven string map for block `bn` (nil when absent or unreachable).
// local
func xaBeWasmBlkGm(bn any, eff any) any {
	v := alGet(eff, bn)
	if mapp(v) {
		return v
	} else {
		return nil
	}
}

// True when SSA var `v` is proven a string either unconditionally (`sm`) or on entry to the current block (`gm`).
// local
func xaBeWasmIsStrVarP(v any, sm any, gm any) any {
	return ((!(alGet(sm, v) == nil)) || ((!(gm == nil)) && (!(alGet(gm, v) == nil))))
}

// True when every reachable incoming `(pred . args)` edge in `iedges` passes a string-proven var at index `k`.
// local
func xaBeWasmAllIncStrP(iedges any, k any, sm any, eff any) any {
	if (iedges == nil) {
		return true
	} else if alTruthy(func() any {
		ie := alHead(iedges)
		op := nth(k, alTail(ie))
		return alAnd(
			pairp(op),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(op), alSym("var")),
					func() any {
						return xaBeWasmIsStrVarP(xaAirVOpArg1(op), sm, xaBeWasmBlkGm(alHead(ie), eff))
					},
				)
			},
		)
	}()) {
		return xaBeWasmAllIncStrP(alTail(iedges), k, sm, eff)
	} else {
		return nil
	}
}

// Check block parameters `ps` from index `k` against reachable incoming `iedges` and add all-string params to `sm`.
// local
func xaBeWasmBparamLoop(ps any, k any, iedges any, sm any, eff any) any {
	if (ps == nil) {
		return sm
	} else {
		pn := xaAirVParamName(alHead(ps))
		return xaBeWasmBparamLoop(
			alTail(ps),
			alWrap((k + 1)),
			iedges,
			func() any { if ((alGet(sm, pn) == nil) && alTruthy(xaBeWasmAllIncStrP(iedges, k, sm, eff))) { return alPut(sm, pn, true) }; return sm }(),
			eff,
		)
	}
}

// One pass marking block parameters of reachable non-entry, non-handler blocks whose every incoming edge carries a proven string.
// local
func xaBeWasmBparamPass(blks any, bi any, nb any, reach any, inCnt any, rincs any, eff any, sm any) any {
	if (bi >= nb) {
		return sm
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		ps := xaAirBlkParams(b)
		ic := alGet(inCnt, bn)
		iedges := func() any {
			if ((bi == 0) ||
				(ps == nil) ||
				(alGet(reach, bn) == nil) ||
				(ic == nil) ||
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "handler"))) {
				return nil
			} else {
				es := alGet(rincs, bn)
				if ((!(es == nil)) && (xaListLen(es) == ic)) {
					return es
				} else {
					return nil
				}
			}
		}()
		return xaBeWasmBparamPass(
			blks,
			alWrap((bi + 1)),
			nb,
			reach,
			inCnt,
			rincs,
			eff,
			func() any { if (iedges == nil) { return sm }; return xaBeWasmBparamLoop(ps, 0, iedges, sm, eff) }(),
		)
	}
}

// Propagate string-proven block parameters across reachable blocks to fixed point.
// local
func xaBeWasmBparamStrs(blks any, nb any, reach any, inCnt any, rincs any, eff any, sm any) any {
	sm1 := xaBeWasmBparamPass(blks, 0, nb, reach, inCnt, rincs, eff, sm)
	if (alLen(sm1) > alLen(sm)) {
		return xaBeWasmBparamStrs(blks, nb, reach, inCnt, rincs, eff, sm1)
	} else {
		return sm1
	}
}

// True when every operand in `ops` is a var proven string in `(sm, gm)`.
// local
func xaBeWasmAllStrOpsP(ops any, sm any, gm any) any {
	if (ops == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) &&
		alTruthy(xaBeWasmIsStrVarP(xaAirVOpArg1(alHead(ops)), sm, gm))) {
		return xaBeWasmAllStrOpsP(alTail(ops), sm, gm)
	} else {
		return nil
	}
}

// Emit prefix `rt_wasm_print_str_sp` calls for `ops[0..len-2]` onto reversed `acc`, returning `(cons last-op acc)`.
// local
func xaBeWasmEmitPrintSpPfx(fd any, ops any, src any, attrs any, acc any) any {
	if (alTail(ops) == nil) {
		return alCons(alHead(ops), acc)
	} else {
		return xaBeWasmEmitPrintSpPfx(
			fd,
			alTail(ops),
			src,
			attrs,
			alCons(xaAirMkInst(
				nil,
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_wasm_print_str_sp"}, []any{alSym("imm-i"), fd}, alHead(ops)},
				nil,
				src,
				attrs,
			), acc),
		)
	}
}

// Detect a tag-0 fixnum guard `((l.and (l.val.bits x) 7) == 0)` or `(!= 0)` in block `insts` for `cond-nm`.
// Returns `(cons var eq-p)` (`eq-p` true when `cond-nm` true implies fixnum, false when `cond-nm` false implies fixnum).
// local
func xaBeWasmBlkTag0Var(insts any, i any, n any, condNm any, bm any, am any, em any) any {
	if (i >= n) {
		return alGet(em, condNm)
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		bm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.val.bits") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return alPut(bm, dn, xaAirVOpArg1(alHead(args)))
			} else {
				return bm
			}
		}()
		am1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.and") &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, args)), 7) &&
				alTruthy(alGet(bm1, xaAirVOpArg1(alHead(args))))) {
				return alPut(am, dn, alGet(bm1, xaAirVOpArg1(alHead(args))))
			} else {
				return am
			}
		}()
		em1 := func() any {
			if (alTruthy(dn) &&
				(alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, args)), 0) &&
				alTruthy(alGet(am1, xaAirVOpArg1(alHead(args))))) {
				return alPut(em, dn, alCons(alGet(am1, xaAirVOpArg1(alHead(args))), alEqual(op, "l.eq")))
			} else {
				return em
			}
		}()
		return xaBeWasmBlkTag0Var(insts, alWrap((i + 1)), n, condNm, bm1, am1, em1)
	}
}

// Attach tag-0 fixnum guard vars strictly to single-predecessor guarded targets (`in-cnt[t] == 1`).
// local
func xaBeWasmSeedFixGuards(blks any, bi any, nb any, entry any, reach any, inCnt any, fg any) any {
	if (bi >= nb) {
		return fg
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		if (alGet(reach, bn) == nil) {
			return xaBeWasmSeedFixGuards(blks, alWrap((bi + 1)), nb, entry, reach, inCnt, fg)
		} else {
			tm := xaAirBlkTerm(b)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			fg1 := func() any {
				if (alEqual(top, "br") &&
					(xaListLen(targs) >= 3) &&
					alEq(xaAirVOpTag(alHead(targs)), alSym("var")) &&
					alEq(alHead(nth(1, targs)), alSym("blk-ref")) &&
					alEq(alHead(nth(2, targs)), alSym("blk-ref"))) {
					gv := xaBeWasmBlkTag0Var(
						xaAirBlkInsts(b),
						0,
						xaAirVNinsts(xaAirBlkInsts(b)),
						xaAirVOpArg1(alHead(targs)),
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
					if (gv == nil) {
						return fg
					} else {
						tgt := nth(1, func() any { if alTruthy(alTail(gv)) { return nth(1, targs) }; return nth(2, targs) }())
						oth := nth(1, func() any { if alTruthy(alTail(gv)) { return nth(2, targs) }; return nth(1, targs) }())
						ic := func() any {
							v := alGet(inCnt, tgt)
							if (v == nil) {
								return 0
							} else {
								return v
							}
						}()
						if ((!(alEqual(tgt, entry))) && (!(alEqual(tgt, bn))) && (!(alEqual(tgt, oth))) && (ic == 1)) {
							return alPut(fg, tgt, alHead(gv))
						} else {
							return fg
						}
					}
				} else {
					return fg
				}
			}()
			return xaBeWasmSeedFixGuards(blks, alWrap((bi + 1)), nb, entry, reach, inCnt, fg1)
		}
	}
}

// Rewrite string-proven `rt_b_print`/`rt_b_print_err` and string/fixnum `rt_b_str` calls in block instructions `i..n-1`.
// local
func xaBeWasmSpecInsts(insts any, i any, n any, sm any, gm any, fm any, fgm any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		nm := func() any { if alEqual(op, "call.rt") { return xaAirVCalleeName(args) }; return nil }()
		cargs := func() any { if (nm == nil) { return nil }; return alTail(args) }()
		src := xaAirInstSrc(ins)
		at := xaAirInstAttrs(ins)
		if (alEqual(nm, "rt_b_str") &&
			(xaListLen(cargs) == 1) &&
			alTruthy(xaBeWasmAllStrOpsP(cargs, sm, gm))) {
			return xaBeWasmSpecInsts(
				insts,
				alWrap((i + 1)),
				n,
				sm,
				gm,
				fm,
				fgm,
				alCons(xaAirMkInst(xaAirInstDsts(ins), "h.refine", cargs, xaAirInstFacts(ins), src, at), acc),
			)
		} else if (alEqual(nm, "rt_b_str") &&
			(xaListLen(cargs) == 1) &&
			alEq(xaAirVOpTag(alHead(cargs)), alSym("var")) &&
			(alTruthy(alGet(fm, xaAirVOpArg1(alHead(cargs)))) ||
				((!(fgm == nil)) && alTruthy(alGet(fgm, xaAirVOpArg1(alHead(cargs))))))) {
			return xaBeWasmSpecInsts(
				insts,
				alWrap((i + 1)),
				n,
				sm,
				gm,
				fm,
				fgm,
				alCons(xaAirMkInst(
					xaAirInstDsts(ins),
					"call.rt",
					alCons([]any{alSym("imm-sym"), "rt_b_number_to_string"}, cargs),
					xaAirInstFacts(ins),
					src,
					at,
				), acc),
			)
		} else if ((alEqual(nm, "rt_b_print") || alEqual(nm, "rt_b_print_err")) &&
			alTruthy(xaBeWasmAllStrOpsP(cargs, sm, gm))) {
			fd := func() any { if alEqual(nm, "rt_b_print") { return 1 }; return 2 }()
			if (cargs == nil) {
				return xaBeWasmSpecInsts(
					insts,
					alWrap((i + 1)),
					n,
					sm,
					gm,
					fm,
					fgm,
					alCons(xaAirMkInst(
						xaAirInstDsts(ins),
						"call.rt",
						[]any{[]any{alSym("imm-sym"), "rt_wasm_print_nl_fd"}, []any{alSym("imm-i"), fd}},
						xaAirInstFacts(ins),
						src,
						at,
					), acc),
				)
			} else {
				pr := xaBeWasmEmitPrintSpPfx(fd, cargs, src, at, acc)
				return xaBeWasmSpecInsts(
					insts,
					alWrap((i + 1)),
					n,
					sm,
					gm,
					fm,
					fgm,
					alCons(xaAirMkInst(
						xaAirInstDsts(ins),
						"call.rt",
						[]any{[]any{alSym("imm-sym"), "rt_wasm_print_str_fd"}, []any{alSym("imm-i"), fd}, alHead(pr)},
						xaAirInstFacts(ins),
						src,
						at,
					), alTail(pr)),
				)
			}
		} else {
			return xaBeWasmSpecInsts(insts, alWrap((i + 1)), n, sm, gm, fm, fgm, alCons(ins, acc))
		}
	}
}

// Rewrite all blocks of one function for flow-sensitive string-print and string/fixnum-`str` specialization.
// local
func xaBeWasmSpecBlks(blks any, bi any, nb any, reach any, eff any, feff any, sm any, fm any, acc any) any {
	if (bi >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		gm := func() any { if (alGet(reach, bn) == nil) { return nil }; return xaBeWasmBlkGm(bn, eff) }()
		fgm := func() any { if (alGet(reach, bn) == nil) { return nil }; return xaBeWasmBlkGm(bn, feff) }()
		insts := xaAirBlkInsts(b)
		irev := xaBeWasmSpecInsts(insts, 0, xaAirVNinsts(insts), sm, gm, fm, fgm, nil)
		tm := xaAirBlkTerm(b)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tnm := func() any { if alEqual(top, "tailcall.rt") { return xaAirVCalleeName(targs) }; return nil }()
		tcargs := func() any { if (tnm == nil) { return nil }; return alTail(targs) }()
		tat := func() any { if (tm == nil) { return nil }; return xaAirTermAttrs(tm) }()
		tsrc := func() any { if (tm == nil) { return nil }; return xaAirTermSrc(tm) }()
		pair := func() any {
			if (alEqual(top, "trap") &&
				(xaListLen(targs) == 2) &&
				alEqual(alStr(xaAirVOpArg1(alHead(targs))), "user") &&
				alTruthy(xaBeWasmAllStrOpsP(alTail(targs), sm, gm))) {
				return alCons(irev, xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "user_str"}, nth(1, targs)}, tsrc, tat))
			} else if (alEqual(tnm, "rt_b_str") &&
				(xaListLen(tcargs) == 1) &&
				alEq(xaAirVOpTag(alHead(tcargs)), alSym("var")) &&
				(alTruthy(alGet(fm, xaAirVOpArg1(alHead(tcargs)))) ||
					((!(fgm == nil)) && alTruthy(alGet(fgm, xaAirVOpArg1(alHead(tcargs))))))) {
				return alCons(irev, xaAirMkTerm(
					"tailcall.rt",
					alCons([]any{alSym("imm-sym"), "rt_b_number_to_string"}, tcargs),
					tsrc,
					tat,
				))
			} else if ((alEqual(tnm, "rt_b_print") || alEqual(tnm, "rt_b_print_err")) &&
				alTruthy(xaBeWasmAllStrOpsP(tcargs, sm, gm))) {
				fd := func() any { if alEqual(tnm, "rt_b_print") { return 1 }; return 2 }()
				if (tcargs == nil) {
					return alCons(irev, xaAirMkTerm(
						"tailcall.rt",
						[]any{[]any{alSym("imm-sym"), "rt_wasm_print_nl_fd"}, []any{alSym("imm-i"), fd}},
						tsrc,
						tat,
					))
				} else {
					pr := xaBeWasmEmitPrintSpPfx(fd, tcargs, tsrc, nil, irev)
					return alCons(alTail(pr), xaAirMkTerm(
						"tailcall.rt",
						[]any{[]any{alSym("imm-sym"), "rt_wasm_print_str_fd"}, []any{alSym("imm-i"), fd}, alHead(pr)},
						tsrc,
						tat,
					))
				}
			} else {
				return alCons(irev, tm)
			}
		}()
		return xaBeWasmSpecBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			reach,
			eff,
			feff,
			sm,
			fm,
			alCons(xaAirMkBlk(
				xaAirBlkId(b),
				bn,
				xaAirBlkParams(b),
				xaAirListToVec(reverse(alHead(pair))),
				alTail(pair),
				xaAirBlkAttrs(b),
			), acc),
		)
	}
}

// Seed `sm` and `fm` from proven closed-world parameter facts (`(kind string)` and `"fix"`) on `ps`.
// local
func xaBeWasmSfSeedParams(ps any, sm any, fm any) any {
	if (ps == nil) {
		return alCons(sm, fm)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		fs := xaAirVParamFacts(p)
		kf := xaAirVGetFact(fs, "kind")
		isS := (pairp(kf) && alEqual(alStr(alTail(kf)), "string"))
		isF := xaAirVHasFactP(fs, "fix")
		return xaBeWasmSfSeedParams(
			alTail(ps),
			func() any { if alTruthy(isS) { return alPut(sm, pn, true) }; return sm }(),
			func() any { if alTruthy(isF) { return alPut(fm, pn, true) }; return fm }(),
		)
	}
}

// Apply flow-sensitive string-print and string/fixnum-`str` specialization across function list `fns`.
// local
func xaBeWasmSpecPrintFns(fns any, dm any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := xaAirVNblks(blks)
		return xaBeWasmSpecPrintFns(
			alTail(fns),
			dm,
			alCons(func() any {
				if ((nb <= 0) || (!(alTruthy(xaBeWasmFnHasPsP(blks, 0, nb))))) {
					return fn
				} else {
					entry := xaAirBlkName(xaAirVBlkAt(blks, 0))
					p0 := xaBeWasmSfSeedParams(xaAirFnParams(fn), map[any]any{}, map[any]any{})
					p1 := xaBeWasmSfSeedParams(xaAirBlkParams(xaAirVBlkAt(blks, 0)), alHead(p0), alTail(p0))
					st := xaBeWasmSfBlks(blks, 0, nb, dm, alHead(p1), alTail(p1), map[any]any{}, map[any]any{})
					reach := xaBeWasmCfgReach([]any{entry}, map[any]any{}, nth(3, st))
					rcfg := xaBeWasmBuildReachCfg(
						blks,
						0,
						nb,
						reach,
						nth(3, st),
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
					sg := xaBeWasmSeedGuards(blks, 0, nb, entry, reach, nth(0, rcfg), map[any]any{})
					eff := xaBeWasmComputeEff(blks, nb, entry, reach, nth(1, rcfg), sg)
					fg := xaBeWasmSeedFixGuards(blks, 0, nb, entry, reach, nth(0, rcfg), map[any]any{})
					feff := xaBeWasmComputeEff(blks, nb, entry, reach, nth(1, rcfg), fg)
					sm := xaBeWasmBparamStrs(blks, nb, reach, nth(0, rcfg), nth(2, rcfg), eff, nth(0, st))
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						xaBeWasmSpecBlks(blks, 0, nb, reach, eff, feff, sm, nth(1, st), nil),
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						xaAirFnAttrs(fn),
					)
				}
			}(), acc),
		)
	}
}

// Specialize statically-proven all-string `rt_b_print`/`rt_b_print_err` and fixnum `rt_b_str` calls in user `lmod`.
func xaBeWasmSpecPrintMod(lmod any, dm any) any {
	return xaAirMkMod(
		xaAirModName(lmod),
		xaAirModData(lmod),
		xaBeWasmSpecPrintFns(xaAirModFuncs(lmod), dm, nil),
		xaAirModAttrs(lmod),
	)
}

// True when `fn` mentions any `rt_b_f64` direct call or tail call.
// local
func xaBeWasmFnHasF64P(blks any, bi any, nb any) any {
	if (bi >= nb) {
		return nil
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		tn := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "tailcall.rt")) { return xaAirVCalleeName(xaAirTermArgs(tm)) }; return nil }()
		if (alEqual(tn, "rt_b_f64") ||
			alTruthy(xaBeWasmInstsHasF64P(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b))))) {
			return true
		} else {
			return xaBeWasmFnHasF64P(blks, alWrap((bi + 1)), nb)
		}
	}
}

// Helper for `xa-be-wasm-fn-has-f64-p` over block instructions `i..n-1`.
// local
func xaBeWasmInstsHasF64P(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		cn := func() any { if alEqual(alStr(xaAirInstOp(ins)), "call.rt") { return xaAirVCalleeName(xaAirInstArgs(ins)) }; return nil }()
		if alEqual(cn, "rt_b_f64") {
			return true
		} else {
			return xaBeWasmInstsHasF64P(insts, alWrap((i + 1)), n)
		}
	}
}

// Scan block instructions for a tag-0 fixnum guard (`(l.eq (l.and (l.val.bits v) 7) 0)`), returning `v` or nil.
// local
func xaBeWasmBlkNumGuard(insts any, i any, n any, condNm any, bm any, am any, em any) any {
	if (i >= n) {
		return alGet(em, condNm)
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		bm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.val.bits") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return alPut(bm, dn, xaAirVOpArg1(alHead(args)))
			} else {
				return bm
			}
		}()
		am1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.and") &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, args)), 7) &&
				alTruthy(alGet(bm1, xaAirVOpArg1(alHead(args))))) {
				return alPut(am, dn, alGet(bm1, xaAirVOpArg1(alHead(args))))
			} else {
				return am
			}
		}()
		em1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.eq") &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, args)), 0) &&
				alTruthy(alGet(am1, xaAirVOpArg1(alHead(args))))) {
				return alPut(em, dn, alGet(am1, xaAirVOpArg1(alHead(args))))
			} else {
				return em
			}
		}()
		return xaBeWasmBlkNumGuard(insts, alWrap((i + 1)), n, condNm, bm1, am1, em1)
	}
}

// True when a runtime callee name is one of the trapping fixnum comparison helpers (`rt_b_fx_eq/lt/gt/le/ge`).
// local
func xaBeWasmFxCmpRtP(cn any) any {
	return (alEqual(cn, "rt_b_fx_eq") ||
		alEqual(cn, "rt_b_fx_lt") ||
		alEqual(cn, "rt_b_fx_gt") ||
		alEqual(cn, "rt_b_fx_le") ||
		alEqual(cn, "rt_b_fx_ge"))
}

// Scan block instructions for a `call.rt rt_b_fx_eq/lt/gt/le/ge` whose argument `v` is proven fixnum on normal return.
// local
func xaBeWasmBlkFxcallVar(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		cn := func() any { if alEqual(op, "call.rt") { return xaAirVCalleeName(args) }; return nil }()
		if ((!(cn == nil)) &&
			alTruthy(xaBeWasmFxCmpRtP(cn)) &&
			(xaListLen(args) >= 2) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
			return xaAirVOpArg1(nth(1, args))
		} else {
			return xaBeWasmBlkFxcallVar(insts, alWrap((i + 1)), n)
		}
	}
}

// Seed single-predecessor successor `sn` with fixnum var `fxv` if not entry/self and not already guarded.
// local
func xaBeWasmSeedSuccFx(fg any, sn any, entry any, bn any, inCnt any, fxv any) any {
	if ((fxv == nil) || alEqual(sn, entry) || alEqual(sn, bn) || (!(alGet(fg, sn) == nil))) {
		return fg
	} else {
		ic := func() any {
			v := alGet(inCnt, sn)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		if (ic == 1) {
			return alPut(fg, sn, fxv)
		} else {
			return fg
		}
	}
}

// Seed single-predecessor true-branch targets with tag-0 fixnum guards (`fg`), plus single-predecessor
// successors of blocks calling trapping `rt_b_fx_*` comparisons (never the block entry itself).
// local
func xaBeWasmSeedNumGuards(blks any, bi any, nb any, entry any, reach any, inCnt any, fg any) any {
	if (bi >= nb) {
		return fg
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		if (alGet(reach, bn) == nil) {
			return xaBeWasmSeedNumGuards(blks, alWrap((bi + 1)), nb, entry, reach, inCnt, fg)
		} else {
			insts := xaAirBlkInsts(b)
			ni := xaAirVNinsts(insts)
			fxv := xaBeWasmBlkFxcallVar(insts, 0, ni)
			tm := xaAirBlkTerm(b)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			fgNext := func() any {
				if (alEqual(top, "br") &&
					(xaListLen(targs) >= 3) &&
					alEq(xaAirVOpTag(alHead(targs)), alSym("var")) &&
					alEq(alHead(nth(1, targs)), alSym("blk-ref")) &&
					alEq(alHead(nth(2, targs)), alSym("blk-ref"))) {
					tn := nth(1, nth(1, targs))
					fn := nth(1, nth(2, targs))
					ic := func() any {
						v := alGet(inCnt, tn)
						if (v == nil) {
							return 0
						} else {
							return v
						}
					}()
					fg0 := func() any {
						if ((!(alEqual(tn, entry))) && (!(alEqual(tn, bn))) && (!(alEqual(tn, fn))) && (ic == 1)) {
							g := xaBeWasmBlkNumGuard(
								insts,
								0,
								ni,
								xaAirVOpArg1(alHead(targs)),
								map[any]any{},
								map[any]any{},
								map[any]any{},
							)
							if (g == nil) {
								return fg
							} else {
								return alPut(fg, tn, g)
							}
						} else {
							return fg
						}
					}()
					fg1 := xaBeWasmSeedSuccFx(fg0, tn, entry, bn, inCnt, fxv)
					return xaBeWasmSeedSuccFx(fg1, fn, entry, bn, inCnt, fxv)
				} else if (alEqual(top, "jump") && pairp(targs) && alEq(alHead(alHead(targs)), alSym("blk-ref"))) {
					return xaBeWasmSeedSuccFx(fg, nth(1, alHead(targs)), entry, bn, inCnt, fxv)
				} else {
					return fg
				}
			}()
			return xaBeWasmSeedNumGuards(blks, alWrap((bi + 1)), nb, entry, reach, inCnt, fgNext)
		}
	}
}

// Collect runtime-proven numeric SSA defs (`fix`/`bigint`/`f64` facts and `l.fix.word`) in block instructions into `nm`.
// local
func xaBeWasmNmInsts(insts any, i any, n any, nm any) any {
	if (i >= n) {
		return nm
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		if ((ds == nil) || pairp(alTail(ds))) {
			return xaBeWasmNmInsts(insts, alWrap((i + 1)), n, nm)
		} else {
			dn := xaAirVDstName(alHead(ds))
			op := alStr(xaAirInstOp(ins))
			fk := xaAirH2lExtractFactKind(xaAirInstFacts(ins))
			isN := (alEqual(fk, "fix") || alEqual(fk, "bigint") || alEqual(fk, "f64") || alEqual(op, "l.fix.word"))
			return xaBeWasmNmInsts(
				insts,
				alWrap((i + 1)),
				n,
				func() any { if alTruthy(isN) { return alPut(nm, dn, true) }; return nm }(),
			)
		}
	}
}

// Collect runtime-proven numeric SSA defs across all reachable blocks into `nm`.
// local
func xaBeWasmNmBlks(blks any, bi any, nb any, reach any, nm any) any {
	if (bi >= nb) {
		return nm
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		nm1 := func() any { if (alGet(reach, bn) == nil) { return nm }; return xaBeWasmNmInsts(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b)), nm) }()
		return xaBeWasmNmBlks(blks, alWrap((bi + 1)), nb, reach, nm1)
	}
}

// Rewrite `call.rt rt_b_f64 v` -> `call.rt rt_wasm_f64_from_num v` in instructions `i..n-1` when `v` is proven numeric.
// Adds trapping `rt_b_fx_*` fixnum facts to `fgm` strictly AFTER visiting the call so earlier `(f64 x)` never sees them.
// Returns `(cons rev-insts fgm-out)`.
// local
func xaBeWasmSpecF64Insts(insts any, i any, n any, nm any, fgm any, acc any) any {
	if (i >= n) {
		return alCons(acc, fgm)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		cn := func() any { if alEqual(op, "call.rt") { return xaAirVCalleeName(args) }; return nil }()
		cargs := func() any { if (cn == nil) { return nil }; return alTail(args) }()
		fgm1 := func() any {
			if ((!(cn == nil)) &&
				alTruthy(xaBeWasmFxCmpRtP(cn)) &&
				pairp(cargs) &&
				alEq(xaAirVOpTag(alHead(cargs)), alSym("var"))) {
				return alPut(func() any { if (fgm == nil) { return map[any]any{} }; return fgm }(), xaAirVOpArg1(alHead(cargs)), true)
			} else {
				return fgm
			}
		}()
		if (alEqual(cn, "rt_b_f64") &&
			(xaListLen(cargs) == 1) &&
			alEq(xaAirVOpTag(alHead(cargs)), alSym("var")) &&
			alTruthy(xaBeWasmIsStrVarP(xaAirVOpArg1(alHead(cargs)), nm, fgm))) {
			return xaBeWasmSpecF64Insts(
				insts,
				alWrap((i + 1)),
				n,
				nm,
				fgm1,
				alCons(xaAirMkInst(
					xaAirInstDsts(ins),
					"call.rt",
					alCons([]any{alSym("imm-sym"), "rt_wasm_f64_from_num"}, cargs),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				), acc),
			)
		} else {
			return xaBeWasmSpecF64Insts(insts, alWrap((i + 1)), n, nm, fgm1, alCons(ins, acc))
		}
	}
}

// Rewrite all blocks of one function for numeric `(f64 x)` specialization.
// local
func xaBeWasmSpecF64Blks(blks any, bi any, nb any, reach any, fgEff any, nm any, acc any) any {
	if (bi >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		fgm := func() any { if (alGet(reach, bn) == nil) { return nil }; return xaBeWasmBlkGm(bn, fgEff) }()
		insts := xaAirBlkInsts(b)
		pr := xaBeWasmSpecF64Insts(insts, 0, xaAirVNinsts(insts), nm, fgm, nil)
		irev := alHead(pr)
		fgmOut := alTail(pr)
		tm := xaAirBlkTerm(b)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tnm := func() any { if alEqual(top, "tailcall.rt") { return xaAirVCalleeName(targs) }; return nil }()
		tcargs := func() any { if (tnm == nil) { return nil }; return alTail(targs) }()
		tm1 := func() any {
			if (alEqual(tnm, "rt_b_f64") &&
				(xaListLen(tcargs) == 1) &&
				alEq(xaAirVOpTag(alHead(tcargs)), alSym("var")) &&
				alTruthy(xaBeWasmIsStrVarP(xaAirVOpArg1(alHead(tcargs)), nm, fgmOut))) {
				return xaAirMkTerm(
					"tailcall.rt",
					alCons([]any{alSym("imm-sym"), "rt_wasm_f64_from_num"}, tcargs),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else {
				return tm
			}
		}()
		return xaBeWasmSpecF64Blks(
			blks,
			alWrap((bi + 1)),
			nb,
			reach,
			fgEff,
			nm,
			alCons(xaAirMkBlk(
				xaAirBlkId(b),
				bn,
				xaAirBlkParams(b),
				xaAirListToVec(reverse(irev)),
				tm1,
				xaAirBlkAttrs(b),
			), acc),
		)
	}
}

// Apply flow-sensitive runtime-proven numeric `(f64 x)` specialization across function list `fns`.
// local
func xaBeWasmSpecF64Fns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := xaAirVNblks(blks)
		return xaBeWasmSpecF64Fns(
			alTail(fns),
			alCons(func() any {
				if ((nb <= 0) || (!(alTruthy(xaBeWasmFnHasF64P(blks, 0, nb))))) {
					return fn
				} else {
					entry := xaAirBlkName(xaAirVBlkAt(blks, 0))
					st := xaBeWasmSfBlks(blks, 0, nb, nil, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
					reach := xaBeWasmCfgReach([]any{entry}, map[any]any{}, nth(3, st))
					rcfg := xaBeWasmBuildReachCfg(
						blks,
						0,
						nb,
						reach,
						nth(3, st),
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
					fg := xaBeWasmSeedNumGuards(blks, 0, nb, entry, reach, nth(0, rcfg), map[any]any{})
					fgEff := xaBeWasmComputeEff(blks, nb, entry, reach, nth(1, rcfg), fg)
					nm0 := xaBeWasmNmBlks(blks, 0, nb, reach, nth(1, st))
					nm := xaBeWasmBparamStrs(blks, nb, reach, nth(0, rcfg), nth(2, rcfg), fgEff, nm0)
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						xaBeWasmSpecF64Blks(blks, 0, nb, reach, fgEff, nm, nil),
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						xaAirFnAttrs(fn),
					)
				}
			}(), acc),
		)
	}
}

// Apply flow-sensitive numeric `(f64 x)` specialization (and `--wasm-compact` diamond/guard/alloc outlining) across `lmod`.
func xaBeWasmSpecF64Mod(lmod any, cmod any, td any) any {
	m1 := xaAirMkMod(
		xaAirModName(lmod),
		xaAirModData(lmod),
		xaBeWasmSpecF64Fns(xaAirModFuncs(lmod), nil),
		xaAirModAttrs(lmod),
	)
	wo := func() any { if (td == nil) { return nil }; return nth(8, td) }()
	dbgP := ((!(wo == nil)) && (!(alGet(wo, "dbg") == nil)))
	if ((!(wo == nil)) && (!(alGet(wo, "compact") == nil))) {
		m2 := xaAirMkMod(
			xaAirModName(m1),
			xaAirModData(m1),
			xaBeWasmDietDiamondsFns(xaAirModFuncs(m1), nil),
			xaAirModAttrs(m1),
		)
		return xaBeWasmDietGuardsMod(m2, xaAirBuildDataMapLoop(xaAirModData(m2), map[any]any{}), dbgP)
	} else {
		return m1
	}
}

