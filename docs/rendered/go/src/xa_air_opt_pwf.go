// [Alien pure view (go) | 254 fns, 0 structs | 0 effectful]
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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

// Container kind of an inline FBIP slow-path routine (the cold callee of a fused update site), else nil.
func xaAirPwfRtKind(rtn any) any {
	if (!stringp(rtn)) {
		return nil
	} else if alEqual(rtn, "rt_fbip_i64_vec_set") {
		return alSym("i64")
	} else if alEqual(rtn, "rt_fbip_f64_vec_set") {
		return alSym("f64")
	} else if alEqual(rtn, "rt_fbip_i32_vec_set") {
		return alSym("i32")
	} else if alEqual(rtn, "rt_fbip_f32_vec_set") {
		return alSym("f32")
	} else if (alEqual(rtn, "rt_fbip_u8_vec_set") ||
		alEqual(rtn, "rt_fbip_u8_vec_set_u16") ||
		alEqual(rtn, "rt_fbip_u8_vec_set_u32") ||
		alEqual(rtn, "rt_fbip_u8_vec_set_u56")) {
		return alSym("u8")
	} else if alTruthy(stringEqAt(rtn, 0, "rt_fbip_strbuf_push_")) {
		return alSym("strbuf")
	} else {
		return nil
	}
}

// Header subtag (`header & 248`) of a container kind.
func xaAirPwfSubtag(k any) any {
	if alEq(k, alSym("f64")) {
		return 56
	} else if alEq(k, alSym("f32")) {
		return 88
	} else if alEq(k, alSym("i64")) {
		return 136
	} else if alEq(k, alSym("i32")) {
		return 184
	} else if alEq(k, alSym("u8")) {
		return 248
	} else if alEq(k, alSym("strbuf")) {
		return 208
	} else {
		return -1
	}
}

// Opcode string of an instruction (ops may be strings or symbols).
func xaAirPwfOp(ins any) any {
	o := xaAirInstOp(ins)
	if stringp(o) {
		return o
	} else {
		return alStr(o)
	}
}

// Single destination name of an instruction, else nil.
func xaAirPwfDst(ins any) any {
	ds := xaAirInstDsts(ins)
	if (pairp(ds) && (alTail(ds) == nil)) {
		return xaAirVDstName(alHead(ds))
	} else {
		return nil
	}
}

// SSA name of a `var` operand, else nil.
func xaAirPwfVar(op any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaAirVOpArg1(op)
	} else {
		return nil
	}
}

// Strictly read-only pure/load op allowlist for `ro-fns` (zero stores, atomics, calls, allocs, or TC writes).
func xaAirPwfRoOpP(op any) any {
	return alOr(
		alEqual(op, "h.const"),
		func() any {
			return alOr(
				alEqual(op, "h.refine"),
				func() any {
					return alOr(
						alEqual(op, "l.add"),
						func() any {
							return alOr(
								alEqual(op, "l.sub"),
								func() any {
									return alOr(
										alEqual(op, "l.mul"),
										func() any {
											return alOr(
												alEqual(op, "l.and"),
												func() any {
													return alOr(
														alEqual(op, "l.or"),
														func() any {
															return alOr(
																alEqual(op, "l.xor"),
																func() any {
																	return alOr(
																		alEqual(op, "l.shl"),
																		func() any {
																			return alOr(
																				alEqual(op, "l.shr"),
																				func() any {
																					return alOr(
																						alEqual(op, "l.sar"),
																						func() any {
																							return alOr(
																								alEqual(op, "l.neg"),
																								func() any {
																									return alOr(
																										alEqual(op, "l.not"),
																										func() any {
																											return alOr(
																												alEqual(op, "l.add.ovf"),
																												func() any {
																													return alOr(
																														alEqual(op, "l.sub.ovf"),
																														func() any {
																															return alOr(
																																alEqual(op, "l.mul.ovf"),
																																func() any {
																																	return alOr(
																																		alEqual(op, "l.add.c"),
																																		func() any {
																																			return alOr(
																																				alEqual(op, "l.sub.c"),
																																				func() any {
																																					return alOr(
																																						alEqual(op, "l.mulh"),
																																						func() any {
																																							return alOr(
																																								alEqual(op, "l.umulh"),
																																								func() any {
																																									return alOr(
																																										alEqual(op, "l.sdiv"),
																																										func() any {
																																											return alOr(
																																												alEqual(op, "l.srem"),
																																												func() any {
																																													return alOr(
																																														alEqual(op, "l.udiv"),
																																														func() any {
																																															return alOr(
																																																alEqual(op, "l.urem"),
																																																func() any {
																																																	return alOr(
																																																		alEqual(op, "l.eq"),
																																																		func() any {
																																																			return alOr(
																																																				alEqual(op, "l.ne"),
																																																				func() any {
																																																					return alOr(
																																																						alEqual(op, "l.lt"),
																																																						func() any {
																																																							return alOr(
																																																								alEqual(op, "l.le"),
																																																								func() any {
																																																									return alOr(
																																																										alEqual(op, "l.gt"),
																																																										func() any {
																																																											return alOr(
																																																												alEqual(op, "l.ge"),
																																																												func() any {
																																																													return alOr(
																																																														alEqual(op, "l.ult"),
																																																														func() any {
																																																															return alOr(
																																																																alEqual(op, "l.ule"),
																																																																func() any {
																																																																	return alOr(
																																																																		alEqual(op, "l.ugt"),
																																																																		func() any {
																																																																			return alOr(
																																																																				alEqual(op, "l.uge"),
																																																																				func() any {
																																																																					return alOr(
																																																																						alEqual(op, "l.select"),
																																																																						func() any {
																																																																							return alOr(
																																																																								alEqual(op, "l.copy"),
																																																																								func() any {
																																																																									return alOr(
																																																																										alEqual(op, "l.load"),
																																																																										func() any {
																																																																											return alOr(
																																																																												alEqual(op, "l.loadx"),
																																																																												func() any {
																																																																													return alOr(
																																																																														alEqual(op, "l.load.imm"),
																																																																														func() any {
																																																																															return alOr(
																																																																																alEqual(op, "l.tc.load"),
																																																																																func() any {
																																																																																	return alOr(
																																																																																		alEqual(op, "l.cpu.has"),
																																																																																		func() any {
																																																																																			return alOr(
																																																																																				alEqual(op, "l.fix.word"),
																																																																																				func() any {
																																																																																					return alOr(
																																																																																						alEqual(op, "l.val.bits"),
																																																																																						func() any {
																																																																																							return alOr(
																																																																																								alEqual(op, "l.tag"),
																																																																																								func() any {
																																																																																									return alOr(
																																																																																										alEqual(op, "l.untag"),
																																																																																										func() any {
																																																																																											return alOr(
																																																																																												alEqual(op, "l.i64.to.ptr"),
																																																																																												func() any {
																																																																																													return alOr(
																																																																																														alEqual(op, "l.ptr.to.i64"),
																																																																																														func() any {
																																																																																															return alOr(
																																																																																																alEqual(op, "l.ptr.add"),
																																																																																																func() any {
																																																																																																	return alOr(
																																																																																																		alEqual(op, "l.trunc"),
																																																																																																		func() any {
																																																																																																			return alOr(
																																																																																																				alEqual(op, "l.zext"),
																																																																																																				func() any {
																																																																																																					return alOr(
																																																																																																						alEqual(op, "l.sext"),
																																																																																																						func() any {
																																																																																																							return alOr(
																																																																																																								alEqual(op, "l.fadd"),
																																																																																																								func() any {
																																																																																																									return alOr(
																																																																																																										alEqual(op, "l.fsub"),
																																																																																																										func() any {
																																																																																																											return alOr(
																																																																																																												alEqual(op, "l.fmul"),
																																																																																																												func() any {
																																																																																																													return alOr(
																																																																																																														alEqual(op, "l.fdiv"),
																																																																																																														func() any {
																																																																																																															return alOr(
																																																																																																																alEqual(op, "l.fsqrt"),
																																																																																																																func() any {
																																																																																																																	return alOr(
																																																																																																																		alEqual(op, "l.ffloor"),
																																																																																																																		func() any {
																																																																																																																			return alOr(
																																																																																																																				alEqual(op, "l.fceil"),
																																																																																																																				func() any {
																																																																																																																					return alOr(
																																																																																																																						alEqual(op, "l.ftrunc"),
																																																																																																																						func() any {
																																																																																																																							return alOr(
																																																																																																																								alEqual(op, "l.fma"),
																																																																																																																								func() any {
																																																																																																																									return alOr(
																																																																																																																										alEqual(op, "l.fmsub"),
																																																																																																																										func() any {
																																																																																																																											return alOr(
																																																																																																																												alEqual(op, "l.fmin"),
																																																																																																																												func() any {
																																																																																																																													return alOr(
																																																																																																																														alEqual(op, "l.fmax"),
																																																																																																																														func() any {
																																																																																																																															return alOr(
																																																																																																																																alEqual(op, "l.fcmp"),
																																																																																																																																func() any {
																																																																																																																																	return alOr(
																																																																																																																																		alEqual(op, "l.cvt.i64.f64"),
																																																																																																																																		func() any {
																																																																																																																																			return alOr(
																																																																																																																																				alEqual(op, "l.cvt.f64.i64"),
																																																																																																																																				func() any {
																																																																																																																																					return alOr(
																																																																																																																																						alEqual(op, "l.cvt.f32.f64"),
																																																																																																																																						func() any {
																																																																																																																																							return alOr(
																																																																																																																																								alEqual(op, "l.cvt.f64.f32"),
																																																																																																																																								func() any {
																																																																																																																																									return alOr(
																																																																																																																																										alEqual(op, "l.bitcast"),
																																																																																																																																										func() any {
																																																																																																																																											return alOr(
																																																																																																																																												alEqual(op, "l.bits.f64"),
																																																																																																																																												func() any {
																																																																																																																																													return alOr(
																																																																																																																																														alEqual(op, "l.f64.bits"),
																																																																																																																																														func() any {
																																																																																																																																															return alOr(
																																																																																																																																																alEqual(op, "l.clz"),
																																																																																																																																																func() any {
																																																																																																																																																	return alOr(
																																																																																																																																																		alEqual(op, "l.ctz"),
																																																																																																																																																		func() any {
																																																																																																																																																			return alOr(
																																																																																																																																																				alEqual(op, "l.popcnt"),
																																																																																																																																																				func() any {
																																																																																																																																																					return alOr(
																																																																																																																																																						alEqual(op, "l.bswap"),
																																																																																																																																																						func() any {
																																																																																																																																																							return alOr(
																																																																																																																																																								alEqual(op, "l.rotr32"),
																																																																																																																																																								func() any {
																																																																																																																																																									return alOr(
																																																																																																																																																										alEqual(op, "l.nop"),
																																																																																																																																																										func() any {
																																																																																																																																																											return alAnd(
																																																																																																																																																												(alLen(op) >= 2),
																																																																																																																																																												func() any {
																																																																																																																																																													return alAnd(
																																																																																																																																																														stringEqAt(op, 0, "v."),
																																																																																																																																																														func() any {
																																																																																																																																																															return (alEqual(op, "v.load") ||
																																																																																																																																																																alEqual(op, "v.add") ||
																																																																																																																																																																alEqual(op, "v.sub") ||
																																																																																																																																																																alEqual(op, "v.mul") ||
																																																																																																																																																																alEqual(op, "v.div") ||
																																																																																																																																																																alEqual(op, "v.sqrt") ||
																																																																																																																																																																alEqual(op, "v.min") ||
																																																																																																																																																																alEqual(op, "v.max") ||
																																																																																																																																																																alEqual(op, "v.or") ||
																																																																																																																																																																alEqual(op, "v.and") ||
																																																																																																																																																																alEqual(op, "v.xor") ||
																																																																																																																																																																alEqual(op, "v.fma") ||
																																																																																																																																																																alEqual(op, "v.sdot") ||
																																																																																																																																																																alEqual(op, "v.f16.widen") ||
																																																																																																																																																																alEqual(op, "v.f16.narrow") ||
																																																																																																																																																																alEqual(op, "v.broadcast") ||
																																																																																																																																																																alEqual(op, "v.pack") ||
																																																																																																																																																																alEqual(op, "v.packh") ||
																																																																																																																																																																alEqual(op, "v.cmpeq") ||
																																																																																																																																																																alEqual(op, "v.cmpgt") ||
																																																																																																																																																																alEqual(op, "v.movemask") ||
																																																																																																																																																																alEqual(op, "v.reduce") ||
																																																																																																																																																																alEqual(op, "v.widen") ||
																																																																																																																																																																alEqual(op, "v.extract") ||
																																																																																																																																																																alEqual(op, "v.zeroupper"))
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
								},
							)
						},
					)
				},
			)
		},
	)
}

// Instructions that leave every proof intact: pure value computation, loads (including thread-context reads),
// plain stores and the inline ownership probes. Nothing here calls, allocates, reaches a GC safepoint, changes the
// thread context or an arena, or returns abnormally except by a noreturn trap.
func xaAirPwfSafeOpP(op any) any {
	return alOr(
		xaAirPwfRoOpP(op),
		func() any {
			return (alEqual(op, "l.store") || alEqual(op, "l.storex") || alEqual(op, "v.store"))
		},
	)
}

// True when instruction `ins` keeps every proof: an allowlisted op, or one of the inline TC-window probes.
func xaAirPwfSafeInstP(ins any) any {
	op := xaAirPwfOp(ins)
	if alEqual(op, "call.rt") {
		rtn := xaAirVCalleeName(xaAirInstArgs(ins))
		na := xaListLen(xaAirInstArgs(ins))
		return (((na == 1) && alEqual(rtn, "rt_w1d_hash_seed")) ||
			((na == 2) &&
				(alEqual(rtn, "rt_w1d_vec_writable") ||
					alEqual(rtn, "rt_w1d_in_nursery") ||
					alEqual(rtn, "rt_b_i64_vec_len") ||
					alEqual(rtn, "rt_b_i32_vec_len") ||
					alEqual(rtn, "rt_b_f64_vec_len") ||
					alEqual(rtn, "rt_b_f32_vec_len") ||
					alEqual(rtn, "rt_b_u8_vec_len"))) ||
			((na == 3) && (alEqual(rtn, "rt_b_i32_vec_ref") || alEqual(rtn, "rt_b_u8_vec_ref"))))
	} else {
		return xaAirPwfSafeOpP(op)
	}
}

// Count every `var` use in an operand worklist `stk` into map `m` (nested block-reference arguments, switch arms
// and any other list form included, so a count is never low).
func xaAirPwfUseStk(stk any, m any) any {
	if (stk == nil) {
		return m
	} else {
		o := alHead(stk)
		if (!pairp(o)) {
			return xaAirPwfUseStk(alTail(stk), m)
		} else if (alEq(alHead(o), alSym("var")) && pairp(alTail(o))) {
			return xaAirPwfUseStk(alTail(stk), xaObjWasmPpInc(m, nth(1, o)))
		} else {
			return xaAirPwfUseStk(xaAppendFast(o, alTail(stk)), m)
		}
	}
}

// Use counts of the instructions `i..n-1` of one block into map `m`.
func xaAirPwfUseInsts(insts any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirPwfUseInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaAirPwfUseStk(xaAirInstArgs(xaAirVInstAt(insts, i)), m),
		)
	}
}

// Use counts (instruction and terminator operands) of the blocks `b..nb-1` into map `m`.
func xaAirPwfUses(blocks any, b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		m1 := xaAirPwfUseInsts(insts, 0, xaAirVNinsts(insts), m)
		term := xaAirBlkTerm(blk)
		return xaAirPwfUses(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (term == nil) { return m1 }; return xaAirPwfUseStk(xaAirTermArgs(term), m1) }(),
		)
	}
}

// Map every instruction destination of the blocks `b..nb-1` to `(block-index . instruction)`.
func xaAirPwfDefs(blocks any, b any, nb any, insts any, i any, m any) any {
	if (i < xaAirVNinsts(insts)) {
		ins := xaAirVInstAt(insts, i)
		d := xaAirPwfDst(ins)
		return xaAirPwfDefs(
			blocks,
			b,
			nb,
			insts,
			alWrap((i + 1)),
			func() any { if (d == nil) { return m }; return alPut(m, d, alCons(alWrap((b - 1)), ins)) }(),
		)
	} else if (b >= nb) {
		return m
	} else {
		return xaAirPwfDefs(blocks, alWrap((b + 1)), nb, xaAirBlkInsts(alVecRef(blocks, b)), 0, m)
	}
}

// Defining instruction of the SSA name in operand `op` when its opcode is `want`, else nil.
func xaAirPwfDefOf(op any, want any, defs any) any {
	n := xaAirPwfVar(op)
	d := func() any { if (n == nil) { return nil }; return alGet(defs, n) }()
	if (pairp(d) && alEqual(xaAirPwfOp(alTail(d)), want)) {
		return alTail(d)
	} else {
		return nil
	}
}

// Record every `blk-ref` target named anywhere in operand worklist `stk` as irregular (reached by a transfer this
// pass does not model, so it never carries a proof).
func xaAirPwfIrrStk(stk any, blkidx any, m any) any {
	if (stk == nil) {
		return m
	} else {
		o := alHead(stk)
		if (!pairp(o)) {
			return xaAirPwfIrrStk(alTail(stk), blkidx, m)
		} else if alEq(alHead(o), alSym("blk-ref")) {
			t0 := alGet(blkidx, xaAirVOpArg1(o))
			return xaAirPwfIrrStk(
				alCons(nth(2, o), alTail(stk)),
				blkidx,
				func() any { if (t0 == nil) { return m }; return alPut(m, t0, true) }(),
			)
		} else {
			return xaAirPwfIrrStk(xaAppendFast(o, alTail(stk)), blkidx, m)
		}
	}
}

// Regular `jump`/`br` edges of block `b` as `(target-index arm args)` (arm 0 = jump, 1/2 = br true/false), or nil.
func xaAirPwfEdges(term any, b any, blkidx any) any {
	top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (alEqual(top, "jump") &&
		pairp(targs) &&
		(alTail(targs) == nil) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref"))) {
		return []any{[]any{alGet(blkidx, xaAirVOpArg1(alHead(targs))), 0, xaAirVOpArg2(alHead(targs))}}
	} else if (alEqual(top, "br") &&
		(xaListLen(targs) == 3) &&
		alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref"))) {
		return []any{
			[]any{alGet(blkidx, xaAirVOpArg1(nth(1, targs))), 1, xaAirVOpArg2(nth(1, targs))},
			[]any{alGet(blkidx, xaAirVOpArg1(nth(2, targs))), 2, xaAirVOpArg2(nth(2, targs))},
		}
	} else {
		return nil
	}
}

// Add the regular in-edges of block `b` (`edges`) to predecessor map `pm` (target -> list of `(pred arm args)`).
func xaAirPwfAddPreds(edges any, b any, pm any) any {
	if (edges == nil) {
		return pm
	} else {
		e := alHead(edges)
		tg := nth(0, e)
		old := alGet(pm, tg)
		return xaAirPwfAddPreds(
			alTail(edges),
			b,
			func() any { if (tg == nil) { return pm }; return alPut(pm, tg, alCons([]any{b, nth(1, e), nth(2, e)}, func() any { if (old == nil) { return nil }; return old }())) }(),
		)
	}
}

// Edges of a `switch` terminator `term` as `(target-index arm args)`, one per `sw-arm` and one for the default in
// operand order (arms 3, 4, ..., so a switch edge is never a site's in-place arm 1), or nil when an operand after the
// scrutinee is not a `sw-arm` or `blk-ref` of a known block.
func xaAirPwfSwEdges(term any, blkidx any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "switch") && pairp(xaAirTermArgs(term))) {
		return xaAirPwfSwOps(alTail(xaAirTermArgs(term)), 3, blkidx, nil)
	} else {
		return nil
	}
}

// Switch edges of the target operands `ops`, numbered from arm `k` (see xa-air-pwf-sw-edges).
func xaAirPwfSwOps(ops any, k any, blkidx any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		r := func() any {
			if (!pairp(o)) {
				return nil
			} else if alEq(xaAirVOpTag(o), alSym("blk-ref")) {
				return o
			} else if (alEq(xaAirVOpTag(o), alSym("sw-arm")) &&
				pairp(alTail(o)) &&
				pairp(alTail(alTail(o))) &&
				pairp(nth(2, o)) &&
				alEq(xaAirVOpTag(nth(2, o)), alSym("blk-ref"))) {
				return nth(2, o)
			} else {
				return nil
			}
		}()
		tg := func() any { if (r == nil) { return nil }; return alGet(blkidx, xaAirVOpArg1(r)) }()
		if (tg == nil) {
			return nil
		} else {
			return xaAirPwfSwOps(alTail(ops), alWrap((k + 1)), blkidx, alCons([]any{tg, k, xaAirVOpArg2(r)}, acc))
		}
	}
}

// True when some in-edge of `es` is a switch edge (arm 3 or more).
func xaAirPwfSwInP(es any) any {
	if (es == nil) {
		return nil
	} else if (nth(1, alHead(es)) >= 3) {
		return true
	} else {
		return xaAirPwfSwInP(alTail(es))
	}
}

// True when every in-edge of `es` is a switch edge from block `s`.
func xaAirPwfOneSwP(es any, s any) any {
	if (es == nil) {
		return true
	} else if ((nth(0, alHead(es)) == s) && (nth(1, alHead(es)) >= 3)) {
		return xaAirPwfOneSwP(alTail(es), s)
	} else {
		return nil
	}
}

// Irregular set `irr` with each block of `ks` (predecessor map `pm`) that a switch edge enters added, unless all its
// in-edges are switch edges of one block and it has no parameters. Such a target sees only that block's exit state on
// every in-edge, so its join never makes a flag and the rewrite never has to touch a `switch` terminator.
func xaAirPwfSwIrr(ks any, pm any, blocks any, irr any) any {
	if (ks == nil) {
		return irr
	} else {
		es := alGet(pm, alHead(ks))
		return xaAirPwfSwIrr(
			alTail(ks),
			pm,
			blocks,
			func() any {
				if (alTruthy(xaAirPwfSwInP(es)) &&
					(!((xaAirBlkParams(alVecRef(blocks, alHead(ks))) == nil) &&
						alTruthy(xaAirPwfOneSwP(es, nth(0, alHead(es))))))) {
					return alPut(irr, alHead(ks), true)
				} else {
					return irr
				}
			}(),
		)
	}
}

// Predecessor map and irregular-target set of the blocks `b..nb-1`: `(preds . irregular)`. Instruction operands that
// name blocks (case dispatch, catch entry) and terminators other than `jump`, `br` and `switch` make their targets
// irregular, and so does a switch edge into a block with parameters or another predecessor (xa-air-pwf-sw-irr).
func xaAirPwfCfg(blocks any, b any, nb any, blkidx any, pm any, irr any) any {
	if (b >= nb) {
		return alCons(pm, xaAirPwfSwIrr(mapKeys(pm), pm, blocks, irr))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		edges := xaAirPwfEdges(term, b, blkidx)
		sw := func() any { if ((term == nil) || pairp(edges)) { return nil }; return xaAirPwfSwEdges(term, blkidx) }()
		irr1 := xaAirPwfIrrInsts(insts, 0, xaAirVNinsts(insts), blkidx, irr)
		irr2 := func() any { if ((term == nil) || pairp(edges) || pairp(sw)) { return irr1 }; return xaAirPwfIrrStk(xaAirTermArgs(term), blkidx, irr1) }()
		return xaAirPwfCfg(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			xaAirPwfAddPreds(func() any { if pairp(edges) { return edges }; return sw }(), b, pm),
			irr2,
		)
	}
}

// Irregular targets named by the instruction operands `i..n-1` of one block.
func xaAirPwfIrrInsts(insts any, i any, n any, blkidx any, irr any) any {
	if (i >= n) {
		return irr
	} else {
		return xaAirPwfIrrInsts(
			insts,
			alWrap((i + 1)),
			n,
			blkidx,
			xaAirPwfIrrStk(xaAirInstArgs(xaAirVInstAt(insts, i)), blkidx, irr),
		)
	}
}

// The only `(pred arm args)` in-edge of block `b`, else nil.
func xaAirPwfSolePred(preds any, b any) any {
	ps := alGet(preds, b)
	if (pairp(ps) && (alTail(ps) == nil)) {
		return alHead(ps)
	} else {
		return nil
	}
}

// Condition SSA name of block `blk`'s `br` when its true arm and its false arm (to block `fname`) carry no
// arguments, else nil.
func xaAirPwfBrCond(blk any, fname any) any {
	term := xaAirBlkTerm(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if ((!(term == nil)) &&
		alEqual(alStr(xaAirTermOp(term)), "br") &&
		(xaListLen(targs) == 3) &&
		alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref")) &&
		(xaAirVOpArg2(nth(1, targs)) == nil) &&
		(xaAirVOpArg2(nth(2, targs)) == nil) &&
		alEqual(xaAirVOpArg1(nth(2, targs)), fname)) {
		return xaAirPwfVar(nth(0, targs))
	} else {
		return nil
	}
}

// True when block `blk` ends in the update's `sandbox != 2` check: `br (l.ne (l.tc.load sandbox) 2) _ FAIL`.
func xaAirPwfSbCheckP(blk any, fname any, defs any) any {
	c := xaAirPwfBrCond(blk, fname)
	ne := func() any { if (c == nil) { return nil }; return xaAirPwfDefOf([]any{alSym("var"), c}, "l.ne", defs) }()
	nargs := func() any { if (ne == nil) { return nil }; return xaAirInstArgs(ne) }()
	ld := func() any { if ((xaListLen(nargs) == 2) && alTruthy(xaAirOptLicmSinkImmIsP(nth(1, nargs), 2))) { return xaAirPwfDefOf(nth(0, nargs), "l.tc.load", defs) }; return nil }()
	largs := func() any { if (ld == nil) { return nil }; return xaAirInstArgs(ld) }()
	return ((xaListLen(largs) == 2) &&
		alEq(xaAirVOpTag(nth(0, largs)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, largs))), "i64") &&
		alEq(xaAirVOpTag(nth(1, largs)), alSym("imm-sym")) &&
		alEqual(alStr(xaAirVOpArg1(nth(1, largs))), "sandbox"))
}

// True when block `blk` is one of the two subtag guards on `v` of `xa-air-h2l-emit-subtag-guard`, branching to FAIL
// otherwise: `which` 'tag is `((l.val.bits v) & 7) == 5`, 'sub is `((l.load i64 v -5) & 248) == want`.
func xaAirPwfGuardP(blk any, fname any, v any, which any, want any, defs any) any {
	c := xaAirPwfBrCond(blk, fname)
	eqIns := func() any { if (c == nil) { return nil }; return xaAirPwfDefOf([]any{alSym("var"), c}, "l.eq", defs) }()
	eargs := func() any { if (eqIns == nil) { return nil }; return xaAirInstArgs(eqIns) }()
	andIns := func() any { if ((xaListLen(eargs) == 2) && alTruthy(xaAirOptLicmSinkImmIsP(nth(1, eargs), want))) { return xaAirPwfDefOf(nth(0, eargs), "l.and", defs) }; return nil }()
	aargs := func() any { if (andIns == nil) { return nil }; return xaAirInstArgs(andIns) }()
	src := func() any {
		if ((xaListLen(aargs) == 2) &&
			alTruthy(xaAirOptLicmSinkImmIsP(
				nth(1, aargs),
				func() any { if alEq(which, alSym("tag")) { return 7 }; return 248 }(),
			))) {
			return xaAirPwfDefOf(
				nth(0, aargs),
				func() any { if alEq(which, alSym("tag")) { return "l.val.bits" }; return "l.load" }(),
				defs,
			)
		} else {
			return nil
		}
	}()
	sargs := func() any { if (src == nil) { return nil }; return xaAirInstArgs(src) }()
	if (src == nil) {
		return nil
	} else if alEq(which, alSym("tag")) {
		return alEqual(xaAirPwfVar(nth(0, sargs)), v)
	} else {
		return alAnd(
			(xaListLen(sargs) == 3),
			func() any {
				return alAnd(
					alEqual(xaAirPwfVar(nth(1, sargs)), v),
					func() any {
						return xaAirOptLicmSinkImmIsP(nth(2, sargs), -5)
					},
				)
			},
		)
	}
}

// Container kind of the update whose cold block `blk` calls an inline FBIP routine on `v`, else nil.
func xaAirPwfFailKind(insts any, i any, n any, v any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		args := xaAirInstArgs(ins)
		k := func() any { if alEqual(xaAirPwfOp(ins), "call.rt") { return xaAirPwfRtKind(xaAirVCalleeName(args)) }; return nil }()
		if ((!(k == nil)) && pairp(alTail(args)) && alEqual(xaAirPwfVar(nth(1, args)), v)) {
			return k
		} else {
			return xaAirPwfFailKind(insts, alWrap((i + 1)), n, v)
		}
	}
}

// Pure guard computations the rewrite may skip (it never skips a store, call or trapping op).
func xaAirPwfSkipOpP(ins any) any {
	op := xaAirPwfOp(ins)
	return (alEqual(op, "l.val.bits") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.load") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "h.const") ||
		(alEqual(op, "call.rt") && alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_vec_writable")))
}

// True when every instruction `i..n-1` of a skipped block is a pure guard computation whose value is used only
// inside the skipped blocks (`uses` counts the whole function, `lu` the skipped blocks).
func xaAirPwfSkipInstsOkP(insts any, i any, n any, uses any, lu any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(insts, i)
		d := xaAirPwfDst(ins)
		return alAnd(
			xaAirPwfSkipOpP(ins),
			func() any {
				return alAnd(
					(!(d == nil)),
					func() any {
						return alAnd(
							alEqual(alGet(uses, d), alGet(lu, d)),
							func() any {
								return xaAirPwfSkipInstsOkP(insts, alWrap((i + 1)), n, uses, lu)
							},
						)
					},
				)
			},
		)
	}
}

// Use counts restricted to the blocks `bs` (instructions and terminators).
func xaAirPwfLocalUses(blocks any, bs any, m any) any {
	if (bs == nil) {
		return m
	} else {
		blk := alVecRef(blocks, alHead(bs))
		insts := xaAirBlkInsts(blk)
		m1 := xaAirPwfUseInsts(insts, 0, xaAirVNinsts(insts), m)
		return xaAirPwfLocalUses(blocks, alTail(bs), xaAirPwfUseStk(xaAirTermArgs(xaAirBlkTerm(blk)), m1))
	}
}

// True when every block of `bs` passes `xa-air-pwf-skip-insts-ok-p`.
func xaAirPwfSkipOkP(blocks any, bs any, uses any, lu any) any {
	if (bs == nil) {
		return true
	} else if alTruthy(func() any {
		insts := xaAirBlkInsts(alVecRef(blocks, alHead(bs)))
		return xaAirPwfSkipInstsOkP(insts, 0, xaAirVNinsts(insts), uses, lu)
	}()) {
		return xaAirPwfSkipOkP(blocks, alTail(bs), uses, lu)
	} else {
		return nil
	}
}

// Walk back from the probe block W through its subtag guards on `v` (when present) to the block H whose `br` checks
// `sandbox != 2`: every hop is a sole in-edge on a guard's true arm and every false arm reaches FAIL. Returns the
// site `(h w p f v kind guards)` when the skipped blocks are clean, else nil.
func xaAirPwfSiteH(blocks any, w any, p any, f any, v any, kind any, preds any, defs any, uses any) any {
	fname := xaAirBlkName(alVecRef(blocks, f))
	e1 := xaAirPwfSolePred(preds, w)
	x := func() any { if (pairp(e1) && (nth(1, e1) == 1)) { return nth(0, e1) }; return nil }()
	subP := alAnd(
		(!(x == nil)),
		func() any {
			return xaAirPwfGuardP(alVecRef(blocks, x), fname, v, alSym("sub"), xaAirPwfSubtag(kind), defs)
		},
	)
	e2 := func() any { if alTruthy(subP) { return xaAirPwfSolePred(preds, x) }; return nil }()
	g1 := func() any {
		if (pairp(e2) &&
			(nth(1, e2) == 1) &&
			alTruthy(xaAirPwfGuardP(alVecRef(blocks, nth(0, e2)), fname, v, alSym("tag"), 5, defs))) {
			return nth(0, e2)
		} else {
			return nil
		}
	}()
	e3 := func() any { if (g1 == nil) { return nil }; return xaAirPwfSolePred(preds, g1) }()
	h := func() any {
		if (x == nil) {
			return nil
		} else if (!alTruthy(subP)) {
			if alTruthy(xaAirPwfSbCheckP(alVecRef(blocks, x), fname, defs)) {
				return x
			} else {
				return nil
			}
		} else if (pairp(e3) &&
			(nth(1, e3) == 1) &&
			alTruthy(xaAirPwfSbCheckP(alVecRef(blocks, nth(0, e3)), fname, defs))) {
			return nth(0, e3)
		} else {
			return nil
		}
	}()
	guards := func() any { if alTruthy(subP) { return []any{g1, x} }; return nil }()
	skip := alCons(w, guards)
	if ((!(h == nil)) &&
		(!(h == w)) &&
		(!(h == p)) &&
		alTruthy(xaAirPwfSkipOkP(blocks, skip, uses, xaAirPwfLocalUses(blocks, skip, map[any]any{})))) {
		return []any{h, w, p, f, v, kind, guards}
	} else {
		return nil
	}
}

// Update site whose ownership probe ends block `w`: its last two instructions are `own = rt_w1d_vec_writable(obj)`,
// `c = own != 0` and its `br c P FAIL` reaches the in-place block P (W its sole predecessor) and the cold FAIL block
// that calls the update's FBIP routine on the same container. Returns the site record, else nil.
func xaAirPwfSite(blocks any, w any, preds any, defs any, uses any, blkidx any) any {
	blk := alVecRef(blocks, w)
	insts := xaAirBlkInsts(blk)
	ni := xaAirVNinsts(insts)
	term := xaAirBlkTerm(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	brP := ((ni >= 2) &&
		alEqual(alStr(xaAirTermOp(term)), "br") &&
		(xaListLen(targs) == 3) &&
		alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref")))
	ownIns := func() any { if alTruthy(brP) { return xaAirVInstAt(insts, alWrap((ni - 2))) }; return nil }()
	tstIns := func() any { if alTruthy(brP) { return xaAirVInstAt(insts, alWrap((ni - 1))) }; return nil }()
	oargs := func() any { if alTruthy(brP) { return xaAirInstArgs(ownIns) }; return nil }()
	targs2 := func() any { if alTruthy(brP) { return xaAirInstArgs(tstIns) }; return nil }()
	probeP := alAnd(
		brP,
		func() any {
			return alAnd(
				alEqual(xaAirPwfOp(ownIns), "call.rt"),
				func() any {
					return alAnd(
						(xaListLen(oargs) == 2),
						func() any {
							return alAnd(
								alEqual(xaAirVCalleeName(oargs), "rt_w1d_vec_writable"),
								func() any {
									return alAnd(
										alEqual(xaAirPwfOp(tstIns), "l.ne"),
										func() any {
											return alAnd(
												(xaListLen(targs2) == 2),
												func() any {
													return alAnd(
														alEqual(xaAirPwfVar(nth(0, targs2)), xaAirPwfDst(ownIns)),
														func() any {
															return alAnd(
																xaAirOptLicmSinkImmIsP(nth(1, targs2), 0),
																func() any {
																	return alEqual(xaAirPwfVar(nth(0, targs)), xaAirPwfDst(tstIns))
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
	subIns := func() any { if alTruthy(probeP) { return xaAirPwfDefOf(nth(1, oargs), "l.sub", defs) }; return nil }()
	sargs := func() any { if (subIns == nil) { return nil }; return xaAirInstArgs(subIns) }()
	vbIns := func() any { if ((xaListLen(sargs) == 2) && alTruthy(xaAirOptLicmSinkImmIsP(nth(1, sargs), 5))) { return xaAirPwfDefOf(nth(0, sargs), "l.val.bits", defs) }; return nil }()
	v := func() any { if (vbIns == nil) { return nil }; return xaAirPwfVar(alHead(xaAirInstArgs(vbIns))) }()
	p := func() any { if (v == nil) { return nil }; return alGet(blkidx, xaAirVOpArg1(nth(1, targs))) }()
	f := func() any { if (v == nil) { return nil }; return alGet(blkidx, xaAirVOpArg1(nth(2, targs))) }()
	fins := func() any { if (f == nil) { return nil }; return xaAirBlkInsts(alVecRef(blocks, f)) }()
	kind := func() any { if (f == nil) { return nil }; return xaAirPwfFailKind(fins, 0, xaAirVNinsts(fins), v) }()
	pe := func() any { if (kind == nil) { return nil }; return xaAirPwfSolePred(preds, p) }()
	if (pairp(pe) &&
		(nth(0, pe) == w) &&
		(!(p == f)) &&
		(xaAirVOpArg2(nth(1, targs)) == nil) &&
		(xaAirVOpArg2(nth(2, targs)) == nil) &&
		(xaAirBlkParams(alVecRef(blocks, p)) == nil)) {
		return xaAirPwfSiteH(blocks, w, p, f, v, kind, preds, defs, uses)
	} else {
		return nil
	}
}

// Update sites of the blocks `b..nb-1` (see `xa-air-pwf-site`).
func xaAirPwfSites(blocks any, b any, nb any, preds any, defs any, uses any, blkidx any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		s := xaAirPwfSite(blocks, b, preds, defs, uses, blkidx)
		return xaAirPwfSites(
			blocks,
			alWrap((b + 1)),
			nb,
			preds,
			defs,
			uses,
			blkidx,
			func() any { if (s == nil) { return acc }; return alCons(s, acc) }(),
		)
	}
}

// True when some block of `b..nb-1` ends with an ownership probe and its test (the cheap pre-screen).
func xaAirPwfAnyProbeP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		n := xaAirVNinsts(insts)
		ins := func() any { if (n >= 2) { return xaAirVInstAt(insts, alWrap((n - 2))) }; return nil }()
		if ((!(ins == nil)) &&
			alEqual(xaAirPwfOp(ins), "call.rt") &&
			alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_vec_writable")) {
			return true
		} else {
			return xaAirPwfAnyProbeP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// True when instruction `ins` keeps every proof: an allowlisted op, an inline TC-window probe, or a direct
// call to a strictly read-only zero-store zero-alloc leaf function in `ro-fns` (which cannot alter sandbox,
// arena depth, GC state, or any object header/address).
func xaAirPwfSafeInstRoP(ins any, roFns any) any {
	op := xaAirPwfOp(ins)
	if (alEqual(op, "call") && (!(roFns == nil))) {
		args := xaAirInstArgs(ins)
		return (pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
			alHas(roFns, alStr(xaAirVOpArg1(alHead(args)))))
	} else {
		return xaAirPwfSafeInstP(ins)
	}
}

// Collect module functions that are transitively strictly read-only zero-store zero-alloc (`ro-fns`).
func xaAirPwfRoFns(fns any, acc any) any {
	_ = acc
	return xaAirPwfRoFnsGfp(fns)
}

// Exit proofs of a block from its entry proofs: any instruction outside the allowlist drops them all (proofs are only
// ever added on edges, so the walk can stop there), and an allowlisted one drops any proof of the name it defines.
func xaAirPwfXfer(insts any, i any, n any, st any, roFns any) any {
	if (i >= n) {
		return st
	} else if alTruthy(xaAirPwfSafeInstRoP(xaAirVInstAt(insts, i), roFns)) {
		return xaAirPwfXfer(
			insts,
			alWrap((i + 1)),
			n,
			xaAirPwfKill(st, xaAirPwfDst(xaAirVInstAt(insts, i))),
			roFns,
		)
	} else {
		return map[any]any{}
	}
}

// Proofs `st` without any proof of the SSA name `k` (a name being bound anew).
func xaAirPwfKill(st any, k any) any {
	if ((!(k == nil)) && alHas(st, k)) {
		return alDel(st, k)
	} else {
		return st
	}
}

// Proofs on the in-edge `(pred arm args)`: the predecessor's exit proofs, plus the site container proven of its kind
// on the in-place (true) arm of a site's probe block.
func xaAirPwfEdgeSt(e any, exits any, wsite any) any {
	p := nth(0, e)
	st := alGet(exits, p)
	site := alGet(wsite, p)
	if (st == nil) {
		return map[any]any{}
	} else if (pairp(site) && (nth(1, e) == 1)) {
		return alPut(st, nth(4, site), alCons(nth(5, site), true))
	} else {
		return st
	}
}

// Edge states of the in-edges `es`, in order.
func xaAirPwfEdgeSts(es any, exits any, wsite any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaAirPwfEdgeSts(alTail(es), exits, wsite, alCons(xaAirPwfEdgeSt(alHead(es), exits, wsite), acc))
	}
}

// True when every edge state of `sts` maps key `k` to proof `pv`.
func xaAirPwfAllSameP(sts any, k any, pv any) any {
	if (sts == nil) {
		return true
	} else if alEqual(alGet(alHead(sts), k), pv) {
		return xaAirPwfAllSameP(alTail(sts), k, pv)
	} else {
		return nil
	}
}

// Keys of `ks` whose proof in `st0` is identical in every other edge state `sts`, added to `acc`.
func xaAirPwfMeetKeys(ks any, st0 any, sts any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaAirPwfMeetKeys(
			alTail(ks),
			st0,
			sts,
			func() any { if alTruthy(xaAirPwfAllSameP(sts, k, alGet(st0, k))) { return alPut(acc, k, alGet(st0, k)) }; return acc }(),
		)
	}
}

// Proof on in-edge `e` (edge state `st`) of the join value `j`: argument `j` of the edge for a parameter index (only
// `var` arguments carry one), the value itself for an SSA name that flows into the join unchanged.
func xaAirPwfArgProof(e any, j any, st any) any {
	if stringp(j) {
		return alGet(st, j)
	} else {
		a := nth(j, nth(2, e))
		if alEq(xaAirVOpTag(a), alSym("var")) {
			return alGet(st, xaAirVOpArg1(a))
		} else {
			return nil
		}
	}
}

// Mode of a join value (`xa-air-pwf-arg-proof`) from its per-edge proofs: `(yes kind)` when proven of one kind on every edge,
// `(flag kind)` when proven or flagged of one kind on some edges, else nil.
func xaAirPwfParamMode(es any, sts any, j any, kind any, allYes any, any_2 any) any {
	if (es == nil) {
		if (alTruthy(any_2) && alTruthy(allYes)) {
			return []any{alSym("yes"), kind}
		} else if alTruthy(any_2) {
			return []any{alSym("flag"), kind}
		} else {
			return nil
		}
	} else {
		pf := xaAirPwfArgProof(alHead(es), j, alHead(sts))
		if (pf == nil) {
			return xaAirPwfParamMode(alTail(es), alTail(sts), j, kind, nil, any_2)
		} else if (alTruthy(any_2) && (!(alEq(alHead(pf), kind)))) {
			return nil
		} else {
			return xaAirPwfParamMode(
				alTail(es),
				alTail(sts),
				j,
				alHead(pf),
				alAnd(allYes, func() any { return alEq(alTail(pf), true) }),
				true,
			)
		}
	}
}

// Edge arguments `((edge-key . operand) ...)` of a new flag for join value `j` of kind `kind`: 1 when the edge proves
// the container, the incoming flag when it flags it, else 0.
func xaAirPwfFlagArgs(es any, sts any, j any, kind any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		e := alHead(es)
		pf := xaAirPwfArgProof(e, j, alHead(sts))
		op := func() any {
			if ((pf == nil) || (!(alEq(alHead(pf), kind)))) {
				return []any{alSym("imm-i"), 0}
			} else if alEq(alTail(pf), true) {
				return []any{alSym("imm-i"), 1}
			} else {
				return []any{alSym("var"), alTail(pf)}
			}
		}()
		return xaAirPwfFlagArgs(
			alTail(es),
			alTail(sts),
			j,
			kind,
			alCons(alCons(xaAirPwfEkey(nth(0, e), nth(1, e)), op), acc),
		)
	}
}

// Edge key of arm `arm` (0 jump, 1/2 br true/false) of block `p`.
func xaAirPwfEkey(p any, arm any) any {
	return alCat(alStr(p), alCat(":", alStr(arm)))
}

// Fresh name `pfx<n>` unused by the function's value table and block index; `fl` is `(n flags valtbl blkidx memo)`.
// Returns `(name . fl)`.
func xaAirPwfFresh(pfx any, fl any) any {
	nm := alCat(pfx, alStr(nth(0, fl)))
	fl1 := alCons(alWrap((nth(0, fl) + 1)), alTail(fl))
	if ((!(alGet(nth(2, fl), nm) == nil)) || (!(alGet(nth(3, fl), nm) == nil))) {
		return xaAirPwfFresh(pfx, fl1)
	} else {
		return alCons(nm, fl1)
	}
}

// Mode `mode` of a join value at a cycle header (`hdr`), where every proof becomes a flag: `(yes kind)` turns into
// `(flag kind)`, so xa-air-pwf-uncarry-fn can always revoke it.
func xaAirPwfHdrMode(mode any, hdr any) any {
	if (alTruthy(hdr) && pairp(mode) && alEq(alHead(mode), alSym("yes"))) {
		return []any{alSym("flag"), nth(1, mode)}
	} else {
		return mode
	}
}

// Proofs of the parameters `params` (from index `j`) of join `b` added to `st`, creating flags as needed: `(st . fl)`.
// A parameter without a proof on every edge loses any proof of its name (it is bound anew here).
func xaAirPwfJoinParams(b any, params any, j any, es any, sts any, st any, fl any, hdr any) any {
	if (params == nil) {
		return alCons(st, fl)
	} else {
		q := alHead(params)
		mode := func() any { if alEqual(alStr(xaAirVParamType(q)), "val") { return xaAirPwfHdrMode(xaAirPwfParamMode(es, sts, j, nil, true, nil), hdr) }; return nil }()
		if (mode == nil) {
			return xaAirPwfJoinParams(
				b,
				alTail(params),
				alWrap((j + 1)),
				es,
				sts,
				xaAirPwfKill(st, xaAirVParamName(q)),
				fl,
				hdr,
			)
		} else if alEq(alHead(mode), alSym("yes")) {
			return xaAirPwfJoinParams(
				b,
				alTail(params),
				alWrap((j + 1)),
				es,
				sts,
				alPut(st, xaAirVParamName(q), alCons(nth(1, mode), true)),
				fl,
				hdr,
			)
		} else {
			nf := xaAirPwfNewFlag(b, j, mode, es, sts, fl)
			return xaAirPwfJoinParams(
				b,
				alTail(params),
				alWrap((j + 1)),
				es,
				sts,
				alPut(st, xaAirVParamName(q), alCons(nth(1, mode), alHead(nf))),
				alTail(nf),
				hdr,
			)
		}
	}
}

// New flag for join value `j` (parameter index or SSA name) of block `b` in mode `mode`: `(name . fl)`. The name is
// memoized by block and join value, so both walks name the flag of one join alike.
func xaAirPwfNewFlag(b any, j any, mode any, es any, sts any, fl any) any {
	key := alCat(alStr(b), func() any { if stringp(j) { return alCat(" v", j) }; return alCat(" p", alStr(j)) }())
	old := alGet(nth(4, fl), key)
	nr := func() any { if (old == nil) { return xaAirPwfFresh("pwf_", fl) }; return alCons(old, fl) }()
	fl1 := alTail(nr)
	rec := []any{alHead(nr), b, nth(1, mode), xaAirPwfFlagArgs(es, sts, j, nth(1, mode), nil)}
	return alCons(alHead(nr), []any{
		nth(0, fl1),
		alCons(rec, nth(1, fl1)),
		nth(2, fl1),
		nth(3, fl1),
		alPut(nth(4, fl1), key, alHead(nr)),
	})
}

// Proofs of the values `ks` that reach join `b` unchanged but with differing proofs on its edges (any proof at a
// cycle header `hdr`), added to `st`: a value proven or flagged with one kind on some edges gets a fresh flag.
// Returns `(st . fl)`.
func xaAirPwfJoinVals(b any, ks any, es any, sts any, st any, fl any, hdr any) any {
	if (ks == nil) {
		return alCons(st, fl)
	} else {
		mode := xaAirPwfHdrMode(xaAirPwfParamMode(es, sts, alHead(ks), nil, true, nil), hdr)
		if (pairp(mode) && alEq(alHead(mode), alSym("flag"))) {
			nf := xaAirPwfNewFlag(b, alHead(ks), mode, es, sts, fl)
			return xaAirPwfJoinVals(
				b,
				alTail(ks),
				es,
				sts,
				alPut(st, alHead(ks), alCons(nth(1, mode), alHead(nf))),
				alTail(nf),
				hdr,
			)
		} else {
			return xaAirPwfJoinVals(b, alTail(ks), es, sts, st, fl, hdr)
		}
	}
}

// Keys of the edge states `sts` missing from `base` (the values whose proofs differ between the edges).
func xaAirPwfCandKeys(sts any, base any, acc any) any {
	if (sts == nil) {
		return acc
	} else {
		return xaAirPwfCandKeys(alTail(sts), base, xaAirOptLicmOptionalLoop(mapKeys(alHead(sts)), base, acc))
	}
}

// Entry proofs of the non-barrier join `b` (in-edges `es`) and the flags it creates: `(st . fl)`. A value proven
// identically on every edge keeps its proof; one proven or flagged on only some edges, and every container
// parameter with a proof on some edge, gets a flag instead. At a cycle header (`hdr`, the second walk's dominance
// data) every proof is a flag, since a back edge's state is the first walk's exit state of its source block, and only
// a value defined in a block that strictly dominates `b` keeps one: a parameter of `b` is bound anew by each edge and
// a value defined inside the cycle is defined anew on each trip, so their back-edge proofs describe stale values.
func xaAirPwfJoin(b any, params any, es any, exits any, wsite any, fl any, hdr any) any {
	sts := xaAirPwfEdgeSts(es, exits, wsite, nil)
	st0 := alHead(sts)
	base := func() any { if alTruthy(hdr) { return map[any]any{} }; return xaAirPwfMeetKeys(mapKeys(st0), st0, alTail(sts), map[any]any{}) }()
	ks := mapKeys(xaAirPwfCandKeys(sts, base, map[any]any{}))
	vr := xaAirPwfJoinVals(
		b,
		func() any { if alTruthy(hdr) { return xaAirPwfOuterKeys(ks, b, hdr, nil) }; return ks }(),
		es,
		sts,
		base,
		fl,
		hdr,
	)
	return xaAirPwfJoinParams(b, params, 0, es, sts, alHead(vr), alTail(vr), hdr)
}

// The names of `ks` defined in a block that strictly dominates block `b` (`dom` = `(def-blocks . idom)`), consed onto
// `acc`.
func xaAirPwfOuterKeys(ks any, b any, dom any, acc any) any {
	if (ks == nil) {
		return acc
	} else if alTruthy(func() any {
		db := alGet(alHead(dom), alHead(ks))
		return alAnd(
			(!(db == nil)),
			func() any {
				return alAnd((!(db == b)), func() any { return xaAirVDomP(db, b, alTail(dom)) })
			},
		)
	}()) {
		return xaAirPwfOuterKeys(alTail(ks), b, dom, alCons(alHead(ks), acc))
	} else {
		return xaAirPwfOuterKeys(alTail(ks), b, dom, acc)
	}
}

// Map from every SSA name of the blocks `b..nb-1` (block parameters and instruction destinations) to its block.
func xaAirPwfDefBlks(blocks any, b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		return xaAirPwfDefBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirPwfDefInsts(xaAirBlkInsts(blk), 0, b, xaAirOptJtParamsPut(xaAirBlkParams(blk), b, m)),
		)
	}
}

// Map `m` with the destination of each instruction of `insts` (from index `i`) mapped to block `b`.
func xaAirPwfDefInsts(insts any, i any, b any, m any) any {
	if (i >= xaAirVNinsts(insts)) {
		return m
	} else {
		d := xaAirPwfDst(xaAirVInstAt(insts, i))
		return xaAirPwfDefInsts(
			insts,
			alWrap((i + 1)),
			b,
			func() any { if (d == nil) { return m }; return alPut(m, d, b) }(),
		)
	}
}

// Map from block index to the list of its predecessor blocks, from the in-edge map `preds` over the blocks `ks`.
func xaAirPwfPredBlks(ks any, preds any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirPwfPredBlks(
			alTail(ks),
			preds,
			alPut(m, alHead(ks), xaFfiCstrUcLbls(alGet(preds, alHead(ks)), nil)),
		)
	}
}

// Dominance data of the second walk: `(def-blocks . idom)` over the reverse post-order `rr` (`(rpo . ranks)`).
func xaAirPwfDomInfo(rr any, blocks any, nb any, preds any) any {
	return alCons(xaAirPwfDefBlks(blocks, 0, nb, map[any]any{}), xaAirVComputeIdomLoop(
		alHead(rr),
		xaAirPwfPredBlks(mapKeys(preds), preds, map[any]any{}),
		alPut(map[any]any{}, 0, 0),
		xaAirOptRnMap(alHead(rr), alTail(rr)),
	))
}

// True when some in-edge of `es` comes from a block that is unreachable or not strictly earlier in reverse
// post-order than the block of rank `rb` (a retreating edge into a cycle header).
func xaAirPwfRetreatP(es any, rb any, rn any) any {
	if (es == nil) {
		return nil
	} else if alTruthy(func() any {
		rp := xaAirOptRnGet(rn, nth(0, alHead(es)))
		return ((rp == nil) || (rb == nil) || (rp >= rb))
	}()) {
		return true
	} else {
		return xaAirPwfRetreatP(alTail(es), rb, rn)
	}
}

// True when some in-edge of `es` comes from a block with no reverse post-order rank (unreachable from the entry).
func xaAirPwfUnreachP(es any, rn any) any {
	if (es == nil) {
		return nil
	} else if (xaAirOptRnGet(rn, nth(0, alHead(es))) == nil) {
		return true
	} else {
		return xaAirPwfUnreachP(alTail(es), rn)
	}
}

// Barrier blocks start with no proofs: the entry, exception handlers, targets of unmodelled transfers and blocks
// with an unreachable predecessor (cycle headers only in the first walk, see xa-air-pwf-walk).
func xaAirPwfBarrierP(b any, blk any, es any, irr any, rn any) any {
	return alOr(
		(b == 0),
		func() any {
			return alOr(
				(es == nil),
				func() any {
					return alOr(
						alHas(irr, b),
						func() any {
							return alOr(
								xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"),
								func() any {
									return xaAirPwfUnreachP(es, rn)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Count of GPR-class header parameters in `ps` (excluding FP/SIMD parameters `f64`/`f32`/`(vec ...)`).
// local
func xaAirPwfGpCnt(ps any, n int64) int64 {
	if (ps == nil) {
		return n
	} else {
		ty := xaAirVParamType(alHead(ps))
		return xaAirPwfGpCnt(
			alTail(ps),
			func() any { if (pairp(ty) || alEqual(alStr(ty), "f64") || alEqual(alStr(ty), "f32")) { return n }; return alWrap((n + 1)) }(),
		)
	}
}

// True when parameter list `ps` carries at least one packed-vector container (`u8/i32/i64/f64/f32-vec`).
// local
func xaAirPwfHasPvecP(ps any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(func() any {
		p := alHead(ps)
		return alAnd(pairp(alTail(alTail(p))), func() any { return xaAirOptLicmPvecKindP(nth(2, p)) })
	}()) {
		return true
	} else {
		return xaAirPwfHasPvecP(alTail(ps))
	}
}

// True when the second/third walks may carry proofs into cycle header `blk` (block `b`): up to 6 total params, or
// outside writable-versioned pairs up to 9 GPR params (up to 12 GPR params for packed-vector loops), or a header of
// `ev` (xa-air-pwf-every-hdrs: an update runs on every trip). Keeps 10+ GPR rare-flush strbuf encoders spill-free
// while hoisting writability checks out of wide packed-vector fill/encode loops even with non-writing back-edges.
func xaAirPwfCarryOkP(blk any, b any, es any, blocks any, ev any) any {
	ps := xaAirBlkParams(blk)
	np := xaListLen(ps)
	if (np <= 6) {
		return true
	} else if alHas(ev, b) {
		return true
	} else if alTruthy(xaAirPwfVersionedP(blk, es, blocks)) {
		return nil
	} else {
		ngp := xaAirPwfGpCnt(ps, 0)
		return alOr(
			(ngp <= 9),
			func() any {
				return alAnd((ngp <= 12), func() any { return xaAirPwfHasPvecP(ps) })
			},
		)
	}
}

// Source blocks of the retreating in-edges of `es` into the block of rank `rb` (its latches), consed onto `acc`.
func xaAirPwfLatches(es any, rb any, rn any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		rp := xaAirOptRnGet(rn, nth(0, alHead(es)))
		return xaAirPwfLatches(
			alTail(es),
			rb,
			rn,
			func() any { if ((rp == nil) || (rb == nil) || (rp >= rb)) { return alCons(nth(0, alHead(es)), acc) }; return acc }(),
		)
	}
}

// Successor map (block -> list) of the modelled edges of the predecessor map `preds` over its target blocks `ks`.
func xaAirPwfSuccMap(ks any, preds any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirPwfSuccMap(alTail(ks), preds, xaAirPwfSuccAdd(alGet(preds, alHead(ks)), alHead(ks), m))
	}
}

// Map `m` with block `tg` added to the successor list of the source of each in-edge of `es`.
func xaAirPwfSuccAdd(es any, tg any, m any) any {
	if (es == nil) {
		return m
	} else {
		old := alGet(m, nth(0, alHead(es)))
		return xaAirPwfSuccAdd(
			alTail(es),
			tg,
			alPut(m, nth(0, alHead(es)), alCons(tg, func() any { if (old == nil) { return nil }; return old }())),
		)
	}
}

// True when a walk over `succ` from the worklist `wl` reaches a latch of the set `ls` without passing a site check
// block of the set `hs` or the header `b`: some trip of `b`'s cycle then runs no update. `seen` holds visited blocks.
func xaAirPwfAvoidP(wl any, b any, hs any, ls any, succ any, seen any) any {
	if (wl == nil) {
		return nil
	} else {
		x := alHead(wl)
		if (alHas(hs, x) || alHas(seen, x)) {
			return xaAirPwfAvoidP(alTail(wl), b, hs, ls, succ, seen)
		} else if alHas(ls, x) {
			return true
		} else if (x == b) {
			return xaAirPwfAvoidP(alTail(wl), b, hs, ls, succ, seen)
		} else {
			return xaAirPwfAvoidP(xaRevPrepend(alGet(succ, x), alTail(wl)), b, hs, ls, succ, alPut(seen, x, true))
		}
	}
}

// True when some in-edge of `es` comes from a writable-versioning dispatch block (`lv-wdisp`).
func xaAirPwfDispInP(es any, blocks any) any {
	if (es == nil) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, nth(0, alHead(es)))), "lv-wdisp")) {
		return true
	} else {
		return xaAirPwfDispInP(alTail(es), blocks)
	}
}

// True when cycle header `blk` (in-edges `es`) heads a loop of a writable-versioned pair (xa-air-opt-loop-bce-apply):
// the forced fast clone (`lv-wfh`) or the original loop its `lv-wdisp` dispatch falls back to. The clone runs without
// checks, and a flag carried by the rarely run original only adds register pressure to the function it shares.
func xaAirPwfVersionedP(blk any, es any, blocks any) any {
	return alOr(
		xaAirVHasAttrP(xaAirBlkAttrs(blk), "lv-wfh"),
		func() any {
			return xaAirPwfDispInP(es, blocks)
		},
	)
}

// Set of the cycle headers of `rpo` with more than six parameters, outside writable-versioned pairs, whose every trip
// runs an update site's checks (no path from the header to a latch avoids the check blocks `hs`, xa-air-pwf-avoid-p),
// added to `acc`.
func xaAirPwfEveryHdrs(rpo any, blocks any, preds any, rn any, hs any, succ any, acc any) any {
	if (rpo == nil) {
		return acc
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		es := alGet(preds, b)
		rb := xaAirOptRnGet(rn, b)
		return xaAirPwfEveryHdrs(
			alTail(rpo),
			blocks,
			preds,
			rn,
			hs,
			succ,
			func() any {
				if ((xaListLen(xaAirBlkParams(blk)) > 6) &&
					pairp(es) &&
					alTruthy(xaAirPwfRetreatP(es, rb, rn)) &&
					(!(alTruthy(xaAirPwfVersionedP(blk, es, blocks)))) &&
					(alHas(hs, b) ||
						(!(alTruthy(xaAirPwfAvoidP(
							alGet(succ, b),
							b,
							hs,
							xaObjX64StrSet(xaAirPwfLatches(es, rb, rn, nil), map[any]any{}),
							succ,
							map[any]any{},
						)))))) {
					return alPut(acc, b, true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Forward proof walk over the blocks of `rpo` (reverse post-order): `(exits fl hdrs)`, `exits` mapping each walked
// block to the proofs at the end of its instructions and `hdrs` the cycle headers that may carry proofs. The first
// walk (`pass2` nil) starts every cycle header empty; the second (`pass2` its dominance data, see
// xa-air-pwf-dom-info) joins those of `hdrs` (xa-air-pwf-carry-ok-p over the wide headers `ev`), with the first walk's
// exits seeded into `exits` (every block's own entry is rewritten before a later block reads it, so only back edges see
// a seeded state).
func xaAirPwfWalk(rpo any, blocks any, preds any, irr any, rn any, wsite any, exits any, fl any, pass2 any, hdrs any, ev any, roFns any) any {
	if (rpo == nil) {
		return []any{exits, fl, hdrs}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		es := alGet(preds, b)
		hard := xaAirPwfBarrierP(b, blk, es, irr, rn)
		cyc := alAnd((!alTruthy(hard)), func() any { return xaAirPwfRetreatP(es, xaAirOptRnGet(rn, b), rn) })
		carry := alAnd(cyc, func() any { return xaAirPwfCarryOkP(blk, b, es, blocks, ev) })
		jr := func() any {
			if (alTruthy(hard) || (alTruthy(cyc) && (!(alTruthy(pass2) && alTruthy(carry))))) {
				return alCons(map[any]any{}, fl)
			} else {
				return xaAirPwfJoin(
					b,
					xaAirBlkParams(blk),
					es,
					exits,
					wsite,
					fl,
					func() any { if alTruthy(cyc) { return pass2 }; return nil }(),
				)
			}
		}()
		insts := xaAirBlkInsts(blk)
		st := xaAirPwfXfer(insts, 0, xaAirVNinsts(insts), alHead(jr), roFns)
		return xaAirPwfWalk(
			alTail(rpo),
			blocks,
			preds,
			irr,
			rn,
			wsite,
			alPut(exits, b, st),
			alTail(jr),
			pass2,
			func() any { if alTruthy(carry) { return alPut(hdrs, b, true) }; return hdrs }(),
			ev,
			roFns,
		)
	}
}

// Rewrite decisions `(site . proof)` of the sites whose container is proven of the site's kind at the end of their
// check block H: proof t (H's checks are redundant) or the flag that proves it.
func xaAirPwfDecide(sites any, exits any, acc any) any {
	if (sites == nil) {
		return acc
	} else {
		s := alHead(sites)
		st := alGet(exits, nth(0, s))
		pf := func() any { if (st == nil) { return nil }; return alGet(st, nth(4, s)) }()
		return xaAirPwfDecide(
			alTail(sites),
			exits,
			func() any { if (pairp(pf) && alEq(alHead(pf), nth(5, s))) { return alCons(alCons(s, alTail(pf)), acc) }; return acc }(),
		)
	}
}

// Map from probe block index to its site.
func xaAirPwfWsite(sites any, m any) any {
	if (sites == nil) {
		return m
	} else {
		return xaAirPwfWsite(alTail(sites), alPut(m, nth(1, alHead(sites)), alHead(sites)))
	}
}

// Flag names the decisions test, consed onto `acc`.
func xaAirPwfDecFlags(decs any, acc any) any {
	if (decs == nil) {
		return acc
	} else if stringp(alTail(alHead(decs))) {
		return xaAirPwfDecFlags(alTail(decs), alCons(alTail(alHead(decs)), acc))
	} else {
		return xaAirPwfDecFlags(alTail(decs), acc)
	}
}

// Incoming flags forwarded by the edge arguments `args`, consed onto `acc`.
func xaAirPwfArgFlags(args any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		o := alTail(alHead(args))
		return xaAirPwfArgFlags(
			alTail(args),
			func() any { if alEq(xaAirVOpTag(o), alSym("var")) { return alCons(xaAirVOpArg1(o), acc) }; return acc }(),
		)
	}
}

// Close the flags of `work` over the incoming flags their edge arguments forward: map name -> t.
func xaAirPwfNeed(work any, fm any, need any) any {
	if (work == nil) {
		return need
	} else if alHas(need, alHead(work)) {
		return xaAirPwfNeed(alTail(work), fm, need)
	} else {
		return xaAirPwfNeed(
			xaAirPwfArgFlags(nth(3, alGet(fm, alHead(work))), alTail(work)),
			fm,
			alPut(need, alHead(work), true),
		)
	}
}

// Needed flag records grouped by their join block: map block -> records (one fixed order for params and arguments).
func xaAirPwfBflags(recs any, need any, m any) any {
	if (recs == nil) {
		return m
	} else if alHas(need, nth(0, alHead(recs))) {
		r := alHead(recs)
		old := alGet(m, nth(1, r))
		return xaAirPwfBflags(
			alTail(recs),
			need,
			alPut(m, nth(1, r), alCons(r, func() any { if (old == nil) { return nil }; return old }())),
		)
	} else {
		return xaAirPwfBflags(alTail(recs), need, m)
	}
}

// Flag arguments of the records `recs` on the edge `key` (0 when the edge was not recorded).
func xaAirPwfRecArgs(recs any, key any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		a := xaAirH2lTrapFind(key, nth(3, alHead(recs)))
		return xaAirPwfRecArgs(
			alTail(recs),
			key,
			alCons(func() any { if (a == nil) { return []any{alSym("imm-i"), 0} }; return alTail(a) }(), acc),
		)
	}
}

// Block reference `ref` (arm `arm` of block `p`) with the flag arguments of its target appended.
func xaAirPwfRefArgs(ref any, p any, arm any, blkidx any, bflags any) any {
	tg := alGet(blkidx, xaAirVOpArg1(ref))
	recs := func() any { if (tg == nil) { return nil }; return alGet(bflags, tg) }()
	if (recs == nil) {
		return ref
	} else {
		return []any{
			alSym("blk-ref"),
			xaAirVOpArg1(ref),
			xaAppendFast(xaAirVOpArg2(ref), xaAirPwfRecArgs(recs, xaAirPwfEkey(p, arm), nil)),
		}
	}
}

// Block `p` with flag arguments on its `jump`/`br` edges and flag parameters for its own needed flags. A cycle
// header of the second walk (`hdrs`) also names each of its flags in a `pwfc-<flag>` attribute for
// xa-air-pwf-uncarry-fn.
func xaAirPwfRwBlock(blk any, p any, blkidx any, bflags any, hdrs any) any {
	term := xaAirBlkTerm(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
	regP := pairp(xaAirPwfEdges(term, p, blkidx))
	nargs := func() any {
		if (!alTruthy(regP)) {
			return targs
		} else if alEqual(top, "jump") {
			return []any{xaAirPwfRefArgs(alHead(targs), p, 0, blkidx, bflags)}
		} else {
			return []any{
				alHead(targs),
				xaAirPwfRefArgs(nth(1, targs), p, 1, blkidx, bflags),
				xaAirPwfRefArgs(nth(2, targs), p, 2, blkidx, bflags),
			}
		}
	}()
	recs := alGet(bflags, p)
	params := func() any { if (recs == nil) { return xaAirBlkParams(blk) }; return xaAppendFast(xaAirBlkParams(blk), xaAirPwfFlagParams(recs, nil)) }()
	if ((recs == nil) && alEqual(nargs, targs)) {
		return blk
	} else {
		return xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			params,
			xaAirBlkInsts(blk),
			func() any { if alTruthy(regP) { return xaAirMkTerm(xaAirTermOp(term), nargs, xaAirTermSrc(term), xaAirTermAttrs(term)) }; return term }(),
			func() any { if alHas(hdrs, p) { return xaAirPwfCarryAttrs(recs, xaAirBlkAttrs(blk)) }; return xaAirBlkAttrs(blk) }(),
		)
	}
}

// Block attributes `attrs` with a `pwfc-<flag>` entry for each flag record of `recs`.
func xaAirPwfCarryAttrs(recs any, attrs any) any {
	if (recs == nil) {
		return attrs
	} else {
		return xaAirPwfCarryAttrs(alTail(recs), alCons(alCat("pwfc-", nth(0, alHead(recs))), attrs))
	}
}

// i64 flag parameters of the records `recs`.
func xaAirPwfFlagParams(recs any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		return xaAirPwfFlagParams(alTail(recs), alCons([]any{nth(0, alHead(recs)), "i64", nil}, acc))
	}
}

// Rewrite the blocks `b..nb-1` (`xa-air-pwf-rw-block`) into a list.
func xaAirPwfRwBlocks(blocks any, b any, nb any, blkidx any, bflags any, hdrs any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		return xaAirPwfRwBlocks(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			bflags,
			hdrs,
			alCons(xaAirPwfRwBlock(alVecRef(blocks, b), b, blkidx, bflags, hdrs), acc),
		)
	}
}

// Instructions `i..n-1` of `insts` followed by the list `tail`, as a vector.
func xaAirPwfTake(insts any, i any, n any, tail any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(xaRevPrepend(acc, tail))
	} else {
		return xaAirPwfTake(insts, alWrap((i + 1)), n, tail, alCons(xaAirVInstAt(insts, i), acc))
	}
}

// Number of trailing instructions of H that form its single-use sandbox check (`s = tc.load sandbox; c = s != 2`,
// or just `c`): those move into the check block H2 (or die with H's checks).
func xaAirPwfSbTail(insts any, c any, uses any) any {
	n := xaAirVNinsts(insts)
	last := func() any { if (n > 0) { return xaAirVInstAt(insts, alWrap((n - 1))) }; return nil }()
	cP := ((!(last == nil)) && alEqual(xaAirPwfDst(last), c) && alEqual(alGet(uses, c), 1))
	prev := func() any { if (alTruthy(cP) && (n > 1)) { return xaAirVInstAt(insts, alWrap((n - 2))) }; return nil }()
	s := func() any { if (prev == nil) { return nil }; return xaAirPwfDst(prev) }()
	if (!alTruthy(cP)) {
		return 0
	} else if ((!(s == nil)) &&
		alEqual(xaAirPwfOp(prev), "l.tc.load") &&
		alEqual(alGet(uses, s), 1) &&
		alEqual(xaAirPwfVar(alHead(xaAirInstArgs(last))), s)) {
		return 2
	} else {
		return 1
	}
}

// Block `blk` with `"pwf-cold"` prepended to its attributes when not already present (layout-only hint for RA; leaves
// AIR-L `"cold"` queries in `loop_slp` untouched).
func xaAirPwfMarkCold(blk any) any {
	at := xaAirBlkAttrs(blk)
	if alTruthy(xaAirVHasAttrP(at, "pwf-cold")) {
		return blk
	} else {
		return xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			xaAirBlkInsts(blk),
			xaAirBlkTerm(blk),
			alCons("pwf-cold", at),
		)
	}
}

// Mark every block id in `bs` (a flagged site's private probe/guard chain) as `"pwf-cold"` in `hmap`.
func xaAirPwfColdIds(bs any, bv any, hmap any) any {
	if (bs == nil) {
		return hmap
	} else {
		id := alHead(bs)
		cur := alGet(hmap, id)
		return xaAirPwfColdIds(
			alTail(bs),
			bv,
			alPut(hmap, id, xaAirPwfMarkCold(func() any { if (cur == nil) { return alVecRef(bv, id) }; return cur }())),
		)
	}
}

// Apply one decision to its check block H (read from the rewritten blocks `bv`): H's checks become
// `br (flag == 0) H2 P` (P on the false arm, so the proven path is the fall-through) with the new block H2 (block
// index `nid`, marked `"pwf-cold"` so RA sinks all rare check diamonds off the hot fall-through) holding H's sandbox
// check and original terminator, or a plain `jump P` for a proof t. Returns `(fl new-h h2-or-nil)`.
func xaAirPwfRwSite(dec any, bv any, uses any, fl any, nid any) any {
	s := alHead(dec)
	h := nth(0, s)
	hb := alVecRef(bv, h)
	insts := xaAirBlkInsts(hb)
	n := xaAirVNinsts(insts)
	term := xaAirBlkTerm(hb)
	k := xaAirPwfSbTail(insts, xaAirPwfVar(alHead(xaAirTermArgs(term))), uses)
	pref := []any{alSym("blk-ref"), xaAirBlkName(alVecRef(bv, nth(2, s))), nil}
	if alEq(alTail(dec), true) {
		return []any{
			fl,
			xaAirMkBlk(
				h,
				xaAirBlkName(hb),
				xaAirBlkParams(hb),
				xaAirPwfTake(insts, 0, alWrap((n - k)), nil, nil),
				xaAirMkTerm("jump", []any{pref}, xaAirTermSrc(term), nil),
				xaAirBlkAttrs(hb),
			),
			nil,
		}
	} else {
		tr := xaAirPwfFresh("pwt_", fl)
		br := xaAirPwfFresh("pwfb_", alTail(tr))
		tst := xaAirMkInst(
			[]any{[]any{alHead(tr), "b1"}},
			"l.eq",
			[]any{[]any{alSym("var"), alTail(dec)}, []any{alSym("imm-i"), 0}},
			nil,
			nil,
			nil,
		)
		return []any{
			alTail(br),
			xaAirMkBlk(
				h,
				xaAirBlkName(hb),
				xaAirBlkParams(hb),
				xaAirPwfTake(insts, 0, alWrap((n - k)), []any{tst}, nil),
				xaAirMkTerm(
					"br",
					[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("blk-ref"), alHead(br), nil}, pref},
					xaAirTermSrc(term),
					nil,
				),
				xaAirBlkAttrs(hb),
			),
			xaAirMkBlk(
				nid,
				alHead(br),
				nil,
				xaAirPwfTake(insts, alWrap((n - k)), n, nil, nil),
				term,
				[]any{"pwf-cold"},
			),
		}
	}
}

// Apply every decision: `(fl hmap extra)` with `hmap` mapping each check block index (and flagged sites' private
// probe/guard blocks, marked `"pwf-cold"`) to its new block and `extra` the new H2 blocks (reverse order, indices from `nid`).
func xaAirPwfRwSites(decs any, bv any, uses any, fl any, hmap any, extra any, nid any) any {
	if (decs == nil) {
		return []any{fl, hmap, extra}
	} else {
		dec := alHead(decs)
		s := alHead(dec)
		r := xaAirPwfRwSite(dec, bv, uses, fl, nid)
		hm1 := alPut(hmap, nth(0, s), nth(1, r))
		hm2 := func() any { if (nth(2, r) == nil) { return hm1 }; return xaAirPwfColdIds(alCons(nth(1, s), nth(6, s)), bv, hm1) }()
		return xaAirPwfRwSites(
			alTail(decs),
			bv,
			uses,
			nth(0, r),
			hm2,
			func() any { if (nth(2, r) == nil) { return extra }; return alCons(nth(2, r), extra) }(),
			func() any { if (nth(2, r) == nil) { return nid }; return alWrap((nid + 1)) }(),
		)
	}
}

// Final block list: each block of `bv` (or its rewritten check block from `hmap`) followed by the new H2 blocks.
func xaAirPwfAssemble(bv any, i any, nb any, hmap any, extra any, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(xaRevPrepend(acc, reverse(extra)))
	} else {
		nbk := alGet(hmap, i)
		return xaAirPwfAssemble(
			bv,
			alWrap((i + 1)),
			nb,
			hmap,
			extra,
			alCons(func() any { if (nbk == nil) { return alVecRef(bv, i) }; return nbk }(), acc),
		)
	}
}

// Three-walk proof pass: walk 1 treats cycle headers as barriers (discovering proofs established inside loops);
// walk 2 seeds walk 1's exits to create loop-carried header flags `pwf_H` and propagate them along safe non-writing
// paths; walk 3 seeds walk 2's exits with the same flag-name memo so safe non-writing back-edges preserve `pwf_H`
// instead of resetting it to 0 (any unsafe op still kills proofs to 0). Returns `(exits fl hdrs)`.
func xaAirPwfWalks(rr any, blocks any, preds any, irr any, wsite any, fl0 any, sites any, roFns any) any {
	ev := xaAirPwfEveryHdrs(
		alHead(rr),
		blocks,
		preds,
		alTail(rr),
		xaAirSroaDefsDsts(sites, map[any]any{}),
		xaAirPwfSuccMap(mapKeys(preds), preds, map[any]any{}),
		map[any]any{},
	)
	w1 := xaAirPwfWalk(
		alHead(rr),
		blocks,
		preds,
		irr,
		alTail(rr),
		wsite,
		map[any]any{},
		fl0,
		nil,
		map[any]any{},
		ev,
		roFns,
	)
	if (alLen(nth(2, w1)) == 0) {
		return w1
	} else {
		dom := xaAirPwfDomInfo(rr, blocks, alLen(blocks), preds)
		fl1 := nth(1, w1)
		w2 := xaAirPwfWalk(
			alHead(rr),
			blocks,
			preds,
			irr,
			alTail(rr),
			wsite,
			nth(0, w1),
			[]any{nth(0, fl1), nil, nth(2, fl1), nth(3, fl1), nth(4, fl1)},
			dom,
			map[any]any{},
			ev,
			roFns,
		)
		fl2 := nth(1, w2)
		if (nth(1, fl2) == nil) {
			return w2
		} else {
			return xaAirPwfWalk(
				alHead(rr),
				blocks,
				preds,
				irr,
				alTail(rr),
				wsite,
				nth(0, w2),
				[]any{nth(0, fl2), nil, nth(2, fl2), nth(3, fl2), nth(4, fl2)},
				dom,
				map[any]any{},
				ev,
				roFns,
			)
		}
	}
}

// Flag records `recs` with every forwarded incoming flag that no record of `names` defines replaced by 0 (a
// first-walk flag that the second walk did not recreate; a 0 always runs the checks).
func xaAirPwfSanitize(recs any, names any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		return xaAirPwfSanitize(
			alTail(recs),
			names,
			alCons([]any{nth(0, r), nth(1, r), nth(2, r), xaAirPwfSanitizeArgs(nth(3, r), names, nil)}, acc),
		)
	}
}

// Edge arguments `args` of one flag record with undefined incoming flags replaced by 0.
func xaAirPwfSanitizeArgs(args any, names any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		o := alTail(alHead(args))
		return xaAirPwfSanitizeArgs(
			alTail(args),
			names,
			alCons(func() any { if (alEq(xaAirVOpTag(o), alSym("var")) && (!(alHas(names, xaAirVOpArg1(o))))) { return alCons(alHead(alHead(args)), []any{alSym("imm-i"), 0}) }; return alHead(args) }(), acc),
		)
	}
}

// Run the pass on a function that has at least one ownership probe: first fuse straight-line store chains, then
// run site discovery, proof walks, decisions, needed flags and the rewrite (followed by CFG cleanup when needed).
func xaAirPwfRun(fn any, blocks any, nb any, roFns any) any {
	blkidx0 := xaAirFnBlkidx(fn)
	cfg0 := xaAirPwfCfg(blocks, 0, nb, blkidx0, map[any]any{}, map[any]any{})
	preds0 := alHead(cfg0)
	defs0 := xaAirPwfDefs(blocks, 0, nb, nil, 0, map[any]any{})
	uses0 := xaAirPwfUses(blocks, 0, nb, map[any]any{})
	sites0 := xaAirPwfSites(blocks, 0, nb, preds0, defs0, uses0, blkidx0, nil)
	fnC := func() any {
		if ((xaListLen(sites0) >= 2) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")))) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact"))))) {
			return xaAirPwfFuseChains(fn, blocks, nb, blkidx0, preds0, alTail(cfg0), uses0, sites0)
		} else {
			return fn
		}
	}()
	fused := (!(alEq(fnC, fn)))
	fn_2 := fnC
	blocks_2 := func() any { if alTruthy(fused) { return xaAirFnBlocks(fn_2) }; return blocks }()
	nb_2 := func() any { if alTruthy(fused) { return alLen(blocks_2) }; return nb }()
	blkidx := func() any { if alTruthy(fused) { return xaAirFnBlkidx(fn_2) }; return blkidx0 }()
	cfg := func() any { if alTruthy(fused) { return xaAirPwfCfg(blocks_2, 0, nb_2, blkidx, map[any]any{}, map[any]any{}) }; return cfg0 }()
	preds := alHead(cfg)
	defs := func() any { if alTruthy(fused) { return xaAirPwfDefs(blocks_2, 0, nb_2, nil, 0, map[any]any{}) }; return defs0 }()
	uses := func() any { if alTruthy(fused) { return xaAirPwfUses(blocks_2, 0, nb_2, map[any]any{}) }; return uses0 }()
	sites := func() any { if alTruthy(fused) { return xaAirPwfSites(blocks_2, 0, nb_2, preds, defs, uses, blkidx, nil) }; return sites0 }()
	rr := func() any { if (sites == nil) { return nil }; return xaAirOptBlksRpo(blocks_2, blkidx) }()
	wr := func() any {
		if (sites == nil) {
			return nil
		} else {
			return xaAirPwfWalks(
				rr,
				blocks_2,
				preds,
				alTail(cfg),
				xaAirPwfWsite(sites, map[any]any{}),
				[]any{0, nil, xaAirFnValtbl(fn_2), blkidx, map[any]any{}},
				sites,
				roFns,
			)
		}
	}()
	decs := func() any { if (wr == nil) { return nil }; return xaAirPwfDecide(sites, nth(0, wr), nil) }()
	if (decs == nil) {
		return fn_2
	} else {
		fl := nth(1, wr)
		fm := xaObjX64SymMap(nth(1, fl), map[any]any{})
		recs := xaAirPwfSanitize(nth(1, fl), fm, nil)
		need := xaAirPwfNeed(xaAirPwfDecFlags(decs, nil), xaObjX64SymMap(recs, map[any]any{}), map[any]any{})
		bv := xaAirListToVec(
			xaAirPwfRwBlocks(
				blocks_2,
				0,
				nb_2,
				blkidx,
				xaAirPwfBflags(recs, need, map[any]any{}),
				nth(2, wr),
				nil,
			),
		)
		sr := xaAirPwfRwSites(decs, bv, uses, fl, map[any]any{}, nil, nb_2)
		fn1 := xaAirOptRebuildFn(fn_2, xaAirPwfAssemble(bv, 0, nb_2, nth(1, sr), nth(2, sr), nil))
		if alTruthy(xaAirPwfAnyElimP(decs)) {
			return xaAirOptLCfgDce(fn1)
		} else {
			return fn1
		}
	}
}

// True when some decision is a proof t (a site whose checks the rewrite bypasses entirely).
func xaAirPwfAnyElimP(decs any) any {
	if (decs == nil) {
		return nil
	} else if alEq(alTail(alHead(decs)), true) {
		return true
	} else {
		return xaAirPwfAnyElimP(alTail(decs))
	}
}

// Thread writable-container proofs between the chained inline FBIP updates of AIR-L function `fn` (see the module
// header), preserving proofs across calls to read-only leaves. The module pipeline schedules loop passes afterward.
func xaAirOptPwfFnRo(fn any, roFns any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((nb < 4) || (!(alTruthy(xaAirPwfAnyProbeP(blocks, 0, nb))))) {
		return fn
	} else if (!(alTruthy(xaAirPwfEntryLoopP(blocks, 0, nb, xaAirBlkName(alVecRef(blocks, 0)))))) {
		return xaAirPwfRun(fn, blocks, nb, roFns)
	} else {
		fn1 := xaAirOptRebuildFn(
			fn,
			xaAirListToVec(
				xaAirOptLicmEntryPre(
					xaAirOptLicmVecToList(blocks, alWrap((nb - 1)), nil),
					nil,
					xaAirFnBlkidx(fn),
					xaAirFnValtbl(fn),
				),
			),
		)
		b1 := xaAirFnBlocks(fn1)
		fn2 := xaAirPwfRun(fn1, b1, alLen(b1), roFns)
		if alEq(fn2, fn1) {
			return fn
		} else {
			return fn2
		}
	}
}

// Apply writable-check elision without assuming any read-only callees.
func xaAirOptPwfFn(fn any) any {
	return xaAirOptPwfFnRo(fn, nil)
}

// True when the terminator of some block of `b..nb-1` names the entry block `ename` (a loop through the entry).
func xaAirPwfEntryLoopP(blocks any, b any, nb any, ename any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		return alAnd((!(term == nil)), func() any { return xaAirPwfNamesBlkP(xaAirTermArgs(term), ename) })
	}()) {
		return true
	} else {
		return xaAirPwfEntryLoopP(blocks, alWrap((b + 1)), nb, ename)
	}
}

// True when some `blk-ref` operand of `ops` (including `sw-arm` targets) names `bname`.
func xaAirPwfNamesBlkP(ops any, bname any) any {
	if (ops == nil) {
		return nil
	} else if (pairp(alHead(ops)) &&
		alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) &&
		alEqual(xaAirVOpArg1(alHead(ops)), bname)) {
		return true
	} else if (pairp(alHead(ops)) &&
		alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) &&
		pairp(alTail(alHead(ops))) &&
		pairp(alTail(alTail(alHead(ops)))) &&
		pairp(nth(2, alHead(ops))) &&
		alEq(xaAirVOpTag(nth(2, alHead(ops))), alSym("blk-ref")) &&
		alEqual(xaAirVOpArg1(nth(2, alHead(ops))), bname)) {
		return true
	} else {
		return xaAirPwfNamesBlkP(alTail(ops), bname)
	}
}

// `(cm . dead)` over the blocks `b..nb-1`: `cm` maps each block name with `pwfc-` flags to the set of their parameter
// indices, `dead` is the set of those flag names.
func xaAirPwfCarryMap(blocks any, b any, nb any, cm any, dead any) any {
	if (b >= nb) {
		return alCons(cm, dead)
	} else {
		blk := alVecRef(blocks, b)
		names := xaAirPwfCarryNames(xaAirBlkAttrs(blk), map[any]any{})
		if (alLen(names) == 0) {
			return xaAirPwfCarryMap(blocks, alWrap((b + 1)), nb, cm, dead)
		} else {
			return xaAirPwfCarryMap(
				blocks,
				alWrap((b + 1)),
				nb,
				alPut(cm, xaAirBlkName(blk), xaAirPwfCarryIdx(xaAirBlkParams(blk), 0, names, map[any]any{})),
				xaObjX64StrSet(mapKeys(names), dead),
			)
		}
	}
}

// Set of the flag names that the `pwfc-` attributes of `attrs` name.
func xaAirPwfCarryNames(attrs any, acc any) any {
	if (attrs == nil) {
		return acc
	} else if (stringp(alHead(attrs)) && alTruthy(stringEqAt(alHead(attrs), 0, "pwfc-"))) {
		return xaAirPwfCarryNames(
			alTail(attrs),
			alPut(acc, alSub(alHead(attrs), 5, alLen(alHead(attrs))), true),
		)
	} else {
		return xaAirPwfCarryNames(alTail(attrs), acc)
	}
}

// Set of the indices (from `j`) of the parameters of `params` named in `names`.
func xaAirPwfCarryIdx(params any, j any, names any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		return xaAirPwfCarryIdx(
			alTail(params),
			alWrap((j + 1)),
			names,
			func() any { if alHas(names, xaAirVParamName(alHead(params))) { return alPut(acc, j, true) }; return acc }(),
		)
	}
}

// The elements of `xs` (from index `j`) whose indices are not in the set `ix`.
func xaAirPwfDropIdx(xs any, j any, ix any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirPwfDropIdx(
			alTail(xs),
			alWrap((j + 1)),
			ix,
			func() any { if alHas(ix, j) { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// Terminator operands `targs` with the flag arguments of every edge into a flagged header (`cm`) dropped.
func xaAirPwfUncarryTargs(targs any, cm any, acc any) any {
	if (targs == nil) {
		return reverse(acc)
	} else {
		o := alHead(targs)
		ix := func() any { if (pairp(o) && alEq(xaAirVOpTag(o), alSym("blk-ref"))) { return alGet(cm, xaAirVOpArg1(o)) }; return nil }()
		return xaAirPwfUncarryTargs(
			alTail(targs),
			cm,
			alCons(func() any { if (ix == nil) { return o }; return []any{alSym("blk-ref"), xaAirVOpArg1(o), xaAirPwfDropIdx(xaAirVOpArg2(o), 0, ix, nil)} }(), acc),
		)
	}
}

// Instructions of a block whose terminator `br c T F` tests `c = (l.eq 0 0)`, a revoked flag's site test: the
// test's definition dropped when it is `c`'s only use, else unchanged (`(insts . jump-p)`).
func xaAirPwfUncarryTest(insts any, term any, uses any) any {
	n := xaAirVNinsts(insts)
	last := func() any { if (n > 0) { return xaAirVInstAt(insts, alWrap((n - 1))) }; return nil }()
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	c := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br") && (xaListLen(targs) == 3)) { return xaAirPwfVar(alHead(targs)) }; return nil }()
	largs := func() any { if (last == nil) { return nil }; return xaAirInstArgs(last) }()
	if ((!(c == nil)) &&
		alEqual(xaAirPwfDst(last), c) &&
		alEqual(xaAirPwfOp(last), "l.eq") &&
		alEqual(alGet(uses, c), 1) &&
		(xaListLen(largs) == 2) &&
		alTruthy(xaAirOptLicmSinkImmIsP(nth(0, largs), 0)) &&
		alTruthy(xaAirOptLicmSinkImmIsP(nth(1, largs), 0))) {
		return alCons(xaAirPwfTake(insts, 0, alWrap((n - 1)), nil, nil), true)
	} else {
		return alCons(insts, nil)
	}
}

// The blocks `b..nb-1` of `bv` (flag substitution already applied) without the flag parameters of the headers in
// `cm`, without their in-edge flag arguments, and with each site test on a revoked flag folded to a jump to its
// check block, as a list.
func xaAirPwfUncarryBlocks(bv any, b any, nb any, cm any, uses any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(bv, b)
		term := xaAirBlkTerm(blk)
		ix := alGet(cm, xaAirBlkName(blk))
		tr := xaAirPwfUncarryTest(xaAirBlkInsts(blk), term, uses)
		nterm := func() any {
			if (term == nil) {
				return term
			} else if alTruthy(alTail(tr)) {
				return xaAirMkTerm("jump", []any{nth(1, xaAirTermArgs(term))}, xaAirTermSrc(term), nil)
			} else {
				return xaAirMkTerm(
					xaAirTermOp(term),
					xaAirPwfUncarryTargs(xaAirTermArgs(term), cm, nil),
					xaAirTermSrc(term),
					xaAirTermAttrs(term),
				)
			}
		}()
		return xaAirPwfUncarryBlocks(
			bv,
			alWrap((b + 1)),
			nb,
			cm,
			uses,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				func() any { if (ix == nil) { return xaAirBlkParams(blk) }; return xaAirPwfDropIdx(xaAirBlkParams(blk), 0, ix, nil) }(),
				alHead(tr),
				nterm,
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Substitution map that replaces each flag name of `ns` by the immediate 0.
func xaAirPwfZeroSubst(ns any, m any) any {
	if (ns == nil) {
		return m
	} else {
		return xaAirPwfZeroSubst(alTail(ns), alPut(m, alHead(ns), []any{alSym("imm-i"), 0}))
	}
}

// Revoke every loop-carried writable flag of AIR-L function `fn`: the `pwfc-` flag parameters of each cycle header
// are removed with their edge arguments, every use becomes 0 and each site test on one jumps to its full checks,
// which then run on every iteration. The ACR pass calls this before it puts a preemption poll, a GC safepoint that
// may move or retire a container, at every cycle header.
func xaAirPwfUncarryFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	cd := xaAirPwfCarryMap(blocks, 0, nb, map[any]any{}, map[any]any{})
	if (alLen(alHead(cd)) == 0) {
		return fn
	} else {
		bv := xaAirOptApplySubstBlks(
			blocks,
			0,
			nb,
			xaAirPwfZeroSubst(mapKeys(alTail(cd)), map[any]any{}),
			nil,
		)
		uses := xaAirPwfUses(bv, 0, nb, map[any]any{})
		return xaAirOptRebuildFn(fn, xaAirListToVec(xaAirPwfUncarryBlocks(bv, 0, nb, alHead(cd), uses, nil)))
	}
}

// True when AIR-H instruction `ins` is a freeze site (a call of `rt_fbip_strbuf_to_str` on one variable).
func xaAirSbfSiteP(ins any) any {
	args := xaAirInstArgs(ins)
	return (alEqual(xaAirPwfOp(ins), "call.rt") &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirVCalleeName(args), "rt_fbip_strbuf_to_str") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")))
}

// True when some instruction of the blocks `b..nb-1` (from instruction `i` of block `b`) is a freeze site.
func xaAirSbfAnyP(blocks any, b any, nb any, i any) any {
	if (b >= nb) {
		return nil
	} else if (i >= xaAirVNinsts(xaAirBlkInsts(alVecRef(blocks, b)))) {
		return xaAirSbfAnyP(blocks, alWrap((b + 1)), nb, 0)
	} else if alTruthy(xaAirSbfSiteP(xaAirVInstAt(xaAirBlkInsts(alVecRef(blocks, b)), i))) {
		return true
	} else {
		return xaAirSbfAnyP(blocks, b, nb, alWrap((i + 1)))
	}
}

// Operands whose value instruction `ins` may return: the operand of a check, a refinement or a copy, both arms of a
// select, and the builder of a builder routine (an append or clear returns its builder when it reuses it in place;
// `strbuf-new` takes a capacity, not a builder, and always returns a fresh one).
func xaAirSbfAliasOps(ins any) any {
	op := xaAirPwfOp(ins)
	args := xaAirInstArgs(ins)
	rtn := func() any { if (alEqual(op, "call.rt") && pairp(alTail(args))) { return xaAirVCalleeName(args) }; return nil }()
	if (alEqual(op, "h.check") || alEqual(op, "h.refine") || alEqual(op, "l.copy")) {
		return args
	} else if (alEqual(op, "h.select") || alEqual(op, "l.select")) {
		return alTail(args)
	} else if ((!(rtn == nil)) && (!(alEqual(rtn, "rt_b_strbuf_new"))) && alTruthy(xaWordStrbufRtP(rtn))) {
		return []any{nth(1, args)}
	} else {
		return nil
	}
}

// True when the SSA name `m` is a variable operand of `ops` (at any depth).
func xaAirSbfNamesP(m any, ops any) any {
	return xaAirH2lBceMemP(m, xaAirSbfVars(ops, nil))
}

// Key of parameter `j` of block `b` in the incoming-argument map.
func xaAirSbfPkey(b any, j any) any {
	return alCat(alStr(b), alCat(" ", alStr(j)))
}

// Map `m` with use record `u` added to the list of SSA name `n`.
func xaAirSbfAdd(m any, n any, u any) any {
	old := alGet(m, n)
	return alPut(m, n, alCons(u, func() any { if (old == nil) { return nil }; return old }()))
}

// True when operand worklist `stk` contains a block reference at any depth.
func xaAirSbfBlkrefP(stk any) any {
	if (stk == nil) {
		return nil
	} else if (!pairp(alHead(stk))) {
		return xaAirSbfBlkrefP(alTail(stk))
	} else if alEq(alHead(alHead(stk)), alSym("blk-ref")) {
		return true
	} else {
		return xaAirSbfBlkrefP(xaAppendFast(alHead(stk), alTail(stk)))
	}
}

// Use records `(b pos kind x)` of every `var` (at any depth) of operand worklist `stk` into map `m`.
func xaAirSbfUseStk(stk any, b any, pos any, kind any, x any, m any) any {
	if (stk == nil) {
		return m
	} else {
		o := alHead(stk)
		if (!pairp(o)) {
			return xaAirSbfUseStk(alTail(stk), b, pos, kind, x, m)
		} else if (alEq(alHead(o), alSym("var")) && pairp(alTail(o))) {
			return xaAirSbfUseStk(alTail(stk), b, pos, kind, x, xaAirSbfAdd(m, nth(1, o), []any{b, pos, kind, x}))
		} else {
			return xaAirSbfUseStk(xaAppendFast(o, alTail(stk)), b, pos, kind, x, m)
		}
	}
}

// Variable names (at any depth) of operand worklist `stk`, consed onto `acc`.
func xaAirSbfVars(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		o := alHead(stk)
		if (!pairp(o)) {
			return xaAirSbfVars(alTail(stk), acc)
		} else if (alEq(alHead(o), alSym("var")) && pairp(alTail(o))) {
			return xaAirSbfVars(alTail(stk), alCons(nth(1, o), acc))
		} else {
			return xaAirSbfVars(xaAppendFast(o, alTail(stk)), acc)
		}
	}
}

// Scan state `(defs uses pin)` with the arguments `args` (from index `j`) of an edge into block index `tg`: each
// variable gets an 'arg use `(tg . j)` and joins the incoming list of that parameter.
func xaAirSbfArgUses(args any, j any, tg any, b any, pos any, sc any) any {
	if (args == nil) {
		return sc
	} else {
		a := alHead(args)
		return xaAirSbfArgUses(
			alTail(args),
			alWrap((j + 1)),
			tg,
			b,
			pos,
			func() any {
				if alEq(xaAirVOpTag(a), alSym("var")) {
					return []any{
						nth(0, sc),
						xaAirSbfAdd(nth(1, sc), xaAirVOpArg1(a), []any{b, pos, alSym("arg"), alCons(tg, j)}),
						xaAirSbfAdd(nth(2, sc), xaAirSbfPkey(tg, j), xaAirVOpArg1(a)),
					}
				} else {
					return sc
				}
			}(),
		)
	}
}

// Scan state with the terminator operands `targs` of block `b`: jump and br targets bind arguments, and any other
// operand is an opaque use.
func xaAirSbfTermUses(targs any, b any, pos any, blkidx any, sc any) any {
	if (targs == nil) {
		return sc
	} else {
		o := alHead(targs)
		tg := func() any { if (pairp(o) && alEq(xaAirVOpTag(o), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(o)) }; return nil }()
		return xaAirSbfTermUses(
			alTail(targs),
			b,
			pos,
			blkidx,
			func() any {
				if (tg == nil) {
					return []any{
						nth(0, sc),
						xaAirSbfUseStk([]any{o}, b, pos, alSym("opaque"), nil, nth(1, sc)),
						nth(2, sc),
					}
				} else {
					return xaAirSbfArgUses(xaAirVOpArg2(o), 0, tg, b, pos, sc)
				}
			}(),
		)
	}
}

// Definition records `(b -1 nil j)` of the parameters `ps` (from index `j`) of block `b` into map `m`.
func xaAirSbfParamDefs(ps any, j any, b any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirSbfParamDefs(
			alTail(ps),
			alWrap((j + 1)),
			b,
			alPut(m, xaAirVParamName(alHead(ps)), []any{b, -1, nil, j}),
		)
	}
}

// Scan state with the instructions `i..n-1` of block `b`: definitions `(b i ins)` and their operand uses ('inst,
// or 'opaque for an instruction that names a block).
func xaAirSbfScanInsts(insts any, i any, n any, b any, sc any) any {
	if (i >= n) {
		return sc
	} else {
		ins := xaAirVInstAt(insts, i)
		args := xaAirInstArgs(ins)
		d := xaAirPwfDst(ins)
		return xaAirSbfScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			[]any{
				func() any { if (d == nil) { return nth(0, sc) }; return alPut(nth(0, sc), d, []any{b, i, ins}) }(),
				xaAirSbfUseStk(
					args,
					b,
					i,
					func() any { if alTruthy(xaAirSbfBlkrefP(args)) { return alSym("opaque") }; return alSym("inst") }(),
					ins,
					nth(1, sc),
				),
				nth(2, sc),
			},
		)
	}
}

// Scan state `(defs uses pin)` of the blocks `b..nb-1`; terminator uses sit at position `ninsts`.
func xaAirSbfScan(blocks any, b any, nb any, blkidx any, sc any) any {
	if (b >= nb) {
		return sc
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := xaAirVNinsts(insts)
		sc1 := xaAirSbfScanInsts(
			insts,
			0,
			n,
			b,
			[]any{xaAirSbfParamDefs(xaAirBlkParams(blk), 0, b, nth(0, sc)), nth(1, sc), nth(2, sc)},
		)
		term := xaAirBlkTerm(blk)
		return xaAirSbfScan(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (term == nil) { return sc1 }; return xaAirSbfTermUses(xaAirTermArgs(term), b, n, blkidx, sc1) }(),
		)
	}
}

// Names the definition record `d` aliases: the alias operands of its instruction (xa-air-sbf-alias-ops), or every
// argument passed to a block parameter.
func xaAirSbfDefLinks(d any, pin any) any {
	if (d == nil) {
		return nil
	} else if (nth(1, d) == -1) {
		return alGet(pin, xaAirSbfPkey(nth(0, d), nth(3, d)))
	} else {
		return xaAirSbfVars(xaAirSbfAliasOps(nth(2, d)), nil)
	}
}

// Names the use records `us` of the SSA name `m` alias (the destination of an instruction that may return `m`, the
// parameter a block argument binds), consed onto `acc`.
func xaAirSbfUseLinks(m any, us any, blocks any, acc any) any {
	if (us == nil) {
		return acc
	} else {
		u := alHead(us)
		k := nth(2, u)
		p := func() any { if alEq(k, alSym("arg")) { return nth(alTail(nth(3, u)), xaAirBlkParams(alVecRef(blocks, alHead(nth(3, u))))) }; return nil }()
		nm := func() any {
			if alEq(k, alSym("arg")) {
				if (p == nil) {
					return nil
				} else {
					return xaAirVParamName(p)
				}
			} else if (alEq(k, alSym("inst")) && alTruthy(xaAirSbfNamesP(m, xaAirSbfAliasOps(nth(3, u))))) {
				return xaAirPwfDst(nth(3, u))
			} else {
				return nil
			}
		}()
		return xaAirSbfUseLinks(
			m,
			alTail(us),
			blocks,
			func() any { if (nm == nil) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Class `cls` (name -> t) closed over the worklist `wl` (see xa-air-sbf-def-links and xa-air-sbf-use-links).
func xaAirSbfClass(wl any, cls any, defs any, uses any, pin any, blocks any) any {
	if (wl == nil) {
		return cls
	} else if alHas(cls, alHead(wl)) {
		return xaAirSbfClass(alTail(wl), cls, defs, uses, pin, blocks)
	} else {
		m := alHead(wl)
		return xaAirSbfClass(
			xaAppendFast(
				xaAirSbfDefLinks(alGet(defs, m), pin),
				xaAirSbfUseLinks(m, alGet(uses, m), blocks, alTail(wl)),
			),
			alPut(cls, m, true),
			defs,
			uses,
			pin,
			blocks,
		)
	}
}

// True when every occurrence of SSA name `m` among call arguments `xs` (starting at 0-based index `j`) sits in a
// direct `(var m)` operand whose bit is set in borrow mask `bm` (guaranteed non-escaping by `xa_comp_borrow.aln`).
func xaAirSbfBorrowArgsOkP(m any, xs any, j any, bm any) any {
	if (xs == nil) {
		return true
	} else {
		a := alHead(xs)
		if (pairp(a) && alEq(alHead(a), alSym("var")) && pairp(alTail(a)) && (alTail(alTail(a)) == nil)) {
			if alEqual(nth(1, a), m) {
				return alAnd(
					(j < 60),
					func() any {
						return alAnd(
							(!((bm & alWrap(alShl(1, j))) == 0)),
							func() any {
								return xaAirSbfBorrowArgsOkP(m, alTail(xs), alWrap((j + 1)), bm)
							},
						)
					},
				)
			} else {
				return xaAirSbfBorrowArgsOkP(m, alTail(xs), alWrap((j + 1)), bm)
			}
		} else if alTruthy(xaAirSbfNamesP(m, []any{a})) {
			return nil
		} else {
			return xaAirSbfBorrowArgsOkP(m, alTail(xs), alWrap((j + 1)), bm)
		}
	}
}

// True when `ins` is a direct `call` carrying a verified `(attr bmask B)` and every occurrence of `m` in its
// operands is lent to a proven `&` borrow slot (never a non-borrowing sibling argument or callee).
func xaAirSbfBorrowCallP(m any, ins any) any {
	if (!(alEqual(xaAirPwfOp(ins), "call"))) {
		return nil
	} else {
		bh := xaAirVGetAttr(xaAirInstAttrs(ins), "bmask")
		args := xaAirInstArgs(ins)
		return alAnd(
			pairp(bh),
			func() any {
				return alAnd(
					numberp(alTail(bh)),
					func() any {
						return alAnd(
							(alTail(bh) > 0),
							func() any {
								return alAnd(
									pairp(args),
									func() any {
										return alAnd(
											(!(alTruthy(xaAirSbfNamesP(m, []any{alHead(args)})))),
											func() any {
												return xaAirSbfBorrowArgsOkP(m, alTail(args), 0, alTail(bh))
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
}

// True when the use record `u` of the class member `m` neither extends the class (a block argument, an alias
// operand) nor only reads its value (the builder length, predicate, both to-str calls, identity/nil tests, or a
// verified `&` borrow slot of a direct `call`).
func xaAirSbfEscapeP(m any, u any) any {
	k := nth(2, u)
	if alEq(k, alSym("arg")) {
		return nil
	} else if (!(alEq(k, alSym("inst")))) {
		return true
	} else {
		ins := nth(3, u)
		op := xaAirPwfOp(ins)
		rtn := func() any { if alEqual(op, "call.rt") { return xaAirVCalleeName(xaAirInstArgs(ins)) }; return nil }()
		return (!(alTruthy(xaAirSbfNamesP(m, xaAirSbfAliasOps(ins))) ||
			alEqual(op, "h.is") ||
			alEqual(op, "h.eq") ||
			alEqual(op, "h.null") ||
			alEqual(rtn, "rt_b_strbuf_len") ||
			alEqual(rtn, "rt_b_strbufp") ||
			alEqual(rtn, "rt_b_strbuf_to_str") ||
			alEqual(rtn, "rt_fbip_strbuf_to_str") ||
			alTruthy(xaAirSbfBorrowCallP(m, ins))))
	}
}

// True when some use record of `us` (the uses of class member `m`) escapes.
func xaAirSbfAnyEscapeP(m any, us any) any {
	if (us == nil) {
		return nil
	} else if alTruthy(xaAirSbfEscapeP(m, alHead(us))) {
		return true
	} else {
		return xaAirSbfAnyEscapeP(m, alTail(us))
	}
}

// True when some use record of `us` lies in block `x` after position `pos` (-2: anywhere in the block).
func xaAirSbfUseInP(us any, x any, pos any) any {
	if (us == nil) {
		return nil
	} else if ((nth(0, alHead(us)) == x) && (nth(1, alHead(us)) > pos)) {
		return true
	} else {
		return xaAirSbfUseInP(alTail(us), x, pos)
	}
}

// Block indices of `xs` not in the set `seen`, consed onto `acc`.
func xaAirSbfUnseen(xs any, seen any, acc any) any {
	if (xs == nil) {
		return acc
	} else if alHas(seen, alHead(xs)) {
		return xaAirSbfUnseen(alTail(xs), seen, acc)
	} else {
		return xaAirSbfUnseen(alTail(xs), alPut(seen, alHead(xs), true), alCons(alHead(xs), acc))
	}
}

// True when a use of `us` is reachable along the blocks of worklist `wl` before the path enters block `db` (the
// value's definition block, nil when unknown); `seen` holds the blocks already queued.
func xaAirSbfReachP(wl any, db any, us any, succ any, seen any) any {
	if (wl == nil) {
		return nil
	} else {
		x := alHead(wl)
		if ((!(db == nil)) && (x == db)) {
			return xaAirSbfReachP(alTail(wl), db, us, succ, seen)
		} else if alTruthy(xaAirSbfUseInP(us, x, -2)) {
			return true
		} else {
			nx := xaAirSbfUnseen(alGet(succ, x), seen, nil)
			return xaAirSbfReachP(xaAppendFast(nx, alTail(wl)), db, us, succ, xaObjX64StrSet(nx, seen))
		}
	}
}

// True when class member `m` may be used after the freeze site at instruction `si` of block `sb`: a later use in
// that block (unless `m` is only defined there after the site), or a use reachable from the block's successors.
func xaAirSbfLiveAfterP(m any, sb any, si any, defs any, uses any, succ any) any {
	d := alGet(defs, m)
	db := func() any { if (d == nil) { return nil }; return nth(0, d) }()
	us := alGet(uses, m)
	if ((!(db == nil)) && (db == sb) && (nth(1, d) > si)) {
		return nil
	} else if alTruthy(xaAirSbfUseInP(us, sb, si)) {
		return true
	} else {
		s0 := alGet(succ, sb)
		return xaAirSbfReachP(s0, db, us, succ, xaObjX64StrSet(s0, map[any]any{}))
	}
}

// True when no member of `ms` escapes or is live after the freeze site at instruction `i` of block `b`.
func xaAirSbfMembersOkP(ms any, b any, i any, defs any, uses any, succ any) any {
	if (ms == nil) {
		return true
	} else if alTruthy(xaAirSbfAnyEscapeP(alHead(ms), alGet(uses, alHead(ms)))) {
		return nil
	} else if alTruthy(xaAirSbfLiveAfterP(alHead(ms), b, i, defs, uses, succ)) {
		return nil
	} else {
		return xaAirSbfMembersOkP(alTail(ms), b, i, defs, uses, succ)
	}
}

// Successor map (block index -> list) of the blocks `b..nb-1`: every block an instruction or the terminator names,
// plus each handler block of `hl` (an exception may reach a handler from anywhere).
func xaAirSbfSucc(blocks any, b any, nb any, blkidx any, hl any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		r0 := xaAirPwfIrrInsts(insts, 0, xaAirVNinsts(insts), blkidx, map[any]any{})
		r1 := func() any { if (term == nil) { return r0 }; return xaAirPwfIrrStk(xaAirTermArgs(term), blkidx, r0) }()
		return xaAirSbfSucc(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			hl,
			alPut(m, b, xaAppendFast(hl, mapKeys(r1))),
		)
	}
}

// Indices of the handler blocks of `b..nb-1`, consed onto `acc`.
func xaAirSbfHandlers(blocks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "handler")) {
		return xaAirSbfHandlers(blocks, alWrap((b + 1)), nb, alCons(b, acc))
	} else {
		return xaAirSbfHandlers(blocks, alWrap((b + 1)), nb, acc)
	}
}

// Demoted site set ("b i" -> t) of the freeze sites among the instructions of the blocks `b..nb-1` (from
// instruction `i`) that fail xa-air-sbf-members-ok-p.
func xaAirSbfDemote(blocks any, b any, nb any, i any, sc any, succ any, dem any) any {
	if (b >= nb) {
		return dem
	} else if (i >= xaAirVNinsts(xaAirBlkInsts(alVecRef(blocks, b)))) {
		return xaAirSbfDemote(blocks, alWrap((b + 1)), nb, 0, sc, succ, dem)
	} else {
		ins := xaAirVInstAt(xaAirBlkInsts(alVecRef(blocks, b)), i)
		return xaAirSbfDemote(
			blocks,
			b,
			nb,
			alWrap((i + 1)),
			sc,
			succ,
			func() any {
				if (alTruthy(xaAirSbfSiteP(ins)) &&
					(!(alTruthy(xaAirSbfMembersOkP(
						mapKeys(
							xaAirSbfClass(
								[]any{xaAirVOpArg1(nth(1, xaAirInstArgs(ins)))},
								map[any]any{},
								nth(0, sc),
								nth(1, sc),
								nth(2, sc),
								blocks,
							),
						),
						b,
						i,
						nth(0, sc),
						nth(1, sc),
						succ,
					))))) {
					return alPut(dem, xaAirSbfPkey(b, i), true)
				} else {
					return dem
				}
			}(),
		)
	}
}

// The instructions `i..n-1` of block `b` (list `acc` reversed in front) with every demoted site calling the copying
// `rt_b_strbuf_to_str`, as a vector.
func xaAirSbfRwInsts(insts any, i any, n any, b any, dem any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := xaAirVInstAt(insts, i)
		return xaAirSbfRwInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			dem,
			alCons(func() any {
				if alHas(dem, xaAirSbfPkey(b, i)) {
					return xaAirMkInst(
						xaAirInstDsts(ins),
						xaAirInstOp(ins),
						alCons([]any{alSym("imm-sym"), "rt_b_strbuf_to_str"}, alTail(xaAirInstArgs(ins))),
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				} else {
					return ins
				}
			}(), acc),
		)
	}
}

// The blocks `b..nb-1` with their demoted sites rewritten (xa-air-sbf-rw-insts), as a list.
func xaAirSbfRwBlocks(blocks any, b any, nb any, dem any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		return xaAirSbfRwBlocks(
			blocks,
			alWrap((b + 1)),
			nb,
			dem,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirSbfRwInsts(insts, 0, xaAirVNinsts(insts), b, dem, nil),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Check every freeze site of AIR-H function `fn` (see the section header): a site that fails calls the copying
// `rt_b_strbuf_to_str` instead. A function without a site is returned unchanged after one scan.
func xaAirSbfFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if (!(alTruthy(xaAirSbfAnyP(blocks, 0, nb, 0)))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		sc := xaAirSbfScan(blocks, 0, nb, blkidx, []any{map[any]any{}, map[any]any{}, map[any]any{}})
		succ := xaAirSbfSucc(blocks, 0, nb, blkidx, xaAirSbfHandlers(blocks, 0, nb, nil), map[any]any{})
		dem := xaAirSbfDemote(blocks, 0, nb, 0, sc, succ, map[any]any{})
		if (alLen(dem) == 0) {
			return fn
		} else {
			return xaAirOptRebuildFn(fn, xaAirListToVec(xaAirSbfRwBlocks(blocks, 0, nb, dem, nil)))
		}
	}
}

// Occurrences of the names of want among the edge arguments args of block b into block tgt (from position k),
// prepended to acc as `(name b (tgt . position))`.
func xaAirPwfMemoOccArgs(args any, b int64, tgt any, k int64, want any, acc any) any {
	if (args == nil) {
		return acc
	} else if (pairp(alHead(args)) &&
		alEq(alHead(alHead(args)), alSym("var")) &&
		alHas(want, nth(1, alHead(args)))) {
		return xaAirPwfMemoOccArgs(
			alTail(args),
			b,
			tgt,
			alWrap((k + 1)),
			want,
			alCons([]any{nth(1, alHead(args)), b, alCons(tgt, k)}, acc),
		)
	} else {
		return xaAirPwfMemoOccArgs(alTail(args), b, tgt, alWrap((k + 1)), want, acc)
	}
}

// Occurrences of the names of want among operands ops of block b, prepended to acc as `(name b where)`: where is
// the instruction index, `(target . position)` for an edge argument, -1 for another terminator operand and -2 for a
// parameter fact.
func xaAirPwfMemoOccOps(ops any, b int64, where any, want any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		if (!pairp(op)) {
			return xaAirPwfMemoOccOps(alTail(ops), b, where, want, acc)
		} else if alEq(alHead(op), alSym("var")) {
			return xaAirPwfMemoOccOps(
				alTail(ops),
				b,
				where,
				want,
				func() any { if alHas(want, nth(1, op)) { return alCons([]any{nth(1, op), b, where}, acc) }; return acc }(),
			)
		} else if alEq(alHead(op), alSym("blk-ref")) {
			return xaAirPwfMemoOccOps(
				alTail(ops),
				b,
				where,
				want,
				xaAirPwfMemoOccArgs(nth(2, op), b, nth(1, op), 0, want, acc),
			)
		} else if alEq(alHead(op), alSym("sw-arm")) {
			return xaAirPwfMemoOccOps(alCons(nth(2, op), alTail(ops)), b, where, want, acc)
		} else {
			return xaAirPwfMemoOccOps(alTail(ops), b, where, want, acc)
		}
	}
}

// xa-air-pwf-memo-occ-ops over the operands and `len-of` facts of insts[i..n) of block b.
func xaAirPwfMemoOccInsts(insts []any, i int64, n int64, b int64, want any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		return xaAirPwfMemoOccInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			want,
			xaAirPwfMemoOccOps(
				xaAirOptLicmSinkFactOps(xaAirInstFacts(ins), xaAirInstArgs(ins)),
				b,
				i,
				want,
				acc,
			),
		)
	}
}

// Every occurrence (xa-air-pwf-memo-occ-ops) of the names of want in blocks[b..nb), as a name -> list map.
func xaAirPwfMemoOcc(blocks []any, b int64, nb int64, want any, acc any) any {
	if (b >= nb) {
		return xaAirPwfMemoGroup(acc, map[any]any{})
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		a1 := xaAirPwfMemoOccOps(xaAirOptLicmSinkPfactOps(xaAirBlkParams(blk), nil), b, -2, want, acc)
		a2 := xaAirPwfMemoOccInsts(insts, 0, alLen(insts), b, want, a1)
		return xaAirPwfMemoOcc(
			blocks,
			alWrap((b + 1)),
			nb,
			want,
			func() any { if (term == nil) { return a2 }; return xaAirPwfMemoOccOps(xaAirTermArgs(term), b, -1, want, a2) }(),
		)
	}
}

// Groups occurrence records by name.
func xaAirPwfMemoGroup(os any, acc any) any {
	if (os == nil) {
		return acc
	} else {
		return xaAirPwfMemoGroup(
			alTail(os),
			alPut(acc, alHead(alHead(os)), alCons(alHead(os), alGet(acc, alHead(alHead(os))))),
		)
	}
}

// Position of the parameter named v in the parameter list ps (from k), or -1.
func xaAirPwfMemoPpos(ps any, v any, k int64) int64 {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), v) {
		return k
	} else {
		return xaAirPwfMemoPpos(alTail(ps), v, alWrap((k + 1)))
	}
}

// True when instruction ins is `(l.val.bits m)`, with m its only operand.
func xaAirPwfMemoBitsOfP(ins any, m any) any {
	args := xaAirInstArgs(ins)
	return alAnd(
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.val.bits"),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd((alTail(args) == nil), func() any { return xaAirOptLicmSinkVarIsP(alHead(args), m) })
				},
			)
		},
	)
}

// Classifies the occurrences os of memo parameter m (position k of the block named hn): `(x w keeps)` with x the block
// of its single nil test `(= (W i64) (l.val.bits m))` (w = its index) and keeps the occurrences outside the test and
// the self edges (into hn at k); nil when m has a second test or a parameter-fact read.
func xaAirPwfMemoClassify(os any, m any, hn any, k int64, blocks []any, st any) any {
	if (os == nil) {
		return st
	} else {
		o := alHead(os)
		where := nth(2, o)
		if (pairp(where) && alEqual(alHead(where), hn) && (alTail(where) == k)) {
			return xaAirPwfMemoClassify(alTail(os), m, hn, k, blocks, st)
		} else if (numberp(where) &&
			(where >= 0) &&
			(nth(0, st) < 0) &&
			alTruthy(xaAirPwfMemoBitsOfP(alVecRef(xaAirBlkInsts(alVecRef(blocks, nth(1, o))), where), m))) {
			return xaAirPwfMemoClassify(alTail(os), m, hn, k, blocks, []any{nth(1, o), where, nth(2, st)})
		} else if (numberp(where) && (where == -2)) {
			return nil
		} else {
			return xaAirPwfMemoClassify(
				alTail(os),
				m,
				hn,
				k,
				blocks,
				[]any{nth(0, st), nth(1, st), alCons(o, nth(2, st))},
			)
		}
	}
}

// Raw parameter position of the pure memo parameter at position k of header block h (see the section header), or -1.
// The memo m is pure when it has no parameter fact (nil must fit it), it is read only by one nil test (see
// xa-air-pwf-memo-test-pos) and by the not-nil arm of that test, and every edge passing it back into h passes the raw
// parameter unchanged too (xa-air-pwf-memo-pairs-ok-p).
func xaAirPwfMemoRawPos(h int64, k int64, blocks []any, blkidx any, unsafe any) int64 {
	hb := alVecRef(blocks, h)
	ps := xaAirBlkParams(hb)
	m := func() any { if ((k < xaListLen(ps)) && (xaAirVParamFacts(nth(k, ps)) == nil)) { return xaAirVParamName(nth(k, ps)) }; return nil }()
	cl := func() any {
		if (m == nil) {
			return nil
		} else {
			return xaAirPwfMemoClassify(
				alGet(xaAirPwfMemoOcc(blocks, 0, alLen(blocks), alPut(map[any]any{}, m, true), nil), m),
				m,
				xaAirBlkName(hb),
				k,
				blocks,
				[]any{-1, -1, nil},
			)
		}
	}()
	pr := func() any { if ((cl == nil) || (nth(0, cl) < 0) || (nth(2, cl) == nil) || pairp(alTail(nth(2, cl)))) { return -1 }; return xaAirPwfMemoTestPos(nth(0, cl), nth(1, cl), alHead(nth(2, cl)), m, ps, blocks, blkidx, unsafe) }()
	if ((pr >= 0) &&
		alTruthy(xaAirPwfMemoPairsOkP(
			blocks,
			0,
			alLen(blocks),
			xaAirBlkName(hb),
			k,
			pr,
			m,
			xaAirVParamName(nth(pr, ps)),
		))) {
		return pr
	} else {
		return -1
	}
}

// True when every edge into the block named hn that passes the memo m at position k also passes the raw parameter
// rn at position pr, checked over the terminators of blocks[b..nb): the memo then always boxes the current raw value,
// or is nil.
func xaAirPwfMemoPairsOkP(blocks []any, b int64, nb int64, hn any, k int64, pr int64, m any, rn any) any {
	if (b >= nb) {
		return true
	} else if alTruthy(func() any {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		return ((!(term == nil)) &&
			(!(alTruthy(xaAirPwfMemoPairsOpsP(xaAirTermArgs(term), hn, k, pr, m, rn)))))
	}()) {
		return nil
	} else {
		return xaAirPwfMemoPairsOkP(blocks, alWrap((b + 1)), nb, hn, k, pr, m, rn)
	}
}

// xa-air-pwf-memo-pairs-ok-p over the terminator operands ops (`blk-ref` targets, alone or in a `sw-arm`).
func xaAirPwfMemoPairsOpsP(ops any, hn any, k int64, pr int64, m any, rn any) any {
	if (ops == nil) {
		return true
	} else {
		op := alHead(ops)
		br := func() any {
			if alEq(xaAirVOpTag(op), alSym("blk-ref")) {
				return op
			} else if (alEq(xaAirVOpTag(op), alSym("sw-arm")) && alEq(xaAirVOpTag(nth(2, op)), alSym("blk-ref"))) {
				return nth(2, op)
			} else {
				return nil
			}
		}()
		args := func() any { if ((!(br == nil)) && alEqual(nth(1, br), hn)) { return nth(2, br) }; return nil }()
		return alAnd(
			alOr(
				(args == nil),
				func() any {
					return alOr(
						(!(alTruthy(xaAirOptLicmSinkVarIsP(nth(k, args), m)))),
						func() any {
							return xaAirOptLicmSinkVarIsP(nth(pr, args), rn)
						},
					)
				},
			),
			func() any {
				return xaAirPwfMemoPairsOpsP(alTail(ops), hn, k, pr, m, rn)
			},
		)
	}
}

// Raw parameter position for the nil test at index w of block x and the single other read kp of the memo m: the test
// is `(= (W i64) (l.val.bits m))`, `(= (C b1) (l.eq W (i 7)))` and the terminator `br C T F` of x (W and C read
// nowhere else), x lies off every cycle (it runs at most once per call), and the arms qualify
// (xa-air-pwf-memo-arms); else -1.
func xaAirPwfMemoTestPos(x int64, w int64, kp any, m any, ps any, blocks []any, blkidx any, unsafe any) int64 {
	xb := alVecRef(blocks, x)
	insts := xaAirBlkInsts(xb)
	wn := xaAirVDstName(xaAirOptLicmSinkDst(alVecRef(insts, w)))
	term := xaAirBlkTerm(xb)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	cn := func() any { if ((!(wn == nil)) && (xaListLen(targs) == 3) && alEq(xaAirVOpTag(alHead(targs)), alSym("var"))) { return nth(1, alHead(targs)) }; return nil }()
	ow := func() any { if (cn == nil) { return nil }; return xaAirPwfMemoOcc(blocks, 0, alLen(blocks), alPut(alPut(map[any]any{}, wn, true), cn, true), nil) }()
	if ((cn == nil) || (!(alEqual(alStr(xaAirTermOp(term)), "br")))) {
		return -1
	} else if (!(alTruthy(xaAirPwfMemoEq7P(alGet(ow, wn), wn, cn, insts, x)))) {
		return -1
	} else if (!((xaListLen(alGet(ow, cn)) == 1) && alEqual(nth(2, alHead(alGet(ow, cn))), -1))) {
		return -1
	} else if alTruthy(xaAirOptLicmSinkCycP(xaAirOptBlkSuccsOpt(xb, blkidx, nil), x, -1, map[any]any{}, blocks, blkidx)) {
		return -1
	} else {
		return xaAirPwfMemoArms(nth(1, targs), nth(2, targs), kp, m, ps, x, blocks, blkidx, unsafe)
	}
}

// True when the only read of wn (occurrences os) is `(= (C b1) (l.eq wn (i 7)))` in block x, C named cn.
func xaAirPwfMemoEq7P(os any, wn any, cn any, insts []any, x int64) any {
	o := func() any { if (xaListLen(os) == 1) { return alHead(os) }; return nil }()
	i := func() any { if ((!(o == nil)) && (nth(1, o) == x) && numberp(nth(2, o))) { return nth(2, o) }; return -1 }()
	ins := func() any { if (i >= 0) { return alVecRef(insts, i) }; return nil }()
	ds := func() any { if (ins == nil) { return nil }; return xaAirOptLicmSinkDst(ins) }()
	args := func() any { if (ds == nil) { return nil }; return xaAirInstArgs(ins) }()
	return alAnd(
		(!(ds == nil)),
		func() any {
			return alAnd(
				alEqual(xaAirVDstName(ds), cn),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.eq"),
						func() any {
							return alAnd(
								(xaListLen(args) == 2),
								func() any {
									return alAnd(
										xaAirOptLicmSinkVarIsP(alHead(args), wn),
										func() any {
											return xaAirOptLicmSinkImmIsP(nth(1, args), 7)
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

// Raw parameter position for the arms of the nil test in block x: the nil arm tr (a `blk-ref` without arguments)
// holds exactly the box triple of a raw `f64` parameter of the header (ps; its position is the result), runs its
// allocation where no raw pointer bits are live (it is not in the set unsafe) and joins the not-nil arm fr like m's
// other read kp does (xa-air-pwf-memo-join-p); else -1.
func xaAirPwfMemoArms(tr any, fr any, kp any, m any, ps any, x int64, blocks []any, blkidx any, unsafe any) int64 {
	t0 := func() any { if (alEq(xaAirVOpTag(tr), alSym("blk-ref")) && (nth(2, tr) == nil)) { return alGet(blkidx, nth(1, tr)) }; return nil }()
	ti := func() any { if ((t0 == nil) || alHas(unsafe, t0)) { return nil }; return t0 }()
	fi := func() any { if alEq(xaAirVOpTag(fr), alSym("blk-ref")) { return alGet(blkidx, nth(1, fr)) }; return nil }()
	tb := func() any { if (ti == nil) { return nil }; return alVecRef(blocks, ti) }()
	tis := func() any { if (tb == nil) { return nil }; return xaAirBlkInsts(tb) }()
	bx := func() any { if ((!(tis == nil)) && (alLen(tis) == 3)) { return xaAirOptLicmSinkBoxAt(tis, 0, 3) }; return nil }()
	xv := func() any { if (bx == nil) { return nil }; return nth(3, xaAirInstArgs(alVecRef(tis, 1))) }()
	pr := func() any { if alEq(xaAirVOpTag(xv), alSym("var")) { return xaAirPwfMemoPpos(ps, nth(1, xv), 0) }; return -1 }()
	if ((pr >= 0) &&
		(!(fi == nil)) &&
		alEqual(alStr(xaAirVParamType(nth(pr, ps))), "f64") &&
		alTruthy(xaAirPwfMemoJoinP(xaAirBlkTerm(tb), alHead(bx), fr, fi, kp, m, x, blocks))) {
		return pr
	} else {
		return -1
	}
}

// True when the nil arm's terminator tterm joins the not-nil arm fr (block fi) as m's other read kp does: either kp
// is m passed at position q of x's edge into fr and tterm jumps to fr with the same arguments but the box r at q, or
// kp is `ret m`, the whole of fr (entered from x without arguments), and tterm returns r.
func xaAirPwfMemoJoinP(tterm any, r any, fr any, fi int64, kp any, m any, x int64, blocks []any) any {
	where := nth(2, kp)
	top := func() any { if (tterm == nil) { return "" }; return alStr(xaAirTermOp(tterm)) }()
	targs := func() any { if (tterm == nil) { return nil }; return xaAirTermArgs(tterm) }()
	fb := alVecRef(blocks, fi)
	fterm := xaAirBlkTerm(fb)
	fargs := func() any { if (fterm == nil) { return nil }; return xaAirTermArgs(fterm) }()
	if (pairp(where) &&
		(nth(1, kp) == x) &&
		alEqual(alHead(where), nth(1, fr)) &&
		alEqual(top, "jump") &&
		(xaListLen(targs) == 1) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
		alEqual(nth(1, alHead(targs)), nth(1, fr))) {
		return xaAirPwfMemoSameArgs(nth(2, fr), nth(2, alHead(targs)), alTail(where), 0, m, r)
	} else if (alEqual(where, -1) &&
		(nth(1, kp) == fi) &&
		(nth(2, fr) == nil) &&
		alEqual(top, "ret") &&
		(xaListLen(targs) == 1) &&
		alTruthy(xaAirOptLicmSinkVarIsP(alHead(targs), r))) {
		return alAnd(
			(alLen(xaAirBlkInsts(fb)) == 0),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(fterm)), "ret"),
					func() any {
						return alAnd((xaListLen(fargs) == 1), func() any { return xaAirOptLicmSinkVarIsP(alHead(fargs), m) })
					},
				)
			},
		)
	} else {
		return nil
	}
}

// True when the edge argument lists xs (of the test block) and ys (of the nil arm) agree everywhere but at position
// q (counting from k), where xs passes m and ys passes r.
func xaAirPwfMemoSameArgs(xs any, ys any, q int64, k int64, m any, r any) any {
	if ((xs == nil) && (ys == nil)) {
		return true
	} else if ((xs == nil) || (ys == nil)) {
		return nil
	} else if (k == q) {
		return alAnd(
			xaAirOptLicmSinkVarIsP(alHead(xs), m),
			func() any {
				return alAnd(
					xaAirOptLicmSinkVarIsP(alHead(ys), r),
					func() any {
						return xaAirPwfMemoSameArgs(alTail(xs), alTail(ys), q, alWrap((k + 1)), m, r)
					},
				)
			},
		)
	} else {
		return alAnd(
			alEqual(alHead(xs), alHead(ys)),
			func() any {
				return xaAirPwfMemoSameArgs(alTail(xs), alTail(ys), q, alWrap((k + 1)), m, r)
			},
		)
	}
}

// True when every occurrence among os that lies in block b or s is an edge argument into block hn at position k.
func xaAirPwfMemoOnlyP(os any, b int64, s int64, hn any, k int64) any {
	if (os == nil) {
		return true
	} else if ((!(nth(1, alHead(os)) == b)) && (!(nth(1, alHead(os)) == s))) {
		return xaAirPwfMemoOnlyP(alTail(os), b, s, hn, k)
	} else if alTruthy(func() any {
		w := nth(2, alHead(os))
		return (pairp(w) && alEqual(alHead(w), hn) && (alTail(w) == k))
	}()) {
		return xaAirPwfMemoOnlyP(alTail(os), b, s, hn, k)
	} else {
		return nil
	}
}

// Set of the blocks of the occurrence records os.
func xaAirPwfMemoBlks(os any, acc any) any {
	if (os == nil) {
		return acc
	} else {
		return xaAirPwfMemoBlks(alTail(os), alPut(acc, nth(1, alHead(os)), true))
	}
}

// True when a walk over successors from the blocks wl reaches a block of the set us without entering block b: the box
// defined in b (read in us) is then still live where the walk starts (the header), so a nil memo there could give
// one value two boxes. A path through b meets a fresh definition of the box instead.
func xaAirPwfMemoLiveP(wl any, b int64, us any, seen any, blocks []any, blkidx any) any {
	if (wl == nil) {
		return nil
	} else if ((alHead(wl) == b) || alHas(seen, alHead(wl))) {
		return xaAirPwfMemoLiveP(alTail(wl), b, us, seen, blocks, blkidx)
	} else if alHas(us, alHead(wl)) {
		return true
	} else {
		return xaAirPwfMemoLiveP(
			xaRevPrepend(xaAirOptBlkSuccsOpt(alVecRef(blocks, alHead(wl)), blkidx, nil), alTail(wl)),
			b,
			us,
			alPut(seen, alHead(wl), true),
			blocks,
			blkidx,
		)
	}
}

// True when block b is the only predecessor in the list ps.
func xaAirPwfMemoSolePredP(ps any, b int64) any {
	if (ps == nil) {
		return true
	} else if (alHead(ps) == b) {
		return xaAirPwfMemoSolePredP(alTail(ps), b)
	} else {
		return nil
	}
}

// Memo-nil edges of box candidate c among its occurrences os (all occurrences: oc): `(s hn k r xr pr)` for each edge
// argument r of block s at position k into block hn whose parameter there is a pure memo pairing the raw position pr
// (cache mc: "h:k" -> pr), when s is r's block or its single successor, r has no other read in either, and r is dead
// at hn (xa-air-pwf-memo-live-p). Prepended to acc; returns `(acc . mc)`.
func xaAirPwfMemoCand(c any, os any, oc any, blocks []any, blkidx any, preds any, mc any, unsafe any, acc any) any {
	if (os == nil) {
		return alCons(acc, mc)
	} else {
		where := nth(2, alHead(os))
		s := nth(1, alHead(os))
		h := func() any { if pairp(where) { return alGet(blkidx, alHead(where)) }; return nil }()
		key := func() any { if (h == nil) { return "" }; return alCat(alStr(h), alCat(":", alStr(alTail(where)))) }()
		pr := func() any {
			if (h == nil) {
				return -1
			} else if alHas(mc, key) {
				return alGet(mc, key)
			} else {
				return xaAirPwfMemoRawPos(h, alTail(where), blocks, blkidx, unsafe)
			}
		}()
		xop := nth(
			3,
			xaAirInstArgs(alVecRef(xaAirBlkInsts(alVecRef(blocks, nth(2, c))), alWrap((nth(3, c) + 1)))),
		)
		xr := func() any { if alEq(xaAirVOpTag(xop), alSym("var")) { return nth(1, xop) }; return nil }()
		ok := alAnd(
			(pr >= 0),
			func() any {
				return alAnd(
					(!(xr == nil)),
					func() any {
						return alAnd(
							alOr(
								(s == nth(2, c)),
								func() any {
									return alAnd(
										pairp(alGet(preds, s)),
										func() any {
											return xaAirPwfMemoSolePredP(alGet(preds, s), nth(2, c))
										},
									)
								},
							),
							func() any {
								return alAnd(
									xaAirPwfMemoOnlyP(alGet(oc, nth(0, c)), nth(2, c), s, alHead(where), alTail(where)),
									func() any {
										return (!(alTruthy(xaAirPwfMemoLiveP(
											[]any{h},
											nth(2, c),
											xaAirPwfMemoBlks(alGet(oc, nth(0, c)), map[any]any{}),
											map[any]any{},
											blocks,
											blkidx,
										))))
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirPwfMemoCand(
			c,
			alTail(os),
			oc,
			blocks,
			blkidx,
			preds,
			func() any { if (h == nil) { return mc }; return alPut(mc, key, pr) }(),
			unsafe,
			func() any { if alTruthy(ok) { return alCons([]any{s, alHead(where), alTail(where), nth(0, c), xr, pr}, acc) }; return acc }(),
		)
	}
}

// Memo-nil plan over the candidates: block -> list of its edges `(s hn k r xr pr)` (xa-air-pwf-memo-cand).
func xaAirPwfMemoPlan(cands any, oc any, blocks []any, blkidx any, preds any, mc any, unsafe any, acc any) any {
	if (cands == nil) {
		return acc
	} else {
		r := xaAirPwfMemoCand(
			alHead(cands),
			alGet(oc, nth(0, alHead(cands))),
			oc,
			blocks,
			blkidx,
			preds,
			mc,
			unsafe,
			nil,
		)
		return xaAirPwfMemoPlan(
			alTail(cands),
			oc,
			blocks,
			blkidx,
			preds,
			alTail(r),
			unsafe,
			xaAirPwfMemoGroup(alHead(r), acc),
		)
	}
}

// args with position k replaced by v (from position i).
func xaAirPwfMemoSetNth(args any, k int64, v any, i int64, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else if (i == k) {
		return xaAirPwfMemoSetNth(alTail(args), k, v, alWrap((i + 1)), alCons(v, acc))
	} else {
		return xaAirPwfMemoSetNth(alTail(args), k, v, alWrap((i + 1)), alCons(alHead(args), acc))
	}
}

// Edge arguments args into block hn with each memo-nil edge of es that matches (its box at k, its raw value at pr)
// passing the nil constant nv at k.
func xaAirPwfMemoRwArgs(hn any, args any, es any, nv any) any {
	if (es == nil) {
		return args
	} else if alTruthy(func() any {
		e := alHead(es)
		return alAnd(
			alEqual(nth(1, e), hn),
			func() any {
				return alAnd(
					xaAirOptLicmSinkVarIsP(nth(nth(2, e), args), nth(3, e)),
					func() any {
						return xaAirOptLicmSinkVarIsP(nth(nth(5, e), args), nth(4, e))
					},
				)
			},
		)
	}()) {
		return xaAirPwfMemoRwArgs(
			hn,
			xaAirPwfMemoSetNth(args, nth(2, alHead(es)), []any{alSym("var"), nv}, 0, nil),
			alTail(es),
			nv,
		)
	} else {
		return xaAirPwfMemoRwArgs(hn, args, alTail(es), nv)
	}
}

// Terminator operand op with the memo-nil edges es applied: a `blk-ref` (alone or as a `sw-arm` target) gets its
// arguments rewritten (xa-air-pwf-memo-rw-args); any other operand is returned as is.
func xaAirPwfMemoRwOp(op any, es any, nv any) any {
	if alEq(xaAirVOpTag(op), alSym("blk-ref")) {
		return []any{alSym("blk-ref"), nth(1, op), xaAirPwfMemoRwArgs(nth(1, op), nth(2, op), es, nv)}
	} else if (alEq(xaAirVOpTag(op), alSym("sw-arm")) && alEq(xaAirVOpTag(nth(2, op)), alSym("blk-ref"))) {
		br := nth(2, op)
		return []any{
			alSym("sw-arm"),
			nth(1, op),
			[]any{alSym("blk-ref"), nth(1, br), xaAirPwfMemoRwArgs(nth(1, br), nth(2, br), es, nv)},
		}
	} else {
		return op
	}
}

// Terminator operands ops with the memo-nil edges es applied (xa-air-pwf-memo-rw-op).
func xaAirPwfMemoRwOps(ops any, es any, nv any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirPwfMemoRwOps(alTail(ops), es, nv, alCons(xaAirPwfMemoRwOp(alHead(ops), es, nv), acc))
	}
}

// Applies the memo-nil plan to blocks[b..nb): each planned block ends with a fresh `(h.const nil)` that its edges pass
// (names from id, kept clear of valtbl). Returns the new block vector.
func xaAirPwfMemoApply(blocks []any, b int64, nb int64, plan any, valtbl any, id int64, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		es := alGet(plan, b)
		if (es == nil) {
			return xaAirPwfMemoApply(blocks, alWrap((b + 1)), nb, plan, valtbl, id, alCons(blk, acc))
		} else {
			fr := xaAirOptFreshVar("kn_", id, valtbl)
			insts := xaAirBlkInsts(blk)
			term := xaAirBlkTerm(blk)
			nc := xaAirMkInst(
				[]any{[]any{alHead(fr), "val"}},
				"h.const",
				[]any{[]any{alSym("imm-nil")}},
				[]any{[]any{"tag", 7}},
				nil,
				nil,
			)
			ninsts := xaAirListToVec(xaAppendFast(xaAirOptLicmVecToList(insts, alWrap((alLen(insts) - 1)), nil), []any{nc}))
			nterm := xaAirMkTerm(
				xaAirTermOp(term),
				xaAirPwfMemoRwOps(xaAirTermArgs(term), es, alHead(fr), nil),
				xaAirTermSrc(term),
				xaAirTermAttrs(term),
			)
			return xaAirPwfMemoApply(
				blocks,
				alWrap((b + 1)),
				nb,
				plan,
				valtbl,
				alTail(fr),
				alCons(xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					ninsts,
					nterm,
					xaAirBlkAttrs(blk),
				), acc),
			)
		}
	}
}

// Blocks with the memo-nil edges of the candidates applied (see the section header), or blocks itself; no re-boxing
// site may sit in a block of the set unsafe (xa-air-pwf-gc-unsafe).
func xaAirPwfMemoRun(blocks []any, nb int64, cands any, blkidx any, valtbl any, unsafe any) any {
	oc := xaAirPwfMemoOcc(blocks, 0, nb, xaAirSroaDefsDsts(cands, map[any]any{}), nil)
	plan := xaAirPwfMemoPlan(
		cands,
		oc,
		blocks,
		blkidx,
		nth(0, xaAirOptBlksPri(blocks, blkidx)),
		map[any]any{},
		unsafe,
		map[any]any{},
	)
	if (alLen(plan) == 0) {
		return blocks
	} else {
		return xaAirPwfMemoApply(blocks, 0, nb, plan, valtbl, 0, nil)
	}
}

// True when a value of type ty is raw bits that a moving GC does not update: anything but `val` (rooted), `b1` and
// `ptr` (which never crosses a block, rule P1).
func xaAirPwfGcRawTyP(ty any) any {
	s := alStr(ty)
	return (!(alEqual(s, "val") || alEqual(s, "b1") || alEqual(s, "ptr")))
}

// True when an operand is an immediate within the low 3 tag bits (0..7).
func xaAirPwfGcLowImmP(op any) any {
	return (alEq(xaAirVOpTag(op), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(op)) &&
		(xaAirVOpArg1(op) >= 0) &&
		(xaAirVOpArg1(op) <= 7))
}

// True when instruction ins (opcode opstr) yields pointer bits: `l.val.bits` of a `val` not proven a non-pointer (by
// its facts in valtbl or a definition in the set np), `l.ptr.to.i64`, the heap pointer or limit, or any other non-load
// instruction with a tainted operand (set tm), except `(l.and w m)` with 0 <= m <= 7: an object moves to another
// 8-aligned address, so its tag bits stay.
func xaAirPwfGcTaintsP(ins any, opstr any, tm any, np any, valtbl any) any {
	args := xaAirInstArgs(ins)
	if alEqual(opstr, "l.val.bits") {
		a := func() any { if pairp(args) { return alHead(args) }; return nil }()
		return (alEq(xaAirVOpTag(a), alSym("var")) &&
			(!(alHas(np, xaAirVOpArg1(a)))) &&
			(!(alTruthy(xaAirOptLicmNonptrFactsP(xaAirOptLicmFactsOf(xaAirVOpArg1(a), valtbl))))))
	} else if (alEqual(opstr, "l.ptr.to.i64") || alEqual(opstr, "l.hp.get") || alEqual(opstr, "l.hl.get")) {
		return true
	} else if (alTruthy(stringEqAt(opstr, 0, "l.load")) || alEqual(opstr, "l.tc.load")) {
		return nil
	} else if (alEqual(opstr, "l.and") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		(alTruthy(xaAirPwfGcLowImmP(alHead(args))) || alTruthy(xaAirPwfGcLowImmP(nth(1, args))))) {
		return nil
	} else {
		return xaAirLR1wAnyTaintedP(args, tm)
	}
}

// tm with every raw-typed destination of ds added.
func xaAirPwfGcTaintDsts(ds any, tm any) any {
	if (ds == nil) {
		return tm
	} else if alTruthy(xaAirPwfGcRawTyP(xaAirVParamType(alHead(ds)))) {
		return xaAirPwfGcTaintDsts(alTail(ds), alPut(tm, xaAirVDstName(alHead(ds)), true))
	} else {
		return xaAirPwfGcTaintDsts(alTail(ds), tm)
	}
}

// Taint of the instructions insts[i..n) (see xa-air-pwf-gc-taints-p), added to tm.
func xaAirPwfGcTaintInsts(insts []any, i int64, n int64, tm any, np any, valtbl any) any {
	if (i >= n) {
		return tm
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		return xaAirPwfGcTaintInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any {
				if (pairp(ds) &&
					alTruthy(xaAirPwfGcTaintsP(ins, xaAirOptLicmOpstr(xaAirInstOp(ins)), tm, np, valtbl))) {
					return xaAirPwfGcTaintDsts(ds, tm)
				} else {
					return tm
				}
			}(),
			np,
			valtbl,
		)
	}
}

// tm with each raw-typed parameter of ps added whose edge argument (args, in order) is tainted.
func xaAirPwfGcTaintParams(ps any, args any, tm any) any {
	if ((ps == nil) || (args == nil)) {
		return tm
	} else if (alTruthy(xaAirPwfGcRawTyP(xaAirVParamType(alHead(ps)))) &&
		alTruthy(xaAirLR1wTaintedOpP(alHead(args), tm))) {
		return xaAirPwfGcTaintParams(alTail(ps), alTail(args), alPut(tm, xaAirVParamName(alHead(ps)), true))
	} else {
		return xaAirPwfGcTaintParams(alTail(ps), alTail(args), tm)
	}
}

// Taint of the block parameters fed by the edges among terminator operands ops (`blk-ref` and `sw-arm` targets).
func xaAirPwfGcTaintEdges(ops any, tm any, blocks []any, blkidx any) any {
	if (ops == nil) {
		return tm
	} else {
		op := alHead(ops)
		if alEq(xaAirVOpTag(op), alSym("blk-ref")) {
			bi := alGet(blkidx, nth(1, op))
			return xaAirPwfGcTaintEdges(
				alTail(ops),
				func() any { if (bi == nil) { return tm }; return xaAirPwfGcTaintParams(xaAirBlkParams(alVecRef(blocks, bi)), nth(2, op), tm) }(),
				blocks,
				blkidx,
			)
		} else if alEq(xaAirVOpTag(op), alSym("sw-arm")) {
			return xaAirPwfGcTaintEdges(alCons(nth(2, op), alTail(ops)), tm, blocks, blkidx)
		} else {
			return xaAirPwfGcTaintEdges(alTail(ops), tm, blocks, blkidx)
		}
	}
}

// Set of the `val`s that non-pointer instructions (xa-air-opt-licm-nonptr-def-p) define in insts[i..n), added to acc.
func xaAirPwfGcNpInsts(insts []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirOptLicmSinkDst(ins)
		return xaAirPwfGcNpInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any {
				if ((!(ds == nil)) &&
					alTruthy(xaAirOptLicmNonptrDefP(xaAirOptLicmOpstr(xaAirInstOp(ins)), xaAirInstArgs(ins)))) {
					return alPut(acc, xaAirVDstName(ds), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// xa-air-pwf-gc-np-insts over blocks[b..nb).
func xaAirPwfGcNpBlks(blocks []any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirPwfGcNpBlks(blocks, alWrap((b + 1)), nb, xaAirPwfGcNpInsts(insts, 0, alLen(insts), acc))
	}
}

// One taint round over blocks[b..nb): instructions in order, then the edges into block parameters.
func xaAirPwfGcTaintBlks(blocks []any, b int64, nb int64, tm any, np any, valtbl any, blkidx any) any {
	if (b >= nb) {
		return tm
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm1 := xaAirPwfGcTaintInsts(insts, 0, alLen(insts), tm, np, valtbl)
		term := xaAirBlkTerm(blk)
		return xaAirPwfGcTaintBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (term == nil) { return tm1 }; return xaAirPwfGcTaintEdges(xaAirTermArgs(term), tm1, blocks, blkidx) }(),
			np,
			valtbl,
			blkidx,
		)
	}
}

// Taint set of a function: the raw values that may hold moving-GC pointer bits, a fixpoint of
// xa-air-pwf-gc-taint-blks (the set only grows); np is xa-air-pwf-gc-np-blks of the whole function.
func xaAirPwfGcTaint(blocks []any, nb int64, np any, valtbl any, blkidx any, tm any) any {
	tm1 := xaAirPwfGcTaintBlks(blocks, 0, nb, tm, np, valtbl, blkidx)
	if (alLen(tm1) == alLen(tm)) {
		return tm1
	} else {
		return xaAirPwfGcTaint(blocks, nb, np, valtbl, blkidx, tm1)
	}
}

// Tainted operands among ops (edge arguments included) that the set def does not hold, added to the set acc.
func xaAirPwfGcExposedOps(ops any, tm any, def any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		if (!pairp(op)) {
			return xaAirPwfGcExposedOps(alTail(ops), tm, def, acc)
		} else if alEq(alHead(op), alSym("var")) {
			return xaAirPwfGcExposedOps(
				alTail(ops),
				tm,
				def,
				func() any { if (alHas(tm, nth(1, op)) && (!(alHas(def, nth(1, op))))) { return alPut(acc, nth(1, op), true) }; return acc }(),
			)
		} else if alEq(alHead(op), alSym("blk-ref")) {
			return xaAirPwfGcExposedOps(xaRevPrepend(nth(2, op), alTail(ops)), tm, def, acc)
		} else if alEq(alHead(op), alSym("sw-arm")) {
			return xaAirPwfGcExposedOps(alCons(nth(2, op), alTail(ops)), tm, def, acc)
		} else {
			return xaAirPwfGcExposedOps(alTail(ops), tm, def, acc)
		}
	}
}

// Set of the destination names of ds added to acc.
func xaAirPwfGcDefDsts(ds any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		return xaAirPwfGcDefDsts(alTail(ds), alPut(acc, xaAirVDstName(alHead(ds)), true))
	}
}

// `(ub . db)` of a block from insts[i..n) and its terminator term: ub the tainted values it reads before any
// definition in the block (its parameters count as read), db the names its instructions define.
func xaAirPwfGcUbdb(insts []any, i int64, n int64, term any, tm any, ub any, db any) any {
	if (i >= n) {
		return alCons(func() any { if (term == nil) { return ub }; return xaAirPwfGcExposedOps(xaAirTermArgs(term), tm, db, ub) }(), db)
	} else {
		ins := alVecRef(insts, i)
		return xaAirPwfGcUbdb(
			insts,
			alWrap((i + 1)),
			n,
			term,
			tm,
			xaAirPwfGcExposedOps(xaAirInstArgs(ins), tm, db, ub),
			xaAirPwfGcDefDsts(xaAirInstDsts(ins), db),
		)
	}
}

// Union of the live-in sets lin of the blocks of the successor list ss, added to acc.
func xaAirPwfGcOut(ss any, lin any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		s := alGet(lin, alHead(ss))
		return xaAirPwfGcOut(
			alTail(ss),
			lin,
			func() any { if (s == nil) { return acc }; return xaAirOptLicmOptionalLoop(mapKeys(s), map[any]any{}, acc) }(),
		)
	}
}

// Tainted values live at the top of block b, after its parameters: ub(b) and the values live out of b that b does
// not define (ubdm: block -> `(ub . db)`, lin: block -> live-in set).
func xaAirPwfGcTop(b int64, blocks []any, blkidx any, ubdm any, lin any) any {
	ud := alGet(ubdm, b)
	return xaAirOptLicmOptionalLoop(
		mapKeys(xaAirPwfGcOut(xaAirOptBlkSuccsOpt(alVecRef(blocks, b), blkidx, nil), lin, map[any]any{})),
		alTail(ud),
		alHead(ud),
	)
}

// One backward liveness round over the block list ord; returns `(lin . changed)`. A block's live-in set is its top
// set (xa-air-pwf-gc-top) without its own parameters; the sets only grow.
func xaAirPwfGcLiveRound(ord any, blocks []any, blkidx any, ubdm any, lin any, changed any) any {
	if (ord == nil) {
		return alCons(lin, changed)
	} else {
		b := alHead(ord)
		top := xaAirPwfGcTop(b, blocks, blkidx, ubdm, lin)
		in := xaAirOptLicmOptionalLoop(
			mapKeys(top),
			xaBeLeafNnzPmap(xaAirBlkParams(alVecRef(blocks, b)), map[any]any{}),
			map[any]any{},
		)
		old := alGet(lin, b)
		if (alLen(in) > func() any { if (old == nil) { return 0 }; return alLen(old) }()) {
			return xaAirPwfGcLiveRound(alTail(ord), blocks, blkidx, ubdm, alPut(lin, b, in), true)
		} else {
			return xaAirPwfGcLiveRound(alTail(ord), blocks, blkidx, ubdm, lin, changed)
		}
	}
}

// Fixpoint of xa-air-pwf-gc-live-round.
func xaAirPwfGcLiveFix(ord any, blocks []any, blkidx any, ubdm any, lin any) any {
	r := xaAirPwfGcLiveRound(ord, blocks, blkidx, ubdm, lin, nil)
	if alTruthy(alTail(r)) {
		return xaAirPwfGcLiveFix(ord, blocks, blkidx, ubdm, alHead(r))
	} else {
		return alHead(r)
	}
}

// Block -> `(ub . db)` map (xa-air-pwf-gc-ubdb) of the blocks of the list ord.
func xaAirPwfGcUbdm(ord any, blocks []any, tm any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		blk := alVecRef(blocks, alHead(ord))
		insts := xaAirBlkInsts(blk)
		return xaAirPwfGcUbdm(
			alTail(ord),
			blocks,
			tm,
			alPut(acc, alHead(ord), xaAirPwfGcUbdb(insts, 0, alLen(insts), xaAirBlkTerm(blk), tm, map[any]any{}, map[any]any{})),
		)
	}
}

// Set of the blocks of ord whose top (xa-air-pwf-gc-top) holds a live tainted value, added to acc.
func xaAirPwfGcUnsafeSet(ord any, blocks []any, blkidx any, ubdm any, lin any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		return xaAirPwfGcUnsafeSet(
			alTail(ord),
			blocks,
			blkidx,
			ubdm,
			lin,
			func() any { if (alLen(xaAirPwfGcTop(alHead(ord), blocks, blkidx, ubdm, lin)) > 0) { return alPut(acc, alHead(ord), true) }; return acc }(),
		)
	}
}

// Blocks where a new allocation at the top would be a safepoint crossed by raw pointer bits (taint set tm): after a
// moving GC there, such a value would still hold the object's old address. rpo is the reachable block order.
func xaAirPwfGcUnsafe(rpo any, blocks []any, blkidx any, tm any) any {
	ord := reverse(rpo)
	ubdm := xaAirPwfGcUbdm(ord, blocks, tm, map[any]any{})
	return xaAirPwfGcUnsafeSet(
		ord,
		blocks,
		blkidx,
		ubdm,
		xaAirPwfGcLiveFix(ord, blocks, blkidx, ubdm, map[any]any{}),
		map[any]any{},
	)
}

// Wrapping-safe signed 64-bit interval addition or subtraction of two known intervals `(lo . hi)`, else nil.
// Pre-checks all bounds against `[-2^63, 2^63-1]` before adding/subtracting and enforces `lo <= hi`.
func xaAirOptLDpSrngBinop(subP any, ra any, rb any) any {
	if ((ra == nil) ||
		(rb == nil) ||
		(alHead(ra) == nil) ||
		(alTail(ra) == nil) ||
		(alHead(rb) == nil) ||
		(alTail(rb) == nil)) {
		return nil
	} else {
		alo := alHead(ra)
		ahi := alTail(ra)
		blo := alHead(rb)
		bhi := alTail(rb)
		if (!(alTruthy(xaAirOptKbWordP(alo)) &&
			alTruthy(xaAirOptKbWordP(ahi)) &&
			(alo <= ahi) &&
			alTruthy(xaAirOptKbWordP(blo)) &&
			alTruthy(xaAirOptKbWordP(bhi)) &&
			(blo <= bhi))) {
			return nil
		} else if alTruthy(subP) {
			if (((bhi <= 0) || (alo >= (-9223372036854775808 + bhi))) &&
				((blo >= 0) || (ahi <= (9223372036854775807 + blo)))) {
				lo := (alo - bhi)
				hi := (ahi - blo)
				if ((lo <= hi) && (lo >= -9223372036854775808) && (hi <= 9223372036854775807)) {
					return alCons(lo, hi)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (((blo >= 0) || (alo >= (-9223372036854775808 - blo))) &&
			((bhi <= 0) || (ahi <= (9223372036854775807 - bhi)))) {
			lo := (alo + blo)
			hi := (ahi + bhi)
			if ((lo <= hi) && (lo >= -9223372036854775808) && (hi <= 9223372036854775807)) {
				return alCons(lo, hi)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Binds `i64` block parameter names in `params` to their edge argument intervals evaluated under `srng0`.
func xaAirOptLDpBindParams(params any, eargs any, srng0 any, srng any) any {
	if ((params == nil) || (eargs == nil)) {
		return srng
	} else {
		p := alHead(params)
		pn := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		r := func() any { if alEqual(ty, "i64") { return xaAirOptLDpOpSrng(alHead(eargs), srng0) }; return nil }()
		s1 := func() any { if (r == nil) { return func() any { if alHas(srng, pn) { return alDel(srng, pn) }; return srng }() }; return alPut(srng, pn, r) }()
		return xaAirOptLDpBindParams(alTail(params), alTail(eargs), srng0, s1)
	}
}

// Computes the interval hull of two `(lo . hi)` intervals (nil = unbounded endpoint or top).
// local
func xaAirOptLDpRngHull(r1 any, r2 any) any {
	if ((r1 == nil) || (r2 == nil)) {
		return nil
	} else {
		l1 := alHead(r1)
		h1 := alTail(r1)
		l2 := alHead(r2)
		h2 := alTail(r2)
		lo := func() any {
			if ((l1 == nil) || (l2 == nil)) {
				return nil
			} else if (l1 < l2) {
				return l1
			} else {
				return l2
			}
		}()
		hi := func() any {
			if ((h1 == nil) || (h2 == nil)) {
				return nil
			} else if (h1 > h2) {
				return h1
			} else {
				return h2
			}
		}()
		if ((lo == nil) && (hi == nil)) {
			return nil
		} else {
			return alCons(lo, hi)
		}
	}
}

// Tail-recursive key walk joining two `srng` interval maps into their sound intersection hull.
// local
func xaAirOptLDpSrngJoinLoop(ks any, s1 any, s2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		h := func() any { if alHas(s2, k) { return xaAirOptLDpRngHull(alGet(s1, k), alGet(s2, k)) }; return nil }()
		return xaAirOptLDpSrngJoinLoop(
			alTail(ks),
			s1,
			s2,
			func() any { if (h == nil) { return acc }; return alPut(acc, k, h) }(),
		)
	}
}

// Sound interval-map join across two predecessor CFG edges.
// local
func xaAirOptLDpSrngJoin(s1 any, s2 any) any {
	if alEq(s1, s2) {
		return s1
	} else if ((alLen(s1) == 0) || (alLen(s2) == 0)) {
		return map[any]any{}
	} else if (alLen(s1) <= alLen(s2)) {
		return xaAirOptLDpSrngJoinLoop(mapKeys(s1), s1, s2, map[any]any{})
	} else {
		return xaAirOptLDpSrngJoinLoop(mapKeys(s2), s2, s1, map[any]any{})
	}
}

// Collects all backedge predecessors of `tid` (predecessors other than `from-b`).
func xaAirOptLDpBackPreds(ps any, fromB any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (alHead(ps) == fromB) {
		return xaAirOptLDpBackPreds(alTail(ps), fromB, acc)
	} else {
		return xaAirOptLDpBackPreds(alTail(ps), fromB, alCons(alHead(ps), acc))
	}
}

// True when `blk` has only `jump`/`br`/`ret`/`trap`/`unreachable` terminators and zero `h.case`/`h.catch.enter` ops.
// local
func xaAirOptLDpLoopBlkOkP(blk any) any {
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	return alAnd(
		(alEqual(top, "jump") ||
			alEqual(top, "br") ||
			alEqual(top, "ret") ||
			alEqual(top, "trap") ||
			alEqual(top, "unreachable")),
		func() any {
			return xaAirOptSuNoAbnInstsP(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)))
		},
	)
}

// Backward BFS from backedge predecessors `wl` to collect a bounded natural loop body (<= 32 blocks) dominated by `tid`.
// local
func xaAirOptLDpCollectBfs(wl any, tid any, predsM any, idom any, blocks any, rpoPos any, body any) any {
	if (wl == nil) {
		return body
	} else {
		b := alHead(wl)
		if alHas(body, b) {
			return xaAirOptLDpCollectBfs(alTail(wl), tid, predsM, idom, blocks, rpoPos, body)
		} else if ((alLen(body) >= 32) ||
			(xaAirOptRnGet(rpoPos, b) == nil) ||
			(!(alTruthy(xaAirVDomP(tid, b, idom)))) ||
			(!(alTruthy(xaAirOptLDpLoopBlkOkP(alVecRef(blocks, b)))))) {
			return nil
		} else {
			ps := func() any { if (b == tid) { return nil }; return alGet(predsM, b) }()
			return xaAirOptLDpCollectBfs(
				append(ps, alTail(wl)),
				tid,
				predsM,
				idom,
				blocks,
				rpoPos,
				alPut(body, b, true),
			)
		}
	}
}

// Inserts block id `b` into ascending `rpo-pos`-sorted list `xs`.
// local
func xaAirOptLDpInsRpo(b any, xs any, rpoPos any, acc any) any {
	if (xs == nil) {
		return reverse(alCons(b, acc))
	} else {
		rb := xaAirOptRnGet(rpoPos, b)
		rx := xaAirOptRnGet(rpoPos, alHead(xs))
		if ((!(rb == nil)) && (!(rx == nil)) && (rb < rx)) {
			return xaRevPrepend(acc, alCons(b, xs))
		} else {
			return xaAirOptLDpInsRpo(b, alTail(xs), rpoPos, alCons(alHead(xs), acc))
		}
	}
}

// Sorts block IDs `ks` in ascending RPO rank order.
// local
func xaAirOptLDpSortRpo(ks any, rpoPos any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirOptLDpSortRpo(alTail(ks), rpoPos, xaAirOptLDpInsRpo(alHead(ks), acc, rpoPos, nil))
	}
}

// Returns the sole `blk-ref` to `tname` in block `bid`'s `jump`/`br` terminator, or nil if absent or ambiguous.
// local
func xaAirOptLDpSoleBref(bid any, tname any, blocks any) any {
	tm := xaAirBlkTerm(alVecRef(blocks, bid))
	op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	args := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (alEqual(op, "jump") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref")) &&
		alEqual(xaAirVOpArg1(alHead(args)), tname)) {
		return alHead(args)
	} else if (alEqual(op, "br") && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
		t1 := nth(1, args)
		f1 := nth(2, args)
		mt := (alEq(xaAirVOpTag(t1), alSym("blk-ref")) && alEqual(xaAirVOpArg1(t1), tname))
		mf := (alEq(xaAirVOpTag(f1), alSym("blk-ref")) && alEqual(xaAirVOpArg1(f1), tname))
		if (alTruthy(mt) && (!alTruthy(mf))) {
			return t1
		} else if (alTruthy(mf) && (!alTruthy(mt))) {
			return f1
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Finds the defining `(op a b)` comparison for SSA name `cname` in `blk` (or fallback `cmp-m`), else nil.
// local
func xaAirOptLDpFindCmpLoop(insts []any, i int64, cname any) any {
	if (i < 0) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), cname)) {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (alTruthy(xaAirOptLCmpOpP(op)) && pairp(as) && pairp(alTail(as))) {
				return []any{op, alHead(as), nth(1, as)}
			} else {
				return nil
			}
		} else {
			return xaAirOptLDpFindCmpLoop(insts, alWrap((i - 1)), cname)
		}
	}
}

// Returns constant step `K > 0` (<= 1048576) if `arg` is `(l.add p K)` defined in `blk`, else nil.
// local
func xaAirOptLDpFindStepLoop(insts []any, i int64, vn any, pn any) any {
	if (i < 0) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), vn)) {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (alEqual(op, "l.add") && pairp(as) && pairp(alTail(as))) {
				a := alHead(as)
				b := nth(1, as)
				if (alEq(xaAirVOpTag(a), alSym("var")) &&
					alEqual(xaAirVOpArg1(a), pn) &&
					alEq(xaAirVOpTag(b), alSym("imm-i")) &&
					numberp(xaAirVOpArg1(b)) &&
					(!f64p(xaAirVOpArg1(b))) &&
					(xaAirVOpArg1(b) > 0) &&
					(xaAirVOpArg1(b) <= 1048576)) {
					return xaAirVOpArg1(b)
				} else if (alEq(xaAirVOpTag(b), alSym("var")) &&
					alEqual(xaAirVOpArg1(b), pn) &&
					alEq(xaAirVOpTag(a), alSym("imm-i")) &&
					numberp(xaAirVOpArg1(a)) &&
					(!f64p(xaAirVOpArg1(a))) &&
					(xaAirVOpArg1(a) > 0) &&
					(xaAirVOpArg1(a) <= 1048576)) {
					return xaAirVOpArg1(a)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return xaAirOptLDpFindStepLoop(insts, alWrap((i - 1)), vn, pn)
		}
	}
}

// Derives a candidate upper bound for `pn` on backedge `bp -> tid` (from `bp`'s own branch guard or `tid`'s header guard).
// local
func xaAirOptLDpBeCandHi(bp any, tid any, tname any, pn any, k any, bodySet any, baseSrng any, cmpM any, blocks any, blkidx any, valtbl any) any {
	bblk := alVecRef(blocks, bp)
	tm := xaAirBlkTerm(bblk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	bref := xaAirOptLDpSoleBref(bp, tname, blocks)
	ea := func() any { if (bref == nil) { return nil }; return xaAirVOpArg2(bref) }()
	ba := func() any { if (pairp(ea) && (k < xaListLen(ea))) { return nth(k, ea) }; return nil }()
	bav := func() any { if ((!(ba == nil)) && alEq(xaAirVOpTag(ba), alSym("var"))) { return xaAirVOpArg1(ba) }; return nil }()
	bi := xaAirBlkInsts(bblk)
	if (bav == nil) {
		return nil
	} else if (alEqual(top, "br") && alEq(xaAirVOpTag(alHead(targs)), alSym("var"))) {
		cn := xaAirVOpArg1(alHead(targs))
		ci0 := xaAirOptLDpFindCmpLoop(bi, alWrap((alLen(bi) - 1)), cn)
		ci := func() any { if (ci0 == nil) { return alGet(cmpM, cn) }; return ci0 }()
		pol := alEqual(xaAirVOpArg1(nth(1, targs)), tname)
		sr1 := func() any { if pairp(ci) { return xaAirOptLDpSrngEdge(ci, pol, valtbl, baseSrng) }; return nil }()
		r := func() any { if (sr1 == nil) { return nil }; return alGet(sr1, bav) }()
		if (pairp(r) && (!(alTail(r) == nil))) {
			return alTail(r)
		} else {
			return nil
		}
	} else {
		step := xaAirOptLDpFindStepLoop(bi, alWrap((alLen(bi) - 1)), bav, pn)
		hblk := alVecRef(blocks, tid)
		htm := xaAirBlkTerm(hblk)
		htargs := func() any { if ((!(htm == nil)) && alEqual(alStr(xaAirTermOp(htm)), "br")) { return xaAirTermArgs(htm) }; return nil }()
		if ((step == nil) || (htargs == nil) || (!(alEq(xaAirVOpTag(alHead(htargs)), alSym("var"))))) {
			return nil
		} else {
			hcn := xaAirVOpArg1(alHead(htargs))
			hi := xaAirBlkInsts(hblk)
			hci0 := xaAirOptLDpFindCmpLoop(hi, alWrap((alLen(hi) - 1)), hcn)
			hci := func() any { if (hci0 == nil) { return alGet(cmpM, hcn) }; return hci0 }()
			tid1 := alGet(blkidx, xaAirVOpArg1(nth(1, htargs)))
			fid1 := alGet(blkidx, xaAirVOpArg1(nth(2, htargs)))
			inT := ((!(tid1 == nil)) && alHas(bodySet, tid1))
			inF := ((!(fid1 == nil)) && alHas(bodySet, fid1))
			if ((hci == nil) || alEq(inT, inF)) {
				return nil
			} else {
				sr1 := xaAirOptLDpSrngEdge(hci, inT, valtbl, baseSrng)
				r := alGet(sr1, pn)
				if (pairp(r) && (!(alTail(r) == nil)) && (alTail(r) <= (4611686018427387903 - step))) {
					return (alTail(r) + step)
				} else {
					return nil
				}
			}
		}
	}
}

// Computes the max candidate upper bound across all backedges `bps` for param `pn` (nil if any backedge has none).
// local
func xaAirOptLDpAllBeHi(bps any, tid any, tname any, pn any, k any, bodySet any, baseSrng any, cmpM any, blocks any, blkidx any, valtbl any, cur any) any {
	if (bps == nil) {
		return cur
	} else {
		h := xaAirOptLDpBeCandHi(
			alHead(bps),
			tid,
			tname,
			pn,
			k,
			bodySet,
			baseSrng,
			cmpM,
			blocks,
			blkidx,
			valtbl,
		)
		if ((h == nil) || (h > 4611686018427387903)) {
			return nil
		} else {
			return xaAirOptLDpAllBeHi(
				alTail(bps),
				tid,
				tname,
				pn,
				k,
				bodySet,
				baseSrng,
				cmpM,
				blocks,
				blkidx,
				valtbl,
				func() any { if (h > cur) { return h }; return cur }(),
			)
		}
	}
}

// Builds candidate `(elo . H)` intervals for `i64` loop params of `tid` with non-negative entry bounds.
// local
func xaAirOptLDpCandParams(params any, eargs any, k int64, tid any, tname any, bps any, bodySet any, baseSrng any, cmpM any, blocks any, blkidx any, valtbl any, acc any) any {
	if ((params == nil) || (eargs == nil)) {
		return acc
	} else {
		p := alHead(params)
		pn := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		er := func() any { if alEqual(ty, "i64") { return xaAirOptLDpOpSrng(alHead(eargs), baseSrng) }; return nil }()
		h := func() any {
			if (pairp(er) &&
				(!(alHead(er) == nil)) &&
				(alHead(er) >= 0) &&
				(!(alTail(er) == nil)) &&
				(alTail(er) <= 4611686018427387903)) {
				return xaAirOptLDpAllBeHi(
					bps,
					tid,
					tname,
					pn,
					k,
					bodySet,
					baseSrng,
					cmpM,
					blocks,
					blkidx,
					valtbl,
					alTail(er),
				)
			} else {
				return nil
			}
		}()
		return xaAirOptLDpCandParams(
			alTail(params),
			alTail(eargs),
			alWrap((k + 1)),
			tid,
			tname,
			bps,
			bodySet,
			baseSrng,
			cmpM,
			blocks,
			blkidx,
			valtbl,
			func() any { if (h == nil) { return acc }; return alPut(acc, pn, alCons(alHead(er), h)) }(),
		)
	}
}

// Steps `srng` and `cmp-m` across all instructions of one block inside loop-IV post-fixpoint verification.
// local
func xaAirOptLDpVfyInsts(insts []any, i int64, n int64, srng any, cmpM any, valtbl any) any {
	if (i >= n) {
		return alCons(srng, cmpM)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		attrs := xaAirInstAttrs(ins)
		if (pairp(ds) && (alTail(ds) == nil) && (attrs == nil)) {
			d0 := xaAirVDstName(alHead(ds))
			dty := alStr(xaAirVParamType(alHead(ds)))
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			sr1 := func() any { if alEqual(dty, "i64") { return xaAirOptLDpSrngInst(d0, op, as, valtbl, srng) }; return srng }()
			cm1 := func() any {
				if (alEqual(dty, "b1") &&
					alTruthy(xaAirOptLCmpOpP(op)) &&
					pairp(as) &&
					pairp(alTail(as)) &&
					alTruthy(xaAirOptLDpI64OpP(alHead(as), valtbl)) &&
					alTruthy(xaAirOptLDpI64OpP(nth(1, as), valtbl))) {
					return alPut(cmpM, d0, []any{op, alHead(as), nth(1, as)})
				} else {
					return cmpM
				}
			}()
			return xaAirOptLDpVfyInsts(insts, alWrap((i + 1)), n, sr1, cm1, valtbl)
		} else {
			return xaAirOptLDpVfyInsts(insts, alWrap((i + 1)), n, srng, cmpM, valtbl)
		}
	}
}

// Checks every candidate param `(pn . (elo . H))` in `cand-m` against backedge args `ea` under `esrng`, updating `ok-m`.
// local
func xaAirOptLDpVfyBe(params any, ea any, candM any, esrng any, okM any) any {
	if ((params == nil) || (ea == nil)) {
		return okM
	} else {
		pn := xaAirVParamName(alHead(params))
		want := alGet(candM, pn)
		ok1 := func() any {
			if ((want == nil) || (!(alTruthy(alGet(okM, pn))))) {
				return okM
			} else {
				got := xaAirOptLDpOpSrng(alHead(ea), esrng)
				if (pairp(got) &&
					(!(alHead(got) == nil)) &&
					(!(alTail(got) == nil)) &&
					(alHead(got) >= alHead(want)) &&
					(alTail(got) <= alTail(want))) {
					return okM
				} else {
					return alPut(okM, pn, nil)
				}
			}
		}()
		return xaAirOptLDpVfyBe(alTail(params), alTail(ea), candM, esrng, ok1)
	}
}

// True when block `b` has a predecessor inside `body-set` with `rpo-pos[p] >= rpo-pos[b]` (nested loop header).
// local
func xaAirOptLDpNestedHdrP(ps any, b any, bodySet any, rpoPos any) any {
	if (ps == nil) {
		return nil
	} else if (alHas(bodySet, alHead(ps)) &&
		alTruthy(func() any {
			rp := xaAirOptRnGet(rpoPos, alHead(ps))
			rb := xaAirOptRnGet(rpoPos, b)
			return ((!(rp == nil)) && (!(rb == nil)) && (rp >= rb))
		}())) {
		return true
	} else {
		return xaAirOptLDpNestedHdrP(alTail(ps), b, bodySet, rpoPos)
	}
}

// Finds the unique non-backedge entry pred of nested header `b` inside `body-set`, or nil.
// local
func xaAirOptLDpNestedEntry(ps any, b any, bodySet any, rpoPos any, found any) any {
	if (ps == nil) {
		return found
	} else {
		p := alHead(ps)
		rp := xaAirOptRnGet(rpoPos, p)
		rb := xaAirOptRnGet(rpoPos, b)
		if ((!(rp == nil)) && (!(rb == nil)) && (rp < rb)) {
			if ((found == nil) && alHas(bodySet, p)) {
				return xaAirOptLDpNestedEntry(alTail(ps), b, bodySet, rpoPos, p)
			} else {
				return nil
			}
		} else {
			return xaAirOptLDpNestedEntry(alTail(ps), b, bodySet, rpoPos, found)
		}
	}
}

// Pushes one active edge `(bref, esrng)` during loop-IV verification (checking backedges to `tid`, joining body targets).
// local
func xaAirOptLDpVfyEdge(bref any, esrng any, tid any, params any, candM any, bodySet any, nestM any, cfg any, inM any, okM any) any {
	blocks := alAt(cfg, 0)
	blkidx := alAt(cfg, 1)
	s := func() any { if (pairp(bref) && alEq(xaAirVOpTag(bref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
	if (s == nil) {
		return alCons(inM, okM)
	} else if (s == tid) {
		return alCons(inM, xaAirOptLDpVfyBe(params, xaAirVOpArg2(bref), candM, esrng, okM))
	} else if (!(alHas(bodySet, s))) {
		return alCons(inM, okM)
	} else {
		sblk := alVecRef(blocks, s)
		es1 := func() any { if alHas(nestM, s) { return xaAirOptLSbposDelParams(xaAirBlkParams(sblk), esrng) }; return xaAirOptLDpBindParams(xaAirBlkParams(sblk), xaAirVOpArg2(bref), esrng, esrng) }()
		old := alGet(inM, s)
		jn := func() any { if (old == nil) { return es1 }; return xaAirOptLDpSrngJoin(old, es1) }()
		return alCons(alPut(inM, s, jn), okM)
	}
}

// Walks blocks `rpo` in RPO order to verify candidate invariants `cand-m` across all reachable loop backedges.
// local
func xaAirOptLDpVfyWalk(rpo any, tid any, params any, candM any, bodySet any, nestM any, cfg any, inM any, cmpM any, okM any, depth int64) any {
	if (rpo == nil) {
		return okM
	} else {
		b := alHead(rpo)
		blocks := alAt(cfg, 0)
		predsM := alAt(cfg, 3)
		idom := alAt(cfg, 4)
		valtbl := alAt(cfg, 5)
		rpoPos := alAt(cfg, 6)
		sb0 := alGet(inM, b)
		if (sb0 == nil) {
			return xaAirOptLDpVfyWalk(alTail(rpo), tid, params, candM, bodySet, nestM, cfg, inM, cmpM, okM, depth)
		} else {
			blk := alVecRef(blocks, b)
			sb := func() any {
				if ((!(b == tid)) && alHas(nestM, b) && (depth > 0)) {
					ep := xaAirOptLDpNestedEntry(alGet(predsM, b), b, bodySet, rpoPos, nil)
					if ((!(ep == nil)) && alTruthy(xaAirOptLDpLoopEntryP(ep, b, predsM, idom))) {
						return xaAirOptLDpLoopSrngRec(ep, b, cfg, sb0, cmpM, alWrap((depth - 1)))
					} else {
						return sb0
					}
				} else {
					return sb0
				}
			}()
			ir := xaAirOptLDpVfyInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), sb, cmpM, valtbl)
			sb1 := alHead(ir)
			cm1 := alTail(ir)
			tm := xaAirBlkTerm(blk)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			if (alEqual(top, "jump") && pairp(targs)) {
				r := xaAirOptLDpVfyEdge(alHead(targs), sb1, tid, params, candM, bodySet, nestM, cfg, inM, okM)
				return xaAirOptLDpVfyWalk(
					alTail(rpo),
					tid,
					params,
					candM,
					bodySet,
					nestM,
					cfg,
					alHead(r),
					cm1,
					alTail(r),
					depth,
				)
			} else if (alEqual(top, "br") &&
				pairp(targs) &&
				pairp(alTail(targs)) &&
				pairp(alTail(alTail(targs))) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("var"))) {
				ci := alGet(cm1, xaAirVOpArg1(alHead(targs)))
				ev := func() any { if pairp(ci) { return xaAirOptLDpEvalSrngCmp(alHead(ci), nth(1, ci), nth(2, ci), sb1) }; return nil }()
				srt := func() any { if pairp(ci) { return xaAirOptLDpSrngEdge(ci, true, valtbl, sb1) }; return sb1 }()
				srf := func() any { if pairp(ci) { return xaAirOptLDpSrngEdge(ci, nil, valtbl, sb1) }; return sb1 }()
				r1 := func() any { if alEq(ev, alSym("false")) { return alCons(inM, okM) }; return xaAirOptLDpVfyEdge(nth(1, targs), srt, tid, params, candM, bodySet, nestM, cfg, inM, okM) }()
				r2 := func() any {
					if alEq(ev, alSym("true")) {
						return r1
					} else {
						return xaAirOptLDpVfyEdge(
							nth(2, targs),
							srf,
							tid,
							params,
							candM,
							bodySet,
							nestM,
							cfg,
							alHead(r1),
							alTail(r1),
						)
					}
				}()
				return xaAirOptLDpVfyWalk(
					alTail(rpo),
					tid,
					params,
					candM,
					bodySet,
					nestM,
					cfg,
					alHead(r2),
					cm1,
					alTail(r2),
					depth,
				)
			} else {
				return xaAirOptLDpVfyWalk(alTail(rpo), tid, params, candM, bodySet, nestM, cfg, inM, cm1, okM, depth)
			}
		}
	}
}

// True when every backward/self edge `(p -> b)` in `body-set \ {tid}` satisfies `b dom p` (strictly reducible body).
// local
func xaAirOptLDpReduciblePredsP(ps any, b any, rb any, bodySet any, rpoPos any, idom any) any {
	if (ps == nil) {
		return true
	} else {
		p := alHead(ps)
		rp := xaAirOptRnGet(rpoPos, p)
		if ((rp == nil) || (!(alHas(bodySet, p))) || ((rp >= rb) && (!(alTruthy(xaAirVDomP(b, p, idom)))))) {
			return nil
		} else {
			return xaAirOptLDpReduciblePredsP(alTail(ps), b, rb, bodySet, rpoPos, idom)
		}
	}
}

// Verifies strict reducibility across every non-header block in `loop-rpo` so one RPO pass is sound.
// local
func xaAirOptLDpReducibleP(rpo any, tid any, predsM any, bodySet any, rpoPos any, idom any) any {
	if (rpo == nil) {
		return true
	} else if (alHead(rpo) == tid) {
		return xaAirOptLDpReducibleP(alTail(rpo), tid, predsM, bodySet, rpoPos, idom)
	} else {
		b := alHead(rpo)
		rb := xaAirOptRnGet(rpoPos, b)
		if ((!(rb == nil)) &&
			alTruthy(xaAirOptLDpReduciblePredsP(alGet(predsM, b), b, rb, bodySet, rpoPos, idom))) {
			return xaAirOptLDpReducibleP(alTail(rpo), tid, predsM, bodySet, rpoPos, idom)
		} else {
			return nil
		}
	}
}

// Builds the set of nested loop headers inside `body-set` (excluding `tid` itself).
// local
func xaAirOptLDpNestMap(rpo any, tid any, predsM any, bodySet any, rpoPos any, acc any) any {
	if (rpo == nil) {
		return acc
	} else {
		b := alHead(rpo)
		return xaAirOptLDpNestMap(
			alTail(rpo),
			tid,
			predsM,
			bodySet,
			rpoPos,
			func() any { if ((!(b == tid)) && alTruthy(xaAirOptLDpNestedHdrP(alGet(predsM, b), b, bodySet, rpoPos))) { return alPut(acc, b, true) }; return acc }(),
		)
	}
}

// Installs all `(k . v)` entries of `cand-m` into `srng` and initializes `ok-m` to all `t`.
// local
func xaAirOptLDpSeedCand(ks any, candM any, srng any, okM any) any {
	if (ks == nil) {
		return alCons(srng, okM)
	} else {
		k := alHead(ks)
		return xaAirOptLDpSeedCand(alTail(ks), candM, alPut(srng, k, alGet(candM, k)), alPut(okM, k, true))
	}
}

// Filters `cand-m` to only the keys that stayed `t` in `ok-m`.
// local
func xaAirOptLDpKeepOk(ks any, candM any, okM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaAirOptLDpKeepOk(
			alTail(ks),
			candM,
			okM,
			func() any { if alTruthy(alGet(okM, k)) { return alPut(acc, k, alGet(candM, k)) }; return acc }(),
		)
	}
}

// Verifies candidate loop-IV invariants `cand-m` by Tarski post-fixpoint check (re-verifying on partial failure).
// local
func xaAirOptLDpVfyFix(tid any, params any, loopRpo any, bodySet any, nestM any, baseSrng any, candM any, cmpM any, cfg any, depth int64) any {
	if (alLen(candM) == 0) {
		return baseSrng
	} else {
		seeded := xaAirOptLDpSeedCand(mapKeys(candM), candM, baseSrng, map[any]any{})
		srHdr := alHead(seeded)
		ok0 := alTail(seeded)
		ok1 := xaAirOptLDpVfyWalk(
			loopRpo,
			tid,
			params,
			candM,
			bodySet,
			nestM,
			cfg,
			alPut(map[any]any{}, tid, srHdr),
			cmpM,
			ok0,
			depth,
		)
		kept := xaAirOptLDpKeepOk(mapKeys(candM), candM, ok1, map[any]any{})
		if (alLen(kept) == alLen(candM)) {
			return srHdr
		} else {
			return xaAirOptLDpVfyFix(tid, params, loopRpo, bodySet, nestM, baseSrng, kept, cmpM, cfg, depth)
		}
	}
}

// Recursive bounded-depth prover for natural-loop header `tid` entered from `from-b`; returns updated `srng`.
// local
func xaAirOptLDpLoopSrngRec(fromB any, tid any, cfg any, srng any, cmpM any, depth int64) any {
	blocks := alAt(cfg, 0)
	blkidx := alAt(cfg, 1)
	predCnt := alAt(cfg, 2)
	predsM := alAt(cfg, 3)
	idom := alAt(cfg, 4)
	valtbl := alAt(cfg, 5)
	rpoPos := alAt(cfg, 6)
	hblk := alVecRef(blocks, tid)
	tname := xaAirBlkName(hblk)
	params := xaAirBlkParams(hblk)
	base := xaAirOptLSbposDelParams(params, srng)
	allPs := alGet(predsM, tid)
	bps := xaAirOptLDpBackPreds(allPs, fromB, nil)
	pc := alGet(predCnt, tid)
	ebref := func() any { if (pairp(params) && pairp(bps) && (!(pc == nil)) && (pc == xaListLen(allPs))) { return xaAirOptLDpSoleBref(fromB, tname, blocks) }; return nil }()
	if (ebref == nil) {
		return base
	} else {
		bodySet := xaAirOptLDpCollectBfs(bps, tid, predsM, idom, blocks, rpoPos, alPut(map[any]any{}, tid, true))
		if ((bodySet == nil) || (!alTruthy(xaAirOptLDpLoopBlkOkP(hblk)))) {
			return base
		} else {
			candM := xaAirOptLDpCandParams(
				params,
				xaAirVOpArg2(ebref),
				0,
				tid,
				tname,
				bps,
				bodySet,
				base,
				cmpM,
				blocks,
				blkidx,
				valtbl,
				map[any]any{},
			)
			if (alLen(candM) == 0) {
				return base
			} else {
				loopRpo := xaAirOptLDpSortRpo(mapKeys(bodySet), rpoPos, nil)
				if (!(alTruthy(xaAirOptLDpReducibleP(loopRpo, tid, predsM, bodySet, rpoPos, idom)))) {
					return base
				} else {
					nestM := xaAirOptLDpNestMap(loopRpo, tid, predsM, bodySet, rpoPos, map[any]any{})
					return xaAirOptLDpVfyFix(tid, params, loopRpo, bodySet, nestM, base, candM, cmpM, cfg, depth)
				}
			}
		}
	}
}

// Entry point called by `xa-air-opt-l-dp-push-edge` to seed proven inductive `i64` IV intervals at natural loop `tid`.
func xaAirOptLDpLoopSrng(fromB any, tid any, cfg any, srng any, cmpM any) any {
	return xaAirOptLDpLoopSrngRec(fromB, tid, cfg, srng, cmpM, 2)
}

// Collect Alien function names targeted by `(export-c ...)` declarations into `acc` set.
// local
func xaAirLExpcFnSet(exps any, acc any) any {
	if (exps == nil) {
		return acc
	} else {
		return xaAirLExpcFnSet(
			alTail(exps),
			alPut(acc, stringDowncase(alStr(xaFfiExpAlienFn(alHead(exps)))), true),
		)
	}
}

// Build lowercased set of Alien function names targeted by static `ffi-callback` declarations.
// local
func xaAirLCbFnSet(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirLCbFnSet(alTail(names), alPut(acc, stringDowncase(alStr(alHead(names))), true))
	}
}

// Attach `"mod-local"` to strictly private `def-` AIR functions (not entry, not hook, not `(export ...)`,
// not `(export-c ...)`, not an `ffi-callback` target) so AIR-L may propagate closed-world call-site ranges.
// local
func xaAirLTagModLocalsLoop(fns any, locals any, exports any, expcM any, cbSet any, tfn any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		dnm := stringDowncase(nm)
		attrs := xaAirFnAttrs(fn)
		ok := alAnd(
			xaSbGetVal(nm, locals),
			func() any {
				return ((!(alEqual(nm, tfn))) &&
					(!alTruthy(xaAirLCwHookNameP(nm))) &&
					(!(alTruthy(xaSbHasP(nm, exports)))) &&
					(!(alHas(expcM, dnm))) &&
					(!(alHas(cbSet, dnm))) &&
					(!(alTruthy(xaAirVHasAttrP(attrs, "entry")))) &&
					(!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export")))) &&
					(!(alTruthy(xaAirVHasAttrP(attrs, "mod-local")))))
			},
		)
		nfn := func() any {
			if alTruthy(ok) {
				return xaAirMkFn(
					xaAirFnName(fn),
					xaAirFnParams(fn),
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					xaAirFnBlocks(fn),
					xaAirFnValtbl(fn),
					xaAirFnValord(fn),
					xaAirFnBlkidx(fn),
					alCons("mod-local", attrs),
				)
			} else {
				return fn
			}
		}()
		return xaAirLTagModLocalsLoop(alTail(fns), locals, exports, expcM, cbSet, tfn, alCons(nfn, acc))
	}
}

// Tag strictly private `def-` AIR functions in `fns` with `"mod-local"` for closed-world seeding.
func xaAirLTagModLocals(fns any, cmod any, tfn any, cbMap any) any {
	locals := xaCmodXcmlocals(cmod)
	exports := xaAirLCwExportSet(xaCmodXcmexports(cmod), map[any]any{})
	expcM := xaAirLExpcFnSet(alTail(xaFfiCollectDecls(xaCmodXcmtops(cmod))), map[any]any{})
	cbSet := xaAirLCbFnSet(xaObjCbFnNames(xaFfiCollectCallbacks(cmod), nil), map[any]any{})
	return xaAirLTagModLocalsLoop(fns, locals, exports, expcM, cbSet, tfn, nil)
}

// Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) in operand worklist `stk` as escaped.
func xaAirOptKdMarkEscOps(stk any, escM any) any {
	if (stk == nil) {
		return escM
	} else {
		a := alHead(stk)
		r := alTail(stk)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("imm-sym")) {
			s := alStr(xaAirVOpArg1(a))
			pt := xaAirWproofPartner(s)
			e1 := alPut(escM, s, true)
			return xaAirOptKdMarkEscOps(
				r,
				func() any { if (pt == nil) { return e1 }; return alPut(e1, pt, true) }(),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirOptKdMarkEscOps(xaAppendFast(xaAirVOpArg2(a), r), escM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirOptKdMarkEscOps(alCons(nth(2, a), r), escM)
		} else {
			return xaAirOptKdMarkEscOps(r, escM)
		}
	}
}

// Collect constant integer values defined locally in a caller block (respecting destination width and l.fix.word tag masking).
func xaAirOptKdCallerConsts(insts []any, i int64, n int64, cm any) any {
	if (i >= n) {
		return cm
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty := func() any { if (dn == nil) { return "" }; return alStr(xaAirVParamType(alHead(dsts))) }()
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		tag0P := xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")
		ncm := func() any {
			if (dn == nil) {
				return cm
			} else if (alEqual(op, "h.const") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
				alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(args))))) {
				w := (8 * xaAirVOpArg1(alHead(args)))
				return alPut(cm, dn, alCons(w, w))
			} else if (alEqual(op, "l.add") &&
				alEqual(dty, "i64") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i")) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 0})) {
				w := xaAirOptKbWrap(xaAirVOpArg1(nth(0, args)))
				return alPut(cm, dn, alCons(w, w))
			} else if (alEqual(op, "l.fix.word") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-i"))) {
				w0 := xaAirOptKbWrap(xaAirVOpArg1(alHead(args)))
				w := func() any { if alTruthy(tag0P) { return w0 }; return xaAirOptKbAnd(w0, -8) }()
				return alPut(cm, dn, alCons(w, w))
			} else if (alEqual(op, "l.fix.word") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(cm, xaAirVOpArg1(alHead(args)))) {
				r := alGet(cm, xaAirVOpArg1(alHead(args)))
				if alTruthy(tag0P) {
					return alPut(cm, dn, r)
				} else if (pairp(r) && (alHead(r) == alTail(r))) {
					w := xaAirOptKbAnd(alHead(r), -8)
					return alPut(cm, dn, alCons(w, w))
				} else {
					return cm
				}
			} else if ((alEqual(op, "l.val.bits") || alEqual(op, "h.refine")) &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(cm, xaAirVOpArg1(alHead(args)))) {
				return alPut(cm, dn, alGet(cm, xaAirVOpArg1(alHead(args))))
			} else if alEqual(op, "call.rt") {
				return xaWordKdCallerU64Const(dn, args, cm)
			} else {
				return cm
			}
		}()
		return xaAirOptKdCallerConsts(insts, alWrap((i + 1)), n, ncm)
	}
}

// Resolve call argument operands under `cm` into a list of intervals (nil per unknown slot).
func xaAirOptKdEvalCargs(args any, cm any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		tg := xaAirVOpTag(a)
		r := func() any {
			if alEq(tg, alSym("var")) {
				return alGet(cm, xaAirVOpArg1(a))
			} else if alEq(tg, alSym("imm-i")) {
				w := xaAirOptKbWrap(xaAirVOpArg1(a))
				return alCons(w, w)
			} else {
				return nil
			}
		}()
		return xaAirOptKdEvalCargs(alTail(args), cm, alCons(r, acc))
	}
}

// Join two equal-length interval lists elementwise.
func xaAirOptKdJoinTuples(a any, b any, acc any) any {
	if ((a == nil) || (b == nil)) {
		return reverse(acc)
	} else {
		x := alHead(a)
		y := alHead(b)
		j := func() any { if ((x == nil) || (y == nil)) { return nil }; return alCons(func() any { if (alHead(x) < alHead(y)) { return alHead(x) }; return alHead(y) }(), func() any { if (alTail(x) > alTail(y)) { return alTail(x) }; return alTail(y) }()) }()
		return xaAirOptKdJoinTuples(alTail(a), alTail(b), alCons(j, acc))
	}
}

// Record one direct call's evaluated arg tuple `tup` into `seed-m` under `tgt`.
func xaAirOptKdAddOne(tgt any, tup any, seedM any) any {
	if (!(alHas(seedM, tgt))) {
		return alPut(seedM, tgt, tup)
	} else {
		old := alGet(seedM, tgt)
		if ((!(alEq(old, alSym("bad")))) && (xaListLen(old) == xaListLen(tup))) {
			return alPut(seedM, tgt, xaAirOptKdJoinTuples(old, tup, nil))
		} else {
			return alPut(seedM, tgt, alSym("bad"))
		}
	}
}

// Record one external direct call to `tgt` (and its checked wproof fallback partner, if `tgt` is a worker symbol).
func xaAirOptKdAddSeed(tgt any, tup any, seedM any) any {
	sm1 := xaAirOptKdAddOne(tgt, tup, seedM)
	pt := xaAirWproofPartner(tgt)
	if (pt == nil) {
		return sm1
	} else {
		return xaAirOptKdAddOne(pt, tup, sm1)
	}
}

// Scan instructions of caller `self` for escapes and ALL direct calls (including self-calls, which are fresh activations).
// local
func xaAirOptKdScanCallInsts(insts []any, i int64, n int64, self any, cm any, escM any, seedM any) any {
	if (i >= n) {
		return alCons(escM, seedM)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			return xaAirOptKdScanCallInsts(
				insts,
				alWrap((i + 1)),
				n,
				self,
				cm,
				xaAirOptKdMarkEscOps(alTail(args), escM),
				xaAirOptKdAddSeed(
					alStr(xaAirVOpArg1(alHead(args))),
					xaAirOptKdEvalCargs(alTail(args), cm, nil),
					seedM,
				),
			)
		} else {
			return xaAirOptKdScanCallInsts(
				insts,
				alWrap((i + 1)),
				n,
				self,
				cm,
				xaAirOptKdMarkEscOps(args, escM),
				seedM,
			)
		}
	}
}

// Scan blocks `b..nb-1` of caller `self` for escapes and direct calls/tailcalls into `mod-local` callees.
// local
func xaAirOptKdScanCallBlks(blocks []any, b int64, nb int64, self any, cm any, escM any, seedM any) any {
	if (b >= nb) {
		return alCons(escM, seedM)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		cm1 := xaAirOptKdCallerConsts(insts, 0, alLen(insts), cm)
		ir := xaAirOptKdScanCallInsts(insts, 0, alLen(insts), self, cm1, escM, seedM)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if (alEqual(top, "tailcall") && pairp(targs) && alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
			return xaAirOptKdScanCallBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				self,
				cm1,
				xaAirOptKdMarkEscOps(alTail(targs), alHead(ir)),
				xaAirOptKdAddSeed(
					alStr(xaAirVOpArg1(alHead(targs))),
					xaAirOptKdEvalCargs(alTail(targs), cm1, nil),
					alTail(ir),
				),
			)
		} else {
			return xaAirOptKdScanCallBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				self,
				cm1,
				xaAirOptKdMarkEscOps(targs, alHead(ir)),
				alTail(ir),
			)
		}
	}
}

// Scan all module functions `fns` for escapes and call-site constant seeds.
// local
func xaAirOptKdScanFns(fns any, escM any, seedM any) any {
	if (fns == nil) {
		return alCons(escM, seedM)
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		r := xaAirOptKdScanCallBlks(blks, 0, alLen(blks), alStr(xaAirFnName(fn)), map[any]any{}, escM, seedM)
		return xaAirOptKdScanFns(alTail(fns), alHead(r), alTail(r))
	}
}

// Tail-recursively mark any `(sym name)` or `(imm-sym name)` inside module `data` records as escaped.
func xaAirOptKdScanDataStk(stk any, escM any) any {
	if (stk == nil) {
		return escM
	} else {
		x := alHead(stk)
		r := alTail(stk)
		if (!pairp(x)) {
			return xaAirOptKdScanDataStk(r, escM)
		} else if ((alEq(alHead(x), alSym("sym")) || alEq(alHead(x), alSym("imm-sym"))) && pairp(alTail(x))) {
			return xaAirOptKdScanDataStk(r, alPut(escM, alStr(alHead(alTail(x))), true))
		} else {
			return xaAirOptKdScanDataStk(alCons(alHead(x), alCons(alTail(x), r)), escM)
		}
	}
}

// True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for KD seeding.
func xaAirOptKdModLocalOkP(fn any) any {
	a := xaAirFnAttrs(fn)
	return alAnd(
		xaAirVHasAttrP(a, "mod-local"),
		func() any {
			return ((!(alTruthy(xaAirVHasAttrP(a, "entry")))) && (!(alTruthy(xaAirVHasAttrP(a, "ffi-export")))))
		},
	)
}

// Apply `xa-air-opt-kd-apply-one` across a list of AIR-L functions `fns`.
// local
func xaAirOptKdApplyModFns(fns any, kdCtx any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptKdApplyModFns(alTail(fns), kdCtx, alCons(xaAirOptKdApplyOne(alHead(fns), kdCtx), acc))
	}
}

// Collect `(esc-m . seed-m)` for closed-world `mod-local` functions once across a module's functions + data,
// attaching AIR-H relational `(prng . lsub)` IPA seeds under `'__hrel_ipa__` in `esc-m` when `fns` are AIR-H.
func xaAirOptKdCollectSeeds(fns any, data any) any {
	sr := xaAirOptKdScanFns(fns, xaAirOptKdScanDataStk(data, map[any]any{}), map[any]any{})
	hr := xaAirIpaHrelMod(fns, data)
	if (hr == nil) {
		return sr
	} else {
		return alCons(alPut(alHead(sr), alSym("__hrel_ipa__"), hr), alTail(sr))
	}
}

// Return base function name only when `fn` is a compiler-generated `<base>__pwf` PTW twin (verified via `ipa-owner`), else `nm`.
// local
func xaAirOptKdPwfOwner(fn any, nm any) any {
	n := alLen(nm)
	if ((n > 5) && alTruthy(stringEqAt(nm, alWrap((n - 5)), "__pwf"))) {
		base := alSub(nm, 0, alWrap((n - 5)))
		if alEqual(xaAirVGetAttr(xaAirFnAttrs(fn), "ipa-owner"), alCons(true, base)) {
			return base
		} else {
			return nm
		}
	} else {
		return nm
	}
}

// Apply `xa-air-opt-kd-fn-seeded` (plus singleton-fix stamp and AIR-H relational/range seeds if present) to one AIR-L function `fn`.
func xaAirOptKdApplyOne(fn any, kdCtx any) any {
	if (kdCtx == nil) {
		return fn
	} else {
		nm := alStr(xaAirFnName(fn))
		bnm := xaAirOptKdPwfOwner(fn, nm)
		okEsc := ((!(alHas(alHead(kdCtx), nm))) && (!(alHas(alHead(kdCtx), bnm))))
		okMl := alAnd(okEsc, func() any { return xaAirOptKdModLocalOkP(fn) })
		fn1 := func() any {
			if ((!alTruthy(okMl)) || (alLen(alTail(kdCtx)) == 0) || (!(alHas(alTail(kdCtx), nm)))) {
				return fn
			} else {
				tup := alGet(alTail(kdCtx), nm)
				if (pairp(tup) &&
					(xaListLen(tup) == xaListLen(xaAirFnParams(fn))) &&
					alTruthy(xaAirLHasNonnilP(tup))) {
					f0 := xaAirOptKdFnSeeded(fn, tup)
					if alEq(f0, fn) {
						return fn
					} else {
						return xaAirOptKdStampFixFn(f0, tup)
					}
				} else {
					return fn
				}
			}
		}()
		hr := func() any { if alTruthy(okMl) { return alGet(alHead(kdCtx), alSym("__hrel_ipa__")) }; return nil }()
		if (hr == nil) {
			return fn1
		} else {
			return xaAirIpaHrelApplyOne(fn1, bnm, hr)
		}
	}
}

// Module-level pass: propagate closed-world external call-site constant ranges into non-escaping `mod-local` functions.
func xaAirOptKdModPass(fns any, data any) any {
	sr := xaAirOptKdCollectSeeds(fns, data)
	if (alLen(alTail(sr)) == 0) {
		return fns
	} else {
		return xaAirOptKdApplyModFns(fns, sr, nil)
	}
}

// Meet two relational `len-sub` entries `(s_idx . K)` (`nil` = top, `'bot` = conflict).
// local
func xaAirIpaLsubMeet(old any, new_2 any) any {
	if (old == nil) {
		return new_2
	} else if (alEq(old, alSym("bot")) || alEq(new_2, alSym("bot"))) {
		return alSym("bot")
	} else if (pairp(old) && pairp(new_2) && (alHead(old) == alHead(new_2))) {
		return alCons(alHead(old), func() any { if (alTail(old) < alTail(new_2)) { return alTail(old) }; return alTail(new_2) }())
	} else {
		return alSym("bot")
	}
}

// Find arg index `si` in `args` whose `ref:` root in `st` equals `rv`, or -1.
// local
func xaAirIpaLsubFindRef(args any, si int64, rv any, st any) any {
	if (args == nil) {
		return -1
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEqual(xaAirOptDpRefGet(xaAirVOpArg1(alHead(args)), st), rv)) {
		return si
	} else {
		return xaAirIpaLsubFindRef(alTail(args), alWrap((si + 1)), rv, st)
	}
}

// Merge one call/tailcall site's `lbv:` bounds into candidate `tgt` (and its wproof partner if any).
// local
func xaAirIpaLsubMergeArgs(tgt any, allArgs any, rem any, j int64, st any, nrel any, chg any) any {
	if (rem == nil) {
		return alCons(nrel, chg)
	} else {
		a := alHead(rem)
		k := alCat(tgt, ":", alStr(j))
		old := alGet(nrel, k)
		lbv := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return alGet(st, alCat("lbv:", xaAirVOpArg1(a))) }; return nil }()
		si := func() any { if pairp(lbv) { return xaAirIpaLsubFindRef(allArgs, 0, alHead(lbv), st) }; return -1 }()
		nv := func() any {
			if alEq(lbv, alSym("top")) {
				return old
			} else {
				return xaAirIpaLsubMeet(
					old,
					func() any { if (si >= 0) { return alCons(si, alTail(lbv)) }; return alSym("bot") }(),
				)
			}
		}()
		c1 := (!(alEqual(old, nv)))
		return xaAirIpaLsubMergeArgs(
			tgt,
			allArgs,
			alTail(rem),
			alWrap((j + 1)),
			st,
			func() any { if alTruthy(c1) { return alPut(nrel, k, nv) }; return nrel }(),
			alOr(chg, func() any { return c1 }),
		)
	}
}

// Public site merger for relational `len-sub` IPA (`xa-air-ipa-lsub-mod` and `xa-air-ipa-hrel-mod`).
func xaAirIpaLsubSite(tgt any, args any, cands any, st any, nrel any, chg any) any {
	r1 := func() any { if alHas(cands, tgt) { return xaAirIpaLsubMergeArgs(tgt, args, args, 0, st, nrel, chg) }; return alCons(nrel, chg) }()
	pt := xaAirWproofPartner(tgt)
	if ((!(pt == nil)) && alHas(cands, pt)) {
		return xaAirIpaLsubMergeArgs(pt, args, args, 0, st, alHead(r1), alTail(r1))
	} else {
		return r1
	}
}

// Seed block-0 `lbv:` entries for candidate `fn` from `rel-m` (`top-p` seeds unseen fixnum params as `'top` during fixpoint).
func xaAirIpaLsubSeedPs(nm any, ps any, j int64, allPs any, relM any, topP any, st any) any {
	if (ps == nil) {
		return st
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		v := alGet(relM, alCat(nm, ":", alStr(j)))
		fixP := xaAirVHasFactP(xaAirVParamFacts(p), "fix")
		sp := func() any { if (alTruthy(fixP) && pairp(v) && (alHead(v) >= 0) && (alHead(v) < xaListLen(allPs))) { return nth(alHead(v), allPs) }; return nil }()
		ok := alAnd(
			(!(sp == nil)),
			func() any {
				return func() any {
					sfs := xaAirVParamFacts(sp)
					return alOr(xaAirOptLicmStrKindP(sfs), func() any { return xaAirOptLicmPvecKindP(sfs) })
				}()
			},
		)
		st1 := func() any {
			if alTruthy(ok) {
				return alPut(st, alCat("lbv:", pn), alCons(xaAirVParamName(sp), alTail(v)))
			} else if (alTruthy(topP) && alTruthy(fixP) && (v == nil)) {
				return alPut(st, alCat("lbv:", pn), alSym("top"))
			} else {
				return st
			}
		}()
		return xaAirIpaLsubSeedPs(nm, alTail(ps), alWrap((j + 1)), allPs, relM, topP, st1)
	}
}

// Transfer instructions of one block for relational `len-sub` IPA.
// local
func xaAirIpaLsubInsts(insts any, i int64, n int64, valtbl any, cands any, st any, nrel any, chg any) any {
	if (i >= n) {
		return []any{st, nrel, chg}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVParamType(alHead(dsts))) }; return "" }()
		st1 := func() any {
			if (!alTruthy(one)) {
				return st
			} else if (alEqual(op, "h.refine") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				av := xaAirVOpArg1(alHead(args))
				s1 := alPut(st, alCat("ref:", d0), xaAirOptDpRefGet(av, st))
				lb := alGet(st, alCat("lbv:", av))
				if (lb == nil) {
					return s1
				} else {
					return alPut(s1, alCat("lbv:", d0), lb)
				}
			} else {
				return xaAirOptDpTrackRel(d0, dty, op, args, valtbl, st)
			}
		}()
		mr := func() any {
			if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				return xaAirIpaLsubSite(alStr(xaAirVOpArg1(alHead(args))), alTail(args), cands, st1, nrel, chg)
			} else {
				return alCons(nrel, chg)
			}
		}()
		return xaAirIpaLsubInsts(insts, alWrap((i + 1)), n, valtbl, cands, st1, alHead(mr), alTail(mr))
	}
}

// Whole-module relational `len-sub` IPA fixpoint (`lim <= len(s) - K`, `0 <= K <= 64`) over non-escaping `cands`.
func xaAirIpaLsubMod(fns any, pris any, cands any) any {
	return xaAirIpaLsubFp(fns, pris, cands, map[any]any{}, 0)
}

// Iterates AIR-L inter-procedural `len(s) - K` relational fixpoint (fail-closed at 12 rounds).
// local
func xaAirIpaLsubFp(fns any, pris any, cands any, relM any, rnd int64) any {
	if (rnd >= 12) {
		return map[any]any{}
	} else {
		r := xaAirIpaLsubRound(fns, pris, cands, relM, relM, nil)
		if alTruthy(alTail(r)) {
			return xaAirIpaLsubFp(fns, pris, cands, alHead(r), alWrap((rnd + 1)))
		} else {
			return alHead(r)
		}
	}
}

// Runs one whole-module AIR-L `len(s) - K` propagation round across all functions.
// local
func xaAirIpaLsubRound(fns any, pris any, cands any, relM any, nrel any, chg any) any {
	if (fns == nil) {
		return alCons(nrel, chg)
	} else {
		fn := alHead(fns)
		pi := alGet(pris, alStr(xaAirFnName(fn)))
		blks := xaAirFnBlocks(fn)
		pc := func() any { if (pi == nil) { return nil }; return xaAirOptLDpPredCounts(blks, 0, alLen(blks), xaAirFnBlkidx(fn), map[any]any{}) }()
		r := func() any { if (pi == nil) { return alCons(nrel, chg) }; return xaAirIpaLsubRpo(fn, nth(0, pi), pi, pc, cands, relM, map[any]any{}, nrel, chg) }()
		return xaAirIpaLsubRound(alTail(fns), pris, cands, relM, alHead(r), alTail(r))
	}
}

// Merges any terminator edges (`jump`/`br`/`switch`) targeting block 0 (`b0n`) into `rel-m` for candidate `nm`.
// local
func xaAirIpaLsubB0Ops(ops any, nm any, b0n any, cands any, st any, nrel any, chg any) any {
	if (ops == nil) {
		return alCons(nrel, chg)
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(op)), b0n)) {
			r := xaAirIpaLsubSite(nm, xaAirVOpArg2(op), cands, st, nrel, chg)
			return xaAirIpaLsubB0Ops(alTail(ops), nm, b0n, cands, st, alHead(r), alTail(r))
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirIpaLsubB0Ops(alCons(nth(2, op), alTail(ops)), nm, b0n, cands, st, nrel, chg)
		} else {
			return xaAirIpaLsubB0Ops(alTail(ops), nm, b0n, cands, st, nrel, chg)
		}
	}
}

// Propagates `len(s) - K` relational facts across one function's RPO blocks, call sites, and block-0 back-edges.
// local
func xaAirIpaLsubRpo(fn any, rpo any, pi any, predCnt any, cands any, relM any, exM any, nrel any, chg any) any {
	if (rpo == nil) {
		return alCons(nrel, chg)
	} else {
		b := alHead(rpo)
		blks := xaAirFnBlocks(fn)
		blk := alVecRef(blks, b)
		bn := alStr(xaAirBlkName(blk))
		b0n := alStr(xaAirBlkName(alVecRef(blks, 0)))
		idom := nth(1, pi)
		beM := nth(2, pi)
		it := nth(3, pi)
		nm := alStr(xaAirFnName(fn))
		bad := alOr(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), func() any { return alHas(it, bn) })
		d := func() any { if ((b > 0) && (!alTruthy(bad))) { return alGet(idom, b) }; return nil }()
		st0 := func() any {
			if alTruthy(bad) {
				return map[any]any{}
			} else if (b == 0) {
				if alHas(cands, nm) {
					return xaAirIpaLsubSeedPs(nm, xaAirBlkParams(blk), 0, xaAirBlkParams(blk), relM, true, map[any]any{})
				} else {
					return map[any]any{}
				}
			} else if (d == nil) {
				return map[any]any{}
			} else {
				dst := func() any {
					v := alGet(exM, d)
					if (v == nil) {
						return map[any]any{}
					} else {
						return v
					}
				}()
				bps := xaAirBlkParams(blk)
				ea := func() any { if pairp(bps) { return xaAirOptDpPredEargs(d, bn, blks) }; return nil }()
				aps := func() any { if pairp(ea) { return xaAirIpaLsubPreds(blks, 0, alLen(blks), bn, nil) }; return nil }()
				pcOk := (pairp(aps) && alEqual(alGet(predCnt, b), xaListLen(aps)))
				if (pairp(ea) && alTruthy(pcOk) && (alTail(aps) == nil)) {
					return xaAirOptDpBindRel(bps, ea, 0, nil, bn, blks, dst, dst)
				} else if (pairp(ea) &&
					alTruthy(pcOk) &&
					alHas(beM, b) &&
					alTruthy(xaAirOptLDpAllEntryOrBeP(aps, d, b, idom))) {
					return xaAirOptDpBindRel(bps, ea, 0, xaAirOptLDpBackPreds(aps, d, nil), bn, blks, dst, dst)
				} else {
					return dst
				}
			}
		}()
		ir := xaAirIpaLsubInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			xaAirFnValtbl(fn),
			cands,
			st0,
			nrel,
			chg,
		)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		mr := func() any {
			if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(tas) &&
				alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym"))) {
				return xaAirIpaLsubSite(
					alStr(xaAirVOpArg1(alHead(tas))),
					alTail(tas),
					cands,
					nth(0, ir),
					nth(1, ir),
					nth(2, ir),
				)
			} else if (alHas(cands, nm) && (alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch"))) {
				return xaAirIpaLsubB0Ops(tas, nm, b0n, cands, nth(0, ir), nth(1, ir), nth(2, ir))
			} else {
				return alCons(nth(1, ir), nth(2, ir))
			}
		}()
		return xaAirIpaLsubRpo(
			fn,
			alTail(rpo),
			pi,
			predCnt,
			cands,
			relM,
			alPut(exM, b, nth(0, ir)),
			alHead(mr),
			alTail(mr),
		)
	}
}

// Builds block predecessor-count map for single-predecessor relational inheritance.
// local
func xaAirIpaLsubPreds(blks any, b int64, nb int64, bn any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirIpaLsubPreds(
			blks,
			alWrap((b + 1)),
			nb,
			bn,
			func() any { if (xaAirOptDpPredEargs(b, bn, blks) == nil) { return acc }; return alCons(b, acc) }(),
		)
	}
}

